# Borrow tensors and keep the differentiation tape in caller memory

Reverse differentiation retains intermediates until the backward pass.
The [Tensor extension (ADR 0011)](0011-core-with-optional-domain-extensions.md) borrows
strided views of up to six axes and stores nodes, values and gradients in
one reusable caller block to avoid per-node allocation or a compiler step.
Paired forward and additive gradient [kernels (ADR 0012)](0012-array-kernels-with-fixed-order-and-fused-mode.md)
also support hand-written passes without a tape.

## Consequences

Callers size the block and rewind to parameters between steps. The tape
remembers the first failure, including `BMS_WORKSPACE_TOO_SMALL`.
Recording again invalidates gradients. The tape supports first derivatives
and requires a new node kind for each additional operation.
