#include <nexus.h>

#include "../blaze.h"

typedef struct BMarkovTransition {
  BMarkovModelStateID state_id;
  uint64              weight;
  real64              cumulative_probability;
} BMarkovTransition;

typedef struct BMarkovState {
  NexusDataList *transitions; /* BMarkovTransition values; allocated lazily. */
  uint64         total_weight;
} BMarkovState;

struct BMarkovModel {
  NexusDataSlabbedList *states; /* BMarkovState values. */
};

BMarkovModel *blaze_probability_markov_model_create(void) {
  BMarkovModel *model;

  model         = (BMarkovModel *)nexus_memory_allocate(NEXUS_SIZEOF(*model));
  model->states = nexus_data_slabbed_list_create(NEXUS_SIZEOF(BMarkovState), 32U, 32U);

  return model;
}

void blaze_probability_markov_model_destroy(BMarkovModel *model) {
  uint_large state_count;
  uint_large i;

  NEXUS_PROGRAM_PRECONDITION(model != NULL, "%s", "model must not be NULL");

  state_count = nexus_data_slabbed_list_length_get(model->states);

  for (i = 0; i < state_count; i++) {
    BMarkovState *state;

    state = (BMarkovState *)nexus_data_slabbed_list_at(model->states, i);
    nexus_data_list_destroy(state->transitions);
  }

  nexus_data_slabbed_list_destroy(model->states);
  nexus_memory_deallocate(model);
}

BMarkovModelStateID blaze_probability_markov_model_state_new(BMarkovModel *model) {
  BMarkovState *state;

  NEXUS_PROGRAM_PRECONDITION(model != NULL, "%s", "model must not be NULL");

  state               = (BMarkovState *)nexus_data_slabbed_list_append_uninitialized(model->states);
  state->transitions  = NULL;
  state->total_weight = 0U;

  return nexus_data_slabbed_list_length_get(model->states) - 1U;
}

NexusError *blaze_probability_markov_model_state_get(const BMarkovModel *model, BMarkovModelStateID state_id,
                                                     BMarkovModelStateDescriptor *out_state) {
  const BMarkovState *state;

  NEXUS_PROGRAM_PRECONDITION(model != NULL, "%s", "model must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(out_state != NULL, "%s", "out_state must not be NULL");

  if (state_id >= nexus_data_slabbed_list_length_get(model->states)) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_MARKOV_INVALID_STATE, "%s", "state ID is outside the model");
  }

  state                       = (const BMarkovState *)nexus_data_slabbed_list_at_const(model->states, (uint_large)state_id);
  out_state->id               = state_id;
  out_state->transition_count = state->transitions == NULL ? 0U : nexus_data_list_length_get(state->transitions);
  out_state->total_weight     = state->total_weight;

  return NEXUS_PROGRAM_ERROR_SUCCESS();
}

NexusError *blaze_probability_markov_model_transition_get(const BMarkovModel *model, BMarkovModelStateID state_id, uint_large transition_index,
                                                          BMarkovModelTransition *out_transition) {
  const BMarkovState *state;

  NEXUS_PROGRAM_PRECONDITION(model != NULL, "%s", "model must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(out_transition != NULL, "%s", "out_transition must not be NULL");

  if (state_id >= nexus_data_slabbed_list_length_get(model->states)) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_MARKOV_INVALID_STATE, "%s", "state ID is outside the model");
  }

  state = (const BMarkovState *)nexus_data_slabbed_list_at_const(model->states, (uint_large)state_id);

  if (state->transitions == NULL || transition_index >= nexus_data_list_length_get(state->transitions)) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_MARKOV_INVALID_TRANSITION, "%s", "transition index is outside the state");
  }

  {
    const BMarkovTransition *transition;

    transition                  = (const BMarkovTransition *)nexus_data_list_at_const(state->transitions, transition_index);
    out_transition->state_id    = transition->state_id;
    out_transition->weight      = transition->weight;
    out_transition->probability = (real64)transition->weight / (real64)state->total_weight;
  }

  return NEXUS_PROGRAM_ERROR_SUCCESS();
}

NexusError *blaze_probability_markov_model_transition_set(BMarkovModel *model, BMarkovModelStateID state_id, BMarkovModelStateID next_state_id,
                                                          uint64 weight) {
  BMarkovState      *state;
  BMarkovTransition  transition;
  BMarkovTransition *transitions;
  uint_large         state_count;
  uint_large         transition_count;
  uint_large         match_index;
  uint_large         i;
  uint64             total_weight;
  uint64             cumulative_weight;

  NEXUS_PROGRAM_PRECONDITION(model != NULL, "%s", "model must not be NULL");

  state_count = nexus_data_slabbed_list_length_get(model->states);

  if (state_id >= state_count || next_state_id >= state_count) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_MARKOV_INVALID_STATE, "%s", "transition state ID is outside the model");
  }

  state            = (BMarkovState *)nexus_data_slabbed_list_at(model->states, (uint_large)state_id);
  transition_count = state->transitions == NULL ? 0U : nexus_data_list_length_get(state->transitions);
  transitions      = state->transitions == NULL ? NULL : (BMarkovTransition *)nexus_data_list_data_get(state->transitions);
  match_index      = transition_count;
  total_weight     = state->total_weight;

  for (i = 0; i < transition_count; i++) {
    if (transitions[i].state_id == next_state_id) {
      match_index = i;
      total_weight -= transitions[i].weight;
      break;
    }
  }

  if (weight > UINT64_MAX_VAL - total_weight) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_MARKOV_WEIGHT_OVERFLOW, "%s", "total outgoing weight exceeds uint64");
  }

  total_weight += weight;

  if (weight == 0U) {
    if (match_index < transition_count) {
      nexus_data_list_remove(state->transitions, match_index, NULL);
      transition_count--;
    }
  } else {
    transition.state_id               = next_state_id;
    transition.weight                 = weight;
    transition.cumulative_probability = 0.0;

    if (match_index < transition_count) {
      transitions[match_index] = transition;
    } else {
      if (state->transitions == NULL) {
        state->transitions = nexus_data_list_create(NEXUS_SIZEOF(transition), 4U);
      }

      nexus_data_list_append(state->transitions, &transition);
      transition_count++;
    }
  }

  state->total_weight = total_weight;

  if (transition_count == 0U) {
    return NEXUS_PROGRAM_ERROR_SUCCESS();
  }

  NEXUS_PROGRAM_INVARIANT(state->transitions != NULL, "%s", "positive transition count requires owned storage");

  transitions       = (BMarkovTransition *)nexus_data_list_data_get(state->transitions);
  cumulative_weight = 0U;

  /* Integer prefixes avoid accumulation drift; normalization is paid only
     when the model changes. Integer-to-real conversion still rounds. */
  for (i = 0; i < transition_count; i++) {
    cumulative_weight += transitions[i].weight;
    transitions[i].cumulative_probability = (real64)cumulative_weight / (real64)total_weight;
  }

  if (transition_count != 0U) {
    transitions[transition_count - 1U].cumulative_probability = 1.0;
  }

  return NEXUS_PROGRAM_ERROR_SUCCESS();
}

