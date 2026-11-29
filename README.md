# Blaze

Numerical primitives, batched projections, complex numbers, fixed-size vectors,
and geometry in `blaze.h`.

## Numerics

`blaze_numerics_min`, `blaze_numerics_max`, and `blaze_numerics_clamp` operate
on `f_real`. Append `f32` / `f64`, `i8` / `i16` / `i32` / `i64`,
`u8` / `u16` / `u32` / `u64` / `u128`, or `ilarge` / `ularge` for the
corresponding Nexus numeric type. Aliases such as `byte` and `timestamp`
use their underlying integer family. Integer comparisons retain the full range
of their type, including both words of `uint128`.

Clamp takes `(value, minimum, maximum)` and includes both endpoints. Bounds
must be ordered; reversed or NaN bounds assert in developer mode, and the
precondition still applies in release builds. Floating clamp preserves a NaN
value and the sign of an in-range zero. Floating min/max retain the existing
`fmin` / `fmax` semantics: one NaN yields the numeric operand; two yield NaN.
The existing `blaze_numerics_fmin*` and `blaze_numerics_fmax*` wrappers remain
available.

`blaze_numerics_lerp(left, right, weight)` interpolates `f_real` values;
append `f32` or `f64` for a fixed floating precision. The same integer
suffixes listed above accept integer endpoints and return `real64`, with a
`real64` weight. Fractional results are preserved. Integer endpoints convert
to `real64` first; values beyond 53 significant binary digits may round,
including `uint128` values assembled from their two words.

Inputs must be finite. Weight zero and one reproduce their endpoints,
including signed zero. Weights in `[0, 1]` stay finite and within the endpoint
interval; other finite weights extrapolate and may overflow to infinity.
Weights are not clamped. `blaze_lerp_f32_tests`, `blaze_lerp_f64_tests`, and
`blaze_lerp_32bit_alias_tests` cover precision, bounds, monotonicity, integer
fractions, and alias behavior. The last target simulates 32-bit integer
aliases on the host; it is not a native 32-bit platform test.

`blaze_numerics_f32_tests` and `blaze_numerics_f64_tests` exercise every
numeric family with both `f_real` precision settings.

## Projection

`blaze_projection_extrapolate_<suffix>` projects a batch of numeric series.
Suffixes are `i8`, `i16`, `i32`, `i64`, `u8`, `u16`, `u32`, `u64`, `u128`,
`f32`, and `f64`. The unsuffixed `blaze_projection_extrapolate` selects the
calling translation unit's `f_real` precision. `ilarge` and `ularge` select
the corresponding native integer width. These aliases select fixed-width
functions, keeping their ABI independent of the caller's precision settings.

The leading `BProjectionVariant` argument selects the algorithm. Currently
`BPV_AVERAGE_CHANGE` is available: each row extrapolates the mean consecutive
change, `(last - first) / (size - 1)`. One observation gives a constant row.
Observations must be equally spaced; the caller chooses the interval.

`BProjectionSeries` supplies `history_start_offset` and `history_size` for each
series in a flat typed buffer. Histories may have different lengths, nonzero
offsets, and overlapping ranges. Output rows are packed independently of those
offsets. Batch and horizon counts use `uint32` for every numeric family.
All validation precedes output writes. Both descriptors and buffers remain
caller-owned; output must not overlap either input buffer.

```c
const real64 history[] = {-1.5, -1.0, -0.5, 3.0, 2.5};
const BProjectionSeries series[] = {{0, 3}, {3, 2}};
real64 projection[8];
NexusError *error;

error = blaze_projection_extrapolate_f64(BPV_AVERAGE_CHANGE, history, series,
                                         2, 4, projection);
```

After checking `error`, the two output rows are `{0, 0.5, 1, 1.5}` and
`{2, 1.5, 1, 0.5}`. Integer families instead round halfway cases away from
zero and saturate to their type's bounds. Quotient/remainder arithmetic retains
all integer bits, including `uint128`, without floating-point conversion.

