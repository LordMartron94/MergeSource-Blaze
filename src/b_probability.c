#include <nexus.h>

#include "../blaze.h"
#include "./b_internal.h"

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

/* Scalar configuration is detached; owned normalization caches are private. */
struct BProbabilityDistribution {
  BProbabilityDistributionDescriptor descriptor;
  real64                             log_normalizer;
  union {
    struct {
      real64 log_scale;
    } scaled;
    struct {
      real64 log_degrees;
      real64 log_scale;
      real64 log_beta;
    } student;
    struct {
      real64 log_ratio;
      real64 log_beta;
    } f;
    struct {
      real64 log_beta;
    } beta;
    struct {
      real64 log_success;
      real64 log_failure;
    } discrete;
  } cache;
};

static BMathStatus b_probability_distribution_prepare(const BProbabilityDistributionDescriptor *descriptor, BProbabilityDistribution *out) {
  BMathStatus status;
  real64      first;
  real64      second;
  real64      location;
  real64      scale;
  real64      logarithms[2];
  real64      log_width;
  out->descriptor     = *descriptor;
  out->log_normalizer = 0;
  nexus_memory_bytes_clear(&out->cache, NEXUS_SIZEOF(out->cache));
  first    = 0;
  location = 0;
  if (descriptor->kind >= BPD_BERNOULLI && descriptor->kind < BPD_KIND_COUNT) {
    switch (descriptor->kind) {
    case BPD_BERNOULLI:
      first = descriptor->parameters.bernoulli.probability;
      break;
    case BPD_BINOMIAL:
      if (descriptor->parameters.binomial.trials > (uint64)BLAZE_PROBABILITY_COUNT_MAX_F64) {
        return BMS_INVALID_ARGUMENT;
      }
      first = descriptor->parameters.binomial.probability;
      break;
    case BPD_POISSON:
      first = descriptor->parameters.poisson.rate;
      if (!blaze_numerics_is_finitef64(first) || first < 0 || first > BLAZE_PROBABILITY_COUNT_MAX_F64) {
        return BMS_INVALID_ARGUMENT;
      }
      return BMS_SUCCESS;
    case BPD_GEOMETRIC:
      first = descriptor->parameters.geometric.probability;
      if (first == 0) {
        return BMS_INVALID_ARGUMENT;
      }
      break;
    case BPD_NEGATIVE_BINOMIAL:
      first  = descriptor->parameters.negative_binomial.probability;
      second = descriptor->parameters.negative_binomial.successes;
      if (first == 0 || !blaze_numerics_is_finitef64(second) || second <= 0 || second > BLAZE_PROBABILITY_COUNT_MAX_F64) {
        return BMS_INVALID_ARGUMENT;
      }
      break;
    default:
      return BMS_INVALID_ARGUMENT;
    }
    if (!blaze_numerics_is_finitef64(first) || first < 0 || first > 1) {
      return BMS_INVALID_ARGUMENT;
    }
    out->cache.discrete.log_success = blaze_numerics_logf64(first);
    out->cache.discrete.log_failure = blaze_numerics_log1pf64(-first);
    return BMS_SUCCESS;
  }
  switch (descriptor->kind) {
  case BPD_NORMAL:
    location = descriptor->parameters.normal.mean;
    scale    = descriptor->parameters.normal.standard_deviation;
    break;
  case BPD_LOGNORMAL:
    location = descriptor->parameters.lognormal.mean_log;
    scale    = descriptor->parameters.lognormal.standard_deviation_log;
    break;
  case BPD_CAUCHY:
    location = descriptor->parameters.cauchy.location;
    scale    = descriptor->parameters.cauchy.scale;
    break;
  case BPD_LAPLACE:
    location = descriptor->parameters.laplace.location;
    scale    = descriptor->parameters.laplace.scale;
    break;
  case BPD_LOGISTIC:
    location = descriptor->parameters.logistic.location;
    scale    = descriptor->parameters.logistic.scale;
    break;
  case BPD_UNIFORM:
    first  = descriptor->parameters.uniform.minimum;
    second = descriptor->parameters.uniform.maximum;
    if (!blaze_numerics_is_finitef64(first) || !blaze_numerics_is_finitef64(second) || first >= second) {
      return BMS_INVALID_ARGUMENT;
    }
    if (blaze_numerics_is_finitef64(second - first)) {
      log_width = blaze_numerics_logf64(second - first);
    } else {
      logarithms[0] = blaze_numerics_logf64(blaze_numerics_fabsf64(first));
      logarithms[1] = blaze_numerics_logf64(blaze_numerics_fabsf64(second));
      status        = blaze_numerics_log_sum_expf64(logarithms, 2U, &log_width);
      if (status != BMS_SUCCESS) {
        return status;
      }
    }
    out->log_normalizer = -log_width;
    return BMS_SUCCESS;
  case BPD_EXPONENTIAL:
    first = descriptor->parameters.exponential.rate;
    if (!blaze_numerics_is_finitef64(first) || first <= 0) {
      return BMS_INVALID_ARGUMENT;
    }
    out->log_normalizer = blaze_numerics_logf64(first);
    return BMS_SUCCESS;
  case BPD_GAMMA:
    first = descriptor->parameters.gamma.shape;
    scale = descriptor->parameters.gamma.scale;
    break;
  case BPD_CHI_SQUARED:
    first = descriptor->parameters.chi_squared.degrees_of_freedom;
    if (!blaze_numerics_is_finitef64(first) || first <= 0) {
      return BMS_INVALID_ARGUMENT;
    }
    first /= 2;
    if (first == 0) {
      return BMS_NONFINITE;
    }
    scale = 2;
    break;
  case BPD_WEIBULL:
    first = descriptor->parameters.weibull.shape;
    scale = descriptor->parameters.weibull.scale;
    break;
  case BPD_BETA:
    first  = descriptor->parameters.beta.alpha;
    second = descriptor->parameters.beta.beta;
    if (!blaze_numerics_is_finitef64(first) || !blaze_numerics_is_finitef64(second) || first <= 0 || second <= 0) {
      return BMS_INVALID_ARGUMENT;
    }
    status = blaze_numerics_log_betaf64(first, second, &out->cache.beta.log_beta);
    if (status != BMS_SUCCESS) {
      return status;
    }
    out->log_normalizer = -out->cache.beta.log_beta;
    return BMS_SUCCESS;
  case BPD_STUDENT_T:
    first    = descriptor->parameters.student_t.degrees_of_freedom;
    location = descriptor->parameters.student_t.location;
    scale    = descriptor->parameters.student_t.scale;
    break;
  case BPD_F:
    first  = descriptor->parameters.f.numerator_degrees;
    second = descriptor->parameters.f.denominator_degrees;
    if (!blaze_numerics_is_finitef64(first) || !blaze_numerics_is_finitef64(second) || first <= 0 || second <= 0) {
      return BMS_INVALID_ARGUMENT;
    }
    if (first / 2 == 0 || second / 2 == 0) {
      return BMS_NONFINITE;
    }
    status = blaze_numerics_log_betaf64(first / 2, second / 2, &out->cache.f.log_beta);
    if (status != BMS_SUCCESS) {
      return status;
    }
    out->cache.f.log_ratio = blaze_numerics_logf64(first) - blaze_numerics_logf64(second);
    out->log_normalizer    = first == 2 ? out->cache.f.log_ratio - out->cache.f.log_beta : 0;
    return blaze_numerics_is_finitef64(out->log_normalizer) ? BMS_SUCCESS : BMS_NONFINITE;
  default:
    return BMS_INVALID_ARGUMENT;
  }
  if (!blaze_numerics_is_finitef64(location) || !blaze_numerics_is_finitef64(scale) || scale <= 0) {
    return BMS_INVALID_ARGUMENT;
  }
  out->cache.scaled.log_scale = blaze_numerics_logf64(scale);
  switch (descriptor->kind) {
  case BPD_NORMAL:
  case BPD_LOGNORMAL:
    out->log_normalizer = -out->cache.scaled.log_scale - (0.5 * blaze_numerics_logf64(BLAZE_NUMERICS_TAU_F64));
    break;
  case BPD_CAUCHY:
    out->log_normalizer = -out->cache.scaled.log_scale - blaze_numerics_logf64(BLAZE_NUMERICS_PI_F64);
    break;
  case BPD_LAPLACE:
    out->log_normalizer = -out->cache.scaled.log_scale - BLAZE_NUMERICS_LN_2_F64;
    break;
  case BPD_LOGISTIC:
    out->log_normalizer = -out->cache.scaled.log_scale;
    break;
  case BPD_GAMMA:
  case BPD_CHI_SQUARED:
    if (!blaze_numerics_is_finitef64(first) || first <= 0) {
      return BMS_INVALID_ARGUMENT;
    }
    /* The centered gamma kernel supplies normalization at each value. */
    out->log_normalizer = 0;
    break;
  case BPD_WEIBULL:
    if (!blaze_numerics_is_finitef64(first) || first <= 0) {
      return BMS_INVALID_ARGUMENT;
    }
    out->log_normalizer = blaze_numerics_logf64(first) - out->cache.scaled.log_scale;
    break;
  case BPD_STUDENT_T:
    if (!blaze_numerics_is_finitef64(first) || first <= 0) {
      return BMS_INVALID_ARGUMENT;
    }
    if (first / 2 == 0) {
      return BMS_NONFINITE;
    }
    out->cache.student.log_scale   = blaze_numerics_logf64(scale);
    out->cache.student.log_degrees = blaze_numerics_logf64(first);
    status                         = blaze_numerics_log_betaf64(first / 2, 0.5, &out->cache.student.log_beta);
    if (status != BMS_SUCCESS) {
      return status;
    }
    out->log_normalizer = -out->cache.student.log_scale - (0.5 * out->cache.student.log_degrees) - out->cache.student.log_beta;
    break;
  default:
    return BMS_INVALID_ARGUMENT;
  }
  return blaze_numerics_is_finitef64(out->log_normalizer) ? BMS_SUCCESS : BMS_NONFINITE;
}

BMathStatus blaze_probability_distribution_create(const BProbabilityDistributionDescriptor *descriptor, BProbabilityDistribution **out_model) {
  BProbabilityDistribution  candidate;
  BProbabilityDistribution *model;
  BMathStatus               status;
  NEXUS_PROGRAM_PRECONDITION(descriptor != NULL && out_model != NULL, "%s", "distribution configuration/output must not be NULL");
  status = b_probability_distribution_prepare(descriptor, &candidate);
  if (status != BMS_SUCCESS) {
    return status;
  }
  model      = (BProbabilityDistribution *)nexus_memory_allocate(NEXUS_SIZEOF(*model));
  *model     = candidate;
  *out_model = model;
  return BMS_SUCCESS;
}

BMathStatus blaze_probability_distribution_parameters_set(BProbabilityDistribution *model, const BProbabilityDistributionDescriptor *descriptor) {
  BProbabilityDistribution candidate;
  BMathStatus              status;
  NEXUS_PROGRAM_PRECONDITION(model != NULL && descriptor != NULL, "%s", "distribution configuration/model must not be NULL");
  status = b_probability_distribution_prepare(descriptor, &candidate);
  if (status != BMS_SUCCESS) {
    return status;
  }
  *model = candidate;
  return BMS_SUCCESS;
}

void blaze_probability_distribution_descriptor_get(const BProbabilityDistribution *model, BProbabilityDistributionDescriptor *out) {
  NEXUS_PROGRAM_PRECONDITION(model != NULL && out != NULL, "%s", "distribution descriptor pointers must not be NULL");
  *out = model->descriptor;
}

void blaze_probability_distribution_destroy(BProbabilityDistribution *model) {
  NEXUS_PROGRAM_PRECONDITION(model != NULL, "%s", "distribution model must not be NULL");
  nexus_memory_deallocate(model);
}

/* The common location/scale path needs no logarithms. */
static real64 b_probability_standardized_value(real64 value, real64 location, real64 scale) {
  real64 delta;
  delta = value - location;
  return blaze_numerics_is_finitef64(delta) ? delta / scale : (value / scale) - (location / scale);
}

/* Log magnitudes preserve heavy tails even when standardized z overflows. */
static BMathStatus b_probability_standardize(real64 value, real64 location, real64 scale, real64 log_scale, real64 *out_standard,
                                             real64 *out_log_magnitude) {
  real64      delta;
  real64      logarithms[2];
  real64      log_delta;
  BMathStatus status;
  delta = value - location;
  if (blaze_numerics_is_finitef64(delta)) {
    *out_standard      = delta / scale;
    *out_log_magnitude = delta == 0 ? -BLAZE_NUMERICS_INFINITY_F64 : blaze_numerics_logf64(blaze_numerics_fabsf64(delta)) - log_scale;
    return BMS_SUCCESS;
  }
  *out_standard = (value / scale) - (location / scale);
  logarithms[0] = blaze_numerics_logf64(blaze_numerics_fabsf64(value));
  logarithms[1] = blaze_numerics_logf64(blaze_numerics_fabsf64(location));
  status        = blaze_numerics_log_sum_expf64(logarithms, 2U, &log_delta);
  if (status != BMS_SUCCESS) {
    return status;
  }
  *out_log_magnitude = log_delta - log_scale;
  return BMS_SUCCESS;
}

static boolean b_probability_discrete_point(const BProbabilityDistribution *model, real64 *out) {
  const BProbabilityDistributionDescriptor *descriptor;
  real64                                    probability;
  descriptor = &model->descriptor;
  switch (descriptor->kind) {
  case BPD_BERNOULLI:
    probability = descriptor->parameters.bernoulli.probability;
    if (probability == 0 || probability == 1) {
      *out = probability;
      return TRUE;
    }
    break;
  case BPD_BINOMIAL:
    probability = descriptor->parameters.binomial.probability;
    if (descriptor->parameters.binomial.trials == 0 || probability == 0 || probability == 1) {
      *out = probability == 1 ? (real64)descriptor->parameters.binomial.trials : 0;
      return TRUE;
    }
    break;
  case BPD_POISSON:
    if (descriptor->parameters.poisson.rate == 0) {
      *out = 0;
      return TRUE;
    }
    break;
  case BPD_GEOMETRIC:
  case BPD_NEGATIVE_BINOMIAL:
    probability =
        descriptor->kind == BPD_GEOMETRIC ? descriptor->parameters.geometric.probability : descriptor->parameters.negative_binomial.probability;
    if (probability == 1) {
      *out = 0;
      return TRUE;
    }
    break;
  default:
    break;
  }
  return FALSE;
}

