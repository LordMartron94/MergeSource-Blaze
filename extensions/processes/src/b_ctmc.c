#include <nexus.h>

#include <blaze.h>

#include "../blaze_processes.h"

#define B_CTMC_ROW_TOLERANCE 1.0e-9

/* The largest rate times time of one uniformization step. */
#define B_CTMC_STEP_MASS 0.5

#define B_CTMC_ADVANCE_LIMIT 1.0e7

/* Poisson weight left out of a series; far below rounding. */
#define B_CTMC_TAIL 1.0e-18

/* The largest total rate out of a state, or -1 when the matrix is not a generator. */
static real64 b_ctmc_rate_get(const BMatrixNdConstf64 *generator) {
  real64 largest = 0;
  size_t span;
  uint32 row;
  uint32 column;

  if (generator->rows == 0 || generator->rows != generator->columns ||
      !blaze_matrixnd_layout_validate(generator->elements, generator->rows, generator->columns, generator->row_stride, generator->capacity,
                                      NEXUS_SIZEOF(real64), &span)) {
    return -1;
  }

  for (row = 0; row < generator->rows; row++) {
    const real64 *line  = generator->elements + ((size_t)row * generator->row_stride);
    real64        total = 0;
    real64        out   = 0;

    for (column = 0; column < generator->columns; column++) {
      if (!blaze_numerics_is_finitef64(line[column]) || (column != row && !(line[column] >= 0))) {
        return -1;
      }

      total += line[column];
      out += column != row ? line[column] : 0;
    }

    if (!(blaze_numerics_fabsf64(total) <= B_CTMC_ROW_TOLERANCE * blaze_numerics_fmaxf64(1, out))) {
      return -1;
    }

    largest = blaze_numerics_fmaxf64(largest, out);
  }

  return largest;
}

/* The uniformized chain I + Q / rate, its diagonal taken from the other entries so that rows sum to 1. */
static void b_ctmc_uniform_fill(const BMatrixNdConstf64 *generator, real64 rate, real64 *chain) {
  uint32 states = generator->rows;
  uint32 row;
  uint32 column;

  for (row = 0; row < states; row++) {
    const real64 *line   = generator->elements + ((size_t)row * generator->row_stride);
    real64       *target = chain + ((size_t)row * states);
    real64        out    = 0;

    for (column = 0; column < states; column++) {
      if (column != row) {
        target[column] = line[column] / rate;
        out += target[column];
      }
    }

    target[row] = blaze_numerics_fmaxf64(0, 1 - out);
  }
}

static BMathStatus b_ctmc_workspace_validate(uint32 states, size_t workspace_count) {
  size_t      needed;
  BMathStatus status = blaze_semimarkov_workspace_count_get(states, &needed);

  if (status != BMS_SUCCESS) {
    return status;
  }

  return workspace_count < needed ? BMS_WORKSPACE_TOO_SMALL : BMS_SUCCESS;
}

static boolean b_ctmc_output_is_valid(const BMatrixNdf64 *out, uint32 states) {
  return (boolean)(out->elements != NULL && out->rows == states && out->columns == states && out->row_stride >= states);
}

