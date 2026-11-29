# 0002. Adaptive Voronoi diagrams

## Status

Proposed — draft for Mr. Hoorn to finalize.

## Context and Problem Statement

Mr. Hoorn proposed using the adaptive subdivision in
[Alyce Osbourne's gist](https://gist.github.com/AlyceOsbourne/38d3a11cff5799438123764856b961b2/14d4c4e0d0e13b78dd7d6336a5fa45bb91f68ab0)
to accelerate Voronoi generation or introduce another variant. That code
rasterizes a finite explicit set of 2D sites. Blaze's existing sampler generates
an unbounded seeded 3D field with arbitrary metrics, ranks and callbacks.

## Decision Drivers

- Preserve existing seeded fields, identifiers and custom-metric proofs.
- Use coherent regions to avoid repeating nearest-site searches per pixel.
- Keep allocation, footprint and tie behavior explicit.
- Establish a real comparison with identical input/output semantics.

## Considered Options

1. Apply the corner-agreement shortcut to the existing procedural generator.
2. Add a separate adaptive 2D explicit-site Euclidean diagram utility.

## Decision Outcome

Choose option 2. Caller-supplied integer pixel sites produce packed uint32
input-site indices. Squared distances fit exact uint64 arithmetic under the
INT32_MAX dimension limit. Equal distances select the lowest input index.
Duplicates are supported; invalid sites are returned as errors rather than
silently discarded. Validation finishes before any output write.

The traversal fills a rectangle when its corner queries agree and subdivides
otherwise. Query results are cached in the output, whose temporary UINT32_MAX
sentinel is outside the set of valid input indices. Disjoint integer rectangles
cover every pixel, including odd sizes and thin strips. Iterative depth-first
traversal needs at most 1 + 3*31 = 94 rectangles, or 1504 bytes.

### Why the proof is restricted

For Euclidean sites a and b, squared-distance difference is affine in the
sample position. If a wins at every rectangle corner, the required strict or
nonstrict pairwise inequalities also hold throughout the rectangle. The
lowest-index tie rule uses the same inequalities at every sample.

That does not establish correctness for arbitrary metrics. In particular,
Chebyshev sites (3,3) and (4,3) give the former all four corners of [0,6]^2
when it wins ties, although the latter wins its own position. The gist's
metric switches therefore cannot be ported behind an unconditional corner
fill. Existing procedural feature IDs also are not collision-free identities.

### Pros and Cons of the Options

**Existing sampler shortcut:** could reuse the new grid interface, but its
custom metrics and feature ranks need additional proofs and the source's
64-bit feature identifier alone is not a safe geometric identity. Changing
traversal can also change documented tie choices.

**Separate diagram utility:** provides a rigorous proof, deterministic labels,
exact arithmetic and bounded scratch while preserving existing behavior.
It introduces another public API and accepts only explicit in-image integer
sites with Euclidean distance. It does not accelerate existing 3D sampling.

## Consequences

Coherent cells can avoid most exhaustive distance searches. Dense diagrams
retain O(pixels*sites) work and can gain little or lose to a simpler baseline.
The opt-in benchmark compares identical outputs and retains these limitations;
measurements and commands live in [benchmarks/README.md](../benchmarks/README.md).

## Related Decisions

[0001. Noise batch and grid sampling](./0001-noise-batch-and-grid-sampling.md)
provides the existing procedural grid boundary, which remains distinct from
this explicit-site rasterizer.
