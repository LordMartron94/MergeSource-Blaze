#include <nexus.h>

#include "../blaze.h"

BMathStatus blaze_sparse_csr_solve_workspace_count_get(uint32 dimension, BIterativeMethod method, size_t *out_count) {
  size_t multiplier;
  NEXUS_PROGRAM_PRECONDITION(out_count != NULL, "%s", "workspace count output must not be NULL");
  if (dimension == 0 || (method != BIM_CONJUGATE_GRADIENT && method != BIM_BICGSTAB)) {
    return BMS_INVALID_ARGUMENT;
  }
  multiplier = method == BIM_CONJUGATE_GRADIENT ? 4U : 7U;
  if ((size_t)dimension > (size_t)-1 / multiplier) {
    return BMS_INVALID_ARGUMENT;
  }
  *out_count = (size_t)dimension * multiplier;
  return BMS_SUCCESS;
}

static int32 b_sparse_index_compare(const void *left, const void *right, void *context) {
  uint32 first;
  uint32 second;
  (void)context;
  first  = *(const uint32 *)left;
  second = *(const uint32 *)right;
  if (first < second) {
    return -1;
  }
  return first > second ? 1 : 0;
}

static BMathStatus b_sparse_csr_validatef32(const BSparseCsrConstf32 *matrix, size_t *value_span, size_t *index_span, size_t *offset_span) {
  size_t entry;
  uint32 row;
  uint32 previous;
  if (matrix->rows == 0 || matrix->columns == 0 || ((uint64)matrix->rows + 1U) > (uint64)((size_t)-1) ||
      matrix->row_offset_capacity < (size_t)matrix->rows + 1U || matrix->entry_capacity < matrix->entries ||
      !nexus_memory_span_validate(matrix->row_offsets, (size_t)matrix->rows + 1U, NEXUS_SIZEOF(size_t), offset_span) ||
      !nexus_memory_span_validate(matrix->column_indices, matrix->entries, NEXUS_SIZEOF(uint32), index_span) ||
      !nexus_memory_span_validate(matrix->elements, matrix->entries, NEXUS_SIZEOF(real32), value_span)) {
    return BMS_INVALID_ARGUMENT;
  }
  if (matrix->row_offsets[0] != 0 || matrix->row_offsets[matrix->rows] != matrix->entries) {
    return BMS_INVALID_ARGUMENT;
  }
  for (row = 0; row < matrix->rows; row++) {
    if (matrix->row_offsets[row] > matrix->row_offsets[row + 1U] || matrix->row_offsets[row + 1U] > matrix->entries) {
      return BMS_INVALID_ARGUMENT;
    }
    previous = 0;
    for (entry = matrix->row_offsets[row]; entry < matrix->row_offsets[row + 1U]; entry++) {
      if (matrix->column_indices[entry] >= matrix->columns || (entry > matrix->row_offsets[row] && matrix->column_indices[entry] <= previous)) {
        return BMS_INVALID_ARGUMENT;
      }
      if (!blaze_numerics_is_finitef32(matrix->elements[entry])) {
        return BMS_NONFINITE;
      }
      previous = matrix->column_indices[entry];
    }
  }
  return BMS_SUCCESS;
}

BMathStatus blaze_sparse_csr_validatef32(const BSparseCsrConstf32 *matrix) {
  size_t value_span;
  size_t index_span;
  size_t offset_span;
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "%s", "CSR descriptor must not be NULL");
  return b_sparse_csr_validatef32(matrix, &value_span, &index_span, &offset_span);
}

/* Internal matvec: storage, structure and finiteness already validated. */
static BMathStatus b_sparse_matvecf32(const BSparseCsrConstf32 *matrix, const real32 *right, real32 *out) {
  uint32 row;
  size_t entry;
  real32 sum;
  for (row = 0; row < matrix->rows; row++) {
    sum = 0;
    for (entry = matrix->row_offsets[row]; entry < matrix->row_offsets[row + 1U]; entry++) {
      sum = blaze_numerics_fmaf32(matrix->elements[entry], right[matrix->column_indices[entry]], sum);
    }
    if (!blaze_numerics_is_finitef32(sum)) {
      return BMS_NONFINITE;
    }
    out[row] = sum;
  }
  return BMS_SUCCESS;
}

BMathStatus blaze_sparse_csr_multiplyf32(const BSparseCsrConstf32 *matrix, boolean transpose, const BMatrixNdConstf32 *right, BMatrixNdf32 *out) {
  BMathStatus status;
  size_t      value_span;
  size_t      index_span;
  size_t      offset_span;
  size_t      right_span;
  size_t      out_span;
  size_t      entry;
  uint32      row;
  uint32      column;
  uint32      target;
  real32      sum;
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && right != NULL && out != NULL, "%s", "sparse multiply descriptors must not be NULL");
  status = b_sparse_csr_validatef32(matrix, &value_span, &index_span, &offset_span);
  if (status != BMS_SUCCESS) {
    return status;
  }
  if (right->rows != (transpose ? matrix->rows : matrix->columns) || out->rows != (transpose ? matrix->columns : matrix->rows) ||
      right->columns != out->columns) {
    return BMS_SHAPE_MISMATCH;
  }
  if (!blaze_matrixnd_layout_validate(right->elements, right->rows, right->columns, right->row_stride, right->capacity, NEXUS_SIZEOF(real32),
                                      &right_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, NEXUS_SIZEOF(real32), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }
  if (nexus_memory_ranges_overlap(out->elements, out_span, right->elements, right_span) ||
      nexus_memory_ranges_overlap(out->elements, out_span, matrix->elements, value_span) ||
      nexus_memory_ranges_overlap(out->elements, out_span, matrix->column_indices, index_span) ||
      nexus_memory_ranges_overlap(out->elements, out_span, matrix->row_offsets, offset_span)) {
    return BMS_OVERLAP;
  }
  for (row = 0; row < right->rows; row++) {
    for (column = 0; column < right->columns; column++) {
      if (!blaze_numerics_is_finitef32(right->elements[((size_t)row * right->row_stride) + column])) {
        return BMS_NONFINITE;
      }
    }
  }
  if (transpose) {
    for (row = 0; row < out->rows; row++) {
      for (column = 0; column < out->columns; column++) {
        out->elements[((size_t)row * out->row_stride) + column] = 0;
      }
    }
    for (row = 0; row < matrix->rows; row++) {
      for (entry = matrix->row_offsets[row]; entry < matrix->row_offsets[row + 1U]; entry++) {
        target = matrix->column_indices[entry];
        for (column = 0; column < right->columns; column++) {
          sum = blaze_numerics_fmaf32(matrix->elements[entry], right->elements[((size_t)row * right->row_stride) + column],
                                      out->elements[((size_t)target * out->row_stride) + column]);
          if (!blaze_numerics_is_finitef32(sum)) {
            return BMS_NONFINITE;
          }
          out->elements[((size_t)target * out->row_stride) + column] = sum;
        }
      }
    }
  } else {
    for (row = 0; row < matrix->rows; row++) {
      for (column = 0; column < right->columns; column++) {
        sum = 0;
        for (entry = matrix->row_offsets[row]; entry < matrix->row_offsets[row + 1U]; entry++) {
          sum = blaze_numerics_fmaf32(matrix->elements[entry], right->elements[((size_t)matrix->column_indices[entry] * right->row_stride) + column],
                                      sum);
        }
        if (!blaze_numerics_is_finitef32(sum)) {
          return BMS_NONFINITE;
        }
        out->elements[((size_t)row * out->row_stride) + column] = sum;
      }
    }
  }
  return BMS_SUCCESS;
}

