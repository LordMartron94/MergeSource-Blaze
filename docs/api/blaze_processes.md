# extensions/processes/blaze_processes.h

Generated from the public headers; do not edit.

Blaze processes: systems whose next state depends on the states before it.

**Layer:** extension of Blaze above Nexus and Blaze.

**See:** ../../ALGORITHMS.md, ../../adr/0011-core-with-optional-domain-extensions.md

## MARKOV MODELS

### `BLAZE_ERROR_MARKOV_FACILITY`, `BMarkovErrorCategory`, `BLAZE_MARKOV_ERROR_LIST`, `BMarkovError`

```c
#define BLAZE_ERROR_MARKOV_FACILITY NEXUS_PROGRAM_ERROR_FACILITY_IDENTIFIER_CREATE((uint32)'M', (uint32)'R', (uint32)'K', (uint32)'V')
typedef enum BMarkovErrorCategory {
  BMEC_INPUT,
  BMEC_COUNT
} BMarkovErrorCategory;
#define BLAZE_MARKOV_ERROR_LIST(X, library, facility)                                                                                                \
  X(BLAZE_ERROR_MARKOV_INVALID_STATE, (uint32)BMEC_INPUT, 1U, library, facility)                                                                     \
  X(BLAZE_ERROR_MARKOV_INVALID_TRANSITION, (uint32)BMEC_INPUT, 2U, library, facility)                                                                \
  X(BLAZE_ERROR_MARKOV_WEIGHT_OVERFLOW, (uint32)BMEC_INPUT, 3U, library, facility)                                                                   \
  X(BLAZE_ERROR_MARKOV_OUTPUT_CAPACITY, (uint32)BMEC_INPUT, 4U, library, facility)                                                                   \
  X(BLAZE_ERROR_MARKOV_ITERATION_LIMIT, (uint32)BMEC_INPUT, 5U, library, facility)                                                                   \
  X(BLAZE_ERROR_MARKOV_INVALID_ARGUMENT, (uint32)BMEC_INPUT, 6U, library, facility)
NEXUS_ERROR_FACILITY_DEFINE(BMarkovError, BLAZE_ERROR_LIBRARY_IDENTIFIER, BLAZE_ERROR_MARKOV_FACILITY, BLAZE_MARKOV_ERROR_LIST)
```

Markov model input and output failures.

### `BMarkovModel`

```c
typedef struct BMarkovModel BMarkovModel;
```

an opaque, finite, first-order, time-homogeneous Markov model.

States have stable, zero-based IDs. Outgoing edges carry positive uint64 relative
weights; their effective probabilities are weight / total_weight. A state
without outgoing edges is absorbing, with an implicit self-transition.

**Ownership:** owns all state and transition storage; retains no RNG.

**Thread-safety:**

Concurrent reads and sampling are safe with distinct RNGs and output buffers.
Mutations and destruction require exclusive access to the model.

**See:** adr/0002-owned-weighted-markov-model

### `BMarkovModelStateID`

Summary: a stable state index belonging to exactly one model.

```c
typedef uint64 BMarkovModelStateID;
```

### `BMarkovModelStateDescriptor`

```c
typedef struct BMarkovModelStateDescriptor {
  BMarkovModelStateID id;
  uint_large          transition_count;
  uint64              total_weight;
} BMarkovModelStateDescriptor;
```

a detached snapshot of one Markov state's metadata.

**Ownership:** caller-owned value; changing it cannot modify the model.

### `BMarkovModelTransition`

```c
typedef struct BMarkovModelTransition {
  BMarkovModelStateID state_id;
  uint64              weight;
  real64              probability; /* weight / total_weight, rounded to real64. */
} BMarkovModelTransition;
```

a detached snapshot of one weighted outgoing transition.

**Ownership:** caller-owned value; changing it cannot modify the model.

### `blaze_markov_model_create`

```c
extern BMarkovModel *blaze_markov_model_create(void);
```

creates an empty Markov model.

**Returns:** a model owning its states and transitions.

**Ownership:** caller releases the result with blaze_markov_model_destroy.

### `blaze_markov_model_destroy`

```c
extern void blaze_markov_model_destroy(BMarkovModel *model);
```

destroys a Markov model and all owned storage.

**Ownership:** consumes model; all its IDs cease to be usable.

**Errors:** NULL model asserts.

**Thread-safety:** requires exclusive access to model.

### `blaze_markov_model_state_new`

```c
extern BMarkovModelStateID blaze_markov_model_state_new(BMarkovModel *model);
```

appends an initially absorbing state to a Markov model.

**Returns:** a stable, zero-based state ID; IDs are never removed or reused.

**Ownership:** model retains the new state.

**Errors:** NULL model asserts.

**Thread-safety:** requires exclusive access to model.

**Complexity:** amortized O(1) time; may allocate a state slab.

### `blaze_markov_model_state_get`

```c
extern NEXUS_NODISCARD NexusError *blaze_markov_model_state_get(const BMarkovModel *model, BMarkovModelStateID state_id,
                                                                BMarkovModelStateDescriptor *out_state);
```

copies state metadata without exposing model storage.

**Params:**

- `out_state` out; assigned only on success

**Ownership:** model and output are borrowed, never retained.

**Errors:**

NULL model or output asserts. An ID >= the state count returns
GLOBAL_BLAZE_ERROR_MARKOV_INVALID_STATE.

**Thread-safety:** safe during concurrent reads; excludes model mutation.

**Complexity:** O(1) time and space.

### `blaze_markov_model_transition_get`

```c
extern NEXUS_NODISCARD NexusError *blaze_markov_model_transition_get(const BMarkovModel *model, BMarkovModelStateID state_id,
                                                                     uint_large transition_index, BMarkovModelTransition *out_transition);
```

copies one outgoing transition by its zero-based index.

**Params:**

- `out_transition` out; assigned only on success

**Ownership:** model and output are borrowed, never retained.

**Errors:**

NULL model or output asserts. An invalid state returns
GLOBAL_BLAZE_ERROR_MARKOV_INVALID_STATE; an index >= transition_count returns
GLOBAL_BLAZE_ERROR_MARKOV_INVALID_TRANSITION.

**Thread-safety:** safe during concurrent reads; excludes model mutation.

**Complexity:** O(1) time and space.

### `blaze_markov_model_transition_set`

```c
extern NEXUS_NODISCARD NexusError *blaze_markov_model_transition_set(BMarkovModel *model, BMarkovModelStateID state_id,
                                                                     BMarkovModelStateID next_state_id, uint64 weight);
```

adds, replaces, or removes an outgoing relative weight.

There is at most one edge per destination. Weight zero removes that edge;
removing an absent edge succeeds. Remaining edges retain insertion order.
Totals and cumulative prefixes use checked uint64 arithmetic. After each
mutation, cumulative real64 probabilities are cached for sampling. Counts
above 2^53 can round on conversion; very small probabilities may have no
representable RNG draw. This has the precision of the real64 RNG.
Validation failures leave the model unchanged. No caller normalization is
required.

**Ownership:** model is borrowed; all transition storage remains model-owned.

**Errors:**

