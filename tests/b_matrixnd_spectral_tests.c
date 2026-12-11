#include <nexus.h>

#include "../blaze.h"

int main(void) {
  f_real                data[4]    = {2, 1, 1, 2};
  f_real                vectors[4] = {-77, -77, -77, -77};
  f_real                values[2]  = {-77, -77};
  f_real                inverse[4] = {-77, -77, -77, -77};
  f_real                workspace[20];
  f_real                tolerance;
  BMatrixNdConstf       input;
  BMatrixNdf            output;
  BMatrixNdf            right;
  BMatrixSpectralResult result;
  BMathStatus           status;
  size_t                count;
  uint32                index;

  tolerance = 16 * F_REAL_EPSILON;
  status    = blaze_matrixndf_const_view_make(data, 2U, 2U, 2U, 4U, &input);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS, "%s", "input view failed");
  status = blaze_matrixndf_view_make(vectors, 2U, 2U, 2U, 4U, &output);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS, "%s", "output view failed");
  status = blaze_matrixnd_eigen_symmetric_workspace_count_get(2U, &count);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS && count == 8U, "%s", "eigen workspace failed");
  status = blaze_matrixnd_eigen_symmetricf(&input, 0, tolerance, 0U, values, 2U, &output, workspace, 8U, &result);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_LIMIT && values[0] == -77 && vectors[0] == -77, "%s", "eigen limit wrote final outputs");
  status = blaze_matrixnd_eigen_symmetricf(&input, 0, tolerance, 20U, values, 2U, &output, workspace, 8U, &result);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS && blaze_numerics_fabs(values[0] - 1) < tolerance &&
                                  blaze_numerics_fabs(values[1] - 3) < tolerance,
                              "%s", "analytic eigenvalues failed");
  status = blaze_matrixndf_view_make(inverse, 2U, 2U, 2U, 4U, &right);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS, "%s", "right view failed");
  status = blaze_matrixnd_svd_workspace_count_get(2U, 2U, &count);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS && count == 10U, "%s", "SVD workspace failed");
  status = blaze_matrixnd_svdf(&input, tolerance, 20U, &output, values, 2U, &right, workspace, 10U, &result);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS && blaze_numerics_fabs(values[0] - 3) < tolerance &&
                                  blaze_numerics_fabs(values[1] - 1) < tolerance,
                              "%s", "analytic singular values failed");
  status = blaze_matrixnd_pseudoinverse_workspace_count_get(2U, 2U, &count);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS && count == 20U, "%s", "pseudoinverse workspace failed");
  status = blaze_matrixnd_pseudoinversef(&input, tolerance, tolerance, 20U, &right, workspace, 20U, &result);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS && blaze_numerics_fabs(inverse[0] - ((f_real)2 / 3)) < tolerance &&
                                  blaze_numerics_fabs(inverse[1] + ((f_real)1 / 3)) < tolerance,
                              "%s", "analytic pseudoinverse failed");
  for (index = 0; index < 4U; index++) {
    data[index] = 0;
  }
  status = blaze_matrixnd_svdf(&input, tolerance, 0U, &output, values, 2U, &right, workspace, 10U, &result);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS && values[0] == 0 && values[1] == 0 && vectors[0] == 1 && vectors[3] == 1, "%s",
                              "zero matrix basis failed");
  status = blaze_matrixnd_pseudoinverse_workspace_count_get(0U, 2U, &count);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_INVALID_ARGUMENT, "%s", "zero dimensions accepted");
  status = blaze_matrixnd_eigen_symmetric_workspace_count_get(UINT32_MAX_VAL, &count);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_INVALID_ARGUMENT, "%s", "overflow dimensions accepted");
  return 0;
}