static real32 b_sparse_normf32(const real32 *values, uint32 count) {
  uint32 index;
  real32 norm;
  norm = 0;
  for (index = 0; index < count; index++) {
    norm = blaze_numerics_hypotf32(norm, values[index]);
  }
  return norm;
}

static real32 b_sparse_dotf32(const real32 *left, const real32 *right, uint32 count) {
  uint32 index;
  real32 sum;
  real32 correction;
  real32 term;
  real32 next;
  sum        = 0;
  correction = 0;
  for (index = 0; index < count; index++) {
    term       = (left[index] * right[index]) - correction;
    next       = sum + term;
    correction = (next - sum) - term;
    sum        = next;
  }
  return sum;
}

/* Recompute the true residual; no recursive residual can establish success. */
static BMathStatus b_sparse_residualf32(const BSparseCsrConstf32 *matrix, const real32 *right, const real32 *solution, real32 *residual,
                                        real32 *out_norm) {
  BMathStatus status;
  uint32      index;
  status = b_sparse_matvecf32(matrix, solution, residual);
  if (status != BMS_SUCCESS) {
    return status;
  }
  for (index = 0; index < matrix->rows; index++) {
    residual[index] = right[index] - residual[index];
    if (!blaze_numerics_is_finitef32(residual[index])) {
      return BMS_NONFINITE;
    }
  }
  *out_norm = b_sparse_normf32(residual, matrix->rows);
  return blaze_numerics_is_finitef32(*out_norm) ? BMS_SUCCESS : BMS_NONFINITE;
}

