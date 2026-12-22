# Accumulate centered moments in double precision

Raw powers lose precision when the mean dwarfs the spread, and writable
accumulators expose counts and sums to corruption. Blaze owns opaque,
mergeable centered moments through order four, using Welford updates and
Pébay merges with detached snapshots. Both input precisions use `real64`
accumulation and results so single-precision input benefits from wider arithmetic.

## Consequences

Streaming requires one initial allocation. Failed updates and merges preserve
the previous state. Degrees of freedom and finite-sample corrections are
explicit, and undefined statistics and nonfinite inputs fail. Central sums
can still overflow or underflow. Buffer operations follow the
[borrowed storage contract (ADR 0004)](0004-reusable-dense-factorizations.md).
See [descriptive statistics](../../ALGORITHMS.md#descriptive-and-streaming-statistics).
