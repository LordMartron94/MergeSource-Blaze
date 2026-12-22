# Separate reproducible array kernels from fused arithmetic

Reordering reductions and fusing multiply-adds can change replay results
across processors. Blaze [core kernels (ADR 0011)](0011-core-with-optional-domain-extensions.md)
use the same unfused order in portable and AVX2 paths, with 32 lanes for
single precision, 16 for double and inner-index order for matrix products.
Separate `_fused` entry points let callers opt into different rounding
without branching in inner loops or building a second library.

## Consequences

Changing the reduction order breaks reproducibility. Runtime CPU dispatch
uses `nexus_platform_cpu_has`, and an optional caller pool partitions rows
without changing their arithmetic. The extra entry points and potential
throughput cost of unfused arithmetic buy a stable default.
