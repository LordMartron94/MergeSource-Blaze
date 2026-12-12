# 0014. Tensors are borrowed views and the autodiff tape lives in caller memory

## Status
*Proposed*

## Context and Problem Statement
The roadmap adds N-dimensional arrays, neural network kernels and reverse mode differentiation. Blaze allocates
nothing behind the caller's back, while differentiation must keep every intermediate value until the backward run.

## Decision Outcome
A new extension, `extensions/tensor/` (`Blaze::Tensor`).

A tensor is a borrowed view: elements, a shape of at most six axes and a stride per axis. Every operation exists as a
plain forward function and a matching gradient function that adds into caller buffers, so hand written backward passes
need no tape.

The tape (`blaze_tape_*`) is a record of operations held entirely in one block of caller memory: nodes first, then
values, then the gradients of the latest backward run. A training step rewinds to the parameters and records again;
nothing is allocated or freed. The first failure is remembered, so a model is written without a check per step.

Alternatives were a graph that allocates per node (hides allocation in the hot loop) and source transformation
(needs a compiler step).

## Consequences
The caller sizes the block; too small reports `BMS_WORKSPACE_TOO_SMALL`. Gradients are invalidated by the next record.
No higher order derivatives, and no new operations from outside the library without extending the node kinds.

## Related Decisions
Follows [0011](./0011-core-with-optional-domain-extensions.md) and
[0012](./0012-array-kernels-with-fixed-order-and-fused-mode.md).