NULL model asserts. Invalid source/destination IDs return
GLOBAL_BLAZE_ERROR_MARKOV_INVALID_STATE. A resulting total beyond
UINT64_MAX_VAL returns GLOBAL_BLAZE_ERROR_MARKOV_WEIGHT_OVERFLOW.

**Thread-safety:** requires exclusive access to model.

**Complexity:** O(outgoing edges) time; insertion may grow a contiguous Nexus list.

### `blaze_markov_model_sample`

```c
extern NEXUS_NODISCARD NexusError *blaze_markov_model_sample(const BMarkovModel *model, NexusRandomGenerator *rng,
                                                             BMarkovModelStateID initial_state_id, BMarkovModelStateID *out_states,
                                                             uint_large output_capacity, uint_large sample_count, uint_large *out_count);
```

samples successive future states from one initial state ID.

Generates a trajectory, not future-state probability distributions. The
initial state is excluded from output. Each non-absorbing step samples in
\[0, 1) against cached cumulative probabilities; the final band ends at 1.
Empty rows repeat without consuming randomness. No history is needed.
On RNG failure, out_count identifies the completed prefix; the remaining
output is untouched and the RNG may already have advanced. Validation
failures set out_count to zero without modifying out_states or the RNG.

**Params:**

- `rng` borrowed initialized RNG; never retained
- `out_states` out; capacity in IDs; NULL for zero samples; must not overlap rng
- `out_count` out; number of completed writes; must not overlap out_states or rng

**Ownership:** borrows model, RNG, and output storage for the call.

**Errors:**

NULL model, RNG, out_count, or output for nonzero samples asserts.
An invalid initial ID returns GLOBAL_BLAZE_ERROR_MARKOV_INVALID_STATE even
for zero samples. Insufficient capacity returns
GLOBAL_BLAZE_ERROR_MARKOV_OUTPUT_CAPACITY. RNG failures are forwarded.

**Thread-safety:**

Concurrent sampling requires distinct RNGs and output storage and excludes
model mutation. The caller synchronizes shared RNG access.

**Complexity:**

O(sample_count + sum of visited edge counts) time, O(1) space;
successful sampling allocates nothing. Error forwarding uses the error pool.

### `BMarkovStationaryResult`

```c
typedef struct BMarkovStationaryResult {
  uint64 iterations;
  real64 residual_total_variation;
} BMarkovStationaryResult;
```

diagnostics for a numerical stationary-distribution solve.

**Fields:**

- `iterations` completed lazy updates, excluding the final residual evaluation
- `residual_total_variation` TV(p, pP); not a bound on TV(p, true stationarity)

**Ownership:** caller-owned value; holds no model storage.

### `BMarkovMixingResult`

```c
typedef struct BMarkovMixingResult {
  uint64 iterations;
  real64 total_variation_upper_bound;
} BMarkovMixingResult;
```

a numerical sufficient mixing-time upper bound and its distance bound.

**Fields:**

- `iterations` tested transition count; not necessarily the minimum mixing time
- `total_variation_upper_bound` common-row-mass bound, with rounding allowance

**Ownership:** caller-owned value; holds no model storage.

### `blaze_markov_model_train`

```c
extern NEXUS_NODISCARD NexusError *blaze_markov_model_train(BMarkovModel *model, const BMarkovModelStateID *observations,
                                                            uint_large observation_count, uint_large *out_transition_count);
```

learns first-order transition counts from consecutive observed IDs.

Adds one to each observed adjacent pair; preserves existing weights. Calls
are independent sequences, with no transition inferred across call boundaries.
Empty and singleton sequences add no edges. Validates every ID before any
mutation. On weight overflow, completed pairs remain learned and the reported
count identifies that prefix; the failing pair is unchanged.

**Params:**

- `observations` borrowed IDs; NULL allowed only for zero observations
- `out_transition_count` out; must not overlap observations

**Ownership:** borrows input/output; new edges are owned by model.

**Errors:**

NULL model, output, or nonempty observations asserts. Invalid IDs return
GLOBAL_BLAZE_ERROR_MARKOV_INVALID_STATE with zero learned transitions.
Count overflow returns GLOBAL_BLAZE_ERROR_MARKOV_WEIGHT_OVERFLOW.

**Thread-safety:** requires exclusive access to model.

**Complexity:**

O(observations + sum of visited outgoing edge counts) time; new edges may
allocate. Weight changes rebuild the visited row's cached probabilities.

### `blaze_markov_model_distribution_predict`

```c
extern NEXUS_NODISCARD NexusError *blaze_markov_model_distribution_predict(const BMarkovModel *model, BMarkovModelStateID initial_state_id,
                                                                           uint64 transition_count, real64 *out_probabilities,
                                                                           uint_large output_capacity, real64 *scratch, uint_large scratch_capacity);
```

predicts the probability distribution after a fixed transition count.

Starts with unit mass on initial_state_id and repeatedly applies p \<- pP.
Zero transitions returns that point distribution. Empty rows retain their
mass. Probabilities are indexed by state ID; numerical mass drift is
normalized after each step. No RNG is used.

**Params:**

- `out_probabilities` out; output_capacity real64 entries; untouched on validation failure
- `scratch` writable; scratch_capacity entries; must not overlap output

**Ownership:** borrows model and caller-owned buffers; retains nothing.

**Errors:**

NULL model or either buffer asserts. Invalid initial IDs return
GLOBAL_BLAZE_ERROR_MARKOV_INVALID_STATE. Either capacity below the state
count returns GLOBAL_BLAZE_ERROR_MARKOV_OUTPUT_CAPACITY.

**Thread-safety:** safe with concurrent reads and separate buffers; excludes mutation.

**Complexity:**

O(S + transition_count \* (S + T)) time, O(S) caller scratch;
S states, T edges; no allocation.

### `blaze_markov_model_stationary_distribution_get`

```c
extern NEXUS_NODISCARD NexusError *blaze_markov_model_stationary_distribution_get(const BMarkovModel *model, real64 residual_tolerance,
                                                                                  uint64 iteration_limit, real64 *out_probabilities,
                                                                                  uint_large output_capacity, real64 *scratch,
                                                                                  uint_large scratch_capacity, BMarkovStationaryResult *out_result);
```

computes an approximate stationary vector by lazy power iteration.

Starts uniformly and updates p \<- (p + pP) / 2. Lazification preserves
stationary vectors and lets the solver handle periodic chains; it never
changes the model. Success means TV(p,pP) \<= residual_tolerance. This residual
is not an error bound to a true stationary vector or a mixing-time claim:
slowly mixing chains can have tiny residuals far from equilibrium.
Reducible models may have multiple stationary vectors; no uniqueness is
asserted. The uniform start selects a deterministic candidate.
On iteration-limit failure, output contains the last candidate and diagnostics.
A zero limit evaluates only the initial uniform candidate.

**Params:**

- `out_probabilities` out; output_capacity entries; indexed by state ID
- `scratch` writable; scratch_capacity entries; must not overlap output
- `out_result` out; must not overlap either buffer

**Ownership:** borrows model and buffers; retains nothing.

**Errors:**

