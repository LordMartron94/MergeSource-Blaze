#include <nexus.h>

#include <blaze.h>

#include "../blaze_statistics.h"

int main(void) {
  BStatisticsMoments          *moments;
  BStatisticsMoments          *other;
  BStatisticsMomentsDescriptor state;
  BMathStatus                  status;
  real64                       value;
  real64                       scratch[8];
  real64                       output_data[4];
  real64                       means[2];
  f_real                       values[5]       = {1, 2, 2, 3, 7};
  f_real                       observations[6] = {1, 2, 2, 4, 3, 6};
  BMatrixNdConstf              input;
  BMatrixNdf64                 output;
  uint64                       frequency;
  uint32                       index;
  size_t                       count;

  moments = blaze_statistics_moments_create(4U);
  other   = blaze_statistics_moments_create(4U);
  value   = -77;
  status  = blaze_statistics_moments_mean_get(moments, &value);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_INVALID_ARGUMENT && value == -77, "%s", "empty mean accepted");
  for (index = 1U; index <= 5U; index++) {
    status = blaze_statistics_moments_add(index < 3U ? moments : other, index);
    NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS, "%s", "moment update failed");
  }
  status = blaze_statistics_moments_merge(moments, other);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS, "%s", "moment merge failed");
  blaze_statistics_moments_state_get(moments, &state);
  NEXUS_PROGRAM_ASSERT_ALWAYS(state.count == 5U && state.mean == 3 && state.minimum == 1 && state.maximum == 5 &&
                                  blaze_numerics_fabsf64(state.second - 10) < 1e-12 && blaze_numerics_fabsf64(state.fourth - 34) < 1e-12,
                              "%s", "analytic moment sums failed");
  status = blaze_statistics_moments_variance_get(moments, 1U, &value);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS && blaze_numerics_fabsf64(value - 2.5) < 1e-12, "%s", "sample variance failed");
  status = blaze_statistics_moments_kurtosis_get(moments, FALSE, TRUE, &value);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS && blaze_numerics_fabsf64(value + 1.3) < 1e-12, "%s", "excess kurtosis failed");
  status = blaze_statistics_meanf(values, 5U, &value);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS && value == 3, "%s", "buffer mean failed");
  status = blaze_statistics_medianf(values, 5U, &value, scratch, 5U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS && value == 2, "%s", "median failed");
  status = blaze_statistics_modef(values, 5U, &value, &frequency, scratch, 5U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS && value == 2 && frequency == 2U, "%s", "mode failed");
  status = blaze_statistics_covariance_workspace_count_get(2U, &count);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS && count == 7U, "%s", "packed covariance workspace failed");
  status = blaze_matrixndf_const_view_make(observations, 3U, 2U, 2U, 6U, &input);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS, "%s", "observation view failed");
  status = blaze_matrixndf64_view_make(output_data, 2U, 2U, 2U, 4U, &output);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS, "%s", "covariance view failed");
  status = blaze_statistics_covariancef(&input, 1U, FALSE, &output, means, 2U, scratch, 7U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS && means[0] == 2 && means[1] == 4 && output_data[0] == 1 && output_data[1] == 2 &&
                                  output_data[2] == 2 && output_data[3] == 4,
                              "%s", "analytic covariance failed");
  status = blaze_statistics_covariancef(&input, 1U, TRUE, &output, means, 2U, scratch, 7U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS && output_data[0] == 1 && output_data[3] == 1 &&
                                  blaze_numerics_fabsf64(output_data[1] - 1) < 1e-12,
                              "%s", "analytic correlation failed");
  blaze_statistics_moments_reset(moments);
  status = blaze_statistics_moments_add(moments, 1e-100);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS, "%s", "tiny first observation failed");
  status = blaze_statistics_moments_add(moments, -1e-100);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS, "%s", "tiny second observation failed");
  value  = -77;
  status = blaze_statistics_moments_kurtosis_get(moments, FALSE, TRUE, &value);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_ROUNDOFF && value == -77, "%s", "underflowed fourth moment reported invalid kurtosis");
  blaze_statistics_moments_destroy(other);
  blaze_statistics_moments_destroy(moments);
  return 0;
}
