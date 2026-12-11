# 0003. Sparse Markov context automaton

## Status
Proposed — implementation draft for Mr. Hoorn to finalize.

## Context and Problem Statement

Higher-order sequence models need historical contexts and symbol translation;
the probability engine in [0002-owned-weighted-markov-model](0002-owned-weighted-markov-model.md)
should remain order-agnostic. Variable order additionally needs longest-suffix
selection when a context lacks sufficient successor observations.

## Decision Drivers

- Retain the general mathematical primitive and its analysis APIs.
- Instantiate observed contexts rather than enumerate S^N possible sequences.
- Train counts without a linear vocabulary scan for every observation.
- Preserve history independently from the shorter distribution chosen by backoff.
- Make compilation, borrowed engine lifetimes, terminals, and RNG failures explicit.

## Considered Options

1. Add order and symbol handling directly to BMarkovModel.
2. Wrap BMarkovModel with context selection performed during every prediction.
3. Compile a separate suffix automaton into an ordinary BMarkovModel.

## Decision Outcome

Use an opaque BMarkovSequenceModel within the probability subsystem, with fixed/variable
settings copied at construction. Symbols are stable IDs associated with
application values by the caller. A hash-indexed trie interns context/symbol
extensions; immutable failure links identify longest proper suffixes. Contiguous
per-context count slots are indexed by the same map, giving expected O(1)
updates instead of repeated linear scans. Training resets history at each call.

Contexts and unsigned counts are training data owned by the sequence layer.
Compilation is explicit and invalidated by valid nonempty training or vocabulary
changes. It builds a separate probability engine using Blaze's owned transition
API. Sampling performs no allocation or implicit compilation. Complete graphs
use the probability engine's full trajectory sampler and translate the completed
state-ID prefix into symbol IDs in place.

Fixed order selects exactly N preceding symbols. Variable order selects the
longest suffix with enough successor observations and ultimately falls back to
the nonempty root distribution. The automaton retains the longest known history
suffix, independently of this selection. Each compiled transition emits one
symbol and advances that retained suffix. Zero order uses global frequencies,
with symbol-labelled carrier states so output translation is unambiguous.

Fixed-order contexts without successors are explicit terminal conditions for
symbol generation. The mathematical engine makes them absorbing to represent a
stopped process; repeated composite self-loops do not invent repeated output
symbols. Generation reports CONTEXT_UNAVAILABLE and the completed prefix.

### Pros and Cons of the Options

Adding order to the primitive couples a general stochastic graph to symbol
semantics. A runtime wrapper avoids replicated fallback rows but requires its own
history-dependent prediction path and complicates use of generic chain analysis.
Compilation keeps sampling and deterministic analysis on the same first-order
graph, but duplicates selected backoff rows across retained context states.

## Consequences

Expected training work is O(L*(min(N,L)+1)) for L observations. Allocations occur
for new contexts/edges; scratch is reused. Graph storage depends on observed
contexts and compiled edges, never an eagerly enumerated S^N product.

Compilation may replicate broad fallback rows. The current public transition
setter rebuilds a row on every insertion, so construction costs include the sum
of squared row degrees. This cost is confined to explicit compilation; training
uses indexed count slots and successful generation allocates nothing. Callers
can inspect the compiled state count before allocating analysis workspace.

Borrowed engines and compiled state IDs expire on mutation; symbol IDs remain
stable. No smoothing or interpolation is inferred from support-threshold backoff.
Mathematical references and examples are linked in README.md.