Floating families retain fractional output and saturate overflow to finite
type bounds. They validate that the first and last observations are finite;
interior observations are not read by this endpoint-based variant. They use
`real64` arithmetic and fused multiply-add to avoid premature product overflow.

The implementation uses constant auxiliary space, no heap allocation, and one
variant dispatch per batch. `blaze_projection_tests` checks every fixed-width
family, wide integer boundaries, exact halfway rounding, fractional projections,
saturation, invalid inputs, and 65,536-series/horizon batches.
`blaze_projection_f64_tests` checks the double-precision `f_real` alias;
`blaze_projection_32bit_alias_tests` simulates 32-bit native integer aliases.
That simulation is not a native 32-bit platform test.

Faustus `adr/0001-blaze-owned-batched-projection` records the shared interface
and numeric-semantics decisions as a draft for Mr. Hoorn to finalize.

## Vectors

Two- and three-component vectors use `BVector2<suffix>` and `BVector3<suffix>`:

- `f`: Nexus's configurable `f_real`.
- `f32` / `f64`: `real32` / `real64`.
- `i32` / `i64`: `int32` / `int64`.
- `u32` / `u64`: `uint32` / `uint64`.

Each family provides `make`, `add`, `subtract`, `multiply`, `divide`,
`add_scalar`, `subtract_scalar`, `multiply_scalar`, `divide_scalar`,
`dot`, and `magnitude`, prefixed with `blaze_vector2<suffix>_` or
`blaze_vector3<suffix>_`. Arithmetic returns a new value. Vector multiplication
and division operate componentwise; scalar operations place the scalar on the
right and apply it to each component.

Dot products sum the component products and return the component type:
`blaze_vector2f_dot(a, b)` computes `a.x * b.x + a.y * b.y`; the 3D variant
also includes `a.z * b.z`.

```c
BVector3f velocity;
BVector3f displacement;

velocity = blaze_vector3f_make(3, 4, 0);
displacement = blaze_vector3f_multiply_scalar(velocity, 0.5);
```

Signed integer addition, subtraction, and multiplication require representable
results. Signed integer dot products require representable products and partial
sums. Unsigned operations wrap modulo the component width. Integer division
truncates toward zero. Zero divisors and signed minimum divided by `-1` are
caller errors checked by assertions in developer mode; the preconditions still
apply in release builds.

Magnitudes are Euclidean lengths computed using `hypot` to avoid unnecessary
intermediate overflow or underflow. Floating vectors return their component
type. Integer vectors return `real64`, converting components before arithmetic;
64-bit integer components may round during conversion.

Noesis's former `NWorldVector3f` is now `BVector3f`; its arithmetic functions
have moved from `noesis_world_vector3f_*` to `blaze_vector3f_*`. Noesis retains
its compass directions and uses `BVector3f64` for movement actions.

With CMake testing enabled, `blaze_vectors_f32_tests` and
`blaze_vectors_f64_tests` exercise both `f_real` precision settings.

## Geometry

`BGridPosition3` represents a position using `int64` unit-tile coordinates and
`real64` local offsets normalized to `[0, 1)`. `blaze_geometry_position3_move`
applies a displacement with checked carries while preserving local precision.

`blaze_geometry_box3_tiles_get` computes inclusive tile bounds for a half-open
box with positive integer dimensions. `blaze_geometry_interval_overlap` and
`blaze_geometry_box3_overlap` test actual overlap while allowing touching faces.
`blaze_geometry_tile3_next` traverses an inclusive tile range.

These operations are independent of world storage and simulation policy.
`blaze_geometry_tests` checks the geometry directly; Noesis also exercises it
through placement, occupancy, and movement resolution.

## Colour

`blaze_color_*` provides reusable sRGB compositing, WCAG luminance and contrast, signed APCA 0.0.98G-4g contrast, D65 CIELAB conversion
and CIEDE2000 differences. Inputs use packed `0xRRGGBBAA`; metrics require opaque colours, so composite alpha onto the intended
backdrop first. `BColorLab` and returned measurements use fixed `real64` precision independently of `f_real`.

