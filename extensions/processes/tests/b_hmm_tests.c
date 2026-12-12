#include <nexus.h>

#include <blaze.h>

#include "../blaze_processes.h"

#define STATES  3U
#define STEPS   6U
#define PATHS   729U
#define SYMBOLS 2U
#define SCRATCH 4096U

#define CHECK(condition) NEXUS_PROGRAM_ASSERT_ALWAYS((condition), "%s", #condition)

static const real64 b_test_initial[STATES]             = {0.5, 0.3, 0.2};
static const real64 b_test_transition[STATES * STATES] = {0.7, 0.2, 0.1, 0.1, 0.8, 0.1, 0.3, 0.3, 0.4};
static real64       b_test_scratch[SCRATCH];

static boolean b_test_near(real64 value, real64 expected) {
  return (boolean)(blaze_numerics_fabsf64(value - expected) <= 1.0e-10 * blaze_numerics_fmaxf64(1, blaze_numerics_fabsf64(expected)));
}

/* Every pass is checked against the sum or maximum over all 729 state paths. */
static void b_test_enumeration(void) {
  real64            logs[STEPS * STATES];
  real64            posteriors[STEPS * STATES];
  real64            expected_posteriors[STEPS * STATES] = {0};
  real64            counts[STATES * STATES]             = {0};
  real64            expected_counts[STATES * STATES]    = {0};
  uint32            path[STEPS];
  uint32            best_path[STEPS];
  real64            total = 0;
  real64            best  = 0;
  real64            likelihood;
  real64            probability;
  BMatrixNdConstf64 transition;
  BMatrixNdConstf64 emissions;
  BMatrixNdf64      view;
  uint32            code;
  uint32            step;
  uint32            state;
  uint64            random = 3U;

  for (step = 0; step < STEPS * STATES; step++) {
    /* Far below the range of exp, so that only the scaled passes survive. */
    logs[step] = -800 - (5 * nexus_random_real64_from_uint64(nexus_random_splitmix64_next(&random)));
  }

  for (code = 0; code < PATHS; code++) {
    uint32 rest   = code;
    real64 weight = 0;

    for (step = 0; step < STEPS; step++) {
      path[step] = rest % STATES;
      rest /= STATES;
      weight += logs[(step * STATES) + path[step]] + 800;
    }

    weight = blaze_numerics_expf64(weight) * b_test_initial[path[0]];

    for (step = 1; step < STEPS; step++) {
      weight *= b_test_transition[(path[step - 1U] * STATES) + path[step]];
    }

    total += weight;

    for (step = 0; step < STEPS; step++) {
      expected_posteriors[(step * STATES) + path[step]] += weight;

      if (step > 0) {
        expected_counts[(path[step - 1U] * STATES) + path[step]] += weight;
      }
    }

    if (weight > best) {
      best = weight;
      nexus_memory_bytes_copy(path, best_path, NEXUS_SIZEOF(path));
    }
  }

  CHECK(blaze_matrixndf64_const_view_make(b_test_transition, STATES, STATES, STATES, (size_t)STATES * STATES, &transition) == BMS_SUCCESS);
  CHECK(blaze_matrixndf64_const_view_make(logs, STEPS, STATES, STATES, (size_t)STEPS * STATES, &emissions) == BMS_SUCCESS);
  CHECK(blaze_matrixndf64_view_make(posteriors, STEPS, STATES, STATES, (size_t)STEPS * STATES, &view) == BMS_SUCCESS);

  CHECK(blaze_hmm_smooth(b_test_initial, &transition, &emissions, &view, counts, b_test_scratch, SCRATCH, &likelihood) == BMS_SUCCESS);
  CHECK(b_test_near(likelihood, blaze_numerics_logf64(total) - (800.0 * STEPS)));

  for (step = 0; step < STEPS * STATES; step++) {
    CHECK(b_test_near(posteriors[step], expected_posteriors[step] / total));
  }

  for (state = 0; state < STATES * STATES; state++) {
    CHECK(b_test_near(counts[state], expected_counts[state] / total));
  }

  CHECK(blaze_hmm_decode(b_test_initial, &transition, &emissions, path, b_test_scratch, SCRATCH, &probability) == BMS_SUCCESS);
  CHECK(b_test_near(probability, blaze_numerics_logf64(best) - (800.0 * STEPS)));
  CHECK(nexus_memory_bytes_equal(path, best_path, NEXUS_SIZEOF(path)));

  /* A step no state can emit. */
  for (state = 0; state < STATES; state++) {
    logs[(2U * STATES) + state] = -BLAZE_NUMERICS_INFINITY_F64;
  }

  CHECK(blaze_hmm_smooth(b_test_initial, &transition, &emissions, NULL, NULL, b_test_scratch, SCRATCH, &likelihood) == BMS_NONFINITE);
  CHECK(blaze_hmm_decode(b_test_initial, &transition, &emissions, path, b_test_scratch, SCRATCH, &probability) == BMS_NONFINITE);
  logs[0] = BLAZE_NUMERICS_NAN_F64;
  CHECK(blaze_hmm_decode(b_test_initial, &transition, &emissions, path, b_test_scratch, SCRATCH, &probability) == BMS_INVALID_ARGUMENT);
}