BMathStatus blaze_sparse_csr_solvef32(const BSparseCsrConstf32 *matrix, BIterativeMethod method, const real32 *right, size_t right_capacity,
                                      real32 relative_tolerance, real32 absolute_tolerance, uint32 maximum_iterations, real32 *solution,
                                      size_t solution_capacity, real32 *workspace, size_t workspace_count, BLinearIterationResult *result) {
  BMathStatus status;
  size_t      value_span;
  size_t      index_span;
  size_t      offset_span;
  size_t      vector_span;
  size_t      work_span;
  size_t      needed;
  uint32      dimension;
  uint32      index;
  uint32      iteration;
  real32     *residual;
  real32     *direction;
  real32     *product;
  real32     *shadow;
  real32     *intermediate;
  real32     *second_product;
  real32     *candidate;
  real32      right_norm;
  real32      residual_norm;
  real32      threshold;
  real32      rho;
  real32      previous_rho;
  real32      denominator;
  real32      alpha;
  real32      beta;
  real32      omega;
  real32      next_rho;
  real32      value;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && right != NULL && solution != NULL && workspace != NULL && result != NULL, "%s",
                             "iterative solve storage must not be NULL");
  status = b_sparse_csr_validatef32(matrix, &value_span, &index_span, &offset_span);
  if (status != BMS_SUCCESS) {
    return status;
  }
  if (matrix->rows != matrix->columns) {
    return BMS_SHAPE_MISMATCH;
  }
  if (!blaze_numerics_is_finitef32(relative_tolerance) || relative_tolerance < 0 || relative_tolerance >= 1 ||
      !blaze_numerics_is_finitef32(absolute_tolerance) || absolute_tolerance < 0 || (relative_tolerance == 0 && absolute_tolerance == 0)) {
    return BMS_INVALID_ARGUMENT;
  }
  dimension = matrix->rows;
  status    = blaze_sparse_csr_solve_workspace_count_get(dimension, method, &needed);
  if (status != BMS_SUCCESS) {
    return status;
  }
  if (right_capacity < dimension || solution_capacity < dimension || workspace_count < needed) {
    return BMS_WORKSPACE_TOO_SMALL;
  }
  if (!nexus_memory_span_validate(right, dimension, NEXUS_SIZEOF(real32), &vector_span) ||
      !nexus_memory_span_validate(solution, dimension, NEXUS_SIZEOF(real32), &vector_span) ||
      !nexus_memory_span_validate(workspace, needed, NEXUS_SIZEOF(real32), &work_span)) {
    return BMS_INVALID_ARGUMENT;
  }
  if (nexus_memory_ranges_overlap(solution, vector_span, right, vector_span) ||
      nexus_memory_ranges_overlap(solution, vector_span, matrix->elements, value_span) ||
      nexus_memory_ranges_overlap(solution, vector_span, matrix->column_indices, index_span) ||
      nexus_memory_ranges_overlap(solution, vector_span, matrix->row_offsets, offset_span) ||
      nexus_memory_ranges_overlap(workspace, work_span, matrix->elements, value_span) ||
      nexus_memory_ranges_overlap(workspace, work_span, matrix->column_indices, index_span) ||
      nexus_memory_ranges_overlap(workspace, work_span, matrix->row_offsets, offset_span) ||
      nexus_memory_ranges_overlap(workspace, work_span, right, vector_span) ||
      nexus_memory_ranges_overlap(workspace, work_span, solution, vector_span) ||
      nexus_memory_ranges_overlap(result, NEXUS_SIZEOF(*result), right, vector_span) ||
      nexus_memory_ranges_overlap(result, NEXUS_SIZEOF(*result), solution, vector_span) ||
      nexus_memory_ranges_overlap(result, NEXUS_SIZEOF(*result), workspace, work_span) ||
      nexus_memory_ranges_overlap(result, NEXUS_SIZEOF(*result), matrix->elements, value_span) ||
      nexus_memory_ranges_overlap(result, NEXUS_SIZEOF(*result), matrix->column_indices, index_span) ||
      nexus_memory_ranges_overlap(result, NEXUS_SIZEOF(*result), matrix->row_offsets, offset_span)) {
    return BMS_OVERLAP;
  }
  for (index = 0; index < dimension; index++) {
    if (!blaze_numerics_is_finitef32(right[index]) || !blaze_numerics_is_finitef32(solution[index])) {
      return BMS_NONFINITE;
    }
  }
  residual       = workspace;
  direction      = residual + dimension;
  product        = direction + dimension;
  candidate      = product + dimension;
  shadow         = NULL;
  intermediate   = NULL;
  second_product = NULL;
  if (method == BIM_BICGSTAB) {
    shadow         = candidate + dimension;
    intermediate   = shadow + dimension;
    second_product = intermediate + dimension;
  }
  right_norm = b_sparse_normf32(right, dimension);
  threshold  = blaze_numerics_fmaxf32(absolute_tolerance, relative_tolerance * right_norm);
  if (!blaze_numerics_is_finitef32(right_norm) || !blaze_numerics_is_finitef32(threshold)) {
    return BMS_NONFINITE;
  }
  status = b_sparse_residualf32(matrix, right, solution, residual, &residual_norm);
  if (status != BMS_SUCCESS) {
    return status;
  }
  result->iterations    = 0;
  result->residual_norm = residual_norm;
  if (residual_norm <= threshold) {
    return BMS_SUCCESS;
  }
  for (index = 0; index < dimension; index++) {
    direction[index] = residual[index];
    if (method == BIM_BICGSTAB) {
      shadow[index]  = residual[index];
      product[index] = 0;
    }
  }
  rho          = b_sparse_dotf32(residual, residual, dimension);
  previous_rho = 1;
  alpha        = 1;
  omega        = 1;
  for (iteration = 0; iteration < maximum_iterations; iteration++) {
    if (method == BIM_CONJUGATE_GRADIENT) {
      if (!blaze_numerics_is_finitef32(rho)) {
        return BMS_NONFINITE;
      }
      if (rho <= 0) {
        return BMS_ROUNDOFF;
      }
      status = b_sparse_matvecf32(matrix, direction, product);
      if (status != BMS_SUCCESS) {
        return status;
      }
      denominator = b_sparse_dotf32(direction, product, dimension);
      if (!blaze_numerics_is_finitef32(denominator)) {
        return BMS_NONFINITE;
      }
      if (denominator <= 0) {
        return BMS_NOT_POSITIVE_DEFINITE;
      }
      alpha = rho / denominator;
      for (index = 0; index < dimension; index++) {
        candidate[index] = blaze_numerics_fmaf32(alpha, direction[index], solution[index]);
        if (!blaze_numerics_is_finitef32(candidate[index])) {
          return BMS_NONFINITE;
        }
      }
    } else {
      next_rho = b_sparse_dotf32(shadow, residual, dimension);
      if (!blaze_numerics_is_finitef32(next_rho)) {
        return BMS_NONFINITE;
      }
      if (next_rho == 0 || omega == 0) {
        return BMS_ROUNDOFF;
      }
      if (iteration > 0) {
        beta = (next_rho / previous_rho) * (alpha / omega);
        for (index = 0; index < dimension; index++) {
          value            = blaze_numerics_fmaf32(-omega, product[index], direction[index]);
          direction[index] = blaze_numerics_fmaf32(beta, value, residual[index]);
        }
      }
      status = b_sparse_matvecf32(matrix, direction, product);
      if (status != BMS_SUCCESS) {
        return status;
      }
      denominator = b_sparse_dotf32(shadow, product, dimension);
      if (!blaze_numerics_is_finitef32(denominator)) {
        return BMS_NONFINITE;
      }
      if (denominator == 0) {
        return BMS_ROUNDOFF;
      }
      alpha = next_rho / denominator;
      for (index = 0; index < dimension; index++) {
        intermediate[index] = blaze_numerics_fmaf32(-alpha, product[index], residual[index]);
        candidate[index]    = blaze_numerics_fmaf32(alpha, direction[index], solution[index]);
      }
      status = b_sparse_residualf32(matrix, right, candidate, second_product, &residual_norm);
      if (status != BMS_SUCCESS) {
        return status;
      }
      if (residual_norm > threshold) {
        status = b_sparse_matvecf32(matrix, intermediate, second_product);
        if (status != BMS_SUCCESS) {
          return status;
        }
        denominator = b_sparse_dotf32(second_product, second_product, dimension);
        if (!blaze_numerics_is_finitef32(denominator)) {
          return BMS_NONFINITE;
        }
        if (denominator <= 0) {
          return BMS_ROUNDOFF;
        }
        omega = b_sparse_dotf32(second_product, intermediate, dimension) / denominator;
        if (!blaze_numerics_is_finitef32(omega)) {
          return BMS_NONFINITE;
        }
        if (omega == 0) {
          return BMS_ROUNDOFF;
        }
        for (index = 0; index < dimension; index++) {
          candidate[index] = blaze_numerics_fmaf32(omega, intermediate[index], candidate[index]);
        }
      }
      previous_rho = next_rho;
    }
    for (index = 0; index < dimension; index++) {
      if (!blaze_numerics_is_finitef32(candidate[index])) {
        return BMS_NONFINITE;
      }
    }
    /* The true residual is evaluated before committing a complete iterate. */
    status = b_sparse_residualf32(matrix, right, candidate, residual, &residual_norm);
    if (status != BMS_SUCCESS) {
      return status;
    }
    for (index = 0; index < dimension; index++) {
      solution[index] = candidate[index];
    }
    result->iterations    = iteration + 1U;
    result->residual_norm = residual_norm;
    if (residual_norm <= threshold) {
      return BMS_SUCCESS;
    }
    if (method == BIM_CONJUGATE_GRADIENT) {
      next_rho = b_sparse_dotf32(residual, residual, dimension);
      beta     = next_rho / rho;
      if (!blaze_numerics_is_finitef32(beta)) {
        return BMS_NONFINITE;
      }
      for (index = 0; index < dimension; index++) {
        direction[index] = blaze_numerics_fmaf32(beta, direction[index], residual[index]);
      }
      rho = next_rho;
    }
  }
  return BMS_LIMIT;
}

static boolean b_sparse_csr_overlapsf32(const BSparseCsrConstf32 *matrix, const void *storage, size_t bytes) {
  return nexus_memory_ranges_overlap(storage, bytes, matrix->elements, matrix->entries * NEXUS_SIZEOF(real32)) ||
         nexus_memory_ranges_overlap(storage, bytes, matrix->column_indices, matrix->entries * NEXUS_SIZEOF(uint32)) ||
         nexus_memory_ranges_overlap(storage, bytes, matrix->row_offsets, ((size_t)matrix->rows + 1U) * NEXUS_SIZEOF(size_t));
}

