/*
Summary: Blaze noise: deterministic scalar fields that can be sampled anywhere and composed.
Layer: extension of Blaze above Nexus and Blaze.
See: ../../ALGORITHMS.md, ../../adr/0011-core-with-optional-domain-extensions.md
*/
#pragma once

#include <nexus.h>
#include <blaze.h>

/* -------------------------------------------------------------------------- */
/* NOISE                                                                      */
/* -------------------------------------------------------------------------- */

/*
Summary: identifies the algorithm family stored in BNoiseGenerator.
Description: initialization selects the kind and any required union member.
Values:
  BNGK_PERLIN   original and improved Perlin sampling
  BNGK_SIMPLEX  Simplex sampling using only the shared permutation
  BNGK_VALUE    value sampling using a randomized scalar table
  BNGK_VORONOI  one feature point per integer cell
  BNGK_VORONOI_ORIGINAL  Poisson counts clamped to 1..9 per cell
  BNGK_COUNT    kind count sentinel; not an initialized generator kind
*/
typedef enum BNoiseGeneratorKind {
  BNGK_PERLIN,
  BNGK_SIMPLEX,
  BNGK_VALUE,
  BNGK_VORONOI,
  BNGK_VORONOI_ORIGINAL,

  BNGK_COUNT
} BNoiseGeneratorKind;

/*
Summary: selects how value noise blends the eight lattice values of a cell.
Values:
  BNI_LINEAR   weight t; continuous values, derivatives jump at cell faces
  BNI_CUBIC    weight t*t*(3-2t); continuous first derivatives
  BNI_QUINTIC  weight t*t*t*(t*(6t-15)+10); continuous second derivatives
  BNI_COUNT    sentinel; not an interpolation
*/
typedef enum BNoiseInterpolation {
  BNI_LINEAR,
  BNI_CUBIC,
  BNI_QUINTIC,

  BNI_COUNT
} BNoiseInterpolation;

/*
Summary: caller-owned tagged state for a noise generator.
Description:
  Initialize through the intended algorithm's API before sampling. The
  permutation table is shared state; algorithm-specific data occupies the
  member of _noise_generator_data selected by kind. Underscored fields are
  private working storage exposed only for inline or stack allocation.
  Perlin initialization selects BNGK_PERLIN and fills the _perlin_original
  union member with 256 normalized real64 gradients. Both Perlin samplers
  use that kind; improved sampling reads only the shared permutation.
  Simplex initialization selects BNGK_SIMPLEX and uses no union data.
  Value initialization selects BNGK_VALUE and fills the _value union member
  with 256 random real64 scalars in [-1, 1) and quintic interpolation.
  Both Voronoi variants use _voronoi seed state; the simple variant also
  stores its feature jitter, and the original variant eight cumulative count
  probabilities. Neither uses permutations.
  Perlin and value initialization set a repeat period of 256 on every axis;
  _period is meaningful for those two kinds only.
  The Perlin gradient table still occupies 6 KiB of the union's storage.
  The private _seed supplies dimension-dependent gradient streams without
  a retained 256-by-dimensions gradient table. Existing 3D sampling is unchanged.
Fields: kind  selected by initialization; callers may inspect but must not edit
Ownership: owns no heap resources and retains no borrowed pointers; no destroy
  operation is required. Caller keeps the storage alive while sampling.
Thread-safety: initialization, reinitialization and the *_set functions require
  exclusive access. A configured generator supports concurrent read-only
  sampling.
*/
typedef struct BNoiseGenerator {
  uint8  _permutation_table[256];
  uint64 _seed; /* Dimension-dependent gradient stream; initialized by every initializer. */

  BNoiseGeneratorKind kind;
  union {
    struct {
      BVector3f64 _gradient_table[256];
    } _perlin_original;
    struct {
      real64              _value_table[256];
      BNoiseInterpolation _interpolation;
    } _value;
    struct {
      uint64 _seed;
      real64 _jitter;
      real64 _count_cdf[8];
    } _voronoi;
  } _noise_generator_data;

  uint16  _period[3];
  boolean _initialized;
} BNoiseGenerator;

/*
Summary: initializes a BNoiseGenerator for both Perlin sampling algorithms.
Description:
  Sets kind to BNGK_PERLIN and activates _noise_generator_data._perlin_original.
  Builds and shuffles all 256 permutation entries using local SplitMix64
  state, discarded after initialization. Rejection sampling draws nonzero
  points within the unit ball and normalizes them into gradients.
  All table entries are assigned before the initialized flag is set.
  The same seed produces the same tables within the same floating-point
  environment; no system entropy is acquired.
Params: generator  borrowed output storage; need not be zero-initialized
Ownership: completed state remains inside generator; no resources to release.
Errors:
  NULL generator is a programmer error (asserts). SplitMix64 does not exhaust;
  any RNG/shuffle failure violates the initialization invariant and panics
  with its full error chain, including in release builds.
Thread-safety: caller excludes all other access during initialization.
Complexity: expected O(256) work; rejection has no fixed retry limit.
  No workspace allocation.
*/
extern void blaze_noise_perlin_initialize(BNoiseGenerator *generator, uint64 seed);

/*
Summary: samples original 3D Perlin noise using normalized stored gradients.
Description:
  Evaluates all eight lattice corners with cubic t*t*(3-2*t) fading and
  trilinear interpolation. Values and first derivatives are continuous
  across lattice boundaries; second derivatives can jump. Integer lattice
  coordinates sample to zero. The field repeats every 256 lattice units
  along each axis unless blaze_noise_period_set shortens an axis. Returns
  raw noise, without remapping into [0, 1] or normalizing amplitude to
  [-1, 1].
  Floors remain floating-point until offsets are computed, then reduce
  modulo the axis period before integer conversion. Negative and large finite
  inputs are supported. Input precision can erase fractional detail or make
  x+period round unexpectedly at large magnitudes; lost coordinate bits are
  not restored.
Params: generator  borrowed initialized BNGK_PERLIN state; never advanced
Returns: a finite deterministic real64 noise value for finite coordinates.
Ownership: generator remains caller-owned; nothing is retained.
Errors: NULL/uninitialized generator, a kind other than BNGK_PERLIN,
  or non-finite x, y, or z asserts.
Thread-safety: safe for concurrent sampling of an initialized generator;
  initialization or external mutation must not overlap sampling.
Complexity: O(1) time and storage; no allocation or I/O.
See: blaze_noise_perlin_initialize, blaze_noise_perlin_improved_generate
*/
extern real64 blaze_noise_perlin_generate(const BNoiseGenerator *generator, real64 x, real64 y, real64 z);

/*
Summary: samples improved 3D Perlin noise using fixed edge gradients.
Description:
  Uses the permutation to select signed edge directions, quintic
  t*t*t*(t*(6*t-15)+10) fading, and trilinear interpolation of all eight
  corners. Values and first and second derivatives are continuous across
  lattice boundaries. The random-gradient table is not read.
  Integer lattice points yield zero; each axis repeats every 256 units, or
  after the shorter period set by blaze_noise_period_set.
  Finite coordinate handling, precision limits, and raw amplitude semantics
  are the same as blaze_noise_perlin_generate. Cubing uses multiplication.
Params: generator  borrowed initialized BNGK_PERLIN state; never advanced
Returns: a finite deterministic real64 noise value for finite coordinates.
Ownership: generator remains caller-owned; nothing is retained.
Errors: NULL/uninitialized generator, a kind other than BNGK_PERLIN,
  or non-finite x, y, or z asserts.
Thread-safety: safe for concurrent sampling of an initialized generator;
  initialization or external mutation must not overlap sampling.
Complexity: O(1) time and storage; no allocation or I/O.
See: blaze_noise_perlin_initialize, blaze_noise_perlin_generate
*/
extern real64 blaze_noise_perlin_improved_generate(const BNoiseGenerator *generator, real64 x, real64 y, real64 z);

/*
Summary: initializes a BNoiseGenerator for 3D Simplex sampling.
Description:
  Selects BNGK_SIMPLEX and shuffles all 256 permutation entries with local
  SplitMix64 state. No union member is accessed; gradients are fixed in the
  sampler. The initialized flag is set only after the permutation is ready.
  Repeated seeds reproduce the same permutation; no system entropy is used.
Params: generator  borrowed output storage; need not be zero-initialized
Ownership: completed state remains inside generator; no resources to release.
Errors: NULL generator asserts. Any shuffle failure violates the internal
  non-exhausting SplitMix64 invariant and panics with its full error chain
  in every build.
Thread-safety: caller excludes all other access during initialization.
Complexity: O(256) work; no workspace allocation.
*/
extern void blaze_noise_simplex_initialize(BNoiseGenerator *generator, uint64 seed);

