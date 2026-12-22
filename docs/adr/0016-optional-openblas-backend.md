# Select OpenBLAS at build time

Measurements showed the native [dense factors (ADR 0004)](0004-reusable-dense-factorizations.md)
and [spectral kernels (ADR 0005)](0005-native-jacobi-spectral-kernels.md) lagged
OpenBLAS on large inputs. Blaze keeps the native default and offers
`BLAZE_BACKEND=openblas` behind the same API so users can opt in without
imposing a dependency or runtime dispatch on every consumer. The backend
uses single-threaded execution and LAPACKE workspace calls with caller storage.

## Consequences

Both configurations need testing, and final bits can vary with backend
and processor. Unsupported operations fall back to native kernels, including
QR because its workspace cannot hold a transposed copy. OpenBLAS builds
must carry the [third-party notices](../../THIRD_PARTY_NOTICES.md).
