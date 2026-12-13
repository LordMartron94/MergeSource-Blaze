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

/* From this dimension an OpenBLAS build hands LU and Cholesky to the backend; below it Blaze's own code is faster. */
#define B_MATRIXND_BACKEND_DIMENSION 32U

/* The fast spectral routines: what counts as zero beside a matrix scaled to at most one, and how long to iterate. */
#define B_MATRIXND_NEGLIGIBLE_F32 1.0e-36F
#define B_MATRIXND_NEGLIGIBLE_F64 1.0e-300
#define B_MATRIXND_QL_ITERATIONS  50U
#define B_MATRIXND_SVD_ITERATIONS 75U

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

#if BLAZE_BACKEND_OPENBLAS
  if (b_backend_openblas_triangular_solvef32(factor->elements, factor->row_stride, dimension, lower, transpose, unit_diagonal, right->elements,
                                             right->row_stride, right->columns)) {
    for (row = 0; row < dimension; row++) {
      if (!b_matrixnd_run_is_finitef32(right->elements + ((size_t)row * right->row_stride), right->columns)) {
        return BMS_NONFINITE;
      }
    }
    return BMS_SUCCESS;
  }
#endif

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

#if BLAZE_BACKEND_OPENBLAS
  if (matrix->rows == matrix->columns && count >= B_MATRIXND_BACKEND_DIMENSION &&
      b_backend_openblas_lu_factorf32(matrix->elements, matrix->row_stride, count, pivots, &status)) {
    for (row = 0; status == BMS_SUCCESS && row < count; row++) {
      if (!b_matrixnd_run_is_finitef32(matrix->elements + ((size_t)row * matrix->row_stride), count)) {
        status = BMS_NONFINITE;
      }
    }
    return status;
  }
#endif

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

#if BLAZE_BACKEND_OPENBLAS
  if (matrix->rows >= B_MATRIXND_BACKEND_DIMENSION &&
      b_backend_openblas_cholesky_factorf32(matrix->elements, matrix->row_stride, matrix->rows, &status)) {
    for (row = 0; status == BMS_SUCCESS && row < matrix->rows; row++) {
      if (!b_matrixnd_run_is_finitef32(matrix->elements + ((size_t)row * matrix->row_stride), (size_t)row + 1U)) {
        status = BMS_NONFINITE;
        break;
      }
      for (column = row + 1U; column < matrix->columns; column++) {
        matrix->elements[((size_t)row * matrix->row_stride) + column] = 0;
      }
    }
    return status;
  }
#endif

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

#if BLAZE_BACKEND_OPENBLAS
  if (b_backend_openblas_triangular_solvef64(factor->elements, factor->row_stride, dimension, lower, transpose, unit_diagonal, right->elements,
                                             right->row_stride, right->columns)) {
    for (row = 0; row < dimension; row++) {
      if (!b_matrixnd_run_is_finitef64(right->elements + ((size_t)row * right->row_stride), right->columns)) {
        return BMS_NONFINITE;
      }
    }
    return BMS_SUCCESS;
  }
#endif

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

#if BLAZE_BACKEND_OPENBLAS
  if (matrix->rows == matrix->columns && count >= B_MATRIXND_BACKEND_DIMENSION &&
      b_backend_openblas_lu_factorf64(matrix->elements, matrix->row_stride, count, pivots, &status)) {
    for (row = 0; status == BMS_SUCCESS && row < count; row++) {
      if (!b_matrixnd_run_is_finitef64(matrix->elements + ((size_t)row * matrix->row_stride), count)) {
        status = BMS_NONFINITE;
      }
    }
    return status;
  }
#endif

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

#if BLAZE_BACKEND_OPENBLAS
  if (matrix->rows >= B_MATRIXND_BACKEND_DIMENSION &&
      b_backend_openblas_cholesky_factorf64(matrix->elements, matrix->row_stride, matrix->rows, &status)) {
    for (row = 0; status == BMS_SUCCESS && row < matrix->rows; row++) {
      if (!b_matrixnd_run_is_finitef64(matrix->elements + ((size_t)row * matrix->row_stride), (size_t)row + 1U)) {
        status = BMS_NONFINITE;
        break;
      }
      for (column = row + 1U; column < matrix->columns; column++) {
        matrix->elements[((size_t)row * matrix->row_stride) + column] = 0;
      }
    }
    return status;
  }
#endif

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

BMathStatus blaze_matrixnd_eigen_symmetric_tridiagonal_workspace_count_get(uint32 dimension, size_t *out_count) {
  size_t order = dimension;
  size_t count;
#if BLAZE_BACKEND_OPENBLAS
  size_t backend;
#endif

  NEXUS_PROGRAM_PRECONDITION(out_count != NULL, "%s", "workspace count output must not be NULL");

  if (order == 0 || order > (size_t)-1 / 8U / order) {
    return BMS_INVALID_ARGUMENT;
  }

  /* The packed matrix and its basis, the values and three work vectors. */
  count = (2U * order * order) + (4U * order);
#if BLAZE_BACKEND_OPENBLAS
  if (b_backend_openblas_eigen_workspace_count_get(dimension, &backend) && (order * order) + order + backend > count) {
    count = (order * order) + order + backend;
  }
#endif
  *out_count = count;
  return BMS_SUCCESS;
}

BMathStatus blaze_matrixnd_svd_bidiagonal_workspace_count_get(uint32 rows, uint32 columns, size_t *out_count) {
  size_t thin;
  size_t wide;
  size_t count;
#if BLAZE_BACKEND_OPENBLAS
  size_t backend;
#endif

  NEXUS_PROGRAM_PRECONDITION(out_count != NULL, "%s", "workspace count output must not be NULL");

  if (rows == 0 || columns == 0 || (size_t)rows > (size_t)-1 / 16U / columns) {
    return BMS_INVALID_ARGUMENT;
  }

  thin = rows < columns ? rows : columns;
  wide = rows < columns ? columns : rows;

  /* The layouts blaze_matrixnd_svd_bidiagonal carves: with a QR factorisation first from twice as long. */
  if (wide / 2U >= thin) {
    count = (2U * thin * wide) + (2U * thin * thin) + (7U * thin);
  } else {
    count = (thin * wide) + (thin * thin) + (4U * thin) + wide;
  }
#if BLAZE_BACKEND_OPENBLAS
  if (b_backend_openblas_svd_workspace_count_get(rows, columns, &backend)) {
    /* The input, the values, both factors, then LAPACK's own. */
    size_t needed = (thin * wide) + thin + (thin * wide) + (thin * thin) + backend;

    count = needed > count ? needed : count;
  }
#endif
  *out_count = count;
  return BMS_SUCCESS;
}