/*
Summary: samples 3D Simplex noise at four tetrahedron corners.
Description:
  Skews by 1/3, unskews by 1/6, and ranks origin offsets to select the
  tetrahedron. The shared x-then-y-then-z permutation hash selects one of
  12 signed edge gradients. Each contribution uses the fourth power of
  max(0, 0.6 - squared distance); the sum is scaled by 32, without clamping
  or remapping to [0, 1]. Ordinary Cartesian integer points need not be zero.
  The permutation period is 256 in skewed lattice coordinates. A Cartesian
  axis shift of 768 maps to lattice shifts (1024, 256, 256), up to axis
  order, so each input is reduced modulo 768 before skewing if necessary.
  This avoids overflow and out-of-range casts for all finite inputs.
  Floating-point roundoff remains; lost input precision is not restored.
Params: generator  borrowed initialized BNGK_SIMPLEX state; never advanced
Returns: a finite deterministic real64 noise value for finite coordinates.
Ownership: generator remains caller-owned; nothing is retained.
Errors: NULL/uninitialized generator, a kind other than BNGK_SIMPLEX,
  or non-finite x, y, or z asserts.
Thread-safety: safe for concurrent read-only sampling; initialization or
  external mutation must not overlap sampling.
Complexity: O(1) time and storage; no allocation or I/O.
See: blaze_noise_simplex_initialize
*/
extern real64 blaze_noise_simplex_generate(const BNoiseGenerator *generator, real64 x, real64 y, real64 z);

/*
Summary: initializes a BNoiseGenerator for 3D value noise.
Description:
  Selects BNGK_VALUE and activates _noise_generator_data._value. A local
  SplitMix64 stream shuffles all 256 permutation entries, then draws 256
  real64 lattice values in [-1, 1). No gradient vectors are generated.
  Interpolation starts as BNI_QUINTIC and every axis period as 256.
  All entries are assigned before the initialized flag is set. The same
  seed reproduces tables within the same floating-point environment;
  no system entropy is used.
Params: generator  borrowed output storage; need not be zero-initialized
Ownership: completed state remains inside generator; no resources to release.
Errors: NULL generator asserts. Unexpected shuffle/RNG failure violates the
  non-exhausting SplitMix64 invariant and panics with its full error chain
  in every build.
Thread-safety: caller excludes all other access during initialization.
Complexity: O(256) work; no workspace allocation.
*/
extern void blaze_noise_value_initialize(BNoiseGenerator *generator, uint64 seed);

/*
Summary: samples 3D value noise with the generator's interpolation weights.
Description:
  Hashes all eight Cartesian lattice corners with the same permutation
  scheme as Perlin, reads their stored scalars, and interpolates along X,
  Y, then Z. The default quintic weight t*t*t*(t*(6*t-15)+10) gives
  continuous values and first and second derivatives across cell boundaries;
  blaze_noise_value_interpolation_set selects cheaper, less smooth weights.
  Integer lattice points yield their hashed stored value. Each axis repeats
  every 256 units, or after the shorter period set by blaze_noise_period_set.
  Output stays within the stored corner range, subject to floating-point
  roundoff; it is not remapped into [0, 1]. Negative and large finite inputs
  use the same safe floor/modulo scheme and precision limits as
  blaze_noise_perlin_generate. No gradient union member is read.
Params: generator  borrowed initialized BNGK_VALUE state; never advanced
Returns: a finite deterministic real64 noise value for finite coordinates.
Ownership: generator remains caller-owned; nothing is retained.
Errors: NULL/uninitialized generator, a kind other than BNGK_VALUE,
  or non-finite x, y, or z asserts.
Thread-safety: safe for concurrent read-only sampling; initialization or
  external mutation must not overlap sampling.
Complexity: O(1) time and storage; no allocation or I/O.
See: blaze_noise_value_initialize
*/
extern real64 blaze_noise_value_generate(const BNoiseGenerator *generator, real64 x, real64 y, real64 z);

/*
Summary: selects a built-in distance for Voronoi sampling.
Values:
  BNDM_EUCLIDEAN          square root of the sum of squared displacements
  BNDM_SQUARED_EUCLIDEAN  sum of squared displacements; outputs stay squared
  BNDM_MANHATTAN          sum of absolute displacements
  BNDM_CHEBYSHEV          maximum absolute displacement
  BNDM_MINKOWSKI          Lp norm with a finite exponent p >= 1
  BNDM_COUNT              sentinel; not a distance method
*/
typedef enum BNoiseDistanceMethod {
  BNDM_EUCLIDEAN,
  BNDM_SQUARED_EUCLIDEAN,
  BNDM_MANHATTAN,
  BNDM_CHEBYSHEV,
  BNDM_MINKOWSKI,

  BNDM_COUNT
} BNoiseDistanceMethod;

/*
Summary: evaluates a custom distance from sample to feature point.
Description:
  Displacements are signed, in cell units. Return a deterministic finite,
  nonnegative distance, in the same units as the lower-bound callback.
Params: user_data  borrowed context; may be NULL; never retained
Returns: distance used directly for ordering and returned without rescaling.
Ownership: no ownership transfer; callback and context live through sampling.
Thread-safety: concurrent sampling requires a thread-safe callback/context.
*/
typedef real64 BNoiseDistanceFunction(real64 displacement_x, real64 displacement_y, real64 displacement_z, void *user_data);

/*
Summary: bounds a custom distance over an unbounded set of displacements.
Description:
  Inputs are finite, nonnegative minimum absolute displacements. Return a
  finite, nonnegative lower bound valid for EVERY signed displacement with
  abs(dx) >= minimum_x, abs(dy) >= minimum_y, abs(dz) >= minimum_z.
  This covers all sign combinations, not just the positive octant. For a
  norm monotone in absolute components, evaluating that norm on the three
  minima is a valid bound. Rotated/other metrics must provide their own
  conservative bound. Incorrect bounds can omit nearer points and cannot
  be detected generally. A bound of zero is valid but may prevent completion.
Params: user_data  the same borrowed context passed to the distance callback
Returns: a lower bound in the custom distance's units.
Ownership: nothing is retained or transferred.
Thread-safety: concurrent sampling requires a thread-safe callback/context.
*/
typedef real64 BNoiseDistanceLowerBoundFunction(real64 minimum_x, real64 minimum_y, real64 minimum_z, void *user_data);

/*
Summary: the largest number of nearest features one Voronoi search returns.
*/
#define BLAZE_NOISE_VORONOI_RANK_MAX 8U

/*
Summary: one feature point found by a Voronoi search.
Description:
  A search returns features ordered nearest first, so element n-1 is F_n and
  distances satisfy F1 <= F2 <= ... in the selected distance's units. F2-F1
  gives the cell-boundary pattern; it is not the geometric distance to a
  boundary. displacement points from the sample to the feature, in cell units.
  identifier is a pseudorandom 64-bit value drawn with the feature: constant
  across that feature's region, stable for a seed, and not collision-free.
  Equal distances rank in a fixed order: cell shells outward from the
  containing cell, cell offsets lexicographically (x, y, z) within a shell,
  then the feature's index within its cell.
Ownership: plain caller-owned values; no pointers or resources.
*/
typedef struct BNoiseVoronoiFeature {
  real64      distance;
  uint64      identifier;
  BVector3f64 displacement;
} BNoiseVoronoiFeature;

/*
Summary: the NOIS facility for noise input, callback, and search failures.
*/
#define BLAZE_ERROR_NOISE_FACILITY NEXUS_PROGRAM_ERROR_FACILITY_IDENTIFIER_CREATE((uint32)'N', (uint32)'O', (uint32)'I', (uint32)'S')

/*
Summary: categories of recoverable noise-generation failures.
*/
typedef enum BNoiseErrorCategory {
  BNEC_INPUT,
  BNEC_CALLBACK,
  BNEC_SEARCH,
  BNEC_VALUE,

  BNEC_COUNT
} BNoiseErrorCategory;

/*
Summary: typed input, callback, search, and composed-value errors for noise APIs.
*/
#define BLAZE_NOISE_ERROR_LIST(X, library, facility)                                                                                                 \
  X(BLAZE_ERROR_NOISE_INVALID_DISTANCE, (uint32)BNEC_INPUT, 1u, library, facility)                                                                   \
  X(BLAZE_ERROR_NOISE_INVALID_DENSITY, (uint32)BNEC_INPUT, 2u, library, facility)                                                                    \
  X(BLAZE_ERROR_NOISE_COORDINATE_RANGE, (uint32)BNEC_INPUT, 3u, library, facility)                                                                   \
  X(BLAZE_ERROR_NOISE_INVALID_SEARCH_LIMIT, (uint32)BNEC_INPUT, 4u, library, facility)                                                               \
  X(BLAZE_ERROR_NOISE_INVALID_DISTANCE_RESULT, (uint32)BNEC_CALLBACK, 5u, library, facility)                                                         \
  X(BLAZE_ERROR_NOISE_SEARCH_LIMIT, (uint32)BNEC_SEARCH, 6u, library, facility)                                                                      \
  X(BLAZE_ERROR_NOISE_INVALID_FEATURE_COUNT, (uint32)BNEC_INPUT, 7u, library, facility)                                                              \
  X(BLAZE_ERROR_NOISE_INVALID_JITTER, (uint32)BNEC_INPUT, 8u, library, facility)                                                                     \
  X(BLAZE_ERROR_NOISE_INVALID_INTERPOLATION, (uint32)BNEC_INPUT, 9u, library, facility)                                                              \
  X(BLAZE_ERROR_NOISE_INVALID_PERIOD, (uint32)BNEC_INPUT, 10u, library, facility)                                                                    \
  X(BLAZE_ERROR_NOISE_INVALID_COMPOSITION, (uint32)BNEC_INPUT, 11u, library, facility)                                                               \
  X(BLAZE_ERROR_NOISE_VALUE_RANGE, (uint32)BNEC_VALUE, 12u, library, facility)                                                                       \
  X(BLAZE_ERROR_NOISE_INVALID_GRID, (uint32)BNEC_INPUT, 13u, library, facility)                                                                      \
  X(BLAZE_ERROR_NOISE_OUTPUT_CAPACITY, (uint32)BNEC_INPUT, 14u, library, facility)                                                                   \
  X(BLAZE_ERROR_NOISE_INVALID_SITES, (uint32)BNEC_INPUT, 15u, library, facility)                                                                     \
  X(BLAZE_ERROR_NOISE_INVALID_DIMENSION, (uint32)BNEC_INPUT, 16u, library, facility)                                                                 \
  X(BLAZE_ERROR_NOISE_WORKSPACE_CAPACITY, (uint32)BNEC_INPUT, 17u, library, facility)