BMathStatus blaze_sparse_csr_product_size_getf32(const BSparseCsrConstf32 *left, const BSparseCsrConstf32 *right, uint32 *markers,
                                                 size_t marker_capacity, size_t *out_entries) {
  BMathStatus status;
  size_t      value_span;
  size_t      index_span;
  size_t      offset_span;
  size_t      marker_span;
  size_t      total;
  size_t      first;
  size_t      second;
  uint32      row;
  uint32      column;
  uint32      middle;
  NEXUS_PROGRAM_PRECONDITION(left != NULL && right != NULL && markers != NULL && out_entries != NULL, "%s",
                             "sparse product storage must not be NULL");
  status = b_sparse_csr_validatef32(left, &value_span, &index_span, &offset_span);
  if (status != BMS_SUCCESS) {
    return status;
  }
  status = b_sparse_csr_validatef32(right, &value_span, &index_span, &offset_span);
  if (status != BMS_SUCCESS) {
    return status;
  }
  if (left->columns != right->rows) {
    return BMS_SHAPE_MISMATCH;
  }
  if (marker_capacity < right->columns) {
    return BMS_WORKSPACE_TOO_SMALL;
  }
  if (!nexus_memory_span_validate(markers, right->columns, NEXUS_SIZEOF(uint32), &marker_span)) {
    return BMS_INVALID_ARGUMENT;
  }
  if (b_sparse_csr_overlapsf32(left, markers, marker_span) || b_sparse_csr_overlapsf32(right, markers, marker_span) ||
      b_sparse_csr_overlapsf32(left, out_entries, NEXUS_SIZEOF(*out_entries)) ||
      b_sparse_csr_overlapsf32(right, out_entries, NEXUS_SIZEOF(*out_entries)) ||
      nexus_memory_ranges_overlap(markers, marker_span, out_entries, NEXUS_SIZEOF(*out_entries))) {
    return BMS_OVERLAP;
  }
  for (column = 0; column < right->columns; column++) {
    markers[column] = 0;
  }
  total = 0;
  for (row = 0; row < left->rows; row++) {
    for (first = left->row_offsets[row]; first < left->row_offsets[row + 1U]; first++) {
      middle = left->column_indices[first];
      for (second = right->row_offsets[middle]; second < right->row_offsets[middle + 1U]; second++) {
        column = right->column_indices[second];
        if (markers[column] != row + 1U) {
          if (total == (size_t)-1) {
            return BMS_INVALID_ARGUMENT;
          }
          markers[column] = row + 1U;
          total++;
        }
      }
    }
  }
  *out_entries = total;
  return BMS_SUCCESS;
}

BMathStatus blaze_sparse_csr_productf32(const BSparseCsrConstf32 *left, const BSparseCsrConstf32 *right, BSparseCsrf32 *out, real32 *accumulator,
                                        size_t accumulator_capacity, uint32 *index_workspace, size_t index_capacity) {
  BMathStatus    status;
  size_t         required;
  size_t         column_count;
  size_t         value_span;
  size_t         index_span;
  size_t         offset_span;
  size_t         accumulator_span;
  size_t         workspace_span;
  size_t         first;
  size_t         second;
  size_t         total;
  uint32         row;
  uint32         column;
  uint32         middle;
  uint32         touched_count;
  uint32         index;
  uint32        *touched;
  NexusDataArray touched_view;
  real32         value;
  NEXUS_PROGRAM_PRECONDITION(left != NULL && right != NULL && out != NULL && accumulator != NULL && index_workspace != NULL, "%s",
                             "sparse product storage must not be NULL");
  status = blaze_sparse_csr_validatef32(left);
  if (status != BMS_SUCCESS) {
    return status;
  }
  status = blaze_sparse_csr_validatef32(right);
  if (status != BMS_SUCCESS) {
    return status;
  }
  if (left->columns != right->rows || out->rows != left->rows || out->columns != right->columns) {
    return BMS_SHAPE_MISMATCH;
  }
  column_count = right->columns;
  if (column_count > (size_t)-1 / 2U) {
    return BMS_INVALID_ARGUMENT;
  }
  if (accumulator_capacity < right->columns || index_capacity < column_count * 2U || out->row_offset_capacity < (size_t)out->rows + 1U) {
    return BMS_WORKSPACE_TOO_SMALL;
  }
  if (!nexus_memory_span_validate(accumulator, right->columns, NEXUS_SIZEOF(real32), &accumulator_span) ||
      !nexus_memory_span_validate(index_workspace, column_count * 2U, NEXUS_SIZEOF(uint32), &workspace_span) ||
      !nexus_memory_span_validate(out->row_offsets, (size_t)out->rows + 1U, NEXUS_SIZEOF(size_t), &offset_span) ||
      !nexus_memory_span_validate(out->elements, out->entry_capacity, NEXUS_SIZEOF(real32), &value_span) ||
      !nexus_memory_span_validate(out->column_indices, out->entry_capacity, NEXUS_SIZEOF(uint32), &index_span)) {
    return BMS_INVALID_ARGUMENT;
  }
  if (b_sparse_csr_overlapsf32(left, accumulator, accumulator_span) || b_sparse_csr_overlapsf32(right, accumulator, accumulator_span) ||
      b_sparse_csr_overlapsf32(left, index_workspace, workspace_span) || b_sparse_csr_overlapsf32(right, index_workspace, workspace_span) ||
      b_sparse_csr_overlapsf32(left, out->elements, value_span) || b_sparse_csr_overlapsf32(right, out->elements, value_span) ||
      b_sparse_csr_overlapsf32(left, out->column_indices, index_span) || b_sparse_csr_overlapsf32(right, out->column_indices, index_span) ||
      b_sparse_csr_overlapsf32(left, out->row_offsets, offset_span) || b_sparse_csr_overlapsf32(right, out->row_offsets, offset_span) ||
      nexus_memory_ranges_overlap(accumulator, accumulator_span, index_workspace, workspace_span) ||
      nexus_memory_ranges_overlap(accumulator, accumulator_span, out->elements, value_span) ||
      nexus_memory_ranges_overlap(accumulator, accumulator_span, out->column_indices, index_span) ||
      nexus_memory_ranges_overlap(accumulator, accumulator_span, out->row_offsets, offset_span) ||
      nexus_memory_ranges_overlap(index_workspace, workspace_span, out->elements, value_span) ||
      nexus_memory_ranges_overlap(index_workspace, workspace_span, out->column_indices, index_span) ||
      nexus_memory_ranges_overlap(index_workspace, workspace_span, out->row_offsets, offset_span) ||
      nexus_memory_ranges_overlap(out->elements, value_span, out->column_indices, index_span) ||
      nexus_memory_ranges_overlap(out->elements, value_span, out->row_offsets, offset_span) ||
      nexus_memory_ranges_overlap(out->column_indices, index_span, out->row_offsets, offset_span)) {
    return BMS_OVERLAP;
  }
  status = blaze_sparse_csr_product_size_getf32(left, right, index_workspace, right->columns, &required);
  if (status != BMS_SUCCESS) {
    return status;
  }
  if (out->entry_capacity < required) {
    return BMS_WORKSPACE_TOO_SMALL;
  }
  touched = index_workspace + right->columns;
  for (column = 0; column < right->columns; column++) {
    index_workspace[column] = 0;
  }
  total               = 0;
  out->row_offsets[0] = 0;
  for (row = 0; row < left->rows; row++) {
    touched_count = 0;
    for (first = left->row_offsets[row]; first < left->row_offsets[row + 1U]; first++) {
      middle = left->column_indices[first];
      for (second = right->row_offsets[middle]; second < right->row_offsets[middle + 1U]; second++) {
        column = right->column_indices[second];
        if (index_workspace[column] != row + 1U) {
          index_workspace[column]  = row + 1U;
          touched[touched_count++] = column;
          accumulator[column]      = 0;
        }
        value = blaze_numerics_fmaf32(left->elements[first], right->elements[second], accumulator[column]);
        if (!blaze_numerics_is_finitef32(value)) {
          return BMS_NONFINITE;
        }
        accumulator[column] = value;
      }
    }
    touched_view = nexus_data_array_view_create(touched, NEXUS_SIZEOF(uint32), touched_count);
    nexus_data_array_sort(&touched_view, b_sparse_index_compare, NULL);
    for (index = 0; index < touched_count; index++) {
      column                     = touched[index];
      out->column_indices[total] = column;
      out->elements[total]       = accumulator[column];
      total++;
    }
    out->row_offsets[row + 1U] = total;
  }
  out->entries = total;
  return BMS_SUCCESS;
}

