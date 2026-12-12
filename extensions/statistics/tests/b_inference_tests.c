#include <nexus.h>

#include <blaze.h>

#include "../blaze_statistics.h"

#define CHECK(condition) NEXUS_PROGRAM_ASSERT_ALWAYS((condition), "%s", #condition)

static boolean b_test_near(real64 value, real64 expected) {
  return (boolean)(blaze_numerics_fabsf64(value - expected) <= 1.0e-9 * blaze_numerics_fmaxf64(1, blaze_numerics_fabsf64(expected)));
}

static real64 b_test_mean(const real64 *sample, size_t count, void *user_data) {
  (void)user_data;

  return blaze_kernel_sumf64(sample, count) / (real64)count;
}

static void b_test_hypotheses(void) {
  static const real64 values[5]   = {1, 2, 3, 4, 5};
  static const real64 shifted[5]  = {3, 4, 5, 6, 7};
  static const real64 observed[2] = {60, 40};
  static const real64 expected[2] = {50, 50};
  static const real64 counts[4]   = {10, 20, 30, 40};
  static const size_t groups[2]   = {5, 5};
  real64              joined[10]  = {1, 2, 3, 4, 5, 3, 4, 5, 6, 7};
  real64              workspace[10];
  BMatrixNdConstf64   table;
  BInferenceTest      test;
  BInferenceTest      other;

  /* Mean 3, deviation sqrt(2.5): t against 3 is 0, so p is 1. */
  CHECK(blaze_inference_t_one_sample_test(values, 5U, 3, &test) == BMS_SUCCESS);
  CHECK(test.statistic == 0 && test.p_value == 1 && test.degrees_of_freedom == 4);

  CHECK(blaze_inference_t_two_sample_test(values, 5U, shifted, 5U, TRUE, &test) == BMS_SUCCESS);
  CHECK(b_test_near(test.statistic, -2) && test.degrees_of_freedom == 8 && test.p_value > 0.0805 && test.p_value < 0.0806);

  /* Two groups: the variance analysis is the pooled t test squared. */
  CHECK(blaze_inference_anova_test(joined, groups, 2U, &other) == BMS_SUCCESS);
  CHECK(b_test_near(other.statistic, 4) && b_test_near(other.p_value, test.p_value) && other.denominator_degrees == 8);

  CHECK(blaze_inference_chi_square_fit_test(observed, expected, 2U, 0, &test) == BMS_SUCCESS);
  CHECK(b_test_near(test.statistic, 4) && test.p_value > 0.0455 && test.p_value < 0.0456);

  CHECK(blaze_matrixndf64_const_view_make(counts, 2U, 2U, 2U, 4U, &table) == BMS_SUCCESS);
  CHECK(blaze_inference_chi_square_independence_test(&table, workspace, 4U, &test) == BMS_SUCCESS);
  CHECK(b_test_near(test.statistic, 100.0 / 126.0) && test.degrees_of_freedom == 1);

  CHECK(blaze_inference_mann_whitney_test(values, 5U, shifted, 5U, workspace, 10U, &test) == BMS_SUCCESS);
  CHECK(test.statistic == 4.5 && test.p_value > 0.1 && test.p_value < 0.12);

  CHECK(blaze_inference_t_one_sample_test(values, 1U, 0, &test) == BMS_INVALID_ARGUMENT);
  CHECK(blaze_inference_t_two_sample_test(values, 1U, shifted, 5U, FALSE, &test) == BMS_INVALID_ARGUMENT);
  CHECK(blaze_inference_mann_whitney_test(values, 5U, shifted, 5U, workspace, 9U, &test) == BMS_WORKSPACE_TOO_SMALL);
}

