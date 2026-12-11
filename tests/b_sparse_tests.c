#include <nexus.h>

#include "../blaze.h"

int main(void) {
  f_real                 values[7]   = {4, -1, -1, 4, -1, -1, 4};
  uint32                 columns[7]  = {0, 1, 0, 1, 2, 1, 2};
  size_t                 offsets[4]  = {0, 2, 5, 7};
  f_real                 right[3]    = {2, 4, 10};
  f_real                 solution[3] = {0, 0, 0};
  f_real                 scratch[21];
  f_real                 product_values[9];
  uint32                 product_columns[9];
  size_t                 product_offsets[4];
  uint32                 index_workspace[6];
  f_real                 accumulator[3];
  f_real                 tolerance;
  size_t                 count;
  BSparseCsrConstf       matrix;
  BSparseCsrf            product;
  BLinearIterationResult result;
  BMathStatus            status;
  uint32                 index;

  tolerance                  = 100 * F_REAL_EPSILON;
  matrix.elements            = values;
  matrix.column_indices      = columns;
  matrix.row_offsets         = offsets;
  matrix.rows                = 3U;
  matrix.columns             = 3U;
  matrix.entries             = 7U;
  matrix.row_offset_capacity = 4U;
  matrix.entry_capacity      = 7U;
  status                     = blaze_sparse_csr_validatef(&matrix);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS, "%s", "valid CSR rejected");
  status = blaze_sparse_csr_solve_workspace_count_get(3U, BIM_CONJUGATE_GRADIENT, &count);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS && count == 12U, "%s", "CG workspace failed");
  status = blaze_sparse_csr_solvef(&matrix, BIM_CONJUGATE_GRADIENT, right, 3U, tolerance, tolerance, 30U, solution, 3U, scratch, 12U, &result);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS && result.residual_norm < tolerance * 12, "%s", "CG did not converge");
  for (index = 0; index < 3U; index++) {
    NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_fabs(solution[index] - (f_real)(index + 1U)) < tolerance, "%s", "CG solution failed");
    solution[index] = 0;
  }
  status = blaze_sparse_csr_solvef(&matrix, BIM_BICGSTAB, right, 3U, tolerance, tolerance, 30U, solution, 3U, scratch, 21U, &result);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS, "%s", "BiCGSTAB did not converge");
  for (index = 0; index < 3U; index++) {
    NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_fabs(solution[index] - (f_real)(index + 1U)) < tolerance, "%s", "BiCGSTAB solution failed");
  }
  status = blaze_sparse_csr_product_size_getf(&matrix, &matrix, index_workspace, 3U, &count);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS && count == 9U, "%s", "symbolic product failed");
  product.elements            = product_values;
  product.column_indices      = product_columns;
  product.row_offsets         = product_offsets;
  product.rows                = 3U;
  product.columns             = 3U;
  product.entries             = 0;
  product.row_offset_capacity = 4U;
  product.entry_capacity      = 9U;
  status                      = blaze_sparse_csr_productf(&matrix, &matrix, &product, accumulator, 3U, index_workspace, 6U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS && product.entries == 9U && product_offsets[3] == 9U && product_values[0] == 17 &&
                                  product_values[4] == 18 && product_values[8] == 17,
                              "%s", "CSR product failed");
  columns[1] = 0;
  status     = blaze_sparse_csr_validatef(&matrix);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_INVALID_ARGUMENT, "%s", "duplicate column accepted");
  return 0;
}
