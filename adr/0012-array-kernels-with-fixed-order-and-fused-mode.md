# 0012. Array kernels with a fixed order of operations and a separate fused mode

## Status
*Accepted*

## Context and Problem Statement
Blaze had no operations on plain arrays, and its matrix product was a scalar loop. Vector instructions make these
several times faster, but they add in a different order and can round once where the plain code rounds twice. A result
then depends on the processor that computed it.

## Decision Drivers
- The same inputs should give the same bits on every machine, for tests, replays and saved state.
- The library should also be able to run as fast as the processor allows.
- No branch on a mode inside an inner loop.

## Considered Options
- One order of operations stated in `blaze.h`, followed by every code path, with fused multiply-add as separate functions.
- The fastest code the processor offers, with no promise about bits.
- A reproducibility argument or build flag on one set of functions.

## Decision Outcome
The `kernel` functions state their order. A dot product or sum keeps one register's worth of blocks of partial sums
(32 lanes for f32, 16 for f64) and folds them the same way in portable and AVX2 code. A matrix product adds each
element's terms in the order of the inner index. Nothing is fused and contraction is off, so results are identical
across code paths.

Each operation that multiplies also has a `_fused` function. It uses FMA where the processor has it, is faster, and
may differ in the last bits. Separate functions keep the choice out of the loops.

The AVX2 code is compiled per function and chosen at run time by `nexus_platform_cpu_has`, so one binary runs on any
x86. Work stays on the calling thread unless the caller passes a Nexus thread pool; the pool splits rows, which does
not change any result.

### Pros and Cons of the Options
**Fixed order plus fused functions.** Callers get reproducible results by default and speed on request. The lane count
is now part of the contract, so wider vectors cannot change it, and there are twice as many entry points.

**Fastest code, no promise.** Least to specify and test. A result changes with the processor, and nobody can tell a
rounding difference from a defect.

**An argument or build flag.** Fewer names. An argument puts a branch in callers' inner loops; a build flag means two
libraries and no way to mix both needs in one program.

## Consequences
- Changing the lane order later changes computed bits, so it is a breaking change.
- On the test machine the unfused matrix product runs at about 60% of the fused one.
- `blaze_matrixndf32_multiply` and its f64 form now use the kernel; their results are unchanged on x86.
- Nexus gains `nexus_platform_cpu_has`, which adopting this revision also needs.

## Framework Hook
The processor is the system's environment: the order of operations is the system's own, and the instructions that
carry it out are chosen at the boundary, in the platform file.

## Related Decisions
Related to [0011-core-with-optional-domain-extensions](./0011-core-with-optional-domain-extensions.md): the kernels are
general mathematics and belong to the core.
