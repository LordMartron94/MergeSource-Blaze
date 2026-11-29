# 0001. Noise batch and grid sampling

## Status

Proposed — draft for Mr. Hoorn to finalize.

## Context and Problem Statement

Blaze exposes scalar noise generators and nestable caller-owned composition
layers. Texture and volume generation naturally request many samples at once.
A caller-side loop communicates neither regular-grid structure nor the
opportunity to dispatch an algorithm once for a whole request. Requiring an
arbitrary-coordinate array for a regular texture also wastes input storage.

## Decision Drivers

- Preserve single-position queries and scalar-only custom sources.
- Express scattered coordinates and regular grids without hidden allocation.
- Allow optimized kernels without changing composition's public boundary again.
- Preserve useful completed work on failure without a second output image.
- Keep output order, coordinate arithmetic and borrowed lifetimes explicit.

## Considered Options

1. Keep only scalar sampling and require callers to loop.
2. Replace scalar APIs with batch-oriented sampling by default.
3. Retain scalar sampling and add first-class batch/grid interfaces with
   optional kernels and scalar fallback.

## Decision Outcome

Choose option 3. `BNoiseSource` retains its mandatory scalar callback and
borrowed context, and adds nullable batch and grid callbacks. A constructor
explicitly initializes optional callbacks. Built-in binders use it as well.
Both bulk entry points validate output capacity before dispatch, report a
completed prefix, and leave the failed element and suffix untouched.

`BNoiseGrid` contains an origin, three step vectors and three dimensions.
X varies fastest. Positions use the specified origin-plus-X, plus-Y, plus-Z
arithmetic independently at each index. This supports rotated sampling planes
without a coordinate array or accumulated stepping drift. Empty grids invoke
no callbacks. Nonempty dimensions and output byte sizes are overflow-checked;
finite descriptor vectors can still produce a coordinate-range error partway
through a request.

Fallbacks evaluate complete scalar samples sequentially using constant stack
storage. They preserve existing layer behavior without intermediate images.
Grid fallback calls the scalar callback directly; a batch callback alone does
not accelerate a grid. Specialized callbacks own equivalent arithmetic,
output ordering, error behavior and suffix preservation.

### Pros and Cons of the Options

**Scalar only:** smallest source representation and no migration, but callers
must encode loops and grids themselves; there is no bulk dispatch boundary.

**Batch by default:** puts the loop inside algorithms, but complicates isolated
queries and custom callbacks. Requiring coordinate arrays is wasteful for
regular images; replacing scalar composition also encourages temporary images.

**Scalar plus optional bulk kernels:** retains scalar extensibility, provides
allocation-free grid requests, and admits later kernels under one contract.
It enlarges every source and source-containing layer, changes their ABI and
requires explicit initialization of the added function pointers. Scalar
fallback alone does not remove per-sample algorithm dispatch or validation.

## Consequences

Consumers must rebuild; manually constructed sources must initialize all four
fields, preferably through `blaze_noise_source_make`. Output buffers and the
completion counter must not alias inputs or source state. Whole-request
rollback is deliberately unavailable: it would require scratch storage or
redundant evaluation. A custom kernel's writes cannot be rolled back by the
wrapper, so preserving the suffix is part of the callback contract.

Built-in sources initially use scalar fallback. This does not establish a
performance improvement. Lattice/feature reuse, fused composition, bounded
batch workspace and SIMD require measurement and can be implemented behind
the optional callbacks without another public API change.
