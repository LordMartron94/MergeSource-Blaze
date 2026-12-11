# 0002. Owned weighted Markov model

## Status
Proposed — implementation draft for Mr. Hoorn to finalize.

## Context and Problem Statement

The initial sparse first-order Markov model returned writable state descriptors
and nested transition pointers. Callers could invalidate IDs, counts, ownership,
and probability totals. Prediction sampled a trajectory but accepted history and
retained one borrowed RNG in the model. Empty rows left output unwritten, and RNG
errors were discarded.

## Decision Drivers

- Retain stable IDs, slabbed states, and contiguous sparse outgoing edges.
- Let Blaze enforce transition ownership and weight invariants.
- Support observed transition counts without caller normalization.
- Keep successful sampling allocation-free and share a model across RNG streams.
- Define empty rows, rounding, validation, and partial failures explicitly.

## Considered Options

1. Caller-normalized real64 probabilities in mutable state descriptors.
2. Owned relative weights, initially considered as real64 values, with unsigned
   integer counts selected by Mr. Hoorn and conversion to real64 probabilities.
3. Terminate sampling at empty rows, or treat those rows as implicit self-loops.

## Decision Outcome

Blaze owns transitions and exposes detached metadata and transition snapshots.
One edge per destination stores a positive uint64 weight; setting zero removes
it. A checked uint64 total rejects overflow before any mutation. Each mutation
rebuilds cumulative real64 probability bands from exact integer prefixes; the
last band ends at 1. This keeps normalization and division out of sampling.

The sampling API takes an initial state ID, caller RNG, output capacity, requested
count, and completed count. The initial state is excluded from output. This is
trajectory generation, not distribution prediction. Earlier history has no role
in a first-order model. The old predict signature and mutable descriptor API are
replaced; there are no existing callers in this checkout.

Empty rows are absorbing. They produce repeated current-state IDs and consume no
randomness. RNG failure forwards its cause, reports the completed prefix, and
leaves the suffix untouched. Invalid IDs and capacity fail before sampling.

### Pros and Cons of the Options

Caller-managed probabilities give direct control but permit corrupt ownership and
require manual normalization. Owned weights centralize invariants and allow
independent edge edits. Integer counts preserve totals exactly, while real64
weights would allow fractional evidence but need finite-value and accumulation
checks. Integer totals can overflow and must be rejected; conversion above 2^53
rounds. Tiny transition probabilities may be below the RNG's real64 resolution.

Stopping at empty rows represents terminal processes naturally, but makes every
successful request potentially short. Absorbing self-loops define a complete
Markov chain and fill the requested trajectory consistently. Applications needing
terminal semantics must recognize their terminal IDs themselves.

## Consequences

Successful sampling allocates nothing and scans each visited row linearly. Edits
cost O(outgoing edges) and insertion may allocate. There is one extra real64
cumulative probability per edge. A model can be sampled concurrently with
independent RNGs and buffers, while mutations require exclusive access.

Training adds observed adjacent-pair counts, with ID prevalidation and explicit
prefix progress on overflow. Distribution prediction applies the sparse operator
using caller buffers. The stationary solver lazifies its own updates to handle
periodic models and explicitly reports a stationarity residual, not a distance
bound or uniqueness claim.

### Convergence analysis

A residual stopping rule alone can falsely suggest stability in a slowly mixing
chain. Instead, mixing analysis computes shared mass across all rows of P^n.
For m_j=min_i P^n(i,j), every row dominates m, so pairwise total variation and
worst-start distance to any stationary vector are at most 1-sum_j m_j.
This sufficient bound avoids trusting a numerical stationary candidate. It can
be looser than the true minimum mixing time. Checkpoints double and include the
final caller limit, keeping total propagation work O(limit*S*(S+T)) with three
S-entry buffers. Numerical rounding receives an allowance; this is not formal
interval arithmetic. Failure means the bound was not established within budget.

The alternatives considered were comparing against a numerically estimated
stationary vector and materializing all rows of P^n simultaneously. The former
requires an independent stationary-error bound, and the latter costs quadratic
storage. The chosen sufficient bound keeps linear workspace while documenting
its loss of sharpness. Hoeffding's independent-observation count is a separate
general probability operation and is never applied to dependent Markov samples.
See the mathematical sources linked in README.md.