NexusError *blaze_probability_markov_model_sample(const BMarkovModel *model, NexusRandomGenerator *rng, BMarkovModelStateID initial_state_id,
                                                  BMarkovModelStateID *out_states, uint_large output_capacity, uint_large sample_count,
                                                  uint_large *out_count) {
  const BMarkovState      *state;
  const BMarkovTransition *transitions;
  BMarkovModelStateID      current_state_id;
  uint_large               transition_count;
  uint_large               i;
  uint_large               j;
  real64                   sample;
  NexusError              *error;

  NEXUS_PROGRAM_PRECONDITION(model != NULL, "%s", "model must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(rng != NULL, "%s", "rng must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(out_states != NULL || sample_count == 0U, "%s", "nonempty output must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(out_count != NULL, "%s", "out_count must not be NULL");

  *out_count = 0U;

  if (initial_state_id >= nexus_data_slabbed_list_length_get(model->states)) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_MARKOV_INVALID_STATE, "%s", "initial state ID is outside the model");
  }

  if (sample_count > output_capacity) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_MARKOV_OUTPUT_CAPACITY, "%s", "output capacity is smaller than sample count");
  }

  current_state_id = initial_state_id;

  for (i = 0; i < sample_count; i++) {
    state            = (const BMarkovState *)nexus_data_slabbed_list_at_const(model->states, (uint_large)current_state_id);
    transition_count = state->transitions == NULL ? 0U : nexus_data_list_length_get(state->transitions);

    if (transition_count != 0U) {
      error = nexus_random_generator_real64_get(rng, &sample);

      if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
        return NEXUS_PROGRAM_ERRORS_FORWARD(error);
      }

      transitions = (const BMarkovTransition *)nexus_data_list_data_get_const(state->transitions);
      /* Every stored edge is positive; the final band closes at exactly 1. */
      current_state_id = transitions[transition_count - 1U].state_id;

      for (j = 0; j < transition_count; j++) {
        if (sample < transitions[j].cumulative_probability) {
          current_state_id = transitions[j].state_id;
          break;
        }
      }
    }

    out_states[i] = current_state_id;
    *out_count    = i + 1U;
  }

  return NEXUS_PROGRAM_ERROR_SUCCESS();
}

/*
Summary: propagates one probability vector through the sparse transition graph.
*/
static void b_probability_distribution_step(const BMarkovModel *model, const real64 *current, real64 *next, uint_large state_count) {
  const BMarkovState      *state;
  const BMarkovTransition *transitions;
  uint_large               transition_count;
  uint_large               i;
  uint_large               j;
  real64                   scale;
  real64                   total;

  for (i = 0; i < state_count; i++) {
    next[i] = 0.0;
  }

  for (i = 0; i < state_count; i++) {
    if (current[i] == 0.0) {
      continue;
    }

    state            = (const BMarkovState *)nexus_data_slabbed_list_at_const(model->states, i);
    transition_count = state->transitions == NULL ? 0U : nexus_data_list_length_get(state->transitions);

    if (transition_count == 0U) {
      next[i] += current[i];
      continue;
    }

    transitions = (const BMarkovTransition *)nexus_data_list_data_get_const(state->transitions);
    scale       = current[i] / (real64)state->total_weight;

    for (j = 0; j < transition_count; j++) {
      next[(uint_large)transitions[j].state_id] += scale * (real64)transitions[j].weight;
    }
  }

  /* Suppress probability-mass drift over long numerical iterations. */
  total = 0.0;

  for (i = 0; i < state_count; i++) {
    total += next[i];
  }

  for (i = 0; i < state_count; i++) {
    next[i] /= total;
  }
}

NexusError *blaze_probability_sample_count_estimate(real64 absolute_error, real64 failure_probability, uint64 *out_count) {
  real64 count;

  NEXUS_PROGRAM_PRECONDITION(out_count != NULL, "%s", "out_count must not be NULL");

  if (!(absolute_error > 0.0 && absolute_error <= 1.0 && failure_probability > 0.0 && failure_probability < 1.0)) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROBABILITY_INVALID_ARGUMENT, "%s",
                                       "accuracy must be in (0, 1] and failure probability in (0, 1)");
  }

  /* log(2) - log(delta) avoids overflowing 2 / delta. Dividing twice
     avoids underflowing epsilon squared before the division. */
  count = blaze_numerics_ceilf64(((blaze_numerics_logf64(2.0) - blaze_numerics_logf64(failure_probability)) * 0.5 / absolute_error) / absolute_error);

  if (!(count >= 1.0 && count < (real64)UINT64_MAX_VAL)) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROBABILITY_COUNT_RANGE, "%s", "Hoeffding count is outside uint64 range");
  }

  *out_count = (uint64)count;

  return NEXUS_PROGRAM_ERROR_SUCCESS();
}