static BMathStatus b_sparse_csr_validatef64(const BSparseCsrConstf64 *matrix, size_t *value_span, size_t *index_span, size_t *offset_span) {
  size_t entry;
  uint32 row;
  uint32 previous;
  if (matrix->rows == 0 || matrix->columns == 0 || ((uint64)matrix->rows + 1U) > (uint64)((size_t)-1) ||
      matrix->row_offset_capacity < (size_t)matrix->rows + 1U || matrix->entry_capacity < matrix->entries ||
      !nexus_memory_span_validate(matrix->row_offsets, (size_t)matrix->rows + 1U, NEXUS_SIZEOF(size_t), offset_span) ||
      !nexus_memory_span_validate(matrix->column_indices, matrix->entries, NEXUS_SIZEOF(uint32), index_span) ||
      !nexus_memory_span_validate(matrix->elements, matrix->entries, NEXUS_SIZEOF(real64), value_span)) {
    return BMS_INVALID_ARGUMENT;
  }
  if (matrix->row_offsets[0] != 0 || matrix->row_offsets[matrix->rows] != matrix->entries) {
    return BMS_INVALID_ARGUMENT;
  }
  for (row = 0; row < matrix->rows; row++) {
    if (matrix->row_offsets[row] > matrix->row_offsets[row + 1U] || matrix->row_offsets[row + 1U] > matrix->entries) {
      return BMS_INVALID_ARGUMENT;
    }
    previous = 0;
    for (entry = matrix->row_offsets[row]; entry < matrix->row_offsets[row + 1U]; entry++) {
      if (matrix->column_indices[entry] >= matrix->columns || (entry > matrix->row_offsets[row] && matrix->column_indices[entry] <= previous)) {
        return BMS_INVALID_ARGUMENT;
      }
      if (!blaze_numerics_is_finitef64(matrix->elements[entry])) {
        return BMS_NONFINITE;
      }
      previous = matrix->column_indices[entry];
    }
  }
  return BMS_SUCCESS;
}

BMathStatus blaze_sparse_csr_validatef64(const BSparseCsrConstf64 *matrix) {
  size_t value_span;
  size_t index_span;
  size_t offset_span;
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "%s", "CSR descriptor must not be NULL");
  return b_sparse_csr_validatef64(matrix, &value_span, &index_span, &offset_span);
}

/* Internal matvec: storage, structure and finiteness already validated. */
static BMathStatus b_sparse_matvecf64(const BSparseCsrConstf64 *matrix, const real64 *right, real64 *out) {
  uint32 row;
  size_t entry;
  real64 sum;
  for (row = 0; row < matrix->rows; row++) {
    sum = 0;
    for (entry = matrix->row_offsets[row]; entry < matrix->row_offsets[row + 1U]; entry++) {
      sum = blaze_numerics_fmaf64(matrix->elements[entry], right[matrix->column_indices[entry]], sum);
    }
    if (!blaze_numerics_is_finitef64(sum)) {
      return BMS_NONFINITE;
    }
    out[row] = sum;
  }
  return BMS_SUCCESS;
}

BMathStatus blaze_sparse_csr_multiplyf64(const BSparseCsrConstf64 *matrix, boolean transpose, const BMatrixNdConstf64 *right, BMatrixNdf64 *out) {
  BMathStatus status;
  size_t      value_span;
  size_t      index_span;
  size_t      offset_span;
  size_t      right_span;
  size_t      out_span;
  size_t      entry;
  uint32      row;
  uint32      column;
  uint32      target;
  real64      sum;
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && right != NULL && out != NULL, "%s", "sparse multiply descriptors must not be NULL");
  status = b_sparse_csr_validatef64(matrix, &value_span, &index_span, &offset_span);
  if (status != BMS_SUCCESS) {
    return status;
  }
  if (right->rows != (transpose ? matrix->rows : matrix->columns) || out->rows != (transpose ? matrix->columns : matrix->rows) ||
      right->columns != out->columns) {
    return BMS_SHAPE_MISMATCH;
  }
  if (!blaze_matrixnd_layout_validate(right->elements, right->rows, right->columns, right->row_stride, right->capacity, NEXUS_SIZEOF(real64),
                                      &right_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, NEXUS_SIZEOF(real64), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }
  if (nexus_memory_ranges_overlap(out->elements, out_span, right->elements, right_span) ||
      nexus_memory_ranges_overlap(out->elements, out_span, matrix->elements, value_span) ||
      nexus_memory_ranges_overlap(out->elements, out_span, matrix->column_indices, index_span) ||
      nexus_memory_ranges_overlap(out->elements, out_span, matrix->row_offsets, offset_span)) {
    return BMS_OVERLAP;
  }
  for (row = 0; row < right->rows; row++) {
    for (column = 0; column < right->columns; column++) {
      if (!blaze_numerics_is_finitef64(right->elements[((size_t)row * right->row_stride) + column])) {
        return BMS_NONFINITE;
      }
    }
  }
  if (transpose) {
    for (row = 0; row < out->rows; row++) {
      for (column = 0; column < out->columns; column++) {
        out->elements[((size_t)row * out->row_stride) + column] = 0;
      }
    }
    for (row = 0; row < matrix->rows; row++) {
      for (entry = matrix->row_offsets[row]; entry < matrix->row_offsets[row + 1U]; entry++) {
        target = matrix->column_indices[entry];
        for (column = 0; column < right->columns; column++) {
          sum = blaze_numerics_fmaf64(matrix->elements[entry], right->elements[((size_t)row * right->row_stride) + column],
                                      out->elements[((size_t)target * out->row_stride) + column]);
          if (!blaze_numerics_is_finitef64(sum)) {
            return BMS_NONFINITE;
          }
          out->elements[((size_t)target * out->row_stride) + column] = sum;
        }
      }
    }
  } else {
    for (row = 0; row < matrix->rows; row++) {
      for (column = 0; column < right->columns; column++) {
        sum = 0;
        for (entry = matrix->row_offsets[row]; entry < matrix->row_offsets[row + 1U]; entry++) {
          sum = blaze_numerics_fmaf64(matrix->elements[entry], right->elements[((size_t)matrix->column_indices[entry] * right->row_stride) + column],
                                      sum);
        }
        if (!blaze_numerics_is_finitef64(sum)) {
          return BMS_NONFINITE;
        }
        out->elements[((size_t)row * out->row_stride) + column] = sum;
      }
    }
  }
  return BMS_SUCCESS;
}

