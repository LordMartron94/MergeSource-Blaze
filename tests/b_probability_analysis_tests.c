#include <nexus.h>

#include "../blaze.h"

int main(void) {
  BMarkovModel               *model;
  BMarkovModelStateID         a;
  BMarkovModelStateID         b;
  BMarkovModelStateID         c;
  BMarkovModelStateID         observations[6];
  BMarkovModelStateDescriptor descriptor;
  BMarkovModelTransition      transition;
  BMarkovStationaryResult     stationary;
  BMarkovMixingResult         mixing;
  real64                      probabilities[3];
  real64                      scratch[3];
  real64                      workspace[9];
  real64                      invalid;
  NexusError                 *error;
  uint64                      count;
  uint_large                  learned;
  uint_large                  i;
  static const real64         tolerances[] = {0.0, -0.1, 1.0, 2.0};

  count = 0U;
  error = blaze_probability_sample_count_estimate(0.01, 0.05, &count);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && count == 18445U, "%s", "Hoeffding example is incorrect");
  error = blaze_probability_sample_count_estimate(0.01, 0.01, &count);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && count == 26492U, "%s",
                              "confidence increase did not increase sample count");
  error = blaze_probability_sample_count_estimate(0.02, 0.05, &count);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && count == 4612U, "%s", "looser accuracy has the wrong count");
  error = blaze_probability_sample_count_estimate(0.0, 0.05, &count);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_BLAZE_ERROR_PROBABILITY_INVALID_ARGUMENT && count == 4612U, "%s",
                              "invalid accuracy changed output");
  error = blaze_probability_sample_count_estimate(0.01, 0.0, &count);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_BLAZE_ERROR_PROBABILITY_INVALID_ARGUMENT, "%s", "zero failure probability was accepted");
  error = blaze_probability_sample_count_estimate(0.01, 1.0, &count);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_BLAZE_ERROR_PROBABILITY_INVALID_ARGUMENT, "%s", "unit failure probability was accepted");
  invalid = nexus_bits_real64_from_uint64(0x7ff8000000000000ULL);
  error   = blaze_probability_sample_count_estimate(invalid, 0.05, &count);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_BLAZE_ERROR_PROBABILITY_INVALID_ARGUMENT, "%s", "NaN accuracy was accepted");
  error = blaze_probability_sample_count_estimate(1.0e-200, 0.05, &count);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_BLAZE_ERROR_PROBABILITY_COUNT_RANGE && count == 4612U, "%s",
                              "unrepresentable count was converted");
  error = blaze_probability_sample_count_estimate(1.0, nexus_bits_real64_from_uint64(1U), &count);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && count > 300U, "%s", "small delta overflowed the logarithm");

  model = blaze_probability_markov_model_create();
  error = blaze_probability_markov_model_train(model, NULL, 0U, &learned);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && learned == 0U, "%s", "empty training failed");
  error = blaze_probability_markov_model_stationary_distribution_get(model, 1.0e-12, 100U, probabilities, 3U, scratch, 3U, &stationary);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_BLAZE_ERROR_MARKOV_INVALID_STATE, "%s", "empty model has a stationary vector");
  error = blaze_probability_markov_model_mixing_time_get(model, 0.01, 100U, workspace, 9U, &mixing);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_BLAZE_ERROR_MARKOV_INVALID_STATE, "%s", "empty model has a mixing time");
  a     = blaze_probability_markov_model_state_new(model);
  error = blaze_probability_markov_model_mixing_time_get(model, 0.01, 0U, workspace, 9U, &mixing);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && mixing.iterations == 0U && mixing.total_variation_upper_bound == 0.0, "%s",
                              "single-state mixing time was not zero");
  b               = blaze_probability_markov_model_state_new(model);
  c               = blaze_probability_markov_model_state_new(model);
  observations[0] = a;
  observations[1] = b;
  observations[2] = a;
  observations[3] = c;
  observations[4] = a;
  observations[5] = b;
  error           = blaze_probability_markov_model_train(model, observations, 6U, &learned);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && learned == 5U, "%s", "training sequence count is incorrect");
  error = blaze_probability_markov_model_state_get(model, a, &descriptor);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && descriptor.transition_count == 2U && descriptor.total_weight == 3U, "%s",
                              "training duplicated destinations or lost counts");
  error = blaze_probability_markov_model_transition_get(model, a, 0U, &transition);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && transition.state_id == b && transition.weight == 2U &&
                                  blaze_numerics_fabsf64(transition.probability - (2.0 / 3.0)) < 1.0e-15,
                              "%s", "learned probability is incorrect");
  observations[5] = UINT64_MAX_VAL;
  error           = blaze_probability_markov_model_train(model, observations, 6U, &learned);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_BLAZE_ERROR_MARKOV_INVALID_STATE && learned == 0U, "%s", "invalid training changed a prefix");
  error = blaze_probability_markov_model_state_get(model, a, &descriptor);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && descriptor.total_weight == 3U, "%s", "invalid training mutated the model");
  error = blaze_probability_markov_model_train(model, observations, 1U, &learned);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && learned == 0U, "%s", "singleton training added an edge");
  observations[0] = c;
  observations[1] = b;
  observations[2] = a;
  error           = blaze_probability_markov_model_transition_set(model, b, a, UINT64_MAX_VAL);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "%s", "overflow model setup failed");
  error = blaze_probability_markov_model_train(model, observations, 3U, &learned);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_BLAZE_ERROR_MARKOV_WEIGHT_OVERFLOW && learned == 1U, "%s", "training overflow lost its prefix");
  error = blaze_probability_markov_model_transition_get(model, c, 1U, &transition);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && transition.state_id == b && transition.weight == 1U, "%s",
                              "training prefix was not committed");
  blaze_probability_markov_model_destroy(model);

  /* P = ((0.7,0.3),(0.4,0.6)); stationary vector = (4/7,3/7). */
  model = blaze_probability_markov_model_create();
  a     = blaze_probability_markov_model_state_new(model);
  b     = blaze_probability_markov_model_state_new(model);
  error = blaze_probability_markov_model_transition_set(model, a, a, 7U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "%s", "matrix setup failed");
  error = blaze_probability_markov_model_transition_set(model, a, b, 3U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "%s", "matrix setup failed");
  error = blaze_probability_markov_model_transition_set(model, b, a, 4U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "%s", "matrix setup failed");
  error = blaze_probability_markov_model_transition_set(model, b, b, 6U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "%s", "matrix setup failed");
  error = blaze_probability_markov_model_distribution_predict(model, a, 0U, probabilities, 3U, scratch, 3U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && probabilities[0] == 1.0 && probabilities[1] == 0.0, "%s",
                              "zero-step distribution is incorrect");
  error = blaze_probability_markov_model_distribution_predict(model, a, 2U, probabilities, 3U, scratch, 3U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && blaze_numerics_fabsf64(probabilities[0] - 0.61) < 1.0e-14 &&
                                  blaze_numerics_fabsf64(probabilities[1] - 0.39) < 1.0e-14,
                              "%s", "two-step distribution is incorrect");
  probabilities[0] = -9.0;
  error            = blaze_probability_markov_model_distribution_predict(model, a, 2U, probabilities, 1U, scratch, 3U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_BLAZE_ERROR_MARKOV_OUTPUT_CAPACITY && probabilities[0] == -9.0, "%s",
                              "invalid distribution capacity changed output");
  error = blaze_probability_markov_model_distribution_predict(model, UINT64_MAX_VAL, 2U, probabilities, 3U, scratch, 3U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_BLAZE_ERROR_MARKOV_INVALID_STATE, "%s", "distribution accepted an invalid ID");
  error = blaze_probability_markov_model_stationary_distribution_get(model, 1.0e-12, 1000U, probabilities, 3U, scratch, 3U, &stationary);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && stationary.residual_total_variation <= 1.0e-12 &&
                                  blaze_numerics_fabsf64(probabilities[0] - (4.0 / 7.0)) < 1.0e-10,
                              "%s", "stationary distribution is incorrect");
  error = blaze_probability_markov_model_stationary_distribution_get(model, 1.0e-12, 0U, probabilities, 3U, scratch, 3U, &stationary);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_BLAZE_ERROR_MARKOV_ITERATION_LIMIT && stationary.iterations == 0U &&
                                  stationary.residual_total_variation > 1.0e-12,
                              "%s", "stationary iteration cap was ignored");
  error = blaze_probability_markov_model_mixing_time_get(model, 0.01, 64U, workspace, 9U, &mixing);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && mixing.iterations == 4U && mixing.total_variation_upper_bound <= 0.01,
                              "%s", "two-state mixing upper bound is incorrect");
  error = blaze_probability_markov_model_mixing_time_get(model, 0.01, 3U, workspace, 9U, &mixing);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_BLAZE_ERROR_MARKOV_ITERATION_LIMIT && mixing.iterations == 3U, "%s",
                              "non-power-of-two mixing cap was ignored");
  error = blaze_probability_markov_model_mixing_time_get(model, 0.01, 64U, workspace, 5U, &mixing);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_BLAZE_ERROR_MARKOV_OUTPUT_CAPACITY, "%s", "short mixing workspace was accepted");

  for (i = 0; i < NEXUS_ARRAY_SIZE_ELEMENTS(tolerances); i++) {
    error = blaze_probability_markov_model_stationary_distribution_get(model, tolerances[i], 100U, probabilities, 3U, scratch, 3U, &stationary);
    NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_BLAZE_ERROR_PROBABILITY_INVALID_ARGUMENT, "%s", "invalid stationary tolerance was accepted");
    error = blaze_probability_markov_model_mixing_time_get(model, tolerances[i], 100U, workspace, 9U, &mixing);
    NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_BLAZE_ERROR_PROBABILITY_INVALID_ARGUMENT, "%s", "invalid mixing tolerance was accepted");
  }

  /* A periodic two-cycle has a stationary vector but does not mix. */
  error = blaze_probability_markov_model_transition_set(model, a, a, 0U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "%s", "cycle setup failed");
  error = blaze_probability_markov_model_transition_set(model, b, b, 0U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "%s", "cycle setup failed");
  error = blaze_probability_markov_model_stationary_distribution_get(model, 1.0e-12, 100U, probabilities, 3U, scratch, 3U, &stationary);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && probabilities[0] == 0.5 && probabilities[1] == 0.5, "%s",
                              "periodic stationary vector was rejected");
  error = blaze_probability_markov_model_mixing_time_get(model, 0.01, 16U, workspace, 9U, &mixing);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_BLAZE_ERROR_MARKOV_ITERATION_LIMIT && mixing.total_variation_upper_bound > 0.99, "%s",
                              "oscillating chain was reported as mixed");
  error = blaze_probability_markov_model_distribution_predict(model, a, 3U, probabilities, 3U, scratch, 3U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && probabilities[1] == 1.0, "%s", "periodic propagation was lazified");

  /* Multiple absorbing classes never become independent of the start. */
  error = blaze_probability_markov_model_transition_set(model, a, b, 0U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "%s", "absorbing setup failed");
  error = blaze_probability_markov_model_transition_set(model, b, a, 0U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "%s", "absorbing setup failed");
  error = blaze_probability_markov_model_mixing_time_get(model, 0.01, 16U, workspace, 9U, &mixing);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_BLAZE_ERROR_MARKOV_ITERATION_LIMIT, "%s", "multiple absorbing classes mixed");
  error = blaze_probability_markov_model_distribution_predict(model, b, 4U, probabilities, 3U, scratch, 3U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && probabilities[1] == 1.0, "%s", "absorbing probability mass escaped");
  error = blaze_probability_markov_model_transition_set(model, a, b, 1U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "%s", "unique absorbing setup failed");
  error = blaze_probability_markov_model_mixing_time_get(model, 0.01, 16U, workspace, 9U, &mixing);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && mixing.iterations == 1U, "%s", "reducible convergent chain was rejected");

  /* A tiny residual must not be used as evidence of mixing. */
  error = blaze_probability_markov_model_transition_set(model, a, a, 1000000000U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "%s", "slow chain setup failed");
  error = blaze_probability_markov_model_stationary_distribution_get(model, 1.0e-8, 10U, probabilities, 3U, scratch, 3U, &stationary);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && probabilities[0] > 0.4, "%s",
                              "residual contract was confused with distance to equilibrium");
  error = blaze_probability_markov_model_mixing_time_get(model, 0.01, 16U, workspace, 9U, &mixing);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_BLAZE_ERROR_MARKOV_ITERATION_LIMIT && mixing.total_variation_upper_bound > 0.9, "%s",
                              "small residual falsely reported mixing");
  blaze_probability_markov_model_destroy(model);

  return 0;
}
