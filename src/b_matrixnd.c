#include <nexus.h>

#include "../blaze.h"
#include "./b_internal.h" /* IWYU pragma: keep */

/* A sum of squares inside these bounds neither overflowed nor lost anything that matters to underflow. */
#define B_MATRIXND_SQUARES_LOW_F32  1.0e-24F
#define B_MATRIXND_SQUARES_HIGH_F32 1.0e30F
#define B_MATRIXND_SQUARES_LOW_F64  1.0e-280
#define B_MATRIXND_SQUARES_HIGH_F64 1.0e280

/* Partner rows whose mirror images are written together in the eigen iteration. */
#define B_MATRIXND_MIRROR_BLOCK 8U

/* Columns of an LU panel: wide enough to leave the product most of the work, narrow enough to stay cheap. */
#define B_MATRIXND_LU_BLOCK 24U

/* Columns of a Cholesky panel, and of each strip of the trailing matrix it updates. */
#define B_MATRIXND_CHOLESKY_BLOCK 24U
#define B_MATRIXND_CHOLESKY_STRIP 32U

/* Columns worked on side by side, few enough to keep their running values on the stack. */
#define B_MATRIXND_COLUMN_BLOCK 32U

boolean blaze_matrixnd_layout_validate(const void *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity, size_t scalar_size,
                                       size_t *out_span) {
  size_t count;
  size_t address;

  NEXUS_PROGRAM_PRECONDITION(out_span != NULL && scalar_size != 0, "%s", "span output and scalar size are required");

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

/* Whether a run of values is free of NaN and infinity; written so that it vectorizes. */
static boolean b_matrixnd_run_is_finitef32(const real32 *values, size_t count) {
  uint32 finite = 1;
  size_t index;

  for (index = 0; index < count; index++) {
    finite &= (uint32)(blaze_numerics_fabsf32(values[index]) <= REAL32_MAX_VAL);
  }

  return (boolean)(finite != 0);
}

/*
The triangular solve for one contiguous right-hand side. Each form keeps the
factor's run contiguous: rows of the factor as given are dotted with the solved
part, and rows of a transposed factor are subtracted from the rest.
*/
static BMathStatus b_matrixnd_vector_solvef32(const BMatrixNdConstf32 *factor, boolean forward, boolean transpose, boolean unit_diagonal,
                                              real32 *right) {
  uint32 dimension = factor->rows;
  uint32 iteration;

  for (iteration = 0; iteration < dimension; iteration++) {
    uint32        row   = forward ? iteration : dimension - iteration - 1U;
    const real32 *line  = factor->elements + ((size_t)row * factor->row_stride);
    uint32        start = forward ? 0U : row + 1U;
    uint32        count = forward ? row : dimension - row - 1U;
    real32        value = right[row];

    if (!transpose) {
      value -= blaze_kernel_dot_fusedf32(line + start, right + start, count);
    }

    if (!unit_diagonal) {
      value /= line[row];
    }

    if (!blaze_numerics_is_finitef32(value)) {
      return BMS_NONFINITE;
    }

    right[row] = value;

    if (transpose) {
      /* The equations still open are those on the other side of this row. */
      start = forward ? row + 1U : 0U;
      count = forward ? dimension - row - 1U : row;
      blaze_kernel_add_scaled_fusedf32(-value, line + start, right + start, count);
    }
  }

  return BMS_SUCCESS;
}

static BMathStatus b_matrixnd_input_validatef32(const real32 *elements, uint32 rows, uint32 columns, size_t stride, size_t capacity,
                                                size_t *out_span) {
  uint32 row;
  uint32 column;

  if (!blaze_matrixnd_layout_validate(elements, rows, columns, stride, capacity, NEXUS_SIZEOF(real32), out_span)) {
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

/* The sums of squares of neighbouring columns over a run of rows, read along the rows. */
static void b_matrixnd_column_squaresf32(const real32 *elements, size_t stride, uint32 rows, uint32 width, real32 *squares) {
  uint32 row;
  uint32 column;

  for (column = 0; column < width; column++) {
    squares[column] = 0;
  }
  for (row = 0; row < rows; row++) {
    const real32 *line = elements + ((size_t)row * stride);

    if (b_kernel_platform_add_squaresf32(line, squares, width)) {
      continue;
    }
    for (column = 0; column < width; column++) {
      squares[column] += line[column] * line[column];
    }
  }
}

/* The length of a column whose sum of squares is at hand; a doubtful sum is measured again with care. */
static real32 b_matrixnd_column_lengthf32(const real32 *column, size_t stride, uint32 rows, real32 squares) {
  real32 largest = 0;
  real32 norm    = 0;
  uint32 row;

  if (squares >= B_MATRIXND_SQUARES_LOW_F32 && squares <= B_MATRIXND_SQUARES_HIGH_F32) {
    return blaze_numerics_sqrtf32(squares);
  }

  for (row = 0; row < rows; row++) {
    largest = blaze_numerics_fmaxf32(largest, blaze_numerics_fabsf32(column[(size_t)row * stride]));
  }
  if (largest == 0) {
    return 0;
  }
  for (row = 0; row < rows; row++) {
    norm = blaze_numerics_hypotf32(norm, column[(size_t)row * stride]);
  }
  return norm;
}

/*
Summary: applies one scaled Householder reflector to one column without overflowing its dot product.
*/
static BMathStatus b_matrixnd_reflector_scaledf32(const real32 *factor, uint32 rows, size_t factor_stride, uint32 index, real32 tau, real32 *right,
                                                  uint32 column, size_t right_stride) {
  uint32 row;
  real32 scale;
  real32 dot;
  real32 coefficient;
  real32 value;

  scale = 0;

  for (row = index; row < rows; row++) {
    scale = blaze_numerics_fmaxf32(scale, blaze_numerics_fabsf32(right[((size_t)row * right_stride) + column]));
  }

  if (scale == 0) {
    return BMS_SUCCESS;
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

  return BMS_SUCCESS;
}

/*
Summary: applies one Householder reflector to a run of columns.
Description: columns whose entries are of ordinary size are done together along
  the rows; the others go one at a time through the scaled form. With
  next_length, the longest column below row 'index' afterwards and its place in
  the run are reported too, the first of equals.
*/
static BMathStatus b_matrixnd_reflector_applyf32(const real32 *factor, uint32 rows, size_t factor_stride, uint32 index, real32 tau, real32 *right,
                                                 uint32 right_columns, size_t right_stride, real32 *next_length, uint32 *next_column) {
  real32        squares[B_MATRIXND_COLUMN_BLOCK];
  real32        remaining[B_MATRIXND_COLUMN_BLOCK];
  real32        coefficient[B_MATRIXND_COLUMN_BLOCK];
  boolean       ordinary[B_MATRIXND_COLUMN_BLOCK];
  const real32 *tail = factor + ((size_t)(index + 1U) * factor_stride) + index;
  BMathStatus   status;
  uint32        below = rows - index - 1U;
  uint32        begin;
  uint32        width;
  uint32        row;
  uint32        column;

  for (begin = 0; begin < right_columns; begin += width) {
    real32 *block = right + begin;
    real32 *head  = block + ((size_t)index * right_stride);
    real32 *body  = block + ((size_t)(index + 1U) * right_stride);

    width = right_columns - begin < B_MATRIXND_COLUMN_BLOCK ? right_columns - begin : B_MATRIXND_COLUMN_BLOCK;
    b_matrixnd_column_squaresf32(head, right_stride, rows - index, width, squares);

    /* The reflector starts with one, so the head row opens every dot product. */
    for (column = 0; column < width; column++) {
      ordinary[column]    = (boolean)(squares[column] >= B_MATRIXND_SQUARES_LOW_F32 && squares[column] <= B_MATRIXND_SQUARES_HIGH_F32);
      coefficient[column] = head[column];
      remaining[column]   = 0;
    }
    if (!b_kernel_platform_column_dotsf32(tail, factor_stride, body, right_stride, below, width, coefficient)) {
      for (row = 0; row < below; row++) {
        blaze_kernel_add_scaled_fusedf32(tail[(size_t)row * factor_stride], body + ((size_t)row * right_stride), coefficient, width);
      }
    }
    for (column = 0; column < width; column++) {
      coefficient[column] = ordinary[column] ? -(tau * coefficient[column]) : 0;
      if (!blaze_numerics_is_finitef32(coefficient[column])) {
        return BMS_NONFINITE;
      }
      head[column] += coefficient[column];
    }
    if (!b_kernel_platform_column_updatef32(tail, factor_stride, coefficient, body, right_stride, below, width, remaining)) {
      for (row = 0; row < below; row++) {
        blaze_kernel_add_scaled_fusedf32(tail[(size_t)row * factor_stride], coefficient, body + ((size_t)row * right_stride), width);
      }
      b_matrixnd_column_squaresf32(body, right_stride, below, width, remaining);
    }

    for (column = 0; column < width; column++) {
      if (!ordinary[column]) {
        status = b_matrixnd_reflector_scaledf32(factor, rows, factor_stride, index, tau, right, begin + column, right_stride);
        if (status != BMS_SUCCESS) {
          return status;
        }
        b_matrixnd_column_squaresf32(body + column, right_stride, below, 1U, remaining + column);
      }
      if (next_length != NULL) {
        real32 length = b_matrixnd_column_lengthf32(body + column, right_stride, below, remaining[column]);

        if (!blaze_numerics_is_finitef32(length)) {
          return BMS_NONFINITE;
        }
        if (length > *next_length) {
          *next_length = length;
          *next_column = begin + column;
        }
      }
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

  if (nexus_memory_ranges_overlap(factor->elements, factor_span, right->elements, right_span)) {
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

  if (right->columns == 1U && right->row_stride == 1U) {
    return b_matrixnd_vector_solvef32(factor, forward, transpose, unit_diagonal, right->elements);
  }

  for (iteration = 0; iteration < dimension; iteration++) {
    real32 *target;

    row    = forward ? iteration : dimension - iteration - 1U;
    target = right->elements + ((size_t)row * right->row_stride);

    /* Every right-hand side takes the same steps in the same order, one solved row at a time. */
    for (k = forward ? 0U : row + 1U; k < (forward ? row : dimension); k++) {
      coefficient = transpose ? factor->elements[((size_t)k * factor->row_stride) + row] : factor->elements[((size_t)row * factor->row_stride) + k];
      blaze_kernel_add_scaled_fusedf32(-coefficient, right->elements + ((size_t)k * right->row_stride), target, right->columns);
    }

    if (!unit_diagonal) {
      for (column = 0; column < right->columns; column++) {
        target[column] /= factor->elements[((size_t)row * factor->row_stride) + row];
      }
    }

    if (!b_matrixnd_run_is_finitef32(target, right->columns)) {
      return BMS_NONFINITE;
    }
  }

  return BMS_SUCCESS;
}

static void b_matrixnd_swapf32(real32 *first, real32 *second, uint32 count) {
  uint32 index;

  for (index = 0; index < count; index++) {
    real32 value = first[index];

    first[index]  = second[index];
    second[index] = value;
  }
}

/*
out -= left * right, each element gaining its terms in the order of the inner index. left and right
share the matrix's row stride, as does out.
*/
static void b_matrixnd_subtract_productf32(const real32 *left, const real32 *right, size_t stride, real32 *out, uint32 rows, uint32 inner,
                                           uint32 columns) {
  uint32 row;
  uint32 index;

  if (b_kernel_platform_matrix_subtract_fusedf32(left, stride, right, stride, out, stride, rows, inner, columns)) {
    return;
  }

  for (row = 0; row < rows; row++) {
    for (index = 0; index < inner; index++) {
      blaze_kernel_add_scaled_fusedf32(-left[((size_t)row * stride) + index], right + ((size_t)index * stride), out + ((size_t)row * stride),
                                       columns);
    }
  }
}

BMathStatus blaze_matrixnd_lu_factorf32(BMatrixNdf32 *matrix, uint32 *pivots, size_t pivot_capacity) {
  BMathStatus status;
  size_t      matrix_span;
  size_t      pivot_span;
  uint32      count;
  uint32      column;
  uint32      block;
  uint32      end;
  uint32      row;
  uint32      pivot;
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

  if (!blaze_matrixnd_layout_validate(pivots, 1U, count, count, pivot_capacity, NEXUS_SIZEOF(uint32), &pivot_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (nexus_memory_ranges_overlap(matrix->elements, matrix_span, pivots, pivot_span)) {
    return BMS_OVERLAP;
  }

  /*
  Panel by panel: the panel's columns are factored one at a time, then the rows of U to its right are
  solved and the rest is updated with one product. Every element meets the same operations in the same
  order as when each column updates the whole matrix, so the factors are the same bit for bit.
  */
  for (block = 0; block < count; block = end) {
    end = count - block > B_MATRIXND_LU_BLOCK ? block + B_MATRIXND_LU_BLOCK : count;

    for (column = block; column < end; column++) {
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
        b_matrixnd_swapf32(matrix->elements + ((size_t)column * matrix->row_stride), matrix->elements + ((size_t)pivot * matrix->row_stride),
                           matrix->columns);
      }

      for (row = column + 1U; row < matrix->rows; row++) {
        real32 *line = matrix->elements + ((size_t)row * matrix->row_stride);

        multiplier   = line[column] / matrix->elements[((size_t)column * matrix->row_stride) + column];
        line[column] = multiplier;

        blaze_kernel_add_scaled_fusedf32(-multiplier, matrix->elements + ((size_t)column * matrix->row_stride) + column + 1U, line + column + 1U,
                                         (size_t)end - column - 1U);

        if (!b_matrixnd_run_is_finitef32(line + column + 1U, (size_t)end - column - 1U)) {
          return BMS_NONFINITE;
        }
      }
    }

    if (end >= matrix->columns) {
      continue;
    }

    for (row = block + 1U; row < end; row++) {
      real32 *line = matrix->elements + ((size_t)row * matrix->row_stride);

      b_matrixnd_subtract_productf32(line + block, matrix->elements + ((size_t)block * matrix->row_stride) + end, matrix->row_stride, line + end, 1U,
                                     row - block, matrix->columns - end);
    }

    if (end < matrix->rows) {
      b_matrixnd_subtract_productf32(
          matrix->elements + ((size_t)end * matrix->row_stride) + block, matrix->elements + ((size_t)block * matrix->row_stride) + end,
          matrix->row_stride, matrix->elements + ((size_t)end * matrix->row_stride) + end, matrix->rows - end, end - block, matrix->columns - end);
    }

    for (row = block + 1U; row < matrix->rows; row++) {
      if (!b_matrixnd_run_is_finitef32(matrix->elements + ((size_t)row * matrix->row_stride) + end, (size_t)matrix->columns - end)) {
        return BMS_NONFINITE;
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

  if (!blaze_matrixnd_layout_validate(pivots, 1U, dimension, dimension, pivot_capacity, NEXUS_SIZEOF(uint32), &pivot_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (nexus_memory_ranges_overlap(factor->elements, factor_span, right->elements, right_span) ||
      nexus_memory_ranges_overlap(pivots, pivot_span, right->elements, right_span)) {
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

/* The largest magnitude among finite elements. */
static real32 b_matrixnd_magnitudef32(const real32 *elements, uint32 rows, uint32 columns, size_t stride) {
  real32 largest = 0;
  uint32 row;
  uint32 column;

  for (row = 0; row < rows; row++) {
    for (column = 0; column < columns; column++) {
      real32 magnitude = blaze_numerics_fabsf32(elements[((size_t)row * stride) + column]);

      largest = magnitude > largest ? magnitude : largest;
    }
  }

  return largest;
}

BMathStatus blaze_matrixnd_cholesky_factorf32(BMatrixNdf32 *matrix, real32 relative_symmetry_tolerance) {
  BMathStatus status;
  size_t      span;
  uint32      row;
  uint32      column;
  uint32      block;
  uint32      end;
  uint32      first;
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

  /*
  Every pair of mirrored elements, a square tile at a time so that the transposed side stays in cache.
  Equal elements need no arithmetic, and the largest magnitude is only wanted when a pair differs.
  */
  scale = 0;

  for (block = 0; block < matrix->rows; block += B_MATRIXND_CHOLESKY_STRIP) {
    end = matrix->rows - block > B_MATRIXND_CHOLESKY_STRIP ? block + B_MATRIXND_CHOLESKY_STRIP : matrix->rows;

    for (first = 0; first <= block; first += B_MATRIXND_CHOLESKY_STRIP) {
      for (row = block; row < end; row++) {
        for (column = first; column < row && column < first + B_MATRIXND_CHOLESKY_STRIP; column++) {
          real32 lower = matrix->elements[((size_t)row * matrix->row_stride) + column];
          real32 upper = matrix->elements[((size_t)column * matrix->row_stride) + row];

          if (lower == upper) {
            continue;
          }

          if (relative_symmetry_tolerance == 0) {
            return BMS_INVALID_ARGUMENT;
          }

          if (scale == 0) {
            scale = b_matrixnd_magnitudef32(matrix->elements, matrix->rows, matrix->columns, matrix->row_stride);
          }

          value = (lower / scale) - (upper / scale);

          if (blaze_numerics_fabsf32(value) > relative_symmetry_tolerance) {
            return BMS_INVALID_ARGUMENT;
          }
        }
      }
    }
  }

  /*
  Panel by panel. A finished column is mirrored above the diagonal, where it lies along a row and serves
  as the right factor of the updates; the upper triangle is cleared at the end. Each element loses its
  terms in the order of the columns, every step a fused multiply-add.
  */
  for (block = 0; block < matrix->rows; block = end) {
    end = matrix->rows - block > B_MATRIXND_CHOLESKY_BLOCK ? block + B_MATRIXND_CHOLESKY_BLOCK : matrix->rows;

    for (column = block; column < end; column++) {
      real32 *pivot_row = matrix->elements + ((size_t)column * matrix->row_stride);

      value = pivot_row[column];

      if (!blaze_numerics_is_finitef32(value)) {
        return BMS_NONFINITE;
      }

      if (!(value > 0)) {
        return BMS_NOT_POSITIVE_DEFINITE;
      }

      value             = blaze_numerics_sqrtf32(value);
      pivot_row[column] = value;

      for (row = column + 1U; row < end; row++) {
        pivot_row[row] = matrix->elements[((size_t)row * matrix->row_stride) + column] / value;
      }

      for (row = column + 1U; row < matrix->rows; row++) {
        real32 *line  = matrix->elements + ((size_t)row * matrix->row_stride);
        uint32  width = (row < end ? row + 1U : end) - (column + 1U);

        line[column] /= value;

        if (!blaze_numerics_is_finitef32(line[column])) {
          return BMS_NONFINITE;
        }

        blaze_kernel_add_scaled_fusedf32(-line[column], pivot_row + column + 1U, line + column + 1U, width);
      }
    }

    if (end == matrix->rows) {
      continue;
    }

    for (column = block; column < end; column++) {
      for (row = end; row < matrix->rows; row++) {
        matrix->elements[((size_t)column * matrix->row_stride) + row] = matrix->elements[((size_t)row * matrix->row_stride) + column];
      }
    }

    for (column = end; column < matrix->rows; column += B_MATRIXND_CHOLESKY_STRIP) {
      uint32 width = matrix->rows - column < B_MATRIXND_CHOLESKY_STRIP ? matrix->rows - column : B_MATRIXND_CHOLESKY_STRIP;

      b_matrixnd_subtract_productf32(matrix->elements + ((size_t)column * matrix->row_stride) + block,
                                     matrix->elements + ((size_t)block * matrix->row_stride) + column, matrix->row_stride,
                                     matrix->elements + ((size_t)column * matrix->row_stride) + column, matrix->rows - column, end - block, width);
    }
  }

  for (row = 0; row < matrix->rows; row++) {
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
  boolean     measured = FALSE;
  uint32      width;
  real32      squares[B_MATRIXND_COLUMN_BLOCK];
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

  if (!blaze_matrixnd_layout_validate(tau, 1U, count, count, tau_capacity, NEXUS_SIZEOF(real32), &tau_span) ||
      !blaze_matrixnd_layout_validate(permutation, 1U, matrix->columns, matrix->columns, permutation_capacity, NEXUS_SIZEOF(uint32),
                                      &permutation_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (nexus_memory_ranges_overlap(matrix->elements, matrix_span, tau, tau_span) ||
      nexus_memory_ranges_overlap(matrix->elements, matrix_span, permutation, permutation_span) ||
      nexus_memory_ranges_overlap(tau, tau_span, permutation, permutation_span) ||
      nexus_memory_ranges_overlap(out_rank, NEXUS_SIZEOF(*out_rank), matrix->elements, matrix_span) ||
      nexus_memory_ranges_overlap(out_rank, NEXUS_SIZEOF(*out_rank), tau, tau_span) ||
      nexus_memory_ranges_overlap(out_rank, NEXUS_SIZEOF(*out_rank), permutation, permutation_span)) {
    return BMS_OVERLAP;
  }

  *out_rank = 0U;

  for (column = 0; column < matrix->columns; column++) {
    permutation[column] = column;
  }

  for (index = 0; index < count; index++) {
    if (!measured) {
      /* Recompute norms instead of losing significance through downdates. */
      best_norm = 0;
      pivot     = index;

      for (candidate = index; candidate < matrix->columns; candidate += width) {
        const real32 *top = matrix->elements + ((size_t)index * matrix->row_stride) + candidate;

        width = matrix->columns - candidate < B_MATRIXND_COLUMN_BLOCK ? matrix->columns - candidate : B_MATRIXND_COLUMN_BLOCK;
        b_matrixnd_column_squaresf32(top, matrix->row_stride, matrix->rows - index, width, squares);

        for (column = 0; column < width; column++) {
          norm = b_matrixnd_column_lengthf32(top + column, matrix->row_stride, matrix->rows - index, squares[column]);

          if (!blaze_numerics_is_finitef32(norm)) {
            return BMS_NONFINITE;
          }

          if (norm > best_norm) {
            best_norm = norm;
            pivot     = candidate + column;
          }
        }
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
      measured   = FALSE;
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
    /* The update measures what is left of each column, which picks the next pivot. */
    measured  = (boolean)(index + 1U < count && tau[index] != 0);
    best_norm = 0;
    pivot     = index + 1U;
    if (tau[index] != 0) {
      uint32 next = 0;

      status = b_matrixnd_reflector_applyf32(matrix->elements, matrix->rows, matrix->row_stride, index, tau[index], matrix->elements + index + 1U,
                                             matrix->columns - index - 1U, matrix->row_stride, measured ? &best_norm : NULL, &next);
      if (status != BMS_SUCCESS) {
        return status;
      }
      pivot += next;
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

  if (!blaze_matrixnd_layout_validate(tau, 1U, count, count, tau_capacity, NEXUS_SIZEOF(real32), &tau_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (nexus_memory_ranges_overlap(factor->elements, factor_span, right->elements, right_span) ||
      nexus_memory_ranges_overlap(tau, tau_span, right->elements, right_span)) {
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
                                           right->row_stride, NULL, NULL);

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

  if (!blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, NEXUS_SIZEOF(real32), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (factor->rows < factor->columns || right->rows != factor->rows || out->rows != factor->columns || out->columns != right->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  if (tau_capacity < factor->columns || permutation_capacity < factor->columns) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  if (!blaze_matrixnd_layout_validate(tau, 1U, factor->columns, factor->columns, tau_capacity, NEXUS_SIZEOF(real32), &tau_span) ||
      !blaze_matrixnd_layout_validate(permutation, 1U, factor->columns, factor->columns, permutation_capacity, NEXUS_SIZEOF(uint32),
                                      &permutation_span)) {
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

  if (!blaze_matrixnd_layout_validate(workspace, 1U, 1U, 1U, workspace_count, NEXUS_SIZEOF(real32), &workspace_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  workspace_span = required * NEXUS_SIZEOF(real32);

  if (workspace_span > (size_t)-1 - (size_t)workspace || nexus_memory_ranges_overlap(workspace, workspace_span, factor->elements, factor_span) ||
      nexus_memory_ranges_overlap(workspace, workspace_span, right->elements, right_span) ||
      nexus_memory_ranges_overlap(workspace, workspace_span, out->elements, out_span) ||
      nexus_memory_ranges_overlap(workspace, workspace_span, tau, tau_span) ||
      nexus_memory_ranges_overlap(workspace, workspace_span, permutation, permutation_span) ||
      nexus_memory_ranges_overlap(out->elements, out_span, factor->elements, factor_span) ||
      nexus_memory_ranges_overlap(out->elements, out_span, tau, tau_span) ||
      nexus_memory_ranges_overlap(out->elements, out_span, permutation, permutation_span)) {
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

/* Whether a run of values is free of NaN and infinity; written so that it vectorizes. */
static boolean b_matrixnd_run_is_finitef64(const real64 *values, size_t count) {
  uint32 finite = 1;
  size_t index;

  for (index = 0; index < count; index++) {
    finite &= (uint32)(blaze_numerics_fabsf64(values[index]) <= REAL64_MAX_VAL);
  }

  return (boolean)(finite != 0);
}

/*
The triangular solve for one contiguous right-hand side. Each form keeps the
factor's run contiguous: rows of the factor as given are dotted with the solved
part, and rows of a transposed factor are subtracted from the rest.
*/
static BMathStatus b_matrixnd_vector_solvef64(const BMatrixNdConstf64 *factor, boolean forward, boolean transpose, boolean unit_diagonal,
                                              real64 *right) {
  uint32 dimension = factor->rows;
  uint32 iteration;

  for (iteration = 0; iteration < dimension; iteration++) {
    uint32        row   = forward ? iteration : dimension - iteration - 1U;
    const real64 *line  = factor->elements + ((size_t)row * factor->row_stride);
    uint32        start = forward ? 0U : row + 1U;
    uint32        count = forward ? row : dimension - row - 1U;
    real64        value = right[row];

    if (!transpose) {
      value -= blaze_kernel_dot_fusedf64(line + start, right + start, count);
    }

    if (!unit_diagonal) {
      value /= line[row];
    }

    if (!blaze_numerics_is_finitef64(value)) {
      return BMS_NONFINITE;
    }

    right[row] = value;

    if (transpose) {
      /* The equations still open are those on the other side of this row. */
      start = forward ? row + 1U : 0U;
      count = forward ? dimension - row - 1U : row;
      blaze_kernel_add_scaled_fusedf64(-value, line + start, right + start, count);
    }
  }

  return BMS_SUCCESS;
}

static BMathStatus b_matrixnd_input_validatef64(const real64 *elements, uint32 rows, uint32 columns, size_t stride, size_t capacity,
                                                size_t *out_span) {
  uint32 row;
  uint32 column;

  if (!blaze_matrixnd_layout_validate(elements, rows, columns, stride, capacity, NEXUS_SIZEOF(real64), out_span)) {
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

/* The sums of squares of neighbouring columns over a run of rows, read along the rows. */
static void b_matrixnd_column_squaresf64(const real64 *elements, size_t stride, uint32 rows, uint32 width, real64 *squares) {
  uint32 row;
  uint32 column;

  for (column = 0; column < width; column++) {
    squares[column] = 0;
  }
  for (row = 0; row < rows; row++) {
    const real64 *line = elements + ((size_t)row * stride);

    if (b_kernel_platform_add_squaresf64(line, squares, width)) {
      continue;
    }
    for (column = 0; column < width; column++) {
      squares[column] += line[column] * line[column];
    }
  }
}

/* The length of a column whose sum of squares is at hand; a doubtful sum is measured again with care. */
static real64 b_matrixnd_column_lengthf64(const real64 *column, size_t stride, uint32 rows, real64 squares) {
  real64 largest = 0;
  real64 norm    = 0;
  uint32 row;

  if (squares >= B_MATRIXND_SQUARES_LOW_F64 && squares <= B_MATRIXND_SQUARES_HIGH_F64) {
    return blaze_numerics_sqrtf64(squares);
  }

  for (row = 0; row < rows; row++) {
    largest = blaze_numerics_fmaxf64(largest, blaze_numerics_fabsf64(column[(size_t)row * stride]));
  }
  if (largest == 0) {
    return 0;
  }
  for (row = 0; row < rows; row++) {
    norm = blaze_numerics_hypotf64(norm, column[(size_t)row * stride]);
  }
  return norm;
}

/*
Summary: applies one scaled Householder reflector to one column without overflowing its dot product.
*/
static BMathStatus b_matrixnd_reflector_scaledf64(const real64 *factor, uint32 rows, size_t factor_stride, uint32 index, real64 tau, real64 *right,
                                                  uint32 column, size_t right_stride) {
  uint32 row;
  real64 scale;
  real64 dot;
  real64 coefficient;
  real64 value;

  scale = 0;

  for (row = index; row < rows; row++) {
    scale = blaze_numerics_fmaxf64(scale, blaze_numerics_fabsf64(right[((size_t)row * right_stride) + column]));
  }

  if (scale == 0) {
    return BMS_SUCCESS;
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

  return BMS_SUCCESS;
}

/*
Summary: applies one Householder reflector to a run of columns.
Description: columns whose entries are of ordinary size are done together along
  the rows; the others go one at a time through the scaled form. With
  next_length, the longest column below row 'index' afterwards and its place in
  the run are reported too, the first of equals.
*/
static BMathStatus b_matrixnd_reflector_applyf64(const real64 *factor, uint32 rows, size_t factor_stride, uint32 index, real64 tau, real64 *right,
                                                 uint32 right_columns, size_t right_stride, real64 *next_length, uint32 *next_column) {
  real64        squares[B_MATRIXND_COLUMN_BLOCK];
  real64        remaining[B_MATRIXND_COLUMN_BLOCK];
  real64        coefficient[B_MATRIXND_COLUMN_BLOCK];
  boolean       ordinary[B_MATRIXND_COLUMN_BLOCK];
  const real64 *tail = factor + ((size_t)(index + 1U) * factor_stride) + index;
  BMathStatus   status;
  uint32        below = rows - index - 1U;
  uint32        begin;
  uint32        width;
  uint32        row;
  uint32        column;

  for (begin = 0; begin < right_columns; begin += width) {
    real64 *block = right + begin;
    real64 *head  = block + ((size_t)index * right_stride);
    real64 *body  = block + ((size_t)(index + 1U) * right_stride);

    width = right_columns - begin < B_MATRIXND_COLUMN_BLOCK ? right_columns - begin : B_MATRIXND_COLUMN_BLOCK;
    b_matrixnd_column_squaresf64(head, right_stride, rows - index, width, squares);

    /* The reflector starts with one, so the head row opens every dot product. */
    for (column = 0; column < width; column++) {
      ordinary[column]    = (boolean)(squares[column] >= B_MATRIXND_SQUARES_LOW_F64 && squares[column] <= B_MATRIXND_SQUARES_HIGH_F64);
      coefficient[column] = head[column];
      remaining[column]   = 0;
    }
    if (!b_kernel_platform_column_dotsf64(tail, factor_stride, body, right_stride, below, width, coefficient)) {
      for (row = 0; row < below; row++) {
        blaze_kernel_add_scaled_fusedf64(tail[(size_t)row * factor_stride], body + ((size_t)row * right_stride), coefficient, width);
      }
    }
    for (column = 0; column < width; column++) {
      coefficient[column] = ordinary[column] ? -(tau * coefficient[column]) : 0;
      if (!blaze_numerics_is_finitef64(coefficient[column])) {
        return BMS_NONFINITE;
      }
      head[column] += coefficient[column];
    }
    if (!b_kernel_platform_column_updatef64(tail, factor_stride, coefficient, body, right_stride, below, width, remaining)) {
      for (row = 0; row < below; row++) {
        blaze_kernel_add_scaled_fusedf64(tail[(size_t)row * factor_stride], coefficient, body + ((size_t)row * right_stride), width);
      }
      b_matrixnd_column_squaresf64(body, right_stride, below, width, remaining);
    }

    for (column = 0; column < width; column++) {
      if (!ordinary[column]) {
        status = b_matrixnd_reflector_scaledf64(factor, rows, factor_stride, index, tau, right, begin + column, right_stride);
        if (status != BMS_SUCCESS) {
          return status;
        }
        b_matrixnd_column_squaresf64(body + column, right_stride, below, 1U, remaining + column);
      }
      if (next_length != NULL) {
        real64 length = b_matrixnd_column_lengthf64(body + column, right_stride, below, remaining[column]);

        if (!blaze_numerics_is_finitef64(length)) {
          return BMS_NONFINITE;
        }
        if (length > *next_length) {
          *next_length = length;
          *next_column = begin + column;
        }
      }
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

  if (nexus_memory_ranges_overlap(factor->elements, factor_span, right->elements, right_span)) {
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

  if (right->columns == 1U && right->row_stride == 1U) {
    return b_matrixnd_vector_solvef64(factor, forward, transpose, unit_diagonal, right->elements);
  }

  for (iteration = 0; iteration < dimension; iteration++) {
    real64 *target;

    row    = forward ? iteration : dimension - iteration - 1U;
    target = right->elements + ((size_t)row * right->row_stride);

    /* Every right-hand side takes the same steps in the same order, one solved row at a time. */
    for (k = forward ? 0U : row + 1U; k < (forward ? row : dimension); k++) {
      coefficient = transpose ? factor->elements[((size_t)k * factor->row_stride) + row] : factor->elements[((size_t)row * factor->row_stride) + k];
      blaze_kernel_add_scaled_fusedf64(-coefficient, right->elements + ((size_t)k * right->row_stride), target, right->columns);
    }

    if (!unit_diagonal) {
      for (column = 0; column < right->columns; column++) {
        target[column] /= factor->elements[((size_t)row * factor->row_stride) + row];
      }
    }

    if (!b_matrixnd_run_is_finitef64(target, right->columns)) {
      return BMS_NONFINITE;
    }
  }

  return BMS_SUCCESS;
}

static void b_matrixnd_swapf64(real64 *first, real64 *second, uint32 count) {
  uint32 index;

  for (index = 0; index < count; index++) {
    real64 value = first[index];

    first[index]  = second[index];
    second[index] = value;
  }
}

/*
out -= left * right, each element gaining its terms in the order of the inner index. left and right
share the matrix's row stride, as does out.
*/
static void b_matrixnd_subtract_productf64(const real64 *left, const real64 *right, size_t stride, real64 *out, uint32 rows, uint32 inner,
                                           uint32 columns) {
  uint32 row;
  uint32 index;

  if (b_kernel_platform_matrix_subtract_fusedf64(left, stride, right, stride, out, stride, rows, inner, columns)) {
    return;
  }

  for (row = 0; row < rows; row++) {
    for (index = 0; index < inner; index++) {
      blaze_kernel_add_scaled_fusedf64(-left[((size_t)row * stride) + index], right + ((size_t)index * stride), out + ((size_t)row * stride),
                                       columns);
    }
  }
}

BMathStatus blaze_matrixnd_lu_factorf64(BMatrixNdf64 *matrix, uint32 *pivots, size_t pivot_capacity) {
  BMathStatus status;
  size_t      matrix_span;
  size_t      pivot_span;
  uint32      count;
  uint32      column;
  uint32      block;
  uint32      end;
  uint32      row;
  uint32      pivot;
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

  if (!blaze_matrixnd_layout_validate(pivots, 1U, count, count, pivot_capacity, NEXUS_SIZEOF(uint32), &pivot_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (nexus_memory_ranges_overlap(matrix->elements, matrix_span, pivots, pivot_span)) {
    return BMS_OVERLAP;
  }

  /*
  Panel by panel: the panel's columns are factored one at a time, then the rows of U to its right are
  solved and the rest is updated with one product. Every element meets the same operations in the same
  order as when each column updates the whole matrix, so the factors are the same bit for bit.
  */
  for (block = 0; block < count; block = end) {
    end = count - block > B_MATRIXND_LU_BLOCK ? block + B_MATRIXND_LU_BLOCK : count;

    for (column = block; column < end; column++) {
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
        b_matrixnd_swapf64(matrix->elements + ((size_t)column * matrix->row_stride), matrix->elements + ((size_t)pivot * matrix->row_stride),
                           matrix->columns);
      }

      for (row = column + 1U; row < matrix->rows; row++) {
        real64 *line = matrix->elements + ((size_t)row * matrix->row_stride);

        multiplier   = line[column] / matrix->elements[((size_t)column * matrix->row_stride) + column];
        line[column] = multiplier;

        blaze_kernel_add_scaled_fusedf64(-multiplier, matrix->elements + ((size_t)column * matrix->row_stride) + column + 1U, line + column + 1U,
                                         (size_t)end - column - 1U);

        if (!b_matrixnd_run_is_finitef64(line + column + 1U, (size_t)end - column - 1U)) {
          return BMS_NONFINITE;
        }
      }
    }

    if (end >= matrix->columns) {
      continue;
    }

    for (row = block + 1U; row < end; row++) {
      real64 *line = matrix->elements + ((size_t)row * matrix->row_stride);

      b_matrixnd_subtract_productf64(line + block, matrix->elements + ((size_t)block * matrix->row_stride) + end, matrix->row_stride, line + end, 1U,
                                     row - block, matrix->columns - end);
    }

    if (end < matrix->rows) {
      b_matrixnd_subtract_productf64(
          matrix->elements + ((size_t)end * matrix->row_stride) + block, matrix->elements + ((size_t)block * matrix->row_stride) + end,
          matrix->row_stride, matrix->elements + ((size_t)end * matrix->row_stride) + end, matrix->rows - end, end - block, matrix->columns - end);
    }

    for (row = block + 1U; row < matrix->rows; row++) {
      if (!b_matrixnd_run_is_finitef64(matrix->elements + ((size_t)row * matrix->row_stride) + end, (size_t)matrix->columns - end)) {
        return BMS_NONFINITE;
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

  if (!blaze_matrixnd_layout_validate(pivots, 1U, dimension, dimension, pivot_capacity, NEXUS_SIZEOF(uint32), &pivot_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (nexus_memory_ranges_overlap(factor->elements, factor_span, right->elements, right_span) ||
      nexus_memory_ranges_overlap(pivots, pivot_span, right->elements, right_span)) {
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

/* The largest magnitude among finite elements. */
static real64 b_matrixnd_magnitudef64(const real64 *elements, uint32 rows, uint32 columns, size_t stride) {
  real64 largest = 0;
  uint32 row;
  uint32 column;

  for (row = 0; row < rows; row++) {
    for (column = 0; column < columns; column++) {
      real64 magnitude = blaze_numerics_fabsf64(elements[((size_t)row * stride) + column]);

      largest = magnitude > largest ? magnitude : largest;
    }
  }

  return largest;
}

BMathStatus blaze_matrixnd_cholesky_factorf64(BMatrixNdf64 *matrix, real64 relative_symmetry_tolerance) {
  BMathStatus status;
  size_t      span;
  uint32      row;
  uint32      column;
  uint32      block;
  uint32      end;
  uint32      first;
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

  /*
  Every pair of mirrored elements, a square tile at a time so that the transposed side stays in cache.
  Equal elements need no arithmetic, and the largest magnitude is only wanted when a pair differs.
  */
  scale = 0;

  for (block = 0; block < matrix->rows; block += B_MATRIXND_CHOLESKY_STRIP) {
    end = matrix->rows - block > B_MATRIXND_CHOLESKY_STRIP ? block + B_MATRIXND_CHOLESKY_STRIP : matrix->rows;

    for (first = 0; first <= block; first += B_MATRIXND_CHOLESKY_STRIP) {
      for (row = block; row < end; row++) {
        for (column = first; column < row && column < first + B_MATRIXND_CHOLESKY_STRIP; column++) {
          real64 lower = matrix->elements[((size_t)row * matrix->row_stride) + column];
          real64 upper = matrix->elements[((size_t)column * matrix->row_stride) + row];

          if (lower == upper) {
            continue;
          }

          if (relative_symmetry_tolerance == 0) {
            return BMS_INVALID_ARGUMENT;
          }

          if (scale == 0) {
            scale = b_matrixnd_magnitudef64(matrix->elements, matrix->rows, matrix->columns, matrix->row_stride);
          }

          value = (lower / scale) - (upper / scale);

          if (blaze_numerics_fabsf64(value) > relative_symmetry_tolerance) {
            return BMS_INVALID_ARGUMENT;
          }
        }
      }
    }
  }

  /*
  Panel by panel. A finished column is mirrored above the diagonal, where it lies along a row and serves
  as the right factor of the updates; the upper triangle is cleared at the end. Each element loses its
  terms in the order of the columns, every step a fused multiply-add.
  */
  for (block = 0; block < matrix->rows; block = end) {
    end = matrix->rows - block > B_MATRIXND_CHOLESKY_BLOCK ? block + B_MATRIXND_CHOLESKY_BLOCK : matrix->rows;

    for (column = block; column < end; column++) {
      real64 *pivot_row = matrix->elements + ((size_t)column * matrix->row_stride);

      value = pivot_row[column];

      if (!blaze_numerics_is_finitef64(value)) {
        return BMS_NONFINITE;
      }

      if (!(value > 0)) {
        return BMS_NOT_POSITIVE_DEFINITE;
      }

      value             = blaze_numerics_sqrtf64(value);
      pivot_row[column] = value;

      for (row = column + 1U; row < end; row++) {
        pivot_row[row] = matrix->elements[((size_t)row * matrix->row_stride) + column] / value;
      }

      for (row = column + 1U; row < matrix->rows; row++) {
        real64 *line  = matrix->elements + ((size_t)row * matrix->row_stride);
        uint32  width = (row < end ? row + 1U : end) - (column + 1U);

        line[column] /= value;

        if (!blaze_numerics_is_finitef64(line[column])) {
          return BMS_NONFINITE;
        }

        blaze_kernel_add_scaled_fusedf64(-line[column], pivot_row + column + 1U, line + column + 1U, width);
      }
    }

    if (end == matrix->rows) {
      continue;
    }

    for (column = block; column < end; column++) {
      for (row = end; row < matrix->rows; row++) {
        matrix->elements[((size_t)column * matrix->row_stride) + row] = matrix->elements[((size_t)row * matrix->row_stride) + column];
      }
    }

    for (column = end; column < matrix->rows; column += B_MATRIXND_CHOLESKY_STRIP) {
      uint32 width = matrix->rows - column < B_MATRIXND_CHOLESKY_STRIP ? matrix->rows - column : B_MATRIXND_CHOLESKY_STRIP;

      b_matrixnd_subtract_productf64(matrix->elements + ((size_t)column * matrix->row_stride) + block,
                                     matrix->elements + ((size_t)block * matrix->row_stride) + column, matrix->row_stride,
                                     matrix->elements + ((size_t)column * matrix->row_stride) + column, matrix->rows - column, end - block, width);
    }
  }

  for (row = 0; row < matrix->rows; row++) {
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
  boolean     measured = FALSE;
  uint32      width;
  real64      squares[B_MATRIXND_COLUMN_BLOCK];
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

  if (!blaze_matrixnd_layout_validate(tau, 1U, count, count, tau_capacity, NEXUS_SIZEOF(real64), &tau_span) ||
      !blaze_matrixnd_layout_validate(permutation, 1U, matrix->columns, matrix->columns, permutation_capacity, NEXUS_SIZEOF(uint32),
                                      &permutation_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (nexus_memory_ranges_overlap(matrix->elements, matrix_span, tau, tau_span) ||
      nexus_memory_ranges_overlap(matrix->elements, matrix_span, permutation, permutation_span) ||
      nexus_memory_ranges_overlap(tau, tau_span, permutation, permutation_span) ||
      nexus_memory_ranges_overlap(out_rank, NEXUS_SIZEOF(*out_rank), matrix->elements, matrix_span) ||
      nexus_memory_ranges_overlap(out_rank, NEXUS_SIZEOF(*out_rank), tau, tau_span) ||
      nexus_memory_ranges_overlap(out_rank, NEXUS_SIZEOF(*out_rank), permutation, permutation_span)) {
    return BMS_OVERLAP;
  }

  *out_rank = 0U;

  for (column = 0; column < matrix->columns; column++) {
    permutation[column] = column;
  }

  for (index = 0; index < count; index++) {
    if (!measured) {
      /* Recompute norms instead of losing significance through downdates. */
      best_norm = 0;
      pivot     = index;

      for (candidate = index; candidate < matrix->columns; candidate += width) {
        const real64 *top = matrix->elements + ((size_t)index * matrix->row_stride) + candidate;

        width = matrix->columns - candidate < B_MATRIXND_COLUMN_BLOCK ? matrix->columns - candidate : B_MATRIXND_COLUMN_BLOCK;
        b_matrixnd_column_squaresf64(top, matrix->row_stride, matrix->rows - index, width, squares);

        for (column = 0; column < width; column++) {
          norm = b_matrixnd_column_lengthf64(top + column, matrix->row_stride, matrix->rows - index, squares[column]);

          if (!blaze_numerics_is_finitef64(norm)) {
            return BMS_NONFINITE;
          }

          if (norm > best_norm) {
            best_norm = norm;
            pivot     = candidate + column;
          }
        }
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
      measured   = FALSE;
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
    /* The update measures what is left of each column, which picks the next pivot. */
    measured  = (boolean)(index + 1U < count && tau[index] != 0);
    best_norm = 0;
    pivot     = index + 1U;
    if (tau[index] != 0) {
      uint32 next = 0;

      status = b_matrixnd_reflector_applyf64(matrix->elements, matrix->rows, matrix->row_stride, index, tau[index], matrix->elements + index + 1U,
                                             matrix->columns - index - 1U, matrix->row_stride, measured ? &best_norm : NULL, &next);
      if (status != BMS_SUCCESS) {
        return status;
      }
      pivot += next;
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

  if (!blaze_matrixnd_layout_validate(tau, 1U, count, count, tau_capacity, NEXUS_SIZEOF(real64), &tau_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (nexus_memory_ranges_overlap(factor->elements, factor_span, right->elements, right_span) ||
      nexus_memory_ranges_overlap(tau, tau_span, right->elements, right_span)) {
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
                                           right->row_stride, NULL, NULL);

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

  if (!blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, NEXUS_SIZEOF(real64), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (factor->rows < factor->columns || right->rows != factor->rows || out->rows != factor->columns || out->columns != right->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  if (tau_capacity < factor->columns || permutation_capacity < factor->columns) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  if (!blaze_matrixnd_layout_validate(tau, 1U, factor->columns, factor->columns, tau_capacity, NEXUS_SIZEOF(real64), &tau_span) ||
      !blaze_matrixnd_layout_validate(permutation, 1U, factor->columns, factor->columns, permutation_capacity, NEXUS_SIZEOF(uint32),
                                      &permutation_span)) {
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

  if (!blaze_matrixnd_layout_validate(workspace, 1U, 1U, 1U, workspace_count, NEXUS_SIZEOF(real64), &workspace_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  workspace_span = required * NEXUS_SIZEOF(real64);

  if (workspace_span > (size_t)-1 - (size_t)workspace || nexus_memory_ranges_overlap(workspace, workspace_span, factor->elements, factor_span) ||
      nexus_memory_ranges_overlap(workspace, workspace_span, right->elements, right_span) ||
      nexus_memory_ranges_overlap(workspace, workspace_span, out->elements, out_span) ||
      nexus_memory_ranges_overlap(workspace, workspace_span, tau, tau_span) ||
      nexus_memory_ranges_overlap(workspace, workspace_span, permutation, permutation_span) ||
      nexus_memory_ranges_overlap(out->elements, out_span, factor->elements, factor_span) ||
      nexus_memory_ranges_overlap(out->elements, out_span, tau, tau_span) ||
      nexus_memory_ranges_overlap(out->elements, out_span, permutation, permutation_span)) {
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

/* Validate an ordinary typed array using native byte/address limits. */
BMathStatus blaze_matrixnd_eigen_symmetric_workspace_count_get(uint32 dimension, size_t *out_count) {
  size_t square;
  NEXUS_PROGRAM_PRECONDITION(out_count != NULL, "%s", "workspace count output must not be NULL");
  if (dimension == 0 || (size_t)dimension > (size_t)-1 / dimension) {
    return BMS_INVALID_ARGUMENT;
  }
  square = (size_t)dimension * dimension;
  if (square > (size_t)-1 / 2U) {
    return BMS_INVALID_ARGUMENT;
  }
  *out_count = 2U * square;
  return BMS_SUCCESS;
}

BMathStatus blaze_matrixnd_svd_workspace_count_get(uint32 rows, uint32 columns, size_t *out_count) {
  size_t rectangular;
  size_t square;
  size_t count;
  NEXUS_PROGRAM_PRECONDITION(out_count != NULL, "%s", "workspace count output must not be NULL");
  if (rows == 0 || columns == 0 || (size_t)rows > (size_t)-1 / columns) {
    return BMS_INVALID_ARGUMENT;
  }
  count       = rows < columns ? rows : columns;
  rectangular = (size_t)rows * columns;
  square      = count * count;
  if (square > (size_t)-1 - rectangular || count > (size_t)-1 - rectangular - square) {
    return BMS_INVALID_ARGUMENT;
  }
  *out_count = rectangular + square + count;
  return BMS_SUCCESS;
}

BMathStatus blaze_matrixnd_pseudoinverse_workspace_count_get(uint32 rows, uint32 columns, size_t *out_count) {
  BMathStatus status;
  size_t      needed;
  size_t      count;
  size_t      left;
  size_t      right;
  NEXUS_PROGRAM_PRECONDITION(out_count != NULL, "%s", "workspace count output must not be NULL");
  status = blaze_matrixnd_svd_workspace_count_get(rows, columns, &needed);
  if (status != BMS_SUCCESS) {
    return status;
  }
  count = rows < columns ? rows : columns;
  left  = count * rows;
  right = count * columns;
  if (left > (size_t)-1 - needed) {
    return BMS_INVALID_ARGUMENT;
  }
  needed += left;
  if (right > (size_t)-1 - needed) {
    return BMS_INVALID_ARGUMENT;
  }
  needed += right;
  if (count > (size_t)-1 - needed) {
    return BMS_INVALID_ARGUMENT;
  }
  *out_count = needed + count;
  return BMS_SUCCESS;
}

/* Cyclic Jacobi kernels operate in the native scalar precision, on vectors stored contiguously. */

/* Norms inside these bounds keep the product of two columns' entries well inside the range. */
#define B_MATRIXND_NORM_LOW_F32  1.0e-12F
#define B_MATRIXND_NORM_HIGH_F32 1.0e15F

/* The norm of a vector whose sum of squares is at hand. */
static real32 b_matrixnd_norm_fromf32(real32 squares, const real32 *values, uint32 count) {
  real32 norm = 0;
  uint32 index;

  if (squares >= B_MATRIXND_SQUARES_LOW_F32 && squares <= B_MATRIXND_SQUARES_HIGH_F32) {
    return blaze_numerics_sqrtf32(squares);
  }

  for (index = 0; index < count; index++) {
    norm = blaze_numerics_hypotf32(norm, values[index]);
  }
  return norm;
}

static real32 b_matrixnd_normf32(const real32 *values, uint32 count) {
  return b_matrixnd_norm_fromf32(blaze_kernel_dot_fusedf32(values, values, count), values, count);
}

static real32 b_matrixnd_correlationf32(const real32 *first, const real32 *second, uint32 count, real32 first_norm, real32 second_norm) {
  uint32 index;
  real32 sum;
  real32 correction;
  real32 term;
  real32 next;

  if (first_norm == 0 || second_norm == 0) {
    return 0;
  }

  if (first_norm >= B_MATRIXND_NORM_LOW_F32 && first_norm <= B_MATRIXND_NORM_HIGH_F32 && second_norm >= B_MATRIXND_NORM_LOW_F32 &&
      second_norm <= B_MATRIXND_NORM_HIGH_F32) {
    return (blaze_kernel_dot_fusedf32(first, second, count) / first_norm) / second_norm;
  }

  sum        = 0;
  correction = 0;
  for (index = 0; index < count; index++) {
    term       = ((first[index] / first_norm) * (second[index] / second_norm)) - correction;
    next       = sum + term;
    correction = (next - sum) - term;
    sum        = next;
  }
  return sum;
}

/*
Turns two vectors through a plane rotation. With 'squares', the sums of squares of the results come back
there, and the return is FALSE when a result is not finite.
*/
static boolean b_matrixnd_rotatef32(real32 *first, real32 *second, uint32 count, real32 cosine, real32 sine, real32 *squares) {
  uint32 index;

  if (!b_kernel_platform_rotatef32(first, second, count, cosine, sine, squares)) {
    real32 one = 0;
    real32 two = 0;

    for (index = 0; index < count; index++) {
      real32 left  = first[index];
      real32 right = second[index];

      first[index]  = blaze_numerics_fmaf32(-sine, right, cosine * left);
      second[index] = blaze_numerics_fmaf32(sine, left, cosine * right);
      if (squares != NULL) {
        one = blaze_numerics_fmaf32(first[index], first[index], one);
        two = blaze_numerics_fmaf32(second[index], second[index], two);
      }
    }
    if (squares != NULL) {
      squares[0] = one;
      squares[1] = two;
    }
  }

  /* A finite sum proves finite parts; a sum can also overflow over finite ones. */
  if (squares == NULL || (blaze_numerics_is_finitef32(squares[0]) && blaze_numerics_is_finitef32(squares[1]))) {
    return TRUE;
  }
  for (index = 0; index < count; index++) {
    if (!blaze_numerics_is_finitef32(first[index]) || !blaze_numerics_is_finitef32(second[index])) {
      return FALSE;
    }
  }
  return TRUE;
}

/* Stable solution of the Jacobi angle, from scaled diagonal difference/cross. */
static real32 b_matrixnd_jacobi_tangentf32(real32 difference, real32 cross) {
  real32 twice;
  if (difference == 0) {
    return blaze_numerics_copysignf32(1, cross);
  }
  twice = 2 * cross;
  return blaze_numerics_copysignf32(1, difference) * twice / (blaze_numerics_fabsf32(difference) + blaze_numerics_hypotf32(difference, twice));
}

BMathStatus blaze_matrixnd_eigen_symmetricf32(const BMatrixNdConstf32 *matrix, real32 symmetry_tolerance, real32 tolerance, uint32 maximum_sweeps,
                                              real32 *eigenvalues, size_t eigenvalue_capacity, BMatrixNdf32 *eigenvectors, real32 *workspace,
                                              size_t workspace_count, BMatrixSpectralResult *result) {
  real32      squares[2];
  BMathStatus status;
  size_t      input_span;
  size_t      vector_span;
  size_t      value_span;
  size_t      work_span;
  size_t      needed;
  size_t      square;
  uint32      dimension;
  uint32      row;
  uint32      column;
  uint32      first;
  uint32      second;
  uint32      index;
  uint32      selected;
  uint32      sweeps;
  uint32      block;
  uint32      width;
  real32     *working;
  real32     *vectors;
  real32      scale;
  real32      residual;
  real32      left;
  real32      right;
  real32      cross;
  real32      local_scale;
  real32      tangent;
  real32      cosine;
  real32      sine;
  real32      value;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && eigenvalues != NULL && eigenvectors != NULL && workspace != NULL && result != NULL, "%s",
                             "eigen descriptors and storage must not be NULL");
  status = b_matrixnd_input_validatef32(matrix->elements, matrix->rows, matrix->columns, matrix->row_stride, matrix->capacity, &input_span);
  if (status != BMS_SUCCESS) {
    return status;
  }
  dimension = matrix->rows;
  if (matrix->columns != dimension || eigenvectors->rows != dimension || eigenvectors->columns != dimension) {
    return BMS_SHAPE_MISMATCH;
  }
  if (!blaze_numerics_is_finitef32(tolerance) || tolerance <= 0 || tolerance >= 1 || !blaze_numerics_is_finitef32(symmetry_tolerance) ||
      symmetry_tolerance < 0 || symmetry_tolerance >= 1) {
    return BMS_INVALID_ARGUMENT;
  }
  status = blaze_matrixnd_eigen_symmetric_workspace_count_get(dimension, &needed);
  if (status != BMS_SUCCESS) {
    return status;
  }
  if (workspace_count < needed || eigenvalue_capacity < dimension) {
    return BMS_WORKSPACE_TOO_SMALL;
  }
  if (!blaze_matrixnd_layout_validate(eigenvectors->elements, dimension, dimension, eigenvectors->row_stride, eigenvectors->capacity,
                                      NEXUS_SIZEOF(real32), &vector_span) ||
      !nexus_memory_span_validate(eigenvalues, dimension, NEXUS_SIZEOF(real32), &value_span) ||
      !nexus_memory_span_validate(workspace, needed, NEXUS_SIZEOF(real32), &work_span)) {
    return BMS_INVALID_ARGUMENT;
  }
  if (nexus_memory_ranges_overlap(workspace, work_span, matrix->elements, input_span) ||
      nexus_memory_ranges_overlap(workspace, work_span, eigenvectors->elements, vector_span) ||
      nexus_memory_ranges_overlap(workspace, work_span, eigenvalues, value_span) ||
      nexus_memory_ranges_overlap(eigenvalues, value_span, eigenvectors->elements, vector_span) ||
      nexus_memory_ranges_overlap(result, NEXUS_SIZEOF(*result), matrix->elements, input_span) ||
      nexus_memory_ranges_overlap(result, NEXUS_SIZEOF(*result), workspace, work_span) ||
      nexus_memory_ranges_overlap(result, NEXUS_SIZEOF(*result), eigenvalues, value_span) ||
      nexus_memory_ranges_overlap(result, NEXUS_SIZEOF(*result), eigenvectors->elements, vector_span)) {
    return BMS_OVERLAP;
  }
  scale = 0;
  for (row = 0; row < dimension; row++) {
    for (column = 0; column < dimension; column++) {
      scale = blaze_numerics_fmaxf32(scale, blaze_numerics_fabsf32(matrix->elements[((size_t)row * matrix->row_stride) + column]));
    }
  }
  for (row = 1; row < dimension; row++) {
    for (column = 0; column < row; column++) {
      left  = matrix->elements[((size_t)row * matrix->row_stride) + column];
      right = matrix->elements[((size_t)column * matrix->row_stride) + row];
      if ((symmetry_tolerance == 0 && left != right) ||
          (scale != 0 && blaze_numerics_fabsf32((left / scale) - (right / scale)) > symmetry_tolerance)) {
        return BMS_INVALID_ARGUMENT;
      }
    }
  }
  square  = (size_t)dimension * dimension;
  working = workspace;
  vectors = workspace + square;
  for (row = 0; row < dimension; row++) {
    for (column = 0; column < dimension; column++) {
      working[((size_t)row * dimension) + column] = row >= column ? matrix->elements[((size_t)row * matrix->row_stride) + column]
                                                                  : matrix->elements[((size_t)column * matrix->row_stride) + row];
      vectors[((size_t)row * dimension) + column] = row == column ? 1 : 0;
    }
  }
  sweeps = 0;
  for (;;) {
    residual = 0;
    for (row = 0; row < dimension; row++) {
      for (column = row + 1U; column < dimension; column++) {
        residual = blaze_numerics_fmaxf32(residual, blaze_numerics_fabsf32(working[((size_t)row * dimension) + column]));
      }
    }
    residual         = scale == 0 ? 0 : residual / scale;
    result->sweeps   = sweeps;
    result->residual = residual;
    if (residual <= tolerance) {
      break;
    }
    if (sweeps == maximum_sweeps) {
      return BMS_LIMIT;
    }
    for (first = 0; first < dimension; first++) {
      for (block = first + 1U; block < dimension; block += width) {
        width = dimension - block < B_MATRIXND_MIRROR_BLOCK ? dimension - block : B_MATRIXND_MIRROR_BLOCK;
        for (second = block; second < block + width; second++) {
          cross = working[((size_t)first * dimension) + second];
          if (cross == 0) {
            continue;
          }
          left        = working[((size_t)first * dimension) + first];
          right       = working[((size_t)second * dimension) + second];
          local_scale = blaze_numerics_fmaxf32(blaze_numerics_fabsf32(cross),
                                               blaze_numerics_fmaxf32(blaze_numerics_fabsf32(left), blaze_numerics_fabsf32(right)));
          tangent     = b_matrixnd_jacobi_tangentf32((right / local_scale) - (left / local_scale), cross / local_scale);
          cosine      = 1 / blaze_numerics_hypotf32(1, tangent);
          sine        = tangent * cosine;
          value       = blaze_numerics_fmaf32(-tangent, cross, left);
          right       = blaze_numerics_fmaf32(tangent, cross, right);
          if (!blaze_numerics_is_finitef32(value) || !blaze_numerics_is_finitef32(right)) {
            return BMS_NONFINITE;
          }
          /* The block is set afterwards, so it goes through the rotation as zeros. */
          working[((size_t)first * dimension) + first]   = 0;
          working[((size_t)second * dimension) + second] = 0;
          working[((size_t)first * dimension) + second]  = 0;
          working[((size_t)second * dimension) + first]  = 0;
          /* In a symmetric matrix the two columns are the two rows. */
          if (!b_matrixnd_rotatef32(working + ((size_t)first * dimension), working + ((size_t)second * dimension), dimension, cosine, sine,
                                    squares)) {
            return BMS_NONFINITE;
          }
          working[((size_t)first * dimension) + first]   = value;
          working[((size_t)second * dimension) + second] = right;
          working[((size_t)first * dimension) + second]  = 0;
          working[((size_t)second * dimension) + first]  = 0;
          /* The rows of this block still to be turned read column 'second' next; the others can wait. */
          for (index = second + 1U; index < block + width; index++) {
            working[((size_t)index * dimension) + second] = working[((size_t)second * dimension) + index];
          }
          (void)b_matrixnd_rotatef32(vectors + ((size_t)first * dimension), vectors + ((size_t)second * dimension), dimension, cosine, sine, NULL);
        }
        /*
        The block's columns, written along the rows. Row 'first' is newer than its mirror image and stays.
        Inside the block the later row is the newer one; going down the rows copies it upwards first.
        */
        for (index = 0; index < dimension; index++) {
          real32 *line = working + ((size_t)index * dimension) + block;
          uint32  column_of_block;

          if (index == first) {
            continue;
          }
          for (column_of_block = 0; column_of_block < width; column_of_block++) {
            line[column_of_block] = working[((size_t)(block + column_of_block) * dimension) + index];
          }
        }
      }
      for (index = 0; index < dimension; index++) {
        working[((size_t)index * dimension) + first] = working[((size_t)first * dimension) + index];
      }
    }
    sweeps++;
  }
  for (first = 0; first < dimension; first++) {
    selected = first;
    for (second = first + 1U; second < dimension; second++) {
      if (working[((size_t)second * dimension) + second] < working[((size_t)selected * dimension) + selected]) {
        selected = second;
      }
    }
    value                                              = working[((size_t)selected * dimension) + selected];
    working[((size_t)selected * dimension) + selected] = working[((size_t)first * dimension) + first];
    working[((size_t)first * dimension) + first]       = value;
    b_matrixnd_swapf32(vectors + ((size_t)selected * dimension), vectors + ((size_t)first * dimension), dimension);
  }
  for (row = 0; row < dimension; row++) {
    eigenvalues[row] = working[((size_t)row * dimension) + row];
    for (column = 0; column < dimension; column++) {
      eigenvectors->elements[((size_t)row * eigenvectors->row_stride) + column] = vectors[((size_t)column * dimension) + row];
    }
  }
  return BMS_SUCCESS;
}

BMathStatus blaze_matrixnd_svdf32(const BMatrixNdConstf32 *matrix, real32 tolerance, uint32 maximum_sweeps, BMatrixNdf32 *left_vectors,
                                  real32 *singular_values, size_t singular_capacity, BMatrixNdf32 *right_transpose, real32 *workspace,
                                  size_t workspace_count, BMatrixSpectralResult *result) {
  real32      squares[2];
  BMathStatus status;
  size_t      input_span;
  size_t      left_span;
  size_t      right_span;
  size_t      value_span;
  size_t      work_span;
  size_t      needed;
  uint32      rows;
  uint32      columns;
  uint32      row;
  uint32      column;
  uint32      first;
  uint32      second;
  uint32      previous;
  uint32      selected;
  uint32      pass;
  uint32      sweeps;
  boolean     rotated;
  real32     *working;
  real32     *vectors;
  real32     *norms;
  real32      residual;
  real32      correlation;
  real32      scale;
  real32      left;
  real32      right;
  real32      cross;
  real32      tangent;
  real32      cosine;
  real32      sine;
  real32      value;
  real32      norm;
  real32      leverage;
  real32      minimum;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && left_vectors != NULL && singular_values != NULL && right_transpose != NULL && workspace != NULL &&
                                 result != NULL,
                             "%s", "SVD descriptors and storage must not be NULL");
  status = b_matrixnd_input_validatef32(matrix->elements, matrix->rows, matrix->columns, matrix->row_stride, matrix->capacity, &input_span);
  if (status != BMS_SUCCESS) {
    return status;
  }
  rows    = matrix->rows >= matrix->columns ? matrix->rows : matrix->columns;
  columns = matrix->rows < matrix->columns ? matrix->rows : matrix->columns;
  if (left_vectors->rows != matrix->rows || left_vectors->columns != columns || right_transpose->rows != columns ||
      right_transpose->columns != matrix->columns) {
    return BMS_SHAPE_MISMATCH;
  }
  if (!blaze_numerics_is_finitef32(tolerance) || tolerance <= 0 || tolerance >= 1) {
    return BMS_INVALID_ARGUMENT;
  }
  status = blaze_matrixnd_svd_workspace_count_get(matrix->rows, matrix->columns, &needed);
  if (status != BMS_SUCCESS) {
    return status;
  }
  if (workspace_count < needed || singular_capacity < columns) {
    return BMS_WORKSPACE_TOO_SMALL;
  }
  if (!blaze_matrixnd_layout_validate(left_vectors->elements, left_vectors->rows, columns, left_vectors->row_stride, left_vectors->capacity,
                                      NEXUS_SIZEOF(real32), &left_span) ||
      !blaze_matrixnd_layout_validate(right_transpose->elements, columns, right_transpose->columns, right_transpose->row_stride,
                                      right_transpose->capacity, NEXUS_SIZEOF(real32), &right_span) ||
      !nexus_memory_span_validate(singular_values, columns, NEXUS_SIZEOF(real32), &value_span) ||
      !nexus_memory_span_validate(workspace, needed, NEXUS_SIZEOF(real32), &work_span)) {
    return BMS_INVALID_ARGUMENT;
  }
  if (nexus_memory_ranges_overlap(workspace, work_span, matrix->elements, input_span) ||
      nexus_memory_ranges_overlap(workspace, work_span, left_vectors->elements, left_span) ||
      nexus_memory_ranges_overlap(workspace, work_span, singular_values, value_span) ||
      nexus_memory_ranges_overlap(workspace, work_span, right_transpose->elements, right_span) ||
      nexus_memory_ranges_overlap(left_vectors->elements, left_span, singular_values, value_span) ||
      nexus_memory_ranges_overlap(right_transpose->elements, right_span, singular_values, value_span) ||
      nexus_memory_ranges_overlap(left_vectors->elements, left_span, right_transpose->elements, right_span) ||
      nexus_memory_ranges_overlap(result, NEXUS_SIZEOF(*result), matrix->elements, input_span) ||
      nexus_memory_ranges_overlap(result, NEXUS_SIZEOF(*result), workspace, work_span) ||
      nexus_memory_ranges_overlap(result, NEXUS_SIZEOF(*result), left_vectors->elements, left_span) ||
      nexus_memory_ranges_overlap(result, NEXUS_SIZEOF(*result), right_transpose->elements, right_span) ||
      nexus_memory_ranges_overlap(result, NEXUS_SIZEOF(*result), singular_values, value_span)) {
    return BMS_OVERLAP;
  }
  working = workspace;
  vectors = working + ((size_t)rows * columns);
  norms   = vectors + ((size_t)columns * columns);
  for (row = 0; row < rows; row++) {
    for (column = 0; column < columns; column++) {
      working[((size_t)column * rows) + row] = matrix->rows >= matrix->columns ? matrix->elements[((size_t)row * matrix->row_stride) + column]
                                                                               : matrix->elements[((size_t)column * matrix->row_stride) + row];
    }
  }
  for (row = 0; row < columns; row++) {
    for (column = 0; column < columns; column++) {
      vectors[((size_t)row * columns) + column] = row == column ? 1 : 0;
    }
    norms[row] = b_matrixnd_normf32(working + ((size_t)row * rows), rows);
    if (!blaze_numerics_is_finitef32(norms[row])) {
      return BMS_NONFINITE;
    }
  }
  sweeps = 0;
  for (;;) {
    residual = 0;
    rotated  = FALSE;
    for (first = 0; first < columns; first++) {
      if (sweeps < maximum_sweeps) {
        /* The longest column left goes first, which saves sweeps (de Rijk's pivoting). */
        selected = first;
        for (second = first + 1U; second < columns; second++) {
          if (norms[second] > norms[selected]) {
            selected = second;
          }
        }
        if (selected != first) {
          value           = norms[selected];
          norms[selected] = norms[first];
          norms[first]    = value;
          b_matrixnd_swapf32(working + ((size_t)selected * rows), working + ((size_t)first * rows), rows);
          b_matrixnd_swapf32(vectors + ((size_t)selected * columns), vectors + ((size_t)first * columns), columns);
        }
      }
      for (second = first + 1U; second < columns; second++) {
        correlation =
            b_matrixnd_correlationf32(working + ((size_t)first * rows), working + ((size_t)second * rows), rows, norms[first], norms[second]);
        residual = blaze_numerics_fmaxf32(residual, blaze_numerics_fabsf32(correlation));
        if (blaze_numerics_fabsf32(correlation) <= tolerance || sweeps == maximum_sweeps) {
          continue;
        }
        scale   = blaze_numerics_fmaxf32(norms[first], norms[second]);
        left    = norms[first] / scale;
        right   = norms[second] / scale;
        cross   = correlation * left * right;
        tangent = b_matrixnd_jacobi_tangentf32((right * right) - (left * left), cross);
        if (cross == 0 || tangent == 0) {
          result->sweeps   = sweeps;
          result->residual = residual;
          return BMS_ROUNDOFF;
        }
        cosine = 1 / blaze_numerics_hypotf32(1, tangent);
        sine   = tangent * cosine;
        (void)b_matrixnd_rotatef32(working + ((size_t)first * rows), working + ((size_t)second * rows), rows, cosine, sine, squares);
        (void)b_matrixnd_rotatef32(vectors + ((size_t)first * columns), vectors + ((size_t)second * columns), columns, cosine, sine, NULL);
        rotated       = TRUE;
        norms[first]  = b_matrixnd_norm_fromf32(squares[0], working + ((size_t)first * rows), rows);
        norms[second] = b_matrixnd_norm_fromf32(squares[1], working + ((size_t)second * rows), rows);
        if (!blaze_numerics_is_finitef32(norms[first]) || !blaze_numerics_is_finitef32(norms[second])) {
          result->sweeps   = sweeps;
          result->residual = residual;
          return BMS_NONFINITE;
        }
        /* Rotated subnormal columns have exhausted normal relative precision. */
        for (previous = 0; previous < 2U; previous++) {
          selected = previous == 0 ? first : second;
          if (norms[selected] != 0 && norms[selected] < REAL32_MIN_VAL) {
            norms[selected] = 0;
            for (row = 0; row < rows; row++) {
              working[((size_t)selected * rows) + row] = 0;
            }
          }
        }
      }
    }
    /* A pass that turned nothing measured the final state. */
    result->sweeps   = sweeps;
    result->residual = residual;
    if (!rotated) {
      if (residual <= tolerance) {
        break;
      }
      return BMS_LIMIT;
    }
    sweeps++;
  }
  for (first = 0; first < columns; first++) {
    selected = first;
    for (second = first + 1U; second < columns; second++) {
      if (norms[second] > norms[selected]) {
        selected = second;
      }
    }
    value           = norms[selected];
    norms[selected] = norms[first];
    norms[first]    = value;
    b_matrixnd_swapf32(working + ((size_t)selected * rows), working + ((size_t)first * rows), rows);
    b_matrixnd_swapf32(vectors + ((size_t)selected * columns), vectors + ((size_t)first * columns), columns);
  }
  for (column = 0; column < columns; column++) {
    if (norms[column] > 0) {
      for (row = 0; row < rows; row++) {
        working[((size_t)column * rows) + row] /= norms[column];
      }
      continue;
    }
    minimum  = (real32)columns;
    selected = 0;
    for (row = 0; row < rows; row++) {
      leverage = 0;
      for (previous = 0; previous < column; previous++) {
        value    = working[((size_t)previous * rows) + row];
        leverage = blaze_numerics_fmaf32(value, value, leverage);
      }
      if (leverage < minimum) {
        minimum  = leverage;
        selected = row;
      }
    }
    for (row = 0; row < rows; row++) {
      working[((size_t)column * rows) + row] = row == selected ? 1 : 0;
    }
    for (pass = 0; pass < 2U; pass++) {
      for (previous = 0; previous < column; previous++) {
        value = 0;
        for (row = 0; row < rows; row++) {
          value = blaze_numerics_fmaf32(working[((size_t)previous * rows) + row], working[((size_t)column * rows) + row], value);
        }
        for (row = 0; row < rows; row++) {
          working[((size_t)column * rows) + row] =
              blaze_numerics_fmaf32(-value, working[((size_t)previous * rows) + row], working[((size_t)column * rows) + row]);
        }
      }
    }
    norm = b_matrixnd_normf32(working + ((size_t)column * rows), rows);
    if (norm == 0 || !blaze_numerics_is_finitef32(norm)) {
      return BMS_ROUNDOFF;
    }
    for (row = 0; row < rows; row++) {
      working[((size_t)column * rows) + row] /= norm;
    }
  }
  for (row = 0; row < matrix->rows; row++) {
    for (column = 0; column < columns; column++) {
      left_vectors->elements[((size_t)row * left_vectors->row_stride) + column] =
          matrix->rows >= matrix->columns ? working[((size_t)column * rows) + row] : vectors[((size_t)column * columns) + row];
    }
  }
  for (row = 0; row < columns; row++) {
    singular_values[row] = norms[row];
    for (column = 0; column < matrix->columns; column++) {
      right_transpose->elements[((size_t)row * right_transpose->row_stride) + column] =
          matrix->rows >= matrix->columns ? vectors[((size_t)row * columns) + column] : working[((size_t)row * rows) + column];
    }
  }
  return BMS_SUCCESS;
}

BMathStatus blaze_matrixnd_pseudoinversef32(const BMatrixNdConstf32 *matrix, real32 relative_cutoff, real32 tolerance, uint32 maximum_sweeps,
                                            BMatrixNdf32 *out, real32 *workspace, size_t workspace_count, BMatrixSpectralResult *result) {
  BMathStatus  status;
  size_t       input_span;
  size_t       output_span;
  size_t       work_span;
  size_t       needed;
  size_t       svd_workspace_count;
  uint32       singular_capacity;
  uint32       row;
  uint32       column;
  uint32       index;
  int32        left_exponent;
  int32        right_exponent;
  int32        singular_exponent;
  BMatrixNdf32 left_vectors;
  BMatrixNdf32 right_transpose;
  real32      *singular_values;
  real32      *scratch;
  real32       sum;
  real32       correction;
  real32       left;
  real32       right;
  real32       singular;
  real32       term;
  real32       product;
  real32       next;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && out != NULL && workspace != NULL && result != NULL, "%s", "pseudoinverse storage must not be NULL");
  status = b_matrixnd_input_validatef32(matrix->elements, matrix->rows, matrix->columns, matrix->row_stride, matrix->capacity, &input_span);
  if (status != BMS_SUCCESS) {
    return status;
  }
  if (out->rows != matrix->columns || out->columns != matrix->rows) {
    return BMS_SHAPE_MISMATCH;
  }
  if (!blaze_numerics_is_finitef32(relative_cutoff) || relative_cutoff < 0 || relative_cutoff >= 1) {
    return BMS_INVALID_ARGUMENT;
  }
  status = blaze_matrixnd_pseudoinverse_workspace_count_get(matrix->rows, matrix->columns, &needed);
  if (status != BMS_SUCCESS) {
    return status;
  }
  if (workspace_count < needed) {
    return BMS_WORKSPACE_TOO_SMALL;
  }
  if (!blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, NEXUS_SIZEOF(real32), &output_span) ||
      !nexus_memory_span_validate(workspace, needed, NEXUS_SIZEOF(real32), &work_span)) {
    return BMS_INVALID_ARGUMENT;
  }
  if (nexus_memory_ranges_overlap(workspace, work_span, matrix->elements, input_span) ||
      nexus_memory_ranges_overlap(workspace, work_span, out->elements, output_span) ||
      nexus_memory_ranges_overlap(result, NEXUS_SIZEOF(*result), matrix->elements, input_span) ||
      nexus_memory_ranges_overlap(result, NEXUS_SIZEOF(*result), workspace, work_span) ||
      nexus_memory_ranges_overlap(result, NEXUS_SIZEOF(*result), out->elements, output_span)) {
    return BMS_OVERLAP;
  }
  singular_capacity          = matrix->rows < matrix->columns ? matrix->rows : matrix->columns;
  left_vectors.elements      = workspace;
  left_vectors.rows          = matrix->rows;
  left_vectors.columns       = singular_capacity;
  left_vectors.row_stride    = singular_capacity;
  left_vectors.capacity      = (size_t)matrix->rows * singular_capacity;
  right_transpose.elements   = workspace + left_vectors.capacity;
  right_transpose.rows       = singular_capacity;
  right_transpose.columns    = matrix->columns;
  right_transpose.row_stride = matrix->columns;
  right_transpose.capacity   = (size_t)singular_capacity * matrix->columns;
  singular_values            = right_transpose.elements + right_transpose.capacity;
  scratch                    = singular_values + singular_capacity;
  status                     = blaze_matrixnd_svd_workspace_count_get(matrix->rows, matrix->columns, &svd_workspace_count);
  if (status != BMS_SUCCESS) {
    return status;
  }
  status = blaze_matrixnd_svdf32(matrix, tolerance, maximum_sweeps, &left_vectors, singular_values, singular_capacity, &right_transpose, scratch,
                                 svd_workspace_count, result);
  if (status != BMS_SUCCESS) {
    return status;
  }
  for (row = 0; row < out->rows; row++) {
    for (column = 0; column < out->columns; column++) {
      sum        = 0;
      correction = 0;
      for (index = 0; index < singular_capacity; index++) {
        if (singular_values[index] == 0 || (relative_cutoff > 0 && singular_values[index] / singular_values[0] <= relative_cutoff)) {
          continue;
        }
        left    = right_transpose.elements[((size_t)index * matrix->columns) + row];
        right   = left_vectors.elements[((size_t)column * singular_capacity) + index];
        product = left * right;
        term    = product / singular_values[index];
        /* In the normal range the plain quotient has the bits the split form would give. */
        if (!(blaze_numerics_fabsf32(product) >= REAL32_MIN_VAL && blaze_numerics_fabsf32(term) >= REAL32_MIN_VAL &&
              blaze_numerics_is_finitef32(term))) {
          left     = blaze_numerics_frexpf32(left, &left_exponent);
          right    = blaze_numerics_frexpf32(right, &right_exponent);
          singular = blaze_numerics_frexpf32(singular_values[index], &singular_exponent);
          term     = blaze_numerics_ldexpf32((left * right) / singular, left_exponent + right_exponent - singular_exponent);
        }
        term -= correction;
        next = sum + term;
        if (!blaze_numerics_is_finitef32(next)) {
          return BMS_NONFINITE;
        }
        correction = (next - sum) - term;
        sum        = next;
      }
      scratch[((size_t)row * out->columns) + column] = sum;
    }
  }
  for (row = 0; row < out->rows; row++) {
    for (column = 0; column < out->columns; column++) {
      out->elements[((size_t)row * out->row_stride) + column] = scratch[((size_t)row * out->columns) + column];
    }
  }
  return BMS_SUCCESS;
}

/* Cyclic Jacobi kernels operate in the native scalar precision, on vectors stored contiguously. */

/* Norms inside these bounds keep the product of two columns' entries well inside the range. */
#define B_MATRIXND_NORM_LOW_F64  1.0e-140
#define B_MATRIXND_NORM_HIGH_F64 1.0e140

/* The norm of a vector whose sum of squares is at hand. */
static real64 b_matrixnd_norm_fromf64(real64 squares, const real64 *values, uint32 count) {
  real64 norm = 0;
  uint32 index;

  if (squares >= B_MATRIXND_SQUARES_LOW_F64 && squares <= B_MATRIXND_SQUARES_HIGH_F64) {
    return blaze_numerics_sqrtf64(squares);
  }

  for (index = 0; index < count; index++) {
    norm = blaze_numerics_hypotf64(norm, values[index]);
  }
  return norm;
}

static real64 b_matrixnd_normf64(const real64 *values, uint32 count) {
  return b_matrixnd_norm_fromf64(blaze_kernel_dot_fusedf64(values, values, count), values, count);
}

static real64 b_matrixnd_correlationf64(const real64 *first, const real64 *second, uint32 count, real64 first_norm, real64 second_norm) {
  uint32 index;
  real64 sum;
  real64 correction;
  real64 term;
  real64 next;

  if (first_norm == 0 || second_norm == 0) {
    return 0;
  }

  if (first_norm >= B_MATRIXND_NORM_LOW_F64 && first_norm <= B_MATRIXND_NORM_HIGH_F64 && second_norm >= B_MATRIXND_NORM_LOW_F64 &&
      second_norm <= B_MATRIXND_NORM_HIGH_F64) {
    return (blaze_kernel_dot_fusedf64(first, second, count) / first_norm) / second_norm;
  }

  sum        = 0;
  correction = 0;
  for (index = 0; index < count; index++) {
    term       = ((first[index] / first_norm) * (second[index] / second_norm)) - correction;
    next       = sum + term;
    correction = (next - sum) - term;
    sum        = next;
  }
  return sum;
}

/*
Turns two vectors through a plane rotation. With 'squares', the sums of squares of the results come back
there, and the return is FALSE when a result is not finite.
*/
static boolean b_matrixnd_rotatef64(real64 *first, real64 *second, uint32 count, real64 cosine, real64 sine, real64 *squares) {
  uint32 index;

  if (!b_kernel_platform_rotatef64(first, second, count, cosine, sine, squares)) {
    real64 one = 0;
    real64 two = 0;

    for (index = 0; index < count; index++) {
      real64 left  = first[index];
      real64 right = second[index];

      first[index]  = blaze_numerics_fmaf64(-sine, right, cosine * left);
      second[index] = blaze_numerics_fmaf64(sine, left, cosine * right);
      if (squares != NULL) {
        one = blaze_numerics_fmaf64(first[index], first[index], one);
        two = blaze_numerics_fmaf64(second[index], second[index], two);
      }
    }
    if (squares != NULL) {
      squares[0] = one;
      squares[1] = two;
    }
  }

  /* A finite sum proves finite parts; a sum can also overflow over finite ones. */
  if (squares == NULL || (blaze_numerics_is_finitef64(squares[0]) && blaze_numerics_is_finitef64(squares[1]))) {
    return TRUE;
  }
  for (index = 0; index < count; index++) {
    if (!blaze_numerics_is_finitef64(first[index]) || !blaze_numerics_is_finitef64(second[index])) {
      return FALSE;
    }
  }
  return TRUE;
}

/* Stable solution of the Jacobi angle, from scaled diagonal difference/cross. */
static real64 b_matrixnd_jacobi_tangentf64(real64 difference, real64 cross) {
  real64 twice;
  if (difference == 0) {
    return blaze_numerics_copysignf64(1, cross);
  }
  twice = 2 * cross;
  return blaze_numerics_copysignf64(1, difference) * twice / (blaze_numerics_fabsf64(difference) + blaze_numerics_hypotf64(difference, twice));
}

BMathStatus blaze_matrixnd_eigen_symmetricf64(const BMatrixNdConstf64 *matrix, real64 symmetry_tolerance, real64 tolerance, uint32 maximum_sweeps,
                                              real64 *eigenvalues, size_t eigenvalue_capacity, BMatrixNdf64 *eigenvectors, real64 *workspace,
                                              size_t workspace_count, BMatrixSpectralResult *result) {
  real64      squares[2];
  BMathStatus status;
  size_t      input_span;
  size_t      vector_span;
  size_t      value_span;
  size_t      work_span;
  size_t      needed;
  size_t      square;
  uint32      dimension;
  uint32      row;
  uint32      column;
  uint32      first;
  uint32      second;
  uint32      index;
  uint32      selected;
  uint32      sweeps;
  uint32      block;
  uint32      width;
  real64     *working;
  real64     *vectors;
  real64      scale;
  real64      residual;
  real64      left;
  real64      right;
  real64      cross;
  real64      local_scale;
  real64      tangent;
  real64      cosine;
  real64      sine;
  real64      value;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && eigenvalues != NULL && eigenvectors != NULL && workspace != NULL && result != NULL, "%s",
                             "eigen descriptors and storage must not be NULL");
  status = b_matrixnd_input_validatef64(matrix->elements, matrix->rows, matrix->columns, matrix->row_stride, matrix->capacity, &input_span);
  if (status != BMS_SUCCESS) {
    return status;
  }
  dimension = matrix->rows;
  if (matrix->columns != dimension || eigenvectors->rows != dimension || eigenvectors->columns != dimension) {
    return BMS_SHAPE_MISMATCH;
  }
  if (!blaze_numerics_is_finitef64(tolerance) || tolerance <= 0 || tolerance >= 1 || !blaze_numerics_is_finitef64(symmetry_tolerance) ||
      symmetry_tolerance < 0 || symmetry_tolerance >= 1) {
    return BMS_INVALID_ARGUMENT;
  }
  status = blaze_matrixnd_eigen_symmetric_workspace_count_get(dimension, &needed);
  if (status != BMS_SUCCESS) {
    return status;
  }
  if (workspace_count < needed || eigenvalue_capacity < dimension) {
    return BMS_WORKSPACE_TOO_SMALL;
  }
  if (!blaze_matrixnd_layout_validate(eigenvectors->elements, dimension, dimension, eigenvectors->row_stride, eigenvectors->capacity,
                                      NEXUS_SIZEOF(real64), &vector_span) ||
      !nexus_memory_span_validate(eigenvalues, dimension, NEXUS_SIZEOF(real64), &value_span) ||
      !nexus_memory_span_validate(workspace, needed, NEXUS_SIZEOF(real64), &work_span)) {
    return BMS_INVALID_ARGUMENT;
  }
  if (nexus_memory_ranges_overlap(workspace, work_span, matrix->elements, input_span) ||
      nexus_memory_ranges_overlap(workspace, work_span, eigenvectors->elements, vector_span) ||
      nexus_memory_ranges_overlap(workspace, work_span, eigenvalues, value_span) ||
      nexus_memory_ranges_overlap(eigenvalues, value_span, eigenvectors->elements, vector_span) ||
      nexus_memory_ranges_overlap(result, NEXUS_SIZEOF(*result), matrix->elements, input_span) ||
      nexus_memory_ranges_overlap(result, NEXUS_SIZEOF(*result), workspace, work_span) ||
      nexus_memory_ranges_overlap(result, NEXUS_SIZEOF(*result), eigenvalues, value_span) ||
      nexus_memory_ranges_overlap(result, NEXUS_SIZEOF(*result), eigenvectors->elements, vector_span)) {
    return BMS_OVERLAP;
  }
  scale = 0;
  for (row = 0; row < dimension; row++) {
    for (column = 0; column < dimension; column++) {
      scale = blaze_numerics_fmaxf64(scale, blaze_numerics_fabsf64(matrix->elements[((size_t)row * matrix->row_stride) + column]));
    }
  }
  for (row = 1; row < dimension; row++) {
    for (column = 0; column < row; column++) {
      left  = matrix->elements[((size_t)row * matrix->row_stride) + column];
      right = matrix->elements[((size_t)column * matrix->row_stride) + row];
      if ((symmetry_tolerance == 0 && left != right) ||
          (scale != 0 && blaze_numerics_fabsf64((left / scale) - (right / scale)) > symmetry_tolerance)) {
        return BMS_INVALID_ARGUMENT;
      }
    }
  }
  square  = (size_t)dimension * dimension;
  working = workspace;
  vectors = workspace + square;
  for (row = 0; row < dimension; row++) {
    for (column = 0; column < dimension; column++) {
      working[((size_t)row * dimension) + column] = row >= column ? matrix->elements[((size_t)row * matrix->row_stride) + column]
                                                                  : matrix->elements[((size_t)column * matrix->row_stride) + row];
      vectors[((size_t)row * dimension) + column] = row == column ? 1 : 0;
    }
  }
  sweeps = 0;
  for (;;) {
    residual = 0;
    for (row = 0; row < dimension; row++) {
      for (column = row + 1U; column < dimension; column++) {
        residual = blaze_numerics_fmaxf64(residual, blaze_numerics_fabsf64(working[((size_t)row * dimension) + column]));
      }
    }
    residual         = scale == 0 ? 0 : residual / scale;
    result->sweeps   = sweeps;
    result->residual = residual;
    if (residual <= tolerance) {
      break;
    }
    if (sweeps == maximum_sweeps) {
      return BMS_LIMIT;
    }
    for (first = 0; first < dimension; first++) {
      for (block = first + 1U; block < dimension; block += width) {
        width = dimension - block < B_MATRIXND_MIRROR_BLOCK ? dimension - block : B_MATRIXND_MIRROR_BLOCK;
        for (second = block; second < block + width; second++) {
          cross = working[((size_t)first * dimension) + second];
          if (cross == 0) {
            continue;
          }
          left        = working[((size_t)first * dimension) + first];
          right       = working[((size_t)second * dimension) + second];
          local_scale = blaze_numerics_fmaxf64(blaze_numerics_fabsf64(cross),
                                               blaze_numerics_fmaxf64(blaze_numerics_fabsf64(left), blaze_numerics_fabsf64(right)));
          tangent     = b_matrixnd_jacobi_tangentf64((right / local_scale) - (left / local_scale), cross / local_scale);
          cosine      = 1 / blaze_numerics_hypotf64(1, tangent);
          sine        = tangent * cosine;
          value       = blaze_numerics_fmaf64(-tangent, cross, left);
          right       = blaze_numerics_fmaf64(tangent, cross, right);
          if (!blaze_numerics_is_finitef64(value) || !blaze_numerics_is_finitef64(right)) {
            return BMS_NONFINITE;
          }
          /* The block is set afterwards, so it goes through the rotation as zeros. */
          working[((size_t)first * dimension) + first]   = 0;
          working[((size_t)second * dimension) + second] = 0;
          working[((size_t)first * dimension) + second]  = 0;
          working[((size_t)second * dimension) + first]  = 0;
          /* In a symmetric matrix the two columns are the two rows. */
          if (!b_matrixnd_rotatef64(working + ((size_t)first * dimension), working + ((size_t)second * dimension), dimension, cosine, sine,
                                    squares)) {
            return BMS_NONFINITE;
          }
          working[((size_t)first * dimension) + first]   = value;
          working[((size_t)second * dimension) + second] = right;
          working[((size_t)first * dimension) + second]  = 0;
          working[((size_t)second * dimension) + first]  = 0;
          /* The rows of this block still to be turned read column 'second' next; the others can wait. */
          for (index = second + 1U; index < block + width; index++) {
            working[((size_t)index * dimension) + second] = working[((size_t)second * dimension) + index];
          }
          (void)b_matrixnd_rotatef64(vectors + ((size_t)first * dimension), vectors + ((size_t)second * dimension), dimension, cosine, sine, NULL);
        }
        /*
        The block's columns, written along the rows. Row 'first' is newer than its mirror image and stays.
        Inside the block the later row is the newer one; going down the rows copies it upwards first.
        */
        for (index = 0; index < dimension; index++) {
          real64 *line = working + ((size_t)index * dimension) + block;
          uint32  column_of_block;

          if (index == first) {
            continue;
          }
          for (column_of_block = 0; column_of_block < width; column_of_block++) {
            line[column_of_block] = working[((size_t)(block + column_of_block) * dimension) + index];
          }
        }
      }
      for (index = 0; index < dimension; index++) {
        working[((size_t)index * dimension) + first] = working[((size_t)first * dimension) + index];
      }
    }
    sweeps++;
  }
  for (first = 0; first < dimension; first++) {
    selected = first;
    for (second = first + 1U; second < dimension; second++) {
      if (working[((size_t)second * dimension) + second] < working[((size_t)selected * dimension) + selected]) {
        selected = second;
      }
    }
    value                                              = working[((size_t)selected * dimension) + selected];
    working[((size_t)selected * dimension) + selected] = working[((size_t)first * dimension) + first];
    working[((size_t)first * dimension) + first]       = value;
    b_matrixnd_swapf64(vectors + ((size_t)selected * dimension), vectors + ((size_t)first * dimension), dimension);
  }
  for (row = 0; row < dimension; row++) {
    eigenvalues[row] = working[((size_t)row * dimension) + row];
    for (column = 0; column < dimension; column++) {
      eigenvectors->elements[((size_t)row * eigenvectors->row_stride) + column] = vectors[((size_t)column * dimension) + row];
    }
  }
  return BMS_SUCCESS;
}

BMathStatus blaze_matrixnd_svdf64(const BMatrixNdConstf64 *matrix, real64 tolerance, uint32 maximum_sweeps, BMatrixNdf64 *left_vectors,
                                  real64 *singular_values, size_t singular_capacity, BMatrixNdf64 *right_transpose, real64 *workspace,
                                  size_t workspace_count, BMatrixSpectralResult *result) {
  real64      squares[2];
  BMathStatus status;
  size_t      input_span;
  size_t      left_span;
  size_t      right_span;
  size_t      value_span;
  size_t      work_span;
  size_t      needed;
  uint32      rows;
  uint32      columns;
  uint32      row;
  uint32      column;
  uint32      first;
  uint32      second;
  uint32      previous;
  uint32      selected;
  uint32      pass;
  uint32      sweeps;
  boolean     rotated;
  real64     *working;
  real64     *vectors;
  real64     *norms;
  real64      residual;
  real64      correlation;
  real64      scale;
  real64      left;
  real64      right;
  real64      cross;
  real64      tangent;
  real64      cosine;
  real64      sine;
  real64      value;
  real64      norm;
  real64      leverage;
  real64      minimum;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && left_vectors != NULL && singular_values != NULL && right_transpose != NULL && workspace != NULL &&
                                 result != NULL,
                             "%s", "SVD descriptors and storage must not be NULL");
  status = b_matrixnd_input_validatef64(matrix->elements, matrix->rows, matrix->columns, matrix->row_stride, matrix->capacity, &input_span);
  if (status != BMS_SUCCESS) {
    return status;
  }
  rows    = matrix->rows >= matrix->columns ? matrix->rows : matrix->columns;
  columns = matrix->rows < matrix->columns ? matrix->rows : matrix->columns;
  if (left_vectors->rows != matrix->rows || left_vectors->columns != columns || right_transpose->rows != columns ||
      right_transpose->columns != matrix->columns) {
    return BMS_SHAPE_MISMATCH;
  }
  if (!blaze_numerics_is_finitef64(tolerance) || tolerance <= 0 || tolerance >= 1) {
    return BMS_INVALID_ARGUMENT;
  }
  status = blaze_matrixnd_svd_workspace_count_get(matrix->rows, matrix->columns, &needed);
  if (status != BMS_SUCCESS) {
    return status;
  }
  if (workspace_count < needed || singular_capacity < columns) {
    return BMS_WORKSPACE_TOO_SMALL;
  }
  if (!blaze_matrixnd_layout_validate(left_vectors->elements, left_vectors->rows, columns, left_vectors->row_stride, left_vectors->capacity,
                                      NEXUS_SIZEOF(real64), &left_span) ||
      !blaze_matrixnd_layout_validate(right_transpose->elements, columns, right_transpose->columns, right_transpose->row_stride,
                                      right_transpose->capacity, NEXUS_SIZEOF(real64), &right_span) ||
      !nexus_memory_span_validate(singular_values, columns, NEXUS_SIZEOF(real64), &value_span) ||
      !nexus_memory_span_validate(workspace, needed, NEXUS_SIZEOF(real64), &work_span)) {
    return BMS_INVALID_ARGUMENT;
  }
  if (nexus_memory_ranges_overlap(workspace, work_span, matrix->elements, input_span) ||
      nexus_memory_ranges_overlap(workspace, work_span, left_vectors->elements, left_span) ||
      nexus_memory_ranges_overlap(workspace, work_span, singular_values, value_span) ||
      nexus_memory_ranges_overlap(workspace, work_span, right_transpose->elements, right_span) ||
      nexus_memory_ranges_overlap(left_vectors->elements, left_span, singular_values, value_span) ||
      nexus_memory_ranges_overlap(right_transpose->elements, right_span, singular_values, value_span) ||
      nexus_memory_ranges_overlap(left_vectors->elements, left_span, right_transpose->elements, right_span) ||
      nexus_memory_ranges_overlap(result, NEXUS_SIZEOF(*result), matrix->elements, input_span) ||
      nexus_memory_ranges_overlap(result, NEXUS_SIZEOF(*result), workspace, work_span) ||
      nexus_memory_ranges_overlap(result, NEXUS_SIZEOF(*result), left_vectors->elements, left_span) ||
      nexus_memory_ranges_overlap(result, NEXUS_SIZEOF(*result), right_transpose->elements, right_span) ||
      nexus_memory_ranges_overlap(result, NEXUS_SIZEOF(*result), singular_values, value_span)) {
    return BMS_OVERLAP;
  }
  working = workspace;
  vectors = working + ((size_t)rows * columns);
  norms   = vectors + ((size_t)columns * columns);
  for (row = 0; row < rows; row++) {
    for (column = 0; column < columns; column++) {
      working[((size_t)column * rows) + row] = matrix->rows >= matrix->columns ? matrix->elements[((size_t)row * matrix->row_stride) + column]
                                                                               : matrix->elements[((size_t)column * matrix->row_stride) + row];
    }
  }
  for (row = 0; row < columns; row++) {
    for (column = 0; column < columns; column++) {
      vectors[((size_t)row * columns) + column] = row == column ? 1 : 0;
    }
    norms[row] = b_matrixnd_normf64(working + ((size_t)row * rows), rows);
    if (!blaze_numerics_is_finitef64(norms[row])) {
      return BMS_NONFINITE;
    }
  }
  sweeps = 0;
  for (;;) {
    residual = 0;
    rotated  = FALSE;
    for (first = 0; first < columns; first++) {
      if (sweeps < maximum_sweeps) {
        /* The longest column left goes first, which saves sweeps (de Rijk's pivoting). */
        selected = first;
        for (second = first + 1U; second < columns; second++) {
          if (norms[second] > norms[selected]) {
            selected = second;
          }
        }
        if (selected != first) {
          value           = norms[selected];
          norms[selected] = norms[first];
          norms[first]    = value;
          b_matrixnd_swapf64(working + ((size_t)selected * rows), working + ((size_t)first * rows), rows);
          b_matrixnd_swapf64(vectors + ((size_t)selected * columns), vectors + ((size_t)first * columns), columns);
        }
      }
      for (second = first + 1U; second < columns; second++) {
        correlation =
            b_matrixnd_correlationf64(working + ((size_t)first * rows), working + ((size_t)second * rows), rows, norms[first], norms[second]);
        residual = blaze_numerics_fmaxf64(residual, blaze_numerics_fabsf64(correlation));
        if (blaze_numerics_fabsf64(correlation) <= tolerance || sweeps == maximum_sweeps) {
          continue;
        }
        scale   = blaze_numerics_fmaxf64(norms[first], norms[second]);
        left    = norms[first] / scale;
        right   = norms[second] / scale;
        cross   = correlation * left * right;
        tangent = b_matrixnd_jacobi_tangentf64((right * right) - (left * left), cross);
        if (cross == 0 || tangent == 0) {
          result->sweeps   = sweeps;
          result->residual = residual;
          return BMS_ROUNDOFF;
        }
        cosine = 1 / blaze_numerics_hypotf64(1, tangent);
        sine   = tangent * cosine;
        (void)b_matrixnd_rotatef64(working + ((size_t)first * rows), working + ((size_t)second * rows), rows, cosine, sine, squares);
        (void)b_matrixnd_rotatef64(vectors + ((size_t)first * columns), vectors + ((size_t)second * columns), columns, cosine, sine, NULL);
        rotated       = TRUE;
        norms[first]  = b_matrixnd_norm_fromf64(squares[0], working + ((size_t)first * rows), rows);
        norms[second] = b_matrixnd_norm_fromf64(squares[1], working + ((size_t)second * rows), rows);
        if (!blaze_numerics_is_finitef64(norms[first]) || !blaze_numerics_is_finitef64(norms[second])) {
          result->sweeps   = sweeps;
          result->residual = residual;
          return BMS_NONFINITE;
        }
        /* Rotated subnormal columns have exhausted normal relative precision. */
        for (previous = 0; previous < 2U; previous++) {
          selected = previous == 0 ? first : second;
          if (norms[selected] != 0 && norms[selected] < REAL64_MIN_VAL) {
            norms[selected] = 0;
            for (row = 0; row < rows; row++) {
              working[((size_t)selected * rows) + row] = 0;
            }
          }
        }
      }
    }
    /* A pass that turned nothing measured the final state. */
    result->sweeps   = sweeps;
    result->residual = residual;
    if (!rotated) {
      if (residual <= tolerance) {
        break;
      }
      return BMS_LIMIT;
    }
    sweeps++;
  }
  for (first = 0; first < columns; first++) {
    selected = first;
    for (second = first + 1U; second < columns; second++) {
      if (norms[second] > norms[selected]) {
        selected = second;
      }
    }
    value           = norms[selected];
    norms[selected] = norms[first];
    norms[first]    = value;
    b_matrixnd_swapf64(working + ((size_t)selected * rows), working + ((size_t)first * rows), rows);
    b_matrixnd_swapf64(vectors + ((size_t)selected * columns), vectors + ((size_t)first * columns), columns);
  }
  for (column = 0; column < columns; column++) {
    if (norms[column] > 0) {
      for (row = 0; row < rows; row++) {
        working[((size_t)column * rows) + row] /= norms[column];
      }
      continue;
    }
    minimum  = (real64)columns;
    selected = 0;
    for (row = 0; row < rows; row++) {
      leverage = 0;
      for (previous = 0; previous < column; previous++) {
        value    = working[((size_t)previous * rows) + row];
        leverage = blaze_numerics_fmaf64(value, value, leverage);
      }
      if (leverage < minimum) {
        minimum  = leverage;
        selected = row;
      }
    }
    for (row = 0; row < rows; row++) {
      working[((size_t)column * rows) + row] = row == selected ? 1 : 0;
    }
    for (pass = 0; pass < 2U; pass++) {
      for (previous = 0; previous < column; previous++) {
        value = 0;
        for (row = 0; row < rows; row++) {
          value = blaze_numerics_fmaf64(working[((size_t)previous * rows) + row], working[((size_t)column * rows) + row], value);
        }
        for (row = 0; row < rows; row++) {
          working[((size_t)column * rows) + row] =
              blaze_numerics_fmaf64(-value, working[((size_t)previous * rows) + row], working[((size_t)column * rows) + row]);
        }
      }
    }
    norm = b_matrixnd_normf64(working + ((size_t)column * rows), rows);
    if (norm == 0 || !blaze_numerics_is_finitef64(norm)) {
      return BMS_ROUNDOFF;
    }
    for (row = 0; row < rows; row++) {
      working[((size_t)column * rows) + row] /= norm;
    }
  }
  for (row = 0; row < matrix->rows; row++) {
    for (column = 0; column < columns; column++) {
      left_vectors->elements[((size_t)row * left_vectors->row_stride) + column] =
          matrix->rows >= matrix->columns ? working[((size_t)column * rows) + row] : vectors[((size_t)column * columns) + row];
    }
  }
  for (row = 0; row < columns; row++) {
    singular_values[row] = norms[row];
    for (column = 0; column < matrix->columns; column++) {
      right_transpose->elements[((size_t)row * right_transpose->row_stride) + column] =
          matrix->rows >= matrix->columns ? vectors[((size_t)row * columns) + column] : working[((size_t)row * rows) + column];
    }
  }
  return BMS_SUCCESS;
}

BMathStatus blaze_matrixnd_pseudoinversef64(const BMatrixNdConstf64 *matrix, real64 relative_cutoff, real64 tolerance, uint32 maximum_sweeps,
                                            BMatrixNdf64 *out, real64 *workspace, size_t workspace_count, BMatrixSpectralResult *result) {
  BMathStatus  status;
  size_t       input_span;
  size_t       output_span;
  size_t       work_span;
  size_t       needed;
  size_t       svd_workspace_count;
  uint32       singular_capacity;
  uint32       row;
  uint32       column;
  uint32       index;
  int32        left_exponent;
  int32        right_exponent;
  int32        singular_exponent;
  BMatrixNdf64 left_vectors;
  BMatrixNdf64 right_transpose;
  real64      *singular_values;
  real64      *scratch;
  real64       sum;
  real64       correction;
  real64       left;
  real64       right;
  real64       singular;
  real64       term;
  real64       product;
  real64       next;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && out != NULL && workspace != NULL && result != NULL, "%s", "pseudoinverse storage must not be NULL");
  status = b_matrixnd_input_validatef64(matrix->elements, matrix->rows, matrix->columns, matrix->row_stride, matrix->capacity, &input_span);
  if (status != BMS_SUCCESS) {
    return status;
  }
  if (out->rows != matrix->columns || out->columns != matrix->rows) {
    return BMS_SHAPE_MISMATCH;
  }
  if (!blaze_numerics_is_finitef64(relative_cutoff) || relative_cutoff < 0 || relative_cutoff >= 1) {
    return BMS_INVALID_ARGUMENT;
  }
  status = blaze_matrixnd_pseudoinverse_workspace_count_get(matrix->rows, matrix->columns, &needed);
  if (status != BMS_SUCCESS) {
    return status;
  }
  if (workspace_count < needed) {
    return BMS_WORKSPACE_TOO_SMALL;
  }
  if (!blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, NEXUS_SIZEOF(real64), &output_span) ||
      !nexus_memory_span_validate(workspace, needed, NEXUS_SIZEOF(real64), &work_span)) {
    return BMS_INVALID_ARGUMENT;
  }
  if (nexus_memory_ranges_overlap(workspace, work_span, matrix->elements, input_span) ||
      nexus_memory_ranges_overlap(workspace, work_span, out->elements, output_span) ||
      nexus_memory_ranges_overlap(result, NEXUS_SIZEOF(*result), matrix->elements, input_span) ||
      nexus_memory_ranges_overlap(result, NEXUS_SIZEOF(*result), workspace, work_span) ||
      nexus_memory_ranges_overlap(result, NEXUS_SIZEOF(*result), out->elements, output_span)) {
    return BMS_OVERLAP;
  }
  singular_capacity          = matrix->rows < matrix->columns ? matrix->rows : matrix->columns;
  left_vectors.elements      = workspace;
  left_vectors.rows          = matrix->rows;
  left_vectors.columns       = singular_capacity;
  left_vectors.row_stride    = singular_capacity;
  left_vectors.capacity      = (size_t)matrix->rows * singular_capacity;
  right_transpose.elements   = workspace + left_vectors.capacity;
  right_transpose.rows       = singular_capacity;
  right_transpose.columns    = matrix->columns;
  right_transpose.row_stride = matrix->columns;
  right_transpose.capacity   = (size_t)singular_capacity * matrix->columns;
  singular_values            = right_transpose.elements + right_transpose.capacity;
  scratch                    = singular_values + singular_capacity;
  status                     = blaze_matrixnd_svd_workspace_count_get(matrix->rows, matrix->columns, &svd_workspace_count);
  if (status != BMS_SUCCESS) {
    return status;
  }
  status = blaze_matrixnd_svdf64(matrix, tolerance, maximum_sweeps, &left_vectors, singular_values, singular_capacity, &right_transpose, scratch,
                                 svd_workspace_count, result);
  if (status != BMS_SUCCESS) {
    return status;
  }
  for (row = 0; row < out->rows; row++) {
    for (column = 0; column < out->columns; column++) {
      sum        = 0;
      correction = 0;
      for (index = 0; index < singular_capacity; index++) {
        if (singular_values[index] == 0 || (relative_cutoff > 0 && singular_values[index] / singular_values[0] <= relative_cutoff)) {
          continue;
        }
        left    = right_transpose.elements[((size_t)index * matrix->columns) + row];
        right   = left_vectors.elements[((size_t)column * singular_capacity) + index];
        product = left * right;
        term    = product / singular_values[index];
        /* In the normal range the plain quotient has the bits the split form would give. */
        if (!(blaze_numerics_fabsf64(product) >= REAL64_MIN_VAL && blaze_numerics_fabsf64(term) >= REAL64_MIN_VAL &&
              blaze_numerics_is_finitef64(term))) {
          left     = blaze_numerics_frexpf64(left, &left_exponent);
          right    = blaze_numerics_frexpf64(right, &right_exponent);
          singular = blaze_numerics_frexpf64(singular_values[index], &singular_exponent);
          term     = blaze_numerics_ldexpf64((left * right) / singular, left_exponent + right_exponent - singular_exponent);
        }
        term -= correction;
        next = sum + term;
        if (!blaze_numerics_is_finitef64(next)) {
          return BMS_NONFINITE;
        }
        correction = (next - sum) - term;
        sum        = next;
      }
      scratch[((size_t)row * out->columns) + column] = sum;
    }
  }
  for (row = 0; row < out->rows; row++) {
    for (column = 0; column < out->columns; column++) {
      out->elements[((size_t)row * out->row_stride) + column] = scratch[((size_t)row * out->columns) + column];
    }
  }
  return BMS_SUCCESS;
}