There are no allocations, I/O or application dependencies in these operations. `blaze_color_tests` checks all 34 of the
[authors' CIEDE2000 vectors](https://hajim.rochester.edu/ece/sites/gsharma/ciede2000/dataNprograms/ciede2000testdata.txt), symmetry,
WCAG limits, APCA polarity, D65 conversion and compositing. See the public header for contracts and input ranges.

## Noise

`BNoiseGenerator` stores a shared 256-entry permutation, a `kind` tag, and
algorithm-specific data in `_noise_generator_data`. The Perlin initializer
sets `kind` to `BNGK_PERLIN` and fills the `_perlin_original` union member
with 256 normalized `BVector3f64` gradients. Both Perlin samplers require
that kind; callers can inspect the tag but must not modify it or private
storage. Simplex initialization selects `BNGK_SIMPLEX` and uses only the
permutation. Value initialization selects `BNGK_VALUE` and fills the
`_value` union member with 256 random `real64` scalars in `[-1, 1)`.
The union still reserves enough space for the 6 KiB Perlin gradient table;
the value table uses 2 KiB of that existing storage.

For Perlin, Simplex, and value noise, SplitMix64 state is local to
initialization. Voronoi creates local streams for the visited cells during
sampling. No algorithm retains a mutable RNG stream.
The generator needs no prior zero-initialization or destructor. Initialization
overwrites existing state; exclude readers while initializing or reinitializing.

```c
BNoiseGenerator generator;
real64 original;
real64 improved;
real64 simplex;
real64 value;

blaze_noise_perlin_initialize(&generator, 42U);
original = blaze_noise_perlin_generate(&generator, -0.25, 1.5, 2.75);
improved = blaze_noise_perlin_improved_generate(&generator, -0.25, 1.5, 2.75);

blaze_noise_simplex_initialize(&generator, 42U);
simplex = blaze_noise_simplex_generate(&generator, -0.25, 1.5, 2.75);

blaze_noise_value_initialize(&generator, 42U);
value = blaze_noise_value_generate(&generator, -0.25, 1.5, 2.75);
```

Original noise uses normalized random gradients and cubic fading, giving
continuous values and first derivatives. Improved noise uses fixed signed
edge directions and quintic fading, giving continuous second derivatives
as well. Both sample all eight corners, yield zero on integer lattice
points, and repeat every 256 units along each axis (see *Tiling and value
interpolation* below to shorten that period). Values are raw noise;
they are not remapped into `[0, 1]` or amplitude-normalized to `[-1, 1]`.
The improved sampler shares the state but does not read the 6 KiB gradient
table. See [Ken Perlin's improved-noise reference](https://cs.nyu.edu/~perlin/noise/).

Simplex noise skews the coordinates by `1/3`, unskews the lattice by `1/6`,
and ranks the offsets to select an enclosing tetrahedron. Its four corners
use 12 fixed signed edge gradients, radial attenuation raised to the fourth
power, and a final scale of 32. It uses Blaze's existing X-then-Y-then-Z
permutation hash, and reads no union data. The geometry follows
[Stefan Gustavson's Simplex Noise Demystified](https://github.com/stegu/perlin-noise/blob/master/simplexnoise.pdf)
and its [public-domain reference](https://github.com/SRombauts/SimplexNoise/blob/master/references/SimplexNoise.java).
Cartesian integer coordinates need not yield zero. The 256-unit period is
in the skewed lattice; 768 units along any Cartesian axis is a period.
Reducing over that Cartesian period before skewing prevents overflow even
for extreme finite inputs. Ordinary coordinates skip the modulo calls.

Value noise uses the same eight-corner hash and seven interpolations as
Perlin, replacing gradient projections with stored lattice scalars. Quintic
fading makes values and first and second derivatives continuous across cell
boundaries. Integer lattice coordinates return their hashed stored scalar,
and each axis repeats every 256 units by default. Interpolated values remain within
the corner range, subject to floating-point roundoff. The value table is
randomized after shuffling, rather than derived from the hash's 256 levels.

Perlin, Simplex, and value coordinates must be finite. Floor/modulo reduction
support negative values and magnitudes beyond the integer types' ranges,
without an out-of-range float-to-integer cast. Very large inputs can lose
fractional information before sampling; a requested periodic shift can
also round at such magnitudes. Repeated seeds reproduce tables within the
same floating-point environment. Initialized state supports concurrent
read-only sampling, with constant work, no allocation, and no I/O per sample.

The Perlin, Simplex, and value initializers check every shuffle and RNG result.
Their local SplitMix64
stream does not exhaust; an unexpected failure is an initialization
invariant violation and panics with the full causal chain in every build.
The initialized flag is set only after all entries are ready. Null storage,
uninitialized sampling, a generator kind that does not match the sampler, and
non-finite coordinates are programmer errors checked by developer-mode assertions.

`blaze_noise_tests` contains regression cases for complete permutations,
selection of the Perlin union member, normalized gradients, seeded replay,
eight-corner reference sums, integer lattice points, negative and extreme
finite inputs, 256-unit periodicity,
and finite-difference continuity of values/first derivatives and improved
second derivatives.
It also contains Simplex analytic fixtures covering all six tetrahedron
orderings, seeded replay, finite extreme inputs, and 768-unit Cartesian
periodicity. Value cases cover table ranges/replay, hashed lattice values,
an independent weighted-corner reference, 256-unit periodicity, constant
tables, and first/second derivative continuity.

### Voronoi and original Worley noise

`blaze_noise_voronoi_initialize` selects `BNGK_VORONOI`, with exactly one
feature point per integer cell. `blaze_noise_voronoi_original_initialize`
selects `BNGK_VORONOI_ORIGINAL`, with a Poisson-distributed count clamped to
1–9. Its positive finite mean parameter describes the distribution before
clamping. [Steven Worley's paper](https://raytracing-bg.net/sites/default/files/cell_tex/worley-illustrated.pdf)
reports a density of about 4 with that clamp; the example below uses the
sparser 3. Blaze implements the bounded count distribution with its own hash
and RNG, not an unbounded process permitting empty cells and not a
bit-for-bit reproduction of the historical implementation.

Sampling encodes signed 64-bit cell coordinates as three little-endian words,
hashes them with seeded XXH3-64, and seeds a local SplitMix64 stream. Offsets
lie in `[0, 1)^3`, and each feature draws its own identifier from the same
stream. Results depend on seed and position, independently of sampling order.
No permutation or feature table is stored.

`blaze_noise_voronoi_jitter_set` moves simple-variant features toward their
cell centers: each offset becomes `0.5 + jitter * (r - 0.5)`. Zero gives a
regular grid; one, the default, uses the whole cell. Identifiers do not
change. Jitter does not apply to the original variant, where it would stack a
cell's Poisson points on one position.

A search returns the `feature_count` nearest features, nearest first, up to
`BLAZE_NOISE_VORONOI_RANK_MAX` (8). Element `n - 1` is F_n; subtract F1 from
F2 for the cell-boundary pattern, which is not a geometric boundary distance.
`BNoiseVoronoiFeature` holds the distance, the identifier, and the
sample-to-feature displacement in cell units. Equal distances retain traversal
order. Asking for fewer features searches fewer cells.

```c
static NexusError *sample_cellular_noise(BNoiseVoronoiFeature out_features[2]) {
  BNoiseGenerator generator;
  NexusError *error;

  blaze_noise_voronoi_initialize(&generator, 42U);
  error = blaze_noise_voronoi_jitter_set(&generator, 0.8);
  if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
    return error;
  }

  return blaze_noise_voronoi_generate(&generator, -0.25, 1.5, 2.75,
                                      BNDM_EUCLIDEAN, 2.0, 2U, out_features);
}
```

`BNoiseDistanceMethod` selects `BNDM_EUCLIDEAN`, `BNDM_SQUARED_EUCLIDEAN`,
`BNDM_MANHATTAN`, `BNDM_CHEBYSHEV`, or `BNDM_MINKOWSKI`. The exponent is used
only for Minkowski, where it must be finite and at least 1. Euclidean ranking
uses squared values and takes square roots only for the returned features.
Scaled Minkowski powers avoid overflow for large exponents.

The search visits concentric integer-cell shells without revisiting cells,
pruning each cell by the box its features can occupy before generating them.
Six outside-half-space bounds prove when no unvisited cell can improve the
last requested rank. The built-in metrics use a radius-five cap: the
containing cell, its six face neighbors and any edge neighbor give eight
features within an L1 distance of 5, while cells outside radius five are at
least 5 away on one axis. All supported Lp norms are bounded above by L1;
squared Euclidean preserves its norm's ordering. The bounds normally stop the
search much sooner.

`blaze_noise_voronoi_generate_custom` takes a distance callback, a lower-bound
callback, shared borrowed context, and a maximum search radius. The bound is
in the same units as the distance and must hold for every signed displacement
whose absolute components exceed the given minima. For norms monotone in
absolute components, one function serves both roles:

```c
static real64 weighted_distance(real64 displacement_x, real64 displacement_y,
                                real64 displacement_z, void *user_data) {
  const real64 *weights = (const real64 *)user_data;

  return weights[0] * blaze_numerics_fabsf64(displacement_x) +
         weights[1] * blaze_numerics_fabsf64(displacement_y) +
         weights[2] * blaze_numerics_fabsf64(displacement_z);
}

static NexusError *sample_weighted_noise(const BNoiseGenerator *generator,
                                         BNoiseVoronoiFeature *out_nearest) {
  real64 weights[3] = {2.0, 3.0, 4.0};

  return blaze_noise_voronoi_generate_custom(generator, -0.25, 1.5, 2.75,
                                             weighted_distance, weighted_distance,
                                             weights, 8U, 1U, out_nearest);
}
```

Rotated or other metrics need a conservative bound valid across all sign
combinations. A zero bound is valid but may exhaust the requested radius,
which returns `GLOBAL_BLAZE_ERROR_NOISE_SEARCH_LIMIT` without a partial
result. Incorrect callback bounds cannot be detected generally.

Coordinates must be finite, have floors representable in `int64`, and leave
the requested radius as margin at both signed limits (five for the built-in
API). There is no periodic wrap. Output is unchanged on failure. Sampling
uses fixed stack storage without algorithm-owned allocations or I/O.

### Tiling and value interpolation

`blaze_noise_period_set(&generator, x, y, z)` makes either Perlin sampler or
value noise repeat after a whole number of lattice units per axis, each in
`[1, 256]`; initialization uses 256. Lattice indices are wrapped before
hashing, so the field tiles without a seam. Simplex and Voronoi have no
configurable period.

`blaze_noise_value_interpolation_set` selects `BNI_LINEAR` (derivatives jump
at cell faces), `BNI_CUBIC` (continuous first derivatives), or the default
`BNI_QUINTIC` (continuous second derivatives).

## Noise composition

The `*_generate` functions stay plain: one generator, one position. Frequency,
offsets, octaves and warping are layers around a `BNoiseSource`, which is a
required scalar sample function, a borrowed context, and optional batch/grid
kernels. A layer is a caller-owned struct that
holds its child source, so a composition is a chain of local or static structs
with no allocation. Build it from the inside out:

```c
static NexusError *sample_terrain(const BNoiseGenerator *perlin, real64 x,
                                  real64 y, real64 z, real64 *out_height) {
  BNoiseDomainWarp warp;
  BNoiseFbm fbm;

  blaze_noise_warp_initialize(&warp, blaze_noise_source_make_perlin_improved(perlin));
  warp.amplitude = 0.5;
  warp.frequency = 3.0;

  blaze_noise_fbm_initialize(&fbm, blaze_noise_warp_source_make(&warp));
  fbm.octaves = 5U;

  return blaze_noise_source_generate(blaze_noise_fbm_source_make(&fbm), x, y, z,
                                     out_height);
}
```

Build the chain once, then use `blaze_noise_source_generate_batch` for an
array of arbitrary `BVector3f64` positions or `blaze_noise_source_generate_grid`
for an image, terrain plane or voxel volume. Single-coordinate queries remain
available through `blaze_noise_source_generate`. Layer fields are read during
sampling, so editing one takes effect without rebuilding. Every layer and
borrowed generator must outlive the sources built on it; exclude mutation
during a sampling call.

| Source or layer | Make with | Result |
|---|---|---|
| Generators | `blaze_noise_source_make_perlin`, `_perlin_improved`, `_simplex`, `_value` | the matching `*_generate` value |
| Voronoi | `blaze_noise_voronoi_source_make` | F_n, F2 − F1, or a per-region value in `[0, 1)`; built-in or custom metric |
| `BNoiseTransform` | `blaze_noise_transform_source_make` | `amplitude * N(frequency * R p + spatial_offset) + bias` |
| `BNoiseFbm` | `blaze_noise_fbm_source_make` | `amplitude * sum r^i N(f L^i p)`, divided by `sum r^i` when `normalized` |
| `BNoiseTurbulence` | `blaze_noise_turbulence_source_make` | the same sum over `abs(N)` |
| `BNoiseRidged` | `blaze_noise_ridged_source_make` | Musgrave's ridged multifractal with `ridge_offset` and `gain` |
| `BNoiseDomainWarp` | `blaze_noise_warp_source_make` | `N(p + amplitude * W(frequency * p))` |

Each layer has a `blaze_noise_*_initialize` function that fills its defaults;
call it before changing fields. Transform and fBm start as identities,
turbulence as one octave of `abs(N)`, and warp with zero amplitude, with its
source supplying its own displacement.
Octaves are limited to `BLAZE_NOISE_OCTAVE_COUNT_MAX` (32). Ridged
`persistence` plays the role of `lacunarity^-H`.

A user function with the `BNoiseSampleFunction` signature composes like a
built-in one. Bind it with `blaze_noise_source_make(height_gradient, &slope)`;
this explicitly initializes both optional kernels to NULL:

```c
static NexusError *height_gradient(const void *context, real64 x, real64 y,
                                   real64 z, real64 *out_value) {
  const real64 *slope = (const real64 *)context;

  (void)x;
  (void)z;
  *out_value = *slope * y;

  return NEXUS_PROGRAM_ERROR_SUCCESS();
}
```

Sampling returns a `NexusError`; test success with
`error->code == GLOBAL_NEXUS_ERROR_SUCCESS`. Layers forward a child's failure,
so the outermost code of a failure is usually `GLOBAL_NEXUS_ERROR_FORWARD`
and the originating code (coordinate range, value range, invalid composition,
or a Voronoi search error) sits along `contained_error`. Non-finite
coordinates reaching a generator source are an error rather than the assertion
the plain samplers raise.

Each layer adds one indirect call, and octaves multiply the child's cost. A
domain warp takes three warp-source samples plus one source sample. The
default warp source is the source itself, so a self-warped fBm evaluates that
fBm four times; set `warp_source` to a cheaper field when that matters. An fBm
wrapped around a warp pays all four on every octave.

`blaze_noise_tests` checks the Voronoi search against an exhaustive reference
(both variants, every metric, ranks, jitter) and covers tiling, interpolation,
each layer against hand-computed values, and the typed failures.

### Batch and grid sampling

The bulk entry points take caller-owned packed `real64` output, its capacity
in elements, and a required `uint_large *out_completed`. Success completes the
entire request. Failure stops at the first failed sample: the completed prefix
is valid, and every unfinished element remains untouched. Buffer capacity and
grid metadata failures complete zero samples without writing values. Empty
requests succeed without invoking any callback and allow NULL array pointers.
No full-image temporary or heap workspace is allocated.

A grid stores an origin and three coordinate step vectors, allowing negative
steps, anisotropic grids, rotated planes and volumes. X varies fastest, then
Y, then Z. Use depth 1 for a texture, and height/depth 1 for a line. Any zero
dimension makes the request empty. Positions are derived from indices rather
than repeatedly adding steps, avoiding accumulated coordinate drift.

```c
static NexusError *generate_texture(const BNoiseGenerator *generator,
                                    real64 *pixels, uint_large capacity,
                                    uint_large *out_completed) {
  BNoiseGrid grid = {{-2.0, -2.0, 0.0},
                     {0.01, 0.0, 0.0},
                     {0.0, 0.01, 0.0},
                     {0.0, 0.0, 0.0},
                     512U, 512U, 1U};
  BNoiseSource source;

  source = blaze_noise_source_make_perlin_improved(generator);

  return blaze_noise_source_generate_grid(source, &grid, pixels, capacity,
                                           out_completed);
}
```

For scattered positions, call
`blaze_noise_source_generate_batch(source, coordinates, count, values, capacity, &completed)`.
A grid avoids allocating and populating `width*height*depth` coordinate vectors.
For a 1024 by 1024 texture, that avoids a 24 MiB `BVector3f64` input array.

Custom sources can install `sample_batch` and/or `sample_grid` after calling
`blaze_noise_source_make`. Bulk kernels must preserve scalar semantics, sample
order and the completed-prefix contract; the public wrapper checks capacity
before dispatching once to the kernel. Missing kernels fall back to scalar
sampling, including for all existing composition layers. Grid fallback uses
the scalar callback directly and does not materialize positions for the batch
callback. Built-in sources currently use these scalar fallbacks: this API
change provides no measured throughput claim, SIMD, lattice caching or
composition fusion.

`BNoiseSource` has grown, so rebuild consumers. Custom code that assigned only
`sample` and `context` into uninitialized storage must switch to
`blaze_noise_source_make`; all four fields must be initialized before copying
a source into a layer. See the proposed decision record
[0001. Noise batch and grid sampling](adr/0001-noise-batch-and-grid-sampling.md).

### Adaptive diagrams from explicit sites

`blaze_noise_voronoi_diagram_generate` rasterizes a finite set of integer
`BVector2i32` sites into caller-owned `uint32` site indices. The output is
row-major, with X varying fastest. Ties and duplicate positions select the
lowest input index. No site is silently discarded: a nonempty image requires
at least one site, all sites must lie inside it, and each dimension is at most
`INT32_MAX_VAL`. Invalid input leaves the entire output unchanged.

This is a separate 2D Euclidean diagram utility, inspired by the subdivision
idea in [Alyce Osbourne's gist](https://gist.github.com/AlyceOsbourne/38d3a11cff5799438123764856b961b2/14d4c4e0d0e13b78dd7d6336a5fa45bb91f68ab0).
It does not change the seeded, unbounded Voronoi/Worley fields. A rectangle
whose corner queries agree can be filled with that site; otherwise it is
subdivided. The output also caches queried corners, so no pixel searches the
site list twice. An iterative traversal uses a fixed 1504-byte stack, including
for one-row/one-column and odd-sized images. Squared distances use exact
64-bit integer arithmetic. No heap workspace or floating-point distance is
needed.

Corner agreement is a proof for Euclidean nearest-site labels because
pairwise squared-distance differences are affine. It is not a general proof
for the gist's other metrics. For example, Chebyshev sites `(3,3)` and `(4,3)`
can give the first site all four corners of `[0,6] x [0,6]`, while the second
site wins at `(4,3)`. This API therefore exposes Euclidean labels only.

The opt-in `blaze_voronoi_diagram_benchmark` target compares adaptive and
exhaustive rasterization of identical sites, including output equality checks.
See [benchmark instructions and measurements](benchmarks/README.md) and the
proposed decision [0002. Adaptive Voronoi diagrams](adr/0002-adaptive-voronoi-diagrams.md).

### Native 1D, 2D and runtime N-dimensional noise

Perlin, improved Perlin, value, Simplex and both Voronoi distributions now have
`*_generate_1d`, `*_generate_2d` and `*_generate_nd` entry points. These are native
dimensional fields; they do not set unused 3D coordinates to zero. The existing
`*_generate` functions and composition sources remain 3D. N-dimensional Perlin,
improved Perlin, value and Simplex at dimension 3 reproduce their existing 3D
functions exactly; Voronoi reproduces the existing features, metrics, traversal
ties and identifiers with an adequate search budget.

New dimensional functions return `NexusError *` and write outputs only on
success. The native 1D/2D functions supply fixed stack scratch. N-dimensional
functions take a borrowed coordinate array, its runtime dimension count, and a
caller-owned `BNoiseWorkspace`. There is no compile-time dimension ceiling.
Call `blaze_noise_workspace_requirements_get` once when configuring a workload;
it returns counts for the real64 and int64 scratch arrays and checks byte-size
overflow. Allocate or reserve those arrays outside the sampling loop, assign
all four workspace fields, and reuse them for every sample. One workspace
serves every algorithm: currently 12 reals and 3 integers per dimension,
including storage for the maximum eight Voronoi ranks. Concurrent samples need
distinct scratch arrays.

```c
static NexusError *sample_four_dimensions(const BNoiseGenerator *generator,
                                          const real64 coordinates[4],
                                          real64 *out_value) {
  real64 reals[48];
  int64 integers[12];
  BNoiseWorkspace workspace;

  workspace.real_values = reals;
  workspace.real_capacity = NEXUS_ARRAY_SIZE_ELEMENTS(reals);
  workspace.integer_values = integers;
  workspace.integer_capacity = NEXUS_ARRAY_SIZE_ELEMENTS(integers);

  return blaze_noise_perlin_improved_generate_nd(generator, coordinates, 4U,
                                                  &workspace, out_value);
}
```

Perlin/value preserve configured periods on the first three axes; later axes
repeat every 256 lattice units. Original Perlin uses normalized, deterministic
hypercube gradients outside 3D, with no retained dimension-sized gradient table;
improved Perlin uses signed components with one zero component, or a sign in
1D. These gradient distributions are not advertised as isotropic. Perlin/value
need O(N*2^N) work in general, so a large dimension count can be expensive even
when scratch fits. Axes whose interpolation weight is exactly zero or one
avoid redundant corners; 65-dimensional integer-lattice fixtures exercise
support beyond a machine-word corner mask.

Simplex uses O(N^2) work and N+1 corners. The general kernel uses conservative
squared support 0.5 and scale 32, with a separate 1D lattice kernel; the original
3D kernel keeps its existing support and scale. High-dimensional compact
support can leave zero-valued regions. No common amplitude normalization is
promised. Overflow while skewing extreme finite coordinates is a returned
coordinate-range error.

Voronoi/Worley `_nd` sampling takes an explicit `max_search_radius` because
cell-search cost grows exponentially with N. Exhausting it returns a search
error without an approximate result. Supply `feature_count` output
`BNoiseVoronoiFeatureNd` records plus a separate real64 displacement array,
rank-major with `feature_count*N` elements. Built-in metrics and custom distance
and conservative-bound callbacks support any runtime dimension. Native 1D/2D
functions use the existing feature type with unused displacement axes zero.

`BNoiseGenerator` retains one additional private seed word for dimensional
gradients; consumers must rebuild. See the proposed decision
[0003. Runtime-dimensional noise sampling](adr/0003-runtime-dimensional-noise-sampling.md).