NexusError *blaze_probability_markov_model_train(BMarkovModel *model, const BMarkovModelStateID *observations, uint_large observation_count,
                                                 uint_large *out_transition_count) {
  BMarkovState            *state;
  const BMarkovTransition *transitions;
  uint_large               state_count;
  uint_large               transition_count;
  uint_large               i;
  uint_large               j;
  uint64                   weight;
  NexusError              *error;

  NEXUS_PROGRAM_PRECONDITION(model != NULL, "%s", "model must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(observations != NULL || observation_count == 0U, "%s", "nonempty observations must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(out_transition_count != NULL, "%s", "out_transition_count must not be NULL");

  *out_transition_count = 0U;
  state_count           = nexus_data_slabbed_list_length_get(model->states);

  for (i = 0; i < observation_count; i++) {
    if (observations[i] >= state_count) {
      return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_MARKOV_INVALID_STATE, "%s", "training observation is outside the model");
    }
  }

  for (i = 1U; i < observation_count; i++) {
    state = (BMarkovState *)nexus_data_slabbed_list_at(model->states, (uint_large)observations[i - 1U]);

    if (state->total_weight == UINT64_MAX_VAL) {
      return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_MARKOV_WEIGHT_OVERFLOW, "%s", "training would overflow the outgoing count");
    }

    transition_count = state->transitions == NULL ? 0U : nexus_data_list_length_get(state->transitions);
    transitions      = state->transitions == NULL ? NULL : (const BMarkovTransition *)nexus_data_list_data_get_const(state->transitions);
    weight           = 1U;

    for (j = 0; j < transition_count; j++) {
      if (transitions[j].state_id == observations[i]) {
        weight += transitions[j].weight;
        break;
      }
    }

    error = blaze_probability_markov_model_transition_set(model, observations[i - 1U], observations[i], weight);

    if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
      return NEXUS_PROGRAM_ERRORS_FORWARD(error);
    }

    *out_transition_count = i;
  }

  return NEXUS_PROGRAM_ERROR_SUCCESS();
}

NexusError *blaze_probability_markov_model_distribution_predict(const BMarkovModel *model, BMarkovModelStateID initial_state_id,
                                                                uint64 transition_count, real64 *out_probabilities, uint_large output_capacity,
                                                                real64 *scratch, uint_large scratch_capacity) {
  uint_large state_count;
  uint_large i;
  uint64     step;
  real64    *current;
  real64    *next;
  real64    *swap;

  NEXUS_PROGRAM_PRECONDITION(model != NULL, "%s", "model must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(out_probabilities != NULL, "%s", "out_probabilities must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(scratch != NULL, "%s", "scratch must not be NULL");

  state_count = nexus_data_slabbed_list_length_get(model->states);

  if (initial_state_id >= state_count) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_MARKOV_INVALID_STATE, "%s", "initial state ID is outside the model");
  }

  if (output_capacity < state_count || scratch_capacity < state_count) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_MARKOV_OUTPUT_CAPACITY, "%s", "distribution and scratch need one entry per state");
  }

  for (i = 0; i < state_count; i++) {
    out_probabilities[i] = i == initial_state_id ? 1.0 : 0.0;
  }

  current = out_probabilities;
  next    = scratch;

  for (step = 0U; step < transition_count; step++) {
    b_probability_distribution_step(model, current, next, state_count);
    swap    = current;
    current = next;
    next    = swap;
  }

  if (current != out_probabilities) {
    for (i = 0; i < state_count; i++) {
      out_probabilities[i] = current[i];
    }
  }

  return NEXUS_PROGRAM_ERROR_SUCCESS();
}

NexusError *blaze_probability_markov_model_stationary_distribution_get(const BMarkovModel *model, real64 residual_tolerance, uint64 iteration_limit,
                                                                       real64 *out_probabilities, uint_large output_capacity, real64 *scratch,
                                                                       uint_large scratch_capacity, BMarkovStationaryResult *out_result) {
  NexusError *error;
  uint_large  state_count;
  uint_large  i;
  uint64      iteration;
  real64      residual;

  NEXUS_PROGRAM_PRECONDITION(model != NULL, "%s", "model must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(out_probabilities != NULL, "%s", "out_probabilities must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(scratch != NULL, "%s", "scratch must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(out_result != NULL, "%s", "out_result must not be NULL");

  if (!(residual_tolerance > 0.0 && residual_tolerance < 1.0)) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROBABILITY_INVALID_ARGUMENT, "%s", "residual tolerance must be in (0, 1)");
  }

  state_count = nexus_data_slabbed_list_length_get(model->states);

  if (state_count == 0U) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_MARKOV_INVALID_STATE, "%s", "empty model has no stationary distribution");
  }

  if (output_capacity < state_count || scratch_capacity < state_count) {
    error =
        NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_MARKOV_OUTPUT_CAPACITY, "%s", "stationary distribution and scratch need one entry per state");

    return error;
  }

  for (i = 0; i < state_count; i++) {
    out_probabilities[i] = 1.0 / (real64)state_count;
  }

  for (iteration = 0U;; iteration++) {
    b_probability_distribution_step(model, out_probabilities, scratch, state_count);
    residual = 0.0;

    for (i = 0; i < state_count; i++) {
      residual += blaze_numerics_fabsf64(out_probabilities[i] - scratch[i]);
    }

    out_result->iterations               = iteration;
    out_result->residual_total_variation = residual * 0.5;

    if (out_result->residual_total_variation <= residual_tolerance) {
      return NEXUS_PROGRAM_ERROR_SUCCESS();
    }

    if (iteration == iteration_limit) {
      return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_MARKOV_ITERATION_LIMIT, "%s", "stationary residual tolerance was not reached");
    }

    /* Lazification computes a stationary vector even when P is periodic.
       It changes the solver, never the model or the requested mixing chain. */
    for (i = 0; i < state_count; i++) {
      out_probabilities[i] = (out_probabilities[i] + scratch[i]) * 0.5;
    }
  }
}

