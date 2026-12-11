# 0007. Owned moments and real64 statistical accumulation

## Status
Proposed — implementation draft for Mr. Hoorn to finalize.

## Context and Problem Statement
Blaze needs independently useful statistics before likelihood models,
regression, and mixture fitting. Mutable owned accumulator descriptors would
let clients corrupt counts and centered-sum invariants. Raw power sums suffer
cancellation when data has a large mean relative to its variance.

## Decision Drivers
- Preserve the opaque ownership boundary for persistent mathematical models.
- Merge streaming summaries without storing observations or allocating per item.
- Make sample/population and corrected-moment conventions explicit.
- Improve f32 accumulation while retaining typed input views.
- Keep dataset/missing-value/preprocessing policy out of Blaze.

## Considered Options
1. Public mutable raw sums and native-precision statistical arithmetic.
2. Opaque real64 centered moments and real64 buffer statistics.
3. Arbitrary-precision or dynamically scaled arbitrary-order moments.

## Decision Outcome
Use option 2 with explicit orders 1..4 and detached snapshots. Welford updates
and Pébay merges use real64 central sums for either input precision. Persistent
accumulators allocate once through Nexus; buffer operations take caller scratch.
Only required orders are computed, and failed updates/merges leave state intact.

Public statistical outputs are real64 even for f32 inputs; typed suffixes select
the input representation. This is a deliberate statistical-precision boundary,
like the existing real64 Markov probabilities, rather than a hidden conversion
policy in dataset infrastructure. Degrees of freedom and finite-sample
corrections are explicit. Nonfinite inputs and undefined constant statistics
are rejected rather than silently filtered or returned as NaN success.

## Consequences
The representation avoids raw-power cancellation and retains low-allocation
streaming/merge use cases. Raw central sums can still overflow/underflow; no
arbitrary-range robustness is claimed. A fourth-sum underflow that would produce
an impossible kurtosis returns ROUNDOFF. Packed covariance scratch saves roughly
half a dense temporary matrix; final covariance/correlation and means commit
together. Exact-value mode and type-7 empirical quantiles remain separate from
future KDE and parametric distributions. See
[ALGORITHMS.md](../ALGORITHMS.md#descriptive-and-streaming-statistics) and the
borrowed numerical storage contracts in
[0004-reusable-dense-factorizations](0004-reusable-dense-factorizations.md).