static void b_test_resampling(void) {
  static const real64 values[6] = {2, 4, 4, 5, 7, 8};
  real64              workspace[6];
  real64              first[50];
  real64              second[50];
  real64              estimate;
  real64              bias;
  real64              error;
  real64              lower;
  real64              upper;
  size_t              index;

  /* For the mean the jackknife has no bias and gives the usual standard error. */
  CHECK(blaze_inference_jackknife_estimate(values, 6U, b_test_mean, NULL, workspace, 5U, &estimate, &bias, &error) == BMS_SUCCESS);
  CHECK(estimate == 5 && blaze_numerics_fabsf64(bias) < 1e-12 && b_test_near(error, blaze_numerics_sqrtf64(4.8 / 6)));

  CHECK(blaze_inference_bootstrap_resample(values, 6U, b_test_mean, NULL, 42U, 50U, first, workspace, 6U) == BMS_SUCCESS);
  CHECK(blaze_inference_bootstrap_resample(values, 6U, b_test_mean, NULL, 42U, 50U, second, workspace, 6U) == BMS_SUCCESS);

  for (index = 0; index < 50U; index++) {
    CHECK(first[index] == second[index] && first[index] >= 2 && first[index] <= 8);
  }

  CHECK(blaze_inference_mean_interval_compute(values, 6U, 0.95, &lower, &upper) == BMS_SUCCESS);
  CHECK(lower < 5 && upper > 5 && b_test_near(0.5 * (lower + upper), 5));
  CHECK(blaze_inference_proportion_interval_compute(0, 20U, 0.95, &lower, &upper) == BMS_SUCCESS);
  CHECK(lower == 0 && upper > 0.1 && upper < 0.2);
}

static void b_test_densities_and_fits(void) {
  static const real64                values[5] = {1, 2, 2, 3, 7};
  static const real64                points[3] = {0, 2, 100};
  real64                             density[3];
  real64                             workspace[5];
  real64                             width;
  BProbabilityDistributionDescriptor fitted;
  BProbabilityDistributionDescriptor prior;

  CHECK(blaze_inference_kde_bandwidth_get(values, 5U, BIB_ROBUST, workspace, 5U, &width) == BMS_SUCCESS);
  CHECK(width > 0.4 && width < 0.5);
  CHECK(blaze_inference_kde_evaluate(values, 5U, width, points, 3U, density) == BMS_SUCCESS);
  CHECK(density[1] > density[0] && density[2] >= 0 && density[2] < 1e-100);

  CHECK(blaze_inference_distribution_fit(BPD_NORMAL, values, 5U, &fitted) == BMS_SUCCESS);
  CHECK(fitted.parameters.normal.mean == 3 && b_test_near(fitted.parameters.normal.standard_deviation, blaze_numerics_sqrtf64(4.4)));
  CHECK(blaze_inference_distribution_fit(BPD_EXPONENTIAL, values, 5U, &fitted) == BMS_SUCCESS);
  CHECK(b_test_near(fitted.parameters.exponential.rate, 1.0 / 3.0));
  CHECK(blaze_inference_distribution_fit(BPD_BERNOULLI, values, 5U, &fitted) == BMS_INVALID_ARGUMENT);
  CHECK(blaze_inference_distribution_fit(BPD_BETA, values, 5U, &fitted) == BMS_INVALID_ARGUMENT);

  prior.kind                  = BPD_BETA;
  prior.parameters.beta.alpha = 1;
  prior.parameters.beta.beta  = 1;
  CHECK(blaze_inference_beta_posterior_compute(&prior, 7U, 10U, &fitted) == BMS_SUCCESS);
  CHECK(fitted.parameters.beta.alpha == 8 && fitted.parameters.beta.beta == 4);

  prior.kind                   = BPD_GAMMA;
  prior.parameters.gamma.shape = 2;
  prior.parameters.gamma.scale = 1;
  CHECK(blaze_inference_gamma_posterior_compute(&prior, values, 5U, &fitted) == BMS_SUCCESS);
  CHECK(fitted.parameters.gamma.shape == 17 && b_test_near(fitted.parameters.gamma.scale, 1.0 / 6.0));

  prior.kind                                 = BPD_NORMAL;
  prior.parameters.normal.mean               = 0;
  prior.parameters.normal.standard_deviation = 1;
  CHECK(blaze_inference_normal_posterior_compute(&prior, values, 5U, 1, &fitted) == BMS_SUCCESS);
  CHECK(b_test_near(fitted.parameters.normal.mean, 2.5) && b_test_near(fitted.parameters.normal.standard_deviation, blaze_numerics_sqrtf64(1.0 / 6)));
}

int main(void) {
  b_test_hypotheses();
  b_test_resampling();
  b_test_densities_and_fits();

  return 0;
}