NexusError *blaze_probability_markov_model_mixing_time_get(const BMarkovModel *model, real64 tolerance, uint64 iteration_limit, real64 *workspace,
                                                           uint_large workspace_capacity, BMarkovMixingResult *out_result) {
  NexusError         *error;
  const BMarkovState *state;
  uint_large          state_count;
  uint_large          start;
  uint_large          i;
  uint64              checkpoint;
  uint64              step;
  real64             *first;
  real64             *second;
  real64             *minima;
  real64             *current;
  real64             *next;
  real64             *swap;
  real64              overlap;
  real64              operation_count;
  real64              rounding_allowance;
  real64              bound;

  NEXUS_PROGRAM_PRECONDITION(model != NULL, "%s", "model must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(workspace != NULL, "%s", "workspace must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(out_result != NULL, "%s", "out_result must not be NULL");

  if (!(tolerance > 0.0 && tolerance < 1.0)) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROBABILITY_INVALID_ARGUMENT, "%s", "mixing tolerance must be in (0, 1)");
  }

  state_count = nexus_data_slabbed_list_length_get(model->states);

  if (state_count == 0U) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_MARKOV_INVALID_STATE, "%s", "empty model has no mixing time");
  }

  if (state_count > workspace_capacity / 3U) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_MARKOV_OUTPUT_CAPACITY, "%s", "mixing workspace needs three entries per state");
  }

  out_result->iterations                  = 0U;
  out_result->total_variation_upper_bound = state_count == 1U ? 0.0 : 1.0;

  if (state_count == 1U) {
    return NEXUS_PROGRAM_ERROR_SUCCESS();
  }

  first           = workspace;
  second          = first + state_count;
  minima          = second + state_count;
  operation_count = (real64)state_count + 1.0;

  for (i = 0; i < state_count; i++) {
    state = (const BMarkovState *)nexus_data_slabbed_list_at_const(model->states, i);
    operation_count += state->transitions == NULL ? 0.0 : (real64)nexus_data_list_length_get(state->transitions);
  }

  checkpoint = 0U;

  for (;;) {
    for (i = 0; i < state_count; i++) {
      minima[i] = 1.0;
    }

    for (start = 0; start < state_count; start++) {
      for (i = 0; i < state_count; i++) {
        first[i] = i == start ? 1.0 : 0.0;
      }

      current = first;
      next    = second;

      for (step = 0U; step < checkpoint; step++) {
        b_probability_distribution_step(model, current, next, state_count);
        swap    = current;
        current = next;
        next    = swap;
      }

      for (i = 0; i < state_count; i++) {
        if (current[i] < minima[i]) {
          minima[i] = current[i];
        }
      }
    }

    overlap = 0.0;

    for (i = 0; i < state_count; i++) {
      overlap += minima[i];
    }

    /* Every stationary vector is a convex combination of rows of P^n.
       Their common mass therefore bounds worst-start TV distance by
       1 - sum_j min_i P^n(i,j), without an estimated stationary vector. */
    rounding_allowance = 8.0 * REAL64_EPSILON * ((real64)checkpoint + 1.0) * operation_count;
    bound              = 1.0 - overlap + rounding_allowance;

    if (bound < 0.0) {
      bound = 0.0;
    } else if (bound > 1.0) {
      bound = 1.0;
    }

    out_result->iterations                  = checkpoint;
    out_result->total_variation_upper_bound = bound;

    if (bound <= tolerance) {
      return NEXUS_PROGRAM_ERROR_SUCCESS();
    }

    if (checkpoint == iteration_limit) {
      error =
          NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_MARKOV_ITERATION_LIMIT, "%s", "mixing bound was not established within the iteration limit");

      return error;
    }

    if (checkpoint == 0U) {
      checkpoint = 1U;
    } else if (checkpoint > iteration_limit / 2U) {
      checkpoint = iteration_limit;
    } else {
      checkpoint *= 2U;
    }
  }
}

/* -------------------------------------------------------------------------- */
/* SEQUENCE MODELS                                                            */
/* -------------------------------------------------------------------------- */

typedef struct BMarkovSequenceKey {
  uint64                  context;
  BMarkovSequenceSymbolID symbol;
} BMarkovSequenceKey;

typedef struct BMarkovSequenceEdge {
  BMarkovSequenceSymbolID symbol;
  uint64                  weight;
} BMarkovSequenceEdge;

typedef struct BMarkovSequenceLink {
  uint64     child;
  uint_large edge_index;
} BMarkovSequenceLink;

typedef struct BMarkovSequenceNode {
  BMarkovSequenceSymbolID symbol;
  uint64                  failure;
  BMarkovModelStateID     engine_state;
  uint64                  selected;
  NexusDataList          *edges;
  uint64                  total_weight;
  uint32                  order;
} BMarkovSequenceNode;

struct BMarkovSequenceModel {
  BMarkovSequenceDescriptor descriptor;
  NexusDataSlabbedList     *nodes;
  NexusDataHashMap         *children;
  NexusDataList            *work; /* Reusable suffix IDs during training. */
  uint64                    symbol_count;

  BMarkovModel  *engine;
  NexusDataList *engine_nodes; /* Context node ID per compiled engine state. */
  boolean        ready;
  boolean        all_rows_emit;
};

/*
Summary: indexes a context/symbol pair, owning its contiguous count slot.
*/
static BMarkovSequenceLink *b_probability_markov_sequence_edge_get(BMarkovSequenceModel *model, uint64 context, BMarkovSequenceSymbolID symbol) {
  BMarkovSequenceKey   key;
  BMarkovSequenceLink *link;
  BMarkovSequenceNode *node;
  BMarkovSequenceEdge  edge;
  boolean              inserted;

  key.context = context;
  key.symbol  = symbol;
  link        = (BMarkovSequenceLink *)nexus_data_hashmap_insert(model->children, &key, &inserted);

  if (inserted) {
    node = (BMarkovSequenceNode *)nexus_data_slabbed_list_at(model->nodes, (uint_large)context);

    if (node->edges == NULL) {
      node->edges = nexus_data_list_create(NEXUS_SIZEOF(BMarkovSequenceEdge), 4U);
    }

    edge.symbol      = symbol;
    edge.weight      = 0U;
    link->child      = UINT64_MAX_VAL;
    link->edge_index = nexus_data_list_length_get(node->edges);
    nexus_data_list_append(node->edges, &edge);
  }

  return link;
}