static BMathStatus b_probability_discrete_log_mass(const BProbabilityDistribution *model, real64 observation, real64 *out) {
  const BProbabilityDistributionDescriptor *descriptor;
  BMathStatus                               status;
  real64                                    point;
  real64                                    count;
  real64                                    remainder;
  real64                                    parameter;
  real64                                    logarithm;
  real64                                    result;
  if (observation < 0 || observation != blaze_numerics_floorf64(observation)) {
    *out = -BLAZE_NUMERICS_INFINITY_F64;
    return BMS_SUCCESS;
  }
  descriptor = &model->descriptor;
  if (b_probability_discrete_point(model, &point)) {
    *out = observation == point ? 0 : -BLAZE_NUMERICS_INFINITY_F64;
    return BMS_SUCCESS;
  }
  if (descriptor->kind == BPD_BERNOULLI) {
    if (observation == 0) {
      *out = model->cache.discrete.log_failure;
    } else if (observation == 1) {
      *out = model->cache.discrete.log_success;
    } else {
      *out = -BLAZE_NUMERICS_INFINITY_F64;
    }
    return BMS_SUCCESS;
  }
  count = descriptor->kind == BPD_BINOMIAL ? (real64)descriptor->parameters.binomial.trials : BLAZE_PROBABILITY_COUNT_MAX_F64;
  if (observation > count) {
    if (descriptor->kind != BPD_BINOMIAL) {
      return BMS_ROUNDOFF;
    }
    *out = -BLAZE_NUMERICS_INFINITY_F64;
    return BMS_SUCCESS;
  }
  switch (descriptor->kind) {
  case BPD_BINOMIAL:
    remainder = count - observation;
    if (observation == 0 || remainder == 0) {
      result = count * (observation == 0 ? model->cache.discrete.log_failure : model->cache.discrete.log_success);
    } else {
      status = blaze_numerics_beta_log_kernelf64(observation, remainder, descriptor->parameters.binomial.probability, 8 * REAL64_EPSILON, 128U,
                                                 &logarithm);
      if (status != BMS_SUCCESS) {
        return status;
      }
      result = logarithm + blaze_numerics_logf64(count) - blaze_numerics_logf64(observation) - blaze_numerics_logf64(remainder);
    }
    break;
  case BPD_POISSON:
    parameter = descriptor->parameters.poisson.rate;
    if (observation == 0) {
      result = -parameter;
    } else {
      status = blaze_numerics_gamma_log_kernelf64(observation, parameter, 8 * REAL64_EPSILON, 128U, &logarithm);
      if (status != BMS_SUCCESS) {
        return status;
      }
      result = logarithm - blaze_numerics_logf64(observation);
    }
    break;
  case BPD_GEOMETRIC:
    result = model->cache.discrete.log_success + (observation * model->cache.discrete.log_failure);
    break;
  case BPD_NEGATIVE_BINOMIAL:
    parameter = descriptor->parameters.negative_binomial.successes;
    if (observation == 0) {
      result = parameter * model->cache.discrete.log_success;
    } else {
      status = blaze_numerics_beta_log_kernelf64(parameter, observation, descriptor->parameters.negative_binomial.probability, 8 * REAL64_EPSILON,
                                                 128U, &logarithm);
      if (status != BMS_SUCCESS) {
        return status;
      }
      result = logarithm - blaze_numerics_logf64(observation);
    }
    break;
  default:
    return BMS_INVALID_ARGUMENT;
  }
  if (blaze_numerics_is_nanf64(result) || result == BLAZE_NUMERICS_INFINITY_F64) {
    return BMS_NONFINITE;
  }
  *out = result;
  return BMS_SUCCESS;
}

static BMathStatus b_probability_discrete_cdf(const BProbabilityDistribution *model, real64 value, real64 tolerance, uint32 maximum_iterations,
                                              real64 *out_lower, real64 *out_upper, BSpecialFunctionResult *result) {
  const BProbabilityDistributionDescriptor *descriptor;
  real64                                    point;
  real64                                    count;
  real64                                    tail;
  real64                                    lower_tail;
  real64                                    upper_tail;
  BMathStatus                               status;
  descriptor              = &model->descriptor;
  result->iterations      = 0;
  result->relative_update = 0;
  if (value < 0) {
    *out_lower = 0;
    *out_upper = 1;
    return BMS_SUCCESS;
  }
  if (b_probability_discrete_point(model, &point)) {
    *out_lower = value < point ? 0 : 1;
    *out_upper = 1 - *out_lower;
    return BMS_SUCCESS;
  }
  if (descriptor->kind == BPD_BERNOULLI) {
    *out_lower = value < 1 ? 1 - descriptor->parameters.bernoulli.probability : 1;
    *out_upper = value < 1 ? descriptor->parameters.bernoulli.probability : 0;
    return BMS_SUCCESS;
  }
  if (descriptor->kind == BPD_BINOMIAL && value >= (real64)descriptor->parameters.binomial.trials) {
    *out_lower = 1;
    *out_upper = 0;
    return BMS_SUCCESS;
  }
  count = blaze_numerics_floorf64(value);
  if (count > BLAZE_PROBABILITY_COUNT_MAX_F64) {
    return BMS_ROUNDOFF;
  }
  switch (descriptor->kind) {
  case BPD_BINOMIAL:
    status = blaze_numerics_beta_regularizedf64(count + 1, (real64)descriptor->parameters.binomial.trials - count,
                                                descriptor->parameters.binomial.probability, tolerance, maximum_iterations, &lower_tail, &upper_tail,
                                                result);
    if (status == BMS_SUCCESS) {
      *out_lower = upper_tail;
      *out_upper = lower_tail;
    }
    return status;
  case BPD_POISSON:
    status = blaze_numerics_gamma_regularizedf64(count + 1, descriptor->parameters.poisson.rate, tolerance, maximum_iterations, &lower_tail,
                                                 &upper_tail, result);
    if (status == BMS_SUCCESS) {
      *out_lower = upper_tail;
      *out_upper = lower_tail;
    }
    return status;
  case BPD_NEGATIVE_BINOMIAL:
    return blaze_numerics_beta_regularizedf64(descriptor->parameters.negative_binomial.successes, count + 1,
                                              descriptor->parameters.negative_binomial.probability, tolerance, maximum_iterations, out_lower,
                                              out_upper, result);
  case BPD_GEOMETRIC:
    if (descriptor->parameters.geometric.probability == 0.5 && count <= 52) {
      tail       = blaze_numerics_ldexpf64(1, -((int32)count + 1));
      *out_lower = 1 - tail;
      *out_upper = tail;
      return BMS_SUCCESS;
    }
    tail       = (count + 1) * model->cache.discrete.log_failure;
    *out_lower = -blaze_numerics_expm1f64(tail);
    *out_upper = blaze_numerics_expf64(tail);
    return BMS_SUCCESS;
  default:
    return BMS_INVALID_ARGUMENT;
  }
}

static BMathStatus b_probability_discrete_quantile(const BProbabilityDistribution *model, real64 probability, uint32 maximum_evaluations,
                                                   uint32 maximum_cdf_iterations, BCalculusResultf64 *out) {
  BCalculusResultf64     candidate;
  BSpecialFunctionResult diagnostics;
  BMathStatus            status;
  uint64                 lower;
  uint64                 upper;
  uint64                 middle;
  real64                 left_tail;
  real64                 right_tail;
  real64                 point;
  real64                 sum;
  real64                 recovered;
  real64                 correction;
  real64                 difference;
  real64                 selected_tail;
  real64                 target_tail;
  real64                 parameter;
  boolean                exact_tail;
  boolean                reached;
  nexus_memory_object_clear(candidate);
  if (b_probability_discrete_point(model, &point)) {
    candidate.value = point;
    *out            = candidate;
    return BMS_SUCCESS;
  }
  if (probability == 0 || probability == 1) {
    if (probability == 0) {
      candidate.value = 0;
    } else if (model->descriptor.kind == BPD_BERNOULLI) {
      candidate.value = 1;
    } else if (model->descriptor.kind == BPD_BINOMIAL) {
      candidate.value = (real64)model->descriptor.parameters.binomial.trials;
    } else {
      candidate.value = BLAZE_NUMERICS_INFINITY_F64;
    }
    *out = candidate;
    return BMS_SUCCESS;
  }
  if (model->descriptor.kind == BPD_BERNOULLI || (model->descriptor.kind == BPD_BINOMIAL && model->descriptor.parameters.binomial.trials == 1U)) {
    parameter = model->descriptor.kind == BPD_BERNOULLI ? model->descriptor.parameters.bernoulli.probability
                                                        : model->descriptor.parameters.binomial.probability;
    /* TwoSum compares the exact binary q+p with one at a Bernoulli jump. */
    sum             = probability + parameter;
    recovered       = sum - probability;
    correction      = (probability - (sum - recovered)) + (parameter - recovered);
    candidate.value = sum < 1 || (sum == 1 && correction <= 0) ? 0 : 1;
    *out            = candidate;
    return BMS_SUCCESS;
  }
  if (model->descriptor.kind == BPD_BINOMIAL && model->descriptor.parameters.binomial.probability == 0.5 && probability == 0.5) {
    middle          = model->descriptor.parameters.binomial.trials / 2U;
    candidate.value = (real64)middle;
    *out            = candidate;
    return BMS_SUCCESS;
  }
  lower = 0;
  upper = model->descriptor.kind == BPD_BINOMIAL ? model->descriptor.parameters.binomial.trials : 1U;
  for (;;) {
    if (candidate.evaluations >= maximum_evaluations) {
      return BMS_LIMIT;
    }
    status =
        blaze_probability_distribution_cdf(model, (real64)upper, 8 * REAL64_EPSILON, maximum_cdf_iterations, &left_tail, &right_tail, &diagnostics);
    candidate.evaluations++;
    if (status != BMS_SUCCESS) {
      return status;
    }
    selected_tail = probability <= 0.5 ? left_tail : right_tail;
    target_tail   = probability <= 0.5 ? probability : 1 - probability;
    difference    = blaze_numerics_fabsf64(selected_tail - target_tail);
    exact_tail    = model->descriptor.kind == BPD_GEOMETRIC && model->descriptor.parameters.geometric.probability == 0.5 && upper <= 52U;
    if (!exact_tail && difference <= 128 * REAL64_EPSILON * blaze_numerics_fminf64(left_tail, right_tail)) {
      return BMS_ROUNDOFF;
    }
    reached = probability <= 0.5 ? left_tail >= probability : right_tail <= 1 - probability;
    if (reached) {
      break;
    }
    if (upper == (uint64)BLAZE_PROBABILITY_COUNT_MAX_F64) {
      return BMS_ROUNDOFF;
    }
    lower = upper + 1U;
    upper = upper > (uint64)BLAZE_PROBABILITY_COUNT_MAX_F64 / 2U ? (uint64)BLAZE_PROBABILITY_COUNT_MAX_F64 : (2U * upper) + 1U;
  }
  while (lower < upper) {
    if (candidate.evaluations >= maximum_evaluations) {
      return BMS_LIMIT;
    }
    middle = lower + ((upper - lower) / 2U);
    status =
        blaze_probability_distribution_cdf(model, (real64)middle, 8 * REAL64_EPSILON, maximum_cdf_iterations, &left_tail, &right_tail, &diagnostics);
    candidate.evaluations++;
    candidate.iterations++;
    if (status != BMS_SUCCESS) {
      return status;
    }
    selected_tail = probability <= 0.5 ? left_tail : right_tail;
    target_tail   = probability <= 0.5 ? probability : 1 - probability;
    difference    = blaze_numerics_fabsf64(selected_tail - target_tail);
    exact_tail    = model->descriptor.kind == BPD_GEOMETRIC && model->descriptor.parameters.geometric.probability == 0.5 && middle <= 52U;
    if (!exact_tail && difference <= 128 * REAL64_EPSILON * blaze_numerics_fminf64(left_tail, right_tail)) {
      return BMS_ROUNDOFF;
    }
    reached = probability <= 0.5 ? left_tail >= probability : right_tail <= 1 - probability;
    if (reached) {
      upper = middle;
    } else {
      lower = middle + 1U;
    }
  }
  candidate.value = (real64)upper;
  *out            = candidate;
  return BMS_SUCCESS;
}

