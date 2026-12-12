#include <nexus.h>

#include <blaze.h>

#include "../blaze_processes.h"

#define CHECK(condition) NEXUS_PROGRAM_ASSERT_ALWAYS((condition), "%s", #condition)

static boolean b_test_near(real64 value, real64 expected) {
  return (boolean)(blaze_numerics_fabsf64(value - expected) <= 1.0e-8);
}

/*
Two states. In state 0: stay for 1, or move to state 1 for nothing. State 1 only
stays, for 2. With discount 0.9 moving is worth 18 and staying 10.
*/
int main(void) {
  static const real64 elements[3] = {1, 1, 1};
  static const uint32 columns[3]  = {0, 1U, 1U};
  static const size_t offsets[5]  = {0, 1U, 2U, 3U, 3U};
  static const real64 rewards[4]  = {1, 0, 2, 100};
  BSparseCsrConstf64  transitions;
  BMdpModel           model;
  BMdpResult          result;
  real64              values[2] = {0, 0};
  real64              workspace[2];
  uint32              policy[2];
  uint32              plan[6];

  transitions.elements            = elements;
  transitions.column_indices      = columns;
  transitions.row_offsets         = offsets;
  transitions.rows                = 4U;
  transitions.columns             = 2U;
  transitions.entries             = 3U;
  transitions.row_offset_capacity = 5U;
  transitions.entry_capacity      = 3U;
  model.transitions               = &transitions;
  model.rewards                   = rewards;
  model.states                    = 2U;
  model.actions                   = 2U;

  CHECK(blaze_mdp_values_iterate(&model, 0.9, 1.0e-9, 1000U, values, policy, &result) == BMS_SUCCESS);
  CHECK(b_test_near(values[0], 18) && b_test_near(values[1], 20) && policy[0] == 1U && policy[1] == 0);
  /* Starting from the answer needs only a sweep or two. */
  CHECK(blaze_mdp_values_iterate(&model, 0.9, 1.0e-6, 2U, values, policy, &result) == BMS_SUCCESS);

  values[0] = 0;
  values[1] = 0;
  CHECK(blaze_mdp_values_iterate(&model, 0.9, 1.0e-9, 3U, values, policy, &result) == BMS_LIMIT && result.iterations == 3U);
  CHECK(blaze_mdp_policy_iterate(&model, 0.9, 1.0e-10, 1000U, values, policy, &result) == BMS_SUCCESS);
  CHECK(b_test_near(values[0], 18) && policy[0] == 1U && result.iterations <= 3U);

  policy[0] = 0;
  CHECK(blaze_mdp_policy_evaluate(&model, 0.9, policy, 1.0e-10, 1000U, values, &result) == BMS_SUCCESS && b_test_near(values[0], 10));
  policy[1] = 1U;
  CHECK(blaze_mdp_policy_evaluate(&model, 0.9, policy, 1.0e-10, 1000U, values, &result) == BMS_INVALID_ARGUMENT);
  CHECK(blaze_mdp_values_iterate(&model, 1, 1.0e-9, 10U, values, policy, &result) == BMS_INVALID_ARGUMENT);

  /* With two steps to go staying is better at the end, moving at the start: 0 + 2 + 2 against 1 + 1 + 1. */
  CHECK(blaze_mdp_horizon_solve(&model, 1, 3U, NULL, values, plan, workspace) == BMS_SUCCESS);
  CHECK(values[0] == 4 && values[1] == 6 && plan[0] == 1U && plan[4] == 0);

  return 0;
}