/*
Summary: interns one context extension, after its proper suffix was interned.
*/
static uint64 b_probability_markov_sequence_child_create(BMarkovSequenceModel *model, uint64 parent, BMarkovSequenceSymbolID symbol, uint64 failure) {
  BMarkovSequenceLink       *link;
  BMarkovSequenceNode       *node;
  const BMarkovSequenceNode *parent_node;
  uint64                     id;
  uint32                     order;

  link = b_probability_markov_sequence_edge_get(model, parent, symbol);

  if (link->child != UINT64_MAX_VAL) {
    return link->child;
  }

  parent_node        = (const BMarkovSequenceNode *)nexus_data_slabbed_list_at_const(model->nodes, (uint_large)parent);
  order              = parent_node->order + 1U;
  id                 = nexus_data_slabbed_list_length_get(model->nodes);
  node               = (BMarkovSequenceNode *)nexus_data_slabbed_list_append_uninitialized(model->nodes);
  node->symbol       = symbol;
  node->failure      = failure;
  node->engine_state = UINT64_MAX_VAL;
  node->selected     = UINT64_MAX_VAL;
  node->edges        = NULL;
  node->total_weight = 0U;
  node->order        = order;
  link->child        = id;

  return id;
}

/*
Summary: advances the longest-known suffix without discarding backoff history.
*/
static uint64 b_probability_markov_sequence_advance(const BMarkovSequenceModel *model, uint64 context, BMarkovSequenceSymbolID symbol) {
  BMarkovSequenceKey         key;
  const BMarkovSequenceNode *node;
  const BMarkovSequenceLink *found;

  if (model->descriptor.max_order == 0U) {
    context = 0U;
  }

  for (;;) {
    key.context = context;
    key.symbol  = symbol;
    found       = (const BMarkovSequenceLink *)nexus_data_hashmap_get_const(model->children, &key);

    if (found != NULL && found->child != UINT64_MAX_VAL) {
      return found->child;
    }

    NEXUS_PROGRAM_INVARIANT(context != 0U, "%s", "every registered symbol has a root context");

    node    = (const BMarkovSequenceNode *)nexus_data_slabbed_list_at_const(model->nodes, (uint_large)context);
    context = node->failure;
  }
}

NexusError *blaze_probability_markov_sequence_create(const BMarkovSequenceDescriptor *descriptor, BMarkovSequenceModel **out_model) {
  BMarkovSequenceModel  *model;
  BMarkovSequenceNode   *root;
  NexusDataHashMapConfig config;
  NexusError            *error;

  NEXUS_PROGRAM_PRECONDITION(descriptor != NULL, "%s", "descriptor must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(out_model != NULL, "%s", "out_model must not be NULL");

  *out_model = NULL;

  if (descriptor->kind != BMSK_FIXED && descriptor->kind != BMSK_VARIABLE) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROBABILITY_INVALID_ARGUMENT, "%s", "unknown sequence model kind");
  }

  model             = (BMarkovSequenceModel *)nexus_memory_allocate(NEXUS_SIZEOF(*model));
  model->descriptor = *descriptor;

  if (model->descriptor.min_context_observations == 0U) {
    model->descriptor.min_context_observations = 1U;
  }

  model->nodes         = nexus_data_slabbed_list_create(NEXUS_SIZEOF(BMarkovSequenceNode), 32U, 32U);
  model->children      = NULL;
  model->work          = nexus_data_list_create(NEXUS_SIZEOF(uint64), 8U);
  model->symbol_count  = 0U;
  model->engine        = NULL;
  model->engine_nodes  = nexus_data_list_create(NEXUS_SIZEOF(uint64), 8U);
  model->ready         = FALSE;
  model->all_rows_emit = FALSE;

  /* Structural hashing is deterministic and independent of simulation RNGs. */
  nexus_data_hashmap_config_initialize(&config, NEXUS_SIZEOF(BMarkovSequenceKey), NEXUS_SIZEOF(BMarkovSequenceLink));
  config.seed        = 0U;
  config.seed_is_set = TRUE;
  error              = nexus_data_hashmap_create(&config, &model->children);

  if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
    blaze_probability_markov_sequence_destroy(model);

    return NEXUS_PROGRAM_ERRORS_FORWARD(error);
  }

  root               = (BMarkovSequenceNode *)nexus_data_slabbed_list_append_uninitialized(model->nodes);
  root->symbol       = UINT64_MAX_VAL;
  root->failure      = 0U;
  root->edges        = NULL;
  root->total_weight = 0U;
  root->engine_state = UINT64_MAX_VAL;
  root->selected     = UINT64_MAX_VAL;
  root->order        = 0U;
  *out_model         = model;

  return NEXUS_PROGRAM_ERROR_SUCCESS();
}

void blaze_probability_markov_sequence_destroy(BMarkovSequenceModel *model) {
  uint_large           i;
  uint_large           node_count;
  BMarkovSequenceNode *node;

  NEXUS_PROGRAM_PRECONDITION(model != NULL, "%s", "model must not be NULL");

  if (model->engine != NULL) {
    blaze_probability_markov_model_destroy(model->engine);
  }

  nexus_data_hashmap_destroy(model->children);
  node_count = nexus_data_slabbed_list_length_get(model->nodes);

  for (i = 0; i < node_count; i++) {
    node = (BMarkovSequenceNode *)nexus_data_slabbed_list_at(model->nodes, i);
    nexus_data_list_destroy(node->edges);
  }

  nexus_data_slabbed_list_destroy(model->nodes);
  nexus_data_list_destroy(model->work);
  nexus_data_list_destroy(model->engine_nodes);
  nexus_memory_deallocate(model);
}

BMarkovSequenceSymbolID blaze_probability_markov_sequence_symbol_new(BMarkovSequenceModel *model) {
  BMarkovSequenceSymbolID symbol;

  NEXUS_PROGRAM_PRECONDITION(model != NULL, "%s", "model must not be NULL");

  symbol = model->symbol_count;
  model->symbol_count++;
  (void)b_probability_markov_sequence_child_create(model, 0U, symbol, 0U);
  model->ready = FALSE;

  return symbol;
}

