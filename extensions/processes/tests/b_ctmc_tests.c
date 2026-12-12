#include <nexus.h>

#include <blaze.h>

#include "../blaze_processes.h"

#define CHECK(condition) NEXUS_PROGRAM_ASSERT_ALWAYS((condition), "%s", #condition)

#define B_TEST_WORKSPACE 1024U

static boolean b_test_near(real64 value, real64 expected) {
  return (boolean)(blaze_numerics_fabsf64(value - expected) <= 1.0e-12);
}

/* An on/off switch with rates 1 and 3, whose transient behaviour is known exactly. */
int main(void) {
  static const real64 switching[4] = {-1, 1, 3, -3};
  static const real64 broken[4]    = {-1, 2, 3, -3};
  real64              workspace[B_TEST_WORKSPACE];
  real64              shares[2];
  real64              matrix[4];
  real64              jump[4];
  real64              holding[2];
  real64              spread[2] = {1, 0};
  real64              times[64];
  uint32              states[64];
  uint64              random = 5U;
  size_t              needed;
  size_t              count;
  size_t              index;
  BMatrixNdConstf64   generator;
  BMatrixNdConstf64   wrong;
  BMatrixNdf64        out;
  BMatrixNdf64        embedded;

  CHECK(blaze_semimarkov_workspace_count_get(2U, &needed) == BMS_SUCCESS && needed <= B_TEST_WORKSPACE);
  CHECK(blaze_matrixndf64_const_view_make(switching, 2U, 2U, 2U, 4U, &generator) == BMS_SUCCESS);
  CHECK(blaze_matrixndf64_const_view_make(broken, 2U, 2U, 2U, 4U, &wrong) == BMS_SUCCESS);
  CHECK(blaze_matrixndf64_view_make(matrix, 2U, 2U, 2U, 4U, &out) == BMS_SUCCESS);
  CHECK(blaze_matrixndf64_view_make(jump, 2U, 2U, 2U, 4U, &embedded) == BMS_SUCCESS);

  CHECK(blaze_ctmc_stationary_compute(&wrong, workspace, needed, shares) == BMS_INVALID_ARGUMENT);
  CHECK(blaze_ctmc_stationary_compute(&generator, workspace, needed, shares) == BMS_SUCCESS);
  CHECK(b_test_near(shares[0], 0.75) && b_test_near(shares[1], 0.25));
  CHECK(blaze_ctmc_embedded_compute(&generator, &embedded, holding) == BMS_SUCCESS);
  CHECK(jump[1] == 1 && jump[2] == 1 && jump[0] == 0 && b_test_near(holding[1], 1.0 / 3));

  /* P00(t) = 3/4 + e^(-4t)/4. */
  CHECK(blaze_ctmc_transition_compute(&generator, 0.7, workspace, needed, &out) == BMS_SUCCESS);
  CHECK(b_test_near(matrix[0], 0.75 + (0.25 * blaze_numerics_expf64(-2.8))) && b_test_near(matrix[0] + matrix[1], 1));
  CHECK(blaze_ctmc_distribution_advance(&generator, spread, 0.7, workspace, needed) == BMS_SUCCESS);
  CHECK(b_test_near(spread[0], matrix[0]) && b_test_near(spread[1], matrix[1]));
  CHECK(blaze_ctmc_transition_compute(&generator, 0, workspace, needed, &out) == BMS_SUCCESS && matrix[0] == 1 && matrix[1] == 0);

  CHECK(blaze_ctmc_path_sample(&generator, 0, 10, &random, states, times, 64U, &count) == BMS_SUCCESS && count > 4U);

  for (index = 1; index < count; index++) {
    CHECK(states[index] != states[index - 1U] && times[index] > times[index - 1U] && times[index] <= 10);
  }

  CHECK(blaze_ctmc_path_sample(&generator, 0, 1000, &random, states, times, 8U, &count) == BMS_LIMIT && count == 8U);

  return 0;
}