BMathStatus blaze_probability_distribution_log_density(const BProbabilityDistribution *model, real64 value, real64 *out) {
  const BProbabilityDistributionDescriptor *descriptor;
  BMathStatus                               status;
  real64                                    standard;
  real64                                    log_magnitude;
  real64                                    arguments[2];
  real64                                    transformed;
  real64                                    logarithm;
  real64                                    parameter_a;
  real64                                    parameter_b;
  real64                                    result;
  NEXUS_PROGRAM_PRECONDITION(model != NULL && out != NULL, "%s", "density storage must not be NULL");
  if (blaze_numerics_is_nanf64(value)) {
    return BMS_NONFINITE;
  }
  if (!blaze_numerics_is_finitef64(value)) {
    *out = -BLAZE_NUMERICS_INFINITY_F64;
    return BMS_SUCCESS;
  }
  descriptor = &model->descriptor;
  if (descriptor->kind >= BPD_BERNOULLI) {
    return b_probability_discrete_log_mass(model, value, out);
  }
  switch (descriptor->kind) {
  case BPD_UNIFORM:
    *out = value < descriptor->parameters.uniform.minimum || value > descriptor->parameters.uniform.maximum ? -BLAZE_NUMERICS_INFINITY_F64
                                                                                                            : model->log_normalizer;
    return BMS_SUCCESS;
  case BPD_EXPONENTIAL:
    if (value < 0) {
      *out = -BLAZE_NUMERICS_INFINITY_F64;
      return BMS_SUCCESS;
    }
    result = model->log_normalizer - (descriptor->parameters.exponential.rate * value);
    break;
  case BPD_NORMAL:
    standard = b_probability_standardized_value(value, descriptor->parameters.normal.mean, descriptor->parameters.normal.standard_deviation);
    result   = model->log_normalizer - ((standard * 0.5) * standard);
    break;
  case BPD_LOGNORMAL:
    if (value <= 0) {
      *out = -BLAZE_NUMERICS_INFINITY_F64;
      return BMS_SUCCESS;
    }
    logarithm = blaze_numerics_logf64(value);
    standard  = (logarithm - descriptor->parameters.lognormal.mean_log) / descriptor->parameters.lognormal.standard_deviation_log;
    result    = model->log_normalizer - ((standard * 0.5) * standard) - logarithm;
    break;
  case BPD_GAMMA:
  case BPD_CHI_SQUARED:
    parameter_a = descriptor->kind == BPD_GAMMA ? descriptor->parameters.gamma.shape : descriptor->parameters.chi_squared.degrees_of_freedom / 2;
    parameter_b = descriptor->kind == BPD_GAMMA ? descriptor->parameters.gamma.scale : 2;
    if (value < 0) {
      *out = -BLAZE_NUMERICS_INFINITY_F64;
      return BMS_SUCCESS;
    }
    if (value == 0) {
      if (parameter_a == 1) {
        *out = -model->cache.scaled.log_scale;
      } else {
        *out = parameter_a < 1 ? BLAZE_NUMERICS_INFINITY_F64 : -BLAZE_NUMERICS_INFINITY_F64;
      }
      return BMS_SUCCESS;
    }
    transformed = value / parameter_b;
    if (transformed > 0 && blaze_numerics_is_finitef64(transformed)) {
      status = blaze_numerics_gamma_log_kernelf64(parameter_a, transformed, 8 * REAL64_EPSILON, 128U, &result);
      if (status != BMS_SUCCESS) {
        return status;
      }
      result -= blaze_numerics_logf64(value);
    } else {
      status = blaze_numerics_log_ratiof64(value, parameter_b, &logarithm);
      if (status != BMS_SUCCESS) {
        return status;
      }
      result = ((parameter_a - 1) * logarithm) - transformed - blaze_numerics_lgammaf64(parameter_a) - model->cache.scaled.log_scale;
    }
    break;
  case BPD_BETA:
    parameter_a = descriptor->parameters.beta.alpha;
    parameter_b = descriptor->parameters.beta.beta;
    if (value < 0 || value > 1) {
      *out = -BLAZE_NUMERICS_INFINITY_F64;
      return BMS_SUCCESS;
    }
    if (value == 0 || value == 1) {
      transformed = value == 0 ? parameter_a : parameter_b;
      if (transformed == 1) {
        *out = model->log_normalizer;
      } else {
        *out = transformed < 1 ? BLAZE_NUMERICS_INFINITY_F64 : -BLAZE_NUMERICS_INFINITY_F64;
      }
      return BMS_SUCCESS;
    }
    if (parameter_a >= 8 && parameter_b >= 8) {
      status = blaze_numerics_beta_log_kernelf64(parameter_a, parameter_b, value, 8 * REAL64_EPSILON, 128U, &result);
      if (status != BMS_SUCCESS) {
        return status;
      }
      result -= blaze_numerics_logf64(value) + blaze_numerics_log1pf64(-value);
    } else {
      result = model->log_normalizer + ((parameter_a - 1) * blaze_numerics_logf64(value)) + ((parameter_b - 1) * blaze_numerics_log1pf64(-value));
    }
    break;
  case BPD_CAUCHY:
    standard    = b_probability_standardized_value(value, descriptor->parameters.cauchy.location, descriptor->parameters.cauchy.scale);
    transformed = standard * standard;
    if (blaze_numerics_is_finitef64(transformed)) {
      transformed = blaze_numerics_log1pf64(transformed);
    } else {
      status = b_probability_standardize(value, descriptor->parameters.cauchy.location, descriptor->parameters.cauchy.scale,
                                         model->cache.scaled.log_scale, &standard, &log_magnitude);
      if (status != BMS_SUCCESS) {
        return status;
      }
      arguments[0] = 0;
      arguments[1] = 2 * log_magnitude;
      status       = blaze_numerics_log_sum_expf64(arguments, 2U, &transformed);
      if (status != BMS_SUCCESS) {
        return status;
      }
    }
    result = model->log_normalizer - transformed;
    break;
  case BPD_STUDENT_T:
    parameter_a = descriptor->parameters.student_t.degrees_of_freedom;
    standard    = b_probability_standardized_value(value, descriptor->parameters.student_t.location, descriptor->parameters.student_t.scale);
    transformed = standard / blaze_numerics_sqrtf64(parameter_a);
    transformed *= transformed;
    if (blaze_numerics_is_finitef64(transformed)) {
      if (transformed == 0 && parameter_a >= 1 && blaze_numerics_is_finitef64(standard)) {
        transformed = ((standard * 0.5) * standard) * (1 + (1 / parameter_a));
      } else {
        transformed = ((parameter_a + 1) / 2) * blaze_numerics_log1pf64(transformed);
      }
    } else {
      status = b_probability_standardize(value, descriptor->parameters.student_t.location, descriptor->parameters.student_t.scale,
                                         model->cache.student.log_scale, &standard, &log_magnitude);
      if (status != BMS_SUCCESS) {
        return status;
      }
      arguments[0] = 0;
      arguments[1] = (2 * log_magnitude) - model->cache.student.log_degrees;
      status       = blaze_numerics_log_sum_expf64(arguments, 2U, &transformed);
      if (status != BMS_SUCCESS) {
        return status;
      }
      transformed *= (parameter_a + 1) / 2;
    }
    result = model->log_normalizer - transformed;
    break;
  case BPD_F:
    parameter_a = descriptor->parameters.f.numerator_degrees / 2;
    parameter_b = descriptor->parameters.f.denominator_degrees / 2;
    if (value < 0) {
      *out = -BLAZE_NUMERICS_INFINITY_F64;
      return BMS_SUCCESS;
    }
    if (value == 0) {
      if (parameter_a == 1) {
        *out = model->log_normalizer;
      } else {
        *out = parameter_a < 1 ? BLAZE_NUMERICS_INFINITY_F64 : -BLAZE_NUMERICS_INFINITY_F64;
      }
      return BMS_SUCCESS;
    }
    logarithm    = blaze_numerics_logf64(value);
    arguments[0] = 0;
    arguments[1] = model->cache.f.log_ratio + logarithm;
    status       = blaze_numerics_log_sum_expf64(arguments, 2U, &transformed);
    if (status != BMS_SUCCESS) {
      return status;
    }
    if (parameter_a >= 8 && parameter_b >= 8) {
      log_magnitude = arguments[1] >= 0 ? -transformed : arguments[1] - transformed;
      standard      = blaze_numerics_expf64(log_magnitude);
      if (standard > 0) {
        status = arguments[1] >= 0 ? blaze_numerics_beta_log_kernelf64(parameter_b, parameter_a, standard, 8 * REAL64_EPSILON, 128U, &result)
                                   : blaze_numerics_beta_log_kernelf64(parameter_a, parameter_b, standard, 8 * REAL64_EPSILON, 128U, &result);
        if (status != BMS_SUCCESS) {
          return status;
        }
        result -= logarithm;
        break;
      }
    }
    if (arguments[1] >= 0) {
      arguments[1] = -arguments[1];
      status       = blaze_numerics_log_sum_expf64(arguments, 2U, &transformed);
      if (status != BMS_SUCCESS) {
        return status;
      }
      result = -model->cache.f.log_beta - (parameter_b * model->cache.f.log_ratio) - ((parameter_b + 1) * logarithm) -
               ((parameter_a + parameter_b) * transformed);
    } else {
      result = -model->cache.f.log_beta + (parameter_a * arguments[1]) - logarithm - ((parameter_a + parameter_b) * transformed);
    }
    break;
  case BPD_WEIBULL:
    parameter_a = descriptor->parameters.weibull.shape;
    if (value < 0) {
      *out = -BLAZE_NUMERICS_INFINITY_F64;
      return BMS_SUCCESS;
    }
    if (value == 0) {
      if (parameter_a == 1) {
        *out = model->log_normalizer;
      } else {
        *out = parameter_a < 1 ? BLAZE_NUMERICS_INFINITY_F64 : -BLAZE_NUMERICS_INFINITY_F64;
      }
      return BMS_SUCCESS;
    }
    status = blaze_numerics_log_ratiof64(value, descriptor->parameters.weibull.scale, &logarithm);
    if (status != BMS_SUCCESS) {
      return status;
    }
    result = model->log_normalizer + ((parameter_a - 1) * logarithm) - blaze_numerics_expf64(parameter_a * logarithm);
    break;
  case BPD_LAPLACE:
    standard = b_probability_standardized_value(value, descriptor->parameters.laplace.location, descriptor->parameters.laplace.scale);
    result   = model->log_normalizer - blaze_numerics_fabsf64(standard);
    break;
  case BPD_LOGISTIC:
    standard = b_probability_standardized_value(value, descriptor->parameters.logistic.location, descriptor->parameters.logistic.scale);
    standard = blaze_numerics_fabsf64(standard);
    result   = model->log_normalizer - standard - (2 * blaze_numerics_log1pf64(blaze_numerics_expf64(-standard)));
    break;
  default:
    return BMS_INVALID_ARGUMENT;
  }
  if (!blaze_numerics_is_finitef64(result)) {
    return BMS_NONFINITE;
  }
  *out = result;
  return BMS_SUCCESS;
}

BMathStatus blaze_probability_distribution_density(const BProbabilityDistribution *model, real64 value, real64 *out) {
  BMathStatus status;
  real64      logarithm;
  real64      result;
  NEXUS_PROGRAM_PRECONDITION(model != NULL && out != NULL, "%s", "density storage must not be NULL");
  status = blaze_probability_distribution_log_density(model, value, &logarithm);
  if (status != BMS_SUCCESS) {
    return status;
  }
  if (!blaze_numerics_is_finitef64(logarithm)) {
    *out = logarithm < 0 ? 0 : BLAZE_NUMERICS_INFINITY_F64;
    return BMS_SUCCESS;
  }
  result = blaze_numerics_expf64(logarithm);
  if (!blaze_numerics_is_finitef64(result)) {
    return BMS_NONFINITE;
  }
  *out = result;
  return BMS_SUCCESS;
}

/* An underflowed beta argument can still have a representable heavy tail. */
static BMathStatus b_probability_beta_log_argument(real64 alpha, real64 beta, real64 log_argument, real64 log_beta, real64 tolerance,
                                                   uint32 maximum_iterations, real64 *out_lower, real64 *out_upper, BSpecialFunctionResult *result) {
  real64 argument;
  real64 probability;
  argument = blaze_numerics_expf64(log_argument);
  if (argument != 0) {
    return blaze_numerics_beta_regularizedf64(alpha, beta, argument, tolerance, maximum_iterations, out_lower, out_upper, result);
  }
  /* Higher powers of an argument below minimum subnormal are negligible.
     Reject if the other shape can amplify that remainder beyond tolerance. */
  if (blaze_numerics_logf64(beta) + log_argument > blaze_numerics_logf64(tolerance)) {
    return BMS_ROUNDOFF;
  }
  probability = blaze_numerics_expf64((alpha * log_argument) - blaze_numerics_logf64(alpha) - log_beta);
  if (!blaze_numerics_is_finitef64(probability) || probability > 1 + (64 * REAL64_EPSILON)) {
    return BMS_NONFINITE;
  }
  probability             = blaze_numerics_clampf64(probability, 0, 1);
  result->iterations      = 0;
  result->relative_update = 0;
  *out_lower              = probability;
  *out_upper              = 1 - probability;
  return BMS_SUCCESS;
}

