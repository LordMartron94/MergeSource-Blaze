# Use native Jacobi spectral kernels

Blaze extends [borrowed dense views (ADR 0004)](0004-reusable-dense-factorizations.md)
with cyclic Jacobi for symmetric eigenproblems and one-sided Jacobi for thin
SVD. These kernels avoid a mandatory LAPACK dependency and the conditioning
penalty of forming the Gram matrix. A tall workspace copy accommodates wide
inputs by transposition, and the pseudoinverse uses an explicit relative cutoff.

## Consequences

Native Jacobi costs more than mature blocked methods. Exhausting the sweep
budget returns `LIMIT` without committing output. Residuals are diagnostic,
and unscaled rotations can deflate subnormal columns or fail when a norm
or rotation exceeds the representable range. See [numerical limits](../../ALGORITHMS.md).
