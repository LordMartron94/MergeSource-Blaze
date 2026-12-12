#include <nexus.h>

#include <blaze.h>

#include "../blaze_statistics.h"

/* Acceptance rates at which a random walk explores fastest (Roberts, Gelman and Gilks). */
#define B_MONTECARLO_TARGET_SINGLE 0.44
#define B_MONTECARLO_TARGET_MANY   0.234

static real64 b_montecarlo_uniform(uint64 *state) {
  return nexus_random_real64_from_uint64(nexus_random_splitmix64_next(state));
}

/* A standard normal value by Marsaglia's polar method; the second of the pair is dropped. */
static real64 b_montecarlo_normal(uint64 *state) {
  for (;;) {
    real64 first  = (2 * b_montecarlo_uniform(state)) - 1;
    real64 second = (2 * b_montecarlo_uniform(state)) - 1;
    real64 square = (first * first) + (second * second);

    if (square < 1 && square > 0) {
      return first * blaze_numerics_sqrtf64(-2 * blaze_numerics_logf64(square) / square);
    }
  }
}

BMathStatus blaze_montecarlo_integral_estimate(BMonteCarloFunc function, void *user_data, const real64 *lower, const real64 *upper, size_t dimension,
                                               size_t samples, uint64 seed, real64 *workspace, real64 *out_value, real64 *out_standard_error) {
  uint64 state   = seed;
  real64 volume  = 1;
  real64 mean    = 0;
  real64 squares = 0;
  size_t sample;
  size_t index;

  NEXUS_PROGRAM_PRECONDITION(function != NULL && lower != NULL && upper != NULL && workspace != NULL && out_value != NULL &&
                                 out_standard_error != NULL,
                             "%s", "integral arguments must not be NULL");

  if (dimension == 0 || samples < 2U) {
    return BMS_INVALID_ARGUMENT;
  }

  for (index = 0; index < dimension; index++) {
    if (!(upper[index] > lower[index])) {
      return BMS_INVALID_ARGUMENT;
    }

    volume *= upper[index] - lower[index];
  }

  if (!blaze_numerics_is_finitef64(volume)) {
    return BMS_INVALID_ARGUMENT;
  }

  for (sample = 0; sample < samples; sample++) {
    real64 value;
    real64 away;

    for (index = 0; index < dimension; index++) {
      workspace[index] = lower[index] + ((upper[index] - lower[index]) * b_montecarlo_uniform(&state));
    }

    value = function(workspace, dimension, user_data);

    if (!blaze_numerics_is_finitef64(value)) {
      return BMS_NONFINITE;
    }

    away = value - mean;
    mean += away / (real64)(sample + 1U);
    squares += away * (value - mean);
  }

  *out_value          = volume * mean;
  *out_standard_error = volume * blaze_numerics_sqrtf64(squares / (real64)(samples - 1U) / (real64)samples);

  return BMS_SUCCESS;
}

BMathStatus blaze_montecarlo_metropolis_sample(BMonteCarloFunc log_density, void *user_data, const real64 *start, const real64 *proposal_scale,
                                               size_t dimension, size_t burn_in, size_t thinning, uint64 seed, BMatrixNdf64 *out_samples,
                                               real64 *workspace, real64 *out_acceptance) {
  uint64  state = seed;
  real64 *current;
  real64 *proposal;
  real64  current_density;
  real64  target;
  real64  log_factor = 0;
  real64  factor     = 1;
  size_t  accepted   = 0;
  size_t  span;
  size_t  steps;
  size_t  step;
  size_t  index;
  size_t  kept = 0;

  NEXUS_PROGRAM_PRECONDITION(log_density != NULL && start != NULL && proposal_scale != NULL && out_samples != NULL && workspace != NULL &&
                                 out_acceptance != NULL,
                             "%s", "sampling arguments must not be NULL");

  if (dimension == 0 || thinning == 0 ||
      !blaze_matrixnd_layout_validate(out_samples->elements, out_samples->rows, out_samples->columns, out_samples->row_stride, out_samples->capacity,
                                      NEXUS_SIZEOF(real64), &span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if ((size_t)out_samples->columns != dimension) {
    return BMS_SHAPE_MISMATCH;
  }

  if ((size_t)out_samples->rows > (((size_t)-1) - burn_in) / thinning) {
    return BMS_INVALID_ARGUMENT;
  }

  current  = workspace;
  proposal = workspace + dimension;
  target   = dimension == 1U ? B_MONTECARLO_TARGET_SINGLE : B_MONTECARLO_TARGET_MANY;

  for (index = 0; index < dimension; index++) {
    if (!(proposal_scale[index] > 0) || !blaze_numerics_is_finitef64(proposal_scale[index])) {
      return BMS_INVALID_ARGUMENT;
    }

    current[index] = start[index];
  }

  current_density = log_density(current, dimension, user_data);

  if (!blaze_numerics_is_finitef64(current_density)) {
    return BMS_NONFINITE;
  }

  steps = burn_in + ((size_t)out_samples->rows * thinning);

  for (step = 0; step < steps; step++) {
    real64  proposed_density;
    boolean keep;

    for (index = 0; index < dimension; index++) {
      proposal[index] = current[index] + (factor * proposal_scale[index] * b_montecarlo_normal(&state));
    }

    proposed_density = log_density(proposal, dimension, user_data);

    if (blaze_numerics_is_nanf64(proposed_density) || proposed_density >= BLAZE_NUMERICS_INFINITY_F64) {
      return BMS_NONFINITE;
    }

    keep = (boolean)(blaze_numerics_logf64(b_montecarlo_uniform(&state)) < proposed_density - current_density);

    if (keep) {
      nexus_memory_bytes_copy(proposal, current, dimension * NEXUS_SIZEOF(real64));
      current_density = proposed_density;
    }

    if (step < burn_in) {
      log_factor += ((keep ? 1 : 0) - target) / blaze_numerics_sqrtf64((real64)(step + 1U));
      factor = blaze_numerics_expf64(log_factor);
      continue;
    }

    accepted += keep ? 1U : 0U;

    if ((step - burn_in + 1U) % thinning == 0) {
      nexus_memory_bytes_copy(current, out_samples->elements + (kept * out_samples->row_stride), dimension * NEXUS_SIZEOF(real64));
      kept++;
    }
  }

  *out_acceptance = out_samples->rows == 0 ? 0 : (real64)accepted / (real64)(steps - burn_in);

  return BMS_SUCCESS;
}
