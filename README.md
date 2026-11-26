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
