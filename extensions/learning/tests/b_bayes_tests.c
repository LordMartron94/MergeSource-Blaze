#include <nexus.h>

#include <blaze.h>

#include "../blaze_learning.h"

#define CHECK(condition) NEXUS_PROGRAM_ASSERT_ALWAYS((condition), "%s", #condition)

static boolean b_test_near(real64 value, real64 expected) {
  return (boolean)(blaze_numerics_fabsf64(value - expected) <= 1.0e-12);
}

static void b_test_gaussian(void) {
  static const real64 data[8]   = {0, 1, 2, 1, 10, 5, 12, 7};
  static const uint32 labels[4] = {0, 0, 1, 1};
  static const real64 query[4]  = {1, 1, 6, 3.5};
  real64              priors[3];
  real64              means[4];
  real64              variances[4];
  real64              probabilities[4];
  BMatrixNdConstf64   observations;
  BMatrixNdConstf64   queries;
  BMatrixNdf64        out;

  CHECK(blaze_matrixndf64_const_view_make(data, 4U, 2U, 2U, 8U, &observations) == BMS_SUCCESS);
  CHECK(blaze_matrixndf64_const_view_make(query, 2U, 2U, 2U, 4U, &queries) == BMS_SUCCESS);
  CHECK(blaze_matrixndf64_view_make(probabilities, 2U, 2U, 2U, 4U, &out) == BMS_SUCCESS);
  CHECK(blaze_bayes_gaussian_fit(&observations, labels, 2U, 0.01, priors, means, variances) == BMS_SUCCESS);
  CHECK(means[0] == 1 && means[1] == 1 && means[2] == 11 && means[3] == 6);
  /* The first feature's overall variance is 26, the largest. */
  CHECK(b_test_near(variances[0], 1.26) && b_test_near(variances[1], 0.26) && b_test_near(variances[3], 1.26));
  CHECK(blaze_bayes_gaussian_predict(&queries, 2U, priors, means, variances, &out) == BMS_SUCCESS);
  CHECK(probabilities[0] > 0.999999 && b_test_near(probabilities[2] + probabilities[3], 1));
  CHECK(blaze_bayes_gaussian_fit(&observations, labels, 3U, 0.01, priors, means, variances) == BMS_INVALID_ARGUMENT);
}

static void b_test_multinomial(void) {
  static const real64 counts[6] = {3, 0, 1, 0, 2, 2};
  static const uint32 labels[2] = {0, 1};
  static const real64 query[3]  = {1, 0, 0};
  real64              priors[2];
  real64              logs[6];
  real64              probabilities[2];
  BMatrixNdConstf64   observations;
  BMatrixNdConstf64   queries;
  BMatrixNdf64        out;

  CHECK(blaze_matrixndf64_const_view_make(counts, 2U, 3U, 3U, 6U, &observations) == BMS_SUCCESS);
  CHECK(blaze_matrixndf64_const_view_make(query, 1U, 3U, 3U, 3U, &queries) == BMS_SUCCESS);
  CHECK(blaze_matrixndf64_view_make(probabilities, 1U, 2U, 2U, 2U, &out) == BMS_SUCCESS);
  CHECK(blaze_bayes_multinomial_fit(&observations, labels, 2U, 1, priors, logs) == BMS_SUCCESS);
  CHECK(b_test_near(logs[0], blaze_numerics_logf64(4.0 / 7)) && b_test_near(logs[3], blaze_numerics_logf64(1.0 / 7)));
  CHECK(blaze_bayes_multinomial_predict(&queries, 2U, priors, logs, &out) == BMS_SUCCESS);
  CHECK(b_test_near(probabilities[0], 0.8) && b_test_near(probabilities[1], 0.2));
  CHECK(blaze_bayes_multinomial_fit(&observations, labels, 2U, 0, priors, logs) == BMS_INVALID_ARGUMENT);
}

int main(void) {
  b_test_gaussian();
  b_test_multinomial();

  return 0;
}
