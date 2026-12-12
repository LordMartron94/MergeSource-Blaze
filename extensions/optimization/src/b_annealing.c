#include <nexus.h>

#include <blaze.h>

#include "../blaze_optimization.h"

BMathStatus blaze_annealing_minimize(const BAnnealingProblem *problem, const BAnnealingOptions *options, void *state, real64 initial_energy,
                                     void *best_state, void *move, BAnnealingResult *out_result) {
  real64 temperature;
  real64 cooling;
  real64 energy;
  real64 best;
  uint64 random;
  size_t accepted = 0;
  size_t iteration;

  NEXUS_PROGRAM_PRECONDITION(problem != NULL && problem->propose != NULL && problem->apply != NULL && options != NULL && state != NULL &&
                                 best_state != NULL && move != NULL && out_result != NULL,
                             "%s", "annealing arguments must not be NULL");

  if (problem->state_size == 0 || !(options->final_temperature > 0) || !(options->initial_temperature >= options->final_temperature) ||
      !blaze_numerics_is_finitef64(options->initial_temperature) || !blaze_numerics_is_finitef64(initial_energy)) {
    return BMS_INVALID_ARGUMENT;
  }

  temperature = options->initial_temperature;
  cooling     = options->iterations > 1U
                    ? blaze_numerics_powf64(options->final_temperature / options->initial_temperature, 1.0 / (real64)(options->iterations - 1U))
                    : 1;
  energy      = initial_energy;
  best        = initial_energy;
  random      = options->seed;
  nexus_memory_bytes_copy(state, best_state, problem->state_size);

  for (iteration = 0; iteration < options->iterations; iteration++, temperature *= cooling) {
    real64 change = problem->propose(state, move, temperature, &random, problem->user_data);

    if (blaze_numerics_is_nanf64(change)) {
      return BMS_NONFINITE;
    }

    /* The draw and the exponential are only needed for uphill moves. */
    if (change > 0 && !(nexus_random_real64_from_uint64(nexus_random_splitmix64_next(&random)) < blaze_numerics_expf64(-change / temperature))) {
      continue;
    }

    problem->apply(state, move, problem->user_data);
    energy += change;
    accepted++;

    if (energy < best) {
      best = energy;
      nexus_memory_bytes_copy(state, best_state, problem->state_size);
    }
  }

  out_result->energy      = energy;
  out_result->best_energy = best;
  out_result->accepted    = accepted;

  return BMS_SUCCESS;
}