NEXUS_ERROR_FACILITY_DEFINE(BNoiseError, BLAZE_ERROR_LIBRARY_IDENTIFIER, BLAZE_ERROR_NOISE_FACILITY, BLAZE_NOISE_ERROR_LIST)

/*
Summary: rasterizes a 2D Euclidean Voronoi diagram from explicit pixel sites.
Description:
  Writes the nearest site's zero-based input index at y*width + x. Squared
  distances use exact 64-bit integer arithmetic. Equal distances choose the
  lowest input index, including duplicate sites. A rectangle whose corners
  choose the same site is filled without querying its interior: Euclidean
  nearest-site regions are convex. Other rectangles subdivide, including
  one-pixel-wide strips. Output doubles as a corner cache; no heap allocation
  or caller workspace is needed. The explicit-site field is distinct from
  the seeded, unbounded 3D noise generators.
  Nonempty dimensions are at most INT32_MAX_VAL; sites lie inside the image.
  A zero width or height succeeds without reading sites or writing output.
Params: sites  site_count borrowed integer pixel positions
  site_count  positive for a nonempty image; duplicates are permitted
  out_site_indices  output_capacity uint32 elements; NULL only if empty
  output_capacity  available elements, not bytes
Ownership: retains nothing. Output must not alias sites.
Errors:
  NULL nonempty arrays assert. Oversized dimensions, product or output byte
  size return GLOBAL_BLAZE_ERROR_NOISE_INVALID_GRID. Empty/oversized site
  arrays or out-of-image sites return GLOBAL_BLAZE_ERROR_NOISE_INVALID_SITES.
  Insufficient capacity returns GLOBAL_BLAZE_ERROR_NOISE_OUTPUT_CAPACITY.
  Output remains untouched on every failure.
Thread-safety: safe with immutable sites and caller-exclusive output.
Complexity: O(width*height*site_count) worst-case, with fewer site searches in
  coherent regions; O(width*height + site_count) best-case. Fixed 1504-byte
  rectangle stack; no allocation or I/O.
See: blaze_noise_voronoi_generate, adr/0002-adaptive-voronoi-diagrams
*/
NEXUS_NODISCARD extern NexusError *blaze_noise_voronoi_diagram_generate(const BVector2i32 *sites, uint32 site_count, uint32 width, uint32 height,
                                                                        uint32 *out_site_indices, uint_large output_capacity);

/*
Summary: initializes one-point-per-cell 3D Voronoi noise from a seed.
Description:
  Selects BNGK_VORONOI and stores the seed and a jitter of 1 in _voronoi.
  Each integer cell hashes its signed 64-bit coordinates, encoded as
  little-endian words, with seeded XXH3-64. That cell hash seeds local
  SplitMix64, which produces one feature offset in [0, 1)^3 followed by the
  feature identifier. blaze_noise_voronoi_jitter_set pulls offsets toward
  the cell center. No RNG, permutation, or feature table is retained.
  Reinitialization replaces the active algorithm.
Params: generator  borrowed output storage; need not be zero-initialized
Ownership: no heap resources; no destroy operation is needed.
Errors: NULL generator asserts.
Thread-safety: initialization requires exclusive access to generator.
Complexity: O(1); no allocation or I/O.
*/
extern void blaze_noise_voronoi_initialize(BNoiseGenerator *generator, uint64 seed);

/*
Summary: initializes Worley's original clamped-Poisson 3D Voronoi variant.
Description:
  Selects BNGK_VORONOI_ORIGINAL. Each cell derives its own SplitMix64 stream
  as in the simple variant. Its first draw selects a Poisson count clamped
  to 1..9; subsequent draws place that many independent offsets in [0, 1)^3,
  each followed by its identifier. Jitter does not apply: pulling Poisson
  points toward the center would stack them on one position.
  mean_feature_count is the Poisson mean BEFORE clamping, not the resulting
  mean density. Worley reports using about 4; 3 gives a sparser field. Eight
  cumulative probabilities are computed once; no sampling-time exp or count
  table allocation is needed. This follows the paper's practical clamped
  variant, not an unbounded Poisson process with empty cells, or its
  historical RNG.
Params: generator  borrowed output storage; unchanged on failure
Returns: Nexus success or a typed noise error; caller must inspect it.
Ownership: no heap resources; no destroy operation is needed.
Errors: NULL generator asserts. Nonpositive/non-finite mean returns
  GLOBAL_BLAZE_ERROR_NOISE_INVALID_DENSITY.
Thread-safety: initialization requires exclusive access to generator.
Complexity: O(1) time and storage; no workspace allocation or I/O.
*/
NEXUS_NODISCARD extern NexusError *blaze_noise_voronoi_original_initialize(BNoiseGenerator *generator, uint64 seed, real64 mean_feature_count);

/*
Summary: finds the nearest Voronoi features using an enum-selected distance.
Description:
  Writes F1..F_feature_count, nearest first, for either Voronoi variant.
  Searches outward from the containing cell, pruning cells by the box their
  feature can occupy (narrowed by jitter). Terminates only when every
  unvisited cell is too far to improve the last requested rank, so asking
  for fewer ranks searches fewer cells.
  Euclidean comparisons use squared distances and take square roots only for
  the returned features. Squared Euclidean returns squared units. Minkowski
  uses scaled powers to avoid overflow for large exponents, and skips them
  for cells and features that a cheaper norm already excludes.
  Both distributions place at least one point in every cell. For all listed
  metrics with p >= 1 and every rank up to BLAZE_NOISE_VORONOI_RANK_MAX, a
  radius-five cap suffices; search usually stops sooner.
  Coordinates must have signed-64-bit floors with five cells of margin on
  each side. Negative coordinates are supported; no periodic wrap is added.
  Input precision lost at large magnitudes cannot be recovered.
Params: generator  borrowed initialized Voronoi or original-Voronoi state
  minkowski_exponent  finite p >= 1 for BNDM_MINKOWSKI; otherwise ignored
  feature_count  ranks to find, in [1, BLAZE_NOISE_VORONOI_RANK_MAX]
  out_features  borrowed output of feature_count elements; must not alias
    generator; unchanged on failure
Ownership: nothing is retained; output contains only values.
Errors:
  NULL storage, uninitialized state, or another generator kind asserts.
  Invalid method/exponent returns GLOBAL_BLAZE_ERROR_NOISE_INVALID_DISTANCE.
  Every other failure comes from the underlying search and arrives wrapped in
  a forwarding marker, with its code along the contained_error chain: a
  feature_count outside its range is
  GLOBAL_BLAZE_ERROR_NOISE_INVALID_FEATURE_COUNT, non-finite or out-of-range
  coordinates are GLOBAL_BLAZE_ERROR_NOISE_COORDINATE_RANGE, and the rest
  follow blaze_noise_voronoi_generate_custom.
Thread-safety: concurrent read-only sampling is safe; no generator mutation.
Complexity: bounded O(1) work and storage; no workspace allocation or I/O.
  Cell points are drawn with Nexus's inline SplitMix64, so sampling cannot
  fail on random draws. Error calls inherit Nexus's lazy per-thread
  diagnostic setup.
See: blaze_noise_voronoi_initialize, blaze_noise_voronoi_original_initialize
*/
NEXUS_NODISCARD extern NexusError *blaze_noise_voronoi_generate(const BNoiseGenerator *generator, real64 x, real64 y, real64 z,
                                                                BNoiseDistanceMethod distance_method, real64 minkowski_exponent, uint32 feature_count,
                                                                BNoiseVoronoiFeature *out_features);