BMathStatus blaze_probability_distribution_cdf(const BProbabilityDistribution *model, real64 value, real64 tolerance, uint32 maximum_iterations,
                                               real64 *out_lower, real64 *out_upper, BSpecialFunctionResult *result) {
  const BProbabilityDistributionDescriptor *descriptor;
  BMathStatus                               status;
  real64                                    first;
  real64                                    second;
  real64                                    scale;
  real64                                    standard;
  real64                                    log_magnitude;
  real64                                    log_argument;
  real64                                    transformed;
  real64                                    lower;
  real64                                    upper;
  real64                                    arguments[2];
  real64                                    central;
  real64                                    complement;
  NEXUS_PROGRAM_PRECONDITION(model != NULL && out_lower != NULL && out_upper != NULL && result != NULL, "%s",
                             "CDF model and output storage must not be NULL");
  if (!blaze_numerics_is_finitef64(tolerance) || tolerance <= 0 || tolerance >= 1) {
    return BMS_INVALID_ARGUMENT;
  }
  if (blaze_numerics_is_nanf64(value)) {
    return BMS_NONFINITE;
  }
  if (b_matrixnd_ranges_overlap(out_lower, NEXUS_SIZEOF(*out_lower), out_upper, NEXUS_SIZEOF(*out_upper)) ||
      b_matrixnd_ranges_overlap(result, NEXUS_SIZEOF(*result), out_lower, NEXUS_SIZEOF(*out_lower)) ||
      b_matrixnd_ranges_overlap(result, NEXUS_SIZEOF(*result), out_upper, NEXUS_SIZEOF(*out_upper))) {
    return BMS_OVERLAP;
  }
  if (!blaze_numerics_is_finitef64(value)) {
    result->iterations      = 0;
    result->relative_update = 0;
    *out_lower              = value < 0 ? 0 : 1;
    *out_upper              = value < 0 ? 1 : 0;
    return BMS_SUCCESS;
  }
  descriptor = &model->descriptor;
  if (descriptor->kind >= BPD_BERNOULLI) {
    return b_probability_discrete_cdf(model, value, tolerance, maximum_iterations, out_lower, out_upper, result);
  }
  switch (descriptor->kind) {
  case BPD_NORMAL:
    standard = b_probability_standardized_value(value, descriptor->parameters.normal.mean, descriptor->parameters.normal.standard_deviation);
    lower    = 0.5 * blaze_numerics_erfcf64(-standard * BLAZE_NUMERICS_SQRT_ONE_HALF_F64);
    upper    = 0.5 * blaze_numerics_erfcf64(standard * BLAZE_NUMERICS_SQRT_ONE_HALF_F64);
    break;
  case BPD_LOGNORMAL:
    if (value <= 0) {
      lower = 0;
      upper = 1;
      break;
    }
    standard = (blaze_numerics_logf64(value) - descriptor->parameters.lognormal.mean_log) / descriptor->parameters.lognormal.standard_deviation_log;
    lower    = 0.5 * blaze_numerics_erfcf64(-standard * BLAZE_NUMERICS_SQRT_ONE_HALF_F64);
    upper    = 0.5 * blaze_numerics_erfcf64(standard * BLAZE_NUMERICS_SQRT_ONE_HALF_F64);
    break;
  case BPD_UNIFORM:
    first  = descriptor->parameters.uniform.minimum;
    second = descriptor->parameters.uniform.maximum;
    if (value <= first) {
      lower = 0;
      upper = 1;
      break;
    }
    if (value >= second) {
      lower = 1;
      upper = 0;
      break;
    }
    if (blaze_numerics_is_finitef64(second - first)) {
      lower = (value - first) / (second - first);
      upper = (second - value) / (second - first);
    } else {
      scale       = blaze_numerics_fmaxf64(blaze_numerics_fabsf64(first), blaze_numerics_fabsf64(second));
      transformed = (second / scale) - (first / scale);
      lower       = ((value / scale) - (first / scale)) / transformed;
      upper       = ((second / scale) - (value / scale)) / transformed;
    }
    break;
  case BPD_EXPONENTIAL:
    if (value <= 0) {
      lower = 0;
      upper = 1;
      break;
    }
    transformed = descriptor->parameters.exponential.rate * value;
    lower       = -blaze_numerics_expm1f64(-transformed);
    upper       = blaze_numerics_expf64(-transformed);
    break;
  case BPD_GAMMA:
  case BPD_CHI_SQUARED:
    if (value <= 0) {
      lower = 0;
      upper = 1;
      break;
    }
    first       = descriptor->kind == BPD_GAMMA ? descriptor->parameters.gamma.shape : descriptor->parameters.chi_squared.degrees_of_freedom / 2;
    scale       = descriptor->kind == BPD_GAMMA ? descriptor->parameters.gamma.scale : 2;
    transformed = value / scale;
    if (transformed > REAL64_MAX_VAL) {
      lower = 1;
      upper = 0;
      break;
    }
    if (transformed == 0) {
      log_argument = blaze_numerics_logf64(value) - blaze_numerics_logf64(scale);
      lower        = blaze_numerics_expf64((first * log_argument) - blaze_numerics_lgammaf64(first + 1));
      lower        = blaze_numerics_clampf64(lower, 0, 1);
      upper        = 1 - lower;
      break;
    }
    return blaze_numerics_gamma_regularizedf64(first, transformed, tolerance, maximum_iterations, out_lower, out_upper, result);
  case BPD_BETA:
    if (value <= 0) {
      lower = 0;
      upper = 1;
      break;
    }
    if (value >= 1) {
      lower = 1;
      upper = 0;
      break;
    }
    return blaze_numerics_beta_regularizedf64(descriptor->parameters.beta.alpha, descriptor->parameters.beta.beta, value, tolerance,
                                              maximum_iterations, out_lower, out_upper, result);
  case BPD_CAUCHY:
    standard = b_probability_standardized_value(value, descriptor->parameters.cauchy.location, descriptor->parameters.cauchy.scale);
    if (blaze_numerics_is_finitef64(standard) && blaze_numerics_fabsf64(standard) <= 1) {
      central = blaze_numerics_atanf64(standard) * BLAZE_NUMERICS_ONE_OVER_PI_F64;
      lower   = 0.5 + central;
      upper   = 0.5 - central;
    } else {
      if (blaze_numerics_is_finitef64(standard)) {
        transformed = 1 / blaze_numerics_fabsf64(standard);
      } else {
        status = b_probability_standardize(value, descriptor->parameters.cauchy.location, descriptor->parameters.cauchy.scale,
                                           model->cache.scaled.log_scale, &standard, &log_magnitude);
        if (status != BMS_SUCCESS) {
          return status;
        }
        transformed = blaze_numerics_expf64(-log_magnitude);
      }
      central = blaze_numerics_atanf64(transformed) * BLAZE_NUMERICS_ONE_OVER_PI_F64;
      lower   = standard < 0 ? central : 1 - central;
      upper   = standard < 0 ? 1 - central : central;
    }
    break;
  case BPD_STUDENT_T:
    status = b_probability_standardize(value, descriptor->parameters.student_t.location, descriptor->parameters.student_t.scale,
                                       model->cache.student.log_scale, &standard, &log_magnitude);
    if (status != BMS_SUCCESS) {
      return status;
    }
    if (log_magnitude == -BLAZE_NUMERICS_INFINITY_F64) {
      lower = 0.5;
      upper = 0.5;
      break;
    }
    first        = descriptor->parameters.student_t.degrees_of_freedom / 2;
    transformed  = (2 * log_magnitude) - model->cache.student.log_degrees;
    arguments[0] = 0;
    arguments[1] = transformed;
    status       = blaze_numerics_log_sum_expf64(arguments, 2U, &log_argument);
    if (status != BMS_SUCCESS) {
      return status;
    }
    if (transformed <= 0) {
      log_argument = transformed - log_argument;
      status       = b_probability_beta_log_argument(0.5, first, log_argument, model->cache.student.log_beta, tolerance, maximum_iterations, &central,
                                                     &complement, result);
      if (status != BMS_SUCCESS) {
        return status;
      }
      lower = standard < 0 ? 0.5 * complement : 0.5 + (0.5 * central);
      upper = standard < 0 ? 0.5 + (0.5 * central) : 0.5 * complement;
    } else {
      log_argument = -log_argument;
      status       = b_probability_beta_log_argument(first, 0.5, log_argument, model->cache.student.log_beta, tolerance, maximum_iterations, &central,
                                                     &complement, result);
      if (status != BMS_SUCCESS) {
        return status;
      }
      lower = standard < 0 ? 0.5 * central : 1 - (0.5 * central);
      upper = standard < 0 ? 1 - (0.5 * central) : 0.5 * central;
    }
    *out_lower = lower;
    *out_upper = upper;
    return BMS_SUCCESS;
  case BPD_F:
    if (value <= 0) {
      lower = 0;
      upper = 1;
      break;
    }
    transformed  = model->cache.f.log_ratio + blaze_numerics_logf64(value);
    arguments[0] = 0;
    arguments[1] = transformed;
    status       = blaze_numerics_log_sum_expf64(arguments, 2U, &log_argument);
    if (status != BMS_SUCCESS) {
      return status;
    }
    first  = descriptor->parameters.f.numerator_degrees / 2;
    second = descriptor->parameters.f.denominator_degrees / 2;
    if (transformed <= 0) {
      return b_probability_beta_log_argument(first, second, transformed - log_argument, model->cache.f.log_beta, tolerance, maximum_iterations,
                                             out_lower, out_upper, result);
    }
    status = b_probability_beta_log_argument(second, first, -log_argument, model->cache.f.log_beta, tolerance, maximum_iterations, &central,
                                             &complement, result);
    if (status != BMS_SUCCESS) {
      return status;
    }
    *out_lower = complement;
    *out_upper = central;
    return BMS_SUCCESS;
  case BPD_WEIBULL:
    if (value <= 0) {
      lower = 0;
      upper = 1;
      break;
    }
    status = blaze_numerics_log_ratiof64(value, descriptor->parameters.weibull.scale, &log_argument);
    if (status != BMS_SUCCESS) {
      return status;
    }
    transformed = blaze_numerics_expf64(descriptor->parameters.weibull.shape * log_argument);
    lower       = -blaze_numerics_expm1f64(-transformed);
    upper       = blaze_numerics_expf64(-transformed);
    break;
  case BPD_LAPLACE:
    standard = b_probability_standardized_value(value, descriptor->parameters.laplace.location, descriptor->parameters.laplace.scale);
    central  = 0.5 * blaze_numerics_expf64(-blaze_numerics_fabsf64(standard));
    lower    = standard <= 0 ? central : 1 - central;
    upper    = standard <= 0 ? 1 - central : central;
    break;
  case BPD_LOGISTIC:
    standard    = b_probability_standardized_value(value, descriptor->parameters.logistic.location, descriptor->parameters.logistic.scale);
    transformed = blaze_numerics_expf64(-blaze_numerics_fabsf64(standard));
    central     = transformed / (1 + transformed);
    lower       = standard <= 0 ? central : 1 - central;
    upper       = standard <= 0 ? 1 - central : central;
    break;
  default:
    return BMS_INVALID_ARGUMENT;
  }
  if (!blaze_numerics_is_finitef64(lower) || !blaze_numerics_is_finitef64(upper)) {
    return BMS_NONFINITE;
  }
  *out_lower              = blaze_numerics_clampf64(lower, 0, 1);
  *out_upper              = blaze_numerics_clampf64(upper, 0, 1);
  result->iterations      = 0;
  result->relative_update = 0;
  return BMS_SUCCESS;
}

typedef struct BProbabilityQuantileContext {
  const BProbabilityDistribution *model;
  real64                          target;
  boolean                         logarithmic_normal;
  boolean                         upper_tail;
  uint32                          maximum_cdf_iterations;
  uint32                          maximum_evaluations;
  uint32                         *evaluations;
  BMathStatus                    *status;
} BProbabilityQuantileContext;

/* Mills-ratio expansion is used only below -30, where it converges well before
   its least term; it preserves log probabilities below the subnormal CDF grid. */
static BMathStatus b_probability_normal_log_cdf(real64 standard, uint32 maximum_iterations, real64 *out) {
  real64 inverse_square;
  real64 term;
  real64 previous;
  real64 sum;
  uint32 iteration;
  if (standard >= -30) {
    *out = blaze_numerics_logf64(0.5 * blaze_numerics_erfcf64(-standard * BLAZE_NUMERICS_SQRT_ONE_HALF_F64));
    return BMS_SUCCESS;
  }
  inverse_square = 1 / (standard * standard);
  term           = 1;
  sum            = 1;
  for (iteration = 0; iteration < maximum_iterations; iteration++) {
    previous = blaze_numerics_fabsf64(term);
    term *= -(((2 * (real64)iteration) + 1) * inverse_square);
    if (blaze_numerics_fabsf64(term) >= previous) {
      return BMS_ROUNDOFF;
    }
    sum += term;
    if (blaze_numerics_fabsf64(term) <= (8 * REAL64_EPSILON) * sum) {
      *out = -((standard * 0.5) * standard) - (0.5 * blaze_numerics_logf64(BLAZE_NUMERICS_TAU_F64)) - blaze_numerics_logf64(-standard) +
             blaze_numerics_logf64(sum);
      return BMS_SUCCESS;
    }
  }
  return BMS_LIMIT;
}

static real64 b_probability_quantile_evaluate(real64 value, const void *context) {
  const BProbabilityQuantileContext *parameters;
  BSpecialFunctionResult             diagnostics;
  BMathStatus                        status;
  real64                             lower;
  real64                             upper;
  parameters = (const BProbabilityQuantileContext *)context;
  if (*parameters->evaluations == parameters->maximum_evaluations) {
    *parameters->status = BMS_LIMIT;
    return BLAZE_NUMERICS_NAN_F64;
  }
  (*parameters->evaluations)++;
  if (parameters->logarithmic_normal) {
    status = b_probability_normal_log_cdf(value, parameters->maximum_cdf_iterations, &lower);
    if (status != BMS_SUCCESS) {
      *parameters->status = status;
      return BLAZE_NUMERICS_NAN_F64;
    }
    return lower - parameters->target;
  }
  status = blaze_probability_distribution_cdf(parameters->model, value, 8 * REAL64_EPSILON, parameters->maximum_cdf_iterations, &lower, &upper,
                                              &diagnostics);
  if (status != BMS_SUCCESS) {
    *parameters->status = status;
    return BLAZE_NUMERICS_NAN_F64;
  }
  return parameters->upper_tail ? parameters->target - upper : lower - parameters->target;
}