NULL model, either buffer, or result asserts. Invalid/non-finite tolerance
outside (0,1) returns GLOBAL_BLAZE_ERROR_MARKOV_INVALID_ARGUMENT.
Empty models return GLOBAL_BLAZE_ERROR_MARKOV_INVALID_STATE; insufficient
capacities return GLOBAL_BLAZE_ERROR_MARKOV_OUTPUT_CAPACITY. These validation
failures leave outputs untouched. Exhaustion returns
GLOBAL_BLAZE_ERROR_MARKOV_ITERATION_LIMIT with the last candidate/residual.

**Thread-safety:** safe with concurrent reads and separate buffers; excludes mutation.

**Complexity:**

O((iteration_limit + 1) \* (S + T)) time, O(S) caller scratch;
no allocation.

### `blaze_markov_model_mixing_time_get`

```c
extern NEXUS_NODISCARD NexusError *blaze_markov_model_mixing_time_get(const BMarkovModel *model, real64 tolerance, uint64 iteration_limit,
                                                                      real64 *workspace, uint_large workspace_capacity,
                                                                      BMarkovMixingResult *out_result);
```

bounds worst-start mixing time using common mass in rows of P^n.

Tests n = 0,1,2,4,..., including iteration_limit as the final checkpoint.
The exact-arithmetic upper bound is 1 - sum_j min_i P^n(i,j). It bounds
max_i TV(P^n(i,.),pi) for every stationary pi, without assuming that a
numerical stationary solver found the correct vector. Success establishes a
sufficient transition count, not the smallest possible mixing time.
A rounding allowance is added; calculations remain real64 numerical
estimates, not formal interval-arithmetic certificates. Very tight tolerances
may be unresolvable. Periodic/multiple-closed-class models need not establish
the bound. Limit failure means no bound was established within that budget;
it does not prove that the chain never mixes. Single-state models return zero.

**Params:**

- `workspace` writable; at least 3 \* state_count real64 entries
- `out_result` out; must not overlap workspace; latest checkpoint on limit failure

**Ownership:** borrows model and caller workspace; retains nothing.

**Errors:**

NULL model, workspace, or result asserts. Invalid/non-finite tolerance
outside (0,1) returns GLOBAL_BLAZE_ERROR_MARKOV_INVALID_ARGUMENT.
Empty models return GLOBAL_BLAZE_ERROR_MARKOV_INVALID_STATE; insufficient
workspace returns GLOBAL_BLAZE_ERROR_MARKOV_OUTPUT_CAPACITY. Validation
failures leave outputs untouched. An unestablished bound at the limit returns
GLOBAL_BLAZE_ERROR_MARKOV_ITERATION_LIMIT with the latest checkpoint/bound.

**Thread-safety:** safe with concurrent reads and separate workspace; excludes mutation.

**Complexity:**

O((iteration_limit + 1) \* S \* (S + T)) time, O(S) caller workspace;
no dense matrix, RNG, or allocation. Geometric checkpoints bound repeated work.

**See:** adr/0002-owned-weighted-markov-model

## PROBABILITY: MARKOV SEQUENCES

### `BMarkovSequenceKind`

Summary: fixed-order and variable-order context selection.

```c
typedef enum BMarkovSequenceKind {
  BMSK_FIXED,
  BMSK_VARIABLE
} BMarkovSequenceKind;
```

### `BMarkovSequenceDescriptor`

```c
typedef struct BMarkovSequenceDescriptor {
  BMarkovSequenceKind kind;
  uint32              max_order;
  uint64              min_context_observations;
} BMarkovSequenceDescriptor;
```

construction settings for a sparse sequence model.

**Fields:**

- `kind` fixed exact-length contexts, or longest-supported-suffix backoff
- `max_order` number of preceding symbols; zero models independent symbols
- `min_context_observations` variable-order support threshold; zero means one;
  the nonempty root distribution is always the final fallback

**Ownership:** copied during construction; retains no pointers.

### `BMarkovSequenceModel`

```c
typedef struct BMarkovSequenceModel BMarkovSequenceModel;
```

an opaque trainer and compiler for symbol-context Markov chains.

Interns sparse observed contexts in a suffix automaton and compiles context
selection into a separate BMarkovModel. The probability engine knows no
symbols or history. Model order and kind are immutable after construction.
Training calls are independent sequences, with no cross-call transitions.

**Ownership:** owns vocabulary IDs, contexts, counts, and the compiled engine.

**Thread-safety:**

Mutations/compilation/destruction require exclusive access. Compiled reads
and sampling support concurrency with distinct RNGs and output buffers.

**See:** adr/0003-sparse-markov-context-automaton

### `BMarkovSequenceSymbolID`

Summary: a stable zero-based symbol ID belonging to one sequence model.

```c
typedef uint64 BMarkovSequenceSymbolID;
```

### `BMarkovSequenceStateDescriptor`

```c
typedef struct BMarkovSequenceStateDescriptor {
  uint32                  context_order;
  uint32                  selected_order;
  boolean                 has_symbol;
  boolean                 has_distribution;
  BMarkovSequenceSymbolID last_symbol;
  uint64                  observation_count;
} BMarkovSequenceStateDescriptor;
```

detached metadata translating one compiled state back to symbol context.

**Fields:**

- `context_order` retained history length; zero for a zero-order model
- `selected_order` suffix length supplying probabilities; valid when has_distribution
- `has_symbol` FALSE only for the empty/root context
- `has_distribution` FALSE for a terminal fixed-order context
- `last_symbol` last symbol of this context; UINT64_MAX_VAL for the empty root
- `observation_count` selected context's observed successor count, or zero

**Ownership:** a caller-owned snapshot; no pointers into the model.

### `BLAZE_ERROR_SEQUENCE_FACILITY`, `BMarkovSequenceErrorCategory`, `BLAZE_SEQUENCE_ERROR_LIST`, `BMarkovSequenceError`

Summary: sequence-layer validation and lifecycle failures.

```c
#define BLAZE_ERROR_SEQUENCE_FACILITY NEXUS_PROGRAM_ERROR_FACILITY_IDENTIFIER_CREATE((uint32)'M', (uint32)'S', (uint32)'E', (uint32)'Q')
typedef enum BMarkovSequenceErrorCategory {
  BMSEC_INPUT,
  BMSEC_COUNT
} BMarkovSequenceErrorCategory;
#define BLAZE_SEQUENCE_ERROR_LIST(X, library, facility)                                                                                              \
  X(BLAZE_ERROR_SEQUENCE_INVALID_SYMBOL, (uint32)BMSEC_INPUT, 1U, library, facility)                                                                 \
  X(BLAZE_ERROR_SEQUENCE_NOT_COMPILED, (uint32)BMSEC_INPUT, 2U, library, facility)                                                                   \
  X(BLAZE_ERROR_SEQUENCE_CONTEXT_UNAVAILABLE, (uint32)BMSEC_INPUT, 3U, library, facility)                                                            \
  X(BLAZE_ERROR_SEQUENCE_UNTRAINED, (uint32)BMSEC_INPUT, 4U, library, facility)
NEXUS_ERROR_FACILITY_DEFINE(BMarkovSequenceError, BLAZE_ERROR_LIBRARY_IDENTIFIER, BLAZE_ERROR_SEQUENCE_FACILITY, BLAZE_SEQUENCE_ERROR_LIST)
```

