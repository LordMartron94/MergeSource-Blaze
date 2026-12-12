#include <nexus.h>

#include <blaze.h>

#include "../blaze_processes.h"

#define B_MDP_ROW_TOLERANCE 1.0e-9

#define B_MDP_NO_ACTION 0xFFFFFFFFU

static boolean b_mdp_model_is_valid(const BMdpModel *model) {
  const BSparseCsrConstf64 *transitions = model->transitions;
  size_t                    pairs;
  uint32                    state;
  uint32                    action;

  if (transitions == NULL || model->rewards == NULL || model->states == 0 || model->actions == 0) {
    return FALSE;
  }

  pairs = (size_t)model->states * model->actions;

  if (pairs != transitions->rows || transitions->columns != model->states || blaze_sparse_csr_validatef64(transitions) != BMS_SUCCESS) {
    return FALSE;
  }

  for (state = 0; state < model->states; state++) {
    uint32 available = 0;

    for (action = 0; action < model->actions; action++) {
      size_t row   = ((size_t)state * model->actions) + action;
      size_t begin = transitions->row_offsets[row];
      size_t end   = transitions->row_offsets[row + 1U];
      real64 total = 0;
      size_t entry;

      if (begin == end) {
        continue;
      }

      for (entry = begin; entry < end; entry++) {
        if (!(transitions->elements[entry] >= 0)) {
          return FALSE;
        }

        total += transitions->elements[entry];
      }

      if (!(blaze_numerics_fabsf64(total - 1) <= B_MDP_ROW_TOLERANCE) || !blaze_numerics_is_finitef64(model->rewards[row])) {
        return FALSE;
      }

      available++;
    }

    if (available == 0) {
      return FALSE;
    }
  }

  return TRUE;
}

/* The value of taking one action in one state: its reward and the discounted values it leads to. */
static real64 b_mdp_action_value_get(const BMdpModel *model, size_t row, real64 discount, const real64 *values) {
  const BSparseCsrConstf64 *transitions = model->transitions;
  size_t                    end         = transitions->row_offsets[row + 1U];
  real64                    ahead       = 0;
  size_t                    entry;

  for (entry = transitions->row_offsets[row]; entry < end; entry++) {
    ahead += transitions->elements[entry] * values[transitions->column_indices[entry]];
  }

  return model->rewards[row] + (discount * ahead);
}

/* The best action of a state and its value; ties keep the lowest action. */
static real64 b_mdp_state_value_maximize(const BMdpModel *model, uint32 state, real64 discount, const real64 *values, uint32 *action) {
  size_t first  = (size_t)state * model->actions;
  real64 best   = 0;
  uint32 chosen = B_MDP_NO_ACTION;
  uint32 index;

  for (index = 0; index < model->actions; index++) {
    real64 value;

    if (model->transitions->row_offsets[first + index] == model->transitions->row_offsets[first + index + 1U]) {
      continue;
    }

    value = b_mdp_action_value_get(model, first + index, discount, values);

    if (chosen == B_MDP_NO_ACTION || value > best) {
      best   = value;
      chosen = index;
    }
  }

  *action = chosen;

  return best;
}

static boolean b_mdp_settings_are_valid(real64 discount, real64 tolerance, uint32 maximum_iterations) {
  return (boolean)(discount >= 0 && discount < 1 && tolerance > 0 && maximum_iterations > 0);
}

/* The sweep change below which every value is within tolerance of its limit. */
static real64 b_mdp_threshold_get(real64 discount, real64 tolerance) {
  return discount > 0 ? tolerance * (1 - discount) / discount : BLAZE_NUMERICS_INFINITY_F64;
}

static boolean b_mdp_values_are_finite(const real64 *values, uint32 states) {
  uint32 state;

  for (state = 0; state < states; state++) {
    if (!blaze_numerics_is_finitef64(values[state])) {
      return FALSE;
    }
  }

  return TRUE;
}

BMathStatus blaze_mdp_values_iterate(const BMdpModel *model, real64 discount, real64 tolerance, uint32 maximum_iterations, real64 *values,
                                     uint32 *policy, BMdpResult *result) {
  real64 threshold;
  uint32 sweep;
  uint32 state;

  NEXUS_PROGRAM_PRECONDITION(model != NULL && values != NULL && policy != NULL && result != NULL, "%s", "decision arguments must not be NULL");

  if (!b_mdp_model_is_valid(model) || !b_mdp_settings_are_valid(discount, tolerance, maximum_iterations) ||
      !b_mdp_values_are_finite(values, model->states)) {
    return BMS_INVALID_ARGUMENT;
  }

  threshold = b_mdp_threshold_get(discount, tolerance);

  for (sweep = 1; sweep <= maximum_iterations; sweep++) {
    real64 change = 0;

    for (state = 0; state < model->states; state++) {
      real64 value = b_mdp_state_value_maximize(model, state, discount, values, &policy[state]);

      change        = blaze_numerics_fmaxf64(change, blaze_numerics_fabsf64(value - values[state]));
      values[state] = value;
    }

    result->iterations = sweep;
    result->residual   = change;

    if (change <= threshold) {
      /* Act greedily on the final values, not on the ones seen during the last sweep. */
      for (state = 0; state < model->states; state++) {
        (void)b_mdp_state_value_maximize(model, state, discount, values, &policy[state]);
      }

      return BMS_SUCCESS;
    }
  }

  return BMS_LIMIT;
}

