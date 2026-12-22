# Cache Gaussian factors and stage updates in caller memory

Refactoring a covariance matrix for each observation costs cubic time in
the dimension. Blaze caches a fixed-dimensional mean, [Cholesky factor (ADR 0004)](0004-reusable-dense-factorizations.md)
and normalizer in an opaque model. Staging replacements in caller scratch
preserves the previous model on failure without allocating in fitting loops.

## Consequences

A D-dimensional model requires quadratic storage and a new instance to
change dimension. Updates need D² + D scratch scalars, evaluation D and
sampling 2D so only complete points reach the caller. Shared readers supply
independent workspaces and [external generators (ADR 0008)](0008-owned-scalar-probability-models.md).
Writers synchronize access. Singular inputs fail without implicit
regularization. See [Gaussian models](../../ALGORITHMS.md#cached-multivariate-normal-distributions).