### `blaze_markov_sequence_create`

```c
extern NEXUS_NODISCARD NexusError *blaze_markov_sequence_create(const BMarkovSequenceDescriptor *descriptor, BMarkovSequenceModel **out_model);
```

creates an untrained sequence model from copied settings.

**Params:**

- `out_model` out; owns the result on success, NULL on failure

**Ownership:** caller destroys the result with blaze_markov_sequence_destroy.

**Errors:**

NULL descriptor or output asserts. Unknown kind returns
GLOBAL_BLAZE_ERROR_MARKOV_INVALID_ARGUMENT. Hash-map errors are forwarded.
Order does not preallocate S^N states or order-sized buffers.

### `blaze_markov_sequence_destroy`

```c
extern void blaze_markov_sequence_destroy(BMarkovSequenceModel *model);
```

destroys a sequence model and its owned probability engine.

**Ownership:** consumes model; all IDs and borrowed engines expire.

**Errors:** NULL model asserts.

**Thread-safety:** requires exclusive access.

### `blaze_markov_sequence_symbol_new`

```c
extern BMarkovSequenceSymbolID blaze_markov_sequence_symbol_new(BMarkovSequenceModel *model);
```

registers a new symbol and returns its stable ID.

Symbols carry no text or application payload; callers retain their own
ID-to-value mapping. Invalidates compilation and borrowed engine/state IDs.

**Returns:** a stable zero-based symbol ID, never removed or reused.

**Ownership:** model owns the vocabulary entry.

**Errors:** NULL model asserts.

**Thread-safety:** requires exclusive access.

**Complexity:** expected amortized O(1); may allocate.

### `blaze_markov_sequence_train`

```c
extern NEXUS_NODISCARD NexusError *blaze_markov_sequence_train(BMarkovSequenceModel *model, const BMarkovSequenceSymbolID *observations,
                                                               uint_large observation_count, uint_large *out_observation_count);
```

learns symbol frequencies and context-conditioned successor counts.

Fixed models learn exact-order successors and global frequencies. Variable
models learn every suffix order through max_order, including order zero.
Context nodes are created only for observed extensions plus registered
one-symbol contexts. Hash-indexed count slots avoid vocabulary scans.
Every symbol is validated before mutation. Empty input changes nothing.
Nonempty valid input invalidates compilation, even if it overflows later.

**Params:**

- `observations` borrowed symbol IDs; NULL allowed for zero count
- `out_observation_count` out; completed symbols; must not overlap observations

**Ownership:** borrows input/output; model owns new contexts and counts.

**Errors:**

NULL model/output or nonempty observations asserts. Unknown IDs return
GLOBAL_BLAZE_ERROR_SEQUENCE_INVALID_SYMBOL without mutation and with zero
progress. GLOBAL_BLAZE_ERROR_MARKOV_WEIGHT_OVERFLOW preserves completed
observations and leaves the failing observation unlearned.

**Thread-safety:** requires exclusive access.

**Complexity:**

Expected O(L \* (min(max_order,L) + 1)) time for L observations; observed
contexts/edges may allocate. Suffix scratch is reserved once per call.

### `blaze_markov_sequence_compile`

```c
extern NEXUS_NODISCARD NexusError *blaze_markov_sequence_compile(BMarkovSequenceModel *model);
```

compiles context selection and counts into a first-order engine.

Fixed models use exact max_order contexts. Variable models select the longest
suffix meeting the support threshold, falling back through shorter suffixes
to global frequencies. The retained context is not truncated to the selected
suffix, so later emissions can restore longer contexts. Zero order uses
global frequencies independently of history.
Compiled fixed-order terminal contexts are absorbing engine states for
analysis. Symbol generation stops there with CONTEXT_UNAVAILABLE, since a
composite-state self-loop would not generally emit a consistent symbol.
Recompilation replaces the engine and its state IDs; symbols stay stable.

**Ownership:** model owns the compiled engine and all mapping storage.

**Errors:**

NULL model asserts. GLOBAL_BLAZE_ERROR_SEQUENCE_UNTRAINED when no usable
observations/successors exist for the requested order. Probability-engine
errors are forwarded. A failed compile leaves the model unavailable for use.

**Thread-safety:** requires exclusive access.

**Complexity:**

O(C \* max_order + E \* max_order + sum of compiled row degrees squared)
expected time; C context nodes, E compiled edges. Base public row setters
rebuild each row while constructing it. Backoff rows may duplicate counts
across retained contexts. Compilation allocates; generation does not.

### `blaze_markov_sequence_context_state_get`

```c
extern NEXUS_NODISCARD NexusError *blaze_markov_sequence_context_state_get(const BMarkovSequenceModel *model, const BMarkovSequenceSymbolID *history,
                                                                           uint_large history_count, BMarkovModelStateID *out_state);
```

maps a seed history to a compiled context state.

**Params:**

- `history` borrowed symbols; NULL allowed for zero count; only the last
  max_order influence context, but all provided IDs are validated
- `out_state` out; assigned only on success

**Ownership:** returned engine-state ID expires on any model mutation.

**Errors:**

NULL model/output or nonempty history asserts. NOT_COMPILED when dirty;
INVALID_SYMBOL for unknown IDs; CONTEXT_UNAVAILABLE for fixed histories
shorter than max_order or with an unobserved exact suffix. Terminal fixed
contexts can be resolved; inspect has_distribution before requesting symbols.

**Thread-safety:** safe during concurrent compiled reads.

**Complexity:** expected O(history_count + max_order) time; no allocation.

### `blaze_markov_sequence_engine_get`

```c
extern NEXUS_NODISCARD NexusError *blaze_markov_sequence_engine_get(const BMarkovSequenceModel *model, const BMarkovModel **out_engine,
                                                                    uint_large *out_state_count);
```

borrows the compiled engine for distribution, stationarity, and mixing.

**Params:**

- `out_engine/out_state_count` out; assigned only on success

**Ownership:**

The engine is read-only and model-owned; never mutate or destroy it. This
borrow and every engine-state ID expire on training, symbol registration,
recompilation, or destruction. Symbol IDs remain stable until destruction.

**Errors:** NULL model/either output asserts. NOT_COMPILED when dirty.

**Thread-safety:** safe during concurrent compiled reads.

**See:** blaze_markov_model_distribution_predict

### `blaze_markov_sequence_state_get`

```c
extern NEXUS_NODISCARD NexusError *blaze_markov_sequence_state_get(const BMarkovSequenceModel *model, BMarkovModelStateID state_id,
                                                                   BMarkovSequenceStateDescriptor *out_state);
```

copies context, backoff, and symbol metadata for a compiled state.

**Params:**

- `out_state` out; assigned only on success

**Ownership:** output is a detached snapshot; retains no storage.

**Errors:**

