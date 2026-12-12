#include <nexus.h>

#include <blaze.h>

#include "../blaze_processes.h"

#define SCRATCH 256U

#define CHECK(condition) NEXUS_PROGRAM_ASSERT_ALWAYS((condition), "%s", #condition)

static boolean b_test_near(real64 value, real64 expected) {
  return (boolean)(blaze_numerics_fabsf64(value - expected) <= 1.0e-9);
}

static BMatrixNdConstf64 b_test_view(const real64 *elements, uint32 rows, uint32 columns) {
  BMatrixNdConstf64 view;

  CHECK(blaze_matrixndf64_const_view_make(elements, rows, columns, columns, (size_t)rows * columns, &view) == BMS_SUCCESS);

  return view;
}

int main(void) {
  static const real64 one[1]      = {1};
  static const real64 none[1]     = {0};
  static const real64 motion[4]   = {1, 1, 0, 1};
  static const real64 jitter[4]   = {0.01, 0, 0, 0.01};
  static const real64 position[2] = {1, 0};
  static const real64 broken[1]   = {-100};
  real64              workspace[SCRATCH];
  real64              state[2]      = {0, 0};
  real64              covariance[4] = {1e8, 0, 0, 1e8};
  real64              sum           = 0;
  real64              likelihood;
  real64              measurement;
  BMatrixNdConstf64   identity;
  BMatrixNdConstf64   zero;
  BMatrixNdConstf64   move;
  BMatrixNdConstf64   noise;
  BMatrixNdConstf64   look;
  BMatrixNdf64        spread;
  size_t              required;
  uint32              step;

  identity = b_test_view(one, 1U, 1U);
  zero     = b_test_view(none, 1U, 1U);
  CHECK(blaze_matrixndf64_view_make(covariance, 1U, 1U, 1U, 1U, &spread) == BMS_SUCCESS);

  /* A constant seen through unit noise with a flat prior: the estimate is the running mean, its variance 1/n. */
  for (step = 1; step <= 10U; step++) {
    measurement = (real64)(step * step);
    sum += measurement;
    CHECK(blaze_kalman_predict(&identity, &zero, state, &spread, workspace, SCRATCH) == BMS_SUCCESS);
    CHECK(blaze_kalman_update(&identity, &identity, &measurement, state, &spread, workspace, SCRATCH, &likelihood) == BMS_SUCCESS);
    CHECK(blaze_numerics_fabsf64(state[0] - (sum / step)) < 1e-5 && blaze_numerics_fabsf64(covariance[0] - (1.0 / step)) < 1e-7);
    CHECK(likelihood < 0);
  }

  /* Position measured, velocity inferred. */
  move          = b_test_view(motion, 2U, 2U);
  noise         = b_test_view(jitter, 2U, 2U);
  look          = b_test_view(position, 1U, 2U);
  state[0]      = 0;
  state[1]      = 0;
  covariance[0] = 100;
  covariance[1] = 0;
  covariance[2] = 0;
  covariance[3] = 100;
  CHECK(blaze_matrixndf64_view_make(covariance, 2U, 2U, 2U, 4U, &spread) == BMS_SUCCESS);
  CHECK(blaze_kalman_workspace_count_get(2U, 1U, &required) == BMS_SUCCESS && required <= SCRATCH);

  for (step = 1; step <= 30U; step++) {
    measurement = 3.0 * step;
    CHECK(blaze_kalman_predict(&move, &noise, state, &spread, workspace, required) == BMS_SUCCESS);
    CHECK(blaze_kalman_update(&look, &identity, &measurement, state, &spread, workspace, required, NULL) == BMS_SUCCESS);
    CHECK(covariance[1] == covariance[2] && covariance[0] > 0 && covariance[3] > 0);
  }

  CHECK(blaze_numerics_fabsf64(state[0] - 90) < 0.05 && blaze_numerics_fabsf64(state[1] - 3) < 0.02);

  noise       = b_test_view(broken, 1U, 1U);
  measurement = 1;
  state[0]    = 5;
  CHECK(blaze_kalman_update(&look, &noise, &measurement, state, &spread, workspace, required, NULL) == BMS_NOT_POSITIVE_DEFINITE);
  CHECK(state[0] == 5);
  CHECK(blaze_kalman_update(&look, &identity, &measurement, state, &spread, workspace, 3U, NULL) == BMS_WORKSPACE_TOO_SMALL);
  CHECK(blaze_kalman_predict(&identity, &zero, state, &spread, workspace, required) == BMS_SHAPE_MISMATCH);
  CHECK(b_test_near(1, 1));

  return 0;
}
