# 0008. Owned cached scalar probability models

## Status
Proposed — implementation draft for Mr. Hoorn to finalize.

## Context and Problem Statement
Blaze needs reusable probability laws before inference and mixture models.
Repeatedly validating public mutable parameters and recomputing special-function
normalizers wastes work; storing RNG state alongside parameters prevents one
shared mathematical law from serving independent simulations.

## Decision Drivers
- Keep mathematical parameters valid behind the existing opaque boundary.
- Cache normalizers once and avoid allocation on successful numerical paths.
- Support likelihoods, complementary tails, quantiles, and sampling consistently.
- Preserve caller-controlled reproducible randomness and explicit work limits.
- Reuse the numerics special functions and calculus root solver.

## Considered Options
1. Stateless evaluations of caller-mutable parameter descriptors on every call.
2. Owned validated scalar-law models, detached parameter snapshots, external RNGs.
3. A model owning parameters, RNG state, and implicit sampler spare values.

## Decision Outcome
Use option 2 under `blaze_probability_*` in `b_probability.c`. A tagged public
configuration selects one law; the opaque model copies it and caches its
normalizer. Setters build a validated temporary replacement before commit.
Parameters and results are real64 independent of the configurable input precision,
consistent with statistical accumulation in
[0007-owned-moments-and-real64-statistics](0007-owned-moments-and-real64-statistics.md).
The first implementation covers 13 continuous scalar laws; categorical and
multivariate models can use separate owned representations without forcing a
scalar union to contain arrays or transition graphs.

The model does not own an RNG or spare normal. Each sample receives its Nexus
generator and explicit rejection budget. The successful path allocates nothing;
source exhaustion preserves the original error chain. Numerical/budget failures
use the existing probability facility. Evaluation outputs commit on success.
Complementary CDFs and coordinate-error quantiles expose their own work limits.

## Consequences
Shared const models support separate stochastic processes without locks inside
Blaze. Clients pay one model allocation and explicit destruction; changing a
parameter rebuilds normalization once. The present model occupies at most 64
bytes on the validation ABI, without a per-law heap graph. Discarding the second
Box-Muller variate avoids hidden mutable state at the cost of extra RNG/libm work;
future performance changes should be measured and preserve the explicit boundary.

Numerical methods retain native exponent/roundoff limits and can fail for extreme
parameters. Bounded nested rejection budgets are not a global RNG-word budget.
Densities, tails, coordinate tolerances, and sampler failure behavior are detailed
in [ALGORITHMS.md](../ALGORITHMS.md#continuous-scalar-probability-models), with
independent SciPy/mpmath, analytical, and statistical validation.
