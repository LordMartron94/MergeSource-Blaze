#include <nexus.h>

#include <blaze.h>

#include "../blaze_optimization.h"

#define CITIES 24U

#define CHECK(condition) NEXUS_PROGRAM_ASSERT_ALWAYS((condition), "%s", #condition)

/* Cities on a circle, visited in the order the state holds: the best tour goes round. */
typedef struct BTestMove {
  uint32 first;
  uint32 last;
} BTestMove;

static real64 b_test_distance(uint32 first, uint32 second) {
  real64 difference = BLAZE_NUMERICS_TAU_F64 * ((real64)first - (real64)second) / CITIES;

  return 2 * blaze_numerics_fabsf64(blaze_numerics_sinf64(0.5 * difference));
}

/* Reversing a stretch of the tour changes only its two ends. */
static real64 b_test_propose(const void *state, void *move, real64 temperature, uint64 *random, void *user_data) {
  const uint32 *tour   = (const uint32 *)state;
  BTestMove    *change = (BTestMove *)move;
  uint32        first  = (uint32)(nexus_random_splitmix64_next(random) % (CITIES - 1U));
  uint32        last   = first + 1U + (uint32)(nexus_random_splitmix64_next(random) % (CITIES - 1U - first));
  uint32        before = tour[(first + CITIES - 1U) % CITIES];
  uint32        after  = tour[(last + 1U) % CITIES];

  (void)temperature;
  (void)user_data;
  change->first = first;
  change->last  = last;

  if (first == 0 && last == CITIES - 1U) {
    return 0;
  }

  return b_test_distance(before, tour[last]) + b_test_distance(tour[first], after) - b_test_distance(before, tour[first]) -
         b_test_distance(tour[last], after);
}

static void b_test_apply(void *state, const void *move, void *user_data) {
  uint32          *tour   = (uint32 *)state;
  const BTestMove *change = (const BTestMove *)move;
  uint32           first  = change->first;
  uint32           last   = change->last;

  (void)user_data;

  for (; first < last; first++, last--) {
    uint32 held = tour[first];

    tour[first] = tour[last];
    tour[last]  = held;
  }
}

static real64 b_test_length(const uint32 *tour) {
  real64 length = 0;
  uint32 index;

  for (index = 0; index < CITIES; index++) {
    length += b_test_distance(tour[index], tour[(index + 1U) % CITIES]);
  }

  return length;
}

int main(void) {
  BAnnealingProblem problem = {b_test_propose, b_test_apply, NULL, 0};
  BAnnealingOptions options = {2, 0.001, 200000U, 4U};
  BAnnealingResult  result;
  BAnnealingResult  again;
  BTestMove         move;
  uint32            tour[CITIES];
  uint32            best[CITIES];
  uint32            index;
  real64            start;

  problem.state_size = NEXUS_SIZEOF(tour);

  for (index = 0; index < CITIES; index++) {
    tour[index] = (index * 7U) % CITIES;
  }

  start = b_test_length(tour);
  CHECK(blaze_annealing_minimize(&problem, &options, tour, start, best, &move, &result) == BMS_SUCCESS);
  CHECK(blaze_numerics_fabsf64(b_test_length(best) - result.best_energy) < 1e-9);
  CHECK(blaze_numerics_fabsf64(b_test_length(tour) - result.energy) < 1e-9);
  CHECK(blaze_numerics_fabsf64(result.best_energy - (CITIES * b_test_distance(0, 1U))) < 1e-9);
  CHECK(result.accepted > 0 && result.best_energy <= result.energy && result.best_energy < start);

  /* The same seed retraces the same walk. */
  for (index = 0; index < CITIES; index++) {
    tour[index] = (index * 7U) % CITIES;
  }

  CHECK(blaze_annealing_minimize(&problem, &options, tour, start, best, &move, &again) == BMS_SUCCESS);
  CHECK(again.energy == result.energy && again.accepted == result.accepted);
  options.final_temperature = 0;
  CHECK(blaze_annealing_minimize(&problem, &options, tour, start, best, &move, &again) == BMS_INVALID_ARGUMENT);

  return 0;
}
