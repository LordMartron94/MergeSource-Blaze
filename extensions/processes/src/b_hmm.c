#include <nexus.h>

#include <blaze.h>

#include "../blaze_processes.h"

/* How far a row of probabilities may be from summing to 1. */
#define B_HMM_SUM_TOLERANCE 1.0e-8

/* Bounds that keep every workspace count within 64 bits. */
#define B_HMM_STATE_LIMIT ((uint32)1U << 16U)
#define B_HMM_STEP_LIMIT  ((size_t)1U << 40U)

static boolean b_hmm_matrix_is_valid(const real64 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity) {
  size_t span;

  return blaze_matrixnd_layout_validate(elements, rows, columns, row_stride, capacity, NEXUS_SIZEOF(real64), &span);
}

static boolean b_hmm_is_distribution(const real64 *values, uint32 count) {
  real64 total = 0;
  uint32 index;

  for (index = 0; index < count; index++) {
    if (!(values[index] >= 0)) {
      return FALSE;
    }

    total += values[index];
  }

  return (boolean)(blaze_numerics_fabsf64(total - 1) <= B_HMM_SUM_TOLERANCE);
}

/* The model and emission checks smoothing and decoding share. */
static BMathStatus b_hmm_arguments_validate(const real64 *initial, const BMatrixNdConstf64 *transition, const BMatrixNdConstf64 *log_emissions,
                                            size_t workspace_count) {
  uint32      states = transition->rows;
  size_t      required;
  size_t      step;
  uint32      state;
  BMathStatus status;

  status = blaze_hmm_workspace_count_get(log_emissions->rows, states, 0, &required);

  if (status != BMS_SUCCESS ||
      !b_hmm_matrix_is_valid(transition->elements, states, transition->columns, transition->row_stride, transition->capacity) ||
      !b_hmm_matrix_is_valid(log_emissions->elements, log_emissions->rows, log_emissions->columns, log_emissions->row_stride,
                             log_emissions->capacity)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (transition->columns != states || log_emissions->columns != states) {
    return BMS_SHAPE_MISMATCH;
  }

  if (workspace_count < required) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  if (!b_hmm_is_distribution(initial, states)) {
    return BMS_INVALID_ARGUMENT;
  }

  for (state = 0; state < states; state++) {
    if (!b_hmm_is_distribution(transition->elements + ((size_t)state * transition->row_stride), states)) {
      return BMS_INVALID_ARGUMENT;
    }
  }

  /* A log likelihood is a number or minus infinity. */
  for (step = 0; step < log_emissions->rows; step++) {
    for (state = 0; state < states; state++) {
      real64 value = log_emissions->elements[(step * log_emissions->row_stride) + state];

      if (blaze_numerics_is_nanf64(value) || value >= BLAZE_NUMERICS_INFINITY_F64) {
        return BMS_INVALID_ARGUMENT;
      }
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_hmm_workspace_count_get(size_t steps, uint32 states, uint32 symbols, size_t *out_count) {
  size_t pass;

  NEXUS_PROGRAM_PRECONDITION(out_count != NULL, "%s", "count output must not be NULL");

  if (steps == 0 || states == 0 || steps > B_HMM_STEP_LIMIT || states > B_HMM_STATE_LIMIT || symbols > B_HMM_STATE_LIMIT ||
      steps > B_HMM_STEP_LIMIT / states) {
    return BMS_INVALID_ARGUMENT;
  }

  /* Forward values, scaled emissions, a scale per step and three state vectors; decoding fits in this too. */
  pass = ((size_t)2 * steps * states) + steps + ((size_t)3 * states) + ((size_t)states * states);

  if (symbols == 0) {
    *out_count = pass;
  } else {
    /* Fitting adds the log emissions, the posteriors and the running counts. */
    *out_count = pass + ((size_t)2 * steps * states) + ((size_t)states * states) + states + ((size_t)states * symbols);
  }

  return BMS_SUCCESS;
}

/* Forward-backward on checked arguments. */
static BMathStatus b_hmm_passes_run(const real64 *initial, const BMatrixNdConstf64 *transition, const BMatrixNdConstf64 *log_emissions,
                                    BMatrixNdf64 *out_posteriors, real64 *transition_counts, real64 *workspace, real64 *out_log_likelihood) {
  uint32  states    = transition->rows;
  size_t  steps     = log_emissions->rows;
  real64 *forward   = workspace;
  real64 *emissions = forward + (steps * states);
  real64 *scales    = emissions + (steps * states);
  real64 *backward  = scales + steps;
  real64 *weighted  = backward + states;
  real64  total     = 0;
  size_t  step;
  uint32  state;
  uint32  next;

  for (step = 0; step < steps; step++) {
    const real64 *logs    = log_emissions->elements + (step * log_emissions->row_stride);
    real64       *current = forward + (step * states);
    real64       *emitted = emissions + (step * states);
    real64        largest = -BLAZE_NUMERICS_INFINITY_F64;
    real64        scale;

    for (state = 0; state < states; state++) {
      largest = blaze_numerics_fmaxf64(largest, logs[state]);
    }

    if (!(largest > -BLAZE_NUMERICS_INFINITY_F64)) {
      return BMS_NONFINITE;
    }

    for (state = 0; state < states; state++) {
      emitted[state] = blaze_numerics_expf64(logs[state] - largest);
    }

    if (step == 0) {
      nexus_memory_bytes_copy(initial, current, states * NEXUS_SIZEOF(real64));
    } else {
      const real64 *before = current - states;

      nexus_memory_bytes_clear(current, states * NEXUS_SIZEOF(real64));

      /* Each previous state spreads its probability along its row. */
      for (state = 0; state < states; state++) {
        blaze_kernel_add_scaledf64(before[state], transition->elements + ((size_t)state * transition->row_stride), current, states);
      }
    }

    for (state = 0; state < states; state++) {
      current[state] *= emitted[state];
    }

    scale = blaze_kernel_sumf64(current, states);

    if (!(scale > 0)) {
      return BMS_NONFINITE;
    }

    for (state = 0; state < states; state++) {
      current[state] /= scale;
    }

    scales[step] = scale;
    total += blaze_numerics_logf64(scale) + largest;
  }

  *out_log_likelihood = total;

  if (out_posteriors == NULL && transition_counts == NULL) {
    return BMS_SUCCESS;
  }

  for (state = 0; state < states; state++) {
    backward[state] = 1;
  }

  for (step = steps; step > 0; step--) {
    const real64 *current = forward + ((step - 1U) * states);

    if (step < steps) {
      const real64 *emitted = emissions + (step * states);

      /* weighted = next emissions times next backward values, over the next scale. */
      for (next = 0; next < states; next++) {
        weighted[next] = emitted[next] * backward[next] / scales[step];
      }

      for (state = 0; state < states; state++) {
        const real64 *row = transition->elements + ((size_t)state * transition->row_stride);

        backward[state] = blaze_kernel_dotf64(row, weighted, states);

        if (transition_counts != NULL) {
          real64 *counts = transition_counts + ((size_t)state * states);

          for (next = 0; next < states; next++) {
            counts[next] += current[state] * row[next] * weighted[next];
          }
        }
      }
    }

    if (out_posteriors != NULL) {
      real64 *posterior = out_posteriors->elements + ((step - 1U) * out_posteriors->row_stride);

      for (state = 0; state < states; state++) {
        posterior[state] = current[state] * backward[state];
      }
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_hmm_smooth(const real64 *initial, const BMatrixNdConstf64 *transition, const BMatrixNdConstf64 *log_emissions,
                             BMatrixNdf64 *out_posteriors, real64 *transition_counts, real64 *workspace, size_t workspace_count,
                             real64 *out_log_likelihood) {
  BMathStatus status;

  NEXUS_PROGRAM_PRECONDITION(initial != NULL && transition != NULL && log_emissions != NULL && workspace != NULL && out_log_likelihood != NULL, "%s",
                             "smoothing arguments must not be NULL");

  status = b_hmm_arguments_validate(initial, transition, log_emissions, workspace_count);

  if (status != BMS_SUCCESS) {
    return status;
  }

  if (out_posteriors != NULL && (out_posteriors->rows != log_emissions->rows || out_posteriors->columns != transition->rows ||
                                 !b_hmm_matrix_is_valid(out_posteriors->elements, out_posteriors->rows, out_posteriors->columns,
                                                        out_posteriors->row_stride, out_posteriors->capacity))) {
    return BMS_SHAPE_MISMATCH;
  }

  return b_hmm_passes_run(initial, transition, log_emissions, out_posteriors, transition_counts, workspace, out_log_likelihood);
}

BMathStatus blaze_hmm_decode(const real64 *initial, const BMatrixNdConstf64 *transition, const BMatrixNdConstf64 *log_emissions, uint32 *out_path,
                             real64 *workspace, size_t workspace_count, real64 *out_log_probability) {
  uint32      states;
  size_t      steps;
  size_t      step;
  uint32      state;
  uint32      from;
  uint32      best;
  real64     *moves;
  real64     *previous;
  real64     *current;
  uint32     *back;
  BMathStatus status;

  NEXUS_PROGRAM_PRECONDITION(initial != NULL && transition != NULL && log_emissions != NULL && out_path != NULL && workspace != NULL &&
                                 out_log_probability != NULL,
                             "%s", "decoding arguments must not be NULL");

  status = b_hmm_arguments_validate(initial, transition, log_emissions, workspace_count);

  if (status != BMS_SUCCESS) {
    return status;
  }

  states   = transition->rows;
  steps    = log_emissions->rows;
  moves    = workspace;
  previous = moves + ((size_t)states * states);
  current  = previous + states;
  back     = (uint32 *)(void *)(current + states);

  /* Column j holds the logs of the moves into state j, so one scan per state is contiguous. */
  for (from = 0; from < states; from++) {
    for (state = 0; state < states; state++) {
      moves[((size_t)state * states) + from] = blaze_numerics_logf64(transition->elements[((size_t)from * transition->row_stride) + state]);
    }
  }

  for (state = 0; state < states; state++) {
    previous[state] = blaze_numerics_logf64(initial[state]) + log_emissions->elements[state];
  }

  for (step = 1; step < steps; step++) {
    const real64 *logs = log_emissions->elements + (step * log_emissions->row_stride);

    for (state = 0; state < states; state++) {
      const real64 *into    = moves + ((size_t)state * states);
      real64        highest = previous[0] + into[0];

      best = 0;

      for (from = 1; from < states; from++) {
        real64 value = previous[from] + into[from];

        if (value > highest) {
          highest = value;
          best    = from;
        }
      }

      current[state]                       = highest + logs[state];
      back[((step - 1U) * states) + state] = best;
    }

    nexus_memory_bytes_copy(current, previous, states * NEXUS_SIZEOF(real64));
  }

  best = 0;

  for (state = 1; state < states; state++) {
    if (previous[state] > previous[best]) {
      best = state;
    }
  }

  if (!blaze_numerics_is_finitef64(previous[best])) {
    return BMS_NONFINITE;
  }

  *out_log_probability = previous[best];
  out_path[steps - 1U] = best;

  for (step = steps - 1U; step > 0; step--) {
    best                = back[((step - 1U) * states) + best];
    out_path[step - 1U] = best;
  }

  return BMS_SUCCESS;
}

/* counts normalized into probabilities; a row nothing reached stays as it was. */
static void b_hmm_row_normalize(const real64 *counts, real64 *out, uint32 count) {
  real64 total = blaze_kernel_sumf64(counts, count);
  uint32 index;

  if (total > 0) {
    for (index = 0; index < count; index++) {
      out[index] = counts[index] / total;
    }
  }
}

BMathStatus blaze_hmm_fit(const uint32 *symbols, const size_t *sequence_lengths, size_t sequence_count, real64 tolerance, uint32 maximum_iterations,
                          real64 *initial, BMatrixNdf64 *transition, BMatrixNdf64 *emission, real64 *workspace, size_t workspace_count,
                          BHmmResult *out_result) {
  BMatrixNdConstf64 moves;
  BMatrixNdConstf64 logs_view;
  BMatrixNdf64      posteriors;
  uint32            states;
  uint32            alphabet;
  size_t            longest = 0;
  size_t            total   = 0;
  size_t            required;
  size_t            pass_count;
  size_t            sequence;
  size_t            step;
  size_t            offset;
  uint32            state;
  uint32            symbol;
  real64           *logs;
  real64           *shares;
  real64           *transition_counts;
  real64           *initial_counts;
  real64           *emission_counts;
  real64           *pass;
  real64            previous = -BLAZE_NUMERICS_INFINITY_F64;
  BMathStatus       status;

  NEXUS_PROGRAM_PRECONDITION(symbols != NULL && sequence_lengths != NULL && initial != NULL && transition != NULL && emission != NULL &&
                                 workspace != NULL && out_result != NULL,
                             "%s", "fitting arguments must not be NULL");

  states   = transition->rows;
  alphabet = emission->columns;

  if (sequence_count == 0 || !(tolerance >= 0) || maximum_iterations == 0 || alphabet == 0 ||
      !b_hmm_matrix_is_valid(transition->elements, states, transition->columns, transition->row_stride, transition->capacity) ||
      !b_hmm_matrix_is_valid(emission->elements, emission->rows, alphabet, emission->row_stride, emission->capacity)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (transition->columns != states || emission->rows != states) {
    return BMS_SHAPE_MISMATCH;
  }

  for (sequence = 0; sequence < sequence_count; sequence++) {
    if (sequence_lengths[sequence] == 0 || sequence_lengths[sequence] > B_HMM_STEP_LIMIT - total) {
      return BMS_INVALID_ARGUMENT;
    }

    total += sequence_lengths[sequence];
    longest = sequence_lengths[sequence] > longest ? sequence_lengths[sequence] : longest;
  }

  status = blaze_hmm_workspace_count_get(longest, states, alphabet, &required);

  if (status == BMS_SUCCESS) {
    status = blaze_hmm_workspace_count_get(longest, states, 0, &pass_count);
  }

  if (status != BMS_SUCCESS) {
    return status;
  }

  if (workspace_count < required) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  for (step = 0; step < total; step++) {
    if (symbols[step] >= alphabet) {
      return BMS_INVALID_ARGUMENT;
    }
  }

  if (!b_hmm_is_distribution(initial, states)) {
    return BMS_INVALID_ARGUMENT;
  }

  for (state = 0; state < states; state++) {
    if (!b_hmm_is_distribution(transition->elements + ((size_t)state * transition->row_stride), states) ||
        !b_hmm_is_distribution(emission->elements + ((size_t)state * emission->row_stride), alphabet)) {
      return BMS_INVALID_ARGUMENT;
    }
  }

  pass              = workspace;
  logs              = pass + pass_count;
  shares            = logs + (longest * states);
  transition_counts = shares + (longest * states);
  initial_counts    = transition_counts + ((size_t)states * states);
  emission_counts   = initial_counts + states;

  status = blaze_matrixndf64_const_view_make(transition->elements, states, states, transition->row_stride, transition->capacity, &moves);

  if (status != BMS_SUCCESS) {
    return status;
  }

  for (out_result->iterations = 0;; out_result->iterations++) {
    real64 likelihood = 0;

    nexus_memory_bytes_clear(transition_counts, (((size_t)states * states) + states + ((size_t)states * alphabet)) * NEXUS_SIZEOF(real64));

    for (sequence = 0, offset = 0; sequence < sequence_count; offset += sequence_lengths[sequence], sequence++) {
      uint32 length = (uint32)sequence_lengths[sequence];
      real64 part;

      for (step = 0; step < length; step++) {
        for (state = 0; state < states; state++) {
          logs[(step * states) + state] = blaze_numerics_logf64(emission->elements[((size_t)state * emission->row_stride) + symbols[offset + step]]);
        }
      }

      status = blaze_matrixndf64_const_view_make(logs, length, states, states, (size_t)length * states, &logs_view);

      if (status == BMS_SUCCESS) {
        status = blaze_matrixndf64_view_make(shares, length, states, states, (size_t)length * states, &posteriors);
      }

      if (status == BMS_SUCCESS) {
        status = b_hmm_passes_run(initial, &moves, &logs_view, &posteriors, transition_counts, pass, &part);
      }

      if (status != BMS_SUCCESS) {
        return status;
      }

      likelihood += part;

      for (state = 0; state < states; state++) {
        initial_counts[state] += shares[state];
      }

      for (step = 0; step < length; step++) {
        symbol = symbols[offset + step];

        for (state = 0; state < states; state++) {
          emission_counts[((size_t)state * alphabet) + symbol] += shares[(step * states) + state];
        }
      }
    }

    out_result->log_likelihood = likelihood;

    if (likelihood - previous <= tolerance) {
      return BMS_SUCCESS;
    }

    if (out_result->iterations >= maximum_iterations) {
      return BMS_LIMIT;
    }

    previous = likelihood;
    b_hmm_row_normalize(initial_counts, initial, states);

    for (state = 0; state < states; state++) {
      b_hmm_row_normalize(transition_counts + ((size_t)state * states), transition->elements + ((size_t)state * transition->row_stride), states);
      b_hmm_row_normalize(emission_counts + ((size_t)state * alphabet), emission->elements + ((size_t)state * emission->row_stride), alphabet);
    }
  }
}