NULL model/output asserts. NOT_COMPILED when dirty; an out-of-range compiled
state ID returns GLOBAL_BLAZE_ERROR_MARKOV_INVALID_STATE.

**Thread-safety:** safe during concurrent compiled reads.

**Complexity:** O(1) time; no allocation.

### `blaze_markov_sequence_next_distribution_get`

```c
extern NEXUS_NODISCARD NexusError *blaze_markov_sequence_next_distribution_get(const BMarkovSequenceModel    *model,
                                                                               const BMarkovSequenceSymbolID *history, uint_large history_count,
                                                                               real64 *out_probabilities, uint_large output_capacity,
                                                                               uint32 *out_selected_order);
```

computes the next-symbol distribution and reports selected context order.

**Params:**

- `history` borrowed seed symbols; NULL allowed for zero count
- `out_probabilities` out; one real64 per registered symbol
- `out_selected_order` out; must not overlap history or probability storage

**Ownership:** all buffers are borrowed, never retained.

**Errors:**

NULL model, probability output, selected-order output, or nonempty history
asserts. Context resolution errors are forwarded. Insufficient output returns
GLOBAL_BLAZE_ERROR_MARKOV_OUTPUT_CAPACITY; terminal fixed contexts return
CONTEXT_UNAVAILABLE. Validation failures leave probability/order outputs
untouched. Probability-engine errors are forwarded.

**Thread-safety:** safe during concurrent compiled reads with separate output.

**Complexity:**

O(history_count + max_order + vocabulary + row degree) time;
no RNG or allocation.

### `blaze_markov_sequence_sample`

```c
extern NEXUS_NODISCARD NexusError *blaze_markov_sequence_sample(const BMarkovSequenceModel *model, NexusRandomGenerator *rng,
                                                                const BMarkovSequenceSymbolID *history, uint_large history_count,
                                                                BMarkovSequenceSymbolID *out_symbols, uint_large output_capacity,
                                                                uint_large sample_count, uint_large *out_count);
```

generates symbols from a compiled context-state Markov engine.

Seed history is excluded from output. Variable-order and complete fixed-order
graphs delegate full traversal to BMarkovModel, then translate state IDs in
place. Fixed graphs with terminals check for an available successor each step.
RNG and terminal failures report the completed symbol prefix and preserve the
unwritten suffix. No implicit training or compilation occurs during sampling.

**Params:**

- `history` borrowed seed; NULL allowed for zero count
- `out_symbols` out; NULL allowed for zero samples
- `out_count` out; must not overlap history, symbols, or RNG

**Ownership:** borrows model, initialized RNG, and buffers; retains nothing.

**Errors:**

NULL model/RNG/count, nonempty history, or nonempty output asserts.
Insufficient capacity returns GLOBAL_BLAZE_ERROR_MARKOV_OUTPUT_CAPACITY.
Context resolution errors and RNG errors are forwarded; fixed terminal
contexts return CONTEXT_UNAVAILABLE. Validation failures report zero output.

**Thread-safety:** compiled model reads may be concurrent; RNG/output must be distinct.

**Complexity:**

O(history_count + max_order + visited edge counts + sample_count)
time; O(1) scratch; no allocation.

## HIDDEN MARKOV MODELS

### `BHmmResult`

```c
typedef struct BHmmResult {
  real64 log_likelihood;
  uint32 iterations;
} BHmmResult;
```

how a Baum-Welch fit ended.

**Params:**

- `log_likelihood` of all sequences, at the parameters returned
- `iterations` re-estimations made

### `blaze_hmm_workspace_count_get`

```c
extern NEXUS_NODISCARD BMathStatus blaze_hmm_workspace_count_get(size_t steps, uint32 states, uint32 symbols, size_t *out_count);
```

real64 scratch elements the hidden Markov calls need.

**Params:**

- `steps` the longest sequence
- `states` hidden states
- `symbols` observable symbols for blaze_hmm_fit; 0 for smooth and decode

**Returns:**

BMS_SUCCESS, or BMS_INVALID_ARGUMENT for no steps or states, or an
oversized request.

**Errors:** a NULL out_count asserts.

### `blaze_hmm_smooth`

```c
extern NEXUS_NODISCARD BMathStatus blaze_hmm_smooth(const real64 *initial, const BMatrixNdConstf64 *transition,
                                                    const BMatrixNdConstf64 *log_emissions, BMatrixNdf64 *out_posteriors, real64 *transition_counts,
                                                    real64 *workspace, size_t workspace_count, real64 *out_log_likelihood);
```

forward-backward: how likely a sequence is, and where the hidden state probably was.

Emissions are given as log likelihoods, one row per step and one column per
state, so any emission law works. Both passes are scaled, so long sequences do
not underflow.

**Params:**

- `initial` states probabilities
- `transition` states by states; each row sums to 1
- `log_emissions` steps by states; -infinity means impossible
- `out_posteriors` NULL, or steps by states: P(state at step | all data)
- `transition_counts` NULL, or states by states: expected transitions are
  added to it

**Returns:**

BMS_SUCCESS, BMS_INVALID_ARGUMENT, BMS_SHAPE_MISMATCH,
BMS_WORKSPACE_TOO_SMALL, or BMS_NONFINITE when the model cannot produce the
sequence.

**Errors:** NULL pointers (other than the optional ones) assert.

**Complexity:** O(steps states^2).

### `blaze_hmm_decode`

```c
extern NEXUS_NODISCARD BMathStatus blaze_hmm_decode(const real64 *initial, const BMatrixNdConstf64 *transition,
                                                    const BMatrixNdConstf64 *log_emissions, uint32 *out_path, real64 *workspace,
                                                    size_t workspace_count, real64 *out_log_probability);
```

Viterbi: the single most probable sequence of hidden states.

**Params:**

- `out_path` steps state indices

**Returns:** as blaze_hmm_smooth; out_log_probability is that of the path with the data.

**Errors:** NULL pointers assert.

**Complexity:** O(steps states^2).

### `blaze_hmm_fit`

```c
extern NEXUS_NODISCARD BMathStatus blaze_hmm_fit(const uint32 *symbols, const size_t *sequence_lengths, size_t sequence_count, real64 tolerance,
                                                 uint32 maximum_iterations, real64 *initial, BMatrixNdf64 *transition, BMatrixNdf64 *emission,
                                                 real64 *workspace, size_t workspace_count, BHmmResult *out_result);
```

Baum-Welch: fit a model with symbol emissions to sequences.

Expectation maximization from the given parameters; it finds a local optimum
and needs a start that is not symmetric between states. A state never visited
keeps its rows. Stops when the log likelihood gains less than tolerance.

**Params:**

- `symbols` all sequences one after another, each below emission->columns
- `sequence_lengths` steps of each sequence, sequence_count of them
- `initial, transition, emission` starting model in, fitted model out

**Returns:**

BMS_SUCCESS, BMS_LIMIT at maximum_iterations, or a status of
blaze_hmm_smooth.

**Errors:** NULL pointers assert.

**Complexity:** O(steps states (states + 1)) per iteration.

## KALMAN FILTERING

### `blaze_kalman_workspace_count_get`