static real64 b_sparse_normf64(const real64 *values, uint32 count) {
  uint32 index;
  real64 norm;
  norm = 0;
  for (index = 0; index < count; index++) {
    norm = blaze_numerics_hypotf64(norm, values[index]);
  }
  return norm;
}

static real64 b_sparse_dotf64(const real64 *left, const real64 *right, uint32 count) {
  uint32 index;
  real64 sum;
  real64 correction;
  real64 term;
  real64 next;
  sum        = 0;
  correction = 0;
  for (index = 0; index < count; index++) {
    term       = (left[index] * right[index]) - correction;
    next       = sum + term;
    correction = (next - sum) - term;
    sum        = next;
  }
  return sum;
}

/* Recompute the true residual; no recursive residual can establish success. */
static BMathStatus b_sparse_residualf64(const BSparseCsrConstf64 *matrix, const real64 *right, const real64 *solution, real64 *residual,
                                        real64 *out_norm) {
  BMathStatus status;
  uint32      index;
  status = b_sparse_matvecf64(matrix, solution, residual);
  if (status != BMS_SUCCESS) {
    return status;
  }
  for (index = 0; index < matrix->rows; index++) {
    residual[index] = right[index] - residual[index];
    if (!blaze_numerics_is_finitef64(residual[index])) {
      return BMS_NONFINITE;
    }
  }
  *out_norm = b_sparse_normf64(residual, matrix->rows);
  return blaze_numerics_is_finitef64(*out_norm) ? BMS_SUCCESS : BMS_NONFINITE;
}

BMathStatus blaze_sparse_csr_solvef64(const BSparseCsrConstf64 *matrix, BIterativeMethod method, const real64 *right, size_t right_capacity,
                                      real64 relative_tolerance, real64 absolute_tolerance, uint32 maximum_iterations, real64 *solution,
                                      size_t solution_capacity, real64 *workspace, size_t workspace_count, BLinearIterationResult *result) {
  BMathStatus status;
  size_t      value_span;
  size_t      index_span;
  size_t      offset_span;
  size_t      vector_span;
  size_t      work_span;
  size_t      needed;
  uint32      dimension;
  uint32      index;
  uint32      iteration;
  real64     *residual;
  real64     *direction;
  real64     *product;
  real64     *shadow;
  real64     *intermediate;
  real64     *second_product;
  real64     *candidate;
  real64      right_norm;
  real64      residual_norm;
  real64      threshold;
  real64      rho;
  real64      previous_rho;
  real64      denominator;
  real64      alpha;
  real64      beta;
  real64      omega;
  real64      next_rho;
  real64      value;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && right != NULL && solution != NULL && workspace != NULL && result != NULL, "%s",
                             "iterative solve storage must not be NULL");
  status = b_sparse_csr_validatef64(matrix, &value_span, &index_span, &offset_span);
  if (status != BMS_SUCCESS) {
    return status;
  }
  if (matrix->rows != matrix->columns) {
    return BMS_SHAPE_MISMATCH;
  }
  if (!blaze_numerics_is_finitef64(relative_tolerance) || relative_tolerance < 0 || relative_tolerance >= 1 ||
      !blaze_numerics_is_finitef64(absolute_tolerance) || absolute_tolerance < 0 || (relative_tolerance == 0 && absolute_tolerance == 0)) {
    return BMS_INVALID_ARGUMENT;
  }
  dimension = matrix->rows;
  status    = blaze_sparse_csr_solve_workspace_count_get(dimension, method, &needed);
  if (status != BMS_SUCCESS) {
    return status;
  }
  if (right_capacity < dimension || solution_capacity < dimension || workspace_count < needed) {
    return BMS_WORKSPACE_TOO_SMALL;
  }
  if (!nexus_memory_span_validate(right, dimension, NEXUS_SIZEOF(real64), &vector_span) ||
      !nexus_memory_span_validate(solution, dimension, NEXUS_SIZEOF(real64), &vector_span) ||
      !nexus_memory_span_validate(workspace, needed, NEXUS_SIZEOF(real64), &work_span)) {
    return BMS_INVALID_ARGUMENT;
  }
  if (nexus_memory_ranges_overlap(solution, vector_span, right, vector_span) ||
      nexus_memory_ranges_overlap(solution, vector_span, matrix->elements, value_span) ||
      nexus_memory_ranges_overlap(solution, vector_span, matrix->column_indices, index_span) ||
      nexus_memory_ranges_overlap(solution, vector_span, matrix->row_offsets, offset_span) ||
      nexus_memory_ranges_overlap(workspace, work_span, matrix->elements, value_span) ||
      nexus_memory_ranges_overlap(workspace, work_span, matrix->column_indices, index_span) ||
      nexus_memory_ranges_overlap(workspace, work_span, matrix->row_offsets, offset_span) ||
      nexus_memory_ranges_overlap(workspace, work_span, right, vector_span) ||
      nexus_memory_ranges_overlap(workspace, work_span, solution, vector_span) ||
      nexus_memory_ranges_overlap(result, NEXUS_SIZEOF(*result), right, vector_span) ||
      nexus_memory_ranges_overlap(result, NEXUS_SIZEOF(*result), solution, vector_span) ||
      nexus_memory_ranges_overlap(result, NEXUS_SIZEOF(*result), workspace, work_span) ||
      nexus_memory_ranges_overlap(result, NEXUS_SIZEOF(*result), matrix->elements, value_span) ||
      nexus_memory_ranges_overlap(result, NEXUS_SIZEOF(*result), matrix->column_indices, index_span) ||
      nexus_memory_ranges_overlap(result, NEXUS_SIZEOF(*result), matrix->row_offsets, offset_span)) {
    return BMS_OVERLAP;
  }
  for (index = 0; index < dimension; index++) {
    if (!blaze_numerics_is_finitef64(right[index]) || !blaze_numerics_is_finitef64(solution[index])) {
      return BMS_NONFINITE;
    }
  }
  residual       = workspace;
  direction      = residual + dimension;
  product        = direction + dimension;
  candidate      = product + dimension;
  shadow         = NULL;
  intermediate   = NULL;
  second_product = NULL;
  if (method == BIM_BICGSTAB) {
    shadow         = candidate + dimension;
    intermediate   = shadow + dimension;
    second_product = intermediate + dimension;
  }
  right_norm = b_sparse_normf64(right, dimension);
  threshold  = blaze_numerics_fmaxf64(absolute_tolerance, relative_tolerance * right_norm);
  if (!blaze_numerics_is_finitef64(right_norm) || !blaze_numerics_is_finitef64(threshold)) {
    return BMS_NONFINITE;
  }
  status = b_sparse_residualf64(matrix, right, solution, residual, &residual_norm);
  if (status != BMS_SUCCESS) {
    return status;
  }
  result->iterations    = 0;
  result->residual_norm = residual_norm;
  if (residual_norm <= threshold) {
    return BMS_SUCCESS;
  }
  for (index = 0; index < dimension; index++) {
    direction[index] = residual[index];
    if (method == BIM_BICGSTAB) {
      shadow[index]  = residual[index];
      product[index] = 0;
    }
  }
  rho          = b_sparse_dotf64(residual, residual, dimension);
  previous_rho = 1;
  alpha        = 1;
  omega        = 1;
  for (iteration = 0; iteration < maximum_iterations; iteration++) {
    if (method == BIM_CONJUGATE_GRADIENT) {
      if (!blaze_numerics_is_finitef64(rho)) {
        return BMS_NONFINITE;
      }
      if (rho <= 0) {
        return BMS_ROUNDOFF;
      }
      status = b_sparse_matvecf64(matrix, direction, product);
      if (status != BMS_SUCCESS) {
        return status;
      }
      denominator = b_sparse_dotf64(direction, product, dimension);
      if (!blaze_numerics_is_finitef64(denominator)) {
        return BMS_NONFINITE;
      }
      if (denominator <= 0) {
        return BMS_NOT_POSITIVE_DEFINITE;
      }
      alpha = rho / denominator;
      for (index = 0; index < dimension; index++) {
        candidate[index] = blaze_numerics_fmaf64(alpha, direction[index], solution[index]);
        if (!blaze_numerics_is_finitef64(candidate[index])) {
          return BMS_NONFINITE;
        }
      }
    } else {
      next_rho = b_sparse_dotf64(shadow, residual, dimension);
      if (!blaze_numerics_is_finitef64(next_rho)) {
        return BMS_NONFINITE;
      }
      if (next_rho == 0 || omega == 0) {
        return BMS_ROUNDOFF;
      }
      if (iteration > 0) {
        beta = (next_rho / previous_rho) * (alpha / omega);
        for (index = 0; index < dimension; index++) {
          value            = blaze_numerics_fmaf64(-omega, product[index], direction[index]);
          direction[index] = blaze_numerics_fmaf64(beta, value, residual[index]);
        }
      }
      status = b_sparse_matvecf64(matrix, direction, product);
      if (status != BMS_SUCCESS) {
        return status;
      }
      denominator = b_sparse_dotf64(shadow, product, dimension);
      if (!blaze_numerics_is_finitef64(denominator)) {
        return BMS_NONFINITE;
      }
      if (denominator == 0) {
        return BMS_ROUNDOFF;
      }
      alpha = next_rho / denominator;
      for (index = 0; index < dimension; index++) {
        intermediate[index] = blaze_numerics_fmaf64(-alpha, product[index], residual[index]);
        candidate[index]    = blaze_numerics_fmaf64(alpha, direction[index], solution[index]);
      }
      status = b_sparse_residualf64(matrix, right, candidate, second_product, &residual_norm);
      if (status != BMS_SUCCESS) {
        return status;
      }
      if (residual_norm > threshold) {
        status = b_sparse_matvecf64(matrix, intermediate, second_product);
        if (status != BMS_SUCCESS) {
          return status;
        }
        denominator = b_sparse_dotf64(second_product, second_product, dimension);
        if (!blaze_numerics_is_finitef64(denominator)) {
          return BMS_NONFINITE;
        }
        if (denominator <= 0) {
          return BMS_ROUNDOFF;
        }
        omega = b_sparse_dotf64(second_product, intermediate, dimension) / denominator;
        if (!blaze_numerics_is_finitef64(omega)) {
          return BMS_NONFINITE;
        }
        if (omega == 0) {
          return BMS_ROUNDOFF;
        }
        for (index = 0; index < dimension; index++) {
          candidate[index] = blaze_numerics_fmaf64(omega, intermediate[index], candidate[index]);
        }
      }
      previous_rho = next_rho;
    }
    for (index = 0; index < dimension; index++) {
      if (!blaze_numerics_is_finitef64(candidate[index])) {
        return BMS_NONFINITE;
      }
    }
    /* The true residual is evaluated before committing a complete iterate. */
    status = b_sparse_residualf64(matrix, right, candidate, residual, &residual_norm);
    if (status != BMS_SUCCESS) {
      return status;
    }
    for (index = 0; index < dimension; index++) {
      solution[index] = candidate[index];
    }
    result->iterations    = iteration + 1U;
    result->residual_norm = residual_norm;
    if (residual_norm <= threshold) {
      return BMS_SUCCESS;
    }
    if (method == BIM_CONJUGATE_GRADIENT) {
      next_rho = b_sparse_dotf64(residual, residual, dimension);
      beta     = next_rho / rho;
      if (!blaze_numerics_is_finitef64(beta)) {
        return BMS_NONFINITE;
      }
      for (index = 0; index < dimension; index++) {
        direction[index] = blaze_numerics_fmaf64(beta, direction[index], residual[index]);
      }
      rho = next_rho;
    }
  }
  return BMS_LIMIT;
}

