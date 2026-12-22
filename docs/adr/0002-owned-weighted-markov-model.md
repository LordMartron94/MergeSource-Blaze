# Own Markov transitions and normalize on edit

Writable descriptors let callers corrupt state IDs and probability totals.
Blaze owns sparse rows, exposes snapshots and converts checked unsigned
64-bit counts to cumulative `real64` probabilities on each edit. Callers
supply independent generators so they can share a read-only model and
sample trajectories without allocating or normalizing on each step.

## Considered Options

Caller-normalized probabilities permit inconsistent rows. Fractional weights
require extra rounding and validation, while integer counts preserve exact
totals and allow overflow rejection before mutation. Treating an empty row
as absorbing fills the requested trajectory without drawing randomness,
whereas stopping at that row would shorten a successful result.

## Consequences

Edits and sampling scan the affected row. Conversion above 2^53 can round
away rare transitions. Sampling excludes the initial state and reports the
completed prefix on generator failure. Training validates IDs first and
reports partial progress on overflow.

A small stationarity residual can hide slow mixing. To bound mixing from
any start, Blaze sums the column minima of powers of the transition matrix
and subtracts that shared mass from one. Streaming rows at doubling
checkpoints and the final budget limit uses linear workspace and avoids
relying on a numerical stationary candidate. The bound can be conservative
and includes a rounding allowance. Exhausting the budget leaves mixing
unproven. See the [mathematical references](../../README.md).
