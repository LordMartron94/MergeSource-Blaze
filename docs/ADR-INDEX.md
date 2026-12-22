# Blaze architecture decisions

## Library structure and backends

- [0011 — Keep general mathematics in the core and link domains separately](adr/0011-core-with-optional-domain-extensions.md)
- [0016 — Select OpenBLAS at build time](adr/0016-optional-openblas-backend.md)

## Arithmetic and numerical behavior

- [0012 — Separate reproducible array kernels from fused arithmetic](adr/0012-array-kernels-with-fixed-order-and-fused-mode.md)
- [0015 — Bound exact numbers with caller-owned limb storage](adr/0015-exact-numbers-in-caller-memory.md)
- [0017 — Let callers control gradual underflow](adr/0017-callers-own-the-floating-point-environment.md)

## Linear algebra

- [0004 — Reuse dense factors in caller storage](adr/0004-reusable-dense-factorizations.md)
- [0005 — Use native Jacobi spectral kernels](adr/0005-native-jacobi-spectral-kernels.md)
- [0006 — Borrow sparse storage and verify each solution iterate](adr/0006-borrowed-csr-and-verified-iterates.md)

## Statistics and probability

- [0007 — Accumulate centered moments in double precision](adr/0007-owned-moments-and-real64-statistics.md)
- [0008 — Cache scalar probability laws independently of randomness](adr/0008-owned-scalar-probability-models.md)
- [0009 — Cache Gaussian factors and stage updates in caller memory](adr/0009-cached-gaussians-with-caller-update-workspace.md)

## Markov models

- [0002 — Own Markov transitions and normalize on edit](adr/0002-owned-weighted-markov-model.md)
- [0003 — Compile observed Markov contexts into a sparse automaton](adr/0003-sparse-markov-context-automaton.md)

## Learning and optimization

- [0010 — Stage parameter updates and store Adam’s second moment as a root](adr/0010-caller-staged-updates-and-root-space-adam.md)
- [0013 — Put fitted models in the learning extension](adr/0013-learning-extension-for-fitted-models.md)
- [0014 — Borrow tensors and keep the differentiation tape in caller memory](adr/0014-tensors-and-a-tape-in-caller-memory.md)

## Color

- [0001 — Keep one floating-point color value](adr/0001-unified-color-value.md)
