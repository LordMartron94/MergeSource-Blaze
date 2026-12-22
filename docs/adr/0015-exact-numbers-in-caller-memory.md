# Bound exact numbers with caller-owned limb storage

Arbitrary-size integers and fractions can grow during calculations.
The [Exact extension (ADR 0011)](0011-core-with-optional-domain-extensions.md) uses
caller-owned limb views with explicit capacity and a reusable workspace
sized for the largest operand to keep allocation out of arithmetic loops.
Results may alias inputs, and insufficient result capacity returns
`BMS_LIMIT` with the destination intact.

## Considered Options

Automatic growth would hide allocations. GMP brings its own allocator
and an LGPL dependency. The C loop with a compiler-provided 128-bit product
measured about 1.2 ns per limb against 2.8 for hand-written assembly on
an i7-12650H under Xen, so Blaze kept C.

## Consequences

Callers must bound result sizes. A shared workspace formula oversizes
cheap operations, and elementary algorithms lose ground to GMP on large
operands, particularly division and decimal formatting.
