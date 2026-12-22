# Reuse dense factors in caller storage

Repeated solves need reusable factors without allocating or converting
matrices on each call. Blaze packs pivoted LU, column-pivoted Householder
QR and lower Cholesky factors in borrowed matrix views with explicit
metadata. QR avoids squaring the condition number in least squares and
applies Q without materializing it.

## Consequences

Validation precedes mutation, but arithmetic failure can leave partial
in-place factors or solutions that callers must discard. This saves a
full backup copy. Least squares already needs scratch and commits its
separate output only on success. QR recomputes trailing column norms to
avoid cancellation. See [numerical methods](../../ALGORITHMS.md).