BMathStatus blaze_probability_distribution_quantile(const BProbabilityDistribution *model, real64 probability, real64 absolute_tolerance,
                                                    real64 relative_tolerance, uint32 maximum_evaluations, uint32 maximum_cdf_iterations,
                                                    BCalculusResultf64 *out) {
  const BProbabilityDistributionDescriptor *descriptor;
  BProbabilityQuantileContext               context;
  BCalculusResultf64                        candidate;
  BMathStatus                               status;
  BMathStatus                               callback_status;
  uint32                                    evaluations;
  uint32                                    expansions;
  real64                                    location;
  real64                                    scale;
  real64                                    lower;
  real64                                    upper;
  real64                                    width;
  real64                                    function_value;
  real64                                    argument;
  real64                                    result;
  real64                                    error;
  real64                                    spacing;
  real64                                    tail;
  real64                                    ratio;
  boolean                                   closed;
  NEXUS_PROGRAM_PRECONDITION(model != NULL && out != NULL, "%s", "quantile model/result must not be NULL");
  if (!blaze_numerics_is_finitef64(probability) || probability < 0 || probability > 1 || !blaze_numerics_is_finitef64(absolute_tolerance) ||
      absolute_tolerance < 0 || !blaze_numerics_is_finitef64(relative_tolerance) || relative_tolerance < 0 || relative_tolerance >= 1 ||
      (absolute_tolerance == 0 && relative_tolerance == 0)) {
    return BMS_INVALID_ARGUMENT;
  }
  descriptor = &model->descriptor;
  if (descriptor->kind >= BPD_BERNOULLI) {
    return b_probability_discrete_quantile(model, probability, maximum_evaluations, maximum_cdf_iterations, out);
  }
  candidate.value          = 0;
  candidate.absolute_error = 0;
  candidate.evaluations    = 0;
  candidate.iterations     = 0;
  if (probability == 0 || probability == 1) {
    switch (descriptor->kind) {
    case BPD_UNIFORM:
      candidate.value = probability == 0 ? descriptor->parameters.uniform.minimum : descriptor->parameters.uniform.maximum;
      break;
    case BPD_BETA:
      candidate.value = probability;
      break;
    case BPD_NORMAL:
    case BPD_STUDENT_T:
    case BPD_CAUCHY:
    case BPD_LAPLACE:
    case BPD_LOGISTIC:
      candidate.value = probability == 0 ? -BLAZE_NUMERICS_INFINITY_F64 : BLAZE_NUMERICS_INFINITY_F64;
      break;
    default:
      candidate.value = probability == 0 ? 0 : BLAZE_NUMERICS_INFINITY_F64;
      break;
    }
    *out = candidate;
    return BMS_SUCCESS;
  }
  closed = TRUE;
  result = 0;
  switch (descriptor->kind) {
  case BPD_UNIFORM:
    result = blaze_numerics_lerpf64(descriptor->parameters.uniform.minimum, descriptor->parameters.uniform.maximum, probability);
    break;
  case BPD_EXPONENTIAL:
    result = -blaze_numerics_log1pf64(-probability) / descriptor->parameters.exponential.rate;
    break;
  case BPD_WEIBULL:
    argument = blaze_numerics_logf64(-blaze_numerics_log1pf64(-probability)) / descriptor->parameters.weibull.shape;
    result   = blaze_numerics_expf64(model->cache.scaled.log_scale + argument);
    break;
  case BPD_LAPLACE:
    argument = probability < 0.5 ? blaze_numerics_logf64(2 * probability) : -blaze_numerics_logf64(2 * (1 - probability));
    result   = blaze_numerics_fmaf64(descriptor->parameters.laplace.scale, argument, descriptor->parameters.laplace.location);
    break;
  case BPD_LOGISTIC:
    argument = blaze_numerics_logf64(probability) - blaze_numerics_log1pf64(-probability);
    result   = blaze_numerics_fmaf64(descriptor->parameters.logistic.scale, argument, descriptor->parameters.logistic.location);
    break;
  case BPD_STUDENT_T:
    if (probability == 0.5) {
      result = descriptor->parameters.student_t.location;
    } else {
      closed = FALSE;
    }
    break;
  case BPD_BETA:
    if (probability == 0.5 && descriptor->parameters.beta.alpha == descriptor->parameters.beta.beta) {
      result = 0.5;
    } else {
      closed = FALSE;
    }
    break;
  case BPD_F:
    if (probability == 0.5 && descriptor->parameters.f.numerator_degrees == descriptor->parameters.f.denominator_degrees) {
      result = 1;
    } else {
      closed = FALSE;
    }
    break;
  case BPD_CAUCHY:
    if (probability == 0.5) {
      result = descriptor->parameters.cauchy.location;
      break;
    }
    tail = probability < 0.5 ? probability : 1 - probability;
    if (tail < blaze_numerics_sqrtf64(REAL64_EPSILON) * BLAZE_NUMERICS_ONE_OVER_PI_F64) {
      ratio = descriptor->parameters.cauchy.scale / tail;
      ratio = blaze_numerics_is_finitef64(ratio) ? ratio * BLAZE_NUMERICS_ONE_OVER_PI_F64
                                                 : (descriptor->parameters.cauchy.scale * BLAZE_NUMERICS_ONE_OVER_PI_F64) / tail;
    } else {
      argument = tail == 0.25 ? 1 : blaze_numerics_tanf64(BLAZE_NUMERICS_PI_F64 * tail);
      ratio    = 1 / argument;
      if (blaze_numerics_is_finitef64(ratio)) {
        result = blaze_numerics_fmaf64(probability < 0.5 ? -descriptor->parameters.cauchy.scale : descriptor->parameters.cauchy.scale, ratio,
                                       descriptor->parameters.cauchy.location);
        break;
      }
      ratio = descriptor->parameters.cauchy.scale / argument;
    }
    result = probability < 0.5 ? descriptor->parameters.cauchy.location - ratio : descriptor->parameters.cauchy.location + ratio;
    break;
  default:
    closed = FALSE;
    break;
  }
  if (closed) {
    if (!blaze_numerics_is_finitef64(result)) {
      return BMS_NONFINITE;
    }
    candidate.value = result;
    *out            = candidate;
    return BMS_SUCCESS;
  }
  evaluations                    = 0;
  callback_status                = BMS_SUCCESS;
  context.model                  = model;
  context.logarithmic_normal     = descriptor->kind == BPD_NORMAL || descriptor->kind == BPD_LOGNORMAL;
  context.upper_tail             = probability > 0.5;
  context.target                 = context.upper_tail ? 1 - probability : probability;
  context.maximum_cdf_iterations = maximum_cdf_iterations;
  context.maximum_evaluations    = maximum_evaluations;
  context.evaluations            = &evaluations;
  context.status                 = &callback_status;
  if (context.logarithmic_normal) {
    location = descriptor->kind == BPD_NORMAL ? descriptor->parameters.normal.mean : descriptor->parameters.lognormal.mean_log;
    scale =
        descriptor->kind == BPD_NORMAL ? descriptor->parameters.normal.standard_deviation : descriptor->parameters.lognormal.standard_deviation_log;
    if (probability == 0.5) {
      candidate.value = descriptor->kind == BPD_NORMAL ? location : blaze_numerics_expf64(location);
      if (!blaze_numerics_is_finitef64(candidate.value)) {
        return BMS_NONFINITE;
      }
      *out = candidate;
      return BMS_SUCCESS;
    }
    context.target = blaze_numerics_logf64(context.target);
    lower          = -blaze_numerics_sqrtf64(-2 * context.target) - 1;
    upper          = 0;
    status         = blaze_calculus_root_findf64(b_probability_quantile_evaluate, &context, lower, upper, 8 * REAL64_EPSILON, 8 * REAL64_EPSILON,
                                                 maximum_evaluations, &candidate);
    if (callback_status != BMS_SUCCESS) {
      return callback_status;
    }
    if (status != BMS_SUCCESS) {
      return status;
    }
    argument = context.upper_tail ? -candidate.value : candidate.value;
    result   = blaze_numerics_fmaf64(scale, argument, location);
    error    = scale * candidate.absolute_error;
    if (descriptor->kind == BPD_LOGNORMAL) {
      result = blaze_numerics_expf64(result);
      error  = result * blaze_numerics_expm1f64(error);
    }
    if (!blaze_numerics_is_finitef64(result) || !blaze_numerics_is_finitef64(error)) {
      return BMS_NONFINITE;
    }
    spacing = blaze_numerics_fabsf64(blaze_numerics_nextafterf64(result, BLAZE_NUMERICS_INFINITY_F64) - result);
    if (!blaze_numerics_is_finitef64(spacing)) {
      spacing = blaze_numerics_fabsf64(result - blaze_numerics_nextafterf64(result, 0));
    }
    error = blaze_numerics_fmaxf64(error, spacing);
    if (error > absolute_tolerance + (relative_tolerance * blaze_numerics_fabsf64(result))) {
      return BMS_ROUNDOFF;
    }
    candidate.value          = result;
    candidate.absolute_error = error;
    candidate.evaluations    = evaluations;
    *out                     = candidate;
    return BMS_SUCCESS;
  }
  lower    = 0;
  upper    = 1;
  location = 0;
  width    = 1;
  if (descriptor->kind == BPD_STUDENT_T) {
    location = descriptor->parameters.student_t.location;
    width    = descriptor->parameters.student_t.scale;
    lower    = blaze_numerics_fmaf64(-1, width, location);
    upper    = blaze_numerics_fmaf64(1, width, location);
  } else if (descriptor->kind == BPD_GAMMA) {
    upper = blaze_numerics_fmaxf64(1, descriptor->parameters.gamma.shape) * descriptor->parameters.gamma.scale;
  } else if (descriptor->kind == BPD_CHI_SQUARED) {
    upper = blaze_numerics_fmaxf64(1, descriptor->parameters.chi_squared.degrees_of_freedom);
  }
  lower      = blaze_numerics_fmaxf64(-REAL64_MAX_VAL, lower);
  upper      = blaze_numerics_fminf64(REAL64_MAX_VAL, upper);
  expansions = 0;
  if (descriptor->kind == BPD_STUDENT_T) {
    for (;;) {
      function_value = b_probability_quantile_evaluate(lower, &context);
      if (callback_status != BMS_SUCCESS) {
        return callback_status;
      }
      if (function_value <= 0) {
        break;
      }
      if (lower == -REAL64_MAX_VAL) {
        return BMS_NONFINITE;
      }
      width = width > REAL64_MAX_VAL / 2 ? REAL64_MAX_VAL : width * 2;
      lower = blaze_numerics_fmaxf64(-REAL64_MAX_VAL, location - width);
      expansions++;
    }
  }
  if (descriptor->kind != BPD_BETA) {
    for (;;) {
      function_value = b_probability_quantile_evaluate(upper, &context);
      if (callback_status != BMS_SUCCESS) {
        return callback_status;
      }
      if (function_value >= 0) {
        break;
      }
      if (upper == REAL64_MAX_VAL) {
        return BMS_NONFINITE;
      }
      if (descriptor->kind == BPD_STUDENT_T) {
        width = width > REAL64_MAX_VAL / 2 ? REAL64_MAX_VAL : width * 2;
        upper = blaze_numerics_fminf64(REAL64_MAX_VAL, location + width);
      } else {
        upper = upper > REAL64_MAX_VAL / 2 ? REAL64_MAX_VAL : upper * 2;
      }
      expansions++;
    }
  }
  status = blaze_calculus_root_findf64(b_probability_quantile_evaluate, &context, lower, upper, absolute_tolerance, relative_tolerance,
                                       maximum_evaluations - evaluations, &candidate);
  if (callback_status != BMS_SUCCESS) {
    return callback_status;
  }
  if (status != BMS_SUCCESS) {
    return status;
  }
  candidate.evaluations = evaluations;
  candidate.iterations += expansions;
  *out = candidate;
  return BMS_SUCCESS;
}

typedef struct BProbabilityGammaVariate {
  real64 value;
  real64 log_base;
  real64 log_power;
} BProbabilityGammaVariate;

static NexusError *b_probability_open_uniform(NexusRandomGenerator *generator, uint32 maximum_iterations, real64 *out) {
  NexusError *error;
  real64      uniform;
  uint32      iteration;
  for (iteration = 0; iteration < maximum_iterations; iteration++) {
    uniform = BLAZE_NUMERICS_NAN_F64;
    error   = nexus_random_generator_real64_get(generator, &uniform);
    if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
      return error;
    }
    if (uniform > 0 && uniform < 1) {
      *out = uniform;
      return NEXUS_PROGRAM_ERROR_SUCCESS();
    }
    if (blaze_numerics_is_nanf64(uniform) || uniform < 0 || uniform >= 1) {
      return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROBABILITY_NUMERICAL, "%s", "RNG returned an invalid uniform variate");
    }
  }
  return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROBABILITY_ITERATION_LIMIT, "%s", "open-uniform rejection budget exhausted");
}

static NexusError *b_probability_standard_normal_sample(NexusRandomGenerator *generator, uint32 maximum_iterations, real64 *out) {
  NexusError *error;
  real64      radial;
  real64      angular;
  real64      value;
  radial  = BLAZE_NUMERICS_NAN_F64;
  angular = BLAZE_NUMERICS_NAN_F64;
  error   = b_probability_open_uniform(generator, maximum_iterations, &radial);
  if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
    return error;
  }
  error = nexus_random_generator_real64_get(generator, &angular);
  if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
    return error;
  }
  value = blaze_numerics_sqrtf64(-2 * blaze_numerics_logf64(radial)) * blaze_numerics_cosf64(BLAZE_NUMERICS_TAU_F64 * angular);
  if (!blaze_numerics_is_finitef64(value)) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROBABILITY_NUMERICAL, "%s", "normal sampling arithmetic failed");
  }
  *out = value;
  return NEXUS_PROGRAM_ERROR_SUCCESS();
}

/* Marsaglia-Tsang with the a<1 power transform. Log parts remain separate so
   beta/F ratios survive when both raw gamma values underflow to zero. */
