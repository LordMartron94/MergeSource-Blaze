# 0009. Cached Gaussians with caller update workspace

## Status
Proposed — implementation draft for Mr. Hoorn to finalize.

## Context and Problem Statement
Repeated multivariate Gaussian likelihoods and mixture-model updates need valid
covariance factors without refactoring every observation or allocating every
optimization iteration. Exposing mutable factors would let callers corrupt
positive-definiteness and cached log determinants.

## Decision Drivers
- Retain the opaque, externally randomized probability-model boundary.
- Reuse the dense Cholesky, log-determinant, and triangular-solve primitives.
- Avoid successful-path allocation in numerical evaluation and repeated updates.
- Keep failure transactional while making scratch ownership explicit.
- Reject singular covariance densities and implicit regularization.

## Considered Options
1. Stateless likelihood/sampling calls that refactor caller covariance each time.
2. An owned cached model with internally allocated replacement storage per update.
3. An owned fixed-dimension cache with caller scratch for transactional updates.

## Decision Outcome
Use option 3 under `blaze_probability_multivariate_normal_*` in the probability
subsystem. Creation copies the mean and factors the covariance. Setters stage
D+D*D scalars in caller scratch, validate a complete replacement, and copy it
into existing owned buffers only on success. A changed dimension requires a new
model. Evaluation uses D scratch scalars; sampling uses 2*D to stage a complete
point before committing. Getters return detached metadata and factor/mean copies.

### Pros and Cons of the Options
Stateless factorization has simple borrowed ownership but O(D^3) cost for each
observation. Allocated replacements preserve failure atomicity and support shape
changes, but allocate in repeated fitting/update loops. Caller workspace retains
atomic numerical updates and reuse without per-update allocation, at the cost of
an explicit scratch-size contract and fixed model shape.

## Consequences
The representation stores O(D^2) owned data and caches the normalizer once.
Const models can be shared with separate workspaces and external Nexus RNGs;
mutations require caller synchronization. Setters, likelihoods, snapshots, and
successful samples allocate nothing. There is no hidden RNG or spare normal.

The initial likelihood path reuses checked triangular solves and a stable hypot
fold, which retain validation/libm overhead in hot evaluation. This is a known
throughput tradeoff for later profiling, not an unmeasured optimization claim.
Native arithmetic may fail for extreme values even with mathematically SPD input.
No singular-measure convention, automatic diagonal regularization, multivariate
CDF, or dataset pipeline is introduced. See
[ALGORITHMS.md](../ALGORITHMS.md#cached-multivariate-normal-distributions).

## Related Decisions
- [0004-reusable-dense-factorizations](0004-reusable-dense-factorizations.md)
- [0008-owned-scalar-probability-models](0008-owned-scalar-probability-models.md)