/*
Summary: finds the nearest Voronoi features using a custom distance and bound.
Description:
  Uses the same deterministic features and center-out search as the built-in
  API, with distances returned directly in the callbacks' units. Both
  callbacks are required and must be pure: which cells and features they are
  asked about, and in what order, is not part of this contract, so an invalid
  result is reported only for a displacement the search actually measures.
  Per-cell and outside-shell bounds prove the global F1..F_feature_count
  result; a fixed radius alone is not assumed sufficient for arbitrary
  metrics. No approximate or partial result is returned on exhaustion.
  lower_bound is also asked about whole rows and planes of cells, with a zero
  minimum on each axis left free, and a bound at or above the worst kept
  distance skips them all.
  max_search_radius is in [1, INT32_MAX_VAL-1], measured in integer cells.
  Floors must fit int64 and leave that many cells of margin at both limits.
  A valid but weak bound, including a constant zero, may exhaust the limit.
Params: generator  borrowed initialized Voronoi or original-Voronoi state
  distance  borrowed callback; signed sample-to-feature displacements
  lower_bound  borrowed callback satisfying BNoiseDistanceLowerBoundFunction
  user_data  borrowed context for both callbacks; may be NULL; not retained
  feature_count  ranks to find, in [1, BLAZE_NOISE_VORONOI_RANK_MAX]
  out_features  borrowed output of feature_count elements; must not alias
    generator or context; unchanged on failure
Ownership: callbacks/context need remain alive only during this call.
Errors:
  NULL required storage/callbacks, uninitialized state, or another kind asserts.
  Invalid radius returns GLOBAL_BLAZE_ERROR_NOISE_INVALID_SEARCH_LIMIT;
  a feature_count outside its range returns
  GLOBAL_BLAZE_ERROR_NOISE_INVALID_FEATURE_COUNT; non-finite or out-of-range
  coordinates return GLOBAL_BLAZE_ERROR_NOISE_COORDINATE_RANGE; negative or
  non-finite callback outputs return
  GLOBAL_BLAZE_ERROR_NOISE_INVALID_DISTANCE_RESULT; unproven results at the
  cap return GLOBAL_BLAZE_ERROR_NOISE_SEARCH_LIMIT.
Thread-safety: generator is read-only; callbacks/context govern concurrent use.
Complexity: O((2*max_search_radius+1)^3) cell visits, at most nine features per
  cell, O(1) storage. No workspace allocation or I/O; callbacks may add costs.
*/
NEXUS_NODISCARD extern NexusError *blaze_noise_voronoi_generate_custom(const BNoiseGenerator *generator, real64 x, real64 y, real64 z,
                                                                       BNoiseDistanceFunction           *distance,
                                                                       BNoiseDistanceLowerBoundFunction *lower_bound, void *user_data,
                                                                       uint32 max_search_radius, uint32 feature_count,
                                                                       BNoiseVoronoiFeature *out_features);

/*
Summary: sets how far simple Voronoi features may stray from their cell center.
Description:
  Each feature offset becomes 0.5 + jitter*(r - 0.5) for its random offset r.
  At 0 every feature sits at its cell center, giving a regular grid; at 1,
  the initialization default, features occupy the whole cell. Identifiers do
  not change. The search narrows its bounds to match, so smaller jitter
  prunes more cells.
Params: jitter  in [0, 1]
Errors:
  NULL, uninitialized, or non-BNGK_VORONOI state asserts. A jitter outside
  [0, 1] returns GLOBAL_BLAZE_ERROR_NOISE_INVALID_JITTER and leaves the
  generator unchanged.
Thread-safety: requires exclusive access to generator.
See: blaze_noise_voronoi_initialize
*/
NEXUS_NODISCARD extern NexusError *blaze_noise_voronoi_jitter_set(BNoiseGenerator *generator, real64 jitter);

/*
Summary: selects the interpolation weights of a value noise generator.
Description: initialization selects BNI_QUINTIC. Lattice values are unchanged.
Errors:
  NULL, uninitialized, or non-BNGK_VALUE state asserts. An unknown
  interpolation returns GLOBAL_BLAZE_ERROR_NOISE_INVALID_INTERPOLATION and
  leaves the generator unchanged.
Thread-safety: requires exclusive access to generator.
See: blaze_noise_value_initialize
*/
NEXUS_NODISCARD extern NexusError *blaze_noise_value_interpolation_set(BNoiseGenerator *generator, BNoiseInterpolation interpolation);

/*
Summary: makes Perlin or value noise tile after a whole number of lattice units.
Description:
  The field satisfies N(p + period) = N(p) along each axis, to floating-point
  roundoff, by wrapping lattice indices before hashing. Initialization uses
  256, the largest period the permutation table supports. Applies to both
  Perlin samplers of a BNGK_PERLIN generator and to value noise. Simplex and
  Voronoi generators have no configurable period.
  A period of 1 makes every lattice corner on that axis identical.
Params: period_x, period_y, period_z  each in [1, 256]
Errors:
  NULL, uninitialized, or any other generator kind asserts. A period outside
  [1, 256] returns GLOBAL_BLAZE_ERROR_NOISE_INVALID_PERIOD and leaves the
  generator unchanged.
Thread-safety: requires exclusive access to generator.
*/
NEXUS_NODISCARD extern NexusError *blaze_noise_period_set(BNoiseGenerator *generator, uint32 period_x, uint32 period_y, uint32 period_z);

/* -------------------------------------------------------------------------- */
/* DIMENSIONAL NOISE                                                          */
/* -------------------------------------------------------------------------- */

/*
Summary: caller-owned scratch arrays shared by all N-dimensional samplers.
Description:
  Query counts with blaze_noise_workspace_requirements_get. Capacities are
  element counts, not bytes; bind both arrays explicitly before use. Samplers
  overwrite scratch without relying on initial contents. There is no fixed
  dimension cap: requests fail only when dimension/storage arithmetic cannot
  be represented. Time complexity can still make large dimensions impractical.
Ownership: borrows both arrays for each call; no allocation or retention.
Thread-safety: each concurrent sample needs exclusive workspace arrays.
*/
typedef struct BNoiseWorkspace {
  real64    *real_values;
  uint_large real_capacity;
  int64     *integer_values;
  uint_large integer_capacity;
} BNoiseWorkspace;

/*
Summary: computes scratch element counts for every N-dimensional noise family.
Params: out_real_count, out_integer_count  required distinct outputs; zero on failure
Ownership: no retention or transfer.
Errors: NULL or identical outputs assert. Zero dimensions or unrepresentable
  scratch byte sizes return GLOBAL_BLAZE_ERROR_NOISE_INVALID_DIMENSION.
Complexity: O(1); currently 12*dimensions reals and 3*dimensions integers.
*/
NEXUS_NODISCARD extern NexusError *blaze_noise_workspace_requirements_get(uint_large dimensions, uint_large *out_real_count,
                                                                          uint_large *out_integer_count);

/*
Summary: the sampling contract shared by dimensional lattice and Simplex APIs.
Description:
  Generate true dimensional fields, rather than 3D slices. At dimension 3,
  lattice and Simplex samplers reproduce the existing scalar API exactly.
  New dimensional entry points return NexusError plus an output value.
  All coordinates must be finite. Perlin/value periods use the generator's
  first three axis periods; subsequent axes repeat every 256 lattice units.
  Original Perlin uses seed/hash-derived normalized hypercube gradients;
  improved Perlin uses signed gradients with one zero component (signs only
  in 1D). Neither gradient family claims isotropy in arbitrary dimensions.
  Simplex ranks offsets in a regular N-simplex and visits dimensions+1
  corners, with radial support squared 0.5 and scale 32 outside 1D/3D.
  In 1D it uses the ordinary integer lattice, support squared 1 and scale 2.
  The existing 3D Simplex kernel retains support squared 0.6. High-dimensional
  Simplex support can leave zero-valued regions; values are not normalized.
Params: generator  borrowed state initialized for the selected algorithm
  coordinates  dimensions borrowed real64 coordinates
  workspace  exclusive scratch meeting blaze_noise_workspace_requirements_get
  out_value  required output; unchanged on failure; must not alias any input
Ownership: nothing is retained; scratch must not alias inputs or output.
Errors:
  NULL pointers/arrays, uninitialized or wrong-kind state assert. Invalid
  dimensions return GLOBAL_BLAZE_ERROR_NOISE_INVALID_DIMENSION, insufficient
  scratch returns GLOBAL_BLAZE_ERROR_NOISE_WORKSPACE_CAPACITY, and non-finite
  coordinates or unrepresentable Simplex skew return
  GLOBAL_BLAZE_ERROR_NOISE_COORDINATE_RANGE.
Thread-safety: generator is read-only; workspace/output must be exclusive.
Complexity: lattice O(dimensions*2^dimensions), Simplex O(dimensions^2);
  O(dimensions) scratch, no algorithm-owned allocation or I/O. Gradients are
  drawn with Nexus's inline SplitMix64, so sampling cannot fail on random
  draws; error calls inherit lazy diagnostic setup. The callback type is also
  usable to select a dimensional sampler without per-coordinate dispatch.
*/
typedef NexusError *BNoiseSampleNdFunction(const BNoiseGenerator *generator, const real64 *coordinates, uint_large dimensions,
                                           BNoiseWorkspace *workspace, real64 *out_value);

/*
Summary: samples perlin noise in runtime-selected dimensions.
Description: follows BNoiseSampleNdFunction, including its errors and ownership.
*/
NEXUS_NODISCARD extern NexusError *blaze_noise_perlin_generate_nd(const BNoiseGenerator *generator, const real64 *coordinates, uint_large dimensions,
                                                                  BNoiseWorkspace *workspace, real64 *out_value);

/*
Summary: samples native 1D perlin noise using fixed stack scratch.
Description: follows blaze_noise_perlin_generate_nd at dimension 1;
  the same pointer/state assertions and coordinate errors apply.
Params: out_value  borrowed output; unchanged on failure
Ownership: borrows generator/output; retains nothing.
*/
NEXUS_NODISCARD extern NexusError *blaze_noise_perlin_generate_1d(const BNoiseGenerator *generator, real64 x, real64 *out_value);

/*
Summary: samples native 2D perlin noise using fixed stack scratch.
Description: follows blaze_noise_perlin_generate_nd at dimension 2;
  the same pointer/state assertions and coordinate errors apply.
Params: out_value  borrowed output; unchanged on failure
Ownership: borrows generator/output; retains nothing.
*/
NEXUS_NODISCARD extern NexusError *blaze_noise_perlin_generate_2d(const BNoiseGenerator *generator, real64 x, real64 y, real64 *out_value);