NexusError *blaze_probability_markov_sequence_train(BMarkovSequenceModel *model, const BMarkovSequenceSymbolID *observations,
                                                    uint_large observation_count, uint_large *out_observation_count) {
  BMarkovSequenceNode       *node;
  const BMarkovSequenceNode *root;
  BMarkovSequenceLink       *link;
  BMarkovSequenceEdge       *edge;
  const uint64              *suffixes;
  uint_large                 symbol_count;
  uint_large                 suffix_count;
  uint_large                 reserve_count;
  uint_large                 i;
  uint_large                 j;
  uint64                     context;
  uint64                     suffix;
  uint64                     child;

  NEXUS_PROGRAM_PRECONDITION(model != NULL, "%s", "model must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(observations != NULL || observation_count == 0U, "%s", "nonempty observations must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(out_observation_count != NULL, "%s", "out_observation_count must not be NULL");

  *out_observation_count = 0U;
  symbol_count           = (uint_large)model->symbol_count;

  for (i = 0; i < observation_count; i++) {
    if (observations[i] >= symbol_count) {
      return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_SEQUENCE_INVALID_SYMBOL, "%s", "training symbol is outside the vocabulary");
    }
  }

  if (observation_count == 0U) {
    return NEXUS_PROGRAM_ERROR_SUCCESS();
  }

  reserve_count = model->descriptor.max_order;

  if (reserve_count >= observation_count) {
    reserve_count = observation_count - 1U;
  }

  nexus_data_list_reserve(model->work, reserve_count + 1U);
  model->ready = FALSE;
  context      = 0U;
  root         = (const BMarkovSequenceNode *)nexus_data_slabbed_list_at_const(model->nodes, 0U);

  for (i = 0; i < observation_count; i++) {
    /* Every context count is bounded by the root count. Check once before
       updating any suffix, so an overflow cannot partially learn a symbol. */
    if (root->total_weight == UINT64_MAX_VAL) {
      return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_MARKOV_WEIGHT_OVERFLOW, "%s", "sequence observation count would overflow");
    }

    nexus_data_list_clear(model->work);
    suffix = context;

    for (;;) {
      nexus_data_list_append(model->work, &suffix);
      node = (BMarkovSequenceNode *)nexus_data_slabbed_list_at(model->nodes, (uint_large)suffix);

      if (model->descriptor.kind == BMSK_VARIABLE || suffix == 0U || node->order == model->descriptor.max_order) {
        link = b_probability_markov_sequence_edge_get(model, suffix, observations[i]);
        edge = (BMarkovSequenceEdge *)nexus_data_list_at(node->edges, link->edge_index);
        edge->weight++;
        node->total_weight++;
      }

      if (suffix == 0U) {
        break;
      }

      suffix = node->failure;
    }

    suffix_count = nexus_data_list_length_get(model->work);
    suffixes     = (const uint64 *)nexus_data_list_data_get_const(model->work);
    child        = 0U;

    /* Shorter extensions are interned first, giving every new context its
       already-existing longest proper suffix. No history-window copying. */
    for (j = suffix_count; j > 0U; j--) {
      suffix = suffixes[j - 1U];
      node   = (BMarkovSequenceNode *)nexus_data_slabbed_list_at(model->nodes, (uint_large)suffix);

      if (node->order < model->descriptor.max_order || suffix == 0U) {
        child = b_probability_markov_sequence_child_create(model, suffix, observations[i], child);
      }
    }

    context                = model->descriptor.max_order == 0U ? 0U : child;
    *out_observation_count = i + 1U;
  }

  return NEXUS_PROGRAM_ERROR_SUCCESS();
}

NexusError *blaze_probability_markov_sequence_compile(BMarkovSequenceModel *model) {
  BMarkovModel              *engine;
  BMarkovSequenceNode       *node;
  const BMarkovSequenceNode *candidate;
  const BMarkovSequenceNode *destination;
  const BMarkovSequenceEdge *edges;
  NexusError                *error;
  uint_large                 node_count;
  uint_large                 transition_count;
  uint_large                 i;
  uint_large                 j;
  uint64                     selected;
  uint64                     target;
  uint64                     node_id;
  boolean                    has_emissions;
  boolean                    all_rows_emit;

  NEXUS_PROGRAM_PRECONDITION(model != NULL, "%s", "model must not be NULL");

  if (model->ready) {
    return NEXUS_PROGRAM_ERROR_SUCCESS();
  }

  candidate = (const BMarkovSequenceNode *)nexus_data_slabbed_list_at_const(model->nodes, 0U);

  if (candidate->total_weight == 0U) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_SEQUENCE_UNTRAINED, "%s", "no sequence observations have been learned");
  }

  engine = blaze_probability_markov_model_create();
  nexus_data_list_clear(model->engine_nodes);
  node_count    = nexus_data_slabbed_list_length_get(model->nodes);
  has_emissions = FALSE;
  all_rows_emit = TRUE;

  for (i = 0; i < node_count; i++) {
    node               = (BMarkovSequenceNode *)nexus_data_slabbed_list_at(model->nodes, i);
    node->engine_state = UINT64_MAX_VAL;
    node->selected     = UINT64_MAX_VAL;

    if (model->descriptor.kind == BMSK_FIXED && model->descriptor.max_order != 0U && node->order != model->descriptor.max_order) {
      continue;
    }

    selected = model->descriptor.max_order == 0U ? 0U : i;

    for (;;) {
      candidate = (const BMarkovSequenceNode *)nexus_data_slabbed_list_at_const(model->nodes, (uint_large)selected);

      if (candidate->total_weight != 0U &&
          (model->descriptor.kind == BMSK_FIXED || selected == 0U || candidate->total_weight >= model->descriptor.min_context_observations)) {
        node->selected = selected;
        has_emissions  = TRUE;
        break;
      }

      if (model->descriptor.kind == BMSK_FIXED || selected == 0U) {
        all_rows_emit = FALSE;
        break;
      }

      selected = candidate->failure;
    }

    node->engine_state = blaze_probability_markov_model_state_new(engine);
    node_id            = i;
    nexus_data_list_append(model->engine_nodes, &node_id);
  }

  if (!has_emissions) {
    blaze_probability_markov_model_destroy(engine);

    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_SEQUENCE_UNTRAINED, "%s", "no observed context has a successor at the requested order");
  }

  for (i = 0; i < node_count; i++) {
    node = (BMarkovSequenceNode *)nexus_data_slabbed_list_at(model->nodes, i);

    if (node->engine_state == UINT64_MAX_VAL || node->selected == UINT64_MAX_VAL) {
      continue;
    }

    candidate        = (const BMarkovSequenceNode *)nexus_data_slabbed_list_at_const(model->nodes, (uint_large)node->selected);
    transition_count = candidate->edges == NULL ? 0U : nexus_data_list_length_get(candidate->edges);
    edges            = candidate->edges == NULL ? NULL : (const BMarkovSequenceEdge *)nexus_data_list_data_get_const(candidate->edges);

    for (j = 0; j < transition_count; j++) {
      if (edges[j].weight == 0U) {
        continue;
      }

      target      = b_probability_markov_sequence_advance(model, i, edges[j].symbol);
      destination = (const BMarkovSequenceNode *)nexus_data_slabbed_list_at_const(model->nodes, (uint_large)target);
      NEXUS_PROGRAM_INVARIANT(destination->engine_state != UINT64_MAX_VAL, "%s", "compiled transition must target an active context");

      error = blaze_probability_markov_model_transition_set(engine, node->engine_state, destination->engine_state, edges[j].weight);

      if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
        blaze_probability_markov_model_destroy(engine);

        return NEXUS_PROGRAM_ERRORS_FORWARD(error);
      }
    }
  }

  if (model->engine != NULL) {
    blaze_probability_markov_model_destroy(model->engine);
  }

  model->engine        = engine;
  model->all_rows_emit = all_rows_emit;
  model->ready         = TRUE;

  return NEXUS_PROGRAM_ERROR_SUCCESS();
}