```c
extern NEXUS_NODISCARD BMathStatus blaze_kalman_workspace_count_get(uint32 states, uint32 observations, size_t *out_count);
```

real64 scratch elements both Kalman steps need.

**Params:**

- `states` dimension of the state; observations  of a measurement

**Returns:** BMS_SUCCESS, or BMS_INVALID_ARGUMENT for a zero or oversized dimension.

**Errors:** a NULL out_count asserts.

### `blaze_kalman_predict`

```c
extern NEXUS_NODISCARD BMathStatus blaze_kalman_predict(const BMatrixNdConstf64 *transition, const BMatrixNdConstf64 *process_noise, real64 *state,
                                                        BMatrixNdf64 *covariance, real64 *workspace, size_t workspace_count);
```

advance the estimate one step: x = F x, P = F P F' + Q.

add a control input to the state yourself, after the call.

**Params:**

- `state` in/out
- `covariance` in/out, states by states, symmetric

**Returns:**

BMS_SUCCESS, BMS_INVALID_ARGUMENT, BMS_SHAPE_MISMATCH or
BMS_WORKSPACE_TOO_SMALL.

**Errors:** NULL pointers assert.

### `blaze_kalman_update`

```c
extern NEXUS_NODISCARD BMathStatus blaze_kalman_update(const BMatrixNdConstf64 *observation, const BMatrixNdConstf64 *measurement_noise,
                                                       const real64 *measurement, real64 *state, BMatrixNdf64 *covariance, real64 *workspace,
                                                       size_t workspace_count, real64 *out_log_likelihood);
```

correct the estimate with a measurement z = H x + noise of covariance R.

The gain comes from a Cholesky solve and the covariance is updated in Joseph
form, which keeps it symmetric and positive semidefinite under rounding.

**Params:**

- `out_log_likelihood` NULL, or the log density of the measurement given the past

**Returns:**

BMS_SUCCESS, BMS_NOT_POSITIVE_DEFINITE when H P H' + R is not, or the
statuses of blaze_kalman_predict. State and covariance are untouched on failure.

**Errors:** NULL pointers (other than out_log_likelihood) assert.

## TIME SERIES

### `blaze_series_moving_average`

```c
extern NEXUS_NODISCARD BMathStatus blaze_series_moving_average(const real64 *values, size_t count, size_t window, real64 *out);
```

mean of each window of consecutive values.

**Params:**

- `out` count - window + 1 entries

**Returns:**

BMS_SUCCESS, or BMS_INVALID_ARGUMENT for a zero window or one longer
than the series.

**Errors:** NULL pointers assert.

**Complexity:** O(count).

### `blaze_series_exponential_average`

```c
extern NEXUS_NODISCARD BMathStatus blaze_series_exponential_average(const real64 *values, size_t count, real64 weight, real64 *out);
```

exponentially weighted average: out\[t\] = out\[t-1\] + weight (values\[t\] - out\[t-1\]).

**Params:**

- `weight` in (0, 1\]; out may be values itself

**Returns:** BMS_SUCCESS, or BMS_INVALID_ARGUMENT for an empty series or a bad weight.

**Errors:** NULL pointers assert.

### `blaze_series_difference`

```c
extern NEXUS_NODISCARD BMathStatus blaze_series_difference(const real64 *values, size_t count, size_t lag, real64 *out);
```

values\[t + lag\] - values\[t\].

**Params:**

- `out` count - lag entries; may be values itself

**Returns:** BMS_SUCCESS, or BMS_INVALID_ARGUMENT for a lag of 0 or at least count.

**Errors:** NULL pointers assert.

### `blaze_series_autocorrelation`

```c
extern NEXUS_NODISCARD BMathStatus blaze_series_autocorrelation(const real64 *values, size_t count, size_t maximum_lag, real64 *out,
                                                                real64 *workspace);
```

autocorrelation at lags 0 to maximum_lag.

the usual estimator, dividing every lag by count, which keeps the
sequence positive semidefinite.

**Params:**

- `out` maximum_lag + 1 entries; out\[0\] is 1
- `workspace` count entries

**Returns:**

BMS_SUCCESS, BMS_INVALID_ARGUMENT for a lag of at least count, or
BMS_NONFINITE when the series does not vary.

**Errors:** NULL pointers assert.

**Complexity:** O(count maximum_lag).

### `blaze_series_autoregression_fit`

```c
extern NEXUS_NODISCARD BMathStatus blaze_series_autoregression_fit(const real64 *autocorrelations, size_t order, real64 *out_coefficients,
                                                                   real64 *out_partial, real64 *out_noise_share);
```

fit an autoregression by the Yule-Walker equations (Levinson-Durbin).

**Params:**

- `autocorrelations` order + 1 entries, from blaze_series_autocorrelation
- `out_coefficients` order entries: x_t = c1 x\_{t-1} + ... + noise
- `out_partial` NULL, or order entries: the partial autocorrelations
- `out_noise_share` variance of the noise as a share of the series' variance

**Returns:**

BMS_SUCCESS, BMS_INVALID_ARGUMENT for order 0, or BMS_NOT_POSITIVE_DEFINITE
when the values are not autocorrelations.

**Errors:** NULL pointers (other than out_partial) assert.

**Complexity:** O(order^2).

## CHAIN ANALYSIS

### `blaze_chain_workspace_count_get`

```c
extern NEXUS_NODISCARD BMathStatus blaze_chain_workspace_count_get(uint32 states, size_t *out_count);
```

the real64 workspace any chain analysis of this many states needs.

**Returns:** BMS_SUCCESS, or BMS_INVALID_ARGUMENT for 0 or more than 100000 states.

**Errors:** a NULL out asserts.

### `blaze_chain_classes_compute`

```c
extern NEXUS_NODISCARD BMathStatus blaze_chain_classes_compute(const BMatrixNdConstf64 *transition, real64 *workspace, size_t workspace_count,
                                                               uint32 *classes, boolean *closed, uint32 *periods, uint32 *class_count);
```

split the states into communicating classes and describe each.

**Params:**

- `classes` per state, its class; classes are numbered by their lowest state
- `closed` per class (room for one per state), whether it cannot be left
- `periods` per class: the common divisor of its return times; 0 when the
  class can never return (a single state without a self transition)
- `class_count` the number of classes

**Returns:** BMS_SUCCESS, BMS_INVALID_ARGUMENT or BMS_WORKSPACE_TOO_SMALL.

**Errors:** NULL pointers assert.

**Complexity:** O(states^2).

### `blaze_chain_stationary_compute`

```c
extern NEXUS_NODISCARD BMathStatus blaze_chain_stationary_compute(const BMatrixNdConstf64 *transition, real64 *workspace, size_t workspace_count,
                                                                  real64 *out);
```

the stationary distribution, by the Grassmann-Taksar-Heyman
elimination, which subtracts nothing and so keeps tiny probabilities accurate.

**Returns:**

BMS_SUCCESS; BMS_SINGULAR when several closed classes leave it not
unique; BMS_INVALID_ARGUMENT or BMS_WORKSPACE_TOO_SMALL.

**Errors:** NULL pointers assert.

**Complexity:** O(states^3).