BMathStatus blaze_matrixnd_pseudoinverse_bidiagonal_workspace_count_get(uint32 rows, uint32 columns, size_t *out_count) {
  BMathStatus status;
  size_t      count;
  size_t      thin;
  size_t      factors;

  NEXUS_PROGRAM_PRECONDITION(out_count != NULL, "%s", "workspace count output must not be NULL");

  status = blaze_matrixnd_svd_bidiagonal_workspace_count_get(rows, columns, &count);

  if (status != BMS_SUCCESS) {
    return status;
  }

  thin    = rows < columns ? rows : columns;
  factors = (thin * rows) + (thin * columns) + thin;

  if (factors > (size_t)-1 - count) {
    return BMS_INVALID_ARGUMENT;
  }

  *out_count = count + factors;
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

/* out = V diag(1/s) U^T over the singular values the cutoff keeps; left is rows by count, right count by columns. */
static BMathStatus b_matrixnd_pseudoinverse_buildf32(const real32 *left_vectors, const real32 *right_transpose, const real32 *singular_values,
                                                     uint32 count, real32 relative_cutoff, real32 *scratch, BMatrixNdf32 *out) {
  uint32 row;
  uint32 column;
  uint32 index;
  int32  left_exponent;
  int32  right_exponent;
  int32  singular_exponent;
  real32 sum;
  real32 correction;
  real32 left;
  real32 right;
  real32 singular;
  real32 term;
  real32 product;
  real32 next;

  for (row = 0; row < out->rows; row++) {
    for (column = 0; column < out->columns; column++) {
      sum        = 0;
      correction = 0;
      for (index = 0; index < count; index++) {
        if (singular_values[index] == 0 || (relative_cutoff > 0 && singular_values[index] / singular_values[0] <= relative_cutoff)) {
          continue;
        }
        left    = right_transpose[((size_t)index * out->rows) + row];
        right   = left_vectors[((size_t)column * count) + index];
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

BMathStatus blaze_matrixnd_pseudoinversef32(const BMatrixNdConstf32 *matrix, real32 relative_cutoff, real32 tolerance, uint32 maximum_sweeps,
                                            BMatrixNdf32 *out, real32 *workspace, size_t workspace_count, BMatrixSpectralResult *result) {
  BMathStatus  status;
  size_t       input_span;
  size_t       output_span;
  size_t       work_span;
  size_t       needed;
  size_t       svd_workspace_count;
  uint32       singular_capacity;
  BMatrixNdf32 left_vectors;
  BMatrixNdf32 right_transpose;
  real32      *singular_values;
  real32      *scratch;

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
  return b_matrixnd_pseudoinverse_buildf32(left_vectors.elements, right_transpose.elements, singular_values, singular_capacity, relative_cutoff,
                                           scratch, out);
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

/* out = V diag(1/s) U^T over the singular values the cutoff keeps; left is rows by count, right count by columns. */
static BMathStatus b_matrixnd_pseudoinverse_buildf64(const real64 *left_vectors, const real64 *right_transpose, const real64 *singular_values,
                                                     uint32 count, real64 relative_cutoff, real64 *scratch, BMatrixNdf64 *out) {
  uint32 row;
  uint32 column;
  uint32 index;
  int32  left_exponent;
  int32  right_exponent;
  int32  singular_exponent;
  real64 sum;
  real64 correction;
  real64 left;
  real64 right;
  real64 singular;
  real64 term;
  real64 product;
  real64 next;

  for (row = 0; row < out->rows; row++) {
    for (column = 0; column < out->columns; column++) {
      sum        = 0;
      correction = 0;
      for (index = 0; index < count; index++) {
        if (singular_values[index] == 0 || (relative_cutoff > 0 && singular_values[index] / singular_values[0] <= relative_cutoff)) {
          continue;
        }
        left    = right_transpose[((size_t)index * out->rows) + row];
        right   = left_vectors[((size_t)column * count) + index];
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

BMathStatus blaze_matrixnd_pseudoinversef64(const BMatrixNdConstf64 *matrix, real64 relative_cutoff, real64 tolerance, uint32 maximum_sweeps,
                                            BMatrixNdf64 *out, real64 *workspace, size_t workspace_count, BMatrixSpectralResult *result) {
  BMathStatus  status;
  size_t       input_span;
  size_t       output_span;
  size_t       work_span;
  size_t       needed;
  size_t       svd_workspace_count;
  uint32       singular_capacity;
  BMatrixNdf64 left_vectors;
  BMatrixNdf64 right_transpose;
  real64      *singular_values;
  real64      *scratch;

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
  return b_matrixnd_pseudoinverse_buildf64(left_vectors.elements, right_transpose.elements, singular_values, singular_capacity, relative_cutoff,
                                           scratch, out);
}

/*
The fast spectral routines: Householder reduction to tridiagonal or bidiagonal
form, then implicit-shift iteration on it. Their vectors are kept as rows, so
that every rotation and reflector runs along memory.
*/

/*
Turns x into the reflector H = I - tau v v^T with H x = (beta, 0, ...): v is
left in x with v[0] = 1. tau is 0, and x is left as it was, when the tail is
already zero.
*/
static real32 b_matrixnd_householderf32(real32 *x, uint32 length, real32 *beta) {
  real32 head = x[0];
  real32 tail = 0;
  real32 value;
  real32 divisor;
  uint32 index;

  if (length > 1U) {
    tail = b_matrixnd_normf32(x + 1, length - 1U);
  }

  /* A tail this small would be normalised from denormals, which leaves H far from orthogonal. */
  if (tail <= B_MATRIXND_NEGLIGIBLE_F32) {
    *beta = head;
    return 0;
  }

  value   = -blaze_numerics_copysignf32(blaze_numerics_hypotf32(head, tail), head);
  divisor = head - value;

  for (index = 1U; index < length; index++) {
    x[index] /= divisor;
  }

  x[0]  = 1;
  *beta = value;
  return (value - head) / value;
}

/* Applies H = I - tau v v^T to one row. */
static void b_matrixnd_reflectf32(real32 *row, const real32 *vector, real32 tau, uint32 length) {
  blaze_kernel_add_scaled_fusedf32(-tau * blaze_kernel_dot_fusedf32(row, vector, length), vector, row, length);
}

/*
The symmetric eigenproblem by tridiagonalisation and implicit QL. matrix is
packed, symmetric and destroyed; values receives the eigenvalues in ascending
order and basis their eigenvectors as rows. spare holds 3 N.
*/
static BMathStatus b_matrixnd_eigen_reducedf32(real32 *matrix, uint32 dimension, real32 *values, real32 *basis, real32 *spare) {
  real32 *off     = spare;
  real32 *tau     = spare + dimension;
  real32 *product = spare + (2U * (size_t)dimension);
  size_t  order   = dimension;
  uint32  k;
  uint32  i;
  uint32  low;
  uint32  high;
  uint32  iterations;

  for (k = 0; k + 2U < dimension; k++) {
    real32 *vector = matrix + (k * order) + k + 1U;
    real32 *block  = matrix + ((k + 1U) * order) + k + 1U;
    uint32  length = dimension - k - 1U;
    real32  half;

    tau[k] = b_matrixnd_householderf32(vector, length, &off[k]);

    if (tau[k] == 0) {
      continue;
    }

    for (i = 0; i < length; i++) {
      product[i] = tau[k] * blaze_kernel_dot_fusedf32(block + (i * order), vector, length);
    }

    half = -0.5F * tau[k] * blaze_kernel_dot_fusedf32(product, vector, length);
    blaze_kernel_add_scaled_fusedf32(half, vector, product, length);

    for (i = 0; i < length; i++) {
      blaze_kernel_add_scaled_fusedf32(-vector[i], product, block + (i * order), length);
      blaze_kernel_add_scaled_fusedf32(-product[i], vector, block + (i * order), length);
    }
  }

  for (i = 0; i < dimension; i++) {
    values[i] = matrix[(i * order) + i];
  }

  if (dimension > 1U) {
    off[dimension - 2U] = matrix[((dimension - 2U) * order) + dimension - 1U];
    tau[dimension - 2U] = 0;
  }

  off[dimension - 1U] = 0;

  /* The transpose of Q, built from the last reflector to the first: each only reaches the rows after it. */
  nexus_memory_bytes_clear(basis, order * order * NEXUS_SIZEOF(real32));

  for (i = 0; i < dimension; i++) {
    basis[(i * order) + i] = 1;
  }

  for (k = dimension > 2U ? dimension - 2U : 0U; k-- > 0;) {
    if (tau[k] == 0) {
      continue;
    }

    for (i = k + 1U; i < dimension; i++) {
      b_matrixnd_reflectf32(basis + (i * order) + k + 1U, matrix + (k * order) + k + 1U, tau[k], dimension - k - 1U);
    }
  }

  for (low = 0; low < dimension; low++) {
    iterations = 0;

    for (;;) {
      real32  shift;
      real32  radius;
      real32  sine   = 1;
      real32  cosine = 1;
      real32  moved  = 0;
      boolean split  = FALSE;

      for (high = low; high + 1U < dimension; high++) {
        real32 scale = blaze_numerics_fabsf32(values[high]) + blaze_numerics_fabsf32(values[high + 1U]);

        if (blaze_numerics_fabsf32(off[high]) <= REAL32_EPSILON * scale || blaze_numerics_fabsf32(off[high]) <= B_MATRIXND_NEGLIGIBLE_F32) {
          break;
        }
      }

      if (high == low) {
        break;
      }

      if (iterations++ == B_MATRIXND_QL_ITERATIONS) {
        return BMS_LIMIT;
      }

      /* Wilkinson's shift, from the two by two at the top of the block. */
      shift  = (values[low + 1U] - values[low]) / (2 * off[low]);
      radius = blaze_numerics_hypotf32(shift, 1);
      shift  = values[high] - values[low] + (off[low] / (shift + blaze_numerics_copysignf32(radius, shift)));

      for (i = high; i-- > low;) {
        real32 bulge = sine * off[i];
        real32 kept  = cosine * off[i];

        radius      = blaze_numerics_hypotf32(bulge, shift);
        off[i + 1U] = radius;

        if (radius <= B_MATRIXND_NEGLIGIBLE_F32) {
          values[i + 1U] -= moved;
          off[high] = 0;
          split     = TRUE;
          break;
        }

        sine           = bulge / radius;
        cosine         = shift / radius;
        shift          = values[i + 1U] - moved;
        radius         = ((values[i] - shift) * sine) + (2 * cosine * kept);
        moved          = sine * radius;
        values[i + 1U] = shift + moved;
        shift          = (cosine * radius) - kept;
        (void)b_matrixnd_rotatef32(basis + (i * order), basis + ((i + 1U) * order), dimension, cosine, sine, NULL);
      }

      if (split) {
        continue;
      }

      values[low] -= moved;
      off[low]  = shift;
      off[high] = 0;
    }
  }

  for (low = 0; low < dimension; low++) {
    uint32 smallest = low;

    for (i = low + 1U; i < dimension; i++) {
      if (values[i] < values[smallest]) {
        smallest = i;
      }
    }

    if (smallest != low) {
      real32 kept = values[low];

      values[low]      = values[smallest];
      values[smallest] = kept;
      b_matrixnd_swapf32(basis + (low * order), basis + (smallest * order), dimension);
    }
  }

  return BMS_SUCCESS;
}

/*
Implicit-shift QR on an upper bidiagonal of 'count' diagonal and count - 1
superdiagonal entries. The rotations turn the rows of left (count by length) and
right (count by count) along.
*/
static BMathStatus b_matrixnd_bidiagonal_iteratef32(real32 *diagonal, real32 *off, uint32 count, real32 *left, uint32 length, real32 *right) {
  real32 largest = 0;
  size_t limit   = (size_t)B_MATRIXND_SVD_ITERATIONS * count;
  size_t steps   = 0;
  uint32 high    = count - 1U;
  uint32 low;
  uint32 k;
  uint32 zero;

  for (k = 0; k < count; k++) {
    largest = blaze_numerics_fmaxf32(largest, blaze_numerics_fabsf32(diagonal[k]));

    if (k + 1U < count) {
      largest = blaze_numerics_fmaxf32(largest, blaze_numerics_fabsf32(off[k]));
    }
  }

  while (high > 0) {
    real32 scale = blaze_numerics_fabsf32(diagonal[high - 1U]) + blaze_numerics_fabsf32(diagonal[high]);
    real32 y;
    real32 z;
    real32 radius;
    real32 cosine;
    real32 sine;

    if (blaze_numerics_fabsf32(off[high - 1U]) <= REAL32_EPSILON * scale || blaze_numerics_fabsf32(off[high - 1U]) <= B_MATRIXND_NEGLIGIBLE_F32) {
      off[high - 1U] = 0;
      high--;
      continue;
    }

    for (low = high - 1U; low > 0; low--) {
      scale = blaze_numerics_fabsf32(diagonal[low - 1U]) + blaze_numerics_fabsf32(diagonal[low]);

      if (blaze_numerics_fabsf32(off[low - 1U]) <= REAL32_EPSILON * scale || blaze_numerics_fabsf32(off[low - 1U]) <= B_MATRIXND_NEGLIGIBLE_F32) {
        break;
      }
    }

    for (zero = low; zero <= high; zero++) {
      if (blaze_numerics_fabsf32(diagonal[zero]) <= REAL32_EPSILON * largest) {
        break;
      }
    }

    if (zero <= high) {
      /* A zero on the diagonal lets its row, or the last column, be cleared, which splits the block. */
      diagonal[zero] = 0;

      if (zero < high) {
        z         = off[zero];
        off[zero] = 0;

        for (k = zero + 1U; k <= high; k++) {
          radius      = blaze_numerics_hypotf32(diagonal[k], z);
          cosine      = radius <= B_MATRIXND_NEGLIGIBLE_F32 ? 1 : diagonal[k] / radius;
          sine        = radius <= B_MATRIXND_NEGLIGIBLE_F32 ? 0 : z / radius;
          diagonal[k] = radius;

          if (k < high) {
            z      = -sine * off[k];
            off[k] = cosine * off[k];
          }

          (void)b_matrixnd_rotatef32(left + ((size_t)zero * length), left + ((size_t)k * length), length, cosine, sine, NULL);
        }
      } else {
        z              = off[high - 1U];
        off[high - 1U] = 0;

        for (k = high; k-- > low;) {
          radius      = blaze_numerics_hypotf32(diagonal[k], z);
          cosine      = radius <= B_MATRIXND_NEGLIGIBLE_F32 ? 1 : diagonal[k] / radius;
          sine        = radius <= B_MATRIXND_NEGLIGIBLE_F32 ? 0 : z / radius;
          diagonal[k] = radius;

          if (k > low) {
            z           = -sine * off[k - 1U];
            off[k - 1U] = cosine * off[k - 1U];
          }

          (void)b_matrixnd_rotatef32(right + ((size_t)k * count), right + ((size_t)high * count), count, cosine, -sine, NULL);
        }
      }

      continue;
    }

    if (steps++ == limit) {
      return BMS_LIMIT;
    }

    {
      /* The shift is the eigenvalue of the trailing two by two of B^T B nearer its last entry. */
      real32 before = high - 1U > low ? off[high - 2U] : 0;
      real32 first  = (diagonal[high - 1U] * diagonal[high - 1U]) + (before * before);
      real32 cross  = diagonal[high - 1U] * off[high - 1U];
      real32 last   = (diagonal[high] * diagonal[high]) + (off[high - 1U] * off[high - 1U]);
      real32 half   = (first - last) / 2;
      real32 shift  = last;

      if (cross != 0) {
        shift = last - ((cross / (half + blaze_numerics_copysignf32(blaze_numerics_hypotf32(half, cross), half))) * cross);
      }

      y = (diagonal[low] * diagonal[low]) - shift;
      z = diagonal[low] * off[low];
    }

    /* The bulge is chased down the block: a rotation of two columns, then one of two rows. */
    for (k = low; k < high; k++) {
      radius = blaze_numerics_hypotf32(y, z);
      cosine = radius <= B_MATRIXND_NEGLIGIBLE_F32 ? 1 : y / radius;
      sine   = radius <= B_MATRIXND_NEGLIGIBLE_F32 ? 0 : z / radius;

      if (k > low) {
        off[k - 1U] = radius;
      }

      y                = (cosine * diagonal[k]) + (sine * off[k]);
      off[k]           = (cosine * off[k]) - (sine * diagonal[k]);
      z                = sine * diagonal[k + 1U];
      diagonal[k + 1U] = cosine * diagonal[k + 1U];
      (void)b_matrixnd_rotatef32(right + ((size_t)k * count), right + ((size_t)(k + 1U) * count), count, cosine, -sine, NULL);

      radius           = blaze_numerics_hypotf32(y, z);
      cosine           = radius <= B_MATRIXND_NEGLIGIBLE_F32 ? 1 : y / radius;
      sine             = radius <= B_MATRIXND_NEGLIGIBLE_F32 ? 0 : z / radius;
      diagonal[k]      = radius;
      y                = (cosine * off[k]) + (sine * diagonal[k + 1U]);
      diagonal[k + 1U] = (cosine * diagonal[k + 1U]) - (sine * off[k]);

      if (k + 1U < high) {
        z           = sine * off[k + 1U];
        off[k + 1U] = cosine * off[k + 1U];
      }

      (void)b_matrixnd_rotatef32(left + ((size_t)k * length), left + ((size_t)(k + 1U) * length), length, cosine, -sine, NULL);
    }

    off[high - 1U] = y;
  }

  return BMS_SUCCESS;
}

/*
The singular value decomposition of a tall matrix. columns holds it by its
columns, 'count' rows of 'length', and comes back as the left vectors by rows;
turned (count by count) receives the right vectors by rows; values descend.
spare holds 3 count + length.
*/
static BMathStatus b_matrixnd_svd_reducedf32(real32 *columns, uint32 count, uint32 length, real32 *values, real32 *turned, real32 *spare) {
  real32     *off   = spare;
  real32     *tauq  = spare + count;
  real32     *taup  = spare + (2U * (size_t)count);
  real32     *line  = spare + (3U * (size_t)count);
  size_t      span  = length;
  size_t      order = count;
  BMathStatus status;
  uint32      j;
  uint32      c;
  uint32      i;

  /* Bidiagonalise: a reflector from the left clears below the diagonal, one from the right beyond the superdiagonal. */
  for (j = 0; j < count; j++) {
    real32 *head  = columns + (j * span) + j;
    uint32  width = count - j - 1U;
    uint32  tail  = length - j - 1U;

    tauq[j] = b_matrixnd_householderf32(head, length - j, &values[j]);

    if (tauq[j] != 0) {
      for (c = j + 1U; c < count; c++) {
        b_matrixnd_reflectf32(columns + (c * span) + j, head, tauq[j], length - j);
      }
    }

    if (width == 0) {
      break;
    }

    for (c = 0; c < width; c++) {
      line[c] = columns[((j + 1U + c) * span) + j];
    }

    taup[j] = b_matrixnd_householderf32(line, width, &off[j]);

    for (c = 0; c < width; c++) {
      columns[((j + 1U + c) * span) + j] = line[c];
    }

    if (taup[j] == 0 || tail == 0) {
      continue;
    }

    nexus_memory_bytes_clear(line, tail * NEXUS_SIZEOF(real32));

    for (c = j + 1U; c < count; c++) {
      blaze_kernel_add_scaled_fusedf32(columns[(c * span) + j], columns + (c * span) + j + 1U, line, tail);
    }

    for (c = j + 1U; c < count; c++) {
      blaze_kernel_add_scaled_fusedf32(-taup[j] * columns[(c * span) + j], line, columns + (c * span) + j + 1U, tail);
    }
  }

  /* V^T, from the last right reflector to the first, while their vectors are still in place. */
  nexus_memory_bytes_clear(turned, order * order * NEXUS_SIZEOF(real32));

  for (i = 0; i < count; i++) {
    turned[(i * order) + i] = 1;
  }

  for (j = count - 1U; j-- > 0;) {
    uint32 width = count - j - 1U;

    if (taup[j] == 0) {
      continue;
    }

    for (c = 0; c < width; c++) {
      line[c] = columns[((j + 1U + c) * span) + j];
    }

    for (i = j + 1U; i < count; i++) {
      b_matrixnd_reflectf32(turned + (i * order) + j + 1U, line, taup[j], width);
    }
  }

  /* U^T in place of the columns, from the last left reflector to the first. */
  for (j = count; j-- > 0;) {
    real32 *head = columns + (j * span) + j;

    if (tauq[j] != 0) {
      for (c = j + 1U; c < count; c++) {
        b_matrixnd_reflectf32(columns + (c * span) + j, head, tauq[j], length - j);
      }

      for (i = 1U; i < length - j; i++) {
        head[i] *= -tauq[j];
      }

      head[0] = 1 - tauq[j];
    } else {
      nexus_memory_bytes_clear(head, (length - j) * NEXUS_SIZEOF(real32));
      head[0] = 1;
    }

    if (j > 0) {
      nexus_memory_bytes_clear(columns + (j * span), j * NEXUS_SIZEOF(real32));
    }
  }

  status = b_matrixnd_bidiagonal_iteratef32(values, off, count, columns, length, turned);

  if (status != BMS_SUCCESS) {
    return status;
  }

  for (j = 0; j < count; j++) {
    if (values[j] < 0) {
      values[j] = -values[j];

      for (i = 0; i < count; i++) {
        turned[(j * order) + i] = -turned[(j * order) + i];
      }
    }
  }

  for (j = 0; j < count; j++) {
    uint32 largest = j;

    for (i = j + 1U; i < count; i++) {
      if (values[i] > values[largest]) {
        largest = i;
      }
    }

    if (largest != j) {
      real32 kept = values[j];

      values[j]       = values[largest];
      values[largest] = kept;
      b_matrixnd_swapf32(columns + (j * span), columns + (largest * span), length);
      b_matrixnd_swapf32(turned + (j * order), turned + (largest * order), count);
    }
  }

  return BMS_SUCCESS;
}

/*
A matrix at least twice as tall as it is wide is first brought to its triangle
R, so that the iteration turns short vectors. columns is as above and keeps the
reflectors; reduced (count by count) takes R and returns its left vectors; the
left vectors of the whole matrix are written by rows to left (count by length).
spare holds 6 count.
*/
static BMathStatus b_matrixnd_svd_tallf32(real32 *columns, uint32 count, uint32 length, real32 *values, real32 *reduced, real32 *left, real32 *turned,
                                          real32 *spare) {
  real32     *tau   = spare;
  real32     *beta  = spare + count;
  size_t      span  = length;
  size_t      order = count;
  BMathStatus status;
  uint32      j;
  uint32      c;

  for (j = 0; j < count; j++) {
    real32 *head = columns + (j * span) + j;

    tau[j] = b_matrixnd_householderf32(head, length - j, &beta[j]);

    if (tau[j] != 0) {
      for (c = j + 1U; c < count; c++) {
        b_matrixnd_reflectf32(columns + (c * span) + j, head, tau[j], length - j);
      }
    }
  }

  /* R by its columns: column j is what stands before the diagonal of row j, then beta. */
  nexus_memory_bytes_clear(reduced, order * order * NEXUS_SIZEOF(real32));

  for (j = 0; j < count; j++) {
    if (j > 0) {
      nexus_memory_bytes_copy(columns + (j * span), reduced + (j * order), j * NEXUS_SIZEOF(real32));
    }

    reduced[(j * order) + j] = beta[j];
  }

  status = b_matrixnd_svd_reducedf32(reduced, count, count, values, turned, spare + (2U * (size_t)count));

  if (status != BMS_SUCCESS) {
    return status;
  }

  /* U = Q [U_R; 0], a row at a time. */
  nexus_memory_bytes_clear(left, order * span * NEXUS_SIZEOF(real32));

  for (c = 0; c < count; c++) {
    real32 *row = left + (c * span);

    nexus_memory_bytes_copy(reduced + (c * order), row, order * NEXUS_SIZEOF(real32));

    for (j = count; j-- > 0;) {
      if (tau[j] != 0) {
        b_matrixnd_reflectf32(row + j, columns + (j * span) + j, tau[j], length - j);
      }
    }
  }

  return BMS_SUCCESS;
}

/*
Turns x into the reflector H = I - tau v v^T with H x = (beta, 0, ...): v is
left in x with v[0] = 1. tau is 0, and x is left as it was, when the tail is
already zero.
*/
static real64 b_matrixnd_householderf64(real64 *x, uint32 length, real64 *beta) {
  real64 head = x[0];
  real64 tail = 0;
  real64 value;
  real64 divisor;
  uint32 index;

  if (length > 1U) {
    tail = b_matrixnd_normf64(x + 1, length - 1U);
  }

  /* A tail this small would be normalised from denormals, which leaves H far from orthogonal. */
  if (tail <= B_MATRIXND_NEGLIGIBLE_F64) {
    *beta = head;
    return 0;
  }

  value   = -blaze_numerics_copysignf64(blaze_numerics_hypotf64(head, tail), head);
  divisor = head - value;

  for (index = 1U; index < length; index++) {
    x[index] /= divisor;
  }

  x[0]  = 1;
  *beta = value;
  return (value - head) / value;
}

/* Applies H = I - tau v v^T to one row. */
static void b_matrixnd_reflectf64(real64 *row, const real64 *vector, real64 tau, uint32 length) {
  blaze_kernel_add_scaled_fusedf64(-tau * blaze_kernel_dot_fusedf64(row, vector, length), vector, row, length);
}

/*
The symmetric eigenproblem by tridiagonalisation and implicit QL. matrix is
packed, symmetric and destroyed; values receives the eigenvalues in ascending
order and basis their eigenvectors as rows. spare holds 3 N.
*/
static BMathStatus b_matrixnd_eigen_reducedf64(real64 *matrix, uint32 dimension, real64 *values, real64 *basis, real64 *spare) {
  real64 *off     = spare;
  real64 *tau     = spare + dimension;
  real64 *product = spare + (2U * (size_t)dimension);
  size_t  order   = dimension;
  uint32  k;
  uint32  i;
  uint32  low;
  uint32  high;
  uint32  iterations;

  for (k = 0; k + 2U < dimension; k++) {
    real64 *vector = matrix + (k * order) + k + 1U;
    real64 *block  = matrix + ((k + 1U) * order) + k + 1U;
    uint32  length = dimension - k - 1U;
    real64  half;

    tau[k] = b_matrixnd_householderf64(vector, length, &off[k]);

    if (tau[k] == 0) {
      continue;
    }

    for (i = 0; i < length; i++) {
      product[i] = tau[k] * blaze_kernel_dot_fusedf64(block + (i * order), vector, length);
    }

    half = -0.5 * tau[k] * blaze_kernel_dot_fusedf64(product, vector, length);
    blaze_kernel_add_scaled_fusedf64(half, vector, product, length);

    for (i = 0; i < length; i++) {
      blaze_kernel_add_scaled_fusedf64(-vector[i], product, block + (i * order), length);
      blaze_kernel_add_scaled_fusedf64(-product[i], vector, block + (i * order), length);
    }
  }

  for (i = 0; i < dimension; i++) {
    values[i] = matrix[(i * order) + i];
  }

  if (dimension > 1U) {
    off[dimension - 2U] = matrix[((dimension - 2U) * order) + dimension - 1U];
    tau[dimension - 2U] = 0;
  }

  off[dimension - 1U] = 0;

  /* The transpose of Q, built from the last reflector to the first: each only reaches the rows after it. */
  nexus_memory_bytes_clear(basis, order * order * NEXUS_SIZEOF(real64));

  for (i = 0; i < dimension; i++) {
    basis[(i * order) + i] = 1;
  }

  for (k = dimension > 2U ? dimension - 2U : 0U; k-- > 0;) {
    if (tau[k] == 0) {
      continue;
    }

    for (i = k + 1U; i < dimension; i++) {
      b_matrixnd_reflectf64(basis + (i * order) + k + 1U, matrix + (k * order) + k + 1U, tau[k], dimension - k - 1U);
    }
  }

  for (low = 0; low < dimension; low++) {
    iterations = 0;

    for (;;) {
      real64  shift;
      real64  radius;
      real64  sine   = 1;
      real64  cosine = 1;
      real64  moved  = 0;
      boolean split  = FALSE;

      for (high = low; high + 1U < dimension; high++) {
        real64 scale = blaze_numerics_fabsf64(values[high]) + blaze_numerics_fabsf64(values[high + 1U]);

        if (blaze_numerics_fabsf64(off[high]) <= REAL64_EPSILON * scale || blaze_numerics_fabsf64(off[high]) <= B_MATRIXND_NEGLIGIBLE_F64) {
          break;
        }
      }

      if (high == low) {
        break;
      }

      if (iterations++ == B_MATRIXND_QL_ITERATIONS) {
        return BMS_LIMIT;
      }

      /* Wilkinson's shift, from the two by two at the top of the block. */
      shift  = (values[low + 1U] - values[low]) / (2 * off[low]);
      radius = blaze_numerics_hypotf64(shift, 1);
      shift  = values[high] - values[low] + (off[low] / (shift + blaze_numerics_copysignf64(radius, shift)));

      for (i = high; i-- > low;) {
        real64 bulge = sine * off[i];
        real64 kept  = cosine * off[i];

        radius      = blaze_numerics_hypotf64(bulge, shift);
        off[i + 1U] = radius;

        if (radius <= B_MATRIXND_NEGLIGIBLE_F64) {
          values[i + 1U] -= moved;
          off[high] = 0;
          split     = TRUE;
          break;
        }

        sine           = bulge / radius;
        cosine         = shift / radius;
        shift          = values[i + 1U] - moved;
        radius         = ((values[i] - shift) * sine) + (2 * cosine * kept);
        moved          = sine * radius;
        values[i + 1U] = shift + moved;
        shift          = (cosine * radius) - kept;
        (void)b_matrixnd_rotatef64(basis + (i * order), basis + ((i + 1U) * order), dimension, cosine, sine, NULL);
      }

      if (split) {
        continue;
      }

      values[low] -= moved;
      off[low]  = shift;
      off[high] = 0;
    }
  }

  for (low = 0; low < dimension; low++) {
    uint32 smallest = low;

    for (i = low + 1U; i < dimension; i++) {
      if (values[i] < values[smallest]) {
        smallest = i;
      }
    }

    if (smallest != low) {
      real64 kept = values[low];

      values[low]      = values[smallest];
      values[smallest] = kept;
      b_matrixnd_swapf64(basis + (low * order), basis + (smallest * order), dimension);
    }
  }

  return BMS_SUCCESS;
}

/*
Implicit-shift QR on an upper bidiagonal of 'count' diagonal and count - 1
superdiagonal entries. The rotations turn the rows of left (count by length) and
right (count by count) along.
*/
static BMathStatus b_matrixnd_bidiagonal_iteratef64(real64 *diagonal, real64 *off, uint32 count, real64 *left, uint32 length, real64 *right) {
  real64 largest = 0;
  size_t limit   = (size_t)B_MATRIXND_SVD_ITERATIONS * count;
  size_t steps   = 0;
  uint32 high    = count - 1U;
  uint32 low;
  uint32 k;
  uint32 zero;

  for (k = 0; k < count; k++) {
    largest = blaze_numerics_fmaxf64(largest, blaze_numerics_fabsf64(diagonal[k]));

    if (k + 1U < count) {
      largest = blaze_numerics_fmaxf64(largest, blaze_numerics_fabsf64(off[k]));
    }
  }

  while (high > 0) {
    real64 scale = blaze_numerics_fabsf64(diagonal[high - 1U]) + blaze_numerics_fabsf64(diagonal[high]);
    real64 y;
    real64 z;
    real64 radius;
    real64 cosine;
    real64 sine;

    if (blaze_numerics_fabsf64(off[high - 1U]) <= REAL64_EPSILON * scale || blaze_numerics_fabsf64(off[high - 1U]) <= B_MATRIXND_NEGLIGIBLE_F64) {
      off[high - 1U] = 0;
      high--;
      continue;
    }

    for (low = high - 1U; low > 0; low--) {
      scale = blaze_numerics_fabsf64(diagonal[low - 1U]) + blaze_numerics_fabsf64(diagonal[low]);

      if (blaze_numerics_fabsf64(off[low - 1U]) <= REAL64_EPSILON * scale || blaze_numerics_fabsf64(off[low - 1U]) <= B_MATRIXND_NEGLIGIBLE_F64) {
        break;
      }
    }

    for (zero = low; zero <= high; zero++) {
      if (blaze_numerics_fabsf64(diagonal[zero]) <= REAL64_EPSILON * largest) {
        break;
      }
    }

    if (zero <= high) {
      /* A zero on the diagonal lets its row, or the last column, be cleared, which splits the block. */
      diagonal[zero] = 0;

      if (zero < high) {
        z         = off[zero];
        off[zero] = 0;

        for (k = zero + 1U; k <= high; k++) {
          radius      = blaze_numerics_hypotf64(diagonal[k], z);
          cosine      = radius <= B_MATRIXND_NEGLIGIBLE_F64 ? 1 : diagonal[k] / radius;
          sine        = radius <= B_MATRIXND_NEGLIGIBLE_F64 ? 0 : z / radius;
          diagonal[k] = radius;

          if (k < high) {
            z      = -sine * off[k];
            off[k] = cosine * off[k];
          }

          (void)b_matrixnd_rotatef64(left + ((size_t)zero * length), left + ((size_t)k * length), length, cosine, sine, NULL);
        }
      } else {
        z              = off[high - 1U];
        off[high - 1U] = 0;

        for (k = high; k-- > low;) {
          radius      = blaze_numerics_hypotf64(diagonal[k], z);
          cosine      = radius <= B_MATRIXND_NEGLIGIBLE_F64 ? 1 : diagonal[k] / radius;
          sine        = radius <= B_MATRIXND_NEGLIGIBLE_F64 ? 0 : z / radius;
          diagonal[k] = radius;

          if (k > low) {
            z           = -sine * off[k - 1U];
            off[k - 1U] = cosine * off[k - 1U];
          }

          (void)b_matrixnd_rotatef64(right + ((size_t)k * count), right + ((size_t)high * count), count, cosine, -sine, NULL);
        }
      }

      continue;
    }

    if (steps++ == limit) {
      return BMS_LIMIT;
    }

    {
      /* The shift is the eigenvalue of the trailing two by two of B^T B nearer its last entry. */
      real64 before = high - 1U > low ? off[high - 2U] : 0;
      real64 first  = (diagonal[high - 1U] * diagonal[high - 1U]) + (before * before);
      real64 cross  = diagonal[high - 1U] * off[high - 1U];
      real64 last   = (diagonal[high] * diagonal[high]) + (off[high - 1U] * off[high - 1U]);
      real64 half   = (first - last) / 2;
      real64 shift  = last;

      if (cross != 0) {
        shift = last - ((cross / (half + blaze_numerics_copysignf64(blaze_numerics_hypotf64(half, cross), half))) * cross);
      }

      y = (diagonal[low] * diagonal[low]) - shift;
      z = diagonal[low] * off[low];
    }

    /* The bulge is chased down the block: a rotation of two columns, then one of two rows. */
    for (k = low; k < high; k++) {
      radius = blaze_numerics_hypotf64(y, z);
      cosine = radius <= B_MATRIXND_NEGLIGIBLE_F64 ? 1 : y / radius;
      sine   = radius <= B_MATRIXND_NEGLIGIBLE_F64 ? 0 : z / radius;

      if (k > low) {
        off[k - 1U] = radius;
      }

      y                = (cosine * diagonal[k]) + (sine * off[k]);
      off[k]           = (cosine * off[k]) - (sine * diagonal[k]);
      z                = sine * diagonal[k + 1U];
      diagonal[k + 1U] = cosine * diagonal[k + 1U];
      (void)b_matrixnd_rotatef64(right + ((size_t)k * count), right + ((size_t)(k + 1U) * count), count, cosine, -sine, NULL);

      radius           = blaze_numerics_hypotf64(y, z);
      cosine           = radius <= B_MATRIXND_NEGLIGIBLE_F64 ? 1 : y / radius;
      sine             = radius <= B_MATRIXND_NEGLIGIBLE_F64 ? 0 : z / radius;
      diagonal[k]      = radius;
      y                = (cosine * off[k]) + (sine * diagonal[k + 1U]);
      diagonal[k + 1U] = (cosine * diagonal[k + 1U]) - (sine * off[k]);

      if (k + 1U < high) {
        z           = sine * off[k + 1U];
        off[k + 1U] = cosine * off[k + 1U];
      }

      (void)b_matrixnd_rotatef64(left + ((size_t)k * length), left + ((size_t)(k + 1U) * length), length, cosine, -sine, NULL);
    }

    off[high - 1U] = y;
  }

  return BMS_SUCCESS;
}

/*
The singular value decomposition of a tall matrix. columns holds it by its
columns, 'count' rows of 'length', and comes back as the left vectors by rows;
turned (count by count) receives the right vectors by rows; values descend.
spare holds 3 count + length.
*/
static BMathStatus b_matrixnd_svd_reducedf64(real64 *columns, uint32 count, uint32 length, real64 *values, real64 *turned, real64 *spare) {
  real64     *off   = spare;
  real64     *tauq  = spare + count;
  real64     *taup  = spare + (2U * (size_t)count);
  real64     *line  = spare + (3U * (size_t)count);
  size_t      span  = length;
  size_t      order = count;
  BMathStatus status;
  uint32      j;
  uint32      c;
  uint32      i;

  /* Bidiagonalise: a reflector from the left clears below the diagonal, one from the right beyond the superdiagonal. */
  for (j = 0; j < count; j++) {
    real64 *head  = columns + (j * span) + j;
    uint32  width = count - j - 1U;
    uint32  tail  = length - j - 1U;

    tauq[j] = b_matrixnd_householderf64(head, length - j, &values[j]);

    if (tauq[j] != 0) {
      for (c = j + 1U; c < count; c++) {
        b_matrixnd_reflectf64(columns + (c * span) + j, head, tauq[j], length - j);
      }
    }

    if (width == 0) {
      break;
    }

    for (c = 0; c < width; c++) {
      line[c] = columns[((j + 1U + c) * span) + j];
    }

    taup[j] = b_matrixnd_householderf64(line, width, &off[j]);

    for (c = 0; c < width; c++) {
      columns[((j + 1U + c) * span) + j] = line[c];
    }

    if (taup[j] == 0 || tail == 0) {
      continue;
    }

    nexus_memory_bytes_clear(line, tail * NEXUS_SIZEOF(real64));

    for (c = j + 1U; c < count; c++) {
      blaze_kernel_add_scaled_fusedf64(columns[(c * span) + j], columns + (c * span) + j + 1U, line, tail);
    }

    for (c = j + 1U; c < count; c++) {
      blaze_kernel_add_scaled_fusedf64(-taup[j] * columns[(c * span) + j], line, columns + (c * span) + j + 1U, tail);
    }
  }

  /* V^T, from the last right reflector to the first, while their vectors are still in place. */
  nexus_memory_bytes_clear(turned, order * order * NEXUS_SIZEOF(real64));

  for (i = 0; i < count; i++) {
    turned[(i * order) + i] = 1;
  }

  for (j = count - 1U; j-- > 0;) {
    uint32 width = count - j - 1U;

    if (taup[j] == 0) {
      continue;
    }

    for (c = 0; c < width; c++) {
      line[c] = columns[((j + 1U + c) * span) + j];
    }

    for (i = j + 1U; i < count; i++) {
      b_matrixnd_reflectf64(turned + (i * order) + j + 1U, line, taup[j], width);
    }
  }

  /* U^T in place of the columns, from the last left reflector to the first. */
  for (j = count; j-- > 0;) {
    real64 *head = columns + (j * span) + j;

    if (tauq[j] != 0) {
      for (c = j + 1U; c < count; c++) {
        b_matrixnd_reflectf64(columns + (c * span) + j, head, tauq[j], length - j);
      }

      for (i = 1U; i < length - j; i++) {
        head[i] *= -tauq[j];
      }

      head[0] = 1 - tauq[j];
    } else {
      nexus_memory_bytes_clear(head, (length - j) * NEXUS_SIZEOF(real64));
      head[0] = 1;
    }

    if (j > 0) {
      nexus_memory_bytes_clear(columns + (j * span), j * NEXUS_SIZEOF(real64));
    }
  }

  status = b_matrixnd_bidiagonal_iteratef64(values, off, count, columns, length, turned);

  if (status != BMS_SUCCESS) {
    return status;
  }

  for (j = 0; j < count; j++) {
    if (values[j] < 0) {
      values[j] = -values[j];

      for (i = 0; i < count; i++) {
        turned[(j * order) + i] = -turned[(j * order) + i];
      }
    }
  }

  for (j = 0; j < count; j++) {
    uint32 largest = j;

    for (i = j + 1U; i < count; i++) {
      if (values[i] > values[largest]) {
        largest = i;
      }
    }

    if (largest != j) {
      real64 kept = values[j];

      values[j]       = values[largest];
      values[largest] = kept;
      b_matrixnd_swapf64(columns + (j * span), columns + (largest * span), length);
      b_matrixnd_swapf64(turned + (j * order), turned + (largest * order), count);
    }
  }

  return BMS_SUCCESS;
}

/*
A matrix at least twice as tall as it is wide is first brought to its triangle
R, so that the iteration turns short vectors. columns is as above and keeps the
reflectors; reduced (count by count) takes R and returns its left vectors; the
left vectors of the whole matrix are written by rows to left (count by length).
spare holds 6 count.
*/
static BMathStatus b_matrixnd_svd_tallf64(real64 *columns, uint32 count, uint32 length, real64 *values, real64 *reduced, real64 *left, real64 *turned,
                                          real64 *spare) {
  real64     *tau   = spare;
  real64     *beta  = spare + count;
  size_t      span  = length;
  size_t      order = count;
  BMathStatus status;
  uint32      j;
  uint32      c;

  for (j = 0; j < count; j++) {
    real64 *head = columns + (j * span) + j;

    tau[j] = b_matrixnd_householderf64(head, length - j, &beta[j]);

    if (tau[j] != 0) {
      for (c = j + 1U; c < count; c++) {
        b_matrixnd_reflectf64(columns + (c * span) + j, head, tau[j], length - j);
      }
    }
  }

  /* R by its columns: column j is what stands before the diagonal of row j, then beta. */
  nexus_memory_bytes_clear(reduced, order * order * NEXUS_SIZEOF(real64));

  for (j = 0; j < count; j++) {
    if (j > 0) {
      nexus_memory_bytes_copy(columns + (j * span), reduced + (j * order), j * NEXUS_SIZEOF(real64));
    }

    reduced[(j * order) + j] = beta[j];
  }

  status = b_matrixnd_svd_reducedf64(reduced, count, count, values, turned, spare + (2U * (size_t)count));

  if (status != BMS_SUCCESS) {
    return status;
  }

  /* U = Q [U_R; 0], a row at a time. */
  nexus_memory_bytes_clear(left, order * span * NEXUS_SIZEOF(real64));

  for (c = 0; c < count; c++) {
    real64 *row = left + (c * span);

    nexus_memory_bytes_copy(reduced + (c * order), row, order * NEXUS_SIZEOF(real64));

    for (j = count; j-- > 0;) {
      if (tau[j] != 0) {
        b_matrixnd_reflectf64(row + j, columns + (j * span) + j, tau[j], length - j);
      }
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixnd_eigen_symmetric_tridiagonalf32(const BMatrixNdConstf32 *matrix, real32 symmetry_tolerance, real32 *eigenvalues,
                                                          size_t eigenvalue_capacity, BMatrixNdf32 *eigenvectors, real32 *workspace,
                                                          size_t workspace_count) {
  BMathStatus status;
  size_t      input_span;
  size_t      vector_span;
  size_t      value_span;
  size_t      work_span;
  size_t      needed;
  size_t      order;
  uint32      dimension;
  uint32      row;
  uint32      column;
  int32       exponent = 0;
  boolean     handled  = FALSE;
  real32     *working;
  real32     *values;
  real32     *vectors;
  real32      scale;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && eigenvalues != NULL && eigenvectors != NULL && workspace != NULL, "%s",
                             "eigen descriptors and storage must not be NULL");
  status = b_matrixnd_input_validatef32(matrix->elements, matrix->rows, matrix->columns, matrix->row_stride, matrix->capacity, &input_span);
  if (status != BMS_SUCCESS) {
    return status;
  }
  dimension = matrix->rows;
  order     = dimension;
  if (matrix->columns != dimension || eigenvectors->rows != dimension || eigenvectors->columns != dimension) {
    return BMS_SHAPE_MISMATCH;
  }
  if (!blaze_numerics_is_finitef32(symmetry_tolerance) || symmetry_tolerance < 0 || symmetry_tolerance >= 1) {
    return BMS_INVALID_ARGUMENT;
  }
  status = blaze_matrixnd_eigen_symmetric_tridiagonal_workspace_count_get(dimension, &needed);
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
      nexus_memory_ranges_overlap(eigenvalues, value_span, eigenvectors->elements, vector_span)) {
    return BMS_OVERLAP;
  }
  scale = b_matrixnd_magnitudef32(matrix->elements, dimension, dimension, matrix->row_stride);
  for (row = 1; row < dimension; row++) {
    for (column = 0; column < row; column++) {
      real32 lower = matrix->elements[((size_t)row * matrix->row_stride) + column];
      real32 upper = matrix->elements[((size_t)column * matrix->row_stride) + row];

      if ((symmetry_tolerance == 0 && lower != upper) ||
          (scale != 0 && blaze_numerics_fabsf32((lower / scale) - (upper / scale)) > symmetry_tolerance)) {
        return BMS_INVALID_ARGUMENT;
      }
    }
  }

  /* The lower triangle, mirrored. */
  working = workspace;
  for (row = 0; row < dimension; row++) {
    for (column = 0; column <= row; column++) {
      real32 element = matrix->elements[((size_t)row * matrix->row_stride) + column];

      working[((size_t)row * order) + column] = element;
      working[((size_t)column * order) + row] = element;
    }
  }

#if BLAZE_BACKEND_OPENBLAS
  values  = workspace + (order * order);
  vectors = working;
  handled = b_backend_openblas_eigen_symmetricf32(working, dimension, values, values + order, &status);
  if (handled && status != BMS_SUCCESS) {
    return status;
  }
#endif

  if (!handled) {
    vectors = workspace + (order * order);
    values  = vectors + (order * order);
    (void)blaze_numerics_frexpf32(scale, &exponent);

    for (row = 0; row < order * order; row++) {
      working[row] = blaze_numerics_ldexpf32(working[row], -exponent);
    }

    status = b_matrixnd_eigen_reducedf32(working, dimension, values, vectors, values + order);
    if (status != BMS_SUCCESS) {
      return status;
    }
  }

  for (row = 0; row < dimension; row++) {
    values[row] = blaze_numerics_ldexpf32(values[row], exponent);
    if (!blaze_numerics_is_finitef32(values[row])) {
      return BMS_NONFINITE;
    }
  }
  for (row = 0; row < dimension; row++) {
    eigenvalues[row] = values[row];
    for (column = 0; column < dimension; column++) {
      eigenvectors->elements[((size_t)row * eigenvectors->row_stride) + column] = vectors[((size_t)column * order) + row];
    }
  }
  return BMS_SUCCESS;
}

BMathStatus blaze_matrixnd_svd_bidiagonalf32(const BMatrixNdConstf32 *matrix, BMatrixNdf32 *left_vectors, real32 *singular_values,
                                             size_t singular_capacity, BMatrixNdf32 *right_transpose, real32 *workspace, size_t workspace_count) {
  BMathStatus status;
  size_t      input_span;
  size_t      left_span;
  size_t      right_span;
  size_t      value_span;
  size_t      work_span;
  size_t      needed;
  size_t      thin;
  size_t      wide;
  uint32      rows;
  uint32      columns;
  uint32      count;
  uint32      length;
  uint32      row;
  uint32      column;
  int32       exponent = 0;
#if BLAZE_BACKEND_OPENBLAS
  boolean handled;
#endif
  boolean upright;
  real32 *values;
  real32 *left;
  real32 *turned;
  real32 *packed;
  real32 *reduced;
  real32 *spare;
  size_t  line;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && left_vectors != NULL && singular_values != NULL && right_transpose != NULL && workspace != NULL, "%s",
                             "SVD descriptors and storage must not be NULL");
  status = b_matrixnd_input_validatef32(matrix->elements, matrix->rows, matrix->columns, matrix->row_stride, matrix->capacity, &input_span);
  if (status != BMS_SUCCESS) {
    return status;
  }
  rows    = matrix->rows;
  columns = matrix->columns;
  count   = rows < columns ? rows : columns;
  length  = rows < columns ? columns : rows;
  thin    = count;
  wide    = length;
  upright = (boolean)(rows >= columns);
  if (left_vectors->rows != rows || left_vectors->columns != count || right_transpose->rows != count || right_transpose->columns != columns) {
    return BMS_SHAPE_MISMATCH;
  }
  status = blaze_matrixnd_svd_bidiagonal_workspace_count_get(rows, columns, &needed);
  if (status != BMS_SUCCESS) {
    return status;
  }
  if (workspace_count < needed || singular_capacity < count) {
    return BMS_WORKSPACE_TOO_SMALL;
  }
  if (!blaze_matrixnd_layout_validate(left_vectors->elements, rows, count, left_vectors->row_stride, left_vectors->capacity, NEXUS_SIZEOF(real32),
                                      &left_span) ||
      !blaze_matrixnd_layout_validate(right_transpose->elements, count, columns, right_transpose->row_stride, right_transpose->capacity,
                                      NEXUS_SIZEOF(real32), &right_span) ||
      !nexus_memory_span_validate(singular_values, count, NEXUS_SIZEOF(real32), &value_span) ||
      !nexus_memory_span_validate(workspace, needed, NEXUS_SIZEOF(real32), &work_span)) {
    return BMS_INVALID_ARGUMENT;
  }
  if (nexus_memory_ranges_overlap(workspace, work_span, matrix->elements, input_span) ||
      nexus_memory_ranges_overlap(workspace, work_span, left_vectors->elements, left_span) ||
      nexus_memory_ranges_overlap(workspace, work_span, singular_values, value_span) ||
      nexus_memory_ranges_overlap(workspace, work_span, right_transpose->elements, right_span) ||
      nexus_memory_ranges_overlap(left_vectors->elements, left_span, singular_values, value_span) ||
      nexus_memory_ranges_overlap(right_transpose->elements, right_span, singular_values, value_span) ||
      nexus_memory_ranges_overlap(left_vectors->elements, left_span, right_transpose->elements, right_span)) {
    return BMS_OVERLAP;
  }

#if BLAZE_BACKEND_OPENBLAS
  {
    size_t backend_needed;

    if (b_backend_openblas_svd_workspace_count_get(rows, columns, &backend_needed)) {
      real32 *right;
      real32 *rest;

      packed = workspace;
      values = packed + (wide * thin);
      left   = values + thin;
      right  = left + ((size_t)rows * thin);
      rest   = right + (thin * columns);
      for (row = 0; row < rows; row++) {
        nexus_memory_bytes_copy(matrix->elements + ((size_t)row * matrix->row_stride), packed + ((size_t)row * columns),
                                columns * NEXUS_SIZEOF(real32));
      }
      handled = b_backend_openblas_svdf32(packed, rows, columns, values, left, right, rest, needed - (size_t)(rest - workspace), &status);
      if (handled) {
        if (status != BMS_SUCCESS) {
          return status;
        }
        for (row = 0; row < rows; row++) {
          nexus_memory_bytes_copy(left + ((size_t)row * thin), left_vectors->elements + ((size_t)row * left_vectors->row_stride),
                                  thin * NEXUS_SIZEOF(real32));
        }
        for (row = 0; row < count; row++) {
          nexus_memory_bytes_copy(right + ((size_t)row * columns), right_transpose->elements + ((size_t)row * right_transpose->row_stride),
                                  columns * NEXUS_SIZEOF(real32));
          singular_values[row] = values[row];
        }
        return BMS_SUCCESS;
      }
    }
  }
#endif

  /* The matrix by the columns of its taller form, scaled so that no square overflows. */
  (void)blaze_numerics_frexpf32(b_matrixnd_magnitudef32(matrix->elements, rows, columns, matrix->row_stride), &exponent);
  packed = workspace;
  for (row = 0; row < rows; row++) {
    for (column = 0; column < columns; column++) {
      real32 element = blaze_numerics_ldexpf32(matrix->elements[((size_t)row * matrix->row_stride) + column], -exponent);

      if (upright) {
        packed[((size_t)column * wide) + row] = element;
      } else {
        packed[((size_t)row * wide) + column] = element;
      }
    }
  }

  /* The left vectors of the taller form end up by rows in 'left', the right ones in 'turned'. */
  if (wide / 2U >= thin) {
    reduced = packed + (thin * wide);
    left    = reduced + (thin * thin);
    turned  = left + (thin * wide);
    values  = turned + (thin * thin);
    spare   = values + thin;
    status  = b_matrixnd_svd_tallf32(packed, count, length, values, reduced, left, turned, spare);
  } else {
    left   = packed;
    turned = packed + (thin * wide);
    values = turned + (thin * thin);
    spare  = values + thin;
    status = b_matrixnd_svd_reducedf32(packed, count, length, values, turned, spare);
  }
  if (status != BMS_SUCCESS) {
    return status;
  }

  for (row = 0; row < count; row++) {
    values[row] = blaze_numerics_ldexpf32(values[row], exponent);
    if (!blaze_numerics_is_finitef32(values[row])) {
      return BMS_NONFINITE;
    }
  }
  for (row = 0; row < count; row++) {
    singular_values[row] = values[row];
  }
  if (upright) {
    for (line = 0; line < thin; line++) {
      for (row = 0; row < rows; row++) {
        left_vectors->elements[((size_t)row * left_vectors->row_stride) + line] = left[(line * wide) + row];
      }
      nexus_memory_bytes_copy(turned + (line * thin), right_transpose->elements + (line * right_transpose->row_stride), thin * NEXUS_SIZEOF(real32));
    }
  } else {
    for (line = 0; line < thin; line++) {
      for (row = 0; row < rows; row++) {
        left_vectors->elements[((size_t)row * left_vectors->row_stride) + line] = turned[(line * thin) + row];
      }
      nexus_memory_bytes_copy(left + (line * wide), right_transpose->elements + (line * right_transpose->row_stride), wide * NEXUS_SIZEOF(real32));
    }
  }
  return BMS_SUCCESS;
}

BMathStatus blaze_matrixnd_pseudoinverse_bidiagonalf32(const BMatrixNdConstf32 *matrix, real32 relative_cutoff, BMatrixNdf32 *out, real32 *workspace,
                                                       size_t workspace_count) {
  BMathStatus  status;
  size_t       input_span;
  size_t       output_span;
  size_t       work_span;
  size_t       needed;
  size_t       svd_workspace_count;
  uint32       count;
  BMatrixNdf32 left_vectors;
  BMatrixNdf32 right_transpose;
  real32      *singular_values;
  real32      *scratch;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && out != NULL && workspace != NULL, "%s", "pseudoinverse storage must not be NULL");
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
  status = blaze_matrixnd_pseudoinverse_bidiagonal_workspace_count_get(matrix->rows, matrix->columns, &needed);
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
      nexus_memory_ranges_overlap(workspace, work_span, out->elements, output_span)) {
    return BMS_OVERLAP;
  }
  count                      = matrix->rows < matrix->columns ? matrix->rows : matrix->columns;
  left_vectors.elements      = workspace;
  left_vectors.rows          = matrix->rows;
  left_vectors.columns       = count;
  left_vectors.row_stride    = count;
  left_vectors.capacity      = (size_t)matrix->rows * count;
  right_transpose.elements   = workspace + left_vectors.capacity;
  right_transpose.rows       = count;
  right_transpose.columns    = matrix->columns;
  right_transpose.row_stride = matrix->columns;
  right_transpose.capacity   = (size_t)count * matrix->columns;
  singular_values            = right_transpose.elements + right_transpose.capacity;
  scratch                    = singular_values + count;
  status                     = blaze_matrixnd_svd_bidiagonal_workspace_count_get(matrix->rows, matrix->columns, &svd_workspace_count);
  if (status != BMS_SUCCESS) {
    return status;
  }
  status = blaze_matrixnd_svd_bidiagonalf32(matrix, &left_vectors, singular_values, count, &right_transpose, scratch, svd_workspace_count);
  if (status != BMS_SUCCESS) {
    return status;
  }
  return b_matrixnd_pseudoinverse_buildf32(left_vectors.elements, right_transpose.elements, singular_values, count, relative_cutoff, scratch, out);
}

BMathStatus blaze_matrixnd_eigen_symmetric_tridiagonalf64(const BMatrixNdConstf64 *matrix, real64 symmetry_tolerance, real64 *eigenvalues,
                                                          size_t eigenvalue_capacity, BMatrixNdf64 *eigenvectors, real64 *workspace,
                                                          size_t workspace_count) {
  BMathStatus status;
  size_t      input_span;
  size_t      vector_span;
  size_t      value_span;
  size_t      work_span;
  size_t      needed;
  size_t      order;
  uint32      dimension;
  uint32      row;
  uint32      column;
  int32       exponent = 0;
  boolean     handled  = FALSE;
  real64     *working;
  real64     *values;
  real64     *vectors;
  real64      scale;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && eigenvalues != NULL && eigenvectors != NULL && workspace != NULL, "%s",
                             "eigen descriptors and storage must not be NULL");
  status = b_matrixnd_input_validatef64(matrix->elements, matrix->rows, matrix->columns, matrix->row_stride, matrix->capacity, &input_span);
  if (status != BMS_SUCCESS) {
    return status;
  }
  dimension = matrix->rows;
  order     = dimension;
  if (matrix->columns != dimension || eigenvectors->rows != dimension || eigenvectors->columns != dimension) {
    return BMS_SHAPE_MISMATCH;
  }
  if (!blaze_numerics_is_finitef64(symmetry_tolerance) || symmetry_tolerance < 0 || symmetry_tolerance >= 1) {
    return BMS_INVALID_ARGUMENT;
  }
  status = blaze_matrixnd_eigen_symmetric_tridiagonal_workspace_count_get(dimension, &needed);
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
      nexus_memory_ranges_overlap(eigenvalues, value_span, eigenvectors->elements, vector_span)) {
    return BMS_OVERLAP;
  }
  scale = b_matrixnd_magnitudef64(matrix->elements, dimension, dimension, matrix->row_stride);
  for (row = 1; row < dimension; row++) {
    for (column = 0; column < row; column++) {
      real64 lower = matrix->elements[((size_t)row * matrix->row_stride) + column];
      real64 upper = matrix->elements[((size_t)column * matrix->row_stride) + row];

      if ((symmetry_tolerance == 0 && lower != upper) ||
          (scale != 0 && blaze_numerics_fabsf64((lower / scale) - (upper / scale)) > symmetry_tolerance)) {
        return BMS_INVALID_ARGUMENT;
      }
    }
  }

  /* The lower triangle, mirrored. */
  working = workspace;
  for (row = 0; row < dimension; row++) {
    for (column = 0; column <= row; column++) {
      real64 element = matrix->elements[((size_t)row * matrix->row_stride) + column];

      working[((size_t)row * order) + column] = element;
      working[((size_t)column * order) + row] = element;
    }
  }

#if BLAZE_BACKEND_OPENBLAS
  values  = workspace + (order * order);
  vectors = working;
  handled = b_backend_openblas_eigen_symmetricf64(working, dimension, values, values + order, &status);
  if (handled && status != BMS_SUCCESS) {
    return status;
  }
#endif

  if (!handled) {
    vectors = workspace + (order * order);
    values  = vectors + (order * order);
    (void)blaze_numerics_frexpf64(scale, &exponent);

    for (row = 0; row < order * order; row++) {
      working[row] = blaze_numerics_ldexpf64(working[row], -exponent);
    }

    status = b_matrixnd_eigen_reducedf64(working, dimension, values, vectors, values + order);
    if (status != BMS_SUCCESS) {
      return status;
    }
  }

  for (row = 0; row < dimension; row++) {
    values[row] = blaze_numerics_ldexpf64(values[row], exponent);
    if (!blaze_numerics_is_finitef64(values[row])) {
      return BMS_NONFINITE;
    }
  }
  for (row = 0; row < dimension; row++) {
    eigenvalues[row] = values[row];
    for (column = 0; column < dimension; column++) {
      eigenvectors->elements[((size_t)row * eigenvectors->row_stride) + column] = vectors[((size_t)column * order) + row];
    }
  }
  return BMS_SUCCESS;
}

BMathStatus blaze_matrixnd_svd_bidiagonalf64(const BMatrixNdConstf64 *matrix, BMatrixNdf64 *left_vectors, real64 *singular_values,
                                             size_t singular_capacity, BMatrixNdf64 *right_transpose, real64 *workspace, size_t workspace_count) {
  BMathStatus status;
  size_t      input_span;
  size_t      left_span;
  size_t      right_span;
  size_t      value_span;
  size_t      work_span;
  size_t      needed;
  size_t      thin;
  size_t      wide;
  uint32      rows;
  uint32      columns;
  uint32      count;
  uint32      length;
  uint32      row;
  uint32      column;
  int32       exponent = 0;
#if BLAZE_BACKEND_OPENBLAS
  boolean handled;
#endif
  boolean upright;
  real64 *values;
  real64 *left;
  real64 *turned;
  real64 *packed;
  real64 *reduced;
  real64 *spare;
  size_t  line;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && left_vectors != NULL && singular_values != NULL && right_transpose != NULL && workspace != NULL, "%s",
                             "SVD descriptors and storage must not be NULL");
  status = b_matrixnd_input_validatef64(matrix->elements, matrix->rows, matrix->columns, matrix->row_stride, matrix->capacity, &input_span);
  if (status != BMS_SUCCESS) {
    return status;
  }
  rows    = matrix->rows;
  columns = matrix->columns;
  count   = rows < columns ? rows : columns;
  length  = rows < columns ? columns : rows;
  thin    = count;
  wide    = length;
  upright = (boolean)(rows >= columns);
  if (left_vectors->rows != rows || left_vectors->columns != count || right_transpose->rows != count || right_transpose->columns != columns) {
    return BMS_SHAPE_MISMATCH;
  }
  status = blaze_matrixnd_svd_bidiagonal_workspace_count_get(rows, columns, &needed);
  if (status != BMS_SUCCESS) {
    return status;
  }
  if (workspace_count < needed || singular_capacity < count) {
    return BMS_WORKSPACE_TOO_SMALL;
  }
  if (!blaze_matrixnd_layout_validate(left_vectors->elements, rows, count, left_vectors->row_stride, left_vectors->capacity, NEXUS_SIZEOF(real64),
                                      &left_span) ||
      !blaze_matrixnd_layout_validate(right_transpose->elements, count, columns, right_transpose->row_stride, right_transpose->capacity,
                                      NEXUS_SIZEOF(real64), &right_span) ||
      !nexus_memory_span_validate(singular_values, count, NEXUS_SIZEOF(real64), &value_span) ||
      !nexus_memory_span_validate(workspace, needed, NEXUS_SIZEOF(real64), &work_span)) {
    return BMS_INVALID_ARGUMENT;
  }
  if (nexus_memory_ranges_overlap(workspace, work_span, matrix->elements, input_span) ||
      nexus_memory_ranges_overlap(workspace, work_span, left_vectors->elements, left_span) ||
      nexus_memory_ranges_overlap(workspace, work_span, singular_values, value_span) ||
      nexus_memory_ranges_overlap(workspace, work_span, right_transpose->elements, right_span) ||
      nexus_memory_ranges_overlap(left_vectors->elements, left_span, singular_values, value_span) ||
      nexus_memory_ranges_overlap(right_transpose->elements, right_span, singular_values, value_span) ||
      nexus_memory_ranges_overlap(left_vectors->elements, left_span, right_transpose->elements, right_span)) {
    return BMS_OVERLAP;
  }

#if BLAZE_BACKEND_OPENBLAS
  {
    size_t backend_needed;

    if (b_backend_openblas_svd_workspace_count_get(rows, columns, &backend_needed)) {
      real64 *right;
      real64 *rest;

      packed = workspace;
      values = packed + (wide * thin);
      left   = values + thin;
      right  = left + ((size_t)rows * thin);
      rest   = right + (thin * columns);
      for (row = 0; row < rows; row++) {
        nexus_memory_bytes_copy(matrix->elements + ((size_t)row * matrix->row_stride), packed + ((size_t)row * columns),
                                columns * NEXUS_SIZEOF(real64));
      }
      handled = b_backend_openblas_svdf64(packed, rows, columns, values, left, right, rest, needed - (size_t)(rest - workspace), &status);
      if (handled) {
        if (status != BMS_SUCCESS) {
          return status;
        }
        for (row = 0; row < rows; row++) {
          nexus_memory_bytes_copy(left + ((size_t)row * thin), left_vectors->elements + ((size_t)row * left_vectors->row_stride),
                                  thin * NEXUS_SIZEOF(real64));
        }
        for (row = 0; row < count; row++) {
          nexus_memory_bytes_copy(right + ((size_t)row * columns), right_transpose->elements + ((size_t)row * right_transpose->row_stride),
                                  columns * NEXUS_SIZEOF(real64));
          singular_values[row] = values[row];
        }
        return BMS_SUCCESS;
      }
    }
  }
#endif

  /* The matrix by the columns of its taller form, scaled so that no square overflows. */
  (void)blaze_numerics_frexpf64(b_matrixnd_magnitudef64(matrix->elements, rows, columns, matrix->row_stride), &exponent);
  packed = workspace;
  for (row = 0; row < rows; row++) {
    for (column = 0; column < columns; column++) {
      real64 element = blaze_numerics_ldexpf64(matrix->elements[((size_t)row * matrix->row_stride) + column], -exponent);

      if (upright) {
        packed[((size_t)column * wide) + row] = element;
      } else {
        packed[((size_t)row * wide) + column] = element;
      }
    }
  }

  /* The left vectors of the taller form end up by rows in 'left', the right ones in 'turned'. */
  if (wide / 2U >= thin) {
    reduced = packed + (thin * wide);
    left    = reduced + (thin * thin);
    turned  = left + (thin * wide);
    values  = turned + (thin * thin);
    spare   = values + thin;
    status  = b_matrixnd_svd_tallf64(packed, count, length, values, reduced, left, turned, spare);
  } else {
    left   = packed;
    turned = packed + (thin * wide);
    values = turned + (thin * thin);
    spare  = values + thin;
    status = b_matrixnd_svd_reducedf64(packed, count, length, values, turned, spare);
  }
  if (status != BMS_SUCCESS) {
    return status;
  }

  for (row = 0; row < count; row++) {
    values[row] = blaze_numerics_ldexpf64(values[row], exponent);
    if (!blaze_numerics_is_finitef64(values[row])) {
      return BMS_NONFINITE;
    }
  }
  for (row = 0; row < count; row++) {
    singular_values[row] = values[row];
  }
  if (upright) {
    for (line = 0; line < thin; line++) {
      for (row = 0; row < rows; row++) {
        left_vectors->elements[((size_t)row * left_vectors->row_stride) + line] = left[(line * wide) + row];
      }
      nexus_memory_bytes_copy(turned + (line * thin), right_transpose->elements + (line * right_transpose->row_stride), thin * NEXUS_SIZEOF(real64));
    }
  } else {
    for (line = 0; line < thin; line++) {
      for (row = 0; row < rows; row++) {
        left_vectors->elements[((size_t)row * left_vectors->row_stride) + line] = turned[(line * thin) + row];
      }
      nexus_memory_bytes_copy(left + (line * wide), right_transpose->elements + (line * right_transpose->row_stride), wide * NEXUS_SIZEOF(real64));
    }
  }
  return BMS_SUCCESS;
}

BMathStatus blaze_matrixnd_pseudoinverse_bidiagonalf64(const BMatrixNdConstf64 *matrix, real64 relative_cutoff, BMatrixNdf64 *out, real64 *workspace,
                                                       size_t workspace_count) {
  BMathStatus  status;
  size_t       input_span;
  size_t       output_span;
  size_t       work_span;
  size_t       needed;
  size_t       svd_workspace_count;
  uint32       count;
  BMatrixNdf64 left_vectors;
  BMatrixNdf64 right_transpose;
  real64      *singular_values;
  real64      *scratch;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && out != NULL && workspace != NULL, "%s", "pseudoinverse storage must not be NULL");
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
  status = blaze_matrixnd_pseudoinverse_bidiagonal_workspace_count_get(matrix->rows, matrix->columns, &needed);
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
      nexus_memory_ranges_overlap(workspace, work_span, out->elements, output_span)) {
    return BMS_OVERLAP;
  }
  count                      = matrix->rows < matrix->columns ? matrix->rows : matrix->columns;
  left_vectors.elements      = workspace;
  left_vectors.rows          = matrix->rows;
  left_vectors.columns       = count;
  left_vectors.row_stride    = count;
  left_vectors.capacity      = (size_t)matrix->rows * count;
  right_transpose.elements   = workspace + left_vectors.capacity;
  right_transpose.rows       = count;
  right_transpose.columns    = matrix->columns;
  right_transpose.row_stride = matrix->columns;
  right_transpose.capacity   = (size_t)count * matrix->columns;
  singular_values            = right_transpose.elements + right_transpose.capacity;
  scratch                    = singular_values + count;
  status                     = blaze_matrixnd_svd_bidiagonal_workspace_count_get(matrix->rows, matrix->columns, &svd_workspace_count);
  if (status != BMS_SUCCESS) {
    return status;
  }
  status = blaze_matrixnd_svd_bidiagonalf64(matrix, &left_vectors, singular_values, count, &right_transpose, scratch, svd_workspace_count);
  if (status != BMS_SUCCESS) {
    return status;
  }
  return b_matrixnd_pseudoinverse_buildf64(left_vectors.elements, right_transpose.elements, singular_values, count, relative_cutoff, scratch, out);
}