NexusError *blaze_probability_markov_sequence_context_state_get(const BMarkovSequenceModel *model, const BMarkovSequenceSymbolID *history,
                                                                uint_large history_count, BMarkovModelStateID *out_state) {
  const BMarkovSequenceNode *node;
  uint_large                 symbol_count;
  uint_large                 start;
  uint_large                 i;
  uint64                     context;

  NEXUS_PROGRAM_PRECONDITION(model != NULL, "%s", "model must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(history != NULL || history_count == 0U, "%s", "nonempty history must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(out_state != NULL, "%s", "out_state must not be NULL");

  if (!model->ready) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_SEQUENCE_NOT_COMPILED, "%s", "sequence model must be compiled after mutation");
  }

  symbol_count = (uint_large)model->symbol_count;

  for (i = 0; i < history_count; i++) {
    if (history[i] >= symbol_count) {
      return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_SEQUENCE_INVALID_SYMBOL, "%s", "history symbol is outside the vocabulary");
    }
  }

  if (model->descriptor.kind == BMSK_FIXED && history_count < model->descriptor.max_order) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_SEQUENCE_CONTEXT_UNAVAILABLE, "%s", "fixed-order history is too short");
  }

  context = 0U;
  start   = history_count > model->descriptor.max_order ? history_count - model->descriptor.max_order : 0U;

  for (i = start; i < history_count; i++) {
    context = b_probability_markov_sequence_advance(model, context, history[i]);
  }

  node = (const BMarkovSequenceNode *)nexus_data_slabbed_list_at_const(model->nodes, (uint_large)context);

  if (node->engine_state == UINT64_MAX_VAL) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_SEQUENCE_CONTEXT_UNAVAILABLE, "%s", "fixed-order context was not observed");
  }

  *out_state = node->engine_state;

  return NEXUS_PROGRAM_ERROR_SUCCESS();
}

NexusError *blaze_probability_markov_sequence_engine_get(const BMarkovSequenceModel *model, const BMarkovModel **out_engine,
                                                         uint_large *out_state_count) {
  NEXUS_PROGRAM_PRECONDITION(model != NULL, "%s", "model must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(out_engine != NULL, "%s", "out_engine must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(out_state_count != NULL, "%s", "out_state_count must not be NULL");

  if (!model->ready) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_SEQUENCE_NOT_COMPILED, "%s", "sequence model must be compiled after mutation");
  }

  *out_engine      = model->engine;
  *out_state_count = nexus_data_list_length_get(model->engine_nodes);

  return NEXUS_PROGRAM_ERROR_SUCCESS();
}

NexusError *blaze_probability_markov_sequence_state_get(const BMarkovSequenceModel *model, BMarkovModelStateID state_id,
                                                        BMarkovSequenceStateDescriptor *out_state) {
  const BMarkovSequenceNode *node;
  const BMarkovSequenceNode *selected;
  uint64                     context;

  NEXUS_PROGRAM_PRECONDITION(model != NULL, "%s", "model must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(out_state != NULL, "%s", "out_state must not be NULL");

  if (!model->ready) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_SEQUENCE_NOT_COMPILED, "%s", "sequence model must be compiled after mutation");
  }

  if (state_id >= nexus_data_list_length_get(model->engine_nodes)) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_MARKOV_INVALID_STATE, "%s", "compiled state ID is outside the model");
  }

  context  = *(const uint64 *)nexus_data_list_at_const(model->engine_nodes, (uint_large)state_id);
  node     = (const BMarkovSequenceNode *)nexus_data_slabbed_list_at_const(model->nodes, (uint_large)context);
  selected = NULL;

  if (node->selected != UINT64_MAX_VAL) {
    selected = (const BMarkovSequenceNode *)nexus_data_slabbed_list_at_const(model->nodes, (uint_large)node->selected);
  }

  out_state->context_order     = model->descriptor.max_order == 0U ? 0U : node->order;
  out_state->selected_order    = selected == NULL ? 0U : selected->order;
  out_state->has_symbol        = node->order != 0U;
  out_state->has_distribution  = selected != NULL;
  out_state->last_symbol       = node->symbol;
  out_state->observation_count = selected == NULL ? 0U : selected->total_weight;

  return NEXUS_PROGRAM_ERROR_SUCCESS();
}