### `blaze_chain_hitting_compute`

```c
extern NEXUS_NODISCARD BMathStatus blaze_chain_hitting_compute(const BMatrixNdConstf64 *transition, const boolean *targets, real64 *workspace,
                                                               size_t workspace_count, real64 *probabilities, real64 *times);
```

from each state, the probability of ever reaching a target set and the
expected number of steps to do so.

**Params:**

- `targets` per state, whether it is a target
- `probabilities` per state
- `times` per state; infinite where the probability is below 1

**Returns:** as blaze_chain_stationary_compute (BMS_INVALID_ARGUMENT without a target).

**Errors:** NULL pointers assert.

**Complexity:** O(states^3).

### `blaze_chain_absorption_compute`

```c
extern NEXUS_NODISCARD BMathStatus blaze_chain_absorption_compute(const BMatrixNdConstf64 *transition, const uint32 *classes, const boolean *closed,
                                                                  uint32 class_count, real64 *workspace, size_t workspace_count,
                                                                  BMatrixNdf64 *probabilities, real64 *steps);
```

where each state ends up: the probability of being absorbed into each
closed class, and the expected steps until then.

**Params:**

- `classes, closed, class_count` from blaze_chain_classes_compute
- `probabilities` states by class_count; columns of classes that
  are not closed are 0
- `steps` per state, 0 inside a closed class

**Returns:** as blaze_chain_stationary_compute.

**Errors:** NULL pointers assert.

**Complexity:** O(states^3).

### `blaze_chain_passage_compute`

```c
extern NEXUS_NODISCARD BMathStatus blaze_chain_passage_compute(const BMatrixNdConstf64 *transition, real64 *workspace, size_t workspace_count,
                                                               BMatrixNdf64 *times, real64 *kemeny);
```

mean first passage times between all pairs of an irreducible chain.

**Params:**

- `times` states by states; the diagonal holds the mean return times
- `kemeny` Kemeny's constant: the expected time to a stationary random state,
  which does not depend on the start

**Returns:**

BMS_SUCCESS; BMS_SINGULAR for a reducible chain; BMS_INVALID_ARGUMENT
or BMS_WORKSPACE_TOO_SMALL.

**Errors:** NULL pointers assert.

**Complexity:** O(states^3).

### `blaze_chain_reversal_compute`

```c
extern NEXUS_NODISCARD BMathStatus blaze_chain_reversal_compute(const BMatrixNdConstf64 *transition, const real64 *stationary, BMatrixNdf64 *reversed,
                                                                real64 *imbalance);
```

the chain run backwards in its stationary regime, and how far the chain
is from being reversible.

**Params:**

- `stationary` every entry positive
- `reversed` states by states: reversed\[i\]\[j\] = stationary\[j\] p\[j\]\[i\] / stationary\[i\]
- `imbalance` the largest |stationary\[i\] p\[i\]\[j\] - stationary\[j\] p\[j\]\[i\]|;
  0 (up to rounding) for a reversible chain

**Returns:** BMS_SUCCESS or BMS_INVALID_ARGUMENT.

**Errors:** NULL pointers assert.

### `blaze_chain_spectrum_compute`

```c
extern NEXUS_NODISCARD BMathStatus blaze_chain_spectrum_compute(const BMatrixNdConstf64 *transition, const real64 *stationary, real64 *workspace,
                                                                size_t workspace_count, real64 *eigenvalues, real64 *relaxation);
```

the eigenvalues of a reversible chain, which are real, and its
relaxation time 1 / (1 - the second largest absolute value).

**Params:**

- `stationary` every entry positive; the chain must balance against it
- `eigenvalues` per state, descending; the first is 1
- `relaxation` infinite for periodic or reducible chains

**Returns:**

BMS_SUCCESS, BMS_INVALID_ARGUMENT (also a chain that is not
reversible), BMS_WORKSPACE_TOO_SMALL or BMS_LIMIT.

**Errors:** NULL pointers assert.

### `blaze_chain_distribution_advance`

```c
extern NEXUS_NODISCARD BMathStatus blaze_chain_distribution_advance(const BMatrixNdConstf64 *transition, real64 *distribution, uint32 steps,
                                                                    real64 *workspace);
```

move a distribution over the states forward by some steps.

**Params:**

- `distribution` per state; replaced
- `workspace` states values

**Returns:** BMS_SUCCESS or BMS_INVALID_ARGUMENT.

**Errors:** NULL pointers assert.

**Complexity:** O(steps states^2).

## DECISION PROCESSES

### `BMdpModel`

```c
typedef struct BMdpModel {
  const BSparseCsrConstf64 *transitions;
  const real64             *rewards;
  uint32                    states;
  uint32                    actions;
} BMdpModel;
```

a finite Markov decision process.

**Params:**

- `transitions` states \* actions rows by states columns: row s \* actions + a
  holds where action a leads from state s, and sums to 1. An empty
  row means the action is not available there; every state needs
  one that is
- `rewards` states \* actions expected immediate rewards, laid out like the
  rows; those of unavailable actions are ignored

**Ownership:** everything is borrowed.

### `BMdpResult`

```c
typedef struct BMdpResult {
  uint32 iterations;
  real64 residual;
} BMdpResult;
```

how an iteration ended.

**Params:**

- `residual` the largest change in a value in the last sweep

### `blaze_mdp_values_iterate`

```c
extern NEXUS_NODISCARD BMathStatus blaze_mdp_values_iterate(const BMdpModel *model, real64 discount, real64 tolerance, uint32 maximum_iterations,
                                                            real64 *values, uint32 *policy, BMdpResult *result);
```

optimal values and actions for a discounted infinite horizon by value
iteration, updating in place (Gauss-Seidel).

Stops when the change is small enough that every value is within tolerance of
the optimum, and the greedy policy within twice that.

**Params:**

- `discount` in \[0, 1)
- `values` states values: the starting guess (zeros will do), then the result
- `policy` states actions, the greedy ones for values

**Returns:**

BMS_SUCCESS; BMS_INVALID_ARGUMENT; or BMS_LIMIT when maximum_iterations
sweeps were not enough, with values and policy as far as they got.

**Errors:** NULL pointers assert.

**Complexity:** O(iterations \* stored transitions).

### `blaze_mdp_policy_evaluate`

```c
extern NEXUS_NODISCARD BMathStatus blaze_mdp_policy_evaluate(const BMdpModel *model, real64 discount, const uint32 *policy, real64 tolerance,
                                                             uint32 maximum_iterations, real64 *values, BMdpResult *result);
```

the values of following one policy forever, by Gauss-Seidel sweeps.

**Params:**

- `policy` an available action per state
- `values` as for blaze_mdp_values_iterate

**Returns:** as blaze_mdp_values_iterate (without a policy to write).

### `blaze_mdp_policy_iterate`

```c
extern NEXUS_NODISCARD BMathStatus blaze_mdp_policy_iterate(const BMdpModel *model, real64 discount, real64 tolerance, uint32 maximum_iterations,
                                                            real64 *values, uint32 *policy, BMdpResult *result);
```

optimal values and actions by policy iteration: evaluate the policy,
act greedily on it, until no action improves.