static NexusError *b_probability_gamma_sample(real64 shape, real64 scale, NexusRandomGenerator *generator, uint32 maximum_iterations,
                                              BProbabilityGammaVariate *out) {
  NexusError            *error;
  BSpecialFunctionResult diagnostics;
  BMathStatus            status;
  real64                 working_shape;
  real64                 shape_offset;
  real64                 proposal_scale;
  real64                 normal;
  real64                 uniform;
  real64                 scaled_normal;
  real64                 delta;
  real64                 v;
  real64                 deviance;
  real64                 log_unit;
  real64                 base;
  real64                 raw;
  uint32                 iteration;
  out->value     = BLAZE_NUMERICS_NAN_F64;
  out->log_base  = BLAZE_NUMERICS_NAN_F64;
  out->log_power = BLAZE_NUMERICS_NAN_F64;
  if (!blaze_numerics_is_finitef64(shape) || shape <= 0 || !blaze_numerics_is_finitef64(scale) || scale <= 0) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROBABILITY_NUMERICAL, "%s", "gamma sampling scale is not representable");
  }
  working_shape  = shape < 1 ? shape + 1 : shape;
  shape_offset   = working_shape - (1.0 / 3.0);
  proposal_scale = (1.0 / 3.0) / blaze_numerics_sqrtf64(shape_offset);
  for (iteration = 0; iteration < maximum_iterations; iteration++) {
    normal = BLAZE_NUMERICS_NAN_F64;
    error  = b_probability_standard_normal_sample(generator, maximum_iterations, &normal);
    if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
      return error;
    }
    scaled_normal = proposal_scale * normal;
    if (scaled_normal <= -1) {
      continue;
    }
    delta = scaled_normal * (3 + (scaled_normal * (3 + scaled_normal)));
    v     = (1 + scaled_normal) * (1 + scaled_normal) * (1 + scaled_normal);
    if (blaze_numerics_fabsf64(scaled_normal) < 0.25) {
      status = blaze_numerics_log1p_minus_xf64(delta, 8 * REAL64_EPSILON, 128U, &deviance, &diagnostics);
      if (status != BMS_SUCCESS) {
        return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROBABILITY_NUMERICAL, "%s", "gamma proposal deviance is not representable");
      }
    } else {
      deviance = (1 - v) + (3 * blaze_numerics_log1pf64(scaled_normal));
    }
    uniform = BLAZE_NUMERICS_NAN_F64;
    error   = b_probability_open_uniform(generator, maximum_iterations, &uniform);
    if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
      return error;
    }
    if (blaze_numerics_logf64(uniform) >= (0.5 * normal * normal) + (shape_offset * deviance)) {
      continue;
    }
    log_unit       = blaze_numerics_logf64(shape_offset) + (3 * blaze_numerics_log1pf64(scaled_normal));
    out->log_base  = log_unit + blaze_numerics_logf64(scale);
    out->log_power = 0;
    if (shape < 1) {
      uniform = BLAZE_NUMERICS_NAN_F64;
      error   = b_probability_open_uniform(generator, maximum_iterations, &uniform);
      if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
        return error;
      }
      out->log_power = blaze_numerics_logf64(uniform) / shape;
      raw            = blaze_numerics_expf64(out->log_base + out->log_power);
    } else {
      base = shape_offset * scale;
      if (!blaze_numerics_is_finitef64(base) || base < REAL64_MIN_VAL) {
        raw = blaze_numerics_expf64(out->log_base);
      } else {
        raw = blaze_numerics_fabsf64(scaled_normal) < 0.25 ? blaze_numerics_fmaf64(base, delta, base) : base * v;
      }
    }
    if (blaze_numerics_is_nanf64(raw) || blaze_numerics_is_nanf64(out->log_base) || blaze_numerics_is_nanf64(out->log_power)) {
      return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROBABILITY_NUMERICAL, "%s", "gamma sampling arithmetic failed");
    }
    out->value = raw;
    return NEXUS_PROGRAM_ERROR_SUCCESS();
  }
  return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROBABILITY_ITERATION_LIMIT, "%s", "gamma rejection budget exhausted");
}

/* PTRS uses a centered candidate so adding 0.43 cannot lose the unit lattice
   at large rates. The final acceptance uses the centered Poisson log mass. */
static NexusError *b_probability_poisson_sample(real64 rate, NexusRandomGenerator *generator, uint32 maximum_iterations, real64 *out) {
  NexusError *error;
  BMathStatus status;
  real64      first;
  real64      second;
  real64      distance;
  real64      candidate;
  real64      root;
  real64      width;
  real64      curvature;
  real64      inverse_alpha;
  real64      squeeze;
  real64      center;
  real64      fraction;
  real64      log_mass;
  real64      product;
  real64      threshold;
  uint32      iteration;
  if (!blaze_numerics_is_finitef64(rate) || rate < 0 || rate > BLAZE_PROBABILITY_COUNT_MAX_F64) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROBABILITY_COUNT_RANGE, "%s", "Poisson rate exceeds exact real64 count range");
  }
  if (rate == 0) {
    *out = 0;
    return NEXUS_PROGRAM_ERROR_SUCCESS();
  }
  if (rate < 10) {
    product   = 1;
    threshold = blaze_numerics_expf64(-rate);
    for (iteration = 0; iteration < maximum_iterations; iteration++) {
      first = BLAZE_NUMERICS_NAN_F64;
      error = nexus_random_generator_real64_get(generator, &first);
      if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
        return error;
      }
      product *= first;
      if (product <= threshold) {
        *out = (real64)iteration;
        return NEXUS_PROGRAM_ERROR_SUCCESS();
      }
    }
  } else {
    root          = blaze_numerics_sqrtf64(rate);
    width         = 0.931 + (2.53 * root);
    curvature     = -0.059 + (0.02483 * width);
    inverse_alpha = 1.1239 + (1.1328 / (width - 3.4));
    squeeze       = 0.9277 - (3.6224 / (width - 2));
    center        = blaze_numerics_floorf64(rate);
    fraction      = rate - center;
    for (iteration = 0; iteration < maximum_iterations; iteration++) {
      first  = BLAZE_NUMERICS_NAN_F64;
      second = BLAZE_NUMERICS_NAN_F64;
      error  = nexus_random_generator_real64_get(generator, &first);
      if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
        return error;
      }
      error = nexus_random_generator_real64_get(generator, &second);
      if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
        return error;
      }
      first -= 0.5;
      distance = 0.5 - blaze_numerics_fabsf64(first);
      if (distance == 0) {
        continue;
      }
      candidate = center + blaze_numerics_floorf64((((2 * curvature / distance) + width) * first) + fraction + 0.43);
      if (!blaze_numerics_is_finitef64(candidate) || candidate < 0 || (distance < 0.013 && second > distance)) {
        continue;
      }
      if (distance < 0.07 || second > squeeze) {
        if (candidate == 0) {
          log_mass = -rate;
        } else {
          status = blaze_numerics_gamma_log_kernelf64(candidate, rate, 8 * REAL64_EPSILON, 128U, &log_mass);
          if (status != BMS_SUCCESS) {
            return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROBABILITY_NUMERICAL, "%s", "Poisson acceptance likelihood failed");
          }
          log_mass -= blaze_numerics_logf64(candidate);
        }
        if (blaze_numerics_logf64(second) + blaze_numerics_logf64(inverse_alpha) -
                blaze_numerics_logf64((curvature / (distance * distance)) + width) >
            log_mass) {
          continue;
        }
      }
      if (candidate > BLAZE_PROBABILITY_COUNT_MAX_F64) {
        return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROBABILITY_COUNT_RANGE, "%s", "Poisson draw exceeds exact real64 count range");
      }
      *out = candidate;
      return NEXUS_PROGRAM_ERROR_SUCCESS();
    }
  }
  return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROBABILITY_ITERATION_LIMIT, "%s", "Poisson sampler budget exhausted");
}

/* The beta order statistic partitions the remaining Bernoulli uniforms in
   half. Iterative translation preserves the original success count. */
static NexusError *b_probability_binomial_sample(uint64 trials, real64 probability, NexusRandomGenerator *generator, uint32 maximum_iterations,
                                                 real64 *out) {
  BProbabilityDistribution           beta_model;
  BProbabilityDistributionDescriptor descriptor;
  NexusError                        *error;
  BMathStatus                        status;
  uint64                             original_trials;
  uint64                             successes;
  uint64                             partition;
  uint64                             remaining;
  uint64                             observed;
  uint32                             iteration;
  real64                             beta_value;
  real64                             uniform;
  real64                             mass;
  real64                             cumulative;
  real64                             ratio;
  boolean                            reflect;
  original_trials = trials;
  reflect         = probability > 0.5;
  if (reflect) {
    probability = 1 - probability;
  }
  successes = 0;
  for (iteration = 0; iteration < maximum_iterations; iteration++) {
    if (trials == 0 || probability == 0 || probability == 1) {
      successes += probability == 1 ? trials : 0;
      *out = (real64)(reflect ? original_trials - successes : successes);
      return NEXUS_PROGRAM_ERROR_SUCCESS();
    }
    if ((real64)trials * probability < 10) {
      uniform = BLAZE_NUMERICS_NAN_F64;
      error   = nexus_random_generator_real64_get(generator, &uniform);
      if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
        return error;
      }
      mass       = blaze_numerics_expf64((real64)trials * blaze_numerics_log1pf64(-probability));
      cumulative = mass;
      observed   = 0;
      ratio      = probability / (1 - probability);
      while (uniform > cumulative && observed < trials) {
        if (iteration + 1U >= maximum_iterations) {
          return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROBABILITY_ITERATION_LIMIT, "%s", "binomial inversion budget exhausted");
        }
        iteration++;
        mass *= ((real64)(trials - observed) / (real64)(observed + 1U)) * ratio;
        observed++;
        cumulative += mass;
        if (mass == 0) {
          return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROBABILITY_NUMERICAL, "%s", "binomial inversion lost a tail");
        }
      }
      successes += observed;
      *out = (real64)(reflect ? original_trials - successes : successes);
      return NEXUS_PROGRAM_ERROR_SUCCESS();
    }
    partition = (trials / 2U) + 1U;
    remaining = trials - partition;
    nexus_memory_object_clear(descriptor);
    descriptor.kind                  = BPD_BETA;
    descriptor.parameters.beta.alpha = (real64)partition;
    descriptor.parameters.beta.beta  = (real64)(remaining + 1U);
    status                           = b_probability_distribution_prepare(&descriptor, &beta_model);
    if (status != BMS_SUCCESS) {
      return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROBABILITY_NUMERICAL, "%s", "binomial partition parameters failed");
    }
    beta_value = BLAZE_NUMERICS_NAN_F64;
    error      = blaze_probability_distribution_sample(&beta_model, generator, maximum_iterations, &beta_value);
    if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
      return error;
    }
    if (beta_value <= probability) {
      successes += partition;
      trials      = remaining;
      probability = beta_value == 1 ? 0 : (probability - beta_value) / (1 - beta_value);
    } else {
      trials = partition - 1U;
      probability /= beta_value;
    }
    if (probability < 0 || probability > 1 || !blaze_numerics_is_finitef64(probability)) {
      return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROBABILITY_NUMERICAL, "%s", "binomial partition probability failed");
    }
  }
  return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROBABILITY_ITERATION_LIMIT, "%s", "binomial partition budget exhausted");
}

static NexusError *b_probability_discrete_sample(const BProbabilityDistribution *model, NexusRandomGenerator *generator, uint32 maximum_iterations,
                                                 real64 *out) {
  NexusError              *error;
  BProbabilityGammaVariate gamma;
  real64                   value;
  real64                   uniform;
  real64                   scale;
  if (b_probability_discrete_point(model, &value)) {
    *out = value;
    return NEXUS_PROGRAM_ERROR_SUCCESS();
  }
  value   = BLAZE_NUMERICS_NAN_F64;
  uniform = BLAZE_NUMERICS_NAN_F64;
  switch (model->descriptor.kind) {
  case BPD_BERNOULLI:
    error = nexus_random_generator_real64_get(generator, &uniform);
    if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
      return error;
    }
    value = uniform < model->descriptor.parameters.bernoulli.probability ? 1 : 0;
    break;
  case BPD_BINOMIAL:
    return b_probability_binomial_sample(model->descriptor.parameters.binomial.trials, model->descriptor.parameters.binomial.probability, generator,
                                         maximum_iterations, out);
  case BPD_POISSON:
    return b_probability_poisson_sample(model->descriptor.parameters.poisson.rate, generator, maximum_iterations, out);
  case BPD_GEOMETRIC:
    error = nexus_random_generator_real64_get(generator, &uniform);
    if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
      return error;
    }
    value = blaze_numerics_floorf64(blaze_numerics_log1pf64(-uniform) / model->cache.discrete.log_failure);
    break;
  case BPD_NEGATIVE_BINOMIAL:
    scale = (1 - model->descriptor.parameters.negative_binomial.probability) / model->descriptor.parameters.negative_binomial.probability;
    error = b_probability_gamma_sample(model->descriptor.parameters.negative_binomial.successes, scale, generator, maximum_iterations, &gamma);
    if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
      return error;
    }
    return b_probability_poisson_sample(gamma.value, generator, maximum_iterations, out);
  default:
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROBABILITY_NUMERICAL, "%s", "unknown discrete sampler");
  }
  if (!blaze_numerics_is_finitef64(value) || value < 0 || value > BLAZE_PROBABILITY_COUNT_MAX_F64) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROBABILITY_COUNT_RANGE, "%s", "discrete draw exceeds exact real64 count range");
  }
  *out = value;
  return NEXUS_PROGRAM_ERROR_SUCCESS();
}

