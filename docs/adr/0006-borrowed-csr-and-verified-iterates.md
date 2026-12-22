# Borrow sparse storage and verify each solution iterate

Blaze extends [borrowed matrix storage (ADR 0004)](0004-reusable-dense-factorizations.md)
to canonical CSR so callers retain allocation control. A symbolic pass sizes
products and row-local accumulation touches only participating columns.
CG and BiCGSTAB recompute the true residual before committing each iterate
because roundoff can make the recursive residual falsely indicate convergence.

## Consequences

Sorted unique column indices require validation, and cancellation preserves
the symbolic pattern. Fresh matrix products add work and residual replacement
can change convergence, but a breakdown or exhausted budget leaves the last
verified iterate available. See [sparse linear algebra](../../ALGORITHMS.md#sparse-linear-algebra).