/*
Summary: samples perlin improved noise in runtime-selected dimensions.
Description: follows BNoiseSampleNdFunction, including its errors and ownership.
*/
NEXUS_NODISCARD extern NexusError *blaze_noise_perlin_improved_generate_nd(const BNoiseGenerator *generator, const real64 *coordinates,
                                                                           uint_large dimensions, BNoiseWorkspace *workspace, real64 *out_value);

/*
Summary: samples native 1D perlin improved noise using fixed stack scratch.
Description: follows blaze_noise_perlin_improved_generate_nd at dimension 1;
  the same pointer/state assertions and coordinate errors apply.
Params: out_value  borrowed output; unchanged on failure
Ownership: borrows generator/output; retains nothing.
*/
NEXUS_NODISCARD extern NexusError *blaze_noise_perlin_improved_generate_1d(const BNoiseGenerator *generator, real64 x, real64 *out_value);

/*
Summary: samples native 2D perlin improved noise using fixed stack scratch.
Description: follows blaze_noise_perlin_improved_generate_nd at dimension 2;
  the same pointer/state assertions and coordinate errors apply.
Params: out_value  borrowed output; unchanged on failure
Ownership: borrows generator/output; retains nothing.
*/
NEXUS_NODISCARD extern NexusError *blaze_noise_perlin_improved_generate_2d(const BNoiseGenerator *generator, real64 x, real64 y, real64 *out_value);

/*
Summary: samples simplex noise in runtime-selected dimensions.
Description: follows BNoiseSampleNdFunction, including its errors and ownership.
*/
NEXUS_NODISCARD extern NexusError *blaze_noise_simplex_generate_nd(const BNoiseGenerator *generator, const real64 *coordinates, uint_large dimensions,
                                                                   BNoiseWorkspace *workspace, real64 *out_value);

/*
Summary: samples native 1D simplex noise using fixed stack scratch.
Description: follows blaze_noise_simplex_generate_nd at dimension 1;
  the same pointer/state assertions and coordinate errors apply.
Params: out_value  borrowed output; unchanged on failure
Ownership: borrows generator/output; retains nothing.
*/
NEXUS_NODISCARD extern NexusError *blaze_noise_simplex_generate_1d(const BNoiseGenerator *generator, real64 x, real64 *out_value);

/*
Summary: samples native 2D simplex noise using fixed stack scratch.
Description: follows blaze_noise_simplex_generate_nd at dimension 2;
  the same pointer/state assertions and coordinate errors apply.
Params: out_value  borrowed output; unchanged on failure
Ownership: borrows generator/output; retains nothing.
*/
NEXUS_NODISCARD extern NexusError *blaze_noise_simplex_generate_2d(const BNoiseGenerator *generator, real64 x, real64 y, real64 *out_value);

/*
Summary: samples value noise in runtime-selected dimensions.
Description: follows BNoiseSampleNdFunction, including its errors and ownership.
*/
NEXUS_NODISCARD extern NexusError *blaze_noise_value_generate_nd(const BNoiseGenerator *generator, const real64 *coordinates, uint_large dimensions,
                                                                 BNoiseWorkspace *workspace, real64 *out_value);

/*
Summary: samples native 1D value noise using fixed stack scratch.
Description: follows blaze_noise_value_generate_nd at dimension 1;
  the same pointer/state assertions and coordinate errors apply.
Params: out_value  borrowed output; unchanged on failure
Ownership: borrows generator/output; retains nothing.
*/
NEXUS_NODISCARD extern NexusError *blaze_noise_value_generate_1d(const BNoiseGenerator *generator, real64 x, real64 *out_value);

/*
Summary: samples native 2D value noise using fixed stack scratch.
Description: follows blaze_noise_value_generate_nd at dimension 2;
  the same pointer/state assertions and coordinate errors apply.
Params: out_value  borrowed output; unchanged on failure
Ownership: borrows generator/output; retains nothing.
*/
NEXUS_NODISCARD extern NexusError *blaze_noise_value_generate_2d(const BNoiseGenerator *generator, real64 x, real64 y, real64 *out_value);

/*
Summary: an N-dimensional Voronoi feature; displacement storage is separate.
Description: ordering and identifiers follow BNoiseVoronoiFeature.
Ownership: plain caller-owned values; no retained pointers.
*/
typedef struct BNoiseVoronoiFeatureNd {
  real64 distance;
  uint64 identifier;
} BNoiseVoronoiFeatureNd;

/*
Summary: evaluates an N-dimensional custom metric or conservative box bound.
Description:
  A point callback receives signed displacements. A lower-bound callback
  receives nonnegative minimum absolute displacements and must bound EVERY
  signed vector with at least those absolute components. Return a finite,
  nonnegative value in consistent units, as BNoiseDistanceLowerBoundFunction.
Params: displacements  dimensions borrowed values, valid only during the call
  user_data  borrowed context; may be NULL
Returns: distance or lower bound, according to the callback's role.
Ownership: retains nothing; must not modify displacements or workspace.
Thread-safety: callback/context govern concurrent use.
*/
typedef real64 BNoiseDistanceNdFunction(const real64 *displacements, uint_large dimensions, void *user_data);

/*
Summary: searches seeded Voronoi/Worley features with an N-dimensional metric.
Description:
  Both generator variants, jitter, rank ordering, tie order, cell hashing and
  search proofs follow the existing 3D APIs. At dimension 3 the same callback
  metric and radius reproduce the old search. Displacements are rank-major:
  out_displacements[rank*dimensions + axis]. No dimension cap is imposed.
  Each shell visits O((2*radius+1)^dimensions) cells in the worst case. As in
  the 3D custom search, callbacks must be pure and an invalid result is only
  reported where measured. lower_bound is also asked about groups of cells
  sharing their leading axes, with a zero minimum on each axis left free, and
  a bound at or above the worst kept distance skips the whole group, so a
  tight bound pays off more the more dimensions there are.
Params: coordinates  dimensions borrowed finite positions with int64 floors
  distance, lower_bound  required borrowed callbacks
  user_data  borrowed callback context; may be NULL
  max_search_radius  [1, INT32_MAX_VAL-1]; caller's explicit search budget
  feature_count  [1, BLAZE_NOISE_VORONOI_RANK_MAX]
  out_features  feature_count borrowed outputs; unchanged on failure
  out_displacements  displacement_capacity real64 elements; unchanged on failure
  workspace  exclusive scratch from blaze_noise_workspace_requirements_get
Ownership: retains nothing; outputs, inputs and workspace must not alias.
Errors:
  NULL required storage/callbacks or uninitialized/wrong-kind generator assert.
  Dimension/workspace errors follow BNoiseSampleNdFunction. Invalid ranks,
  radius, coordinates/margins, callback results and exhausted search return
  the same typed noise errors as blaze_noise_voronoi_generate_custom.
  Insufficient displacement capacity returns
  GLOBAL_BLAZE_ERROR_NOISE_OUTPUT_CAPACITY. No partial feature set is written.
Thread-safety: generator is read-only; callbacks and scratch govern concurrency.
Complexity: exponential cell search, O(dimensions*feature_count) storage.
*/
NEXUS_NODISCARD extern NexusError *blaze_noise_voronoi_generate_custom_nd(const BNoiseGenerator *generator, const real64 *coordinates,
                                                                          uint_large dimensions, BNoiseDistanceNdFunction *distance,
                                                                          BNoiseDistanceNdFunction *lower_bound, void *user_data,
                                                                          uint32 max_search_radius, uint32 feature_count,
                                                                          BNoiseVoronoiFeatureNd *out_features, real64 *out_displacements,
                                                                          uint_large displacement_capacity, BNoiseWorkspace *workspace);

/*
Summary: searches N-dimensional Voronoi/Worley with a built-in distance.
Description:
  Uses blaze_noise_voronoi_generate_custom_nd's storage, search budget and
  failure contract. Euclidean comparisons stay squared until final output.
  Dimension 3 reproduces the existing sampler when the budget suffices.
Params: minkowski_exponent  finite p >= 1 only for BNDM_MINKOWSKI
Ownership: all pointers are borrowed; nothing is retained.
Errors: invalid distance/exponent returns GLOBAL_BLAZE_ERROR_NOISE_INVALID_DISTANCE;
  all other assertions and errors follow blaze_noise_voronoi_generate_custom_nd.
*/
NEXUS_NODISCARD extern NexusError *blaze_noise_voronoi_generate_nd(const BNoiseGenerator *generator, const real64 *coordinates, uint_large dimensions,
                                                                   BNoiseDistanceMethod distance_method, real64 minkowski_exponent,
                                                                   uint32 max_search_radius, uint32 feature_count,
                                                                   BNoiseVoronoiFeatureNd *out_features, real64 *out_displacements,
                                                                   uint_large displacement_capacity, BNoiseWorkspace *workspace);

/*
Summary: searches native 1D Voronoi/Worley with fixed stack scratch.
Description: uses blaze_noise_voronoi_generate_nd with radius dimensions+rank.
  Writes BNoiseVoronoiFeature values with unused displacement axes zero.
Params: generator  borrowed Voronoi or original-Worley state
  out_features  feature_count outputs; unchanged on failure; must not alias state
Ownership: retains nothing; no caller scratch is needed.
Errors: pointer/state assertions, invalid metric/exponent/rank and coordinate
  errors follow blaze_noise_voronoi_generate_nd.
*/
NEXUS_NODISCARD extern NexusError *blaze_noise_voronoi_generate_1d(const BNoiseGenerator *generator, real64 x, BNoiseDistanceMethod distance_method,
                                                                   real64 minkowski_exponent, uint32 feature_count,
                                                                   BNoiseVoronoiFeature *out_features);

