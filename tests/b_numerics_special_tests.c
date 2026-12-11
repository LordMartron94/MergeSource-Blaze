#include <nexus.h>

#include "../blaze.h"

int main(void) {
  f_real                 lower;
  f_real                 upper;
  f_real                 tolerance;
  f_real                 values[3];
  f_real                 expected;
  BSpecialFunctionResult result;
  BMathStatus            status;

  tolerance = 128 * F_REAL_EPSILON;
  NEXUS_PROGRAM_ASSERT_ALWAYS(!blaze_numerics_is_finite(BLAZE_NUMERICS_INFINITY) && !blaze_numerics_is_nan(BLAZE_NUMERICS_INFINITY), "%s",
                              "infinity classification failed");
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_is_nanf64(BLAZE_NUMERICS_NAN_F64) && blaze_numerics_is_nanf32(BLAZE_NUMERICS_NAN_F32), "%s",
                              "NaN classification failed");
  lower  = -77;
  upper  = -77;
  status = blaze_numerics_gamma_regularizedf(1, 1, 8 * F_REAL_EPSILON, 1000U, &lower, &upper, &result);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS && blaze_numerics_fabs(upper - blaze_numerics_exp(-1)) < tolerance &&
                                  blaze_numerics_fabs(lower + upper - 1) < tolerance,
                              "%s", "exponential gamma identity failed");
  status = blaze_numerics_beta_regularizedf(1, 1, (f_real)0.25, 8 * F_REAL_EPSILON, 1000U, &lower, &upper, &result);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS && blaze_numerics_fabs(lower - (f_real)0.25) < tolerance, "%s", "uniform beta identity failed");
  status   = blaze_numerics_beta_regularizedf(1, (f_real)230258509, (f_real)1e-8, 8 * F_REAL_EPSILON, 1000U, &lower, &upper, &result);
  expected = blaze_numerics_exp((f_real)230258509 * blaze_numerics_log1p((f_real)-1e-8));
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS && blaze_numerics_fabs((upper / expected) - 1) < tolerance, "%s",
                              "reflected beta fraction lost its original small complement");
  status = blaze_numerics_log_betaf(1, 1, &lower);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS && blaze_numerics_fabs(lower) < tolerance, "%s", "log beta identity failed");
  status   = blaze_numerics_log1p_minus_xf((f_real)0.1, 8 * F_REAL_EPSILON, 1000U, &lower, &result);
  expected = (f_real)(blaze_numerics_log1pf64(0.1) - 0.1);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS && blaze_numerics_fabs(lower - expected) < tolerance, "%s", "log1pmx identity failed");
  status   = blaze_numerics_gamma_log_kernelf(8, 8, 8 * F_REAL_EPSILON, 1000U, &lower);
  expected = (f_real)((8 * blaze_numerics_logf64(8)) - 8 - blaze_numerics_lgammaf64(8));
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS && blaze_numerics_fabs(lower - expected) < tolerance, "%s", "gamma log kernel failed");
  status   = blaze_numerics_beta_log_kernelf(8, 8, (f_real)0.5, 8 * F_REAL_EPSILON, 1000U, &lower);
  expected = (f_real)((16 * blaze_numerics_logf64(0.5)) - (2 * blaze_numerics_lgammaf64(8)) + blaze_numerics_lgammaf64(16));
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS && blaze_numerics_fabs(lower - expected) < tolerance, "%s", "beta log kernel failed");
  status = blaze_numerics_log_ratiof(F_REAL_MAX, F_REAL_MIN, &lower);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS && blaze_numerics_is_finite(lower), "%s", "overflowing quotient lost its finite logarithm");
  values[0] = 1000;
  values[1] = 1001;
  values[2] = -BLAZE_NUMERICS_INFINITY;
  status    = blaze_numerics_log_sum_expf(values, 3U, &lower);
  expected  = 1001 + blaze_numerics_log1p(blaze_numerics_exp(-1));
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS && blaze_numerics_fabs(lower - expected) < tolerance * 1001, "%s", "log sum exp failed");
  values[0] = 0;
  values[1] = -20;
  expected  = blaze_numerics_log1p(blaze_numerics_exp(-20));
  status    = blaze_numerics_log_sum_expf(values, 2U, &lower);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS && lower > 0 && blaze_numerics_fabs((lower / expected) - 1) < tolerance, "%s",
                              "log sum exp lost a sub-ulp tail after the maximum");
  values[0] = -20;
  values[1] = 0;
  status    = blaze_numerics_log_sum_expf(values, 2U, &lower);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS && lower > 0 && blaze_numerics_fabs((lower / expected) - 1) < tolerance, "%s",
                              "log sum exp lost a sub-ulp tail before the maximum");
  status = blaze_numerics_log_sum_expf(NULL, 0, &lower);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS && lower == -BLAZE_NUMERICS_INFINITY, "%s", "empty log sum exp failed");
  lower  = -77;
  upper  = -77;
  status = blaze_numerics_gamma_regularizedf(2, 1, 8 * F_REAL_EPSILON, 0, &lower, &upper, &result);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_LIMIT && lower == -77 && upper == -77, "%s", "gamma budget wrote outputs");
  status = blaze_numerics_beta_regularizedf(2, 3, (f_real)0.5, 8 * F_REAL_EPSILON, 0, &lower, &upper, &result);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_LIMIT && lower == -77 && upper == -77, "%s", "beta budget wrote outputs");
  return 0;
}
