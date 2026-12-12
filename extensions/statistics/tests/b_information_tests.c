#include <nexus.h>

#include <blaze.h>

#include "../blaze_statistics.h"

#define CHECK(condition) NEXUS_PROGRAM_ASSERT_ALWAYS((condition), "%s", #condition)

static boolean b_test_near(real64 value, real64 expected) {
  return (boolean)(blaze_numerics_fabsf64(value - expected) <= 1.0e-12);
}

int main(void) {
  static const real64 even[4]        = {1, 1, 1, 1};
  static const real64 certain[4]     = {5, 0, 0, 0};
  static const real64 negative[2]    = {1, -1};
  static const real64 independent[4] = {2, 4, 3, 6};
  static const real64 locked[4]      = {7, 0, 0, 7};
  real64              workspace[4];
  real64              value;
  real64              cross;
  real64              entropy;
  BMatrixNdConstf64   joint;

  CHECK(blaze_information_entropy_compute(even, 4U, &value) == BMS_SUCCESS && b_test_near(value, blaze_numerics_logf64(4)));
  CHECK(blaze_information_entropy_compute(certain, 4U, &value) == BMS_SUCCESS && value == 0);
  CHECK(blaze_information_entropy_compute(negative, 2U, &value) == BMS_INVALID_ARGUMENT);
  CHECK(blaze_information_entropy_compute(even, 0, &value) == BMS_INVALID_ARGUMENT);

  /* Cross entropy is the entropy plus the divergence. */
  CHECK(blaze_information_cross_entropy_compute(certain, even, 4U, &cross) == BMS_SUCCESS);
  CHECK(blaze_information_kl_divergence_compute(certain, even, 4U, &value) == BMS_SUCCESS);
  CHECK(blaze_information_entropy_compute(certain, 4U, &entropy) == BMS_SUCCESS && b_test_near(cross, entropy + value));
  CHECK(blaze_information_kl_divergence_compute(even, certain, 4U, &value) == BMS_SUCCESS && value == BLAZE_NUMERICS_INFINITY_F64);
  CHECK(blaze_information_js_divergence_compute(even, certain, 4U, &value) == BMS_SUCCESS && value > 0 && value < blaze_numerics_logf64(2));
  CHECK(blaze_information_js_divergence_compute(even, even, 4U, &value) == BMS_SUCCESS && value == 0);

  CHECK(blaze_matrixndf64_const_view_make(independent, 2U, 2U, 2U, 4U, &joint) == BMS_SUCCESS);
  CHECK(blaze_information_mutual_compute(&joint, workspace, 4U, &value) == BMS_SUCCESS && b_test_near(value, 0));
  CHECK(blaze_matrixndf64_const_view_make(locked, 2U, 2U, 2U, 4U, &joint) == BMS_SUCCESS);
  CHECK(blaze_information_mutual_compute(&joint, workspace, 4U, &value) == BMS_SUCCESS && b_test_near(value, blaze_numerics_logf64(2)));
  CHECK(blaze_information_mutual_compute(&joint, workspace, 3U, &value) == BMS_WORKSPACE_TOO_SMALL);

  return 0;
}