/*
Summary: searches native 2D Voronoi/Worley with fixed stack scratch.
Description: uses blaze_noise_voronoi_generate_nd with radius dimensions+rank.
  Writes BNoiseVoronoiFeature values with unused displacement axes zero.
Params: generator  borrowed Voronoi or original-Worley state
  out_features  feature_count outputs; unchanged on failure; must not alias state
Ownership: retains nothing; no caller scratch is needed.
Errors: pointer/state assertions, invalid metric/exponent/rank and coordinate
  errors follow blaze_noise_voronoi_generate_nd.
*/
NEXUS_NODISCARD extern NexusError *blaze_noise_voronoi_generate_2d(const BNoiseGenerator *generator, real64 x, real64 y,
                                                                   BNoiseDistanceMethod distance_method, real64 minkowski_exponent,
                                                                   uint32 feature_count, BNoiseVoronoiFeature *out_features);

/* -------------------------------------------------------------------------- */
/* NOISE COMPOSITION                                                          */
/* -------------------------------------------------------------------------- */

/*
Summary: the sampling signature every composable noise field implements.
Description:
  Writes the field's value at (x, y, z) to out_value. Layers reach their
  child through this signature, so a user-written function composes exactly
  like a built-in one. Return NEXUS_PROGRAM_ERROR_SUCCESS() after writing the
  value, or a failure without writing it.
Params: context  the source's borrowed context; meaning is the function's own
  out_value  written only on success
Ownership: borrows context for the call; retains nothing.
Errors:
  implementation-defined typed errors. Test success with
  error->code == GLOBAL_NEXUS_ERROR_SUCCESS. Layers pass a failure upward
  with NEXUS_PROGRAM_ERRORS_FORWARD, so the outermost code of a failure is
  usually GLOBAL_NEXUS_ERROR_FORWARD; the codes named by the built-in
  sources and layers below sit along its contained_error chain.
Thread-safety: concurrent sampling requires a function and context that
  support concurrent reads.
*/
typedef NexusError *BNoiseSampleFunction(const void *context, real64 x, real64 y, real64 z, real64 *out_value);

/*
Summary: a regular 3D sampling grid, including rotated planes and volumes.
Description:
  Position (x, y, z) is evaluated in this order: origin + x*step_x, then
  + y*step_y, then + z*step_z, component by component in real64 arithmetic.
  Output index is (z*height + y)*width + x: X varies fastest. Indices are
  converted to real64; very large indices can lose integer precision.
  Any zero dimension means an empty grid. Use height/depth of 1 for a line
  and depth of 1 for a plane. All vectors must be finite for nonempty grids.
  Steps may be negative or zero; no coordinate array is needed.
Ownership: plain caller-owned descriptor; nothing is retained.
*/
typedef struct BNoiseGrid {
  BVector3f64 origin;
  BVector3f64 step_x;
  BVector3f64 step_y;
  BVector3f64 step_z;

  uint_large width;
  uint_large height;
  uint_large depth;
} BNoiseGrid;

/*
Summary: an optional bulk kernel for a composable noise field.
Description:
  Implements the same values and order as repeated scalar sampling. Called
  only for nonempty, validated buffers. Stop at the first failure, leaving
  a valid prefix of *out_completed values and the entire suffix untouched.
  Success must set *out_completed to count; failure must set it below count.
Params: context  borrowed source context; may be NULL
  coordinates  borrowed array of count positions; do not modify
  out_values  borrowed array with room for count values
  out_completed  out; initialized to zero before calling the kernel
Ownership: retains nothing; output must not alias inputs, context or count.
Errors: same typed errors as the source's scalar function.
Thread-safety: same requirements as BNoiseSampleFunction.
*/
typedef NexusError *BNoiseSampleBatchFunction(const void *context, const BVector3f64 *coordinates, uint_large count, real64 *out_values,
                                              uint_large *out_completed);

/*
Summary: an optional regular-grid kernel for a composable noise field.
Description:
  Uses BNoiseGrid coordinate arithmetic and output ordering. Called only
  for a nonempty grid whose dimensions, finite vectors and output capacity
  have been validated. Generated coordinates can still overflow: stop with
  GLOBAL_BLAZE_ERROR_NOISE_COORDINATE_RANGE before writing that element.
  Completion, suffix preservation and scalar equivalence follow
  BNoiseSampleBatchFunction, with count = width*height*depth.
Params: context  borrowed source context; may be NULL
  grid  borrowed descriptor; do not modify
  out_values  borrowed output with room for the whole grid
  out_completed  out; initialized to zero before calling the kernel
Ownership: retains nothing; output must not alias inputs, context or count.
Errors: coordinate overflow or the source's scalar errors.
Thread-safety: same requirements as BNoiseSampleFunction.
*/
typedef NexusError *BNoiseSampleGridFunction(const void *context, const BNoiseGrid *grid, real64 *out_values, uint_large *out_completed);

/*
Summary: a composable noise field with scalar and optional bulk kernels.
Description:
  A small value, copied freely. The context is a generator or a caller-owned
  layer struct, and each layer holds its child source by value, so a
  composition is a chain of caller-owned structs with no allocation.
  Construct custom sources with blaze_noise_source_make, then optionally
  assign sample_batch and sample_grid. NULL bulk kernels select scalar
  fallback. All fields must be initialized, including the optional ones;
  assigning only sample/context to uninitialized storage is invalid.
  Build one from the inside out: generator source, then layers around it. Layer
  parameters are read at every sample, so editing a layer takes effect
  without rebuilding the sources above it. A layer must not appear among its
  own descendants; such a cycle recurses without end.
Ownership: borrows context, which must outlive every sample taken through
  this source or through any layer built on it.
Thread-safety: concurrent sampling is safe for built-in sources and layers
  while nobody modifies a generator or layer struct in the chain.
*/
typedef struct BNoiseSource {
  BNoiseSampleFunction *sample;
  const void           *context;

  BNoiseSampleBatchFunction *sample_batch;
  BNoiseSampleGridFunction  *sample_grid;
} BNoiseSource;

/* Summary: binds a scalar callback/context and explicitly disables bulk kernels. */
static NEXUS_MAYBE_UNUSED BNoiseSource blaze_noise_source_make(BNoiseSampleFunction *sample, const void *context) {
  BNoiseSource source;

  NEXUS_PROGRAM_PRECONDITION(sample != NULL, "Noise source must have a sample function");

  source.sample       = sample;
  source.context      = context;
  source.sample_batch = NULL;
  source.sample_grid  = NULL;

  return source;
}

/* Summary: samples a composed noise field; see BNoiseSampleFunction for errors. */
static NEXUS_MAYBE_UNUSED NEXUS_NODISCARD NexusError *blaze_noise_source_generate(BNoiseSource source, real64 x, real64 y, real64 z,
                                                                                  real64 *out_value) {
  NEXUS_PROGRAM_PRECONDITION(source.sample != NULL, "Noise source must have a sample function");
  NEXUS_PROGRAM_PRECONDITION(out_value != NULL, "Noise output must not be NULL");

  return source.sample(source.context, x, y, z, out_value);
}

/*
Summary: generates a packed array of samples from arbitrary coordinates.
Description:
  Dispatches once to sample_batch when provided, otherwise calls the scalar
  callback in input order. Allocates no workspace. An empty batch succeeds
  without invoking callbacks. Stops on the first failed sample; only the
  completed prefix is written, including when the callback returns an error.
Params: coordinates  count positions; may be NULL only when count is zero
  count  number of samples; both arrays' byte sizes must fit uint_large
  out_values  room for output_capacity values; NULL only for an empty batch
  output_capacity  available number of real64 elements
  out_completed  required output; zero on validation failure
Ownership: retains nothing. Output arrays and out_completed must not alias
  one another, coordinates, or any state reachable through source.
Errors:
  Missing scalar callback, NULL out_completed or NULL nonempty arrays assert.
  Insufficient capacity or unrepresentable array byte sizes return
  GLOBAL_BLAZE_ERROR_NOISE_OUTPUT_CAPACITY without writing output values.
  Scalar/kernel failures propagate through contained_error.
Thread-safety: same requirements as BNoiseSource; output is caller-exclusive.
Complexity: O(count) source evaluations in fallback, O(1) auxiliary storage.
See: BNoiseSampleBatchFunction, blaze_noise_source_generate_grid
*/
NEXUS_NODISCARD extern NexusError *blaze_noise_source_generate_batch(BNoiseSource source, const BVector3f64 *coordinates, uint_large count,
                                                                     real64 *out_values, uint_large output_capacity, uint_large *out_completed);

