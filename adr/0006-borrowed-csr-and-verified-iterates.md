# 0006. Borrowed CSR storage and verified sparse iterates

## Status
Proposed — implementation draft for Mr. Hoorn to finalize.

## Context and Problem Statement
Blaze needs sparse matrix operations and iterative systems without forcing
application allocation, mutation, or ownership policy into numerical kernels.
Stopping from a recursive residual alone can report convergence after floating
roundoff separates that residual from the actual b-A*x.

## Decision Drivers
- Canonical sparse representation with explicit capacity/overlap checks.
- Reuse Nexus sorting and Blaze matrix/span machinery.
- Avoid heap allocation and full-output scans inside sparse product loops.
- Verify residuals and preserve useful complete iterates on budget failure.

## Considered Options
1. Owned mutable sparse objects with hidden conversion/workspace allocation.
2. Borrowed CSR and recursive-only iterative stopping for minimum matvec cost.
3. Borrowed canonical CSR, row-local products, and verified complete iterates.

## Decision Outcome
Use option 3 initially. Read-only and writable CSR views borrow sorted unique
column indices, native scalar values, and size_t offsets. A symbolic pass counts
sparse product capacity; explicit zeros/cancellations retain their pattern.
Row accumulation uses caller arrays and Nexus introsort on touched columns.

Unpreconditioned CG and BiCGSTAB use caller guesses, tolerances, and budgets.
Fresh matvecs verify b-A*x before each solution commit. This adds operator work
and residual replacement can affect finite-precision convergence, but avoids
calling a drifted recurrence success. Limits/breakdowns preserve the last
verified iterate. No convergence or SPD certificate is implied by stagnation.

## Consequences
Applications retain allocation and preconditioning policy. Views must remain
valid, so public calls revalidate structure; private solver matvecs reuse that
validation inside loops. Native dot products have explicit overflow/underflow
limits. A future callback operator/preconditioner or cheaper residual-refresh
policy should preserve the success contract and be driven by measurements.
This extends [0004-reusable-dense-factorizations](0004-reusable-dense-factorizations.md)
and is documented in [ALGORITHMS.md](../ALGORITHMS.md#sparse-linear-algebra).
