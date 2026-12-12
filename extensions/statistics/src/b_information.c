#include <nexus.h>

#include <blaze.h>

#include "../blaze_statistics.h"

/* The sum of the weights, or 0 when they are not a distribution. */
static real64 b_information_total(const real64 *weights, size_t count) {
  real64 total = 0;
  size_t index;

  for (index = 0; index < count; index++) {
    if (!(weights[index] >= 0) || !blaze_numerics_is_finitef64(weights[index])) {
      return 0;
    }

    total += weights[index];
  }

  return blaze_numerics_is_finitef64(total) ? total : 0;
}

/* Sum of p log(p / q) over normalized weights, infinite where q lacks what p has. */
static real64 b_information_relative(const real64 *first, real64 first_total, const real64 *second, real64 second_total, size_t count) {
  real64 sum = 0;
  size_t index;

  for (index = 0; index < count; index++) {
    real64 share = first[index] / first_total;

    if (share > 0) {
      if (second[index] <= 0) {
        return BLAZE_NUMERICS_INFINITY_F64;
      }

      sum += share * blaze_numerics_logf64(share / (second[index] / second_total));
    }
  }

  return sum;
}

BMathStatus blaze_information_entropy_compute(const real64 *weights, size_t count, real64 *out) {
  real64 total;
  real64 sum = 0;
  size_t index;

  NEXUS_PROGRAM_PRECONDITION(weights != NULL && out != NULL, "%s", "entropy arguments must not be NULL");

  total = b_information_total(weights, count);

  if (!(total > 0)) {
    return BMS_INVALID_ARGUMENT;
  }

  for (index = 0; index < count; index++) {
    real64 share = weights[index] / total;

    if (share > 0) {
      sum -= share * blaze_numerics_logf64(share);
    }
  }

  *out = sum;

  return BMS_SUCCESS;
}

BMathStatus blaze_information_cross_entropy_compute(const real64 *first, const real64 *second, size_t count, real64 *out) {
  real64 first_total;
  real64 second_total;
  real64 sum = 0;
  size_t index;

  NEXUS_PROGRAM_PRECONDITION(first != NULL && second != NULL && out != NULL, "%s", "cross entropy arguments must not be NULL");

  first_total  = b_information_total(first, count);
  second_total = b_information_total(second, count);

  if (!(first_total > 0) || !(second_total > 0)) {
    return BMS_INVALID_ARGUMENT;
  }

  for (index = 0; index < count; index++) {
    real64 share = first[index] / first_total;

    if (share > 0) {
      if (second[index] <= 0) {
        sum = BLAZE_NUMERICS_INFINITY_F64;
        break;
      }

      sum -= share * blaze_numerics_logf64(second[index] / second_total);
    }
  }

  *out = sum;

  return BMS_SUCCESS;
}

BMathStatus blaze_information_kl_divergence_compute(const real64 *first, const real64 *second, size_t count, real64 *out) {
  real64 first_total;
  real64 second_total;

  NEXUS_PROGRAM_PRECONDITION(first != NULL && second != NULL && out != NULL, "%s", "divergence arguments must not be NULL");

  first_total  = b_information_total(first, count);
  second_total = b_information_total(second, count);

  if (!(first_total > 0) || !(second_total > 0)) {
    return BMS_INVALID_ARGUMENT;
  }

  /* Never negative in exact arithmetic; rounding can put it just below. */
  *out = blaze_numerics_fmaxf64(0, b_information_relative(first, first_total, second, second_total, count));

  return BMS_SUCCESS;
}

BMathStatus blaze_information_js_divergence_compute(const real64 *first, const real64 *second, size_t count, real64 *out) {
  real64 first_total;
  real64 second_total;
  real64 sum = 0;
  size_t index;

  NEXUS_PROGRAM_PRECONDITION(first != NULL && second != NULL && out != NULL, "%s", "divergence arguments must not be NULL");

  first_total  = b_information_total(first, count);
  second_total = b_information_total(second, count);

  if (!(first_total > 0) || !(second_total > 0)) {
    return BMS_INVALID_ARGUMENT;
  }

  for (index = 0; index < count; index++) {
    real64 share = first[index] / first_total;
    real64 other = second[index] / second_total;
    real64 mean  = 0.5 * (share + other);

    if (share > 0) {
      sum += 0.5 * share * blaze_numerics_logf64(share / mean);
    }

    if (other > 0) {
      sum += 0.5 * other * blaze_numerics_logf64(other / mean);
    }
  }

  *out = blaze_numerics_fmaxf64(0, sum);

  return BMS_SUCCESS;
}

BMathStatus blaze_information_mutual_compute(const BMatrixNdConstf64 *joint, real64 *workspace, size_t workspace_count, real64 *out) {
  real64 *row_totals;
  real64 *column_totals;
  real64  total = 0;
  real64  sum   = 0;
  size_t  span;
  uint32  row;
  uint32  column;

  NEXUS_PROGRAM_PRECONDITION(joint != NULL && workspace != NULL && out != NULL, "%s", "mutual information arguments must not be NULL");

  if (!blaze_matrixnd_layout_validate(joint->elements, joint->rows, joint->columns, joint->row_stride, joint->capacity, NEXUS_SIZEOF(real64),
                                      &span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (workspace_count < (size_t)joint->rows + joint->columns) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  row_totals    = workspace;
  column_totals = workspace + joint->rows;
  nexus_memory_bytes_clear(workspace, ((size_t)joint->rows + joint->columns) * NEXUS_SIZEOF(real64));

  for (row = 0; row < joint->rows; row++) {
    for (column = 0; column < joint->columns; column++) {
      real64 value = joint->elements[((size_t)row * joint->row_stride) + column];

      if (!(value >= 0) || !blaze_numerics_is_finitef64(value)) {
        return BMS_INVALID_ARGUMENT;
      }

      row_totals[row] += value;
      column_totals[column] += value;
      total += value;
    }
  }

  if (!(total > 0) || !blaze_numerics_is_finitef64(total)) {
    return BMS_INVALID_ARGUMENT;
  }

  for (row = 0; row < joint->rows; row++) {
    for (column = 0; column < joint->columns; column++) {
      real64 value = joint->elements[((size_t)row * joint->row_stride) + column];

      if (value > 0) {
        sum += value / total * blaze_numerics_logf64(value / row_totals[row] * (total / column_totals[column]));
      }
    }
  }

  *out = blaze_numerics_fmaxf64(0, sum);

  return BMS_SUCCESS;
}