static boolean b_sparse_csr_overlapsf64(const BSparseCsrConstf64 *matrix, const void *storage, size_t bytes) {
  return nexus_memory_ranges_overlap(storage, bytes, matrix->elements, matrix->entries * NEXUS_SIZEOF(real64)) ||
         nexus_memory_ranges_overlap(storage, bytes, matrix->column_indices, matrix->entries * NEXUS_SIZEOF(uint32)) ||
         nexus_memory_ranges_overlap(storage, bytes, matrix->row_offsets, ((size_t)matrix->rows + 1U) * NEXUS_SIZEOF(size_t));
}

BMathStatus blaze_sparse_csr_product_size_getf64(const BSparseCsrConstf64 *left, const BSparseCsrConstf64 *right, uint32 *markers,
                                                 size_t marker_capacity, size_t *out_entries) {
  BMathStatus status;
  size_t      value_span;
  size_t      index_span;
  size_t      offset_span;
  size_t      marker_span;
  size_t      total;
  size_t      first;
  size_t      second;
  uint32      row;
  uint32      column;
  uint32      middle;
  NEXUS_PROGRAM_PRECONDITION(left != NULL && right != NULL && markers != NULL && out_entries != NULL, "%s",
                             "sparse product storage must not be NULL");
  status = b_sparse_csr_validatef64(left, &value_span, &index_span, &offset_span);
  if (status != BMS_SUCCESS) {
    return status;
  }
  status = b_sparse_csr_validatef64(right, &value_span, &index_span, &offset_span);
  if (status != BMS_SUCCESS) {
    return status;
  }
  if (left->columns != right->rows) {
    return BMS_SHAPE_MISMATCH;
  }
  if (marker_capacity < right->columns) {
    return BMS_WORKSPACE_TOO_SMALL;
  }
  if (!nexus_memory_span_validate(markers, right->columns, NEXUS_SIZEOF(uint32), &marker_span)) {
    return BMS_INVALID_ARGUMENT;
  }
  if (b_sparse_csr_overlapsf64(left, markers, marker_span) || b_sparse_csr_overlapsf64(right, markers, marker_span) ||
      b_sparse_csr_overlapsf64(left, out_entries, NEXUS_SIZEOF(*out_entries)) ||
      b_sparse_csr_overlapsf64(right, out_entries, NEXUS_SIZEOF(*out_entries)) ||
      nexus_memory_ranges_overlap(markers, marker_span, out_entries, NEXUS_SIZEOF(*out_entries))) {
    return BMS_OVERLAP;
  }
  for (column = 0; column < right->columns; column++) {
    markers[column] = 0;
  }
  total = 0;
  for (row = 0; row < left->rows; row++) {
    for (first = left->row_offsets[row]; first < left->row_offsets[row + 1U]; first++) {
      middle = left->column_indices[first];
      for (second = right->row_offsets[middle]; second < right->row_offsets[middle + 1U]; second++) {
        column = right->column_indices[second];
        if (markers[column] != row + 1U) {
          if (total == (size_t)-1) {
            return BMS_INVALID_ARGUMENT;
          }
          markers[column] = row + 1U;
          total++;
        }
      }
    }
  }
  *out_entries = total;
  return BMS_SUCCESS;
}