NexusError *blaze_probability_markov_sequence_next_distribution_get(const BMarkovSequenceModel *model, const BMarkovSequenceSymbolID *history,
                                                                    uint_large history_count, real64 *out_probabilities, uint_large output_capacity,
                                                                    uint32 *out_selected_order) {
  BMarkovModelStateID        state_id;
  const BMarkovSequenceNode *node;
  const BMarkovSequenceNode *selected;
  const BMarkovSequenceEdge *edges;
  uint_large                 symbol_count;
  uint_large                 edge_count;
  uint_large                 i;
  uint64                     context;
  real64                     scale;
  NexusError                *error;

  NEXUS_PROGRAM_PRECONDITION(model != NULL, "%s", "model must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(out_probabilities != NULL, "%s", "out_probabilities must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(out_selected_order != NULL, "%s", "out_selected_order must not be NULL");

  state_id = UINT64_MAX_VAL;
  error    = blaze_probability_markov_sequence_context_state_get(model, history, history_count, &state_id);

  if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
    return NEXUS_PROGRAM_ERRORS_FORWARD(error);
  }

  symbol_count = (uint_large)model->symbol_count;

  if (output_capacity < symbol_count) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_MARKOV_OUTPUT_CAPACITY, "%s", "next-symbol output needs one entry per symbol");
  }

  context = *(const uint64 *)nexus_data_list_at_const(model->engine_nodes, (uint_large)state_id);
  node    = (const BMarkovSequenceNode *)nexus_data_slabbed_list_at_const(model->nodes, (uint_large)context);

  if (node->selected == UINT64_MAX_VAL) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_SEQUENCE_CONTEXT_UNAVAILABLE, "%s", "fixed-order context has no observed successor");
  }

  selected   = (const BMarkovSequenceNode *)nexus_data_slabbed_list_at_const(model->nodes, (uint_large)node->selected);
  edge_count = nexus_data_list_length_get(selected->edges);
  edges      = (const BMarkovSequenceEdge *)nexus_data_list_data_get_const(selected->edges);
  scale      = 1.0 / (real64)selected->total_weight;

  for (i = 0; i < symbol_count; i++) {
    out_probabilities[i] = 0.0;
  }

  for (i = 0; i < edge_count; i++) {
    out_probabilities[(uint_large)edges[i].symbol] = (real64)edges[i].weight * scale;
  }

  *out_selected_order = selected->order;

  return NEXUS_PROGRAM_ERROR_SUCCESS();
}

NexusError *blaze_probability_markov_sequence_sample(const BMarkovSequenceModel *model, NexusRandomGenerator *rng,
                                                     const BMarkovSequenceSymbolID *history, uint_large history_count,
                                                     BMarkovSequenceSymbolID *out_symbols, uint_large output_capacity, uint_large sample_count,
                                                     uint_large *out_count) {
  BMarkovModelStateID        state_id;
  BMarkovModelStateID        next_state;
  const BMarkovSequenceNode *node;
  uint64                     context;
  uint_large                 written;
  uint_large                 i;
  NexusError                *error;

  NEXUS_PROGRAM_PRECONDITION(model != NULL, "%s", "model must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(rng != NULL, "%s", "rng must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(out_symbols != NULL || sample_count == 0U, "%s", "nonempty output must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(out_count != NULL, "%s", "out_count must not be NULL");

  *out_count = 0U;

  if (sample_count > output_capacity) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_MARKOV_OUTPUT_CAPACITY, "%s", "sequence output capacity is smaller than the sample count");
  }

  state_id = UINT64_MAX_VAL;
  error    = blaze_probability_markov_sequence_context_state_get(model, history, history_count, &state_id);

  if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
    return NEXUS_PROGRAM_ERRORS_FORWARD(error);
  }

  if (model->all_rows_emit) {
    /* Both public ID types are uint64. Translate the completed prefix in
       place; the probability engine owns the full stochastic traversal. */
    error = blaze_probability_markov_model_sample(model->engine, rng, state_id, out_symbols, output_capacity, sample_count, out_count);

    for (i = 0; i < *out_count; i++) {
      context        = *(const uint64 *)nexus_data_list_at_const(model->engine_nodes, (uint_large)out_symbols[i]);
      node           = (const BMarkovSequenceNode *)nexus_data_slabbed_list_at_const(model->nodes, (uint_large)context);
      out_symbols[i] = node->symbol;
    }

    if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
      return NEXUS_PROGRAM_ERRORS_FORWARD(error);
    }

    return NEXUS_PROGRAM_ERROR_SUCCESS();
  }

  for (i = 0; i < sample_count; i++) {
    context = *(const uint64 *)nexus_data_list_at_const(model->engine_nodes, (uint_large)state_id);
    node    = (const BMarkovSequenceNode *)nexus_data_slabbed_list_at_const(model->nodes, (uint_large)context);

    if (node->selected == UINT64_MAX_VAL) {
      return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_SEQUENCE_CONTEXT_UNAVAILABLE, "%s",
                                         "fixed-order generation reached a context with no successor");
    }

    next_state = UINT64_MAX_VAL;
    error      = blaze_probability_markov_model_sample(model->engine, rng, state_id, &next_state, 1U, 1U, &written);

    if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
      return NEXUS_PROGRAM_ERRORS_FORWARD(error);
    }

    context        = *(const uint64 *)nexus_data_list_at_const(model->engine_nodes, (uint_large)next_state);
    node           = (const BMarkovSequenceNode *)nexus_data_slabbed_list_at_const(model->nodes, (uint_large)context);
    out_symbols[i] = node->symbol;
    state_id       = next_state;
    *out_count     = i + 1U;
  }

  return NEXUS_PROGRAM_ERROR_SUCCESS();
}
