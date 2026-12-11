# 0005. Native Jacobi spectral kernels

## Status
Proposed — implementation draft for Mr. Hoorn to finalize.

## Context and Problem Statement
PCA, minimum-norm solves, and low-rank approximations require real spectral
operations over Blaze's borrowed matrix views. The API needs explicit accuracy,
iteration, workspace, and failure contracts without introducing runtime Python
or vendor-LAPACK dependencies.

## Decision Drivers
- Preserve caller storage control and allocation-free numerical loops.
- Avoid squaring matrix conditioning for singular value calculations.
- Retain f32/f64 ABI and meaningful failure/validation evidence.
- Compare mathematical invariants rather than signs or degenerate bases.

## Considered Options
1. Eigendecompose A-transpose*A for singular values and vectors.
2. Add a mandatory external LAPACK backend.
3. Native cyclic symmetric Jacobi eigen iteration and one-sided Jacobi SVD.

## Decision Outcome
Use option 3 initially, with thin rectangular SVD via a tall workspace copy and
transposition for wide matrices. Pseudoinverse composes this SVD and an explicit
relative singular-value cutoff. Native kernels preserve deployment control and
avoid normal-equation conditioning. External/blocked backends remain possible
behind the same borrowed-view contracts after measurement.

Outputs commit only on success. Explicit sweep budgets return LIMIT rather than
silent approximation; working residuals are diagnostics, not certified error
bounds. Native unscaled rotations have finite exponent-range limitations:
rotated subnormal columns deflate after exhausting normal relative precision;
unrepresentable rotations/norms fail. This is documented rather than claiming
LAPACK-level scaling robustness. Tiny independent orthogonal modes remain intact.

## Consequences
Jacobi offers transparent orthogonality checks and a reusable dependency-free
baseline, at a higher constant cost than mature blocked bidiagonal algorithms.
No nonsymmetric/complex eigen solver is implied by the symmetric API. Mature
libraries are differential-test oracles only. This extends
[0004-reusable-dense-factorizations](0004-reusable-dense-factorizations.md), with
numerical limits and use cases recorded in [ALGORITHMS.md](../ALGORITHMS.md).
