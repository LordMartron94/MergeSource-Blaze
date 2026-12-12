#include <nexus.h>

#include <blaze.h>

#include "../blaze_processes.h"

#define B_SEMIMARKOV_SUM_TOLERANCE 1.0e-9

BMathStatus blaze_semimarkov_workspace_count_get(uint32 states, size_t *out_count) {
  size_t      chain;
  BMathStatus status;

  NEXUS_PROGRAM_PRECONDITION(out_count != NULL, "%s", "count output must not be NULL");

  status = blaze_chain_workspace_count_get(states, &chain);

  if (status != BMS_SUCCESS) {
    return status;
  }

  /* The chain analysis, plus three matrices and a few arrays of our own. */
  *out_count = chain + (3U * (size_t)states * states) + (6U * (size_t)states);

  return BMS_SUCCESS;
}

BMathStatus blaze_semimarkov_stationary_compute(const BMatrixNdConstf64 *transition, const real64 *holding, real64 *workspace, size_t workspace_count,
                                                real64 *out) {
  real64      total = 0;
  uint32      state;
  BMathStatus status;

  NEXUS_PROGRAM_PRECONDITION(transition != NULL && holding != NULL && workspace != NULL && out != NULL, "%s",
                             "semi-Markov arguments must not be NULL");

  for (state = 0; state < transition->rows; state++) {
    if (!(holding[state] > 0) || !blaze_numerics_is_finitef64(holding[state])) {
      return BMS_INVALID_ARGUMENT;
    }
  }

  status = blaze_chain_stationary_compute(transition, workspace, workspace_count, out);

  if (status != BMS_SUCCESS) {
    return status;
  }

  for (state = 0; state < transition->rows; state++) {
    out[state] *= holding[state];
    total += out[state];
  }

  for (state = 0; state < transition->rows; state++) {
    out[state] /= total;
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_semimarkov_hitting_compute(const BMatrixNdConstf64 *transition, const real64 *holding, const boolean *targets, real64 *workspace,
                                             size_t workspace_count, real64 *probabilities, real64 *times) {
  BMatrixNdConstf64 matrix;
  BMatrixNdConstf64 source;
  BMatrixNdf64      solution;
  uint32           *members;
  real64           *system;
  real64           *right;
  real64           *solver;
  size_t            needed;
  size_t            solver_count;
  uint32            states;
  uint32            count = 0;
  uint32            row;
  uint32            column;
  BMathStatus       status;

  NEXUS_PROGRAM_PRECONDITION(transition != NULL && holding != NULL && targets != NULL && workspace != NULL && probabilities != NULL && times != NULL,
                             "%s", "semi-Markov arguments must not be NULL");

  states = transition->rows;
  status = blaze_semimarkov_workspace_count_get(states, &needed);

  if (status != BMS_SUCCESS || workspace_count < needed) {
    return status != BMS_SUCCESS ? status : BMS_WORKSPACE_TOO_SMALL;
  }

  for (row = 0; row < states; row++) {
    if (!(holding[row] >= 0)) {
      return BMS_INVALID_ARGUMENT;
    }
  }

  /* The chain says which states are certain to reach the target (finite step counts). */
  status = blaze_chain_hitting_compute(transition, targets, workspace, workspace_count, probabilities, times);

  if (status != BMS_SUCCESS) {
    return status;
  }

  members = (uint32 *)(void *)workspace;
  system  = workspace + states;
  right   = system + ((size_t)states * states);
  solver  = right + states;

  for (row = 0; row < states; row++) {
    if (targets[row] || !blaze_numerics_is_finitef64(times[row])) {
      continue;
    }

    if (!blaze_numerics_is_finitef64(holding[row])) {
      return BMS_INVALID_ARGUMENT;
    }

    members[count] = row;
    count++;
  }

  if (count == 0) {
    return BMS_SUCCESS;
  }

  for (row = 0; row < count; row++) {
    for (column = 0; column < count; column++) {
      system[((size_t)row * count) + column] =
          (row == column ? 1 : 0) - transition->elements[((size_t)members[row] * transition->row_stride) + members[column]];
    }

    right[row] = holding[members[row]];
  }

  status = blaze_matrixndf64_workspace_count_get(count, 1U, &solver_count);

  if (status == BMS_SUCCESS) {
    status = blaze_matrixndf64_const_view_make(system, count, count, count, (size_t)count * count, &matrix);
  }

  if (status == BMS_SUCCESS) {
    status = blaze_matrixndf64_const_view_make(right, count, 1U, 1U, count, &source);
  }

  if (status == BMS_SUCCESS) {
    status = blaze_matrixndf64_view_make(right, count, 1U, 1U, count, &solution);
  }

  if (status == BMS_SUCCESS) {
    status = blaze_matrixndf64_solve(&matrix, &source, &solution, solver, solver_count);
  }

  if (status != BMS_SUCCESS) {
    return status;
  }

  for (row = 0; row < count; row++) {
    times[members[row]] = right[row];
  }

  return BMS_SUCCESS;
}

static boolean b_semimarkov_rows_are_distributions(const BMatrixNdConstf64 *matrix) {
  size_t span;
  uint32 row;
  uint32 column;

  if (!blaze_matrixnd_layout_validate(matrix->elements, matrix->rows, matrix->columns, matrix->row_stride, matrix->capacity, NEXUS_SIZEOF(real64),
                                      &span)) {
    return FALSE;
  }

  for (row = 0; row < matrix->rows; row++) {
    real64 total = 0;

    for (column = 0; column < matrix->columns; column++) {
      real64 value = matrix->elements[((size_t)row * matrix->row_stride) + column];

      if (!(value >= 0)) {
        return FALSE;
      }

      total += value;
    }

    if (!(blaze_numerics_fabsf64(total - 1) <= B_SEMIMARKOV_SUM_TOLERANCE)) {
      return FALSE;
    }
  }

  return TRUE;
}

BMathStatus blaze_semimarkov_occupancy_compute(const BMatrixNdConstf64 *transition, const BMatrixNdConstf64 *sojourn, const real64 *initial,
                                               uint32 horizon, real64 *workspace, size_t workspace_count, BMatrixNdf64 *occupancy) {
  real64 *entries;  /* per step and state, the probability of a stay starting */
  real64 *survival; /* per state, the probability that a stay is longer than k */
  real64 *leaving;
  size_t  longest;
  size_t  needed;
  size_t  stay;
  uint32  states;
  uint32  step;
  uint32  state;

  NEXUS_PROGRAM_PRECONDITION(transition != NULL && sojourn != NULL && initial != NULL && workspace != NULL && occupancy != NULL, "%s",
                             "semi-Markov arguments must not be NULL");

  states  = transition->rows;
  longest = sojourn->columns;

  if (transition->columns != states || sojourn->rows != states || horizon == 0xFFFFFFFFU || !b_semimarkov_rows_are_distributions(transition) ||
      !b_semimarkov_rows_are_distributions(sojourn) || occupancy->elements == NULL || occupancy->rows != horizon + 1U ||
      occupancy->columns != states || occupancy->row_stride < states) {
    return BMS_INVALID_ARGUMENT;
  }

  needed = (((size_t)horizon + 1U) * states) + ((size_t)states * (longest + 1U));

  if (workspace_count < needed) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  entries  = workspace;
  survival = entries + (((size_t)horizon + 1U) * states);
  leaving  = survival + ((size_t)states * longest);

  for (state = 0; state < states; state++) {
    real64 beyond = 0;

    for (stay = longest; stay > 0; stay--) {
      /* A stay of more than stay - 1 steps: all durations from stay up. */
      beyond += sojourn->elements[((size_t)state * sojourn->row_stride) + stay - 1U];
      survival[((size_t)state * longest) + stay - 1U] = beyond;
    }

    if (!(initial[state] >= 0)) {
      return BMS_INVALID_ARGUMENT;
    }

    entries[state] = initial[state];
  }

  for (step = 0; step <= horizon; step++) {
    real64 *now     = entries + ((size_t)step * states);
    real64 *present = occupancy->elements + ((size_t)step * occupancy->row_stride);

    if (step > 0) {
      /* Who leaves now entered some stay length ago, and moves on by the chain. */
      for (state = 0; state < states; state++) {
        real64 out = 0;

        for (stay = 1; stay <= longest && stay <= step; stay++) {
          out += entries[((size_t)(step - stay) * states) + state] * sojourn->elements[((size_t)state * sojourn->row_stride) + stay - 1U];
        }

        leaving[state] = out;
      }

      nexus_memory_bytes_clear(now, states * NEXUS_SIZEOF(real64));

      for (state = 0; state < states; state++) {
        blaze_kernel_add_scaledf64(leaving[state], transition->elements + ((size_t)state * transition->row_stride), now, states);
      }
    }

    for (state = 0; state < states; state++) {
      real64 here = 0;

      for (stay = 0; stay < longest && stay <= step; stay++) {
        here += entries[((size_t)(step - stay) * states) + state] * survival[((size_t)state * longest) + stay];
      }

      present[state] = here;
    }
  }

  return BMS_SUCCESS;
}
