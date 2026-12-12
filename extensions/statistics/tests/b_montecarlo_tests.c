#include <nexus.h>

#include <blaze.h>

#include "../blaze_statistics.h"

#define SAMPLES 20000U

#define CHECK(condition) NEXUS_PROGRAM_ASSERT_ALWAYS((condition), "%s", #condition)

/* x^2 + y^2, whose integral over [0, 1]^2 is 2/3. */
static real64 b_test_bowl(const real64 *point, size_t dimension, void *user_data) {
  (void)dimension;
  (void)user_data;

  return (point[0] * point[0]) + (point[1] * point[1]);
}

/* A normal pair: means 3 and -1, deviations 2 and 0.5, correlation 0.6. */
static real64 b_test_normal_density(const real64 *point, size_t dimension, void *user_data) {
  real64 first  = (point[0] - 3) / 2;
  real64 second = (point[1] + 1) / 0.5;

  (void)dimension;
  (void)user_data;

  return -((first * first) - (2 * 0.6 * first * second) + (second * second)) / (2 * (1 - (0.6 * 0.6)));
}

/* Uniform on the positive half line weighted by exp(-x): outside it the density is zero. */
static real64 b_test_half_line(const real64 *point, size_t dimension, void *user_data) {
  (void)dimension;
  (void)user_data;

  return point[0] < 0 ? -BLAZE_NUMERICS_INFINITY_F64 : -point[0];
}

int main(void) {
  static real64       samples[(size_t)SAMPLES * 2U];
  static const real64 lower[2]  = {0, 0};
  static const real64 upper[2]  = {1, 1};
  static const real64 start[2]  = {0, 0};
  static const real64 scales[2] = {1, 1};
  real64              workspace[6];
  real64              value;
  real64              error;
  real64              again;
  real64              acceptance;
  real64              mean[2]    = {0, 0};
  real64              moments[3] = {0, 0, 0};
  BMatrixNdf64        view;
  size_t              row;

  CHECK(blaze_montecarlo_integral_estimate(b_test_bowl, NULL, lower, upper, 2U, 100000U, 1U, workspace, &value, &error) == BMS_SUCCESS);
  CHECK(error > 0 && error < 0.003 && blaze_numerics_fabsf64(value - (2.0 / 3.0)) < 5 * error);
  CHECK(blaze_montecarlo_integral_estimate(b_test_bowl, NULL, lower, upper, 2U, 100000U, 1U, workspace, &again, &error) == BMS_SUCCESS);
  CHECK(again == value);
  /* The box is inverted on purpose. */
  CHECK(blaze_montecarlo_integral_estimate(b_test_bowl, NULL, upper, lower, 2U, 100U, 1U, workspace, &value, /* NOLINT */
                                           &error) == BMS_INVALID_ARGUMENT);

  CHECK(blaze_matrixndf64_view_make(samples, SAMPLES, 2U, 2U, (size_t)SAMPLES * 2U, &view) == BMS_SUCCESS);
  CHECK(blaze_montecarlo_metropolis_sample(b_test_normal_density, NULL, start, scales, 2U, 4000U, 10U, 5U, &view, workspace, &acceptance) ==
        BMS_SUCCESS);
  CHECK(acceptance > 0.1 && acceptance < 0.45);

  for (row = 0; row < SAMPLES; row++) {
    mean[0] += samples[row * 2U] / SAMPLES;
    mean[1] += samples[(row * 2U) + 1U] / SAMPLES;
  }

  for (row = 0; row < SAMPLES; row++) {
    real64 first  = samples[row * 2U] - mean[0];
    real64 second = samples[(row * 2U) + 1U] - mean[1];

    moments[0] += first * first / SAMPLES;
    moments[1] += second * second / SAMPLES;
    moments[2] += first * second / SAMPLES;
  }

  CHECK(blaze_numerics_fabsf64(mean[0] - 3) < 0.1 && blaze_numerics_fabsf64(mean[1] + 1) < 0.03);
  CHECK(blaze_numerics_fabsf64(moments[0] - 4) < 0.3 && blaze_numerics_fabsf64(moments[1] - 0.25) < 0.02);
  CHECK(blaze_numerics_fabsf64(moments[2] - 0.6) < 0.06);

  view.columns    = 1U;
  view.row_stride = 1U;
  CHECK(blaze_montecarlo_metropolis_sample(b_test_half_line, NULL, start, scales, 1U, 2000U, 10U, 9U, &view, workspace, &acceptance) == BMS_SUCCESS);
  value = 0;

  for (row = 0; row < SAMPLES; row++) {
    CHECK(samples[row] >= 0);
    value += samples[row] / SAMPLES;
  }

  CHECK(blaze_numerics_fabsf64(value - 1) < 0.05);
  CHECK(blaze_montecarlo_metropolis_sample(b_test_half_line, NULL, start, scales, 2U, 0, 1U, 9U, &view, workspace, &acceptance) ==
        BMS_SHAPE_MISMATCH);

  {
    static const real64 outside[1] = {-1};

    CHECK(blaze_montecarlo_metropolis_sample(b_test_half_line, NULL, outside, scales, 1U, 0, 1U, 9U, &view, workspace, &acceptance) == BMS_NONFINITE);
  }

  return 0;
}
