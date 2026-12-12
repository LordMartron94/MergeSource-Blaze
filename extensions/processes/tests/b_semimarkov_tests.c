#include <nexus.h>

#include <blaze.h>

#include "../blaze_processes.h"

#define CHECK(condition) NEXUS_PROGRAM_ASSERT_ALWAYS((condition), "%s", #condition)

#define B_TEST_WORKSPACE 1024U

static boolean b_test_near(real64 value, real64 expected) {
  return (boolean)(blaze_numerics_fabsf64(value - expected) <= 1.0e-12);
}

/* Two states that alternate: the share of time follows the stays. */
int main(void) {
  static const real64 flip[4]    = {0, 1, 1, 0};
  static const real64 stays[4]   = {1, 0, 0, 1}; /* one step in 0, two in 1 */
  static const real64 holding[2] = {1, 3};
  real64              workspace[B_TEST_WORKSPACE];
  real64              shares[2];
  real64              probabilities[2];
  real64              times[2];
  real64              start[2] = {1, 0};
  real64              history[10];
  boolean             targets[2] = {FALSE, TRUE};
  size_t              needed;
  BMatrixNdConstf64   chain;
  BMatrixNdConstf64   sojourn;
  BMatrixNdf64        occupancy;

  CHECK(blaze_semimarkov_workspace_count_get(2U, &needed) == BMS_SUCCESS && needed <= B_TEST_WORKSPACE);
  CHECK(blaze_matrixndf64_const_view_make(flip, 2U, 2U, 2U, 4U, &chain) == BMS_SUCCESS);
  CHECK(blaze_semimarkov_stationary_compute(&chain, holding, workspace, needed, shares) == BMS_SUCCESS);
  CHECK(b_test_near(shares[0], 0.25) && b_test_near(shares[1], 0.75));
  CHECK(blaze_semimarkov_hitting_compute(&chain, holding, targets, workspace, needed, probabilities, times) == BMS_SUCCESS);
  CHECK(probabilities[0] == 1 && b_test_near(times[0], 1) && times[1] == 0);

  CHECK(blaze_matrixndf64_const_view_make(stays, 2U, 2U, 2U, 4U, &sojourn) == BMS_SUCCESS);
  CHECK(blaze_matrixndf64_view_make(history, 5U, 2U, 2U, 10U, &occupancy) == BMS_SUCCESS);
  CHECK(blaze_semimarkov_occupancy_compute(&chain, &sojourn, start, 4U, workspace, needed, &occupancy) == BMS_SUCCESS);
  /* 0 1 1 0 1 */
  CHECK(history[0] == 1 && history[3] == 1 && history[5] == 1 && history[6] == 1 && history[9] == 1);
  CHECK(blaze_semimarkov_occupancy_compute(&chain, &sojourn, start, 4U, workspace, 3U, &occupancy) == BMS_WORKSPACE_TOO_SMALL);

  return 0;
}
