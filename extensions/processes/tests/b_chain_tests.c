#include <nexus.h>

#include <blaze.h>

#include "../blaze_processes.h"

#define CHECK(condition) NEXUS_PROGRAM_ASSERT_ALWAYS((condition), "%s", #condition)

#define B_TEST_WORKSPACE 1024U

static boolean b_test_near(real64 value, real64 expected) {
  return (boolean)(blaze_numerics_fabsf64(value - expected) <= 1.0e-12);
}

/* A walk on 0..4 that stops at both ends: the gambler's ruin. */
static void b_test_absorption(void) {
  static const real64 walk[25] = {1, 0, 0, 0, 0, 0.5, 0, 0.5, 0, 0, 0, 0.5, 0, 0.5, 0, 0, 0, 0.5, 0, 0.5, 0, 0, 0, 0, 1};
  real64              workspace[B_TEST_WORKSPACE];
  real64              ends[15];
  real64              steps[5];
  real64              probabilities[5];
  uint32              classes[5];
  uint32              periods[5];
  uint32              count;
  boolean             closed[5];
  boolean             targets[5] = {TRUE, FALSE, FALSE, FALSE, FALSE};
  size_t              needed;
  BMatrixNdConstf64   chain;
  BMatrixNdf64        out;

  CHECK(blaze_chain_workspace_count_get(5U, &needed) == BMS_SUCCESS && needed <= B_TEST_WORKSPACE);
  CHECK(blaze_matrixndf64_const_view_make(walk, 5U, 5U, 5U, 25U, &chain) == BMS_SUCCESS);
  CHECK(blaze_chain_classes_compute(&chain, workspace, needed, classes, closed, periods, &count) == BMS_SUCCESS);
  CHECK(count == 3U && classes[0] == 0 && classes[1] == 1U && classes[3] == 1U && classes[4] == 2U);
  CHECK(closed[0] && !closed[1] && closed[2] && periods[0] == 1U && periods[1] == 2U);
  CHECK(blaze_matrixndf64_view_make(ends, 5U, 3U, 3U, 15U, &out) == BMS_SUCCESS);
  CHECK(blaze_chain_absorption_compute(&chain, classes, closed, count, workspace, needed, &out, steps) == BMS_SUCCESS);
  CHECK(b_test_near(ends[3], 0.75) && b_test_near(ends[5], 0.25) && ends[4] == 0 && b_test_near(ends[6], 0.5));
  CHECK(b_test_near(steps[1], 3) && b_test_near(steps[2], 4) && steps[0] == 0);
  CHECK(blaze_chain_hitting_compute(&chain, targets, workspace, needed, probabilities, steps) == BMS_SUCCESS);
  CHECK(b_test_near(probabilities[1], 0.75) && probabilities[4] == 0 && steps[1] == BLAZE_NUMERICS_INFINITY_F64 && steps[0] == 0);
  CHECK(blaze_chain_stationary_compute(&chain, workspace, needed, probabilities) == BMS_SINGULAR);
  CHECK(blaze_chain_stationary_compute(&chain, workspace, needed - 1U, probabilities) == BMS_WORKSPACE_TOO_SMALL);
}

/* Weather with a transient state: reversible on its closed class. */
static void b_test_irreducible(void) {
  static const real64 weather[4] = {0.9, 0.1, 0.5, 0.5};
  static const real64 broken[4]  = {0.9, 0.2, 0.5, 0.5};
  real64              workspace[B_TEST_WORKSPACE];
  real64              stationary[2];
  real64              times[4];
  real64              reversed[4];
  real64              eigenvalues[2];
  real64              spread[2] = {1, 0};
  real64              kemeny;
  real64              imbalance;
  real64              relaxation;
  size_t              needed;
  BMatrixNdConstf64   chain;
  BMatrixNdConstf64   wrong;
  BMatrixNdf64        out;

  CHECK(blaze_chain_workspace_count_get(2U, &needed) == BMS_SUCCESS && needed <= B_TEST_WORKSPACE);
  CHECK(blaze_matrixndf64_const_view_make(weather, 2U, 2U, 2U, 4U, &chain) == BMS_SUCCESS);
  CHECK(blaze_matrixndf64_const_view_make(broken, 2U, 2U, 2U, 4U, &wrong) == BMS_SUCCESS);
  CHECK(blaze_chain_stationary_compute(&wrong, workspace, needed, stationary) == BMS_INVALID_ARGUMENT);
  CHECK(blaze_chain_stationary_compute(&chain, workspace, needed, stationary) == BMS_SUCCESS);
  CHECK(b_test_near(stationary[0], 5.0 / 6) && b_test_near(stationary[1], 1.0 / 6));
  CHECK(blaze_matrixndf64_view_make(times, 2U, 2U, 2U, 4U, &out) == BMS_SUCCESS);
  CHECK(blaze_chain_passage_compute(&chain, workspace, needed, &out, &kemeny) == BMS_SUCCESS);
  CHECK(b_test_near(times[0], 1.2) && b_test_near(times[1], 10) && b_test_near(times[2], 2) && b_test_near(times[3], 6));
  CHECK(b_test_near(kemeny, 10.0 / 6));
  CHECK(blaze_matrixndf64_view_make(reversed, 2U, 2U, 2U, 4U, &out) == BMS_SUCCESS);
  CHECK(blaze_chain_reversal_compute(&chain, stationary, &out, &imbalance) == BMS_SUCCESS && imbalance < 1.0e-15);
  CHECK(b_test_near(reversed[0], 0.9) && b_test_near(reversed[1], 0.1));
  CHECK(blaze_chain_spectrum_compute(&chain, stationary, workspace, needed, eigenvalues, &relaxation) == BMS_SUCCESS);
  CHECK(b_test_near(eigenvalues[0], 1) && b_test_near(eigenvalues[1], 0.4) && b_test_near(relaxation, 1 / 0.6));
  CHECK(blaze_chain_distribution_advance(&chain, spread, 2U, workspace) == BMS_SUCCESS && b_test_near(spread[0], 0.86));
}

int main(void) {
  b_test_absorption();
  b_test_irreducible();

  return 0;
}
