#include <nexus.h>

#include "../blaze.h"

int main(void) {
  BMarkovModel               *model;
  BMarkovModelStateID         states[80];
  BMarkovModelStateID         output[8];
  BMarkovModelStateDescriptor descriptor;
  BMarkovModelTransition      transition;
  NexusRandomGenerator        rng;
  NexusRandomGenerator        replay;
  NexusError                 *error;
  uint_large                  written;
  uint_large                  i;
  uint_large                  j;
  uint64                      next_word;
  byte                        tape[16];
  static const uint64         weights[] = {50U, 30U, 20U};
  static const uint64     draws[] = {0U, 0x7fffffffffffffffULL, 0x8000000000000000ULL, 0xbfffffffffffffffULL, 0xc000000000000000ULL, UINT64_MAX_VAL};
  static const uint_large destinations[] = {1U, 1U, 2U, 2U, 3U, 3U};

  model = blaze_probability_markov_model_create();
  nexus_random_generator_initialize_counter(&rng, 0U, 1U);
  error = blaze_probability_markov_model_state_get(model, 0U, &descriptor);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_BLAZE_ERROR_MARKOV_INVALID_STATE, "%s", "empty model accepted a state");
  error = blaze_probability_markov_model_sample(model, &rng, 0U, output, 8U, 1U, &written);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_BLAZE_ERROR_MARKOV_INVALID_STATE && written == 0U, "%s", "empty model was sampled");

  /* Cross slab boundaries and verify that prior IDs remain usable. */
  for (i = 0; i < NEXUS_ARRAY_SIZE_ELEMENTS(states); i++) {
    states[i] = blaze_probability_markov_model_state_new(model);
    NEXUS_PROGRAM_ASSERT_ALWAYS(states[i] == i, "%s", "state IDs are not sequential");
  }

  error = blaze_probability_markov_model_state_get(model, states[0], &descriptor);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && descriptor.id == states[0] && descriptor.transition_count == 0U &&
                                  descriptor.total_weight == 0U,
                              "%s", "new state was not initialized");
  descriptor.id           = UINT64_MAX_VAL;
  descriptor.total_weight = UINT64_MAX_VAL;
  error                   = blaze_probability_markov_model_state_get(model, states[0], &descriptor);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && descriptor.id == 0U && descriptor.total_weight == 0U, "%s",
                              "editing a snapshot modified the model");
  error = blaze_probability_markov_model_state_get(model, NEXUS_ARRAY_SIZE_ELEMENTS(states), &descriptor);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_BLAZE_ERROR_MARKOV_INVALID_STATE && descriptor.id == 0U, "%s",
                              "one-past-end state was accepted or output changed");
  error = blaze_probability_markov_model_state_get(model, UINT64_MAX_VAL, &descriptor);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_BLAZE_ERROR_MARKOV_INVALID_STATE, "%s", "wide invalid ID was truncated");
  error = blaze_probability_markov_model_transition_get(model, states[0], 0U, &transition);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_BLAZE_ERROR_MARKOV_INVALID_TRANSITION, "%s", "empty transition was accepted");
  error = blaze_probability_markov_model_transition_get(model, UINT64_MAX_VAL, 0U, &transition);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_BLAZE_ERROR_MARKOV_INVALID_STATE, "%s", "invalid transition source was accepted");

  /* Empty rows are absorbing and require no random bytes. */
  nexus_random_generator_initialize_tape(&rng, NULL, 0U);
  error = blaze_probability_markov_model_sample(model, &rng, states[0], output, 8U, 8U, &written);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && written == 8U, "%s", "absorbing state consumed randomness");

  for (i = 0; i < written; i++) {
    NEXUS_PROGRAM_ASSERT_ALWAYS(output[i] == states[0], "%s", "absorbing output was not written");
  }

  error = blaze_probability_markov_model_sample(model, &rng, states[0], NULL, 0U, 0U, &written);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && written == 0U, "%s", "zero-step sample failed");
  error = blaze_probability_markov_model_sample(model, &rng, UINT64_MAX_VAL, NULL, 0U, 0U, &written);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_BLAZE_ERROR_MARKOV_INVALID_STATE && written == 0U, "%s",
                              "zero-step sample accepted an invalid state");

  error = blaze_probability_markov_model_transition_set(model, states[0], UINT64_MAX_VAL, 1U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_BLAZE_ERROR_MARKOV_INVALID_STATE, "%s", "invalid destination was accepted");
  error = blaze_probability_markov_model_transition_set(model, UINT64_MAX_VAL, states[0], 1U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_BLAZE_ERROR_MARKOV_INVALID_STATE, "%s", "invalid source was accepted");

  /* Exact boundaries of a 2:1:1 distribution, including the largest RNG draw. */
  for (i = 1U; i <= 3U; i++) {
    error = blaze_probability_markov_model_transition_set(model, states[0], states[i], i == 1U ? 2U : 1U);
    NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "%s", "weighted insertion failed");
  }

  for (i = 0; i < NEXUS_ARRAY_SIZE_ELEMENTS(draws); i++) {
    nexus_random_generator_initialize_counter(&rng, draws[i], 0U);
    error = blaze_probability_markov_model_sample(model, &rng, states[0], output, 8U, 1U, &written);
    NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && written == 1U && output[0] == states[destinations[i]], "%s",
                                "cumulative sampling selected the wrong boundary");
  }

  error = blaze_probability_markov_model_transition_get(model, states[0], 0U, &transition);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && transition.weight == 2U && transition.probability == 0.5, "%s",
                              "transition snapshot has the wrong weight or probability");
  transition.state_id = UINT64_MAX_VAL;
  transition.weight   = UINT64_MAX_VAL;
  error               = blaze_probability_markov_model_transition_get(model, states[0], 0U, &transition);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && transition.state_id == states[1] && transition.weight == 2U, "%s",
                              "editing a transition snapshot modified the model");
  error = blaze_probability_markov_model_transition_get(model, states[0], 3U, &transition);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_BLAZE_ERROR_MARKOV_INVALID_TRANSITION && transition.weight == 2U, "%s",
                              "one-past-end transition was accepted or output changed");

  /* Check failures before touching output or advancing RNG, even for huge counts. */
  output[0] = UINT64_MAX_VAL;
  nexus_random_generator_initialize_counter(&rng, 17U, 1U);
  error = blaze_probability_markov_model_sample(model, &rng, states[0], output, 8U, UINT_LARGE_MAX_VAL, &written);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_BLAZE_ERROR_MARKOV_OUTPUT_CAPACITY && written == 0U && output[0] == UINT64_MAX_VAL, "%s",
                              "capacity validation modified output");
  error = blaze_probability_markov_model_sample(model, &rng, NEXUS_ARRAY_SIZE_ELEMENTS(states), output, 8U, 1U, &written);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_BLAZE_ERROR_MARKOV_INVALID_STATE && written == 0U && output[0] == UINT64_MAX_VAL, "%s",
                              "sample accepted the one-past-end state");
  error = nexus_random_generator_uint64_get(&rng, &next_word);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && next_word == 17U, "%s", "validation consumed randomness");

  /* Replacement never duplicates an edge. Overflow rejects the whole change. */
  error = blaze_probability_markov_model_transition_set(model, states[0], states[1], 6U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "%s", "weight replacement failed");
  error = blaze_probability_markov_model_transition_set(model, states[0], states[1], UINT64_MAX_VAL);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_BLAZE_ERROR_MARKOV_WEIGHT_OVERFLOW, "%s", "replacement overflow was accepted");
  error = blaze_probability_markov_model_transition_set(model, states[0], states[4], UINT64_MAX_VAL);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_BLAZE_ERROR_MARKOV_WEIGHT_OVERFLOW, "%s", "insertion overflow was accepted");
  error = blaze_probability_markov_model_state_get(model, states[0], &descriptor);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && descriptor.transition_count == 3U && descriptor.total_weight == 8U, "%s",
                              "overflow changed model totals or replacement duplicated an edge");
  error = blaze_probability_markov_model_transition_get(model, states[0], 0U, &transition);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && transition.weight == 6U && transition.probability == 0.75, "%s",
                              "failed replacement changed edge weight");
  nexus_random_generator_initialize_counter(&rng, 0x8000000000000000ULL, 0U);
  error = blaze_probability_markov_model_sample(model, &rng, states[0], output, 8U, 1U, &written);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && output[0] == states[1], "%s", "replacement did not rebuild probabilities");

  /* Deleting dominant weights retains exact small counts and insertion order. */
  for (i = 1U; i <= 3U; i++) {
    error = blaze_probability_markov_model_transition_set(model, states[0], states[i], 0U);
    NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "%s", "edge removal failed");
  }

  error = blaze_probability_markov_model_transition_set(model, states[0], states[1], UINT64_MAX_VAL - 1U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "%s", "large count failed");
  error = blaze_probability_markov_model_transition_set(model, states[0], states[2], 1U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "%s", "maximum total failed");
  error = blaze_probability_markov_model_state_get(model, states[0], &descriptor);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && descriptor.total_weight == UINT64_MAX_VAL, "%s",
                              "integer total lost precision above 2^53");
  error = blaze_probability_markov_model_transition_set(model, states[0], states[1], 0U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "%s", "dominant count removal failed");
  error = blaze_probability_markov_model_transition_get(model, states[0], 0U, &transition);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && transition.state_id == states[2] && transition.probability == 1.0, "%s",
                              "removal lost the remaining small weight");
  nexus_random_generator_initialize_counter(&rng, UINT64_MAX_VAL, 0U);
  error = blaze_probability_markov_model_sample(model, &rng, states[0], output, 8U, 8U, &written);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && written == 8U, "%s", "transition into absorbing state failed");

  for (i = 0; i < written; i++) {
    NEXUS_PROGRAM_ASSERT_ALWAYS(output[i] == states[2], "%s", "terminal suffix was not written");
  }

  error = blaze_probability_markov_model_transition_set(model, states[0], states[2], 0U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "%s", "last edge removal failed");
  error = blaze_probability_markov_model_transition_set(model, states[0], states[2], 0U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "%s", "absent zero weight removal failed");
  nexus_random_generator_initialize_tape(&rng, NULL, 0U);
  error = blaze_probability_markov_model_sample(model, &rng, states[0], output, 8U, 1U, &written);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && output[0] == states[0], "%s", "all-zero state was not absorbing");

  /* Exercise transition storage growth, compaction, and cached normalization. */
  for (i = 1U; i < NEXUS_ARRAY_SIZE_ELEMENTS(states); i++) {
    error = blaze_probability_markov_model_transition_set(model, states[0], states[i], 1U);
    NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "%s", "transition list growth failed");
  }

  for (i = 0; i < 2U; i++) {
    nexus_random_generator_initialize_counter(&rng, i == 0U ? 0U : UINT64_MAX_VAL, 0U);
    error = blaze_probability_markov_model_sample(model, &rng, states[0], output, 8U, 1U, &written);
    NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && output[0] == states[i == 0U ? 1U : 79U], "%s",
                                "grown transition storage sampled incorrectly");
  }

  for (i = 1U; i < NEXUS_ARRAY_SIZE_ELEMENTS(states); i++) {
    error = blaze_probability_markov_model_transition_set(model, states[0], states[i], 0U);
    NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "%s", "transition list compaction failed");
  }

  /* Two successful draws followed by exhaustion must expose only that prefix. */
  error = blaze_probability_markov_model_transition_set(model, states[0], states[0], 1U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "%s", "self-transition failed");
  nexus_memory_bytes_clear(tape, NEXUS_SIZEOF(tape));
  nexus_random_generator_initialize_tape(&rng, tape, NEXUS_SIZEOF(tape));

  for (i = 0; i < NEXUS_ARRAY_SIZE_ELEMENTS(output); i++) {
    output[i] = UINT64_MAX_VAL;
  }

  error = blaze_probability_markov_model_sample(model, &rng, states[0], output, 8U, 4U, &written);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code != GLOBAL_NEXUS_ERROR_SUCCESS && written == 2U, "%s", "RNG failure lost prefix length");

  while (error->contained_error != NULL) {
    error = error->contained_error;
  }

  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_RANDOM_ERROR_TAPE_EXHAUSTED, "%s", "RNG failure lost its cause");
  NEXUS_PROGRAM_ASSERT_ALWAYS(output[0] == states[0] && output[1] == states[0] && output[2] == UINT64_MAX_VAL && output[3] == UINT64_MAX_VAL, "%s",
                              "RNG failure modified the unwritten suffix");

  /* Separate RNGs replay the same immutable model. Use the notes' 50:30:20 example. */
  error = blaze_probability_markov_model_transition_set(model, states[0], states[0], 0U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "%s", "self-transition removal failed");

  for (i = 0; i < 4U; i++) {
    for (j = 1U; j <= 3U; j++) {
      error = blaze_probability_markov_model_transition_set(model, states[i], states[j], weights[j - 1U]);
      NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "%s", "replay model setup failed");
    }
  }

  nexus_random_generator_initialize_pcg32(&rng, 42U, 54U);
  nexus_random_generator_initialize_pcg32(&replay, 42U, 54U);
  error = blaze_probability_markov_model_sample(model, &rng, states[0], output, 8U, 8U, &written);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && written == 8U, "%s", "first replay failed");
  error = blaze_probability_markov_model_sample(model, &replay, states[0], states, 8U, 8U, &written);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && written == 8U, "%s", "second replay failed");

  for (i = 0; i < written; i++) {
    NEXUS_PROGRAM_ASSERT_ALWAYS(output[i] == states[i], "%s", "independent RNG replay changed the trajectory");
  }

  blaze_probability_markov_model_destroy(model);

  return 0;
}
