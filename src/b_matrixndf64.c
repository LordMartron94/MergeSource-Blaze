#include <nexus.h>

#include "../blaze.h"
#include "./b_internal.h" /* IWYU pragma: keep */

BMathStatus blaze_matrixndf64_view_make(real64 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity, BMatrixNdf64 *out) {
  size_t span;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix view output must not be NULL");

  if (!blaze_matrixnd_layout_validate(elements, rows, columns, row_stride, capacity, sizeof(real64), &span)) {
    return BMS_INVALID_ARGUMENT;
  }

  out->elements   = elements;
  out->rows       = rows;
  out->columns    = columns;
  out->row_stride = row_stride;
  out->capacity   = capacity;

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndf64_const_view_make(const real64 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity,
                                              BMatrixNdConstf64 *out) {
  size_t span;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix view output must not be NULL");

  if (!blaze_matrixnd_layout_validate(elements, rows, columns, row_stride, capacity, sizeof(real64), &span)) {
    return BMS_INVALID_ARGUMENT;
  }

  out->elements   = elements;
  out->rows       = rows;
  out->columns    = columns;
  out->row_stride = row_stride;
  out->capacity   = capacity;

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndf64_fill(BMatrixNdf64 *out, real64 value) {
  size_t  out_span;
  uint32  row_count;
  uint32  column_count;
  uint32  i;
  uint32  j;
  real64 *out_row;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(real64), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  row_count    = out->rows;
  column_count = out->columns;

  for (i = 0; i < row_count; i++) {
    out_row = &out->elements[(size_t)i * out->row_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = value;
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndf64_identity_set(BMatrixNdf64 *out) {
  size_t  out_span;
  uint32  row_count;
  uint32  column_count;
  uint32  i;
  uint32  j;
  real64 *out_row;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(real64), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (out->rows != out->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  row_count    = out->rows;
  column_count = out->columns;

  for (i = 0; i < row_count; i++) {
    out_row = &out->elements[(size_t)i * out->row_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = i == j ? 1 : 0;
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndf64_add(const BMatrixNdConstf64 *a, const BMatrixNdConstf64 *b, BMatrixNdf64 *out) {
  size_t        a_span;
  size_t        b_span;
  size_t        out_span;
  uint32        row_count;
  uint32        column_count;
  uint32        i;
  uint32        j;
  real64       *out_row;
  const real64 *a_row;
  const real64 *b_row;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && b != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(real64), &a_span) ||
      !blaze_matrixnd_layout_validate(b->elements, b->rows, b->columns, b->row_stride, b->capacity, sizeof(real64), &b_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(real64), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (a->rows != b->rows || a->columns != b->columns || out->rows != a->rows || out->columns != a->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  if ((nexus_memory_ranges_overlap(out->elements, out_span, a->elements, a_span) &&
       !(out->elements == a->elements && out->row_stride == a->row_stride && out->rows == a->rows && out->columns == a->columns)) ||
      (nexus_memory_ranges_overlap(out->elements, out_span, b->elements, b_span) &&
       !(out->elements == b->elements && out->row_stride == b->row_stride && out->rows == b->rows && out->columns == b->columns))) {
    return BMS_OVERLAP;
  }

  row_count    = out->rows;
  column_count = out->columns;

  for (i = 0; i < row_count; i++) {
    out_row = &out->elements[(size_t)i * out->row_stride];
    a_row   = &a->elements[(size_t)i * a->row_stride];
    b_row   = &b->elements[(size_t)i * b->row_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = a_row[j] + b_row[j];
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndf64_subtract(const BMatrixNdConstf64 *a, const BMatrixNdConstf64 *b, BMatrixNdf64 *out) {
  size_t        a_span;
  size_t        b_span;
  size_t        out_span;
  uint32        row_count;
  uint32        column_count;
  uint32        i;
  uint32        j;
  real64       *out_row;
  const real64 *a_row;
  const real64 *b_row;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && b != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(real64), &a_span) ||
      !blaze_matrixnd_layout_validate(b->elements, b->rows, b->columns, b->row_stride, b->capacity, sizeof(real64), &b_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(real64), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (a->rows != b->rows || a->columns != b->columns || out->rows != a->rows || out->columns != a->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  if ((nexus_memory_ranges_overlap(out->elements, out_span, a->elements, a_span) &&
       !(out->elements == a->elements && out->row_stride == a->row_stride && out->rows == a->rows && out->columns == a->columns)) ||
      (nexus_memory_ranges_overlap(out->elements, out_span, b->elements, b_span) &&
       !(out->elements == b->elements && out->row_stride == b->row_stride && out->rows == b->rows && out->columns == b->columns))) {
    return BMS_OVERLAP;
  }

  row_count    = out->rows;
  column_count = out->columns;

  for (i = 0; i < row_count; i++) {
    out_row = &out->elements[(size_t)i * out->row_stride];
    a_row   = &a->elements[(size_t)i * a->row_stride];
    b_row   = &b->elements[(size_t)i * b->row_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = a_row[j] - b_row[j];
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndf64_multiply_scalar(const BMatrixNdConstf64 *a, real64 scalar, BMatrixNdf64 *out) {
  size_t        a_span;
  size_t        out_span;
  uint32        row_count;
  uint32        column_count;
  uint32        i;
  uint32        j;
  real64       *out_row;
  const real64 *a_row;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(real64), &a_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(real64), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (out->rows != a->rows || out->columns != a->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  if ((nexus_memory_ranges_overlap(out->elements, out_span, a->elements, a_span) &&
       !(out->elements == a->elements && out->row_stride == a->row_stride && out->rows == a->rows && out->columns == a->columns))) {
    return BMS_OVERLAP;
  }

  row_count    = out->rows;
  column_count = out->columns;

  for (i = 0; i < row_count; i++) {
    out_row = &out->elements[(size_t)i * out->row_stride];
    a_row   = &a->elements[(size_t)i * a->row_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = a_row[j] * scalar;
    }
  }

  return BMS_SUCCESS;
}

/* The shape, layout and overlap rules both products share. */
static BMathStatus b_matrices_product_validatef64(const BMatrixNdConstf64 *a, const BMatrixNdConstf64 *b, const BMatrixNdf64 *out) {
  size_t a_span;
  size_t b_span;
  size_t out_span;

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(real64), &a_span) ||
      !blaze_matrixnd_layout_validate(b->elements, b->rows, b->columns, b->row_stride, b->capacity, sizeof(real64), &b_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(real64), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (a->columns != b->rows || out->rows != a->rows || out->columns != b->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  if (nexus_memory_ranges_overlap(out->elements, out_span, a->elements, a_span) ||
      nexus_memory_ranges_overlap(out->elements, out_span, b->elements, b_span)) {
    return BMS_OVERLAP;
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndf64_multiply(const BMatrixNdConstf64 *a, const BMatrixNdConstf64 *b, BMatrixNdf64 *out) {
  BMathStatus status;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && b != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  status = b_matrices_product_validatef64(a, b, out);

  if (status != BMS_SUCCESS) {
    return status;
  }

#if BLAZE_BACKEND_OPENBLAS
  if (b_backend_openblas_multiplyf64(a->elements, a->row_stride, b->elements, b->row_stride, out->elements, out->row_stride, out->rows, a->columns,
                                     out->columns)) {
    return BMS_SUCCESS;
  }
#endif

  /* The kernel adds each element's products in the order of the inner index, on one thread. */
  blaze_kernel_matrix_multiplyf64(a->elements, a->row_stride, b->elements, b->row_stride, out->elements, out->row_stride, out->rows, a->columns,
                                  out->columns, NULL);

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndf64_multiply_fused(const BMatrixNdConstf64 *a, const BMatrixNdConstf64 *b, BMatrixNdf64 *out) {
  BMathStatus status;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && b != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  status = b_matrices_product_validatef64(a, b, out);

  if (status != BMS_SUCCESS) {
    return status;
  }

#if BLAZE_BACKEND_OPENBLAS
  if (b_backend_openblas_multiplyf64(a->elements, a->row_stride, b->elements, b->row_stride, out->elements, out->row_stride, out->rows, a->columns,
                                     out->columns)) {
    return BMS_SUCCESS;
  }
#endif

  /* The same order of the inner index as the unfused product, one rounding per term instead of two. */
  blaze_kernel_matrix_multiply_fusedf64(a->elements, a->row_stride, b->elements, b->row_stride, out->elements, out->row_stride, out->rows, a->columns,
                                        out->columns, NULL);

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndf64_transpose(const BMatrixNdConstf64 *a, BMatrixNdf64 *out) {
  size_t        a_span;
  size_t        out_span;
  uint32        row_count;
  uint32        column_count;
  size_t        a_stride;
  size_t        out_stride;
  const real64 *a_elements;
  real64       *out_elements;
  uint32        i;
  uint32        j;
  real64        temporary;
  uint32        row_block;
  uint32        column_block;
  uint32        row_end;
  uint32        column_end;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(real64), &a_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(real64), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (out->rows != a->columns || out->columns != a->rows) {
    return BMS_SHAPE_MISMATCH;
  }

  row_count    = a->rows;
  column_count = a->columns;
  a_stride     = a->row_stride;
  out_stride   = out->row_stride;
  a_elements   = a->elements;
  out_elements = out->elements;

  if (nexus_memory_ranges_overlap(out_elements, out_span, a_elements, a_span)) {
    if (!(out_elements == a_elements && out_stride == a_stride && column_count == row_count && row_count == column_count) ||
        row_count != column_count) {
      return BMS_OVERLAP;
    }

    for (i = 0; i < column_count; i++) {
      for (j = i + 1U; j < row_count; j++) {
        temporary                                  = out_elements[((size_t)i * out_stride) + j];
        out_elements[((size_t)i * out_stride) + j] = out_elements[((size_t)j * out_stride) + i];
        out_elements[((size_t)j * out_stride) + i] = temporary;
      }
    }

    return BMS_SUCCESS;
  }

  row_block = 0;

  while (row_block < row_count) {
    row_end      = row_block + (row_count - row_block < 32U ? row_count - row_block : 32U);
    column_block = 0;

    while (column_block < column_count) {
      column_end = column_block + (column_count - column_block < 32U ? column_count - column_block : 32U);

      for (i = row_block; i < row_end; i++) {
        for (j = column_block; j < column_end; j++) {
          out_elements[((size_t)j * out_stride) + i] = a_elements[((size_t)i * a_stride) + j];
        }
      }

      column_block = column_end;
    }

    row_block = row_end;
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndf64_trace_get(const BMatrixNdConstf64 *a, real64 *out) {
  size_t a_span;
  uint32 i;
  real64 value;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(real64), &a_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  value = 0;

  for (i = 0; i < a->rows && i < a->columns; i++) {
    value += a->elements[((size_t)i * a->row_stride) + i];
  }

  *out = value;

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndf64_workspace_count_get(uint32 dimension, uint32 right_columns, size_t *out_count) {
  size_t maximum_count;
  size_t square;
  size_t right_count;

  NEXUS_PROGRAM_PRECONDITION(out_count != NULL, "Workspace count output must not be NULL");

  maximum_count = (size_t)-1 / sizeof(real64);

  if (dimension == 0 || (size_t)dimension > maximum_count / dimension || (size_t)right_columns > maximum_count / dimension) {
    return BMS_INVALID_ARGUMENT;
  }

  square      = (size_t)dimension * dimension;
  right_count = (size_t)dimension * right_columns;

  if (square > maximum_count - right_count) {
    return BMS_INVALID_ARGUMENT;
  }

  *out_count = square + right_count;

  return BMS_SUCCESS;
}

/*
Summary: eliminate packed finite matrices and right-hand sides with partial pivoting.
*/
static BMathStatus b_matrices_reduce_ndf64(real64 *a, real64 *right, uint32 dimension, uint32 right_columns, boolean *out_odd) {
  real64 pivot_magnitude;
  real64 magnitude;
  real64 pivot_value;
  real64 factor;
  real64 temporary;
  uint32 column;
  uint32 row;
  uint32 k;
  uint32 pivot;

  *out_odd = FALSE;

  for (column = 0; column < dimension; column++) {
    pivot           = column;
    pivot_magnitude = blaze_numerics_fabsf64(a[((size_t)column * dimension) + column]);

    for (row = column + 1U; row < dimension; row++) {
      magnitude = blaze_numerics_fabsf64(a[((size_t)row * dimension) + column]);

      if (magnitude > pivot_magnitude) {
        pivot           = row;
        pivot_magnitude = magnitude;
      }
    }

    if (pivot_magnitude == 0) {
      return BMS_SINGULAR;
    }

    if (pivot != column) {
      *out_odd = *out_odd ? FALSE : TRUE;

      for (k = column; k < dimension; k++) {
        temporary                           = a[((size_t)column * dimension) + k];
        a[((size_t)column * dimension) + k] = a[((size_t)pivot * dimension) + k];
        a[((size_t)pivot * dimension) + k]  = temporary;
      }

      for (k = 0; k < right_columns; k++) {
        temporary                                   = right[((size_t)column * right_columns) + k];
        right[((size_t)column * right_columns) + k] = right[((size_t)pivot * right_columns) + k];
        right[((size_t)pivot * right_columns) + k]  = temporary;
      }
    }

    pivot_value = a[((size_t)column * dimension) + column];

    for (row = column + 1U; row < dimension; row++) {
      factor = a[((size_t)row * dimension) + column] / pivot_value;

      for (k = column + 1U; k < dimension; k++) {
        a[((size_t)row * dimension) + k] -= factor * a[((size_t)column * dimension) + k];

        if (!(a[((size_t)row * dimension) + k] >= -REAL64_MAX_VAL && a[((size_t)row * dimension) + k] <= REAL64_MAX_VAL)) {
          return BMS_NONFINITE;
        }
      }

      for (k = 0; k < right_columns; k++) {
        right[((size_t)row * right_columns) + k] -= factor * right[((size_t)column * right_columns) + k];

        if (!(right[((size_t)row * right_columns) + k] >= -REAL64_MAX_VAL && right[((size_t)row * right_columns) + k] <= REAL64_MAX_VAL)) {
          return BMS_NONFINITE;
        }
      }
    }
  }

  for (row = dimension; row > 0; row--) {
    for (k = 0; k < right_columns; k++) {
      temporary = right[((size_t)(row - 1U) * right_columns) + k];

      for (column = row; column < dimension; column++) {
        temporary -= a[((size_t)(row - 1U) * dimension) + column] * right[((size_t)column * right_columns) + k];
      }

      right[((size_t)(row - 1U) * right_columns) + k] = temporary / a[((size_t)(row - 1U) * dimension) + (row - 1U)];

      if (!(right[((size_t)(row - 1U) * right_columns) + k] >= -REAL64_MAX_VAL &&
            right[((size_t)(row - 1U) * right_columns) + k] <= REAL64_MAX_VAL)) {
        return BMS_NONFINITE;
      }
    }
  }

  return BMS_SUCCESS;
}

/*
Summary: perform one checked, transactional solve, using an identity RHS for inversion.
*/
static BMathStatus b_matrices_solve_ndf64(const BMatrixNdConstf64 *matrix, const BMatrixNdConstf64 *right, BMatrixNdf64 *out, real64 *workspace,
                                          size_t workspace_count) {
  BMathStatus status;
  size_t      matrix_span;
  size_t      right_span;
  size_t      out_span;
  size_t      required_count;
  size_t      square;
  real64     *right_work;
  uint32      dimension;
  uint32      right_columns;
  uint32      i;
  uint32      j;
  boolean     odd;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && out != NULL && workspace != NULL, "Matrix solve descriptors/workspace must not be NULL");

  if (!blaze_matrixnd_layout_validate(matrix->elements, matrix->rows, matrix->columns, matrix->row_stride, matrix->capacity, sizeof(real64),
                                      &matrix_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(real64), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  dimension     = matrix->rows;
  right_columns = right != NULL ? right->columns : dimension;

  if (matrix->columns != dimension || out->rows != dimension || out->columns != right_columns) {
    return BMS_SHAPE_MISMATCH;
  }

  right_span = 0;

  if (right != NULL) {
    if (!blaze_matrixnd_layout_validate(right->elements, right->rows, right->columns, right->row_stride, right->capacity, sizeof(real64),
                                        &right_span)) {
      return BMS_INVALID_ARGUMENT;
    }

    if (right->rows != dimension) {
      return BMS_SHAPE_MISMATCH;
    }
  }

  status = blaze_matrixndf64_workspace_count_get(dimension, right_columns, &required_count);

  if (status != BMS_SUCCESS) {
    return status;
  }

  if (workspace_count < required_count) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  if (workspace_count > (size_t)-1 / sizeof(real64) || required_count * sizeof(real64) > (size_t)-1 - (size_t)workspace) {
    return BMS_INVALID_ARGUMENT;
  }

  if (nexus_memory_ranges_overlap(workspace, required_count * sizeof(real64), matrix->elements, matrix_span) ||
      nexus_memory_ranges_overlap(workspace, required_count * sizeof(real64), out->elements, out_span) ||
      (right != NULL && nexus_memory_ranges_overlap(workspace, required_count * sizeof(real64), right->elements, right_span))) {
    return BMS_OVERLAP;
  }

  square     = (size_t)dimension * dimension;
  right_work = &workspace[square];

  for (i = 0; i < dimension; i++) {
    for (j = 0; j < dimension; j++) {
      workspace[((size_t)i * dimension) + j] = matrix->elements[((size_t)i * matrix->row_stride) + j];

      if (!(workspace[((size_t)i * dimension) + j] >= -REAL64_MAX_VAL && workspace[((size_t)i * dimension) + j] <= REAL64_MAX_VAL)) {
        return BMS_NONFINITE;
      }
    }

    for (j = 0; j < right_columns; j++) {
      if (right != NULL) {
        right_work[((size_t)i * right_columns) + j] = right->elements[((size_t)i * right->row_stride) + j];
      } else {
        right_work[((size_t)i * right_columns) + j] = i == j ? 1.0F : 0.0F;
      }

      if (!(right_work[((size_t)i * right_columns) + j] >= -REAL64_MAX_VAL && right_work[((size_t)i * right_columns) + j] <= REAL64_MAX_VAL)) {
        return BMS_NONFINITE;
      }
    }
  }

  status = b_matrices_reduce_ndf64(workspace, right_work, dimension, right_columns, &odd);

  if (status != BMS_SUCCESS) {
    return status;
  }

  for (i = 0; i < dimension; i++) {
    for (j = 0; j < right_columns; j++) {
      out->elements[((size_t)i * out->row_stride) + j] = right_work[((size_t)i * right_columns) + j];
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndf64_solve(const BMatrixNdConstf64 *matrix, const BMatrixNdConstf64 *right, BMatrixNdf64 *out, real64 *workspace,
                                    size_t workspace_count) {
  NEXUS_PROGRAM_PRECONDITION(right != NULL, "Matrix solve RHS must not be NULL");

  return b_matrices_solve_ndf64(matrix, right, out, workspace, workspace_count);
}

BMathStatus blaze_matrixndf64_invert(const BMatrixNdConstf64 *matrix, BMatrixNdf64 *out, real64 *workspace, size_t workspace_count) {
  return b_matrices_solve_ndf64(matrix, NULL, out, workspace, workspace_count);
}

BMathStatus blaze_matrixndf64_determinant_get(const BMatrixNdConstf64 *matrix, real64 *out, real64 *workspace, size_t workspace_count) {
  BMathStatus status;
  size_t      matrix_span;
  size_t      required_count;
  uint32      dimension;
  uint32      i;
  uint32      j;
  boolean     odd;
  real64      mantissa;
  real64      fraction;
  real64      value;
  int32       pivot_exponent;
  int32       normalization_exponent;
  int64       exponent_sum;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && out != NULL && workspace != NULL, "Determinant descriptors/output/workspace must not be NULL");

  if (!blaze_matrixnd_layout_validate(matrix->elements, matrix->rows, matrix->columns, matrix->row_stride, matrix->capacity, sizeof(real64),
                                      &matrix_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  dimension = matrix->rows;

  if (matrix->columns != dimension) {
    return BMS_SHAPE_MISMATCH;
  }

  status = blaze_matrixndf64_workspace_count_get(dimension, 0U, &required_count);

  if (status != BMS_SUCCESS) {
    return status;
  }

  if (workspace_count < required_count) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  if (workspace_count > (size_t)-1 / sizeof(real64) || required_count * sizeof(real64) > (size_t)-1 - (size_t)workspace) {
    return BMS_INVALID_ARGUMENT;
  }

  if (nexus_memory_ranges_overlap(workspace, required_count * sizeof(real64), matrix->elements, matrix_span) ||
      nexus_memory_ranges_overlap(workspace, required_count * sizeof(real64), out, sizeof(real64))) {
    return BMS_OVERLAP;
  }

  for (i = 0; i < dimension; i++) {
    for (j = 0; j < dimension; j++) {
      value = matrix->elements[((size_t)i * matrix->row_stride) + j];

      if (!(value >= -REAL64_MAX_VAL && value <= REAL64_MAX_VAL)) {
        return BMS_NONFINITE;
      }

      workspace[((size_t)i * dimension) + j] = value;
    }
  }

  status = b_matrices_reduce_ndf64(workspace, NULL, dimension, 0U, &odd);

  if (status == BMS_SINGULAR) {
    *out = 0;

    return BMS_SUCCESS;
  }

  if (status != BMS_SUCCESS) {
    return status;
  }

  mantissa     = odd ? -1 : 1;
  exponent_sum = 0;

  for (i = 0; i < dimension; i++) {
    fraction = blaze_numerics_frexpf64(workspace[((size_t)i * dimension) + i], &pivot_exponent);
    mantissa = blaze_numerics_frexpf64(mantissa * fraction, &normalization_exponent);
    exponent_sum += (int64)pivot_exponent + (int64)normalization_exponent;
  }

  if (exponent_sum > INT32_MAX_VAL) {
    return BMS_NONFINITE;
  }

  value = exponent_sum < INT32_MIN_VAL ? mantissa * 0 : blaze_numerics_ldexpf64(mantissa, (int32)exponent_sum);

  if (!(value >= -REAL64_MAX_VAL && value <= REAL64_MAX_VAL)) {
    return BMS_NONFINITE;
  }

  *out = value;

  return BMS_SUCCESS;
}