BMathStatus blaze_sparse_csr_productf64(const BSparseCsrConstf64 *left, const BSparseCsrConstf64 *right, BSparseCsrf64 *out, real64 *accumulator,
                                        size_t accumulator_capacity, uint32 *index_workspace, size_t index_capacity) {
  BMathStatus    status;
  size_t         required;
  size_t         column_count;
  size_t         value_span;
  size_t         index_span;
  size_t         offset_span;
  size_t         accumulator_span;
  size_t         workspace_span;
  size_t         first;
  size_t         second;
  size_t         total;
  uint32         row;
  uint32         column;
  uint32         middle;
  uint32         touched_count;
  uint32         index;
  uint32        *touched;
  NexusDataArray touched_view;
  real64         value;
  NEXUS_PROGRAM_PRECONDITION(left != NULL && right != NULL && out != NULL && accumulator != NULL && index_workspace != NULL, "%s",
                             "sparse product storage must not be NULL");
  status = blaze_sparse_csr_validatef64(left);
  if (status != BMS_SUCCESS) {
    return status;
  }
  status = blaze_sparse_csr_validatef64(right);
  if (status != BMS_SUCCESS) {
    return status;
  }
  if (left->columns != right->rows || out->rows != left->rows || out->columns != right->columns) {
    return BMS_SHAPE_MISMATCH;
  }
  column_count = right->columns;
  if (column_count > (size_t)-1 / 2U) {
    return BMS_INVALID_ARGUMENT;
  }
  if (accumulator_capacity < right->columns || index_capacity < column_count * 2U || out->row_offset_capacity < (size_t)out->rows + 1U) {
    return BMS_WORKSPACE_TOO_SMALL;
  }
  if (!nexus_memory_span_validate(accumulator, right->columns, NEXUS_SIZEOF(real64), &accumulator_span) ||
      !nexus_memory_span_validate(index_workspace, column_count * 2U, NEXUS_SIZEOF(uint32), &workspace_span) ||
      !nexus_memory_span_validate(out->row_offsets, (size_t)out->rows + 1U, NEXUS_SIZEOF(size_t), &offset_span) ||
      !nexus_memory_span_validate(out->elements, out->entry_capacity, NEXUS_SIZEOF(real64), &value_span) ||
      !nexus_memory_span_validate(out->column_indices, out->entry_capacity, NEXUS_SIZEOF(uint32), &index_span)) {
    return BMS_INVALID_ARGUMENT;
  }
  if (b_sparse_csr_overlapsf64(left, accumulator, accumulator_span) || b_sparse_csr_overlapsf64(right, accumulator, accumulator_span) ||
      b_sparse_csr_overlapsf64(left, index_workspace, workspace_span) || b_sparse_csr_overlapsf64(right, index_workspace, workspace_span) ||
      b_sparse_csr_overlapsf64(left, out->elements, value_span) || b_sparse_csr_overlapsf64(right, out->elements, value_span) ||
      b_sparse_csr_overlapsf64(left, out->column_indices, index_span) || b_sparse_csr_overlapsf64(right, out->column_indices, index_span) ||
      b_sparse_csr_overlapsf64(left, out->row_offsets, offset_span) || b_sparse_csr_overlapsf64(right, out->row_offsets, offset_span) ||
      nexus_memory_ranges_overlap(accumulator, accumulator_span, index_workspace, workspace_span) ||
      nexus_memory_ranges_overlap(accumulator, accumulator_span, out->elements, value_span) ||
      nexus_memory_ranges_overlap(accumulator, accumulator_span, out->column_indices, index_span) ||
      nexus_memory_ranges_overlap(accumulator, accumulator_span, out->row_offsets, offset_span) ||
      nexus_memory_ranges_overlap(index_workspace, workspace_span, out->elements, value_span) ||
      nexus_memory_ranges_overlap(index_workspace, workspace_span, out->column_indices, index_span) ||
      nexus_memory_ranges_overlap(index_workspace, workspace_span, out->row_offsets, offset_span) ||
      nexus_memory_ranges_overlap(out->elements, value_span, out->column_indices, index_span) ||
      nexus_memory_ranges_overlap(out->elements, value_span, out->row_offsets, offset_span) ||
      nexus_memory_ranges_overlap(out->column_indices, index_span, out->row_offsets, offset_span)) {
    return BMS_OVERLAP;
  }
  status = blaze_sparse_csr_product_size_getf64(left, right, index_workspace, right->columns, &required);
  if (status != BMS_SUCCESS) {
    return status;
  }
  if (out->entry_capacity < required) {
    return BMS_WORKSPACE_TOO_SMALL;
  }
  touched = index_workspace + right->columns;
  for (column = 0; column < right->columns; column++) {
    index_workspace[column] = 0;
  }
  total               = 0;
  out->row_offsets[0] = 0;
  for (row = 0; row < left->rows; row++) {
    touched_count = 0;
    for (first = left->row_offsets[row]; first < left->row_offsets[row + 1U]; first++) {
      middle = left->column_indices[first];
      for (second = right->row_offsets[middle]; second < right->row_offsets[middle + 1U]; second++) {
        column = right->column_indices[second];
        if (index_workspace[column] != row + 1U) {
          index_workspace[column]  = row + 1U;
          touched[touched_count++] = column;
          accumulator[column]      = 0;
        }
        value = blaze_numerics_fmaf64(left->elements[first], right->elements[second], accumulator[column]);
        if (!blaze_numerics_is_finitef64(value)) {
          return BMS_NONFINITE;
        }
        accumulator[column] = value;
      }
    }
    touched_view = nexus_data_array_view_create(touched, NEXUS_SIZEOF(uint32), touched_count);
    nexus_data_array_sort(&touched_view, b_sparse_index_compare, NULL);
    for (index = 0; index < touched_count; index++) {
      column                     = touched[index];
      out->column_indices[total] = column;
      out->elements[total]       = accumulator[column];
      total++;
    }
    out->row_offsets[row + 1U] = total;
  }
  out->entries = total;
  return BMS_SUCCESS;
}
