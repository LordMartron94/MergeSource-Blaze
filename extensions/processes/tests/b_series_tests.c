#include <nexus.h>

#include <blaze.h>

#include "../blaze_processes.h"

#define CHECK(condition) NEXUS_PROGRAM_ASSERT_ALWAYS((condition), "%s", #condition)

static boolean b_test_near(real64 value, real64 expected) {
  return (boolean)(blaze_numerics_fabsf64(value - expected) <= 1.0e-12);
}

int main(void) {
  static const real64 values[6] = {1, 4, 9, 16, 25, 36};
  real64              out[6];
  real64              scratch[6];
  real64              correlations[4];
  real64              coefficients[3];
  real64              partial[3];
  real64              share;

  CHECK(blaze_series_moving_average(values, 6U, 3U, out) == BMS_SUCCESS);
  CHECK(b_test_near(out[0], 14.0 / 3) && b_test_near(out[3], 77.0 / 3));
  CHECK(blaze_series_moving_average(values, 6U, 7U, out) == BMS_INVALID_ARGUMENT);

  CHECK(blaze_series_exponential_average(values, 6U, 0.5, out) == BMS_SUCCESS);
  CHECK(out[0] == 1 && out[1] == 2.5 && out[2] == 5.75);

  CHECK(blaze_series_difference(values, 6U, 2U, out) == BMS_SUCCESS);
  CHECK(out[0] == 8 && out[3] == 20);

  CHECK(blaze_series_autocorrelation(values, 6U, 3U, correlations, scratch) == BMS_SUCCESS);
  CHECK(correlations[0] == 1 && correlations[1] > correlations[2]);

  /* The autocorrelations of x = 0.6 x' + noise are powers of 0.6. */
  correlations[0] = 1;
  correlations[1] = 0.6;
  correlations[2] = 0.36;
  correlations[3] = 0.216;
  CHECK(blaze_series_autoregression_fit(correlations, 3U, coefficients, partial, &share) == BMS_SUCCESS);
  CHECK(b_test_near(coefficients[0], 0.6) && b_test_near(coefficients[1], 0) && b_test_near(coefficients[2], 0));
  CHECK(b_test_near(partial[0], 0.6) && b_test_near(share, 0.64));

  correlations[1] = 1.5;
  CHECK(blaze_series_autoregression_fit(correlations, 1U, coefficients, NULL, &share) == BMS_NOT_POSITIVE_DEFINITE);

  return 0;
}