Fewer, more expensive rounds than value iteration; better when the discount is
close to 1. result->iterations counts the rounds.

**Params:**

- `policy` states actions: ignored on entry, the optimal policy on return
- `values` as for blaze_mdp_values_iterate

**Returns:**

as blaze_mdp_values_iterate, maximum_iterations bounding both the
rounds and each round's sweeps.

**Errors:** NULL pointers assert.

### `blaze_mdp_horizon_solve`

```c
extern NEXUS_NODISCARD BMathStatus blaze_mdp_horizon_solve(const BMdpModel *model, real64 discount, uint32 horizon, const real64 *terminal,
                                                           real64 *values, uint32 *policies, real64 *workspace);
```

optimal actions for a fixed number of steps, by backward induction.

**Params:**

- `discount` in \[0, 1\]
- `terminal` NULL for none, or a value per state reached after the last step
- `values` per state, the optimal value with horizon steps to go
- `policies` horizon \* states: policies\[step \* states + s\] is the action to take
  in s at step (0 is the first)
- `workspace` states values

**Returns:** BMS_SUCCESS or BMS_INVALID_ARGUMENT.

**Errors:** NULL pointers (other than terminal) assert.

**Complexity:** O(horizon \* stored transitions).

## SEMI-MARKOV CHAINS

### `blaze_semimarkov_workspace_count_get`

```c
extern NEXUS_NODISCARD BMathStatus blaze_semimarkov_workspace_count_get(uint32 states, size_t *out_count);
```

the real64 workspace semi-Markov and continuous-time analyses of this
many states need.

**Returns:** as blaze_chain_workspace_count_get.

### `blaze_semimarkov_stationary_compute`

```c
extern NEXUS_NODISCARD BMathStatus blaze_semimarkov_stationary_compute(const BMatrixNdConstf64 *transition, const real64 *holding, real64 *workspace,
                                                                       size_t workspace_count, real64 *out);
```

the long run share of time spent in each state.

**Params:**

- `holding` per state, the mean time of one stay: positive and finite

**Returns:** as blaze_chain_stationary_compute.

**Errors:** NULL pointers assert.

### `blaze_semimarkov_hitting_compute`

```c
extern NEXUS_NODISCARD BMathStatus blaze_semimarkov_hitting_compute(const BMatrixNdConstf64 *transition, const real64 *holding,
                                                                    const boolean *targets, real64 *workspace, size_t workspace_count,
                                                                    real64 *probabilities, real64 *times);
```

from each state, the probability of ever reaching a target set and the
expected time to do so.

**Params:**

- `holding` per state, the mean time of one stay: non-negative; it may be
  infinite only where the target is not certain to be reached
- `times` infinite where the probability is below 1

**Returns:** as blaze_chain_hitting_compute.

**Errors:** NULL pointers assert.

### `blaze_semimarkov_occupancy_compute`

```c
extern NEXUS_NODISCARD BMathStatus blaze_semimarkov_occupancy_compute(const BMatrixNdConstf64 *transition, const BMatrixNdConstf64 *sojourn,
                                                                      const real64 *initial, uint32 horizon, real64 *workspace,
                                                                      size_t workspace_count, BMatrixNdf64 *occupancy);
```

in discrete time, the probability of being in each state at each step,
for stays of any distribution.

**Params:**

- `sojourn` states by longest stay: sojourn\[i\]\[k\] is the probability that a
  stay in i lasts k + 1 steps; each row sums to 1
- `initial` per state, the probability of starting there with a new stay
- `occupancy` (horizon + 1) by states
- `workspace` (horizon + 1) \* states + states \* (longest stay + 1) values

**Returns:** BMS_SUCCESS, BMS_INVALID_ARGUMENT or BMS_WORKSPACE_TOO_SMALL.

**Errors:** NULL pointers assert.

**Complexity:** O(horizon (states \* longest stay + states^2)).

## CONTINUOUS TIME CHAINS

### `blaze_ctmc_embedded_compute`

```c
extern NEXUS_NODISCARD BMathStatus blaze_ctmc_embedded_compute(const BMatrixNdConstf64 *generator, BMatrixNdf64 *embedded, real64 *holding);
```

the jump chain of a generator and the mean stay in each state.

**Params:**

- `embedded` states by states; a state without outgoing rates loops on itself
- `holding` per state, 1 over its total rate; infinite without one

**Returns:** BMS_SUCCESS or BMS_INVALID_ARGUMENT.

**Errors:** NULL pointers assert.

### `blaze_ctmc_stationary_compute`

```c
extern NEXUS_NODISCARD BMathStatus blaze_ctmc_stationary_compute(const BMatrixNdConstf64 *generator, real64 *workspace, size_t workspace_count,
                                                                 real64 *out);
```

the stationary distribution.

**Params:**

- `workspace` blaze_semimarkov_workspace_count_get values

**Returns:** as blaze_chain_stationary_compute.

**Errors:** NULL pointers assert.

### `blaze_ctmc_transition_compute`

```c
extern NEXUS_NODISCARD BMathStatus blaze_ctmc_transition_compute(const BMatrixNdConstf64 *generator, real64 time, real64 *workspace,
                                                                 size_t workspace_count, BMatrixNdf64 *out);
```

the transition probabilities over a length of time: exp(time \* Q).

Uniformization over a small step, then repeated squaring. Only non-negative
numbers are added, so small probabilities keep their accuracy.

**Params:**

- `time` non-negative and finite
- `workspace` blaze_semimarkov_workspace_count_get values
- `out` states by states

**Returns:** BMS_SUCCESS, BMS_INVALID_ARGUMENT or BMS_WORKSPACE_TOO_SMALL.

**Errors:** NULL pointers assert.

**Complexity:** O(states^3 (20 + log2(rate \* time))).

### `blaze_ctmc_distribution_advance`

```c
extern NEXUS_NODISCARD BMathStatus blaze_ctmc_distribution_advance(const BMatrixNdConstf64 *generator, real64 *distribution, real64 time,
                                                                   real64 *workspace, size_t workspace_count);
```

move a distribution forward in time by uniformization.

Cheaper than the whole transition matrix while the largest total rate times
time is small against the number of states.

**Returns:**

as blaze_ctmc_transition_compute; BMS_LIMIT when rate \* time exceeds
1e7 (use the matrix instead).

**Complexity:** O((rate \* time) states^2).

### `blaze_ctmc_path_sample`

```c
extern NEXUS_NODISCARD BMathStatus blaze_ctmc_path_sample(const BMatrixNdConstf64 *generator, uint32 start, real64 until, uint64 *random,
                                                          uint32 *states, real64 *times, size_t capacity, size_t *count);
```

draw one path: the states visited and when each was entered.

**Params:**

- `random` a splitmix64 state, advanced
- `until` stop before the first jump later than this
- `states` capacity entries, the first being start
- `times` capacity entries, the first being 0
- `count` entries written

**Returns:**

BMS_SUCCESS; BMS_LIMIT when capacity was reached first; or
BMS_INVALID_ARGUMENT.

**Errors:** NULL pointers assert.