BMathStatus blaze_ctmc_embedded_compute(const BMatrixNdConstf64 *generator, BMatrixNdf64 *embedded, real64 *holding) {
  uint32 states;
  uint32 row;
  uint32 column;

  NEXUS_PROGRAM_PRECONDITION(generator != NULL && embedded != NULL && holding != NULL, "%s", "continuous time arguments must not be NULL");

  if (b_ctmc_rate_get(generator) < 0 || !b_ctmc_output_is_valid(embedded, generator->rows)) {
    return BMS_INVALID_ARGUMENT;
  }

  states = generator->rows;

  for (row = 0; row < states; row++) {
    const real64 *line   = generator->elements + ((size_t)row * generator->row_stride);
    real64       *target = embedded->elements + ((size_t)row * embedded->row_stride);
    real64        out    = 0;

    for (column = 0; column < states; column++) {
      out += column != row ? line[column] : 0;
    }

    for (column = 0; column < states; column++) {
      target[column] = column != row && out > 0 ? line[column] / out : 0;
    }

    if (!(out > 0)) {
      target[row] = 1;
    }

    holding[row] = out > 0 ? 1 / out : BLAZE_NUMERICS_INFINITY_F64;
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_ctmc_stationary_compute(const BMatrixNdConstf64 *generator, real64 *workspace, size_t workspace_count, real64 *out) {
  BMatrixNdConstf64 chain;
  real64            rate;
  size_t            elements;
  uint32            states;
  BMathStatus       status;

  NEXUS_PROGRAM_PRECONDITION(generator != NULL && workspace != NULL && out != NULL, "%s", "continuous time arguments must not be NULL");

  rate = b_ctmc_rate_get(generator);

  if (rate < 0) {
    return BMS_INVALID_ARGUMENT;
  }

  states = generator->rows;
  status = b_ctmc_workspace_validate(states, workspace_count);

  if (status != BMS_SUCCESS) {
    return status;
  }

  /* The uniformized chain has the same stationary distribution. */
  elements = (size_t)states * states;
  b_ctmc_uniform_fill(generator, rate > 0 ? rate : 1, workspace);
  status = blaze_matrixndf64_const_view_make(workspace, states, states, states, elements, &chain);

  if (status != BMS_SUCCESS) {
    return status;
  }

  return blaze_chain_stationary_compute(&chain, workspace + elements, workspace_count - elements, out);
}

BMathStatus blaze_ctmc_transition_compute(const BMatrixNdConstf64 *generator, real64 time, real64 *workspace, size_t workspace_count,
                                          BMatrixNdf64 *out) {
  real64     *chain;
  real64     *power;
  real64     *next;
  real64     *sum;
  real64      rate;
  real64      mass;
  real64      weight;
  real64      left;
  size_t      elements;
  size_t      index;
  uint32      states;
  uint32      halvings = 0;
  uint32      term;
  uint32      row;
  BMathStatus status;

  NEXUS_PROGRAM_PRECONDITION(generator != NULL && workspace != NULL && out != NULL, "%s", "continuous time arguments must not be NULL");

  rate = b_ctmc_rate_get(generator);

  if (rate < 0 || !(time >= 0) || !blaze_numerics_is_finitef64(rate * time) || !b_ctmc_output_is_valid(out, generator->rows)) {
    return BMS_INVALID_ARGUMENT;
  }

  states = generator->rows;
  status = b_ctmc_workspace_validate(states, workspace_count);

  if (status != BMS_SUCCESS) {
    return status;
  }

  elements = (size_t)states * states;
  chain    = workspace;
  power    = chain + elements;
  next     = power + elements;
  sum      = next + elements;
  mass     = rate * time;

  while (mass > B_CTMC_STEP_MASS) {
    mass *= 0.5;
    halvings++;
  }

  b_ctmc_uniform_fill(generator, rate > 0 ? rate : 1, chain);
  nexus_memory_bytes_clear(power, elements * NEXUS_SIZEOF(real64));

  for (row = 0; row < states; row++) {
    power[((size_t)row * states) + row] = 1;
  }

  weight = blaze_numerics_expf64(-mass);
  left   = 1 - weight;

  for (index = 0; index < elements; index++) {
    sum[index] = weight * power[index];
  }

  for (term = 1; term < 64U && left > B_CTMC_TAIL; term++) {
    real64 *swap;

    blaze_kernel_matrix_multiplyf64(power, states, chain, states, next, states, states, states, states, NULL);
    swap  = power;
    power = next;
    next  = swap;
    weight *= mass / (real64)term;
    left -= weight;
    blaze_kernel_add_scaledf64(weight, power, sum, elements);

    if (weight < B_CTMC_TAIL) {
      break;
    }
  }

  for (; halvings > 0; halvings--) {
    real64 *swap;

    blaze_kernel_matrix_multiplyf64(sum, states, sum, states, next, states, states, states, states, NULL);
    swap = sum;
    sum  = next;
    next = swap;

    /* Keep the rows summing to 1, or the error would double with every squaring. */
    for (row = 0; row < states; row++) {
      real64 *line  = sum + ((size_t)row * states);
      real64  total = blaze_kernel_sumf64(line, states);
      uint32  column;

      for (column = 0; column < states; column++) {
        line[column] /= total;
      }
    }
  }

  for (row = 0; row < states; row++) {
    real64 *target = out->elements + ((size_t)row * out->row_stride);
    real64  total  = blaze_kernel_sumf64(sum + ((size_t)row * states), states);
    uint32  column;

    for (column = 0; column < states; column++) {
      target[column] = sum[((size_t)row * states) + column] / total;
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_ctmc_distribution_advance(const BMatrixNdConstf64 *generator, real64 *distribution, real64 time, real64 *workspace,
                                            size_t workspace_count) {
  real64     *chain;
  real64     *term;
  real64     *next;
  real64     *sum;
  real64      rate;
  real64      mass;
  size_t      elements;
  uint32      states;
  uint32      pieces;
  uint32      state;
  BMathStatus status;

  NEXUS_PROGRAM_PRECONDITION(generator != NULL && distribution != NULL && workspace != NULL, "%s", "continuous time arguments must not be NULL");

  rate = b_ctmc_rate_get(generator);

  if (rate < 0 || !(time >= 0) || !blaze_numerics_is_finitef64(rate * time)) {
    return BMS_INVALID_ARGUMENT;
  }

  states = generator->rows;
  status = b_ctmc_workspace_validate(states, workspace_count);

  if (status != BMS_SUCCESS) {
    return status;
  }

  if (rate * time > B_CTMC_ADVANCE_LIMIT) {
    return BMS_LIMIT;
  }

  elements = (size_t)states * states;
  chain    = workspace;
  term     = chain + elements;
  next     = term + states;
  sum      = next + states;

  /* Pieces small enough that exp(-rate * step) does not underflow. */
  pieces = (uint32)((rate * time) / 32.0) + 1U;
  mass   = rate * time / (real64)pieces;
  b_ctmc_uniform_fill(generator, rate > 0 ? rate : 1, chain);

  for (; pieces > 0; pieces--) {
    real64 weight = blaze_numerics_expf64(-mass);
    real64 total  = 0;
    uint32 order;

    for (state = 0; state < states; state++) {
      term[state] = distribution[state];
      sum[state]  = weight * distribution[state];
    }

    /* The terms past the mode shrink fast; stop once they no longer count. */
    for (order = 1; order < 256U; order++) {
      nexus_memory_bytes_clear(next, states * NEXUS_SIZEOF(real64));

      for (state = 0; state < states; state++) {
        blaze_kernel_add_scaledf64(term[state], chain + ((size_t)state * states), next, states);
      }

      nexus_memory_bytes_copy(next, term, states * NEXUS_SIZEOF(real64));
      weight *= mass / (real64)order;
      blaze_kernel_add_scaledf64(weight, term, sum, states);

      if ((real64)order > mass && weight < B_CTMC_TAIL) {
        break;
      }
    }

    for (state = 0; state < states; state++) {
      total += sum[state];
    }

    /* Uniformization keeps the total; dividing by it removes the drift of rounding. */
    {
      real64 before = blaze_kernel_sumf64(distribution, states);

      for (state = 0; state < states; state++) {
        distribution[state] = total > 0 ? sum[state] * (before / total) : 0;
      }
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_ctmc_path_sample(const BMatrixNdConstf64 *generator, uint32 start, real64 until, uint64 *random, uint32 *states, real64 *times,
                                   size_t capacity, size_t *count) {
  real64 clock  = 0;
  size_t length = 1;
  uint32 at     = start;

  NEXUS_PROGRAM_PRECONDITION(generator != NULL && random != NULL && states != NULL && times != NULL && count != NULL, "%s",
                             "continuous time arguments must not be NULL");

  if (b_ctmc_rate_get(generator) < 0 || start >= generator->rows || !(until >= 0) || capacity == 0) {
    return BMS_INVALID_ARGUMENT;
  }

  states[0] = start;
  times[0]  = 0;

  for (;;) {
    const real64 *line = generator->elements + ((size_t)at * generator->row_stride);
    real64        out  = 0;
    real64        draw;
    real64        seen = 0;
    uint32        next = at;
    uint32        column;

    for (column = 0; column < generator->columns; column++) {
      out += column != at ? line[column] : 0;
    }

    if (!(out > 0)) {
      break;
    }

    /* 1 - u lies in (0, 1], so its logarithm is finite. */
    clock -= blaze_numerics_logf64(1 - nexus_random_real64_from_uint64(nexus_random_splitmix64_next(random))) / out;

    if (clock > until) {
      break;
    }

    if (length == capacity) {
      *count = length;
      return BMS_LIMIT;
    }

    draw = nexus_random_real64_from_uint64(nexus_random_splitmix64_next(random)) * out;

    for (column = 0; column < generator->columns; column++) {
      if (column == at || !(line[column] > 0)) {
        continue;
      }

      next = column;
      seen += line[column];

      if (draw < seen) {
        break;
      }
    }

    at             = next;
    states[length] = at;
    times[length]  = clock;
    length++;
  }

  *count = length;

  return BMS_SUCCESS;
}
