#include <nexus.h>

#include "../blaze.h"
#include "./b_internal.h"

/*
Summary: validate a strided span without overflowing any size or address arithmetic.
*/
boolean b_matrixnd_layout_validate(const void *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity, size_t scalar_size,
                                   size_t *out_span) {
  size_t count;
  size_t address;

  if (elements == NULL || rows == 0 || columns == 0 || row_stride < columns || capacity < columns || capacity > (size_t)-1 / scalar_size) {
    return FALSE;
  }

  if ((size_t)(rows - 1U) > (capacity - columns) / row_stride) {
    return FALSE;
  }

  count     = ((size_t)(rows - 1U) * row_stride) + columns;
  *out_span = count * scalar_size;
  address   = (size_t)elements;

  return *out_span <= (size_t)-1 - address;
}

/*
Summary: compare native address spans without adding a potentially wrapping end.
*/
boolean b_matrixnd_ranges_overlap(const void *first, size_t first_bytes, const void *second, size_t second_bytes) {
  size_t first_address;
  size_t second_address;

  if (first_bytes == 0 || second_bytes == 0) {
    return FALSE;
  }

  first_address  = (size_t)first;
  second_address = (size_t)second;

  return first_address <= second_address ? second_address - first_address < first_bytes : first_address - second_address < second_bytes;
}