/*
Summary: generates a packed line, plane or volume without a coordinate buffer.
Description:
  Dispatches once to sample_grid when provided, otherwise uses the scalar
  callback in BNoiseGrid order. No workspace allocation or intermediate
  image is needed. sample_batch is not used by the grid fallback.
  Empty grids succeed without invoking callbacks or checking vector values.
  Stops at the first failed sample, preserving the unfinished output suffix.
Params: grid  required borrowed descriptor
  out_values  room for output_capacity values; NULL only for an empty grid
  output_capacity  available number of real64 elements
  out_completed  required output; zero on validation failure
Ownership: retains nothing. Output and out_completed must not alias each
  other, grid, or any state reachable through source.
Errors:
  Missing scalar callback, NULL grid/out_completed or NULL nonempty output
  asserts. Dimension/product/byte-size overflow or non-finite grid vectors
  return GLOBAL_BLAZE_ERROR_NOISE_INVALID_GRID. Insufficient capacity returns
  GLOBAL_BLAZE_ERROR_NOISE_OUTPUT_CAPACITY. Both leave output untouched.
  Generated-coordinate overflow returns GLOBAL_BLAZE_ERROR_NOISE_COORDINATE_RANGE
  with the completed prefix intact. Source failures propagate with context.
Thread-safety: same requirements as BNoiseSource; output is caller-exclusive.
Complexity: O(width*height*depth) source evaluations in fallback, O(1) storage.
See: BNoiseGrid, BNoiseSampleGridFunction
*/
NEXUS_NODISCARD extern NexusError *blaze_noise_source_generate_grid(BNoiseSource source, const BNoiseGrid *grid, real64 *out_values,
                                                                    uint_large output_capacity, uint_large *out_completed);

/*
Summary: wraps a Perlin generator as a source of original Perlin noise.
Description:
  Sampling matches blaze_noise_perlin_generate, except that non-finite
  coordinates, which a composition can produce, are returned as errors.
Params: generator  borrowed initialized BNGK_PERLIN state
Returns: a source whose context is generator.
Ownership: borrows generator for the lifetime of the source.
Errors:
  NULL, uninitialized, or non-BNGK_PERLIN state asserts. Sampling returns
  GLOBAL_BLAZE_ERROR_NOISE_COORDINATE_RANGE for non-finite coordinates.
*/
extern BNoiseSource blaze_noise_source_make_perlin(const BNoiseGenerator *generator);

/*
Summary: wraps a Perlin generator as a source of improved Perlin noise.
Description: as blaze_noise_source_make_perlin, using the improved sampler.
Params: generator  borrowed initialized BNGK_PERLIN state
Returns: a source whose context is generator.
Ownership: borrows generator for the lifetime of the source.
Errors:
  NULL, uninitialized, or non-BNGK_PERLIN state asserts. Sampling returns
  GLOBAL_BLAZE_ERROR_NOISE_COORDINATE_RANGE for non-finite coordinates.
*/
extern BNoiseSource blaze_noise_source_make_perlin_improved(const BNoiseGenerator *generator);

/*
Summary: wraps a Simplex generator as a noise source.
Description: as blaze_noise_source_make_perlin, using the Simplex sampler.
Params: generator  borrowed initialized BNGK_SIMPLEX state
Returns: a source whose context is generator.
Ownership: borrows generator for the lifetime of the source.
Errors:
  NULL, uninitialized, or non-BNGK_SIMPLEX state asserts. Sampling returns
  GLOBAL_BLAZE_ERROR_NOISE_COORDINATE_RANGE for non-finite coordinates.
*/
extern BNoiseSource blaze_noise_source_make_simplex(const BNoiseGenerator *generator);

/*
Summary: wraps a value noise generator as a noise source.
Description: as blaze_noise_source_make_perlin, using the value sampler.
Params: generator  borrowed initialized BNGK_VALUE state
Returns: a source whose context is generator.
Ownership: borrows generator for the lifetime of the source.
Errors:
  NULL, uninitialized, or non-BNGK_VALUE state asserts. Sampling returns
  GLOBAL_BLAZE_ERROR_NOISE_COORDINATE_RANGE for non-finite coordinates.
*/
extern BNoiseSource blaze_noise_source_make_value(const BNoiseGenerator *generator);

/*
Summary: selects the scalar a Voronoi source derives from its feature search.
Values:
  BNVO_DISTANCE       F_rank, the distance to the rank-th nearest feature
  BNVO_DIFFERENCE     F2 - F1; rank is ignored
  BNVO_FEATURE_VALUE  the rank-th feature's identifier mapped to [0, 1),
    constant across that feature's region
  BNVO_COUNT          sentinel; not an output
*/
typedef enum BNoiseVoronoiOutput {
  BNVO_DISTANCE,
  BNVO_DIFFERENCE,
  BNVO_FEATURE_VALUE,

  BNVO_COUNT
} BNoiseVoronoiOutput;

/*
Summary: caller-owned settings that turn a Voronoi search into a scalar field.
Description:
  Fill with blaze_noise_voronoi_source_initialize, then change fields. With
  distance NULL the built-in distance_method is used and the three remaining
  custom fields are ignored. A non-NULL distance selects the custom search,
  which also needs lower_bound and max_search_radius.
Fields:
  generator           an initialized Voronoi or original-Voronoi generator
  output              which scalar to derive; default BNVO_DISTANCE
  rank                1 for F1 (default) up to BLAZE_NOISE_VORONOI_RANK_MAX
  distance_method     default BNDM_EUCLIDEAN
  minkowski_exponent  used by BNDM_MINKOWSKI only; default 2
  distance            custom distance, or NULL (default)
  lower_bound         bound for the custom distance; default NULL
  user_data           context for both callbacks; default NULL
  max_search_radius   custom search limit in cells; default 8
Ownership: borrows generator and user_data while sources built on it are used.
*/
typedef struct BNoiseVoronoiSource {
  const BNoiseGenerator *generator;
  BNoiseVoronoiOutput    output;
  uint32                 rank;

  BNoiseDistanceMethod distance_method;
  real64               minkowski_exponent;

  BNoiseDistanceFunction           *distance;
  BNoiseDistanceLowerBoundFunction *lower_bound;
  void                             *user_data;
  uint32                            max_search_radius;
} BNoiseVoronoiSource;

