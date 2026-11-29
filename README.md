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

SplitMix64 state is local to initialization and is not retained afterward.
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
points, and repeat every 256 units along each axis. Values are raw noise;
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
and each axis repeats every 256 units. Interpolated values remain within
the corner range, subject to floating-point roundoff. The value table is
randomized after shuffling, rather than derived from the hash's 256 levels.

Coordinates must be finite. Floating-point floor and modulo reduction
support negative values and magnitudes beyond the integer types' ranges,
without an out-of-range float-to-integer cast. Very large inputs can lose
fractional information before sampling; a requested periodic shift can
also round at such magnitudes. Repeated seeds reproduce tables within the
same floating-point environment. Initialized state supports concurrent
read-only sampling, with constant work, no allocation, and no I/O per sample.

Each initializer checks every shuffle and RNG result. Its local SplitMix64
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
tables, and first/second derivative continuity. These are authored cases;
they have not been run for this change.