NexusError *blaze_probability_distribution_sample(const BProbabilityDistribution *model, NexusRandomGenerator *generator, uint32 maximum_iterations,
                                                  real64 *out) {
  const BProbabilityDistributionDescriptor *descriptor;
  BProbabilityGammaVariate                  first;
  BProbabilityGammaVariate                  second;
  NexusError                               *error;
  BMathStatus                               status;
  BCalculusResultf64                        quantile;
  real64                                    uniform;
  real64                                    standard;
  real64                                    ratio;
  real64                                    logarithm;
  real64                                    value;
  NEXUS_PROGRAM_PRECONDITION(model != NULL && generator != NULL && out != NULL, "%s", "distribution sampling storage must not be NULL");
  descriptor = &model->descriptor;
  if (descriptor->kind >= BPD_BERNOULLI) {
    return b_probability_discrete_sample(model, generator, maximum_iterations, out);
  }
  quantile.value          = BLAZE_NUMERICS_NAN_F64;
  quantile.absolute_error = BLAZE_NUMERICS_NAN_F64;
  quantile.evaluations    = 0;
  quantile.iterations     = 0;
  first.value             = BLAZE_NUMERICS_NAN_F64;
  first.log_base          = BLAZE_NUMERICS_NAN_F64;
  first.log_power         = BLAZE_NUMERICS_NAN_F64;
  second                  = first;
  standard                = BLAZE_NUMERICS_NAN_F64;
  value                   = BLAZE_NUMERICS_NAN_F64;
  switch (descriptor->kind) {
  case BPD_UNIFORM:
    return nexus_random_generator_real64_range_get(generator, descriptor->parameters.uniform.minimum, descriptor->parameters.uniform.maximum, out);
  case BPD_NORMAL:
  case BPD_LOGNORMAL:
    error = b_probability_standard_normal_sample(generator, maximum_iterations, &standard);
    if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
      return error;
    }
    if (descriptor->kind == BPD_NORMAL) {
      value = blaze_numerics_fmaf64(descriptor->parameters.normal.standard_deviation, standard, descriptor->parameters.normal.mean);
    } else {
      logarithm = blaze_numerics_fmaf64(descriptor->parameters.lognormal.standard_deviation_log, standard, descriptor->parameters.lognormal.mean_log);
      value     = blaze_numerics_expf64(logarithm);
    }
    break;
  case BPD_GAMMA:
  case BPD_CHI_SQUARED:
    error = descriptor->kind == BPD_GAMMA
                ? b_probability_gamma_sample(descriptor->parameters.gamma.shape, descriptor->parameters.gamma.scale, generator, maximum_iterations,
                                             &first)
                : b_probability_gamma_sample(descriptor->parameters.chi_squared.degrees_of_freedom / 2, 2, generator, maximum_iterations, &first);
    if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
      return error;
    }
    value = first.value;
    break;
  case BPD_BETA:
    error = b_probability_gamma_sample(descriptor->parameters.beta.alpha, 1, generator, maximum_iterations, &first);
    if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
      return error;
    }
    error = b_probability_gamma_sample(descriptor->parameters.beta.beta, 1, generator, maximum_iterations, &second);
    if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
      return error;
    }
    if (first.value > 0 && second.value > 0 && blaze_numerics_is_finitef64(first.value) && blaze_numerics_is_finitef64(second.value)) {
      if (first.value >= second.value) {
        value = 1 / (1 + (second.value / first.value));
      } else {
        ratio = first.value / second.value;
        value = ratio / (1 + ratio);
      }
    } else {
      logarithm = (first.log_base - second.log_base) + (first.log_power - second.log_power);
      ratio     = blaze_numerics_expf64(-blaze_numerics_fabsf64(logarithm));
      value     = logarithm >= 0 ? 1 / (1 + ratio) : ratio / (1 + ratio);
      if (blaze_numerics_is_nanf64(logarithm)) {
        value = BLAZE_NUMERICS_NAN_F64;
      }
    }
    break;
  case BPD_STUDENT_T:
    error = b_probability_standard_normal_sample(generator, maximum_iterations, &standard);
    if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
      return error;
    }
    error = b_probability_gamma_sample(descriptor->parameters.student_t.degrees_of_freedom / 2,
                                       2 / descriptor->parameters.student_t.degrees_of_freedom, generator, maximum_iterations, &first);
    if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
      return error;
    }
    if (first.value > 0 && blaze_numerics_is_finitef64(first.value)) {
      ratio = standard / blaze_numerics_sqrtf64(first.value);
      value = blaze_numerics_fmaf64(descriptor->parameters.student_t.scale, ratio, descriptor->parameters.student_t.location);
    }
    if (!blaze_numerics_is_finitef64(value) && standard != 0) {
      logarithm =
          model->cache.student.log_scale + blaze_numerics_logf64(blaze_numerics_fabsf64(standard)) - (0.5 * first.log_base) - (0.5 * first.log_power);
      ratio = blaze_numerics_expf64(logarithm);
      value = descriptor->parameters.student_t.location + blaze_numerics_copysignf64(ratio, standard);
    }
    if (standard == 0) {
      value = descriptor->parameters.student_t.location;
    }
    break;
  case BPD_F:
    error = b_probability_gamma_sample(descriptor->parameters.f.numerator_degrees / 2, 2 / descriptor->parameters.f.numerator_degrees, generator,
                                       maximum_iterations, &first);
    if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
      return error;
    }
    error = b_probability_gamma_sample(descriptor->parameters.f.denominator_degrees / 2, 2 / descriptor->parameters.f.denominator_degrees, generator,
                                       maximum_iterations, &second);
    if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
      return error;
    }
    if (first.value > 0 && second.value > 0 && blaze_numerics_is_finitef64(first.value) && blaze_numerics_is_finitef64(second.value)) {
      value = first.value / second.value;
    } else {
      logarithm = (first.log_base - second.log_base) + (first.log_power - second.log_power);
      value     = blaze_numerics_expf64(logarithm);
    }
    break;
  default:
    /* Only laws with an infinite lower quantile reject the zero endpoint. */
    uniform = BLAZE_NUMERICS_NAN_F64;
    error   = descriptor->kind == BPD_EXPONENTIAL || descriptor->kind == BPD_WEIBULL
                  ? nexus_random_generator_real64_get(generator, &uniform)
                  : b_probability_open_uniform(generator, maximum_iterations, &uniform);
    if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
      return error;
    }
    status = blaze_probability_distribution_quantile(model, uniform, 8 * REAL64_EPSILON, 8 * REAL64_EPSILON, maximum_iterations, maximum_iterations,
                                                     &quantile);
    if (status != BMS_SUCCESS) {
      return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROBABILITY_NUMERICAL, "%s", "inverse-transform sampling arithmetic failed");
    }
    value = quantile.value;
    break;
  }
  if (!blaze_numerics_is_finitef64(value)) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROBABILITY_NUMERICAL, "%s", "sample is not representable as real64");
  }
  *out = value;
  return NEXUS_PROGRAM_ERROR_SUCCESS();
}

struct BProbabilityCategorical {
  uint64    *weights;
  real64    *cumulative;
  uint_large count;
  uint_large positive_count;
  uint_large last_positive;
  uint64     total_weight;
};

/* Build only after validating total; rebuilding cannot fail. */
static void b_probability_categorical_rebuild(BProbabilityCategorical *model) {
  uint_large index;
  uint64     accumulated;
  accumulated           = 0;
  model->positive_count = 0;
  model->last_positive  = 0;
  for (index = 0; index < model->count; index++) {
    accumulated += model->weights[index];
    if (model->weights[index] != 0U) {
      model->positive_count++;
      model->last_positive = index;
    }
    model->cumulative[index] = (real64)accumulated / (real64)model->total_weight;
  }
  model->cumulative[model->last_positive] = 1;
}

BMathStatus blaze_probability_categorical_create(const uint64 *weights, uint_large count, BProbabilityCategorical **out_model) {
  BProbabilityCategorical *model;
  uint64                   total;
  uint_large               index;
  size_t                   span;
  NEXUS_PROGRAM_PRECONDITION(weights != NULL && out_model != NULL, "%s", "categorical configuration/output must not be NULL");
  if (count == 0 || !b_matrixnd_array_span_validate(weights, (size_t)count, NEXUS_SIZEOF(*weights), &span) ||
      count > (size_t)-1 / NEXUS_SIZEOF(real64)) {
    return BMS_INVALID_ARGUMENT;
  }
  total = 0;
  for (index = 0; index < count; index++) {
    if (weights[index] > UINT64_MAX_VAL - total) {
      return BMS_INVALID_ARGUMENT;
    }
    total += weights[index];
  }
  if (total == 0) {
    return BMS_INVALID_ARGUMENT;
  }
  model               = (BProbabilityCategorical *)nexus_memory_allocate(NEXUS_SIZEOF(*model));
  model->count        = count;
  model->total_weight = total;
  model->weights      = (uint64 *)nexus_memory_allocate(span);
  model->cumulative   = (real64 *)nexus_memory_allocate((size_t)count * NEXUS_SIZEOF(real64));
  nexus_memory_bytes_copy(weights, model->weights, span);
  b_probability_categorical_rebuild(model);
  *out_model = model;
  return BMS_SUCCESS;
}

BMathStatus blaze_probability_categorical_weight_set(BProbabilityCategorical *model, uint_large index, uint64 weight) {
  uint64 total;
  NEXUS_PROGRAM_PRECONDITION(model != NULL, "%s", "categorical model must not be NULL");
  if (index >= model->count) {
    return BMS_INVALID_ARGUMENT;
  }
  total = model->total_weight - model->weights[index];
  if (weight > UINT64_MAX_VAL - total || total + weight == 0) {
    return BMS_INVALID_ARGUMENT;
  }
  model->weights[index] = weight;
  model->total_weight   = total + weight;
  b_probability_categorical_rebuild(model);
  return BMS_SUCCESS;
}

void blaze_probability_categorical_descriptor_get(const BProbabilityCategorical *model, BProbabilityCategoricalDescriptor *out) {
  NEXUS_PROGRAM_PRECONDITION(model != NULL && out != NULL, "%s", "categorical descriptor storage must not be NULL");
  out->count        = model->count;
  out->total_weight = model->total_weight;
}

BMathStatus blaze_probability_categorical_item_get(const BProbabilityCategorical *model, uint_large index, BProbabilityCategoricalItem *out) {
  BProbabilityCategoricalItem candidate;
  NEXUS_PROGRAM_PRECONDITION(model != NULL && out != NULL, "%s", "categorical item storage must not be NULL");
  if (index >= model->count) {
    return BMS_INVALID_ARGUMENT;
  }
  candidate.weight      = model->weights[index];
  candidate.probability = (real64)candidate.weight / (real64)model->total_weight;
  *out                  = candidate;
  return BMS_SUCCESS;
}

void blaze_probability_categorical_destroy(BProbabilityCategorical *model) {
  NEXUS_PROGRAM_PRECONDITION(model != NULL, "%s", "categorical model must not be NULL");
  nexus_memory_deallocate(model->weights);
  nexus_memory_deallocate(model->cumulative);
  nexus_memory_deallocate(model);
}

NexusError *blaze_probability_categorical_sample(const BProbabilityCategorical *model, NexusRandomGenerator *generator, uint_large *out_index) {
  NexusError *error;
  real64      uniform;
  uint_large  lower;
  uint_large  upper;
  uint_large  middle;
  NEXUS_PROGRAM_PRECONDITION(model != NULL && generator != NULL && out_index != NULL, "%s", "categorical sampling storage must not be NULL");
  if (model->positive_count == 1U) {
    *out_index = model->last_positive;
    return NEXUS_PROGRAM_ERROR_SUCCESS();
  }
  uniform = BLAZE_NUMERICS_NAN_F64;
  error   = nexus_random_generator_real64_get(generator, &uniform);
  if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
    return error;
  }
  lower = 0;
  upper = model->count;
  while (lower < upper) {
    middle = lower + ((upper - lower) / 2U);
    if (uniform < model->cumulative[middle]) {
      upper = middle;
    } else {
      lower = middle + 1U;
    }
  }
  NEXUS_PROGRAM_INVARIANT(lower < model->count && model->weights[lower] != 0U, "%s", "categorical cumulative sampling invariant failed");
  *out_index = lower;
  return NEXUS_PROGRAM_ERROR_SUCCESS();
}

struct BProbabilityMultivariateNormal {
  real64 *mean;
  real64 *lower;
  real64  log_determinant;
  real64  log_normalizer;
  uint32  dimension;
};

BMathStatus blaze_probability_multivariate_normal_create(const real64 *mean, uint_large mean_capacity, const BMatrixNdConstf64 *covariance,
                                                         real64 relative_symmetry_tolerance, BProbabilityMultivariateNormal **out_model) {
  BProbabilityMultivariateNormal *model;
  BMatrixNdf64                    factor;
  BMatrixNdConstf64               lower;
  BMathStatus                     status;
  size_t                          covariance_span;
  size_t                          mean_span;
  size_t                          square;
  uint32                          row;
  NEXUS_PROGRAM_PRECONDITION(mean != NULL && covariance != NULL && out_model != NULL, "%s",
                             "multivariate normal construction storage must not be NULL");
  if (!b_matrixnd_layout_validate(covariance->elements, covariance->rows, covariance->columns, covariance->row_stride, covariance->capacity,
                                  NEXUS_SIZEOF(real64), &covariance_span) ||
      !blaze_numerics_is_finitef64(relative_symmetry_tolerance) || relative_symmetry_tolerance < 0 || relative_symmetry_tolerance > 1) {
    return BMS_INVALID_ARGUMENT;
  }
  if (covariance->rows != covariance->columns) {
    return BMS_SHAPE_MISMATCH;
  }
  if (mean_capacity < covariance->rows) {
    return BMS_WORKSPACE_TOO_SMALL;
  }
  if (!b_matrixnd_array_span_validate(mean, covariance->rows, NEXUS_SIZEOF(real64), &mean_span) ||
      (size_t)covariance->rows > (size_t)-1 / covariance->rows) {
    return BMS_INVALID_ARGUMENT;
  }
  square = (size_t)covariance->rows * covariance->rows;
  if (square > ((size_t)-1 / NEXUS_SIZEOF(real64)) - covariance->rows) {
    return BMS_INVALID_ARGUMENT;
  }
  for (row = 0; row < covariance->rows; row++) {
    if (!blaze_numerics_is_finitef64(mean[row])) {
      return BMS_NONFINITE;
    }
  }
  model                  = (BProbabilityMultivariateNormal *)nexus_memory_allocate(NEXUS_SIZEOF(*model));
  model->dimension       = covariance->rows;
  model->log_determinant = BLAZE_NUMERICS_NAN_F64;
  model->log_normalizer  = BLAZE_NUMERICS_NAN_F64;
  model->mean            = (real64 *)nexus_memory_allocate(mean_span);
  model->lower           = (real64 *)nexus_memory_allocate(square * NEXUS_SIZEOF(real64));
  nexus_memory_bytes_copy(mean, model->mean, mean_span);
  for (row = 0; row < model->dimension; row++) {
    nexus_memory_bytes_copy(covariance->elements + ((size_t)row * covariance->row_stride), model->lower + ((size_t)row * model->dimension),
                            mean_span);
  }
  factor.elements   = model->lower;
  factor.rows       = model->dimension;
  factor.columns    = model->dimension;
  factor.row_stride = model->dimension;
  factor.capacity   = square;
  status            = blaze_matrixnd_cholesky_factorf64(&factor, relative_symmetry_tolerance);
  if (status == BMS_SUCCESS) {
    lower.elements   = model->lower;
    lower.rows       = model->dimension;
    lower.columns    = model->dimension;
    lower.row_stride = model->dimension;
    lower.capacity   = square;
    status           = blaze_matrixnd_cholesky_log_determinantf64(&lower, &model->log_determinant);
  }
  if (status == BMS_SUCCESS) {
    model->log_normalizer = (-0.5 * (real64)model->dimension * blaze_numerics_logf64(BLAZE_NUMERICS_TAU_F64)) - (0.5 * model->log_determinant);
    if (!blaze_numerics_is_finitef64(model->log_normalizer)) {
      status = BMS_NONFINITE;
    }
  }
  if (status != BMS_SUCCESS) {
    nexus_memory_deallocate(model->mean);
    nexus_memory_deallocate(model->lower);
    nexus_memory_deallocate(model);
    return status;
  }
  *out_model = model;
  return BMS_SUCCESS;
}