/* Summary: fills a Voronoi source with Euclidean F1 defaults. */
static NEXUS_MAYBE_UNUSED void blaze_noise_voronoi_source_initialize(BNoiseVoronoiSource *voronoi_source, const BNoiseGenerator *generator) {
  NEXUS_PROGRAM_PRECONDITION(voronoi_source != NULL, "Voronoi source settings must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(generator != NULL, "Voronoi source generator must not be NULL");

  voronoi_source->generator          = generator;
  voronoi_source->output             = BNVO_DISTANCE;
  voronoi_source->rank               = 1U;
  voronoi_source->distance_method    = BNDM_EUCLIDEAN;
  voronoi_source->minkowski_exponent = 2.0;
  voronoi_source->distance           = NULL;
  voronoi_source->lower_bound        = NULL;
  voronoi_source->user_data          = NULL;
  voronoi_source->max_search_radius  = 8U;
}

/*
Summary: wraps Voronoi source settings as a noise source.
Params: voronoi_source  borrowed settings, read at every sample
Returns: a source whose context is voronoi_source.
Ownership: borrows voronoi_source and everything it points to.
Errors:
  NULL settings or generator asserts, as do an uninitialized or non-Voronoi
  generator and a custom distance without a lower bound, when sampled.
  Sampling returns GLOBAL_BLAZE_ERROR_NOISE_INVALID_COMPOSITION for an
  unknown output, GLOBAL_BLAZE_ERROR_NOISE_INVALID_FEATURE_COUNT for a rank
  outside its range, and otherwise the errors of
  blaze_noise_voronoi_generate or blaze_noise_voronoi_generate_custom.
*/
extern BNoiseSource blaze_noise_voronoi_source_make(const BNoiseVoronoiSource *voronoi_source);

/*
Summary: rotates, scales and offsets coordinates, then scales and shifts values.
Description:
  Evaluates amplitude * N(frequency * R p + spatial_offset) + bias, where R is
  the 3x3 matrix whose rows are rotation_rows. R is applied as given; supply
  an orthonormal matrix for a pure rotation. Higher frequency makes smaller
  features. spatial_offset is in the child's coordinate space.
Fields:
  source          the field being transformed
  rotation_rows   rows of R; default identity
  spatial_offset  added after rotation and frequency; default zero
  frequency       coordinate multiplier; default 1
  amplitude       value multiplier; default 1
  bias            added to the value; default 0
Ownership: holds source by value and borrows its context.
*/
typedef struct BNoiseTransform {
  BNoiseSource source;

  BVector3f64 rotation_rows[3];
  BVector3f64 spatial_offset;
  real64      frequency;

  real64 amplitude;
  real64 bias;
} BNoiseTransform;

/* Summary: fills a transform that leaves source unchanged. */
static NEXUS_MAYBE_UNUSED void blaze_noise_transform_initialize(BNoiseTransform *transform, BNoiseSource source) {
  NEXUS_PROGRAM_PRECONDITION(transform != NULL, "Noise transform must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(source.sample != NULL, "Noise transform needs a source");

  transform->source           = source;
  transform->rotation_rows[0] = blaze_vector3f64_make(1.0, 0.0, 0.0);
  transform->rotation_rows[1] = blaze_vector3f64_make(0.0, 1.0, 0.0);
  transform->rotation_rows[2] = blaze_vector3f64_make(0.0, 0.0, 1.0);
  transform->spatial_offset   = blaze_vector3f64_make(0.0, 0.0, 0.0);
  transform->frequency        = 1.0;
  transform->amplitude        = 1.0;
  transform->bias             = 0.0;
}

/*
Summary: wraps a transform as a noise source.
Params: transform  borrowed layer, read at every sample
Returns: a source whose context is transform.
Ownership: borrows transform.
Errors:
  NULL transform or a transform without a source asserts. Sampling returns
  GLOBAL_BLAZE_ERROR_NOISE_COORDINATE_RANGE if the transformed coordinates
  are not finite, GLOBAL_BLAZE_ERROR_NOISE_VALUE_RANGE if the result is not
  finite, and otherwise the child's errors.
*/
extern BNoiseSource blaze_noise_transform_source_make(const BNoiseTransform *transform);

/*
Summary: the largest octave count a fractal layer accepts.
*/
#define BLAZE_NOISE_OCTAVE_COUNT_MAX 32U

/*
Summary: fractal Brownian motion: octaves of one source at rising frequency.
Description:
  With f = frequency, L = lacunarity and r = persistence, sums
  r^i * N(f L^i p) for i in [0, octaves), then multiplies by amplitude. When
  normalized, the sum is first divided by the sum of r^i, which keeps the
  child's bounds (scaled by amplitude) whatever the octave count; it does not
  remap any generator into [0, 1]. Octaves are sampled at the same origin,
  so lattice noise that is zero at integer points stays zero at p = 0.
Fields:
  source       the field being layered
  octaves      in [1, BLAZE_NOISE_OCTAVE_COUNT_MAX]; default 1
  frequency    first octave's coordinate multiplier; default 1
  amplitude    overall value multiplier; default 1
  lacunarity   frequency ratio between octaves; default 2
  persistence  weight ratio between octaves, >= 0; default 0.5
  normalized   divide by the total weight; default TRUE
Ownership: holds source by value and borrows its context.
*/
typedef struct BNoiseFbm {
  BNoiseSource source;
  uint32       octaves;

  real64 frequency;
  real64 amplitude;
  real64 lacunarity;
  real64 persistence;

  boolean normalized;
} BNoiseFbm;

/*
Summary: fBm over magnitudes: layers |N| instead of N, creasing at zeros.
Description: parameters and weighting are exactly those of BNoiseFbm.
*/
typedef BNoiseFbm BNoiseTurbulence;

/* Summary: fills a single-octave fBm over source with lacunarity 2, persistence 0.5. */
static NEXUS_MAYBE_UNUSED void blaze_noise_fbm_initialize(BNoiseFbm *fbm, BNoiseSource source) {
  NEXUS_PROGRAM_PRECONDITION(fbm != NULL, "Noise fBm must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(source.sample != NULL, "Noise fBm needs a source");

  fbm->source      = source;
  fbm->octaves     = 1U;
  fbm->frequency   = 1.0;
  fbm->amplitude   = 1.0;
  fbm->lacunarity  = 2.0;
  fbm->persistence = 0.5;
  fbm->normalized  = TRUE;
}

/* Summary: fills turbulence with the defaults of blaze_noise_fbm_initialize. */
static NEXUS_MAYBE_UNUSED void blaze_noise_turbulence_initialize(BNoiseTurbulence *turbulence, BNoiseSource source) {
  blaze_noise_fbm_initialize(turbulence, source);
}

/*
Summary: wraps an fBm layer as a noise source.
Params: fbm  borrowed layer, read at every sample
Returns: a source whose context is fbm.
Ownership: borrows fbm.
Errors:
  NULL layer or a layer without a source asserts. Sampling returns
  GLOBAL_BLAZE_ERROR_NOISE_INVALID_COMPOSITION for an octave count outside
  its range or a negative or non-finite persistence,
  GLOBAL_BLAZE_ERROR_NOISE_COORDINATE_RANGE when an octave's coordinates are
  not finite, GLOBAL_BLAZE_ERROR_NOISE_VALUE_RANGE for a non-finite result,
  and otherwise the child's errors.
Complexity: one child sample per octave; no allocation.
*/
extern BNoiseSource blaze_noise_fbm_source_make(const BNoiseFbm *fbm);

/*
Summary: wraps a turbulence layer as a noise source.
Params: turbulence  borrowed layer, read at every sample
Returns: a source whose context is turbulence.
Ownership: borrows turbulence.
Errors: as blaze_noise_fbm_source_make.
Complexity: one child sample per octave; no allocation.
*/
extern BNoiseSource blaze_noise_turbulence_source_make(const BNoiseTurbulence *turbulence);

/*
Summary: Musgrave's ridged multifractal over any source.
Description:
  The first octave's signal is (ridge_offset - |N(f p)|)^2. Each later signal
  is (ridge_offset - |N(f L^i p)|)^2 multiplied by the previous signal times
  gain, clamped to [0, 1], so detail gathers on existing ridges. The result
  sums persistence^i times signal i, then multiplies by amplitude; when
  normalized it is first divided by the sum of persistence^i. persistence
  corresponds to lacunarity^-H in Musgrave's formulation.
  ridge_offset near 1 puts sharp ridges where a child spanning [-1, 1]
  crosses zero. The result is nonnegative for nonnegative amplitude.
Fields:
  source        the field being layered
  octaves       in [1, BLAZE_NOISE_OCTAVE_COUNT_MAX]; default 1
  frequency     first octave's coordinate multiplier; default 1
  amplitude     overall value multiplier; default 1
  lacunarity    frequency ratio between octaves; default 2
  persistence   weight ratio between octaves, >= 0; default 0.5
  ridge_offset  level the magnitude is subtracted from; default 1
  gain          feedback from one signal into the next; default 2
  normalized    divide by the total weight; default TRUE
Ownership: holds source by value and borrows its context.
*/
typedef struct BNoiseRidged {
  BNoiseSource source;
  uint32       octaves;

  real64 frequency;
  real64 amplitude;
  real64 lacunarity;
  real64 persistence;

  real64 ridge_offset;
  real64 gain;

  boolean normalized;
} BNoiseRidged;

/* Summary: fills a single-octave ridged multifractal with offset 1 and gain 2. */
static NEXUS_MAYBE_UNUSED void blaze_noise_ridged_initialize(BNoiseRidged *ridged, BNoiseSource source) {
  NEXUS_PROGRAM_PRECONDITION(ridged != NULL, "Ridged noise must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(source.sample != NULL, "Ridged noise needs a source");

  ridged->source       = source;
  ridged->octaves      = 1U;
  ridged->frequency    = 1.0;
  ridged->amplitude    = 1.0;
  ridged->lacunarity   = 2.0;
  ridged->persistence  = 0.5;
  ridged->ridge_offset = 1.0;
  ridged->gain         = 2.0;
  ridged->normalized   = TRUE;
}

/*
Summary: wraps a ridged multifractal layer as a noise source.
Params: ridged  borrowed layer, read at every sample
Returns: a source whose context is ridged.
Ownership: borrows ridged.
Errors:
  as blaze_noise_fbm_source_make; a non-finite ridge_offset or gain surfaces
  as GLOBAL_BLAZE_ERROR_NOISE_VALUE_RANGE when it reaches the result.
Complexity: one child sample per octave; no allocation.
*/
extern BNoiseSource blaze_noise_ridged_source_make(const BNoiseRidged *ridged);

/*
Summary: domain warping: displaces the sample point by a second noise field.
Description:
  Builds a displacement vector W from three samples of warp_source at
  frequency * p + component_offsets[axis], then samples source at
  p + amplitude * W. The distinct offsets decorrelate the components. A
  warp_source whose values do not average zero, such as a Voronoi distance,
  also shifts the whole domain; give it a bias through a transform to center
  it. Initialization makes the source warp itself.
Fields:
  source             the field sampled at the displaced point
  warp_source        the field supplying displacement components
  component_offsets  sampling offset per displacement axis
  amplitude          displacement strength; default 0, which changes nothing
  frequency          coordinate multiplier of warp_source; default 1
Ownership: holds both sources by value and borrows their contexts.
*/
typedef struct BNoiseDomainWarp {
  BNoiseSource source;
  BNoiseSource warp_source;

  BVector3f64 component_offsets[3];
  real64      amplitude;
  real64      frequency;
} BNoiseDomainWarp;

/* Summary: fills a zero-strength self-warp of source with decorrelating offsets. */
static NEXUS_MAYBE_UNUSED void blaze_noise_warp_initialize(BNoiseDomainWarp *warp, BNoiseSource source) {
  NEXUS_PROGRAM_PRECONDITION(warp != NULL, "Noise warp must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(source.sample != NULL, "Noise warp needs a source");

  /* Non-integer, so lattice noise is not sampled at its zeros at the origin. */
  warp->source               = source;
  warp->warp_source          = source;
  warp->component_offsets[0] = blaze_vector3f64_make(19.19, 47.77, 101.31);
  warp->component_offsets[1] = blaze_vector3f64_make(73.13, 11.71, 37.37);
  warp->component_offsets[2] = blaze_vector3f64_make(53.53, 89.89, 5.57);
  warp->amplitude            = 0.0;
  warp->frequency            = 1.0;
}

/*
Summary: wraps a domain warp as a noise source.
Params: warp  borrowed layer, read at every sample
Returns: a source whose context is warp.
Ownership: borrows warp.
Errors:
  NULL layer or a layer missing either source asserts. Sampling returns
  GLOBAL_BLAZE_ERROR_NOISE_COORDINATE_RANGE when a warp or displaced
  coordinate is not finite, and otherwise either child's errors. The final
  value is the child's own.
Complexity: three warp samples and one source sample; no allocation.
*/
extern BNoiseSource blaze_noise_warp_source_make(const BNoiseDomainWarp *warp);