/* Gauss-Seidel sweeps of a fixed policy until the change is below threshold. */
static BMathStatus b_mdp_policy_sweep_run(const BMdpModel *model, real64 discount, const uint32 *policy, real64 threshold, uint32 maximum_iterations,
                                          real64 *values, BMdpResult *result) {
  uint32 sweep;
  uint32 state;

  for (sweep = 1; sweep <= maximum_iterations; sweep++) {
    real64 change = 0;

    for (state = 0; state < model->states; state++) {
      real64 value = b_mdp_action_value_get(model, ((size_t)state * model->actions) + policy[state], discount, values);

      change        = blaze_numerics_fmaxf64(change, blaze_numerics_fabsf64(value - values[state]));
      values[state] = value;
    }

    result->iterations = sweep;
    result->residual   = change;

    if (change <= threshold) {
      return BMS_SUCCESS;
    }
  }

  return BMS_LIMIT;
}

BMathStatus blaze_mdp_policy_evaluate(const BMdpModel *model, real64 discount, const uint32 *policy, real64 tolerance, uint32 maximum_iterations,
                                      real64 *values, BMdpResult *result) {
  uint32 state;

  NEXUS_PROGRAM_PRECONDITION(model != NULL && policy != NULL && values != NULL && result != NULL, "%s", "decision arguments must not be NULL");

  if (!b_mdp_model_is_valid(model) || !b_mdp_settings_are_valid(discount, tolerance, maximum_iterations) ||
      !b_mdp_values_are_finite(values, model->states)) {
    return BMS_INVALID_ARGUMENT;
  }

  for (state = 0; state < model->states; state++) {
    size_t row;

    if (policy[state] >= model->actions) {
      return BMS_INVALID_ARGUMENT;
    }

    row = ((size_t)state * model->actions) + policy[state];

    if (model->transitions->row_offsets[row] == model->transitions->row_offsets[row + 1U]) {
      return BMS_INVALID_ARGUMENT;
    }
  }

  return b_mdp_policy_sweep_run(model, discount, policy, b_mdp_threshold_get(discount, tolerance), maximum_iterations, values, result);
}

BMathStatus blaze_mdp_policy_iterate(const BMdpModel *model, real64 discount, real64 tolerance, uint32 maximum_iterations, real64 *values,
                                     uint32 *policy, BMdpResult *result) {
  BMdpResult sweeps;
  real64     threshold;
  uint32     round;
  uint32     state;

  NEXUS_PROGRAM_PRECONDITION(model != NULL && values != NULL && policy != NULL && result != NULL, "%s", "decision arguments must not be NULL");

  if (!b_mdp_model_is_valid(model) || !b_mdp_settings_are_valid(discount, tolerance, maximum_iterations) ||
      !b_mdp_values_are_finite(values, model->states)) {
    return BMS_INVALID_ARGUMENT;
  }

  threshold = b_mdp_threshold_get(discount, tolerance);

  for (state = 0; state < model->states; state++) {
    (void)b_mdp_state_value_maximize(model, state, discount, values, &policy[state]);
  }

  for (round = 1; round <= maximum_iterations; round++) {
    BMathStatus status  = b_mdp_policy_sweep_run(model, discount, policy, threshold, maximum_iterations, values, &sweeps);
    uint32      changed = 0;

    result->iterations = round;
    result->residual   = sweeps.residual;

    if (status != BMS_SUCCESS) {
      return status;
    }

    for (state = 0; state < model->states; state++) {
      uint32 action;
      real64 best    = b_mdp_state_value_maximize(model, state, discount, values, &action);
      real64 current = b_mdp_action_value_get(model, ((size_t)state * model->actions) + policy[state], discount, values);

      /* Only a real improvement changes the action, or equal actions could alternate for ever. */
      if (best > current + tolerance) {
        policy[state] = action;
        changed++;
      }
    }

    if (changed == 0) {
      return BMS_SUCCESS;
    }
  }

  return BMS_LIMIT;
}

BMathStatus blaze_mdp_horizon_solve(const BMdpModel *model, real64 discount, uint32 horizon, const real64 *terminal, real64 *values, uint32 *policies,
                                    real64 *workspace) {
  real64 *ahead   = values;
  real64 *current = workspace;
  uint32  step;
  uint32  state;

  NEXUS_PROGRAM_PRECONDITION(model != NULL && values != NULL && policies != NULL && workspace != NULL, "%s", "decision arguments must not be NULL");

  if (!b_mdp_model_is_valid(model) || !(discount >= 0 && discount <= 1) || horizon == 0 ||
      (terminal != NULL && !b_mdp_values_are_finite(terminal, model->states))) {
    return BMS_INVALID_ARGUMENT;
  }

  /* Start on the buffer that leaves the result in values after horizon swaps. */
  if (horizon % 2U != 0) {
    ahead   = workspace;
    current = values;
  }

  for (state = 0; state < model->states; state++) {
    ahead[state] = terminal != NULL ? terminal[state] : 0;
  }

  for (step = horizon; step > 0; step--) {
    uint32 *policy = policies + ((size_t)(step - 1U) * model->states);
    real64 *swap;

    for (state = 0; state < model->states; state++) {
      current[state] = b_mdp_state_value_maximize(model, state, discount, ahead, &policy[state]);
    }

    swap    = ahead;
    ahead   = current;
    current = swap;
  }

  return BMS_SUCCESS;
}