BMathStatus blaze_probability_multivariate_normal_parameters_set(BProbabilityMultivariateNormal *model, const real64 *mean, uint_large mean_capacity,
                                                                 const BMatrixNdConstf64 *covariance, real64 relative_symmetry_tolerance,
                                                                 real64 *workspace, uint_large workspace_capacity) {
  BMatrixNdf64      factor;
  BMatrixNdConstf64 lower;
  BMathStatus       status;
  size_t            square;
  size_t            parameter_count;
  size_t            mean_span;
  size_t            covariance_span;
  size_t            workspace_span;
  real64            log_determinant;
  real64            log_normalizer;
  uint32            row;
  NEXUS_PROGRAM_PRECONDITION(model != NULL && mean != NULL && covariance != NULL && workspace != NULL, "%s",
                             "multivariate normal update storage must not be NULL");
  if (covariance->rows != model->dimension || covariance->columns != model->dimension) {
    return BMS_SHAPE_MISMATCH;
  }
  square          = (size_t)model->dimension * model->dimension;
  parameter_count = square + model->dimension;
  if (mean_capacity < model->dimension || workspace_capacity < parameter_count) {
    return BMS_WORKSPACE_TOO_SMALL;
  }
  if (!b_matrixnd_array_span_validate(mean, model->dimension, NEXUS_SIZEOF(real64), &mean_span) ||
      !b_matrixnd_array_span_validate(workspace, parameter_count, NEXUS_SIZEOF(real64), &workspace_span) ||
      !b_matrixnd_layout_validate(covariance->elements, covariance->rows, covariance->columns, covariance->row_stride, covariance->capacity,
                                  NEXUS_SIZEOF(real64), &covariance_span) ||
      !blaze_numerics_is_finitef64(relative_symmetry_tolerance) || relative_symmetry_tolerance < 0 || relative_symmetry_tolerance > 1) {
    return BMS_INVALID_ARGUMENT;
  }
  if (b_matrixnd_ranges_overlap(workspace, workspace_span, mean, mean_span) ||
      b_matrixnd_ranges_overlap(workspace, workspace_span, covariance->elements, covariance_span)) {
    return BMS_OVERLAP;
  }
  for (row = 0; row < model->dimension; row++) {
    if (!blaze_numerics_is_finitef64(mean[row])) {
      return BMS_NONFINITE;
    }
    workspace[row] = mean[row];
    nexus_memory_bytes_copy(covariance->elements + ((size_t)row * covariance->row_stride),
                            workspace + model->dimension + ((size_t)row * model->dimension), mean_span);
  }
  factor.elements   = workspace + model->dimension;
  factor.rows       = model->dimension;
  factor.columns    = model->dimension;
  factor.row_stride = model->dimension;
  factor.capacity   = square;
  status            = blaze_matrixnd_cholesky_factorf64(&factor, relative_symmetry_tolerance);
  if (status != BMS_SUCCESS) {
    return status;
  }
  lower.elements   = factor.elements;
  lower.rows       = factor.rows;
  lower.columns    = factor.columns;
  lower.row_stride = factor.row_stride;
  lower.capacity   = factor.capacity;
  log_determinant  = BLAZE_NUMERICS_NAN_F64;
  status           = blaze_matrixnd_cholesky_log_determinantf64(&lower, &log_determinant);
  if (status != BMS_SUCCESS) {
    return status;
  }
  log_normalizer = (-0.5 * (real64)model->dimension * blaze_numerics_logf64(BLAZE_NUMERICS_TAU_F64)) - (0.5 * log_determinant);
  if (!blaze_numerics_is_finitef64(log_normalizer)) {
    return BMS_NONFINITE;
  }
  nexus_memory_bytes_copy(workspace, model->mean, mean_span);
  nexus_memory_bytes_copy(factor.elements, model->lower, square * NEXUS_SIZEOF(real64));
  model->log_determinant = log_determinant;
  model->log_normalizer  = log_normalizer;
  return BMS_SUCCESS;
}

void blaze_probability_multivariate_normal_descriptor_get(const BProbabilityMultivariateNormal     *model,
                                                          BProbabilityMultivariateNormalDescriptor *out) {
  NEXUS_PROGRAM_PRECONDITION(model != NULL && out != NULL, "%s", "multivariate normal descriptor storage must not be NULL");
  out->dimension                = model->dimension;
  out->log_determinant          = model->log_determinant;
  out->parameter_scratch_count  = ((uint_large)model->dimension * model->dimension) + model->dimension;
  out->evaluation_scratch_count = model->dimension;
  out->sampling_scratch_count   = (uint_large)model->dimension * 2U;
}

void blaze_probability_multivariate_normal_destroy(BProbabilityMultivariateNormal *model) {
  NEXUS_PROGRAM_PRECONDITION(model != NULL, "%s", "multivariate normal model must not be NULL");
  nexus_memory_deallocate(model->mean);
  nexus_memory_deallocate(model->lower);
  nexus_memory_deallocate(model);
}

BMathStatus blaze_probability_multivariate_normal_factor_get(const BProbabilityMultivariateNormal *model, real64 *out_mean, uint_large mean_capacity,
                                                             BMatrixNdf64 *out_lower) {
  size_t mean_span;
  size_t factor_span;
  uint32 row;
  NEXUS_PROGRAM_PRECONDITION(model != NULL && out_mean != NULL && out_lower != NULL, "%s", "multivariate normal factor outputs must not be NULL");
  if (out_lower->rows != model->dimension || out_lower->columns != model->dimension) {
    return BMS_SHAPE_MISMATCH;
  }
  if (mean_capacity < model->dimension) {
    return BMS_WORKSPACE_TOO_SMALL;
  }
  if (!b_matrixnd_layout_validate(out_lower->elements, out_lower->rows, out_lower->columns, out_lower->row_stride, out_lower->capacity,
                                  NEXUS_SIZEOF(real64), &factor_span) ||
      !b_matrixnd_array_span_validate(out_mean, model->dimension, NEXUS_SIZEOF(real64), &mean_span)) {
    return BMS_INVALID_ARGUMENT;
  }
  if (b_matrixnd_ranges_overlap(out_mean, mean_span, out_lower->elements, factor_span)) {
    return BMS_OVERLAP;
  }
  nexus_memory_bytes_copy(model->mean, out_mean, mean_span);
  for (row = 0; row < model->dimension; row++) {
    nexus_memory_bytes_copy(model->lower + ((size_t)row * model->dimension), out_lower->elements + ((size_t)row * out_lower->row_stride), mean_span);
  }
  return BMS_SUCCESS;
}

BMathStatus blaze_probability_multivariate_normal_log_density(const BProbabilityMultivariateNormal *model, const real64 *point,
                                                              uint_large point_capacity, real64 *workspace, uint_large workspace_capacity,
                                                              real64 *out) {
  BMatrixNdConstf64 lower;
  BMatrixNdf64      right;
  BMathStatus       status;
  size_t            point_span;
  size_t            workspace_span;
  real64            norm;
  real64            value;
  uint32            index;
  NEXUS_PROGRAM_PRECONDITION(model != NULL && point != NULL && workspace != NULL && out != NULL, "%s",
                             "multivariate normal evaluation storage must not be NULL");
  if (point_capacity < model->dimension || workspace_capacity < model->dimension) {
    return BMS_WORKSPACE_TOO_SMALL;
  }
  if (!b_matrixnd_array_span_validate(point, model->dimension, NEXUS_SIZEOF(real64), &point_span) ||
      !b_matrixnd_array_span_validate(workspace, model->dimension, NEXUS_SIZEOF(real64), &workspace_span)) {
    return BMS_INVALID_ARGUMENT;
  }
  if (b_matrixnd_ranges_overlap(point, point_span, workspace, workspace_span) ||
      b_matrixnd_ranges_overlap(workspace, workspace_span, out, NEXUS_SIZEOF(*out))) {
    return BMS_OVERLAP;
  }
  for (index = 0; index < model->dimension; index++) {
    workspace[index] = point[index] - model->mean[index];
    if (!blaze_numerics_is_finitef64(point[index]) || !blaze_numerics_is_finitef64(workspace[index])) {
      return BMS_NONFINITE;
    }
  }
  lower.elements   = model->lower;
  lower.rows       = model->dimension;
  lower.columns    = model->dimension;
  lower.row_stride = model->dimension;
  lower.capacity   = (size_t)model->dimension * model->dimension;
  right.elements   = workspace;
  right.rows       = model->dimension;
  right.columns    = 1U;
  right.row_stride = 1U;
  right.capacity   = model->dimension;
  status           = blaze_matrixnd_triangular_solvef64(&lower, TRUE, FALSE, FALSE, &right);
  if (status != BMS_SUCCESS) {
    return status;
  }
  norm = 0;
  for (index = 0; index < model->dimension; index++) {
    norm = blaze_numerics_hypotf64(norm, workspace[index]);
  }
  value = model->log_normalizer - ((0.5 * norm) * norm);
  if (!blaze_numerics_is_finitef64(value)) {
    return BMS_NONFINITE;
  }
  *out = value;
  return BMS_SUCCESS;
}

BMathStatus blaze_probability_multivariate_normal_density(const BProbabilityMultivariateNormal *model, const real64 *point, uint_large point_capacity,
                                                          real64 *workspace, uint_large workspace_capacity, real64 *out) {
  BMathStatus status;
  real64      log_density;
  real64      value;
  NEXUS_PROGRAM_PRECONDITION(model != NULL && point != NULL && workspace != NULL && out != NULL, "%s",
                             "multivariate normal density storage must not be NULL");
  /* Validate scalar aliasing against the actual caller output, not this local. */
  if (b_matrixnd_ranges_overlap(workspace, (size_t)model->dimension * NEXUS_SIZEOF(real64), out, NEXUS_SIZEOF(*out))) {
    return BMS_OVERLAP;
  }
  log_density = BLAZE_NUMERICS_NAN_F64;
  status      = blaze_probability_multivariate_normal_log_density(model, point, point_capacity, workspace, workspace_capacity, &log_density);
  if (status != BMS_SUCCESS) {
    return status;
  }
  value = blaze_numerics_expf64(log_density);
  if (!blaze_numerics_is_finitef64(value)) {
    return BMS_NONFINITE;
  }
  *out = value;
  return BMS_SUCCESS;
}

NexusError *blaze_probability_multivariate_normal_sample(const BProbabilityMultivariateNormal *model, NexusRandomGenerator *generator,
                                                         uint32 maximum_iterations, real64 *workspace, uint_large workspace_capacity,
                                                         real64 *out_point, uint_large point_capacity) {
  NexusError   *error;
  const real64 *factor_row;
  size_t        output_span;
  size_t        workspace_span;
  uint32        row;
  uint32        column;
  real64        value;
  NEXUS_PROGRAM_PRECONDITION(model != NULL && generator != NULL && workspace != NULL && out_point != NULL, "%s",
                             "multivariate normal sampling storage must not be NULL");
  if (point_capacity < model->dimension || workspace_capacity < (uint_large)model->dimension * 2U ||
      !b_matrixnd_array_span_validate(workspace, (size_t)model->dimension * 2U, NEXUS_SIZEOF(real64), &workspace_span) ||
      !b_matrixnd_array_span_validate(out_point, model->dimension, NEXUS_SIZEOF(real64), &output_span) ||
      b_matrixnd_ranges_overlap(workspace, workspace_span, out_point, output_span)) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROBABILITY_INVALID_ARGUMENT, "%s",
                                       "multivariate normal sampling spans/capacities overlap or are invalid");
  }
  for (row = 0; row < model->dimension; row++) {
    error = b_probability_standard_normal_sample(generator, maximum_iterations, &workspace[row]);
    if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
      return error;
    }
  }
  for (row = 0; row < model->dimension; row++) {
    value      = model->mean[row];
    factor_row = model->lower + ((size_t)row * model->dimension);
    for (column = 0; column <= row; column++) {
      value = blaze_numerics_fmaf64(factor_row[column], workspace[column], value);
    }
    if (!blaze_numerics_is_finitef64(value)) {
      return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROBABILITY_NUMERICAL, "%s",
                                         "multivariate normal sample exceeds real64 arithmetic range");
    }
    workspace[(size_t)model->dimension + row] = value;
  }
  nexus_memory_bytes_copy(workspace + model->dimension, out_point, output_span);
  return NEXUS_PROGRAM_ERROR_SUCCESS();
}
