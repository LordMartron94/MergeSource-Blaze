# 0016. An optional OpenBLAS backend behind the same API

## Status
*Accepted*

## Context and Problem Statement
Blaze's own dense routines trail OpenBLAS and LAPACK: about 1.7 times for LU and Cholesky at 500, and twice for the
symmetric eigensystem at 300. Closing that natively means blocked reductions and a packed, threaded matrix product.
Some users would rather link the mature library than wait.

## Decision Drivers
- One API, so that a caller does not change code to change speed.
- The default build stays free of dependencies.
- No allocation behind the caller's back, and no licence stronger than permissive.

## Considered Options
1. Native only.
2. OpenBLAS as a mandatory dependency.
3. A backend chosen when Blaze is built.
4. A backend chosen at run time.

## Decision Outcome
Option 3: `BLAZE_BACKEND=native|openblas`. A build option costs nothing at run time and keeps OpenBLAS out of every
build that does not ask for it. The source is the shallow submodule `external/OpenBLAS`, built apart and linked
statically with its symbols hidden, or an installed BLAS. It runs one thread. The backend calls the `_work` forms of
LAPACKE with the caller's workspace, so that nothing is allocated, and returns to the native code for what it cannot
take.

### Pros and Cons of the Options
1. *Native only:* one set of results and nothing to license; slower on large dense problems.
2. *Mandatory:* one code path; every consumer carries a large library.
3. *Build option:* no cost when unused; two configurations to test.
4. *Run time:* switchable without rebuilding; always links OpenBLAS and adds a test on every call.

## Consequences
Both configurations must pass the tests. Results differ in their last bits between them, and between OpenBLAS kernels
on different processors. QR stays native, because LAPACK would need a transposed copy the QR API gives no room for.
Threading OpenBLAS is open: a bridge to the Nexus thread pool, or a thread count in Blaze's API. OpenBLAS is BSD
3-Clause and its LAPACK modified BSD; their notices travel with such builds (`THIRD_PARTY_NOTICES.md`).

## Related Decisions
Extends [0004](./0004-reusable-dense-factorizations.md) and [0005](./0005-native-jacobi-spectral-kernels.md), which
left an external backend for after measurement.