static BMathStatus b_matrixnd_input_validatef32(const real32 *elements, uint32 rows, uint32 columns, size_t stride, size_t capacity,
                                                size_t *out_span) {
  uint32 row;
  uint32 column;

  if (!b_matrixnd_layout_validate(elements, rows, columns, stride, capacity, NEXUS_SIZEOF(real32), out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  for (row = 0; row < rows; row++) {
    for (column = 0; column < columns; column++) {
      if (!blaze_numerics_is_finitef32(elements[((size_t)row * stride) + column])) {
        return BMS_NONFINITE;
      }
    }
  }

  return BMS_SUCCESS;
}

/*
Summary: applies one scaled Householder reflector without overflowing its dot product.
*/
static BMathStatus b_matrixnd_reflector_applyf32(const real32 *factor, uint32 rows, size_t factor_stride, uint32 index, real32 tau, real32 *right,
                                                 uint32 right_columns, size_t right_stride) {
  uint32 row;
  uint32 column;
  real32 scale;
  real32 dot;
  real32 coefficient;
  real32 value;

  if (tau == 0) {
    return BMS_SUCCESS;
  }

  for (column = 0; column < right_columns; column++) {
    scale = 0;

    for (row = index; row < rows; row++) {
      scale = blaze_numerics_fmaxf32(scale, blaze_numerics_fabsf32(right[((size_t)row * right_stride) + column]));
    }

    if (scale == 0) {
      continue;
    }

    dot = right[((size_t)index * right_stride) + column] / scale;

    for (row = index + 1U; row < rows; row++) {
      dot = blaze_numerics_fmaf32(factor[((size_t)row * factor_stride) + index], right[((size_t)row * right_stride) + column] / scale, dot);
    }

    coefficient = tau * dot;

    if (!blaze_numerics_is_finitef32(coefficient)) {
      return BMS_NONFINITE;
    }

    for (row = index; row < rows; row++) {
      value = row == index ? 1 : factor[((size_t)row * factor_stride) + index];
      value = blaze_numerics_fmaf32(-coefficient, value, right[((size_t)row * right_stride) + column] / scale) * scale;

      if (!blaze_numerics_is_finitef32(value)) {
        return BMS_NONFINITE;
      }

      right[((size_t)row * right_stride) + column] = value;
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixnd_triangular_solvef32(const BMatrixNdConstf32 *factor, boolean lower, boolean transpose, boolean unit_diagonal,
                                               BMatrixNdf32 *right) {
  BMathStatus status;
  size_t      factor_span;
  size_t      right_span;
  uint32      dimension;
  uint32      iteration;
  uint32      row;
  uint32      column;
  uint32      k;
  boolean     forward;
  real32      value;
  real32      coefficient;

  NEXUS_PROGRAM_PRECONDITION(factor != NULL && right != NULL, "%s", "triangular solve descriptors must not be NULL");

  status = b_matrixnd_input_validatef32(factor->elements, factor->rows, factor->columns, factor->row_stride, factor->capacity, &factor_span);

  if (status != BMS_SUCCESS) {
    return status;
  }

  status = b_matrixnd_input_validatef32(right->elements, right->rows, right->columns, right->row_stride, right->capacity, &right_span);

  if (status != BMS_SUCCESS) {
    return status;
  }

  dimension = factor->rows;

  if (factor->columns != dimension || right->rows != dimension) {
    return BMS_SHAPE_MISMATCH;
  }

  if (b_matrixnd_ranges_overlap(factor->elements, factor_span, right->elements, right_span)) {
    return BMS_OVERLAP;
  }

  if (!unit_diagonal) {
    for (row = 0; row < dimension; row++) {
      if (factor->elements[((size_t)row * factor->row_stride) + row] == 0) {
        return BMS_SINGULAR;
      }
    }
  }

  forward = lower != transpose;

  for (iteration = 0; iteration < dimension; iteration++) {
    row = forward ? iteration : dimension - iteration - 1U;

    for (column = 0; column < right->columns; column++) {
      value = right->elements[((size_t)row * right->row_stride) + column];

      for (k = forward ? 0U : row + 1U; k < (forward ? row : dimension); k++) {
        coefficient = transpose ? factor->elements[((size_t)k * factor->row_stride) + row] : factor->elements[((size_t)row * factor->row_stride) + k];
        value       = blaze_numerics_fmaf32(-coefficient, right->elements[((size_t)k * right->row_stride) + column], value);
      }

      if (!unit_diagonal) {
        value /= factor->elements[((size_t)row * factor->row_stride) + row];
      }

      if (!blaze_numerics_is_finitef32(value)) {
        return BMS_NONFINITE;
      }

      right->elements[((size_t)row * right->row_stride) + column] = value;
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixnd_lu_factorf32(BMatrixNdf32 *matrix, uint32 *pivots, size_t pivot_capacity) {
  BMathStatus status;
  size_t      matrix_span;
  size_t      pivot_span;
  uint32      count;
  uint32      column;
  uint32      row;
  uint32      pivot;
  uint32      k;
  real32      value;
  real32      multiplier;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && pivots != NULL, "%s", "LU matrix and pivots must not be NULL");

  status = b_matrixnd_input_validatef32(matrix->elements, matrix->rows, matrix->columns, matrix->row_stride, matrix->capacity, &matrix_span);

  if (status != BMS_SUCCESS) {
    return status;
  }

  count = matrix->rows < matrix->columns ? matrix->rows : matrix->columns;

  if (pivot_capacity < count) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  if (!b_matrixnd_layout_validate(pivots, 1U, count, count, pivot_capacity, NEXUS_SIZEOF(uint32), &pivot_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (b_matrixnd_ranges_overlap(matrix->elements, matrix_span, pivots, pivot_span)) {
    return BMS_OVERLAP;
  }

  for (column = 0; column < count; column++) {
    pivot = column;

    for (row = column + 1U; row < matrix->rows; row++) {
      if (blaze_numerics_fabsf32(matrix->elements[((size_t)row * matrix->row_stride) + column]) >
          blaze_numerics_fabsf32(matrix->elements[((size_t)pivot * matrix->row_stride) + column])) {
        pivot = row;
      }
    }

    pivots[column] = pivot;

    if (matrix->elements[((size_t)pivot * matrix->row_stride) + column] == 0) {
      return BMS_SINGULAR;
    }

    if (pivot != column) {
      for (k = 0; k < matrix->columns; k++) {
        value                                                       = matrix->elements[((size_t)column * matrix->row_stride) + k];
        matrix->elements[((size_t)column * matrix->row_stride) + k] = matrix->elements[((size_t)pivot * matrix->row_stride) + k];
        matrix->elements[((size_t)pivot * matrix->row_stride) + k]  = value;
      }
    }

    for (row = column + 1U; row < matrix->rows; row++) {
      multiplier = matrix->elements[((size_t)row * matrix->row_stride) + column] / matrix->elements[((size_t)column * matrix->row_stride) + column];
      matrix->elements[((size_t)row * matrix->row_stride) + column] = multiplier;

      for (k = column + 1U; k < matrix->columns; k++) {
        value = blaze_numerics_fmaf32(-multiplier, matrix->elements[((size_t)column * matrix->row_stride) + k],
                                      matrix->elements[((size_t)row * matrix->row_stride) + k]);

        if (!blaze_numerics_is_finitef32(value)) {
          return BMS_NONFINITE;
        }

        matrix->elements[((size_t)row * matrix->row_stride) + k] = value;
      }
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixnd_lu_solvef32(const BMatrixNdConstf32 *factor, const uint32 *pivots, size_t pivot_capacity, BMatrixNdf32 *right) {
  BMathStatus status;
  size_t      factor_span;
  size_t      right_span;
  size_t      pivot_span;
  uint32      dimension;
  uint32      row;
  uint32      column;
  real32      temporary;

  NEXUS_PROGRAM_PRECONDITION(factor != NULL && pivots != NULL && right != NULL, "%s", "LU solve descriptors and pivots must not be NULL");

  status = b_matrixnd_input_validatef32(factor->elements, factor->rows, factor->columns, factor->row_stride, factor->capacity, &factor_span);

  if (status != BMS_SUCCESS) {
    return status;
  }

  status = b_matrixnd_input_validatef32(right->elements, right->rows, right->columns, right->row_stride, right->capacity, &right_span);

  if (status != BMS_SUCCESS) {
    return status;
  }

  dimension = factor->rows;

  if (factor->columns != dimension || right->rows != dimension) {
    return BMS_SHAPE_MISMATCH;
  }

  if (pivot_capacity < dimension) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  if (!b_matrixnd_layout_validate(pivots, 1U, dimension, dimension, pivot_capacity, NEXUS_SIZEOF(uint32), &pivot_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (b_matrixnd_ranges_overlap(factor->elements, factor_span, right->elements, right_span) ||
      b_matrixnd_ranges_overlap(pivots, pivot_span, right->elements, right_span)) {
    return BMS_OVERLAP;
  }

  for (row = 0; row < dimension; row++) {
    if (pivots[row] < row || pivots[row] >= dimension) {
      return BMS_INVALID_ARGUMENT;
    }

    if (factor->elements[((size_t)row * factor->row_stride) + row] == 0) {
      return BMS_SINGULAR;
    }
  }

  for (row = 0; row < dimension; row++) {
    if (pivots[row] != row) {
      for (column = 0; column < right->columns; column++) {
        temporary                                                           = right->elements[((size_t)row * right->row_stride) + column];
        right->elements[((size_t)row * right->row_stride) + column]         = right->elements[((size_t)pivots[row] * right->row_stride) + column];
        right->elements[((size_t)pivots[row] * right->row_stride) + column] = temporary;
      }
    }
  }

  status = blaze_matrixnd_triangular_solvef32(factor, TRUE, FALSE, TRUE, right);

  if (status != BMS_SUCCESS) {
    return status;
  }

  return blaze_matrixnd_triangular_solvef32(factor, FALSE, FALSE, FALSE, right);
}

BMathStatus blaze_matrixnd_cholesky_factorf32(BMatrixNdf32 *matrix, real32 relative_symmetry_tolerance) {
  BMathStatus status;
  size_t      span;
  uint32      row;
  uint32      column;
  uint32      k;
  real32      scale;
  real32      value;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "%s", "Cholesky matrix must not be NULL");

  if (!(relative_symmetry_tolerance >= 0 && relative_symmetry_tolerance < 1)) {
    return BMS_INVALID_ARGUMENT;
  }

  status = b_matrixnd_input_validatef32(matrix->elements, matrix->rows, matrix->columns, matrix->row_stride, matrix->capacity, &span);

  if (status != BMS_SUCCESS) {
    return status;
  }

  if (matrix->rows != matrix->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  scale = 0;

  for (row = 0; row < matrix->rows; row++) {
    for (column = 0; column < matrix->columns; column++) {
      scale = blaze_numerics_fmaxf32(scale, blaze_numerics_fabsf32(matrix->elements[((size_t)row * matrix->row_stride) + column]));
    }
  }

  if (scale == 0) {
    return BMS_NOT_POSITIVE_DEFINITE;
  }

  for (row = 0; row < matrix->rows; row++) {
    for (column = 0; column < row; column++) {
      if (relative_symmetry_tolerance == 0 &&
          matrix->elements[((size_t)row * matrix->row_stride) + column] != matrix->elements[((size_t)column * matrix->row_stride) + row]) {
        return BMS_INVALID_ARGUMENT;
      }

      value = (matrix->elements[((size_t)row * matrix->row_stride) + column] / scale) -
              (matrix->elements[((size_t)column * matrix->row_stride) + row] / scale);

      if (blaze_numerics_fabsf32(value) > relative_symmetry_tolerance) {
        return BMS_INVALID_ARGUMENT;
      }
    }
  }

  for (row = 0; row < matrix->rows; row++) {
    for (column = 0; column <= row; column++) {
      value = matrix->elements[((size_t)row * matrix->row_stride) + column];

      for (k = 0; k < column; k++) {
        value = blaze_numerics_fmaf32(-matrix->elements[((size_t)row * matrix->row_stride) + k],
                                      matrix->elements[((size_t)column * matrix->row_stride) + k], value);
      }

      if (!blaze_numerics_is_finitef32(value)) {
        return BMS_NONFINITE;
      }

      if (row == column) {
        if (!(value > 0)) {
          return BMS_NOT_POSITIVE_DEFINITE;
        }

        value = blaze_numerics_sqrtf32(value);
      } else {
        value /= matrix->elements[((size_t)column * matrix->row_stride) + column];
      }

      if (!blaze_numerics_is_finitef32(value)) {
        return BMS_NONFINITE;
      }

      matrix->elements[((size_t)row * matrix->row_stride) + column] = value;
    }

    for (column = row + 1U; column < matrix->columns; column++) {
      matrix->elements[((size_t)row * matrix->row_stride) + column] = 0;
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixnd_cholesky_solvef32(const BMatrixNdConstf32 *factor, BMatrixNdf32 *right) {
  BMathStatus status;

  NEXUS_PROGRAM_PRECONDITION(factor != NULL && right != NULL, "%s", "Cholesky solve descriptors must not be NULL");

  status = blaze_matrixnd_triangular_solvef32(factor, TRUE, FALSE, FALSE, right);

  if (status != BMS_SUCCESS) {
    return status;
  }

  return blaze_matrixnd_triangular_solvef32(factor, TRUE, TRUE, FALSE, right);
}

BMathStatus blaze_matrixnd_cholesky_log_determinantf32(const BMatrixNdConstf32 *factor, real32 *out_value) {
  BMathStatus status;
  size_t      span;
  uint32      i;
  real32      total;
  real32      correction;
  real32      term;
  real32      updated;

  NEXUS_PROGRAM_PRECONDITION(factor != NULL && out_value != NULL, "%s", "Cholesky factor and output must not be NULL");

  status = b_matrixnd_input_validatef32(factor->elements, factor->rows, factor->columns, factor->row_stride, factor->capacity, &span);

  if (status != BMS_SUCCESS) {
    return status;
  }

  if (factor->rows != factor->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  total      = 0;
  correction = 0;

  for (i = 0; i < factor->rows; i++) {
    term = factor->elements[((size_t)i * factor->row_stride) + i];

    if (!(term > 0)) {
      return BMS_NOT_POSITIVE_DEFINITE;
    }

    term       = (2 * blaze_numerics_logf32(term)) - correction;
    updated    = total + term;
    correction = (updated - total) - term;
    total      = updated;
  }

  *out_value = total;

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixnd_qr_factorf32(BMatrixNdf32 *matrix, real32 *tau, size_t tau_capacity, uint32 *permutation, size_t permutation_capacity,
                                        real32 relative_rank_cutoff, uint32 *out_rank) {
  BMathStatus status;
  size_t      matrix_span;
  size_t      tau_span;
  size_t      permutation_span;
  uint32      count;
  uint32      column;
  uint32      candidate;
  uint32      row;
  uint32      pivot;
  uint32      index;
  uint32      temporary_index;
  real32      norm;
  real32      best_norm;
  real32      beta;
  real32      alpha;
  real32      value;
  real32      maximum;
  real32      cutoff;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && tau != NULL && permutation != NULL && out_rank != NULL, "%s", "QR outputs must not be NULL");

  if (!(relative_rank_cutoff >= 0 && relative_rank_cutoff < 1)) {
    return BMS_INVALID_ARGUMENT;
  }

  status = b_matrixnd_input_validatef32(matrix->elements, matrix->rows, matrix->columns, matrix->row_stride, matrix->capacity, &matrix_span);

  if (status != BMS_SUCCESS) {
    return status;
  }

  count = matrix->rows < matrix->columns ? matrix->rows : matrix->columns;

  if (tau_capacity < count || permutation_capacity < matrix->columns) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  if (!b_matrixnd_layout_validate(tau, 1U, count, count, tau_capacity, NEXUS_SIZEOF(real32), &tau_span) ||
      !b_matrixnd_layout_validate(permutation, 1U, matrix->columns, matrix->columns, permutation_capacity, NEXUS_SIZEOF(uint32), &permutation_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (b_matrixnd_ranges_overlap(matrix->elements, matrix_span, tau, tau_span) ||
      b_matrixnd_ranges_overlap(matrix->elements, matrix_span, permutation, permutation_span) ||
      b_matrixnd_ranges_overlap(tau, tau_span, permutation, permutation_span) ||
      b_matrixnd_ranges_overlap(out_rank, NEXUS_SIZEOF(*out_rank), matrix->elements, matrix_span) ||
      b_matrixnd_ranges_overlap(out_rank, NEXUS_SIZEOF(*out_rank), tau, tau_span) ||
      b_matrixnd_ranges_overlap(out_rank, NEXUS_SIZEOF(*out_rank), permutation, permutation_span)) {
    return BMS_OVERLAP;
  }

  *out_rank = 0U;

  for (column = 0; column < matrix->columns; column++) {
    permutation[column] = column;
  }

  for (index = 0; index < count; index++) {
    pivot     = index;
    best_norm = 0;

    /* Recompute norms instead of losing significance through downdates. */
    for (candidate = index; candidate < matrix->columns; candidate++) {
      norm = 0;

      for (row = index; row < matrix->rows; row++) {
        norm = blaze_numerics_hypotf32(norm, matrix->elements[((size_t)row * matrix->row_stride) + candidate]);
      }

      if (!blaze_numerics_is_finitef32(norm)) {
        return BMS_NONFINITE;
      }

      if (norm > best_norm) {
        best_norm = norm;
        pivot     = candidate;
      }
    }

    if (pivot != index) {
      temporary_index    = permutation[index];
      permutation[index] = permutation[pivot];
      permutation[pivot] = temporary_index;

      for (row = 0; row < matrix->rows; row++) {
        value                                                        = matrix->elements[((size_t)row * matrix->row_stride) + index];
        matrix->elements[((size_t)row * matrix->row_stride) + index] = matrix->elements[((size_t)row * matrix->row_stride) + pivot];
        matrix->elements[((size_t)row * matrix->row_stride) + pivot] = value;
      }
    }

    if (best_norm == 0) {
      tau[index] = 0;
      continue;
    }

    alpha      = matrix->elements[((size_t)index * matrix->row_stride) + index];
    beta       = -blaze_numerics_copysignf32(best_norm, alpha);
    tau[index] = 1 - (alpha / beta);

    /* Ratios avoid overflow in alpha-beta when both are near the type limit. */
    value = -tau[index];

    for (row = index + 1U; row < matrix->rows; row++) {
      matrix->elements[((size_t)row * matrix->row_stride) + index] = (matrix->elements[((size_t)row * matrix->row_stride) + index] / beta) / value;
    }

    matrix->elements[((size_t)index * matrix->row_stride) + index] = beta;
    status = b_matrixnd_reflector_applyf32(matrix->elements, matrix->rows, matrix->row_stride, index, tau[index], matrix->elements + index + 1U,
                                           matrix->columns - index - 1U, matrix->row_stride);

    if (status != BMS_SUCCESS) {
      return status;
    }
  }

  maximum = 0;

  for (index = 0; index < count; index++) {
    maximum = blaze_numerics_fmaxf32(maximum, blaze_numerics_fabsf32(matrix->elements[((size_t)index * matrix->row_stride) + index]));
  }

  cutoff = maximum * relative_rank_cutoff;

  for (index = 0; index < count; index++) {
    if (blaze_numerics_fabsf32(matrix->elements[((size_t)index * matrix->row_stride) + index]) > cutoff) {
      (*out_rank)++;
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixnd_qr_applyf32(const BMatrixNdConstf32 *factor, const real32 *tau, size_t tau_capacity, boolean transpose,
                                       BMatrixNdf32 *right) {
  BMathStatus status;
  size_t      factor_span;
  size_t      right_span;
  size_t      tau_span;
  uint32      count;
  uint32      iteration;
  uint32      index;

  NEXUS_PROGRAM_PRECONDITION(factor != NULL && tau != NULL && right != NULL, "%s", "QR apply descriptors and tau must not be NULL");

  status = b_matrixnd_input_validatef32(factor->elements, factor->rows, factor->columns, factor->row_stride, factor->capacity, &factor_span);

  if (status != BMS_SUCCESS) {
    return status;
  }

  status = b_matrixnd_input_validatef32(right->elements, right->rows, right->columns, right->row_stride, right->capacity, &right_span);

  if (status != BMS_SUCCESS) {
    return status;
  }

  if (right->rows != factor->rows) {
    return BMS_SHAPE_MISMATCH;
  }

  count = factor->rows < factor->columns ? factor->rows : factor->columns;

  if (tau_capacity < count) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  if (!b_matrixnd_layout_validate(tau, 1U, count, count, tau_capacity, NEXUS_SIZEOF(real32), &tau_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (b_matrixnd_ranges_overlap(factor->elements, factor_span, right->elements, right_span) ||
      b_matrixnd_ranges_overlap(tau, tau_span, right->elements, right_span)) {
    return BMS_OVERLAP;
  }

  for (index = 0; index < count; index++) {
    if (!(tau[index] >= 0 && tau[index] <= 2)) {
      return BMS_INVALID_ARGUMENT;
    }
  }

  for (iteration = 0; iteration < count; iteration++) {
    index  = transpose ? iteration : count - iteration - 1U;
    status = b_matrixnd_reflector_applyf32(factor->elements, factor->rows, factor->row_stride, index, tau[index], right->elements, right->columns,
                                           right->row_stride);

    if (status != BMS_SUCCESS) {
      return status;
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixnd_qr_solvef32(const BMatrixNdConstf32 *factor, const real32 *tau, size_t tau_capacity, const uint32 *permutation,
                                       size_t permutation_capacity, real32 relative_rank_cutoff, const BMatrixNdConstf32 *right, BMatrixNdf32 *out,
                                       real32 *workspace, size_t workspace_count) {
  BMathStatus       status;
  BMatrixNdf32      work;
  BMatrixNdf32      upper_right;
  BMatrixNdConstf32 upper;
  size_t            factor_span;
  size_t            right_span;
  size_t            out_span;
  size_t            workspace_span;
  size_t            tau_span;
  size_t            permutation_span;
  size_t            value_count;
  size_t            required;
  uint32            row;
  uint32            column;
  real32            maximum;

  NEXUS_PROGRAM_PRECONDITION(factor != NULL && tau != NULL && permutation != NULL && right != NULL && out != NULL && workspace != NULL, "%s",
                             "QR least-squares storage must not be NULL");

  if (!(relative_rank_cutoff >= 0 && relative_rank_cutoff < 1)) {
    return BMS_INVALID_ARGUMENT;
  }

  status = b_matrixnd_input_validatef32(factor->elements, factor->rows, factor->columns, factor->row_stride, factor->capacity, &factor_span);

  if (status != BMS_SUCCESS) {
    return status;
  }

  status = b_matrixnd_input_validatef32(right->elements, right->rows, right->columns, right->row_stride, right->capacity, &right_span);

  if (status != BMS_SUCCESS) {
    return status;
  }

  if (!b_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, NEXUS_SIZEOF(real32), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (factor->rows < factor->columns || right->rows != factor->rows || out->rows != factor->columns || out->columns != right->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  if (tau_capacity < factor->columns || permutation_capacity < factor->columns) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  if (!b_matrixnd_layout_validate(tau, 1U, factor->columns, factor->columns, tau_capacity, NEXUS_SIZEOF(real32), &tau_span) ||
      !b_matrixnd_layout_validate(permutation, 1U, factor->columns, factor->columns, permutation_capacity, NEXUS_SIZEOF(uint32), &permutation_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if ((size_t)factor->rows > ((size_t)-1 - factor->columns) / right->columns) {
    return BMS_INVALID_ARGUMENT;
  }

  value_count = (size_t)factor->rows * right->columns;
  required    = value_count + factor->columns;

  if (workspace_count < required) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  if (!b_matrixnd_layout_validate(workspace, 1U, 1U, 1U, workspace_count, NEXUS_SIZEOF(real32), &workspace_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  workspace_span = required * NEXUS_SIZEOF(real32);

  if (workspace_span > (size_t)-1 - (size_t)workspace || b_matrixnd_ranges_overlap(workspace, workspace_span, factor->elements, factor_span) ||
      b_matrixnd_ranges_overlap(workspace, workspace_span, right->elements, right_span) ||
      b_matrixnd_ranges_overlap(workspace, workspace_span, out->elements, out_span) ||
      b_matrixnd_ranges_overlap(workspace, workspace_span, tau, tau_span) ||
      b_matrixnd_ranges_overlap(workspace, workspace_span, permutation, permutation_span) ||
      b_matrixnd_ranges_overlap(out->elements, out_span, factor->elements, factor_span) ||
      b_matrixnd_ranges_overlap(out->elements, out_span, tau, tau_span) ||
      b_matrixnd_ranges_overlap(out->elements, out_span, permutation, permutation_span)) {
    return BMS_OVERLAP;
  }

  maximum = 0;

  for (row = 0; row < factor->columns; row++) {
    workspace[value_count + row] = 0;
    maximum = blaze_numerics_fmaxf32(maximum, blaze_numerics_fabsf32(factor->elements[((size_t)row * factor->row_stride) + row]));
  }

  for (row = 0; row < factor->columns; row++) {
    if (permutation[row] >= factor->columns || workspace[value_count + permutation[row]] != 0) {
      return BMS_INVALID_ARGUMENT;
    }

    workspace[value_count + permutation[row]] = 1;

    if (blaze_numerics_fabsf32(factor->elements[((size_t)row * factor->row_stride) + row]) <= relative_rank_cutoff * maximum) {
      return BMS_SINGULAR;
    }
  }

  for (row = 0; row < factor->rows; row++) {
    for (column = 0; column < right->columns; column++) {
      workspace[((size_t)row * right->columns) + column] = right->elements[((size_t)row * right->row_stride) + column];
    }
  }

  work.elements   = workspace;
  work.rows       = factor->rows;
  work.columns    = right->columns;
  work.row_stride = right->columns;
  work.capacity   = value_count;
  status          = blaze_matrixnd_qr_applyf32(factor, tau, tau_capacity, TRUE, &work);

  if (status != BMS_SUCCESS) {
    return status;
  }

  upper            = *factor;
  upper.rows       = factor->columns;
  upper_right      = work;
  upper_right.rows = factor->columns;
  status           = blaze_matrixnd_triangular_solvef32(&upper, FALSE, FALSE, FALSE, &upper_right);

  if (status != BMS_SUCCESS) {
    return status;
  }

  for (row = 0; row < factor->columns; row++) {
    for (column = 0; column < right->columns; column++) {
      out->elements[((size_t)permutation[row] * out->row_stride) + column] = workspace[((size_t)row * right->columns) + column];
    }
  }

  return BMS_SUCCESS;
}

static BMathStatus b_matrixnd_input_validatef64(const real64 *elements, uint32 rows, uint32 columns, size_t stride, size_t capacity,
                                                size_t *out_span) {
  uint32 row;
  uint32 column;

  if (!b_matrixnd_layout_validate(elements, rows, columns, stride, capacity, NEXUS_SIZEOF(real64), out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  for (row = 0; row < rows; row++) {
    for (column = 0; column < columns; column++) {
      if (!blaze_numerics_is_finitef64(elements[((size_t)row * stride) + column])) {
        return BMS_NONFINITE;
      }
    }
  }

  return BMS_SUCCESS;
}

/*
Summary: applies one scaled Householder reflector without overflowing its dot product.
*/
static BMathStatus b_matrixnd_reflector_applyf64(const real64 *factor, uint32 rows, size_t factor_stride, uint32 index, real64 tau, real64 *right,
                                                 uint32 right_columns, size_t right_stride) {
  uint32 row;
  uint32 column;
  real64 scale;
  real64 dot;
  real64 coefficient;
  real64 value;

  if (tau == 0) {
    return BMS_SUCCESS;
  }

  for (column = 0; column < right_columns; column++) {
    scale = 0;

    for (row = index; row < rows; row++) {
      scale = blaze_numerics_fmaxf64(scale, blaze_numerics_fabsf64(right[((size_t)row * right_stride) + column]));
    }

    if (scale == 0) {
      continue;
    }

    dot = right[((size_t)index * right_stride) + column] / scale;

    for (row = index + 1U; row < rows; row++) {
      dot = blaze_numerics_fmaf64(factor[((size_t)row * factor_stride) + index], right[((size_t)row * right_stride) + column] / scale, dot);
    }

    coefficient = tau * dot;

    if (!blaze_numerics_is_finitef64(coefficient)) {
      return BMS_NONFINITE;
    }

    for (row = index; row < rows; row++) {
      value = row == index ? 1 : factor[((size_t)row * factor_stride) + index];
      value = blaze_numerics_fmaf64(-coefficient, value, right[((size_t)row * right_stride) + column] / scale) * scale;

      if (!blaze_numerics_is_finitef64(value)) {
        return BMS_NONFINITE;
      }

      right[((size_t)row * right_stride) + column] = value;
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixnd_triangular_solvef64(const BMatrixNdConstf64 *factor, boolean lower, boolean transpose, boolean unit_diagonal,
                                               BMatrixNdf64 *right) {
  BMathStatus status;
  size_t      factor_span;
  size_t      right_span;
  uint32      dimension;
  uint32      iteration;
  uint32      row;
  uint32      column;
  uint32      k;
  boolean     forward;
  real64      value;
  real64      coefficient;

  NEXUS_PROGRAM_PRECONDITION(factor != NULL && right != NULL, "%s", "triangular solve descriptors must not be NULL");

  status = b_matrixnd_input_validatef64(factor->elements, factor->rows, factor->columns, factor->row_stride, factor->capacity, &factor_span);

  if (status != BMS_SUCCESS) {
    return status;
  }

  status = b_matrixnd_input_validatef64(right->elements, right->rows, right->columns, right->row_stride, right->capacity, &right_span);

  if (status != BMS_SUCCESS) {
    return status;
  }

  dimension = factor->rows;

  if (factor->columns != dimension || right->rows != dimension) {
    return BMS_SHAPE_MISMATCH;
  }

  if (b_matrixnd_ranges_overlap(factor->elements, factor_span, right->elements, right_span)) {
    return BMS_OVERLAP;
  }

  if (!unit_diagonal) {
    for (row = 0; row < dimension; row++) {
      if (factor->elements[((size_t)row * factor->row_stride) + row] == 0) {
        return BMS_SINGULAR;
      }
    }
  }

  forward = lower != transpose;

  for (iteration = 0; iteration < dimension; iteration++) {
    row = forward ? iteration : dimension - iteration - 1U;

    for (column = 0; column < right->columns; column++) {
      value = right->elements[((size_t)row * right->row_stride) + column];

      for (k = forward ? 0U : row + 1U; k < (forward ? row : dimension); k++) {
        coefficient = transpose ? factor->elements[((size_t)k * factor->row_stride) + row] : factor->elements[((size_t)row * factor->row_stride) + k];
        value       = blaze_numerics_fmaf64(-coefficient, right->elements[((size_t)k * right->row_stride) + column], value);
      }

      if (!unit_diagonal) {
        value /= factor->elements[((size_t)row * factor->row_stride) + row];
      }

      if (!blaze_numerics_is_finitef64(value)) {
        return BMS_NONFINITE;
      }

      right->elements[((size_t)row * right->row_stride) + column] = value;
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixnd_lu_factorf64(BMatrixNdf64 *matrix, uint32 *pivots, size_t pivot_capacity) {
  BMathStatus status;
  size_t      matrix_span;
  size_t      pivot_span;
  uint32      count;
  uint32      column;
  uint32      row;
  uint32      pivot;
  uint32      k;
  real64      value;
  real64      multiplier;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && pivots != NULL, "%s", "LU matrix and pivots must not be NULL");

  status = b_matrixnd_input_validatef64(matrix->elements, matrix->rows, matrix->columns, matrix->row_stride, matrix->capacity, &matrix_span);

  if (status != BMS_SUCCESS) {
    return status;
  }

  count = matrix->rows < matrix->columns ? matrix->rows : matrix->columns;

  if (pivot_capacity < count) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  if (!b_matrixnd_layout_validate(pivots, 1U, count, count, pivot_capacity, NEXUS_SIZEOF(uint32), &pivot_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (b_matrixnd_ranges_overlap(matrix->elements, matrix_span, pivots, pivot_span)) {
    return BMS_OVERLAP;
  }

  for (column = 0; column < count; column++) {
    pivot = column;

    for (row = column + 1U; row < matrix->rows; row++) {
      if (blaze_numerics_fabsf64(matrix->elements[((size_t)row * matrix->row_stride) + column]) >
          blaze_numerics_fabsf64(matrix->elements[((size_t)pivot * matrix->row_stride) + column])) {
        pivot = row;
      }
    }

    pivots[column] = pivot;

    if (matrix->elements[((size_t)pivot * matrix->row_stride) + column] == 0) {
      return BMS_SINGULAR;
    }

    if (pivot != column) {
      for (k = 0; k < matrix->columns; k++) {
        value                                                       = matrix->elements[((size_t)column * matrix->row_stride) + k];
        matrix->elements[((size_t)column * matrix->row_stride) + k] = matrix->elements[((size_t)pivot * matrix->row_stride) + k];
        matrix->elements[((size_t)pivot * matrix->row_stride) + k]  = value;
      }
    }

    for (row = column + 1U; row < matrix->rows; row++) {
      multiplier = matrix->elements[((size_t)row * matrix->row_stride) + column] / matrix->elements[((size_t)column * matrix->row_stride) + column];
      matrix->elements[((size_t)row * matrix->row_stride) + column] = multiplier;

      for (k = column + 1U; k < matrix->columns; k++) {
        value = blaze_numerics_fmaf64(-multiplier, matrix->elements[((size_t)column * matrix->row_stride) + k],
                                      matrix->elements[((size_t)row * matrix->row_stride) + k]);

        if (!blaze_numerics_is_finitef64(value)) {
          return BMS_NONFINITE;
        }

        matrix->elements[((size_t)row * matrix->row_stride) + k] = value;
      }
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixnd_lu_solvef64(const BMatrixNdConstf64 *factor, const uint32 *pivots, size_t pivot_capacity, BMatrixNdf64 *right) {
  BMathStatus status;
  size_t      factor_span;
  size_t      right_span;
  size_t      pivot_span;
  uint32      dimension;
  uint32      row;
  uint32      column;
  real64      temporary;

  NEXUS_PROGRAM_PRECONDITION(factor != NULL && pivots != NULL && right != NULL, "%s", "LU solve descriptors and pivots must not be NULL");

  status = b_matrixnd_input_validatef64(factor->elements, factor->rows, factor->columns, factor->row_stride, factor->capacity, &factor_span);

  if (status != BMS_SUCCESS) {
    return status;
  }

  status = b_matrixnd_input_validatef64(right->elements, right->rows, right->columns, right->row_stride, right->capacity, &right_span);

  if (status != BMS_SUCCESS) {
    return status;
  }

  dimension = factor->rows;

  if (factor->columns != dimension || right->rows != dimension) {
    return BMS_SHAPE_MISMATCH;
  }

  if (pivot_capacity < dimension) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  if (!b_matrixnd_layout_validate(pivots, 1U, dimension, dimension, pivot_capacity, NEXUS_SIZEOF(uint32), &pivot_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (b_matrixnd_ranges_overlap(factor->elements, factor_span, right->elements, right_span) ||
      b_matrixnd_ranges_overlap(pivots, pivot_span, right->elements, right_span)) {
    return BMS_OVERLAP;
  }

  for (row = 0; row < dimension; row++) {
    if (pivots[row] < row || pivots[row] >= dimension) {
      return BMS_INVALID_ARGUMENT;
    }

    if (factor->elements[((size_t)row * factor->row_stride) + row] == 0) {
      return BMS_SINGULAR;
    }
  }

  for (row = 0; row < dimension; row++) {
    if (pivots[row] != row) {
      for (column = 0; column < right->columns; column++) {
        temporary                                                           = right->elements[((size_t)row * right->row_stride) + column];
        right->elements[((size_t)row * right->row_stride) + column]         = right->elements[((size_t)pivots[row] * right->row_stride) + column];
        right->elements[((size_t)pivots[row] * right->row_stride) + column] = temporary;
      }
    }
  }

  status = blaze_matrixnd_triangular_solvef64(factor, TRUE, FALSE, TRUE, right);

  if (status != BMS_SUCCESS) {
    return status;
  }

  return blaze_matrixnd_triangular_solvef64(factor, FALSE, FALSE, FALSE, right);
}

BMathStatus blaze_matrixnd_cholesky_factorf64(BMatrixNdf64 *matrix, real64 relative_symmetry_tolerance) {
  BMathStatus status;
  size_t      span;
  uint32      row;
  uint32      column;
  uint32      k;
  real64      scale;
  real64      value;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "%s", "Cholesky matrix must not be NULL");

  if (!(relative_symmetry_tolerance >= 0 && relative_symmetry_tolerance < 1)) {
    return BMS_INVALID_ARGUMENT;
  }

  status = b_matrixnd_input_validatef64(matrix->elements, matrix->rows, matrix->columns, matrix->row_stride, matrix->capacity, &span);

  if (status != BMS_SUCCESS) {
    return status;
  }

  if (matrix->rows != matrix->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  scale = 0;

  for (row = 0; row < matrix->rows; row++) {
    for (column = 0; column < matrix->columns; column++) {
      scale = blaze_numerics_fmaxf64(scale, blaze_numerics_fabsf64(matrix->elements[((size_t)row * matrix->row_stride) + column]));
    }
  }

  if (scale == 0) {
    return BMS_NOT_POSITIVE_DEFINITE;
  }

  for (row = 0; row < matrix->rows; row++) {
    for (column = 0; column < row; column++) {
      if (relative_symmetry_tolerance == 0 &&
          matrix->elements[((size_t)row * matrix->row_stride) + column] != matrix->elements[((size_t)column * matrix->row_stride) + row]) {
        return BMS_INVALID_ARGUMENT;
      }

      value = (matrix->elements[((size_t)row * matrix->row_stride) + column] / scale) -
              (matrix->elements[((size_t)column * matrix->row_stride) + row] / scale);

      if (blaze_numerics_fabsf64(value) > relative_symmetry_tolerance) {
        return BMS_INVALID_ARGUMENT;
      }
    }
  }

  for (row = 0; row < matrix->rows; row++) {
    for (column = 0; column <= row; column++) {
      value = matrix->elements[((size_t)row * matrix->row_stride) + column];

      for (k = 0; k < column; k++) {
        value = blaze_numerics_fmaf64(-matrix->elements[((size_t)row * matrix->row_stride) + k],
                                      matrix->elements[((size_t)column * matrix->row_stride) + k], value);
      }

      if (!blaze_numerics_is_finitef64(value)) {
        return BMS_NONFINITE;
      }

      if (row == column) {
        if (!(value > 0)) {
          return BMS_NOT_POSITIVE_DEFINITE;
        }

        value = blaze_numerics_sqrtf64(value);
      } else {
        value /= matrix->elements[((size_t)column * matrix->row_stride) + column];
      }

      if (!blaze_numerics_is_finitef64(value)) {
        return BMS_NONFINITE;
      }

      matrix->elements[((size_t)row * matrix->row_stride) + column] = value;
    }

    for (column = row + 1U; column < matrix->columns; column++) {
      matrix->elements[((size_t)row * matrix->row_stride) + column] = 0;
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixnd_cholesky_solvef64(const BMatrixNdConstf64 *factor, BMatrixNdf64 *right) {
  BMathStatus status;

  NEXUS_PROGRAM_PRECONDITION(factor != NULL && right != NULL, "%s", "Cholesky solve descriptors must not be NULL");

  status = blaze_matrixnd_triangular_solvef64(factor, TRUE, FALSE, FALSE, right);

  if (status != BMS_SUCCESS) {
    return status;
  }

  return blaze_matrixnd_triangular_solvef64(factor, TRUE, TRUE, FALSE, right);
}

BMathStatus blaze_matrixnd_cholesky_log_determinantf64(const BMatrixNdConstf64 *factor, real64 *out_value) {
  BMathStatus status;
  size_t      span;
  uint32      i;
  real64      total;
  real64      correction;
  real64      term;
  real64      updated;

  NEXUS_PROGRAM_PRECONDITION(factor != NULL && out_value != NULL, "%s", "Cholesky factor and output must not be NULL");

  status = b_matrixnd_input_validatef64(factor->elements, factor->rows, factor->columns, factor->row_stride, factor->capacity, &span);

  if (status != BMS_SUCCESS) {
    return status;
  }

  if (factor->rows != factor->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  total      = 0;
  correction = 0;

  for (i = 0; i < factor->rows; i++) {
    term = factor->elements[((size_t)i * factor->row_stride) + i];

    if (!(term > 0)) {
      return BMS_NOT_POSITIVE_DEFINITE;
    }

    term       = (2 * blaze_numerics_logf64(term)) - correction;
    updated    = total + term;
    correction = (updated - total) - term;
    total      = updated;
  }

  *out_value = total;

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixnd_qr_factorf64(BMatrixNdf64 *matrix, real64 *tau, size_t tau_capacity, uint32 *permutation, size_t permutation_capacity,
                                        real64 relative_rank_cutoff, uint32 *out_rank) {
  BMathStatus status;
  size_t      matrix_span;
  size_t      tau_span;
  size_t      permutation_span;
  uint32      count;
  uint32      column;
  uint32      candidate;
  uint32      row;
  uint32      pivot;
  uint32      index;
  uint32      temporary_index;
  real64      norm;
  real64      best_norm;
  real64      beta;
  real64      alpha;
  real64      value;
  real64      maximum;
  real64      cutoff;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && tau != NULL && permutation != NULL && out_rank != NULL, "%s", "QR outputs must not be NULL");

  if (!(relative_rank_cutoff >= 0 && relative_rank_cutoff < 1)) {
    return BMS_INVALID_ARGUMENT;
  }

  status = b_matrixnd_input_validatef64(matrix->elements, matrix->rows, matrix->columns, matrix->row_stride, matrix->capacity, &matrix_span);

  if (status != BMS_SUCCESS) {
    return status;
  }

  count = matrix->rows < matrix->columns ? matrix->rows : matrix->columns;

  if (tau_capacity < count || permutation_capacity < matrix->columns) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  if (!b_matrixnd_layout_validate(tau, 1U, count, count, tau_capacity, NEXUS_SIZEOF(real64), &tau_span) ||
      !b_matrixnd_layout_validate(permutation, 1U, matrix->columns, matrix->columns, permutation_capacity, NEXUS_SIZEOF(uint32), &permutation_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (b_matrixnd_ranges_overlap(matrix->elements, matrix_span, tau, tau_span) ||
      b_matrixnd_ranges_overlap(matrix->elements, matrix_span, permutation, permutation_span) ||
      b_matrixnd_ranges_overlap(tau, tau_span, permutation, permutation_span) ||
      b_matrixnd_ranges_overlap(out_rank, NEXUS_SIZEOF(*out_rank), matrix->elements, matrix_span) ||
      b_matrixnd_ranges_overlap(out_rank, NEXUS_SIZEOF(*out_rank), tau, tau_span) ||
      b_matrixnd_ranges_overlap(out_rank, NEXUS_SIZEOF(*out_rank), permutation, permutation_span)) {
    return BMS_OVERLAP;
  }

  *out_rank = 0U;

  for (column = 0; column < matrix->columns; column++) {
    permutation[column] = column;
  }

  for (index = 0; index < count; index++) {
    pivot     = index;
    best_norm = 0;

    /* Recompute norms instead of losing significance through downdates. */
    for (candidate = index; candidate < matrix->columns; candidate++) {
      norm = 0;

      for (row = index; row < matrix->rows; row++) {
        norm = blaze_numerics_hypotf64(norm, matrix->elements[((size_t)row * matrix->row_stride) + candidate]);
      }

      if (!blaze_numerics_is_finitef64(norm)) {
        return BMS_NONFINITE;
      }

      if (norm > best_norm) {
        best_norm = norm;
        pivot     = candidate;
      }
    }

    if (pivot != index) {
      temporary_index    = permutation[index];
      permutation[index] = permutation[pivot];
      permutation[pivot] = temporary_index;

      for (row = 0; row < matrix->rows; row++) {
        value                                                        = matrix->elements[((size_t)row * matrix->row_stride) + index];
        matrix->elements[((size_t)row * matrix->row_stride) + index] = matrix->elements[((size_t)row * matrix->row_stride) + pivot];
        matrix->elements[((size_t)row * matrix->row_stride) + pivot] = value;
      }
    }

    if (best_norm == 0) {
      tau[index] = 0;
      continue;
    }

    alpha      = matrix->elements[((size_t)index * matrix->row_stride) + index];
    beta       = -blaze_numerics_copysignf64(best_norm, alpha);
    tau[index] = 1 - (alpha / beta);

    /* Ratios avoid overflow in alpha-beta when both are near the type limit. */
    value = -tau[index];

    for (row = index + 1U; row < matrix->rows; row++) {
      matrix->elements[((size_t)row * matrix->row_stride) + index] = (matrix->elements[((size_t)row * matrix->row_stride) + index] / beta) / value;
    }

    matrix->elements[((size_t)index * matrix->row_stride) + index] = beta;
    status = b_matrixnd_reflector_applyf64(matrix->elements, matrix->rows, matrix->row_stride, index, tau[index], matrix->elements + index + 1U,
                                           matrix->columns - index - 1U, matrix->row_stride);

    if (status != BMS_SUCCESS) {
      return status;
    }
  }

  maximum = 0;

  for (index = 0; index < count; index++) {
    maximum = blaze_numerics_fmaxf64(maximum, blaze_numerics_fabsf64(matrix->elements[((size_t)index * matrix->row_stride) + index]));
  }

  cutoff = maximum * relative_rank_cutoff;

  for (index = 0; index < count; index++) {
    if (blaze_numerics_fabsf64(matrix->elements[((size_t)index * matrix->row_stride) + index]) > cutoff) {
      (*out_rank)++;
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixnd_qr_applyf64(const BMatrixNdConstf64 *factor, const real64 *tau, size_t tau_capacity, boolean transpose,
                                       BMatrixNdf64 *right) {
  BMathStatus status;
  size_t      factor_span;
  size_t      right_span;
  size_t      tau_span;
  uint32      count;
  uint32      iteration;
  uint32      index;

  NEXUS_PROGRAM_PRECONDITION(factor != NULL && tau != NULL && right != NULL, "%s", "QR apply descriptors and tau must not be NULL");

  status = b_matrixnd_input_validatef64(factor->elements, factor->rows, factor->columns, factor->row_stride, factor->capacity, &factor_span);

  if (status != BMS_SUCCESS) {
    return status;
  }

  status = b_matrixnd_input_validatef64(right->elements, right->rows, right->columns, right->row_stride, right->capacity, &right_span);

  if (status != BMS_SUCCESS) {
    return status;
  }

  if (right->rows != factor->rows) {
    return BMS_SHAPE_MISMATCH;
  }

  count = factor->rows < factor->columns ? factor->rows : factor->columns;

  if (tau_capacity < count) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  if (!b_matrixnd_layout_validate(tau, 1U, count, count, tau_capacity, NEXUS_SIZEOF(real64), &tau_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (b_matrixnd_ranges_overlap(factor->elements, factor_span, right->elements, right_span) ||
      b_matrixnd_ranges_overlap(tau, tau_span, right->elements, right_span)) {
    return BMS_OVERLAP;
  }

  for (index = 0; index < count; index++) {
    if (!(tau[index] >= 0 && tau[index] <= 2)) {
      return BMS_INVALID_ARGUMENT;
    }
  }

  for (iteration = 0; iteration < count; iteration++) {
    index  = transpose ? iteration : count - iteration - 1U;
    status = b_matrixnd_reflector_applyf64(factor->elements, factor->rows, factor->row_stride, index, tau[index], right->elements, right->columns,
                                           right->row_stride);

    if (status != BMS_SUCCESS) {
      return status;
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixnd_qr_solvef64(const BMatrixNdConstf64 *factor, const real64 *tau, size_t tau_capacity, const uint32 *permutation,
                                       size_t permutation_capacity, real64 relative_rank_cutoff, const BMatrixNdConstf64 *right, BMatrixNdf64 *out,
                                       real64 *workspace, size_t workspace_count) {
  BMathStatus       status;
  BMatrixNdf64      work;
  BMatrixNdf64      upper_right;
  BMatrixNdConstf64 upper;
  size_t            factor_span;
  size_t            right_span;
  size_t            out_span;
  size_t            workspace_span;
  size_t            tau_span;
  size_t            permutation_span;
  size_t            value_count;
  size_t            required;
  uint32            row;
  uint32            column;
  real64            maximum;

  NEXUS_PROGRAM_PRECONDITION(factor != NULL && tau != NULL && permutation != NULL && right != NULL && out != NULL && workspace != NULL, "%s",
                             "QR least-squares storage must not be NULL");

  if (!(relative_rank_cutoff >= 0 && relative_rank_cutoff < 1)) {
    return BMS_INVALID_ARGUMENT;
  }

  status = b_matrixnd_input_validatef64(factor->elements, factor->rows, factor->columns, factor->row_stride, factor->capacity, &factor_span);

  if (status != BMS_SUCCESS) {
    return status;
  }

  status = b_matrixnd_input_validatef64(right->elements, right->rows, right->columns, right->row_stride, right->capacity, &right_span);

  if (status != BMS_SUCCESS) {
    return status;
  }

  if (!b_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, NEXUS_SIZEOF(real64), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (factor->rows < factor->columns || right->rows != factor->rows || out->rows != factor->columns || out->columns != right->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  if (tau_capacity < factor->columns || permutation_capacity < factor->columns) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  if (!b_matrixnd_layout_validate(tau, 1U, factor->columns, factor->columns, tau_capacity, NEXUS_SIZEOF(real64), &tau_span) ||
      !b_matrixnd_layout_validate(permutation, 1U, factor->columns, factor->columns, permutation_capacity, NEXUS_SIZEOF(uint32), &permutation_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if ((size_t)factor->rows > ((size_t)-1 - factor->columns) / right->columns) {
    return BMS_INVALID_ARGUMENT;
  }

  value_count = (size_t)factor->rows * right->columns;
  required    = value_count + factor->columns;

  if (workspace_count < required) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  if (!b_matrixnd_layout_validate(workspace, 1U, 1U, 1U, workspace_count, NEXUS_SIZEOF(real64), &workspace_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  workspace_span = required * NEXUS_SIZEOF(real64);

  if (workspace_span > (size_t)-1 - (size_t)workspace || b_matrixnd_ranges_overlap(workspace, workspace_span, factor->elements, factor_span) ||
      b_matrixnd_ranges_overlap(workspace, workspace_span, right->elements, right_span) ||
      b_matrixnd_ranges_overlap(workspace, workspace_span, out->elements, out_span) ||
      b_matrixnd_ranges_overlap(workspace, workspace_span, tau, tau_span) ||
      b_matrixnd_ranges_overlap(workspace, workspace_span, permutation, permutation_span) ||
      b_matrixnd_ranges_overlap(out->elements, out_span, factor->elements, factor_span) ||
      b_matrixnd_ranges_overlap(out->elements, out_span, tau, tau_span) ||
      b_matrixnd_ranges_overlap(out->elements, out_span, permutation, permutation_span)) {
    return BMS_OVERLAP;
  }

  maximum = 0;

  for (row = 0; row < factor->columns; row++) {
    workspace[value_count + row] = 0;
    maximum = blaze_numerics_fmaxf64(maximum, blaze_numerics_fabsf64(factor->elements[((size_t)row * factor->row_stride) + row]));
  }

  for (row = 0; row < factor->columns; row++) {
    if (permutation[row] >= factor->columns || workspace[value_count + permutation[row]] != 0) {
      return BMS_INVALID_ARGUMENT;
    }

    workspace[value_count + permutation[row]] = 1;

    if (blaze_numerics_fabsf64(factor->elements[((size_t)row * factor->row_stride) + row]) <= relative_rank_cutoff * maximum) {
      return BMS_SINGULAR;
    }
  }

  for (row = 0; row < factor->rows; row++) {
    for (column = 0; column < right->columns; column++) {
      workspace[((size_t)row * right->columns) + column] = right->elements[((size_t)row * right->row_stride) + column];
    }
  }

  work.elements   = workspace;
  work.rows       = factor->rows;
  work.columns    = right->columns;
  work.row_stride = right->columns;
  work.capacity   = value_count;
  status          = blaze_matrixnd_qr_applyf64(factor, tau, tau_capacity, TRUE, &work);

  if (status != BMS_SUCCESS) {
    return status;
  }

  upper            = *factor;
  upper.rows       = factor->columns;
  upper_right      = work;
  upper_right.rows = factor->columns;
  status           = blaze_matrixnd_triangular_solvef64(&upper, FALSE, FALSE, FALSE, &upper_right);

  if (status != BMS_SUCCESS) {
    return status;
  }

  for (row = 0; row < factor->columns; row++) {
    for (column = 0; column < right->columns; column++) {
      out->elements[((size_t)permutation[row] * out->row_stride) + column] = workspace[((size_t)row * right->columns) + column];
    }
  }

  return BMS_SUCCESS;
}
