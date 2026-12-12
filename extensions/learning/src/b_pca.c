#include <nexus.h>
#include <blaze.h>

#include "../blaze_learning.h"

/* Columns whose normalized correlation is below this count as orthogonal. */
#define B_PCA_TOLERANCE 1.0e-15
#define B_PCA_SWEEPS    60U

BMathStatus blaze_pca_workspace_count_get(uint32 rows, uint32 columns, size_t *out_count) {
  size_t      decomposition;
  size_t      kept = rows < columns ? rows : columns;
  BMathStatus status;

  NEXUS_PROGRAM_PRECONDITION(out_count != NULL, "%s", "count output must not be NULL");

  if (rows == 0 || columns == 0) {
    return BMS_INVALID_ARGUMENT;
  }

  status = blaze_matrixnd_svd_workspace_count_get(rows, columns, &decomposition);

  if (status != BMS_SUCCESS) {
    return status;
  }

  /* The centred data, the three factors, and the decomposition's own scratch. */
  *out_count = ((size_t)rows * columns) + ((size_t)rows * kept) + kept + (kept * columns) + decomposition;

  return BMS_SUCCESS;
}

BMathStatus blaze_pca_fit(const BMatrixNdConstf64 *observations, real64 *out_mean, BMatrixNdf64 *out_components, real64 *out_variance,
                          real64 *workspace, size_t workspace_count) {
  BMatrixSpectralResult result;
  BMatrixNdConstf64     centred;
  BMatrixNdf64          left;
  BMatrixNdf64          right;
  size_t                span;
  size_t                required;
  uint32                rows;
  uint32                columns;
  uint32                kept;
  real64               *data;
  real64               *left_values;
  real64               *singular;
  real64               *right_values;
  real64               *scratch;
  BMathStatus           status;
  uint32                row;
  uint32                column;

  NEXUS_PROGRAM_PRECONDITION(observations != NULL && out_mean != NULL && out_components != NULL && out_variance != NULL && workspace != NULL, "%s",
                             "component fit arguments must not be NULL");

  rows    = observations->rows;
  columns = observations->columns;

  if (rows < 2U || !blaze_matrixnd_layout_validate(observations->elements, rows, columns, observations->row_stride, observations->capacity,
                                                   NEXUS_SIZEOF(real64), &span)) {
    return BMS_INVALID_ARGUMENT;
  }

  kept = rows < columns ? rows : columns;

  if (out_components->columns != columns || out_components->rows == 0 || out_components->rows > kept) {
    return BMS_SHAPE_MISMATCH;
  }

  if (!blaze_matrixnd_layout_validate(out_components->elements, out_components->rows, columns, out_components->row_stride, out_components->capacity,
                                      NEXUS_SIZEOF(real64), &span)) {
    return BMS_INVALID_ARGUMENT;
  }

  status = blaze_pca_workspace_count_get(rows, columns, &required);

  if (status != BMS_SUCCESS) {
    return status;
  }

  if (workspace_count < required) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  data         = workspace;
  left_values  = data + ((size_t)rows * columns);
  singular     = left_values + ((size_t)rows * kept);
  right_values = singular + kept;
  scratch      = right_values + ((size_t)kept * columns);

  nexus_memory_bytes_clear(out_mean, columns * NEXUS_SIZEOF(real64));

  for (row = 0; row < rows; row++) {
    blaze_kernel_add_scaledf64(1, observations->elements + ((size_t)row * observations->row_stride), out_mean, columns);
  }

  for (column = 0; column < columns; column++) {
    out_mean[column] /= (real64)rows;

    if (!blaze_numerics_is_finitef64(out_mean[column])) {
      return BMS_NONFINITE;
    }
  }

  for (row = 0; row < rows; row++) {
    const real64 *source = observations->elements + ((size_t)row * observations->row_stride);

    for (column = 0; column < columns; column++) {
      data[((size_t)row * columns) + column] = source[column] - out_mean[column];
    }
  }

  status = blaze_matrixndf64_const_view_make(data, rows, columns, columns, (size_t)rows * columns, &centred);

  if (status == BMS_SUCCESS) {
    status = blaze_matrixndf64_view_make(left_values, rows, kept, kept, (size_t)rows * kept, &left);
  }

  if (status == BMS_SUCCESS) {
    status = blaze_matrixndf64_view_make(right_values, kept, columns, columns, (size_t)kept * columns, &right);
  }

  if (status == BMS_SUCCESS) {
    status = blaze_matrixnd_svdf64(&centred, B_PCA_TOLERANCE, B_PCA_SWEEPS, &left, singular, kept, &right, scratch,
                                   workspace_count - (size_t)(scratch - workspace), &result);
  }

  if (status != BMS_SUCCESS) {
    return status;
  }

  for (row = 0; row < out_components->rows; row++) {
    const real64 *direction = right_values + ((size_t)row * columns);
    real64       *component = out_components->elements + ((size_t)row * out_components->row_stride);
    uint32        largest   = 0;
    real64        sign;

    for (column = 1; column < columns; column++) {
      if (blaze_numerics_fabsf64(direction[column]) > blaze_numerics_fabsf64(direction[largest])) {
        largest = column;
      }
    }

    sign = direction[largest] < 0 ? -1 : 1;

    for (column = 0; column < columns; column++) {
      component[column] = sign * direction[column];
    }

    out_variance[row] = singular[row] * singular[row] / (real64)(rows - 1U);
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_pca_transform(const BMatrixNdConstf64 *observations, const real64 *mean, const BMatrixNdConstf64 *components, BMatrixNdf64 *out,
                                real64 *workspace) {
  size_t span;
  uint32 row;
  uint32 column;

  NEXUS_PROGRAM_PRECONDITION(observations != NULL && mean != NULL && components != NULL && out != NULL && workspace != NULL, "%s",
                             "component transform arguments must not be NULL");

  if (!blaze_matrixnd_layout_validate(observations->elements, observations->rows, observations->columns, observations->row_stride,
                                      observations->capacity, NEXUS_SIZEOF(real64), &span) ||
      !blaze_matrixnd_layout_validate(components->elements, components->rows, components->columns, components->row_stride, components->capacity,
                                      NEXUS_SIZEOF(real64), &span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, NEXUS_SIZEOF(real64), &span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (components->columns != observations->columns || out->rows != observations->rows || out->columns != components->rows) {
    return BMS_SHAPE_MISMATCH;
  }

  for (row = 0; row < observations->rows; row++) {
    const real64 *source = observations->elements + ((size_t)row * observations->row_stride);

    for (column = 0; column < observations->columns; column++) {
      workspace[column] = source[column] - mean[column];
    }

    blaze_kernel_matrix_vectorf64(components->elements, components->row_stride, workspace, out->elements + ((size_t)row * out->row_stride),
                                  components->rows, components->columns);
  }

  return BMS_SUCCESS;
}
