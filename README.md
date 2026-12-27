# Blaze

[Architecture decision index](docs/ADR-INDEX.md)

Numerical primitives, batched projections, complex numbers, fixed-size vectors,
and geometry, including rectangles and 2D affine transforms (every signed
primitive), in `blaze.h`. Colour, noise, statistics, Markov processes,
optimization and learning are optional extensions, each with its own header and target; see
[ALGORITHMS.md § Core and extensions](ALGORITHMS.md#core-and-extensions).

See [ALGORITHMS.md](ALGORITHMS.md) for implemented algorithm families,
use cases, numerical limits, validation references, and the computational roadmap.

## Dependencies and build

On Debian 12, install the build tools and OpenSSL 3 development files with
`sudo apt install build-essential cmake git libssl-dev`. Other Linux systems
need C and C++ compilers, Git, CMake 3.20+ and OpenSSL 3 development files.
Clone Nexus and Blaze side by side, then build Blaze and its extensions.

```sh
git clone --branch public https://github.com/LordMartron94/MergeSource-Nexus.git nexus
git clone --branch public https://github.com/LordMartron94/MergeSource-Blaze.git blaze
cmake -S blaze -B blaze/build -DCMAKE_BUILD_TYPE=Release
cmake --build blaze/build --parallel 2
ctest --test-dir blaze/build --output-on-failure --parallel 2
```

Blaze builds Nexus from the sibling `nexus` directory unless a parent already
provides `Nexus::Nexus`. Set `BLAZE_NEXUS_SOURCE_DIR` to use another location.
Nexus downloads pinned stb, xxHash, BLAKE3 and Argon2 sources at configure time.
See the Nexus README for offline source overrides. The default native backend
needs no OpenBLAS download or installation. Set `BUILD_TESTING=OFF` to omit
tests. Linux is the validated platform.

For an existing OpenBLAS source checkout, select the optional backend with:

```sh
cmake -S blaze -B blaze/build-openblas -DCMAKE_BUILD_TYPE=Release \
  -DBLAZE_BACKEND=openblas -DBLAZE_OPENBLAS_SOURCE_DIR=/path/to/OpenBLAS
cmake --build blaze/build-openblas --parallel 2
ctest --test-dir blaze/build-openblas --output-on-failure --parallel 2
```

An installed CBLAS/LAPACKE build can instead be selected with
`BLAZE_OPENBLAS_LIBRARIES` and `BLAZE_OPENBLAS_INCLUDE_DIRS`. See
[the backend decision in ADR 0016](docs/adr/0016-optional-openblas-backend.md) and
[third-party notices](THIRD_PARTY_NOTICES.md) for its constraints and licences.

The OpenBLAS source file is excluded from native builds. To edit that file
with clangd, configure the OpenBLAS build in `blaze/build-openblas` as above,
also passing `-DCMAKE_EXPORT_COMPILE_COMMANDS=ON`, and build it once so the
OpenBLAS headers exist. Blaze's `.clangd` selects that database only for
`src/b_backend_openblas.c`; other files retain their normal build commands.
This gives the editor the backend's real include paths and
`BLAZE_BACKEND_OPENBLAS=1` without changing the native build. If the editor
already has the file open, restart its clangd session after setup.

An embedding CMake project can add Nexus and Blaze with `add_subdirectory`,
then link `Blaze::Blaze` and whichever extension targets it uses, such as
`Blaze::Statistics` or `Blaze::Exact`. This is a source build; installed `find_package` packages are not
provided.

## Numerics

Absolute value, square root, rounding, sign copying, fused multiply-add,
minimum and maximum expand inline under GCC and Clang, in C89 mode too, and give
the C library's results; only signaling NaNs differ, which minimum and maximum
treat as quiet.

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

### Constants

Take mathematical constants from Blaze instead of writing literals. Each exists
as `BLAZE_NUMERICS_<name>_F32`, `_F64`, and without a suffix in `f_real`
precision: `PI`, `TAU`, `HALF_PI`, `QUARTER_PI`, `ONE_OVER_PI`, `E`, `LN_2`,
`LN_10`, `LOG2_E`, `LOG10_E`, `SQRT_2`, `SQRT_ONE_HALF`, `SQRT_3`,
`RADIANS_PER_DEGREE` and `DEGREES_PER_RADIAN`.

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

Two-, three-, and four-component vectors use `BVector2<suffix>`,
`BVector3<suffix>`, and `BVector4<suffix>`:

- `f`: Nexus's configurable `f_real`.
- `f32` / `f64`: `real32` / `real64`.
- `i8` / `i16` / `i32` / `i64`: `int8` / `int16` / `int32` / `int64`.
- `u8` / `u16` / `u32` / `u64`: `uint8` / `uint16` / `uint32` / `uint64`.

Each family provides `make`, `add`, `subtract`, `multiply`, `divide`,
`add_scalar`, `subtract_scalar`, `multiply_scalar`, `divide_scalar`,
`dot`, and `magnitude`, prefixed with `blaze_vector2<suffix>_`,
`blaze_vector3<suffix>_`, or `blaze_vector4<suffix>_`. Arithmetic returns a new value. Vector multiplication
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

Integer vectors also provide `add_checked`, for sums that the caller cannot
bound: `blaze_vector2i32_add_checked(a, b, &sum)` writes the sum and returns
`TRUE` when every component's fits, and otherwise returns `FALSE` and leaves
`sum` as it was. The scalar forms are `blaze_numerics_add_checkedi32` and its
siblings for every integer component type.

An unsigned value that moves by a signed amount, such as a position and a step,
uses `add_signed_checked`: `blaze_numerics_add_signed_checkedu32(position, step,
&moved)` takes a `uint32` and an `int32`, and returns `FALSE` when the result
would be below 0 or above the largest `uint32`. The vector forms take an offset
of the signed type of the same width, for example
`blaze_vector2u32_add_signed_checked(position, offset, &moved)` with a
`BVector2i32` offset.
The check covers the type's range only, not a bound of your own such as a grid's
width. The offset has the value's width, so range-check a wider step before
converting it.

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

All dimensions also provide `magnitude_squared`, `distance`, componentwise
`min`, `max`, `clamp`, and `lerp`. Integer interpolation returns a floating
`BVector<N>f64`, following scalar integer interpolation. Signed and floating
vectors provide `negate`; 2D/3D variants provide signed `cross`. Floating
variants provide `normalize` and `reflect` about a unit normal. Normalize
scales before computing the length, so large or subnormal finite inputs can
be normalized without first overflowing or underflowing their squared norm.
It returns `FALSE` for zero or non-finite inputs and preserves the output.

## Matrices and quaternions

`BMatrix2<suffix>`, `BMatrix3<suffix>`, and `BMatrix4<suffix>` cover every
vector scalar suffix. Their `elements[row][column]` arrays are contiguous
and row-major. Matrices act on column vectors: `multiply(a,b,out)` applies
`b` first, matching affine composition. Every operation uses borrowed
pointers; output may alias either operand. No heap storage is used.

Each `blaze_matrix<N><suffix>_` family supplies `zero_make`, `identity_make`,
`add`, `subtract`, `multiply_scalar`, `multiply`, `transpose`, `vector_apply`,
`trace_get`, and `determinant_get`. Fixed-size arithmetic is expanded in the
header; input matrices pass through pointers rather than large value copies.
The determinant is an algebraic expansion in component arithmetic. Signed
intermediates must be representable; unsigned arithmetic wraps. Floating
determinants can overflow or lose accuracy through cancellation.

Floating matrices also provide `solve` and `invert`. Partial pivoting and
bounded stack storage handle every right-hand side using one elimination,
including all columns of an inverse. Failure returns `FALSE`, preserving the
output, for a singular matrix, non-finite input, or arithmetic overflow.
There is no arbitrary epsilon cutoff that rejects every sufficiently small
matrix. A successful solve is not a condition-number guarantee; check the
residual and conditioning when the application needs that assurance. Prefer
`solve` to constructing an inverse merely to solve one system.
Each matrix family's implementations live in `src/b_matrix<N><suffix>.c`
(runtime-sized ones in `src/b_matrixnd<suffix>.c`); types and fixed-size
header operations retain their typed API names.

### Runtime-sized matrices

`BMatrixNd<suffix>` is a mutable view and `BMatrixNdConst<suffix>` a read-only
view, for every existing scalar suffix. Dimensions are positive runtime
row/column counts, so these cover rectangular M×K and K×N products as well as
arbitrary square sizes. A view borrows an actual scalar array; the caller
keeps that storage alive throughout every use.

`blaze_matrixnd<suffix>_view_make` and `const_view_make` take the array,
row/column counts, row stride in elements, and accessible capacity in elements.
They check dimensions, capacity and span arithmetic before committing the
descriptor. `read_view_get` projects a mutable view into a read-only one.
Rows can contain padding; operations preserve it. There is no implicit
allocation, resize, or storage ownership transfer.

The runtime families provide `fill`, `identity_set`, `add`, `subtract`,
`multiply_scalar`, `multiply`, `multiply_fused`, `transpose`, and `trace_get`. Multiplication
checks the M×K / K×N / M×N shapes and walks rows with a reused left coefficient.
Out-of-place transpose uses 32×32 tiles. Exact in-place square transpose is
supported. Elementwise output may exactly alias an input; partial overlaps
are rejected. Multiplication requires a separate output span. Overlap tests
conservatively include padding, and shape/overlap failures leave output alone.

Floating runtime families also provide `workspace_count_get`, `solve`,
`invert`, and `determinant_get`. Solve accepts multiple right-hand sides as
an N×R read view and an N×R output view. Partial pivoting works in packed
copies in caller-provided scratch; outputs can alias inputs and are committed
only on success. Scratch must be disjoint from every input/output span.
`workspace_count_get(N, R, &count)` reports required scalar elements:

- N² + N×R for solve.
- 2×N² for inverse, using R = N.
- N² for determinant, using R = 0.

No decomposition allocates or recurses. Determinants use a normalized
mantissa/exponent product so small and large pivots do not prematurely zero
or overflow an otherwise representable result. Singular determinants return
zero successfully; singular solves/inverses return `BMS_SINGULAR`. Other
statuses distinguish invalid descriptors, shape mismatch, insufficient
workspace, forbidden overlap, and non-finite input/arithmetic. Ordinary
floating elementwise/multiply operations retain the component's IEEE behavior;
the decomposition operations explicitly reject non-finite values.

```c
BMatrix3f64 transform;
BVector3f64 point;
BVector3f64 mapped;

blaze_matrix3f64_identity_make(&transform);
transform.elements[0][2] = 5.0;
point = blaze_vector3f64_make(2.0, 3.0, 1.0);
blaze_matrix3f64_vector_apply(&transform, &point, &mapped);
```

`BQuaternionf`, `BQuaternionf32`, and `BQuaternionf64` provide Hamilton
quaternions with imaginary `x/y/z` and real `w`. Their families provide
`make`, `identity_make`, `conjugate`, `dot`, `multiply`, `normalize`,
`axis_angle_make`, and `vector_apply`. Axis-angle input uses radians and a
nonzero axis, normalized internally. Applying a quaternion requires a unit
quaternion. Composition applies the right operand first.

New configurable-precision APIs dispatch in the header to fixed `f32` or
`f64` implementations. A client's `NEXUS_FLOAT_DOUBLE_PRECISION` setting
therefore need not match the shared library's default. Matrix and calculus
`f` types alias the corresponding fixed-width storage; existing vector types
retain their original definitions.

### Array kernels

`blaze_kernel_*` computes dot products, sums, scaled additions, matrix-vector and
matrix-matrix products on plain `real32` or `real64` arrays, with AVX2 chosen at
run time. Results are the same bits on every processor; the `_fused` variants are
faster and may differ in the last bits. Work runs on the calling thread unless a
Nexus thread pool is passed.

```c
real32 similarity = blaze_kernel_dotf32(first, second, count);

blaze_kernel_matrix_multiplyf32(left, left_stride, right, right_stride, out, out_stride, rows, inner, columns, NULL);
```

### Backends

The default build is Blaze's own code. `-DBLAZE_BACKEND=openblas` sends matrix
products, the LU and Cholesky factorizations, triangular solves and the
Householder spectral routines to OpenBLAS and LAPACK behind the same API.

| CMake setting | Meaning |
|---|---|
| `BLAZE_OPENBLAS_SOURCE_DIR` | OpenBLAS source to build and link statically; by default the `external/OpenBLAS` submodule |
| `BLAZE_OPENBLAS_OPTIONS` | Extra arguments for that build, such as `-DDYNAMIC_ARCH=1` |
| `BLAZE_OPENBLAS_LIBRARIES`, `BLAZE_OPENBLAS_INCLUDE_DIRS` | Link an installed CBLAS and LAPACKE instead |

See [Backends in ALGORITHMS.md](ALGORITHMS.md#backends) for what is delegated and
`THIRD_PARTY_NOTICES.md` for the licences.

## Polynomials and calculus

`blaze_numerics_midpoint`, `midpointf32`, and `midpointf64` average finite
endpoints without prematurely overflowing a sum or halving subnormal values.
The calculus routines use them for interval centers, and compute half-widths
from the endpoint difference whenever that difference is representable.

Polynomial coefficient arrays use ascending powers: `[1, 2, 3]` represents
`1 + 2*x + 3*x*x`. The `blaze_polynomial_` family provides `evaluate`,
`derivative_evaluate`, `derivative_get`, `antiderivative_get`, and
`integral_between`, with unsuffixed `f_real` and `f32`/`f64` suffixes.
Coefficient differentiation and antiderivatives are algebraic rules, subject
to floating rounding. They permit in-place transformation when the caller
provides enough space. A constant derivative still has one zero coefficient;
an antiderivative needs one extra slot. Horner evaluation costs O(count)
time and constant additional storage. Definite integration subtracts two
Horner antiderivatives; close bounds or cancellation may lose accuracy.

The `blaze_calculus_` family uses the same floating suffixes and owns its
algorithms. It uses existing scalar square-root/arithmetic primitives, but
does not call an external differentiation, integration, or root solver.

- `differentiate`: first or second central differences with Richardson
  extrapolation, roundoff estimates, and at most 12 refinement levels.
- `integrate`: adaptive embedded Gauss–Kronrod 7/15 quadrature on finite
  intervals. A caller-owned max-error heap chooses the next split in
  O(log workspace_count), without allocation or recursive stack growth.
  Reversed bounds negate the result; equal bounds need no evaluations.
- `root_find`: safeguarded secant iterations interleaved with bisection.
  A continuous function and an initial sign-changing bracket are required.

The callback returns the selected scalar and accepts a borrowed context.
Each call takes explicit absolute/relative tolerances and an evaluation
budget, and writes a `BCalculusResult<suffix>` containing the best completed
value, estimated absolute error, evaluation count, and refinement count.
`BMathStatus` distinguishes success, invalid arguments, non-finite values,
work limits, roundoff, and a missing root bracket. Failure does not masquerade
as convergence. The result is initialized even when no sample is possible.
Integration requires caller-owned `BCalculusInterval<suffix>` entries.

```c
static real64 square(real64 x, const void *context) {
  (void)context;

  return x * x;
}

/* In the caller: */
BCalculusIntervalf64 workspace[128];
BCalculusResultf64 integral;
BMathStatus status;

status = blaze_calculus_integratef64(square, NULL, 0.0, 1.0,
                                    1e-10, 1e-10, 10000U,
                                    &integral, workspace, 128U);
```

These are numerical estimates, not certified error bounds. Smoothness,
adequate sampling, conditioning, and floating precision constrain their
reliability. Undetected narrow peaks and discontinuities can fool adaptive
quadrature; split known difficult locations yourself. Extremely tight
tolerances can produce `BMS_ROUNDOFF` or `BMS_LIMIT`. Generic symbolic
expression manipulation belongs in a separate reasoning library. Infinite-interval
quadrature is not implemented; reusable runtime matrix factors are described in
[ALGORITHMS.md](ALGORITHMS.md#reusable-dense-factors).
Quadrature nodes lie inside the interval in exact arithmetic; floating
rounding can place a sample on an endpoint of a very small interval.

The methods are informed by [LAPACK's partial-pivoting LU](https://www.netlib.org/lapack/explore-html/db/d04/group__getrf.html),
[GSL's differentiation discussion](https://www.gnu.org/software/gsl/doc/html/diff.html),
and [adaptive Gauss–Kronrod integration](https://www.gnu.org/software/gsl/doc/html/integration.html).

### Independent mathematical checks

`blaze_math_f32_tests` and `blaze_math_f64_tests` cover every matrix scalar,
both configurable precisions, analytic calculus identities, singularities,
in-place operations, and work limits. Existing Blaze tests remain enabled.

`tests/math_reference.py` calls Blaze through a test-only shared bridge and
compares randomized matrices with NumPy/LAPACK, quaternion rotations with
SciPy, integration with SciPy/QUADPACK and mpmath, derivatives with 70-digit
mpmath, roots with SciPy Brent solving, and polynomials with NumPy. It also
checks non-finite values, zero vectors, extreme scales, budgets, and output
preservation. Reference packages are never linked into Blaze.
Runtime checks include padded rectangular matrices, tile boundaries,
in-place transposes, multiple-RHS solves, runtime inverses/determinants,
scaled determinant products, descriptor overflow, and transactional failures.

From the Blaze source directory after the build above, with NumPy, SciPy, and mpmath installed in the
chosen Python environment:

```sh
cmake --build build --parallel 2 --target blaze_math_reference_bridge
python3 tests/math_reference.py build/lib/libblaze_math_reference_bridge.so
```

`blaze_math_benchmark` compares the expanded 4×4 floating multiply with a
fixed-loop implementation, including the same checksum cost. Build it in
Release, run it outside correctness tests, and retain all rounds. It is a
focused kernel measurement, not a claim about whole-application performance.

## Colour

`BColor` is the single caller-owned color value. Construct it through
`blaze_color_from_srgb`, `from_linear_rgb`, `from_rgba8`, `from_hsl`,
`from_hsv`, `from_hwb`, `from_lab`, `from_lch`, `from_oklab` or `from_oklch`.
Every representation has a matching `blaze_color_to_*` converter. Lab/LCH
boundaries explicitly select `BCW_D50` or `BCW_D65`; hue angles are radians.

```c
BColor color;
real64 oklch[4];
uint32 packed;

blaze_color_from_hsl(BLAZE_NUMERICS_PI_F64, 0.7, 0.5, 0.8, &color);
blaze_color_to_oklch(&color, oklch); /* lightness, chroma, hue, alpha */
packed = blaze_color_to_rgba8(&color);
```

All component-array converters write three representation components and
alpha. `BColor` retains fixed `real64` precision, straight alpha and extended
sRGB without allocation. Copy values normally, and use the API to initialize
or change them. Out-of-gamut RGB survives floating conversion; `to_rgba8`
clips and rounds to packed `0xRRGGBBAA`. HSL/HSV/HWB output requires in-gamut
sRGB. Constructors assert invalid ranges; parsers must normalize user input.

Compositing, WCAG luminance/contrast, signed APCA 0.0.98G-4g contrast and
CIEDE2000 consume `BColor` directly. Metrics require opaque colors, and
luminance/contrast require in-gamut RGB. Composite transparency onto the
intended backdrop first. Source-over operates in encoded sRGB and supports
translucent backgrounds. The existing packed sRGB metrics remain available.
Raw Lab CIEDE2000 accepts three-component arrays under the same white.

This replaces `BColorSrgb`, `BColorLab`, `BColorOklab` and the pairwise
conversion entry points. See [0001-unified-color-value](docs/adr/0001-unified-color-value.md)
for the storage choice and migration rationale. Conversion mechanics follow
[CSS Color 4](https://www.w3.org/TR/css-color-4/#color-conversion-code).

`blaze_color_contrast_tool` checks colour pairs from a shell, one per line of
stdin: `foreground background[,background...] [large|ui] [label]`, colours as
`RRGGBB` or `RRGGBBAA`, the last background opaque. It reports WCAG 2.2 AA as
pass or fail with the APCA figure beside it, and exits 0, 1 on a failing pair or
2 on a malformed line.

`blaze_color_tests` retains all 34 [published CIEDE2000 reference pairs](https://hajim.rochester.edu/ece/sites/gsharma/ciede2000/dataNprograms/ciede2000testdata.txt)
and covers all representation round trips, alpha, byte packing, both whites,
out-of-gamut preservation, contrast and compositing. No allocations or I/O
occur in color operations.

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
a source into a layer.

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
See [benchmark instructions and measurements](benchmarks/README.md).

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
gradients, so consumers must rebuild.


## Markov trajectories

The probability module owns a sparse first-order Markov model. Create a model
with `blaze_markov_model_create()`, append states with
`blaze_markov_model_state_new`, and edit outgoing edges with
`blaze_markov_model_transition_set(model, from, to, weight)`.
Weights are relative `uint64` counts: 50, 30, and 20 imply probabilities 0.5,
0.3, and 0.2. Setting zero removes an edge; totals beyond `UINT64_MAX_VAL` fail
without changing the model. State and transition getters copy detached snapshots.

`blaze_markov_model_sample` accepts a caller-owned RNG, one initial
state ID, output storage and capacity, a requested count, and a completed-count
output. It generates that many successor IDs, excluding the initial ID. An empty
row acts as an absorbing state and repeats without consuming random bytes.
Check the returned `NexusError *`; on RNG exhaustion only the completed prefix is
valid, and the remaining output stays untouched. Zero samples allow NULL output
but still require a valid initial ID. Successful sampling allocates nothing.

Cumulative `real64` probabilities are cached when transitions change. Integer
counts remain exact, while their probabilities have the precision and resolution
of the `real64` RNG. Sampling generates one possible trajectory. Deterministic distribution analysis
and training use separate operations below.
The original history-buffer `predict` API and mutable descriptors are replaced.
See [0002-owned-weighted-markov-model](docs/adr/0002-owned-weighted-markov-model.md).


### Training and convergence

`blaze_markov_model_train` counts every adjacent observed pair,
adding to existing weights. `A,B,A,C,A,B` learns A->B twice and A->C, B->A,
and C->A once each. Invalid IDs reject the sequence before mutation; overflow
reports the number of pairs already learned. Separate calls are separate
sequences, so join overlapping boundary IDs explicitly when streaming data.

`blaze_probability_sample_count_estimate(0.01, 0.05, &count)` returns 18,445:
a sufficient fixed number of independent [0,1] observations for absolute
error 0.01 and failure probability at most 0.05 under Hoeffding's inequality.
This bounds one frequency/mean, not every state simultaneously. It is not a
bound for dependent Markov observations or optional stopping. The calculation
uses stable logarithms and rejects counts outside uint64 range.

`blaze_markov_model_distribution_predict` propagates a point
initial distribution through the sparse graph, without randomness. Output
and scratch each need one real64 per model state. The stationary solver
`blaze_markov_model_stationary_distribution_get` uses lazy power
iteration from a uniform distribution. Its tolerance controls the reported
TV(p,pP) residual. A small residual does not bound distance to equilibrium,
particularly for slowly mixing chains. Periodic chains can have a stationary
vector even when their trajectories do not converge; reducible chains can
have multiple stationary vectors.

`blaze_markov_model_mixing_time_get` instead returns a sufficient
worst-start mixing-time **upper bound**, not the exact minimum. It tests
0,1,2,4,... transitions and the supplied limit. At each checkpoint n it
propagates every starting state and computes
`1 - sum_j min_i P^n(i,j)`, the complement of the probability mass shared by
all rows. Every stationary vector is a convex combination of those rows;
therefore this bounds distance to stationarity for every starting state in
exact arithmetic. A floating-point rounding allowance is added, but the
result remains a numerical estimate rather than an interval-arithmetic proof.
The workspace is three real64 entries per state; no dense matrix is built.

Every iterative operation has an explicit limit. Limit failure preserves the
latest result/diagnostics and does not prove that the chain never converges.
The mixing calculation handles convergence to a unique absorbing class, and
cannot establish small bounds for periodic cycles or multiple absorbing
classes. For P=((0.7,0.3),(0.4,0.6)), the stationary vector is (4/7,3/7),
and the 0.01 worst-start mixing bound is established at four transitions.

Theory: [Duchi's Hoeffding notes](https://cs229.stanford.edu/extra-notes/hoeffding.pdf),
[Cornell Markov-chain notes](https://www.cs.cornell.edu/courses/cs4850/2022sp/lectures/handouts/markov.pdf),
and [Gaubert and Qu on contraction coefficients](https://www.cmap.polytechnique.fr/~gaubert/PAPERS/GaubertQuIEOTD14QuFinal.pdf).


### Fixed and variable-order sequences

`BMarkovSequenceModel` adds history and symbols around the probability engine.
Create it with a copied `BMarkovSequenceDescriptor`: choose `BMSK_FIXED` or
`BMSK_VARIABLE`, set `max_order`, and optionally set
`min_context_observations` for variable-order selection (zero means one).
Order N means N preceding symbols, rather than the N-gram convention of N-1.
Zero order models independent symbol frequencies.

Register symbol IDs with `blaze_markov_sequence_symbol_new`; keep the mapping
from IDs to words, actions, or other application values yourself. Feed independent
records to `blaze_markov_sequence_train`, then explicitly call
`blaze_markov_sequence_compile`. Training counts are hash-indexed, and only
observed context extensions plus registered one-symbol contexts are allocated.
Fixed models learn exact-order successors. Variable models learn every suffix
order and select the longest context with enough observed successors, falling
back to shorter suffixes and then the nonempty global frequency distribution.

`blaze_markov_sequence_next_distribution_get` returns probabilities indexed by
symbol ID and the selected suffix length. `blaze_markov_sequence_sample` accepts
a caller RNG and seed history and returns newly generated symbols. Successful
generation allocates nothing. Variable-order selection is compiled into context
transitions; retained history is preserved independently of the shorter context
chosen for its probabilities. No smoothing or interpolation is implied.

Fixed-order seeds require at least N symbols and an observed exact suffix.
A terminal context has no learned successor, so generation reports
`BLAZE_ERROR_SEQUENCE_CONTEXT_UNAVAILABLE` with the completed prefix. In the
mathematical engine that terminal context is absorbing, representing a stopped
process; its self-loops emit no further symbols. Variable models continue using
backoff. RNG failures also preserve the completed symbol prefix and untouched
suffix. Empty training is a no-op; invalid IDs reject training before mutation.
Each training call is an independent record, with no inferred boundary transition.

Use `blaze_markov_sequence_engine_get` to borrow the compiled `BMarkovModel` and
its state count, and `blaze_markov_sequence_context_state_get` to map a seed to
an initial engine state. Existing distribution, stationarity, and mixing APIs
then apply directly to this context graph. `blaze_markov_sequence_state_get`
translates engine-state metadata to retained/selected orders and last symbols;
aggregate probabilities over states with the same last symbol when needed.
The empty root has no symbol. Borrowed engines and compiled IDs expire on
training, vocabulary mutation, recompilation, or destruction; symbol IDs stay
stable. Sampling never silently recompiles.

Compilation can duplicate broad fallback rows and pays the existing row setter's
sum-of-squared-degrees construction cost. That cost is outside indexed training
and allocation-free generation. See
[0003-sparse-markov-context-automaton](docs/adr/0003-sparse-markov-context-automaton.md)
and [Hoffmeister and Zeugmann's variable-memory context model](https://www-alg.ist.hokudai.ac.jp/~thomas/publications/fow06hz.pdf).


Probability differential checks (NumPy is test-only):

```sh
python3 extensions/processes/tests/markov_reference.py build/lib/libblaze_processes.so
```

Run from the Blaze source directory with the chosen Python reference environment. The script
checks actual Blaze propagation, stationary candidates, and mixing bounds against
NumPy/LAPACK, including sparse and absorbing models.


Reusable dense factorizations are documented in
[ALGORITHMS.md](ALGORITHMS.md#reusable-dense-factors). The `blaze_matrixnd_*`
family adds packed LU, column-pivoted Householder QR, Cholesky, and reusable
triangular/factor solves for both floating precisions, with caller-owned storage.
Run `tests/factor_reference.py` against the built shared library for NumPy/SciPy
differential validation.

Real symmetric eigendecomposition, thin rectangular SVD, and cutoff-controlled
pseudoinverses are available through `blaze_matrixnd_*`. See the
[spectral algorithm guide](ALGORITHMS.md#spectral-decompositions) for choosing an
operation, workspace sizes, numerical limits, and reference validation.

Canonical CSR products and bounded CG/BiCGSTAB solves are available through
`blaze_sparse_csr_*`; see [sparse linear algebra](ALGORITHMS.md#sparse-linear-algebra)
for storage, use cases, convergence assumptions, and verified residuals.

Mergeable moments, empirical quantiles/modes, and covariance/correlation are
available under `blaze_statistics_*`; their conventions and numerical limits
are recorded in the [statistics guide](ALGORITHMS.md#descriptive-and-streaming-statistics).

Bounded regularized gamma/beta evaluations and stable log-domain arithmetic
are documented in the [special-function guide](ALGORITHMS.md#special-functions-and-log-domain-arithmetic).

## Scalar probability distributions

`blaze_probability_distribution_*` provides 13 continuous families with validated,
owned real64 parameters, density/log-density, complementary CDFs, quantiles, and
external-RNG sampling. Numerical and iteration failures are explicit; successful
evaluation and sampling allocate nothing. See
[the distribution guide](ALGORITHMS.md#continuous-scalar-probability-models) for
parameter conventions, use cases, complexity, references, and numerical limits.

The same scalar API also supplies Bernoulli, binomial, Poisson, geometric, and
negative-binomial count laws. Geometric/negative-binomial count failures from
zero; all scalar count outputs are exact integers through 2^53-1. Near unresolved
CDF jumps, quantile inversion reports ROUNDOFF. See
[discrete probability models](ALGORITHMS.md#discrete-scalar-probability-models)
for conventions, bounded samplers, and validation.

`blaze_probability_categorical_*` provides independent weighted choices from
copied uint64 weights, cached real64 probabilities, transactional setters, and
binary-search sampling with an external Nexus generator. See
[unsigned-weight categorical sampling](ALGORITHMS.md#unsigned-weight-categorical-sampling).

`blaze_probability_multivariate_normal_*` caches a copied mean and SPD Cholesky
factor for repeated joint likelihoods and correlated sampling. Parameter updates
use caller workspace and commit only after successful factorization. See
[cached multivariate normals](ALGORITHMS.md#cached-multivariate-normal-distributions)
for workspace sizes, ownership, estimation composition, and numerical limits.

## API reference

The [API reference](docs/api/README.md) is generated from the public headers. To read it in a browser, run
this from the Blaze directory and open the address it prints. It needs Python 3.9 or later and no packages.

```sh
python3 docs/api/serve.py
```