/* Fitting recovers two states that emit differently and persist. */
static void b_test_fit(void) {
  static uint32       symbols[2000];
  static const size_t lengths[2]            = {1200U, 800U};
  real64              initial[2]            = {0.6, 0.4};
  real64              transition[4]         = {0.6, 0.4, 0.3, 0.7};
  real64              emission[2 * SYMBOLS] = {0.7, 0.3, 0.4, 0.6};
  static real64       workspace[20000];
  BMatrixNdf64        moves;
  BMatrixNdf64        emits;
  BHmmResult          result;
  BHmmResult          first;
  size_t              required;
  uint64              random = 17U;
  uint32              state  = 0;
  size_t              step;

  for (step = 0; step < 2000U; step++) {
    if (nexus_random_real64_from_uint64(nexus_random_splitmix64_next(&random)) < 0.05) {
      state = 1U - state;
    }

    symbols[step] = nexus_random_real64_from_uint64(nexus_random_splitmix64_next(&random)) < (state == 0U ? 0.9 : 0.15) ? 0U : 1U;
  }

  CHECK(blaze_matrixndf64_view_make(transition, 2U, 2U, 2U, 4U, &moves) == BMS_SUCCESS);
  CHECK(blaze_matrixndf64_view_make(emission, 2U, SYMBOLS, SYMBOLS, 4U, &emits) == BMS_SUCCESS);
  CHECK(blaze_hmm_workspace_count_get(1200U, 2U, SYMBOLS, &required) == BMS_SUCCESS && required <= 20000U);
  CHECK(blaze_hmm_fit(symbols, lengths, 2U, 0, 1U, initial, &moves, &emits, workspace, required, &first) == BMS_LIMIT);
  CHECK(blaze_hmm_fit(symbols, lengths, 2U, 1e-9, 500U, initial, &moves, &emits, workspace, required, &result) == BMS_SUCCESS);
  CHECK(result.log_likelihood > first.log_likelihood);
  CHECK(emission[0] > 0.85 && emission[2] < 0.2 && transition[1] < 0.09 && transition[2] < 0.09);
  CHECK(b_test_near(transition[0] + transition[1], 1) && b_test_near(emission[2] + emission[3], 1));
  CHECK(blaze_hmm_fit(symbols, lengths, 2U, 1e-9, 5U, initial, &moves, &emits, workspace, 10U, &result) == BMS_WORKSPACE_TOO_SMALL);
  symbols[7] = SYMBOLS;
  CHECK(blaze_hmm_fit(symbols, lengths, 2U, 1e-9, 5U, initial, &moves, &emits, workspace, required, &result) == BMS_INVALID_ARGUMENT);
}

int main(void) {
  b_test_enumeration();
  b_test_fit();

  return 0;
}
