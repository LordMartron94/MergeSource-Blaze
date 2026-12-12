# 0015. Exact numbers live in caller memory

## Status
*Proposed*

## Context and Problem Statement
The roadmap adds integers of any size and fractions. Their length is not known in advance, while Blaze allocates
nothing behind the caller's back.

## Decision Outcome
A new extension, `extensions/exact/` (`Blaze::Exact`).

A number is a view of limbs the caller owns, with a capacity. A result that does not fit reports `BMS_LIMIT` and
leaves the output as it was. Scratch is one workspace whose size follows from the largest number involved
(`blaze_exact_workspace_count_get`), so it is sized once, not per operation. Outputs may be inputs.

The inner loops are plain C using the compiler's 128-bit product. A hand written `mulx`/`adcx`/`adox` row was built
and measured on the i7-12650H (under Xen) at about 2.8 ns per limb against 1.2 ns for the C loop, so no assembly is
kept.

Alternatives were numbers that grow by allocating (hides allocation in loops) and wrapping GMP (an LGPL dependency,
with its own allocator).

## Consequences
The caller must bound result sizes. One workspace formula is generous for cheap operations.

Against GMP on the same machine: multiplication 1.0 to 1.3 times its time up to 128 limbs and about 2.3 at 2048
(no Toom or FFT yet); division 1.7 to 2.2 up to 128 limbs and 7 at 2048 (no recursive division); greatest common
divisor 1.1 to 3.6; decimal formatting up to 10 at 2048 limbs (no divide and conquer).

## Related Decisions
Follows [0011](./0011-core-with-optional-domain-extensions.md).
