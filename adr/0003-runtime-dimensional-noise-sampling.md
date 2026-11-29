# 0003. Runtime-dimensional noise sampling

## Status

Proposed — draft for Mr. Hoorn to finalize.

## Context and Problem Statement

Mr. Hoorn requested native 1D, 2D and N-dimensional variants for supported
noise generators. Asked whether N should have a documented maximum, he chose
arbitrary runtime dimensions with caller-owned workspace. Existing fields and
composition APIs are 3D and must remain available.

## Decision Drivers

- Runtime dimensions without a compile-time coordinate-array ceiling.
- Allocation-free sampling and explicit, reusable scratch ownership.
- Preserve established 3D outputs and initialized generator state.
- Make exponential work, storage limits and numeric errors observable.

## Considered Options

1. A fixed maximum dimension with bounded embedded stack arrays.
2. Runtime dimensions with size-checked caller-owned scratch.

## Decision Outcome

Choose option 2, as requested. BNoiseWorkspace borrows distinct real64 and
int64 arrays, with explicit element capacities. A common requirements query
checks byte-size arithmetic and currently reserves 12 reals and 3 integers per
dimension for every family, including eight Voronoi ranks. Sharing one shape
simplifies reuse across algorithms at the cost of excess scratch for the
simpler kernels. Each concurrent call requires separate scratch.

Perlin, improved Perlin, value and Simplex provide native 1D/2D convenience
functions with fixed stack scratch and runtime-dimensional functions using the
workspace. New dimensional APIs return NexusError plus output. This keeps
numeric/workspace failures recoverable without introducing panic boundaries;
legacy 3D entry points retain their signatures.

### Gradient and compatibility boundary

The original seed is retained in one additional private generator word.
Non-3D Perlin gradients are normalized deterministic hypercube samples;
improved gradients use signed components with one zero component (signs in 1D).
This avoids retaining a 256-by-N gradient table. The distribution is not
claimed to be isotropic, and gradient regeneration adds work per corner.
At dimension 3, the existing lattice and Simplex kernels preserve established
outputs exactly. Periods beyond the first three axes default to 256.

The general Simplex kernel uses conservative compact support, N+1 vertices,
and offset ranking. Its high-dimensional support can leave zero-valued regions;
there is no universal amplitude normalization. Skew overflow returns an error.

### Search and enumeration boundary

An arbitrary-length coordinate odometer enumerates Perlin/value corners,
without a machine-word bitmask limit. Exact zero/one interpolation weights
prune fixed axes. General work remains exponential.

Voronoi/Worley use arbitrary-dimensional lexicographic shells, canonical
little-endian cell keys and the same seeded feature streams. Their 3D results
match existing features, ranks and ties. Runtime sampling takes an explicit
search-radius budget; conservative bounds prove results or return exhaustion.
Custom metric/bound callbacks receive borrowed dimensional arrays. Feature
metadata and rank-major displacement output are separate caller buffers;
neither is written before a complete result is proved.

### Pros and Cons of the Options

**Fixed maximum:** simpler signatures and bounded local arrays, but it rejects
otherwise feasible dimensions and turns an arbitrary implementation limit into
a public contract. Increasing it changes footprint throughout the codebase.

**Caller-owned runtime scratch:** keeps ownership and allocation outside the
sampling loop and admits every representable dimension. It adds setup/capacity
checks and cannot make exponential algorithms practical at arbitrary N.

## Consequences

Consumers must rebuild for the added seed word in BNoiseGenerator. Callers
must reserve arrays before sampling and keep inputs/output separate from
scratch. Native 1D/2D convenience calls avoid setup; repeated N-dimensional calls
can share prepared storage sequentially. Existing 3D composition layers remain
3D; the new dimensional sampler callback type supports algorithm selection
without inventing an implicit N-dimensional composition contract.

Tests compare 1D/2D wrappers with runtime sampling, independently enumerate
value corners and Voronoi cells through 4D, preserve the existing 3D results,
and exercise 65D cases without allocating during sampling. Expensive workloads
and high-dimensional Simplex sparsity remain caller-visible limits.

## Related Decisions

[0001. Noise batch and grid sampling](./0001-noise-batch-and-grid-sampling.md)
continues to govern existing 3D sources and composition.
