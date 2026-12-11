# 0004. Reusable dense factorizations

## Status
Proposed — implementation draft for Mr. Hoorn to finalize.

## Context and Problem Statement

Blaze has strided runtime matrix views and one-shot pivoted solves, but cannot
reuse factors across right-hand sides or provide a shared stable substrate for
Gaussian densities, least squares, PCA, regression, and mixture fitting.
Blaze owns computational operations; dataset/pipeline management and symbolic or
SMT reasoning remain outside the library.

## Decision Drivers

- Reuse the existing typed, borrowed matrix views and span validation.
- Avoid allocation within factorization/solve loops and reuse computed factors.
- Preserve floating precision families and explicit numerical failure states.
- Use Householder QR rather than squaring the condition number through A^T A.
- Give numerical algorithms budgets and honest failure/partial-result contracts.

## Considered Options

1. Repeated one-shot elimination and normal-equation least squares.
2. Owned opaque factor objects with implicit allocation and conversion.
3. In-place packed factors in caller matrix views, with explicit metadata.

## Decision Outcome

Add blaze_matrixnd_* factor APIs with f32/f64 implementations and configurable
precision dispatch. Packed LU stores unit-lower multipliers and upper factors
with pivot metadata. Column-pivoted QR stores Householder vectors and scalar
coefficients; it applies Q without materializing it. Cholesky produces a lower
factor for positive-definite input. Triangular solves are independently reusable.

Input layout, capacities, overlaps, and non-finite values are checked before
mutation. Factorization and in-place solve arithmetic can still fail after work
has begun; their partial buffers must then be discarded. This follows the
usual packed numerical contract rather than copying all factors solely to
promise transactional arithmetic failure. Least-squares operations that already
need scratch commit their separate output only after success.

### Pros and Cons of the Options

Normal equations are compact but square conditioning and prevent factor reuse.
Opaque factors simplify ownership for some clients but impose allocation and
conversion policy on foundational numerical callers. Packed views preserve
caller control and let higher-level owned models cache the same factors, at the
cost of explicit metadata and partial-failure discipline.

## Consequences

Factorization is unblocked initially; correctness and bounded storage precede
profile-driven blocked kernels. Pivoted QR recomputes trailing column norms to
avoid cancellation from repeated norm downdates. The existing byte-span checks
become shared internal matrix utilities instead of duplicate implementations.
Every batch updates ALGORITHMS.md and compares numerical invariants with mature
reference libraries, rather than requiring identical pivot/sign conventions.
