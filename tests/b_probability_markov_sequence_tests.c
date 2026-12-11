#include <nexus.h>

#include "../blaze.h"

static boolean b_probability_markov_sequence_test_has_error(const NexusError *error, NexusErrorCode code) {
  while (error != NULL) {
    if (error->code == code) {
      return TRUE;
    }

    error = error->contained_error;
  }

  return FALSE;
}

int main(void) {
  BMarkovSequenceDescriptor            descriptor;
  BMarkovSequenceModel                *model;
  BMarkovSequenceStateDescriptor       state;
  BMarkovSequenceSymbolID              a;
  BMarkovSequenceSymbolID              b;
  BMarkovSequenceSymbolID              c;
  BMarkovSequenceSymbolID              other;
  BMarkovSequenceSymbolID              history[4];
  BMarkovSequenceSymbolID              observations[16];
  BMarkovSequenceSymbolID              output[16];
  const BMarkovModel                  *engine;
  const BMarkovModel                  *previous_engine;
  BMarkovModelStateID                  engine_state;
  NexusRandomGenerator                 rng;
  NexusRandomGenerator                 replay;
  BMarkovSequenceSymbolID              emitted;
  NexusError                          *error;
  uint_large                           learned;
  uint_large                           written;
  uint_large                           engine_states;
  uint_large                           i;
  uint_large                           j;
  uint_large                           k;
  uint_large                           record;
  uint_large                           position;
  uint_large                           history_length;
  uint_large                           possibilities;
  uint_large                           code;
  uint_large                           remaining;
  uint32                               selected_order;
  uint32                               expected_order;
  real64                               probabilities[4];
  real64                               workspace[9];
  BMarkovMixingResult                  mixing;
  uint64                               expected_counts[3];
  uint64                               total;
  boolean                              matches;
  byte                                 tape[16];
  static const BMarkovSequenceSymbolID corpus[] = {0U, 1U, 0U, 2U, 1U, 0U, 1U, 2U, 0U, 0U, 1U, 2U, 2U, 1U, 0U, 1U, 1U, 2U};
  static const BMarkovSequenceSymbolID second[] = {2U, 2U, 0U, 1U};
  const BMarkovSequenceSymbolID       *records[2];
  uint_large                           record_lengths[2];

  descriptor.kind                     = BMSK_FIXED;
  descriptor.max_order                = 2U;
  descriptor.min_context_observations = 1U;
  error                               = blaze_probability_markov_sequence_create(&descriptor, &model);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "%s", "fixed constructor failed");
  a     = blaze_probability_markov_sequence_symbol_new(model);
  b     = blaze_probability_markov_sequence_symbol_new(model);
  c     = blaze_probability_markov_sequence_symbol_new(model);
  other = blaze_probability_markov_sequence_symbol_new(model);
  error = blaze_probability_markov_sequence_compile(model);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_BLAZE_ERROR_SEQUENCE_UNTRAINED, "%s", "empty fixed model compiled");
  observations[0] = a;
  observations[1] = b;
  observations[2] = c;

  for (i = 0; i < 9U; i++) {
    error = blaze_probability_markov_sequence_train(model, observations, 3U, &learned);
    NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && learned == 3U, "%s", "fixed sequence training failed");
  }

  observations[2] = other;
  error           = blaze_probability_markov_sequence_train(model, observations, 3U, &learned);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "%s", "alternative successor training failed");
  observations[0] = other;
  observations[1] = b;
  observations[2] = a;
  error           = blaze_probability_markov_sequence_train(model, observations, 3U, &learned);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "%s", "distinct context training failed");
  error = blaze_probability_markov_sequence_compile(model);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "%s", "fixed compilation failed");
  history[0] = a;
  history[1] = b;
  error      = blaze_probability_markov_sequence_next_distribution_get(model, history, 2U, probabilities, 4U, &selected_order);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && selected_order == 2U &&
                                  blaze_numerics_fabsf64(probabilities[c] - 0.9) < 1.0e-14 &&
                                  blaze_numerics_fabsf64(probabilities[other] - 0.1) < 1.0e-14,
                              "%s", "second-order context lost its conditional weights");
  history[0] = other;
  error      = blaze_probability_markov_sequence_next_distribution_get(model, history, 2U, probabilities, 4U, &selected_order);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && probabilities[a] == 1.0, "%s", "second-order contexts were conflated");
  history[0] = a;
  error      = blaze_probability_markov_sequence_context_state_get(model, history, 1U, &engine_state);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_BLAZE_ERROR_SEQUENCE_CONTEXT_UNAVAILABLE, "%s", "fixed model accepted too little history");
  history[0] = c;
  history[1] = c;
  error      = blaze_probability_markov_sequence_context_state_get(model, history, 2U, &engine_state);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_BLAZE_ERROR_SEQUENCE_CONTEXT_UNAVAILABLE, "%s", "fixed model accepted an unseen full context");
  history[0] = a;
  history[1] = b;
  nexus_random_generator_initialize_counter(&rng, 0U, 0U);

  for (i = 0; i < 16U; i++) {
    output[i] = UINT64_MAX_VAL;
  }

  error = blaze_probability_markov_sequence_sample(model, &rng, history, 2U, output, 16U, 3U, &written);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_BLAZE_ERROR_SEQUENCE_CONTEXT_UNAVAILABLE && written == 1U && output[0] == c &&
                                  output[1] == UINT64_MAX_VAL,
                              "%s", "fixed terminal manufactured symbols or lost prefix progress");
  error = blaze_probability_markov_sequence_engine_get(model, &engine, &engine_states);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && engine_states == 5U, "%s", "fixed engine enumerated unobserved contexts");
  previous_engine = engine;
  error           = blaze_probability_markov_sequence_train(model, NULL, 0U, &learned);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && learned == 0U, "%s", "empty training failed");
  observations[0] = UINT64_MAX_VAL;
  error           = blaze_probability_markov_sequence_train(model, observations, 1U, &learned);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_BLAZE_ERROR_SEQUENCE_INVALID_SYMBOL && learned == 0U, "%s",
                              "invalid training changed model data");
  error = blaze_probability_markov_sequence_engine_get(model, &engine, &engine_states);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && engine == previous_engine, "%s",
                              "rejected/empty training invalidated compilation");
  (void)blaze_probability_markov_sequence_symbol_new(model);
  error = blaze_probability_markov_sequence_engine_get(model, &engine, &engine_states);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_BLAZE_ERROR_SEQUENCE_NOT_COMPILED, "%s", "vocabulary mutation retained stale compilation");
  error = blaze_probability_markov_sequence_compile(model);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "%s", "recompilation after vocabulary growth failed");
  blaze_probability_markov_sequence_destroy(model);

  /* A fourth-order cyclic model needs only three observed composite states. */
  descriptor.max_order = 4U;
  error                = blaze_probability_markov_sequence_create(&descriptor, &model);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "%s", "fourth-order constructor failed");

  for (i = 0; i < 3U; i++) {
    (void)blaze_probability_markov_sequence_symbol_new(model);
  }

  for (i = 0; i < 12U; i++) {
    observations[i] = i % 3U;
  }

  error = blaze_probability_markov_sequence_train(model, observations, 12U, &learned);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && learned == 12U, "%s", "fourth-order training failed");
  error = blaze_probability_markov_sequence_compile(model);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "%s", "fourth-order compilation failed");
  error = blaze_probability_markov_sequence_engine_get(model, &engine, &engine_states);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && engine_states == 3U, "%s", "sparse fourth-order construction exploded");
  history[0] = 0U;
  history[1] = 1U;
  history[2] = 2U;
  history[3] = 0U;
  nexus_random_generator_initialize_counter(&rng, UINT64_MAX_VAL, 0U);
  error = blaze_probability_markov_sequence_sample(model, &rng, history, 4U, output, 16U, 16U, &written);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && written == 16U, "%s", "fourth-order generation failed");

  for (i = 0; i < written; i++) {
    NEXUS_PROGRAM_ASSERT_ALWAYS(output[i] == (i + 1U) % 3U, "%s", "composite-state translation broke overlapping contexts");
  }

  nexus_memory_bytes_clear(tape, NEXUS_SIZEOF(tape));
  nexus_random_generator_initialize_tape(&rng, tape, NEXUS_SIZEOF(tape));
  output[2] = UINT64_MAX_VAL;
  error     = blaze_probability_markov_sequence_sample(model, &rng, history, 4U, output, 16U, 4U, &written);
  NEXUS_PROGRAM_ASSERT_ALWAYS(b_probability_markov_sequence_test_has_error(error, GLOBAL_NEXUS_RANDOM_ERROR_TAPE_EXHAUSTED) && written == 2U &&
                                  output[0] == 1U && output[1] == 2U && output[2] == UINT64_MAX_VAL,
                              "%s", "bulk sequence traversal lost translated prefix on RNG failure");
  blaze_probability_markov_sequence_destroy(model);

  /* Zero order is history-independent; its compiled graph still supports mixing. */
  descriptor.max_order = 0U;
  error                = blaze_probability_markov_sequence_create(&descriptor, &model);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "%s", "zero-order constructor failed");
  a               = blaze_probability_markov_sequence_symbol_new(model);
  b               = blaze_probability_markov_sequence_symbol_new(model);
  observations[0] = a;
  observations[1] = b;
  observations[2] = a;
  observations[3] = a;
  error           = blaze_probability_markov_sequence_train(model, observations, 4U, &learned);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "%s", "zero-order training failed");
  error = blaze_probability_markov_sequence_compile(model);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "%s", "zero-order compilation failed");
  error = blaze_probability_markov_sequence_next_distribution_get(model, NULL, 0U, probabilities, 4U, &selected_order);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && selected_order == 0U && probabilities[a] == 0.75 &&
                                  probabilities[b] == 0.25,
                              "%s", "zero-order frequencies are incorrect");
  error = blaze_probability_markov_sequence_engine_get(model, &engine, &engine_states);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && engine_states == 3U, "%s", "zero-order translation states are incorrect");
  error = blaze_probability_markov_model_mixing_time_get(engine, 0.01, 2U, workspace, 9U, &mixing);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && mixing.iterations == 1U, "%s",
                              "independent symbol model did not mix after one step");
  nexus_random_generator_initialize_counter(&rng, UINT64_MAX_VAL, 0U);
  error = blaze_probability_markov_sequence_sample(model, &rng, NULL, 0U, output, 16U, 4U, &written);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && written == 4U, "%s", "empty zero-order seed failed");

  for (i = 0; i < written; i++) {
    NEXUS_PROGRAM_ASSERT_ALWAYS(output[i] == b, "%s", "zero-order emission was translated incorrectly");
  }

  blaze_probability_markov_sequence_destroy(model);

  /* Exhaustively compare variable backoff with direct counts over two records. */
  descriptor.kind                     = BMSK_VARIABLE;
  descriptor.max_order                = 3U;
  descriptor.min_context_observations = 2U;
  error                               = blaze_probability_markov_sequence_create(&descriptor, &model);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "%s", "variable constructor failed");

  for (i = 0; i < 3U; i++) {
    (void)blaze_probability_markov_sequence_symbol_new(model);
  }

  records[0]        = corpus;
  records[1]        = second;
  record_lengths[0] = NEXUS_ARRAY_SIZE_ELEMENTS(corpus);
  record_lengths[1] = NEXUS_ARRAY_SIZE_ELEMENTS(second);

  for (record = 0; record < 2U; record++) {
    error = blaze_probability_markov_sequence_train(model, records[record], record_lengths[record], &learned);
    NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && learned == record_lengths[record], "%s",
                                "variable record training failed");
  }

  error = blaze_probability_markov_sequence_compile(model);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "%s", "variable compilation failed");
  possibilities = 1U;

  for (history_length = 0; history_length <= 3U; history_length++) {
    for (code = 0; code < possibilities; code++) {
      remaining = code;

      for (i = history_length; i > 0U; i--) {
        history[i - 1U] = remaining % 3U;
        remaining /= 3U;
      }

      expected_order = (uint32)history_length;

      for (;;) {
        total = 0U;

        for (i = 0; i < 3U; i++) {
          expected_counts[i] = 0U;
        }

        for (record = 0; record < 2U; record++) {
          for (position = expected_order; position < record_lengths[record]; position++) {
            matches = TRUE;

            for (j = 0; j < expected_order; j++) {
              if (history[history_length - expected_order + j] != records[record][position - expected_order + j]) {
                matches = FALSE;
                break;
              }
            }

            if (matches) {
              expected_counts[records[record][position]]++;
              total++;
            }
          }
        }

        if (total >= 2U || expected_order == 0U) {
          break;
        }

        expected_order--;
      }

      error = blaze_probability_markov_sequence_next_distribution_get(model, history, history_length, probabilities, 4U, &selected_order);
      NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && selected_order == expected_order,
                                  "variable selection disagrees with direct counts for history length %llu code %llu", history_length, code);

      for (k = 0; k < 3U; k++) {
        NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_fabsf64(probabilities[k] - ((real64)expected_counts[k] / (real64)total)) < 1.0e-12,
                                    "variable probability disagrees with direct counts for history length %llu code %llu symbol %llu", history_length,
                                    code, k);
      }

      error = blaze_probability_markov_sequence_context_state_get(model, history, history_length, &engine_state);
      NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "%s", "variable context resolution failed");
      error = blaze_probability_markov_sequence_state_get(model, engine_state, &state);
      NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && state.selected_order == expected_order && state.has_distribution, "%s",
                                  "compiled state metadata lost selected order");
    }

    possibilities *= 3U;
  }

  history[0] = 2U;
  history[1] = 0U;
  history[2] = 1U;
  error      = blaze_probability_markov_sequence_context_state_get(model, history, 3U, &engine_state);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "%s", "terminal full context was not retained");
  error = blaze_probability_markov_sequence_state_get(model, engine_state, &state);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && state.context_order == 3U && state.selected_order == 2U, "%s",
                              "backoff discarded the retained longer history");

  nexus_random_generator_initialize_pcg32(&rng, 253U, 17U);
  nexus_random_generator_initialize_pcg32(&replay, 253U, 17U);
  error = blaze_probability_markov_sequence_sample(model, &rng, history, 3U, output, 16U, 16U, &written);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && written == 16U, "%s", "variable batch generation failed");

  for (i = 0; i < 16U; i++) {
    error = blaze_probability_markov_sequence_sample(model, &replay, history, 3U, &emitted, 1U, 1U, &written);
    NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && written == 1U && emitted == output[i], "%s",
                                "compiled variable context diverged from explicit rolling history");
    history[0] = history[1];
    history[1] = history[2];
    history[2] = emitted;
  }

  history[0] = UINT64_MAX_VAL;
  error      = blaze_probability_markov_sequence_context_state_get(model, history, 1U, &engine_state);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_BLAZE_ERROR_SEQUENCE_INVALID_SYMBOL, "%s", "unknown history symbol was accepted");
  probabilities[0] = -1.0;
  error            = blaze_probability_markov_sequence_next_distribution_get(model, NULL, 0U, probabilities, 2U, &selected_order);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_BLAZE_ERROR_MARKOV_OUTPUT_CAPACITY && probabilities[0] == -1.0, "%s",
                              "short next-symbol buffer changed output");
  output[0] = UINT64_MAX_VAL;
  nexus_random_generator_initialize_counter(&rng, 0U, 0U);
  error = blaze_probability_markov_sequence_sample(model, &rng, NULL, 0U, output, 1U, 2U, &written);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_BLAZE_ERROR_MARKOV_OUTPUT_CAPACITY && written == 0U && output[0] == UINT64_MAX_VAL, "%s",
                              "short sequence buffer changed output");
  error = blaze_probability_markov_sequence_sample(model, &rng, NULL, 0U, NULL, 0U, 0U, &written);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && written == 0U, "%s", "zero-length variable sample failed");
  error = blaze_probability_markov_sequence_train(model, second, NEXUS_ARRAY_SIZE_ELEMENTS(second), &learned);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "%s", "incremental variable training failed");
  error = blaze_probability_markov_sequence_sample(model, &rng, NULL, 0U, output, 16U, 1U, &written);
  NEXUS_PROGRAM_ASSERT_ALWAYS(b_probability_markov_sequence_test_has_error(error, GLOBAL_BLAZE_ERROR_SEQUENCE_NOT_COMPILED) && written == 0U, "%s",
                              "sampling silently compiled stale counts");
  error = blaze_probability_markov_sequence_compile(model);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "%s", "incremental recompilation failed");
  blaze_probability_markov_sequence_destroy(model);

  /* Huge configured order stays sparse; root fallback ignores support minimum. */
  descriptor.max_order                = UINT32_MAX_VAL;
  descriptor.min_context_observations = 100U;
  error                               = blaze_probability_markov_sequence_create(&descriptor, &model);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "%s", "large order eagerly allocated history space");
  (void)blaze_probability_markov_sequence_symbol_new(model);
  (void)blaze_probability_markov_sequence_symbol_new(model);
  observations[0] = 0U;
  observations[1] = 1U;
  observations[2] = 0U;
  error           = blaze_probability_markov_sequence_train(model, observations, 3U, &learned);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "%s", "large sparse order training failed");
  error = blaze_probability_markov_sequence_compile(model);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "%s", "large sparse order compilation failed");
  error = blaze_probability_markov_sequence_engine_get(model, &engine, &engine_states);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && engine_states < 10U, "%s", "large-order context graph was not sparse");
  error = blaze_probability_markov_sequence_next_distribution_get(model, observations, 3U, probabilities, 4U, &selected_order);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && selected_order == 0U &&
                                  blaze_numerics_fabsf64(probabilities[0] - (2.0 / 3.0)) < 1.0e-14,
                              "%s", "root fallback required excessive support");
  blaze_probability_markov_sequence_destroy(model);

  descriptor.kind = (BMarkovSequenceKind)99;
  error           = blaze_probability_markov_sequence_create(&descriptor, &model);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_BLAZE_ERROR_PROBABILITY_INVALID_ARGUMENT && model == NULL, "%s",
                              "invalid sequence kind was accepted");

  return 0;
}
