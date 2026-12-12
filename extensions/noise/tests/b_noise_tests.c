#include <nexus.h>

#include <blaze.h>

#include "../blaze_noise.h"

typedef real64 BNoiseTestSampleFunction(const BNoiseGenerator *generator, real64 x, real64 y, real64 z);

static void b_noise_test_initialization(void) {
  static const uint64 seeds[] = {0U, 1U, 42U, UINT64_MAX_VAL};
  BNoiseGenerator     first;
  BNoiseGenerator     second;
  uint8               seen[256];
  uint_large          seed_index;
  uint32              entry_index;
  real64              length_squared;
  const BVector3f64  *first_gradients;
  const BVector3f64  *second_gradients;

  NEXUS_PROGRAM_ASSERT_ALWAYS(NEXUS_ARRAY_SIZE_ELEMENTS(first._permutation_table) == 256U, "Perlin permutation must have 256 entries");
  NEXUS_PROGRAM_ASSERT_ALWAYS(NEXUS_ARRAY_SIZE_ELEMENTS(first._noise_generator_data._perlin_original._gradient_table) == 256U,
                              "Perlin gradients must have 256 entries");

  for (seed_index = 0; seed_index < NEXUS_ARRAY_SIZE_ELEMENTS(seeds); seed_index++) {
    /* Initialization must replace a stale tag before publishing union data. */
    first._initialized = FALSE;
    first.kind         = BNGK_SIMPLEX;
    blaze_noise_perlin_initialize(&first, seeds[seed_index]);
    blaze_noise_perlin_initialize(&second, seeds[seed_index]);
    NEXUS_PROGRAM_ASSERT_ALWAYS(first._initialized && second._initialized, "Perlin initialization did not finish");
    NEXUS_PROGRAM_ASSERT_ALWAYS(first.kind == BNGK_PERLIN && second.kind == BNGK_PERLIN, "Perlin initialization did not select its union data");
    first_gradients  = first._noise_generator_data._perlin_original._gradient_table;
    second_gradients = second._noise_generator_data._perlin_original._gradient_table;
    nexus_memory_bytes_clear(seen, NEXUS_SIZEOF(seen));

    for (entry_index = 0; entry_index < 256U; entry_index++) {
      NEXUS_PROGRAM_ASSERT_ALWAYS(seen[first._permutation_table[entry_index]] == 0, "Perlin permutation contains a duplicate");
      seen[first._permutation_table[entry_index]] = 1U;
      NEXUS_PROGRAM_ASSERT_ALWAYS(first._permutation_table[entry_index] == second._permutation_table[entry_index],
                                  "Perlin permutation replay changed");
      length_squared = blaze_vector3f64_dot(first_gradients[entry_index], first_gradients[entry_index]);
      NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_fabsf64(length_squared - 1.0) < 1.0e-12, "Perlin gradient is not normalized");
      NEXUS_PROGRAM_ASSERT_ALWAYS(first_gradients[entry_index].x == second_gradients[entry_index].x &&
                                      first_gradients[entry_index].y == second_gradients[entry_index].y &&
                                      first_gradients[entry_index].z == second_gradients[entry_index].z,
                                  "Perlin gradient replay changed");
    }

    for (entry_index = 0; entry_index < 256U; entry_index++) {
      NEXUS_PROGRAM_ASSERT_ALWAYS(seen[entry_index] == 1U, "Perlin permutation is missing an entry");
    }
  }
}

/*
Summary: independently sums eight weighted corners at one interior point.
*/
static real64 b_noise_test_reference(const BNoiseGenerator *generator, boolean improved) {
  static const BVector3f64 edge_gradients[16] = {{1, 1, 0}, {-1, 1, 0}, {1, -1, 0}, {-1, -1, 0}, {1, 0, 1}, {-1, 0, 1}, {1, 0, -1}, {-1, 0, -1},
                                                 {0, 1, 1}, {0, -1, 1}, {0, 1, -1}, {0, -1, -1}, {1, 1, 0}, {0, -1, 1}, {-1, 1, 0}, {0, -1, -1}};
  static const real64      offsets[3]         = {0.3125, 0.4375, 0.6875};
  real64                   fades[3];
  real64                   offset;
  real64                   offset_squared;
  real64                   offset_cubed;
  real64                   result;
  uint32                   axis;
  uint32                   corner_x;
  uint32                   corner_y;
  uint32                   corner_z;

  for (axis = 0; axis < 3U; axis++) {
    offset         = offsets[axis];
    offset_squared = offset * offset;
    offset_cubed   = offset_squared * offset;

    if (improved) {
      fades[axis] = (6.0 * offset_cubed * offset_squared) - (15.0 * offset_squared * offset_squared) + (10.0 * offset_cubed);
    } else {
      fades[axis] = (3.0 * offset_squared) - (2.0 * offset_cubed);
    }
  }

  result = 0.0;
  for (corner_x = 0; corner_x < 2U; corner_x++) {
    for (corner_y = 0; corner_y < 2U; corner_y++) {
      for (corner_z = 0; corner_z < 2U; corner_z++) {
        uint8       corner_hash;
        BVector3f64 gradient;
        real64      contribution;
        real64      weight_x;
        real64      weight_y;
        real64      weight_z;

        corner_hash  = generator->_permutation_table[corner_x];
        corner_hash  = generator->_permutation_table[((uint32)corner_hash + corner_y) & 255U];
        corner_hash  = generator->_permutation_table[((uint32)corner_hash + corner_z) & 255U];
        gradient     = improved ? edge_gradients[corner_hash & 15U] : generator->_noise_generator_data._perlin_original._gradient_table[corner_hash];
        contribution = (gradient.x * (offsets[0] - (real64)corner_x)) + (gradient.y * (offsets[1] - (real64)corner_y)) +
                       (gradient.z * (offsets[2] - (real64)corner_z));
        weight_x = corner_x != 0 ? fades[0] : 1.0 - fades[0];
        weight_y = corner_y != 0 ? fades[1] : 1.0 - fades[1];
        weight_z = corner_z != 0 ? fades[2] : 1.0 - fades[2];
        result += contribution * weight_x * weight_y * weight_z;
      }
    }
  }

  return result;
}

static void b_noise_test_samples(const BNoiseGenerator *generator, BNoiseTestSampleFunction *sample) {
  static const real64 points[][3] = {
      {0.3125, 0.4375, 0.6875}, {-0.3125, -1.4375, -256.6875}, {255.875, 256.25, -255.625}, {-1024.5, 1023.75, -256.5}};
  real64     value;
  real64     repeated;
  real64     shifted;
  int32      lattice_x;
  int32      lattice_y;
  int32      lattice_z;
  uint_large point_index;

  for (lattice_x = -3; lattice_x <= 3; lattice_x++) {
    for (lattice_y = -3; lattice_y <= 3; lattice_y++) {
      for (lattice_z = -3; lattice_z <= 3; lattice_z++) {
        value = sample(generator, (real64)lattice_x, (real64)lattice_y, (real64)lattice_z);
        NEXUS_PROGRAM_ASSERT_ALWAYS(value == 0.0, "Perlin noise must be zero on the integer lattice");
      }
    }
  }

  for (point_index = 0; point_index < NEXUS_ARRAY_SIZE_ELEMENTS(points); point_index++) {
    value = sample(generator, points[point_index][0], points[point_index][1], points[point_index][2]);
    NEXUS_PROGRAM_ASSERT_ALWAYS(value >= -REAL64_MAX_VAL && value <= REAL64_MAX_VAL, "Perlin sample must be finite");
    repeated = sample(generator, points[point_index][0], points[point_index][1], points[point_index][2]);
    NEXUS_PROGRAM_ASSERT_ALWAYS(value == repeated, "Perlin sampling changed immutable state");
    shifted = sample(generator, points[point_index][0] + 256.0, points[point_index][1], points[point_index][2]);
    NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_fabsf64(value - shifted) < 1.0e-12, "Perlin x period is incorrect");
    shifted = sample(generator, points[point_index][0], points[point_index][1] + 256.0, points[point_index][2]);
    NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_fabsf64(value - shifted) < 1.0e-12, "Perlin y period is incorrect");
    shifted = sample(generator, points[point_index][0], points[point_index][1], points[point_index][2] + 256.0);
    NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_fabsf64(value - shifted) < 1.0e-12, "Perlin z period is incorrect");
  }

  value = sample(generator, REAL64_MAX_VAL, -REAL64_MAX_VAL, REAL64_MAX_VAL);
  NEXUS_PROGRAM_ASSERT_ALWAYS(value == 0.0, "Large finite lattice coordinates must remain defined");
  value = sample(generator, -REAL64_MIN_VAL, 0.3125, 0.6875);
  NEXUS_PROGRAM_ASSERT_ALWAYS(value >= -REAL64_MAX_VAL && value <= REAL64_MAX_VAL, "Near-zero negative coordinates must remain defined");
}

static void b_noise_test_boundaries(const BNoiseGenerator *generator, BNoiseTestSampleFunction *sample, boolean second_derivative) {
  static const real64 base_point[3] = {0.3125, 0.4375, 0.6875};
  static const real64 boundaries[]  = {-1.0, 0.0, 1.0};
  const real64        step          = 1.0e-4;
  real64              point[3];
  real64              center;
  real64              left_near;
  real64              left_far;
  real64              right_near;
  real64              right_far;
  real64              derivative_left;
  real64              derivative_right;
  uint32              axis;
  uint_large          boundary_index;

  point[0] = base_point[0];
  point[1] = base_point[1];
  point[2] = base_point[2];
  for (axis = 0; axis < 3U; axis++) {
    for (boundary_index = 0; boundary_index < NEXUS_ARRAY_SIZE_ELEMENTS(boundaries); boundary_index++) {
      point[axis] = boundaries[boundary_index];
      center      = sample(generator, point[0], point[1], point[2]);
      point[axis] = boundaries[boundary_index] - step;
      left_near   = sample(generator, point[0], point[1], point[2]);
      point[axis] = boundaries[boundary_index] - (2.0 * step);
      left_far    = sample(generator, point[0], point[1], point[2]);
      point[axis] = boundaries[boundary_index] + step;
      right_near  = sample(generator, point[0], point[1], point[2]);
      point[axis] = boundaries[boundary_index] + (2.0 * step);
      right_far   = sample(generator, point[0], point[1], point[2]);

      NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_fabsf64(left_near - right_near) < 0.005, "Noise values jump at a lattice boundary");
      derivative_left  = (center - left_near) / step;
      derivative_right = (right_near - center) / step;
      NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_fabsf64(derivative_left - derivative_right) < 0.02,
                                  "Noise first derivative jumps at a lattice boundary");
      if (second_derivative) {
        derivative_left  = (center - (2.0 * left_near) + left_far) / (step * step);
        derivative_right = (right_far - (2.0 * right_near) + center) / (step * step);
        NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_fabsf64(derivative_left - derivative_right) < 0.05,
                                    "Noise second derivative jumps at a lattice boundary");
      }
    }

    point[axis] = base_point[axis];
  }
}

static void b_noise_test_simplex(void) {
  static const uint64 seeds[]     = {0U, 1U, 42U, UINT64_MAX_VAL};
  static const real64 points[][3] = {
      {0.3125, 0.4375, 0.6875}, {-0.3125, -1.4375, -256.6875}, {255.875, 256.25, -255.625}, {767.875, 0.25, -0.625}, {0.25, 0.25, 0.25}};
  /*
  Identity-permutation fixtures cover all six orderings. All four squared
  corner distances are 5/16, so every attenuation is 23/80. Summed gradient
  projections are respectively 2, 1, 0, 2, 1, 0; expected values are analytic.
  */
  static const real64 order_fixtures[][4] = {{0.5, 0.25, 0.0, 0.4372515625}, {0.5, 0.0, 0.25, 0.21862578125}, {0.25, 0.0, 0.5, 0.0},
                                             {0.0, 0.25, 0.5, 0.4372515625}, {0.0, 0.5, 0.25, 0.21862578125}, {0.25, 0.5, 0.0, 0.0}};
  BNoiseGenerator     first;
  BNoiseGenerator     second;
  uint8               seen[256];
  uint_large          seed_index;
  uint_large          point_index;
  uint32              entry_index;
  uint32              axis;
  real64              value;
  real64              shifted_point[3];
  real64              shifted;

  for (seed_index = 0; seed_index < NEXUS_ARRAY_SIZE_ELEMENTS(seeds); seed_index++) {
    first._initialized = FALSE;
    first.kind         = BNGK_PERLIN;
    blaze_noise_simplex_initialize(&first, seeds[seed_index]);
    blaze_noise_simplex_initialize(&second, seeds[seed_index]);
    NEXUS_PROGRAM_ASSERT_ALWAYS(first._initialized && second._initialized && first.kind == BNGK_SIMPLEX && second.kind == BNGK_SIMPLEX,
                                "Simplex initialization did not select its kind");
    nexus_memory_bytes_clear(seen, NEXUS_SIZEOF(seen));

    for (entry_index = 0; entry_index < 256U; entry_index++) {
      NEXUS_PROGRAM_ASSERT_ALWAYS(seen[first._permutation_table[entry_index]] == 0, "Simplex permutation contains a duplicate");
      seen[first._permutation_table[entry_index]] = 1U;
      NEXUS_PROGRAM_ASSERT_ALWAYS(first._permutation_table[entry_index] == second._permutation_table[entry_index],
                                  "Simplex permutation replay changed");
    }

    NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_noise_simplex_generate(&first, 0.0, 0.0, 0.0) == 0.0, "Simplex origin must be zero");

    for (point_index = 0; point_index < NEXUS_ARRAY_SIZE_ELEMENTS(points); point_index++) {
      value = blaze_noise_simplex_generate(&first, points[point_index][0], points[point_index][1], points[point_index][2]);
      NEXUS_PROGRAM_ASSERT_ALWAYS(value >= -REAL64_MAX_VAL && value <= REAL64_MAX_VAL, "Simplex sample must be finite");
      NEXUS_PROGRAM_ASSERT_ALWAYS(value ==
                                      blaze_noise_simplex_generate(&second, points[point_index][0], points[point_index][1], points[point_index][2]),
                                  "Simplex seeded replay changed");

      for (axis = 0; axis < 3U; axis++) {
        shifted_point[0] = points[point_index][0];
        shifted_point[1] = points[point_index][1];
        shifted_point[2] = points[point_index][2];
        shifted_point[axis] -= 768.0;
        shifted = blaze_noise_simplex_generate(&first, shifted_point[0], shifted_point[1], shifted_point[2]);
        NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_fabsf64(value - shifted) < 2.0e-11, "Simplex Cartesian period is incorrect");
      }
    }

    value = blaze_noise_simplex_generate(&first, REAL64_MAX_VAL, -REAL64_MAX_VAL, REAL64_MAX_VAL);
    NEXUS_PROGRAM_ASSERT_ALWAYS(value >= -REAL64_MAX_VAL && value <= REAL64_MAX_VAL, "Extreme Simplex coordinates must remain finite");
    value = blaze_noise_simplex_generate(&first, -REAL64_MIN_VAL, 0.3125, 0.6875);
    NEXUS_PROGRAM_ASSERT_ALWAYS(value >= -REAL64_MAX_VAL && value <= REAL64_MAX_VAL, "Near-zero negative Simplex coordinates must remain finite");
  }

  for (entry_index = 0; entry_index < 256U; entry_index++) {
    first._permutation_table[entry_index] = (uint8)entry_index;
  }

  for (point_index = 0; point_index < NEXUS_ARRAY_SIZE_ELEMENTS(order_fixtures); point_index++) {
    value = blaze_noise_simplex_generate(&first, order_fixtures[point_index][0], order_fixtures[point_index][1], order_fixtures[point_index][2]);
    NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_fabsf64(value - order_fixtures[point_index][3]) < 2.0e-12,
                                "Simplex differs from an analytic four-corner fixture");
  }
}

static void b_noise_test_value(void) {
  static const uint64 seeds[]              = {0U, 1U, 42U, UINT64_MAX_VAL};
  static const real64 points[][3]          = {{0.3125, 0.4375, 0.6875}, {-0.3125, -1.4375, -256.6875}, {255.875, 256.25, -255.625}};
  static const real64 reference_offsets[3] = {0.3125, 0.4375, 0.6875};
  BNoiseGenerator     first;
  BNoiseGenerator     second;
  uint8               seen[256];
  uint_large          seed_index;
  uint_large          point_index;
  uint32              entry_index;
  uint32              axis;
  uint32              corner_index;
  uint32              corner_x;
  uint32              corner_y;
  uint32              corner_z;
  int32               lattice_x;
  int32               lattice_y;
  int32               lattice_z;
  uint8               corner_hash;
  real64              value;
  real64              expected;
  real64              shifted_point[3];
  real64              shifted;
  real64              reference_fades[3];
  real64              offset;
  real64              offset_squared;
  real64              offset_cubed;
  real64              weight_x;
  real64              weight_y;
  real64              weight_z;

  for (seed_index = 0; seed_index < NEXUS_ARRAY_SIZE_ELEMENTS(seeds); seed_index++) {
    /* Exercise a real kind transition, without reading inactive union data. */
    blaze_noise_simplex_initialize(&first, seeds[seed_index]);
    blaze_noise_value_initialize(&first, seeds[seed_index]);
    blaze_noise_value_initialize(&second, seeds[seed_index]);
    NEXUS_PROGRAM_ASSERT_ALWAYS(first._initialized && second._initialized && first.kind == BNGK_VALUE && second.kind == BNGK_VALUE,
                                "Value initialization did not select its union data");
    nexus_memory_bytes_clear(seen, NEXUS_SIZEOF(seen));

    for (entry_index = 0; entry_index < 256U; entry_index++) {
      NEXUS_PROGRAM_ASSERT_ALWAYS(seen[first._permutation_table[entry_index]] == 0, "Value permutation contains a duplicate");
      seen[first._permutation_table[entry_index]] = 1U;
      NEXUS_PROGRAM_ASSERT_ALWAYS(first._permutation_table[entry_index] == second._permutation_table[entry_index],
                                  "Value permutation replay changed");
      value = first._noise_generator_data._value._value_table[entry_index];
      NEXUS_PROGRAM_ASSERT_ALWAYS(value >= -1.0 && value < 1.0, "Value lattice scalar is outside its initialization range");
      NEXUS_PROGRAM_ASSERT_ALWAYS(value == second._noise_generator_data._value._value_table[entry_index], "Value table replay changed");
    }

    for (lattice_x = -2; lattice_x <= 2; lattice_x++) {
      for (lattice_y = -2; lattice_y <= 2; lattice_y++) {
        for (lattice_z = -2; lattice_z <= 2; lattice_z++) {
          corner_hash = first._permutation_table[(uint32)lattice_x & 255U];
          corner_hash = first._permutation_table[(corner_hash + (uint32)lattice_y) & 255U];
          corner_hash = first._permutation_table[(corner_hash + (uint32)lattice_z) & 255U];
          expected    = first._noise_generator_data._value._value_table[corner_hash];
          value       = blaze_noise_value_generate(&first, (real64)lattice_x, (real64)lattice_y, (real64)lattice_z);
          NEXUS_PROGRAM_ASSERT_ALWAYS(value == expected, "Value lattice sample differs from its stored scalar");
        }
      }
    }

    for (point_index = 0; point_index < NEXUS_ARRAY_SIZE_ELEMENTS(points); point_index++) {
      value = blaze_noise_value_generate(&first, points[point_index][0], points[point_index][1], points[point_index][2]);
      NEXUS_PROGRAM_ASSERT_ALWAYS(value >= -1.0 - 1.0e-12 && value <= 1.0 + 1.0e-12, "Value sample must stay within its scalar range");
      NEXUS_PROGRAM_ASSERT_ALWAYS(value ==
                                      blaze_noise_value_generate(&second, points[point_index][0], points[point_index][1], points[point_index][2]),
                                  "Value seeded replay changed");

      for (axis = 0; axis < 3U; axis++) {
        shifted_point[0] = points[point_index][0];
        shifted_point[1] = points[point_index][1];
        shifted_point[2] = points[point_index][2];
        shifted_point[axis] += 256.0;
        shifted = blaze_noise_value_generate(&first, shifted_point[0], shifted_point[1], shifted_point[2]);
        NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_fabsf64(value - shifted) < 1.0e-12, "Value Cartesian period is incorrect");
      }
    }

    /* Independent tensor-product sum instead of seven sequential lerps. */
    for (axis = 0; axis < 3U; axis++) {
      offset                = reference_offsets[axis];
      offset_squared        = offset * offset;
      offset_cubed          = offset_squared * offset;
      reference_fades[axis] = (6.0 * offset_cubed * offset_squared) - (15.0 * offset_squared * offset_squared) + (10.0 * offset_cubed);
    }

    expected = 0.0;

    for (corner_index = 0; corner_index < 8U; corner_index++) {
      corner_x    = (corner_index >> 2U) & 1U;
      corner_y    = (corner_index >> 1U) & 1U;
      corner_z    = corner_index & 1U;
      corner_hash = first._permutation_table[corner_x];
      corner_hash = first._permutation_table[(corner_hash + corner_y) & 255U];
      corner_hash = first._permutation_table[(corner_hash + corner_z) & 255U];
      weight_x    = corner_x != 0 ? reference_fades[0] : 1.0 - reference_fades[0];
      weight_y    = corner_y != 0 ? reference_fades[1] : 1.0 - reference_fades[1];
      weight_z    = corner_z != 0 ? reference_fades[2] : 1.0 - reference_fades[2];
      expected += first._noise_generator_data._value._value_table[corner_hash] * weight_x * weight_y * weight_z;
    }

    value = blaze_noise_value_generate(&first, reference_offsets[0], reference_offsets[1], reference_offsets[2]);
    NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_fabsf64(value - expected) < 2.0e-12, "Value differs from the eight-corner weighted reference");
    value = blaze_noise_value_generate(&first, REAL64_MAX_VAL, -REAL64_MAX_VAL, REAL64_MAX_VAL);
    NEXUS_PROGRAM_ASSERT_ALWAYS(value == blaze_noise_value_generate(&first, 0.0, 0.0, 0.0), "Extreme value lattice coordinates must remain defined");
    value = blaze_noise_value_generate(&first, -REAL64_MIN_VAL, 0.3125, 0.6875);
    NEXUS_PROGRAM_ASSERT_ALWAYS(value >= -1.0 - 1.0e-12 && value <= 1.0 + 1.0e-12, "Near-zero negative value coordinates must remain finite");
    b_noise_test_boundaries(&first, blaze_noise_value_generate, TRUE);
  }

  for (entry_index = 0; entry_index < 256U; entry_index++) {
    first._noise_generator_data._value._value_table[entry_index] = 0.625;
  }

  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_noise_value_generate(&first, -0.3125, 1.4375, 256.6875) == 0.625,
                              "A constant value table must produce constant noise");
}

static real64 b_noise_test_voronoi_weighted_distance(real64 displacement_x, real64 displacement_y, real64 displacement_z, void *user_data) {
  const real64 *weights;

  weights = (const real64 *)user_data;

  return (weights[0] * blaze_numerics_fabsf64(displacement_x)) + (weights[1] * blaze_numerics_fabsf64(displacement_y)) +
         (weights[2] * blaze_numerics_fabsf64(displacement_z));
}

static real64 b_noise_test_voronoi_zero_bound(real64 minimum_x, real64 minimum_y, real64 minimum_z, void *user_data) {
  (void)minimum_x;
  (void)minimum_y;
  (void)minimum_z;
  (void)user_data;

  return 0.0;
}

static real64 b_noise_test_voronoi_invalid_distance(real64 displacement_x, real64 displacement_y, real64 displacement_z, void *user_data) {
  (void)displacement_x;
  (void)displacement_y;
  (void)displacement_z;
  (void)user_data;

  return -1.0;
}

/* Forwarding callers wrap a failure in markers, so the originating code sits along the causal chain. */
static boolean b_noise_test_error_contains(const NexusError *error, NexusErrorCode code) {
  while (error != NULL) {
    if (error->code == code) {
      return TRUE;
    }

    error = error->contained_error;
  }

  return FALSE;
}

typedef BNoiseVoronoiFeature BNoiseTestVoronoiRanks[BLAZE_NOISE_VORONOI_RANK_MAX];

/* Exhaustive cube traversal, no shell bounds or pruning; ranks every metric at once. */
static void b_noise_test_voronoi_reference(const BNoiseGenerator *generator, real64 x, real64 y, real64 z,
                                           BNoiseTestVoronoiRanks expected[BNDM_COUNT + 1]) {
  real64               floor_coordinates[3];
  real64               fractions[3];
  real64               random_offsets[3];
  real64               displacements[3];
  real64               distances[BNDM_COUNT + 1];
  real64               jitter;
  real64               count_draw;
  real64               absolute_x;
  real64               absolute_y;
  real64               absolute_z;
  int64                cell[3];
  int32                offsets[3];
  uint32               found_counts[BNDM_COUNT + 1];
  uint32               method;
  uint32               axis;
  uint32               byte_index;
  uint32               point_count;
  uint32               point_index;
  uint32               slot;
  uint8                key[24];
  uint64               coordinate_word;
  uint64               cell_seed;
  BNoiseVoronoiFeature candidate;
  NexusRandomGenerator random_generator;
  NexusError          *error;

  floor_coordinates[0] = blaze_numerics_floorf64(x);
  floor_coordinates[1] = blaze_numerics_floorf64(y);
  floor_coordinates[2] = blaze_numerics_floorf64(z);
  fractions[0]         = x - floor_coordinates[0];
  fractions[1]         = y - floor_coordinates[1];
  fractions[2]         = z - floor_coordinates[2];
  jitter               = generator->kind == BNGK_VORONOI ? generator->_noise_generator_data._voronoi._jitter : 1.0;
  nexus_memory_bytes_clear(expected, NEXUS_SIZEOF(BNoiseTestVoronoiRanks) * (uint_large)(BNDM_COUNT + 1));

  for (method = 0; method <= (uint32)BNDM_COUNT; method++) {
    found_counts[method] = 0U;
  }

  /* Radius seven covers rank eight of the weighted metric as well as every built-in norm. */
  for (offsets[0] = -7; offsets[0] <= 7; offsets[0]++) {
    for (offsets[1] = -7; offsets[1] <= 7; offsets[1]++) {
      for (offsets[2] = -7; offsets[2] <= 7; offsets[2]++) {
        for (axis = 0; axis < 3U; axis++) {
          cell[axis]      = (int64)floor_coordinates[axis] + offsets[axis];
          coordinate_word = (uint64)cell[axis];

          for (byte_index = 0; byte_index < 8U; byte_index++) {
            key[(axis * 8U) + byte_index] = (uint8)(coordinate_word & 255U);
            coordinate_word >>= 8U;
          }
        }

        cell_seed = nexus_hash_xxh3_64_seeded(key, NEXUS_SIZEOF(key), generator->_noise_generator_data._voronoi._seed);
        nexus_random_generator_initialize_splitmix64(&random_generator, cell_seed);
        point_count = 1U;

        if (generator->kind == BNGK_VORONOI_ORIGINAL) {
          error = nexus_random_generator_real64_get(&random_generator, &count_draw);
          NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "Reference count draw failed");

          for (point_index = 0; point_index < 8U; point_index++) {
            if (count_draw < generator->_noise_generator_data._voronoi._count_cdf[point_index]) {
              break;
            }

            point_count++;
          }
        }

        for (point_index = 0; point_index < point_count; point_index++) {
          for (axis = 0; axis < 3U; axis++) {
            error = nexus_random_generator_real64_get(&random_generator, &random_offsets[axis]);
            NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "Reference offset draw failed");
            displacements[axis] = ((real64)offsets[axis] + (0.5 + (jitter * (random_offsets[axis] - 0.5)))) - fractions[axis];
          }

          error = nexus_random_generator_uint64_get(&random_generator, &candidate.identifier);
          NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "Reference identifier draw failed");
          candidate.displacement            = blaze_vector3f64_make(displacements[0], displacements[1], displacements[2]);
          absolute_x                        = blaze_numerics_fabsf64(displacements[0]);
          absolute_y                        = blaze_numerics_fabsf64(displacements[1]);
          absolute_z                        = blaze_numerics_fabsf64(displacements[2]);
          distances[BNDM_SQUARED_EUCLIDEAN] = blaze_vector3f64_dot(candidate.displacement, candidate.displacement);
          distances[BNDM_EUCLIDEAN]         = blaze_numerics_sqrtf64(distances[BNDM_SQUARED_EUCLIDEAN]);
          distances[BNDM_MANHATTAN]         = absolute_x + absolute_y + absolute_z;
          distances[BNDM_CHEBYSHEV]         = absolute_x > absolute_y ? absolute_x : absolute_y;
          distances[BNDM_CHEBYSHEV]         = distances[BNDM_CHEBYSHEV] > absolute_z ? distances[BNDM_CHEBYSHEV] : absolute_z;
          distances[BNDM_MINKOWSKI]         = blaze_numerics_powf64(
              (absolute_x * absolute_x * absolute_x) + (absolute_y * absolute_y * absolute_y) + (absolute_z * absolute_z * absolute_z), 1.0 / 3.0);
          distances[BNDM_COUNT] = (2.0 * absolute_x) + (3.0 * absolute_y) + (4.0 * absolute_z);

          for (method = 0; method <= (uint32)BNDM_COUNT; method++) {
            candidate.distance = distances[method];
            slot               = found_counts[method];

            if (slot == BLAZE_NOISE_VORONOI_RANK_MAX) {
              if (!(candidate.distance < expected[method][slot - 1U].distance)) {
                continue;
              }

              slot--;
            } else {
              found_counts[method]++;
            }

            while (slot > 0U && candidate.distance < expected[method][slot - 1U].distance) {
              expected[method][slot] = expected[method][slot - 1U];
              slot--;
            }

            expected[method][slot] = candidate;
          }
        }
      }
    }
  }
}

/* Identifiers are skipped for a regular grid, where equal distances make the tie order significant. */
static void b_noise_test_voronoi_match(const BNoiseVoronoiFeature *actual, const BNoiseVoronoiFeature *expected, uint32 feature_count,
                                       boolean compare_identifiers) {
  uint32 rank;

  for (rank = 0; rank < feature_count; rank++) {
    NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_fabsf64(actual[rank].distance - expected[rank].distance) < 2.0e-12,
                                "Pruned Voronoi search differs from the exhaustive reference");
    NEXUS_PROGRAM_ASSERT_ALWAYS(rank == 0U || actual[rank - 1U].distance <= actual[rank].distance, "Voronoi distances are not ordered");

    if (compare_identifiers) {
      NEXUS_PROGRAM_ASSERT_ALWAYS(actual[rank].identifier == expected[rank].identifier,
                                  "Voronoi feature identifiers differ from the exhaustive reference");
    }
  }
}

static void b_noise_test_voronoi_search(const BNoiseGenerator *generator, boolean compare_identifiers) {
  static const real64    points[][3] = {{0.3125, 0.4375, 0.6875}, {-0.25, -1.5625, 2.75}, {255.875, 256.1875, -255.625}};
  static const uint32    counts[]    = {1U, 2U, 3U, BLAZE_NOISE_VORONOI_RANK_MAX};
  real64                 weights[3]  = {2.0, 3.0, 4.0};
  BNoiseTestVoronoiRanks expected[BNDM_COUNT + 1];
  BNoiseTestVoronoiRanks actual;
  NexusError            *error;
  uint32                 method;
  uint_large             point_index;
  uint_large             count_index;

  for (point_index = 0; point_index < NEXUS_ARRAY_SIZE_ELEMENTS(points); point_index++) {
    b_noise_test_voronoi_reference(generator, points[point_index][0], points[point_index][1], points[point_index][2], expected);

    for (count_index = 0; count_index < NEXUS_ARRAY_SIZE_ELEMENTS(counts); count_index++) {
      for (method = 0; method < (uint32)BNDM_COUNT; method++) {
        error = blaze_noise_voronoi_generate(generator, points[point_index][0], points[point_index][1], points[point_index][2],
                                             (BNoiseDistanceMethod)method, 3.0, counts[count_index], actual);
        NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "Built-in Voronoi search failed");
        b_noise_test_voronoi_match(actual, expected[method], counts[count_index], compare_identifiers);
      }

      error = blaze_noise_voronoi_generate_custom(generator, points[point_index][0], points[point_index][1], points[point_index][2],
                                                  b_noise_test_voronoi_weighted_distance, b_noise_test_voronoi_weighted_distance, weights, 10U,
                                                  counts[count_index], actual);
      NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "Custom Voronoi search failed");
      b_noise_test_voronoi_match(actual, expected[BNDM_COUNT], counts[count_index], compare_identifiers);
    }
  }
}

static void b_noise_test_voronoi(void) {
  static const uint64    seeds[]    = {0U, UINT64_MAX_VAL};
  static const real64    jitters[]  = {1.0, 0.5, 0.0};
  real64                 weights[3] = {2.0, 3.0, 4.0};
  BNoiseGenerator        generator;
  BNoiseTestVoronoiRanks actual;
  BNoiseTestVoronoiRanks replay;
  NexusError            *error;
  uint32                 count_index;
  uint32                 rank;
  uint32                 other_rank;
  uint_large             seed_index;
  uint_large             jitter_index;

  for (seed_index = 0; seed_index < NEXUS_ARRAY_SIZE_ELEMENTS(seeds); seed_index++) {
    for (jitter_index = 0; jitter_index < NEXUS_ARRAY_SIZE_ELEMENTS(jitters); jitter_index++) {
      blaze_noise_voronoi_initialize(&generator, seeds[seed_index]);
      NEXUS_PROGRAM_ASSERT_ALWAYS(generator.kind == BNGK_VORONOI && generator._initialized, "Simple Voronoi initialization failed");
      error = blaze_noise_voronoi_jitter_set(&generator, jitters[jitter_index]);
      NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "A jitter in range was rejected");
      b_noise_test_voronoi_search(&generator, jitters[jitter_index] > 0.0);
    }

    error = blaze_noise_voronoi_original_initialize(&generator, seeds[seed_index], 3.0);
    NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "Original Voronoi initialization failed");
    NEXUS_PROGRAM_ASSERT_ALWAYS(generator.kind == BNGK_VORONOI_ORIGINAL && generator._initialized, "Original Voronoi kind is incorrect");
    NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_fabsf64(generator._noise_generator_data._voronoi._count_cdf[0] - (4.0 * blaze_numerics_expf64(-3.0))) <
                                    1.0e-14,
                                "Poisson zero/one probabilities were not folded together");

    for (count_index = 1U; count_index < 8U; count_index++) {
      NEXUS_PROGRAM_ASSERT_ALWAYS(generator._noise_generator_data._voronoi._count_cdf[count_index] >=
                                          generator._noise_generator_data._voronoi._count_cdf[count_index - 1U] &&
                                      generator._noise_generator_data._voronoi._count_cdf[count_index] < 1.0,
                                  "Clamped Poisson CDF is invalid");
    }

    b_noise_test_voronoi_search(&generator, TRUE);
  }

  /* Features sharing a cell must not receive related identifiers. */
  error = blaze_noise_voronoi_generate(&generator, 0.3125, -0.4375, 0.6875, BNDM_EUCLIDEAN, 2.0, BLAZE_NOISE_VORONOI_RANK_MAX, actual);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "Original Voronoi identifier sample failed");

  for (rank = 0; rank < BLAZE_NOISE_VORONOI_RANK_MAX; rank++) {
    for (other_rank = rank + 1U; other_rank < BLAZE_NOISE_VORONOI_RANK_MAX; other_rank++) {
      NEXUS_PROGRAM_ASSERT_ALWAYS((actual[rank].identifier >> 32U) != (actual[other_rank].identifier >> 32U),
                                  "Voronoi identifiers are not independent in their high bits");
    }
  }

  error = blaze_noise_voronoi_generate(&generator, -1.0 - 1.0e-6, 0.3125, -0.6875, BNDM_EUCLIDEAN, 2.0, 2U, actual);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "Voronoi left boundary sample failed");
  error = blaze_noise_voronoi_generate(&generator, -1.0 + 1.0e-6, 0.3125, -0.6875, BNDM_EUCLIDEAN, 2.0, 2U, replay);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS &&
                                  blaze_numerics_fabsf64(actual[0].distance - replay[0].distance) <= 2.1e-6 &&
                                  blaze_numerics_fabsf64(actual[1].distance - replay[1].distance) <= 2.1e-6,
                              "Voronoi distances jump across a negative cell boundary");

  error = blaze_noise_voronoi_generate(&generator, 0.3125, -0.4375, 0.6875, BNDM_MANHATTAN, 2.0, 2U, actual);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "Manhattan sample failed");
  error = blaze_noise_voronoi_generate(&generator, 0.3125, -0.4375, 0.6875, BNDM_MINKOWSKI, 1.0, 2U, replay);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS &&
                                  blaze_numerics_fabsf64(actual[0].distance - replay[0].distance) < 1.0e-12 &&
                                  blaze_numerics_fabsf64(actual[1].distance - replay[1].distance) < 1.0e-12,
                              "Minkowski p=1 differs from Manhattan");
  error = blaze_noise_voronoi_generate(&generator, 0.3125, -0.4375, 0.6875, BNDM_CHEBYSHEV, 2.0, 2U, actual);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "Chebyshev sample failed");
  error = blaze_noise_voronoi_generate(&generator, 0.3125, -0.4375, 0.6875, BNDM_MINKOWSKI, REAL64_MAX_VAL, 2U, replay);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && actual[0].distance == replay[0].distance &&
                                  actual[1].distance == replay[1].distance,
                              "Very large Minkowski exponent should approach Chebyshev without overflow");

  actual[0].distance = 123.0;
  error              = blaze_noise_voronoi_original_initialize(&generator, 7U, 0.0);
  NEXUS_PROGRAM_ASSERT_ALWAYS(b_noise_test_error_contains(error, GLOBAL_BLAZE_ERROR_NOISE_INVALID_DENSITY) &&
                                  generator.kind == BNGK_VORONOI_ORIGINAL && generator._noise_generator_data._voronoi._seed == UINT64_MAX_VAL,
                              "Invalid Poisson density changed generator state");
  error = blaze_noise_voronoi_generate(&generator, 0.0, 0.0, 0.0, BNDM_COUNT, 2.0, 1U, actual);
  NEXUS_PROGRAM_ASSERT_ALWAYS(b_noise_test_error_contains(error, GLOBAL_BLAZE_ERROR_NOISE_INVALID_DISTANCE), "Invalid metric must fail");
  error = blaze_noise_voronoi_generate(&generator, 0.0, 0.0, 0.0, BNDM_MINKOWSKI, 0.5, 1U, actual);
  NEXUS_PROGRAM_ASSERT_ALWAYS(b_noise_test_error_contains(error, GLOBAL_BLAZE_ERROR_NOISE_INVALID_DISTANCE),
                              "Minkowski exponent below one must fail");
  error = blaze_noise_voronoi_generate(&generator, 0.0, 0.0, 0.0, BNDM_EUCLIDEAN, 2.0, 0U, actual);
  NEXUS_PROGRAM_ASSERT_ALWAYS(b_noise_test_error_contains(error, GLOBAL_BLAZE_ERROR_NOISE_INVALID_FEATURE_COUNT), "Zero features must fail");
  error = blaze_noise_voronoi_generate(&generator, 0.0, 0.0, 0.0, BNDM_EUCLIDEAN, 2.0, BLAZE_NOISE_VORONOI_RANK_MAX + 1U, actual);
  NEXUS_PROGRAM_ASSERT_ALWAYS(b_noise_test_error_contains(error, GLOBAL_BLAZE_ERROR_NOISE_INVALID_FEATURE_COUNT), "Too many features must fail");
  error = blaze_noise_voronoi_generate(&generator, REAL64_MAX_VAL, 0.0, 0.0, BNDM_EUCLIDEAN, 2.0, 1U, actual);
  NEXUS_PROGRAM_ASSERT_ALWAYS(b_noise_test_error_contains(error, GLOBAL_BLAZE_ERROR_NOISE_COORDINATE_RANGE),
                              "Out-of-range Voronoi coordinate must fail");
  error = blaze_noise_voronoi_generate(&generator, -9223372036854775808.0, 0.0, 0.0, BNDM_EUCLIDEAN, 2.0, 1U, actual);
  NEXUS_PROGRAM_ASSERT_ALWAYS(b_noise_test_error_contains(error, GLOBAL_BLAZE_ERROR_NOISE_COORDINATE_RANGE),
                              "Search margin must protect signed cell addition");
  error = blaze_noise_voronoi_generate_custom(&generator, 0.0, 0.0, 0.0, b_noise_test_voronoi_weighted_distance,
                                              b_noise_test_voronoi_weighted_distance, weights, 0U, 1U, actual);
  NEXUS_PROGRAM_ASSERT_ALWAYS(b_noise_test_error_contains(error, GLOBAL_BLAZE_ERROR_NOISE_INVALID_SEARCH_LIMIT), "Zero search radius must fail");
  error = blaze_noise_voronoi_generate_custom(&generator, 0.0, 0.0, 0.0, b_noise_test_voronoi_invalid_distance,
                                              b_noise_test_voronoi_weighted_distance, weights, 2U, 2U, actual);
  NEXUS_PROGRAM_ASSERT_ALWAYS(b_noise_test_error_contains(error, GLOBAL_BLAZE_ERROR_NOISE_INVALID_DISTANCE_RESULT),
                              "Negative custom distance must fail");
  error = blaze_noise_voronoi_generate_custom(&generator, 0.0, 0.0, 0.0, b_noise_test_voronoi_weighted_distance,
                                              b_noise_test_voronoi_invalid_distance, weights, 2U, 2U, actual);
  NEXUS_PROGRAM_ASSERT_ALWAYS(b_noise_test_error_contains(error, GLOBAL_BLAZE_ERROR_NOISE_INVALID_DISTANCE_RESULT),
                              "Negative custom bound must fail");
  error = blaze_noise_voronoi_generate_custom(&generator, 0.0, 0.0, 0.0, b_noise_test_voronoi_weighted_distance, b_noise_test_voronoi_zero_bound,
                                              weights, 1U, 2U, actual);
  NEXUS_PROGRAM_ASSERT_ALWAYS(b_noise_test_error_contains(error, GLOBAL_BLAZE_ERROR_NOISE_SEARCH_LIMIT) && actual[0].distance == 123.0,
                              "Unproven custom search must fail without publishing a partial result");

  error = blaze_noise_voronoi_original_initialize(&generator, 7U, REAL64_MAX_VAL);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && generator._noise_generator_data._voronoi._count_cdf[7] == 0.0,
                              "Extreme Poisson mean must clamp to nine features without overflow");
  error = blaze_noise_voronoi_generate(&generator, -0.25, 0.5, -0.75, BNDM_EUCLIDEAN, 2.0, 2U, actual);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && actual[0].distance <= actual[1].distance,
                              "Dense clamped-Poisson sampling failed");
}

static void b_noise_test_voronoi_jitter(void) {
  BNoiseGenerator      generator;
  BNoiseVoronoiFeature nearest;
  NexusError          *error;

  blaze_noise_voronoi_initialize(&generator, 11U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(generator._noise_generator_data._voronoi._jitter == 1.0, "Initialization must use full jitter");
  error = blaze_noise_voronoi_jitter_set(&generator, 0.0);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "Zero jitter was rejected");
  error = blaze_noise_voronoi_generate(&generator, -2.6875, 4.1875, 0.5625, BNDM_EUCLIDEAN, 2.0, 1U, &nearest);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && nearest.displacement.x == 0.1875 && nearest.displacement.y == 0.3125 &&
                                  nearest.displacement.z == -0.0625,
                              "Zero jitter must place the nearest feature at the containing cell center");

  error = blaze_noise_voronoi_jitter_set(&generator, -0.1);
  NEXUS_PROGRAM_ASSERT_ALWAYS(b_noise_test_error_contains(error, GLOBAL_BLAZE_ERROR_NOISE_INVALID_JITTER), "Negative jitter must fail");
  error = blaze_noise_voronoi_jitter_set(&generator, 1.5);
  NEXUS_PROGRAM_ASSERT_ALWAYS(b_noise_test_error_contains(error, GLOBAL_BLAZE_ERROR_NOISE_INVALID_JITTER), "Jitter above one must fail");
  NEXUS_PROGRAM_ASSERT_ALWAYS(generator._noise_generator_data._voronoi._jitter == 0.0, "Rejected jitter changed generator state");
}

/* Zero jitter puts every feature at its cell center, so sampling a center names that cell's feature. */
static uint64 b_noise_test_voronoi_cell_identifier(const BNoiseGenerator *generator, const int32 cell[3]) {
  BNoiseVoronoiFeature nearest;
  NexusError          *error;

  error =
      blaze_noise_voronoi_generate(generator, (real64)cell[0] + 0.5, (real64)cell[1] + 0.5, (real64)cell[2] + 0.5, BNDM_EUCLIDEAN, 2.0, 1U, &nearest);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && nearest.distance == 0.0, "A cell center must find its own feature");

  return nearest.identifier;
}

static void b_noise_test_voronoi_ranks_match(const BNoiseGenerator *generator, const BNoiseVoronoiFeature *features, const int32 cells[][3],
                                             uint32 feature_count) {
  uint32 rank;

  for (rank = 0U; rank < feature_count; rank++) {
    NEXUS_PROGRAM_ASSERT_ALWAYS(features[rank].identifier == b_noise_test_voronoi_cell_identifier(generator, cells[rank]),
                                "Equal Voronoi distances left canonical order");
  }
}

/*
Equal distances rank by shell, then by lexicographic cell offset, whatever order the search visits cells in. With zero
jitter a lattice corner is equidistant from eight cells, and a cell center ties whole rings of neighbours.
*/
static void b_noise_test_voronoi_ties(void) {
  static const int32 corner_cells[8][3] = {{0, 0, 0}, {-1, -1, -1}, {-1, -1, 0}, {-1, 0, -1}, {-1, 0, 0}, {0, -1, -1}, {0, -1, 0}, {0, 0, -1}};
  /* The center, its six face neighbours, then the first edge neighbour; Manhattan edges also tie with the next shell. */
  static const int32 ring_cells[8][3] = {{0, 0, 0}, {-1, 0, 0}, {0, -1, 0}, {0, 0, -1}, {0, 0, 1}, {0, 1, 0}, {1, 0, 0}, {-1, -1, 0}};
  /* Under Chebyshev every one of the 26 neighbours ties, edges and corners included. */
  static const int32   cube_cells[8][3] = {{0, 0, 0}, {-1, -1, -1}, {-1, -1, 0}, {-1, -1, 1}, {-1, 0, -1}, {-1, 0, 0}, {-1, 0, 1}, {-1, 1, -1}};
  static const real64  exponents[2]     = {1.5, 3.0};
  real64               weights[3]       = {1.0, 1.0, 1.0};
  BNoiseGenerator      generator;
  BNoiseVoronoiFeature features[BLAZE_NOISE_VORONOI_RANK_MAX];
  NexusError          *error;
  uint32               method;
  uint32               exponent_index;
  uint32               feature_count;

  blaze_noise_voronoi_initialize(&generator, 23U);
  error = blaze_noise_voronoi_jitter_set(&generator, 0.0);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "Zero jitter was rejected");

  for (feature_count = 1U; feature_count <= BLAZE_NOISE_VORONOI_RANK_MAX; feature_count++) {
    for (method = 0U; method < (uint32)BNDM_COUNT; method++) {
      for (exponent_index = 0U; exponent_index < 2U; exponent_index++) {
        error =
            blaze_noise_voronoi_generate(&generator, 0.0, 0.0, 0.0, (BNoiseDistanceMethod)method, exponents[exponent_index], feature_count, features);
        NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "Corner tie search failed");
        b_noise_test_voronoi_ranks_match(&generator, features, corner_cells, feature_count);
        error =
            blaze_noise_voronoi_generate(&generator, 0.5, 0.5, 0.5, (BNoiseDistanceMethod)method, exponents[exponent_index], feature_count, features);
        NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "Center tie search failed");
        b_noise_test_voronoi_ranks_match(&generator, features, method == (uint32)BNDM_CHEBYSHEV ? cube_cells : ring_cells, feature_count);
      }
    }

    error = blaze_noise_voronoi_generate_custom(&generator, 0.5, 0.5, 0.5, b_noise_test_voronoi_weighted_distance,
                                                b_noise_test_voronoi_weighted_distance, weights, 5U, feature_count, features);
    NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "Custom tie search failed");
    b_noise_test_voronoi_ranks_match(&generator, features, ring_cells, feature_count);
  }
}

static void b_noise_test_value_interpolation(void) {
  static const real64 offsets[3] = {0.25, 0.75, 0.375};
  BNoiseGenerator     generator;
  NexusError         *error;
  real64              weights[3];
  real64              offset;
  real64              expected;
  real64              term;
  uint32              mode;
  uint32              axis;
  uint32              corner;

  blaze_noise_value_initialize(&generator, 42U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(generator._noise_generator_data._value._interpolation == BNI_QUINTIC, "Value noise must default to quintic");

  for (mode = 0; mode < (uint32)BNI_COUNT; mode++) {
    error = blaze_noise_value_interpolation_set(&generator, (BNoiseInterpolation)mode);
    NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "A known interpolation was rejected");

    for (axis = 0; axis < 3U; axis++) {
      offset = offsets[axis];

      if (mode == (uint32)BNI_LINEAR) {
        weights[axis] = offset;
      } else if (mode == (uint32)BNI_CUBIC) {
        weights[axis] = (3.0 * offset * offset) - (2.0 * offset * offset * offset);
      } else {
        weights[axis] =
            (6.0 * offset * offset * offset * offset * offset) - (15.0 * offset * offset * offset * offset) + (10.0 * offset * offset * offset);
      }
    }

    expected = 0.0;

    /* Integer samples return the stored corner whatever the interpolation. */
    for (corner = 0; corner < 8U; corner++) {
      term = blaze_noise_value_generate(&generator, 2.0 + (real64)(corner & 1U), 3.0 + (real64)((corner >> 1U) & 1U),
                                        4.0 + (real64)((corner >> 2U) & 1U));
      term *= (corner & 1U) != 0U ? weights[0] : 1.0 - weights[0];
      term *= (corner & 2U) != 0U ? weights[1] : 1.0 - weights[1];
      term *= (corner & 4U) != 0U ? weights[2] : 1.0 - weights[2];
      expected += term;
    }

    NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_fabsf64(blaze_noise_value_generate(&generator, 2.25, 3.75, 4.375) - expected) < 1.0e-12,
                                "Value interpolation differs from the weighted-corner reference");
  }

  error = blaze_noise_value_interpolation_set(&generator, BNI_COUNT);
  NEXUS_PROGRAM_ASSERT_ALWAYS(b_noise_test_error_contains(error, GLOBAL_BLAZE_ERROR_NOISE_INVALID_INTERPOLATION) &&
                                  generator._noise_generator_data._value._interpolation == BNI_QUINTIC,
                              "An unknown interpolation must fail without changing state");
}

static void b_noise_test_period_field(BNoiseGenerator *generator, BNoiseTestSampleFunction *sample) {
  static const real64 points[][3] = {{0.3125, 0.4375, 0.6875}, {-9.25, 13.5625, -0.8125}, {3.9375, 4.0625, 6.5}};
  NexusError         *error;
  real64              reference;
  real64              before;
  uint_large          point_index;

  before = sample(generator, -9.25, 513.5625, 0.8125);
  error  = blaze_noise_period_set(generator, 256U, 256U, 256U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && sample(generator, -9.25, 513.5625, 0.8125) == before,
                              "The default period must be 256");
  error = blaze_noise_period_set(generator, 4U, 5U, 7U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "A period in range was rejected");

  for (point_index = 0; point_index < NEXUS_ARRAY_SIZE_ELEMENTS(points); point_index++) {
    reference = sample(generator, points[point_index][0], points[point_index][1], points[point_index][2]);
    NEXUS_PROGRAM_ASSERT_ALWAYS(
        blaze_numerics_fabsf64(sample(generator, points[point_index][0] + 4.0, points[point_index][1], points[point_index][2]) - reference) < 1.0e-12,
        "Noise does not tile along x");
    NEXUS_PROGRAM_ASSERT_ALWAYS(
        blaze_numerics_fabsf64(sample(generator, points[point_index][0], points[point_index][1] - 5.0, points[point_index][2]) - reference) < 1.0e-12,
        "Noise does not tile along y");
    NEXUS_PROGRAM_ASSERT_ALWAYS(
        blaze_numerics_fabsf64(sample(generator, points[point_index][0], points[point_index][1], points[point_index][2] + 7.0) - reference) < 1.0e-12,
        "Noise does not tile along z");
  }

  NEXUS_PROGRAM_ASSERT_ALWAYS(
      blaze_numerics_fabsf64(sample(generator, 4.0 - 1.0e-7, 0.3125, 0.625) - sample(generator, 4.0 + 1.0e-7, 0.3125, 0.625)) < 1.0e-5,
      "Noise jumps across the periodic seam");
  error = blaze_noise_period_set(generator, 0U, 5U, 7U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(b_noise_test_error_contains(error, GLOBAL_BLAZE_ERROR_NOISE_INVALID_PERIOD), "A zero period must fail");
  error = blaze_noise_period_set(generator, 4U, 5U, 257U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(b_noise_test_error_contains(error, GLOBAL_BLAZE_ERROR_NOISE_INVALID_PERIOD), "A period above 256 must fail");
  NEXUS_PROGRAM_ASSERT_ALWAYS(generator->_period[0] == 4U && generator->_period[1] == 5U && generator->_period[2] == 7U,
                              "A rejected period changed generator state");
}

static void b_noise_test_period(void) {
  BNoiseGenerator generator;

  blaze_noise_perlin_initialize(&generator, 5U);
  b_noise_test_period_field(&generator, blaze_noise_perlin_generate);
  blaze_noise_perlin_initialize(&generator, 5U);
  b_noise_test_period_field(&generator, blaze_noise_perlin_improved_generate);
  blaze_noise_value_initialize(&generator, 5U);
  b_noise_test_period_field(&generator, blaze_noise_value_generate);
}

/* A transparent field, x + 2y + 3z, for hand-checking layers; a non-NULL context makes it fail instead. */
static NexusError *b_noise_test_linear_sample(const void *context, real64 x, real64 y, real64 z, real64 *out_value) {
  if (context != NULL) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_NOISE_SEARCH_LIMIT, "%s", "deliberate child failure");
  }

  *out_value = x + (2.0 * y) + (3.0 * z);

  return NEXUS_PROGRAM_ERROR_SUCCESS();
}

static void b_noise_test_expect_value(BNoiseSource source, real64 x, real64 y, real64 z, real64 expected) {
  NexusError *error;
  real64      value;

  value = 0.0;
  error = blaze_noise_source_generate(source, x, y, z, &value);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && blaze_numerics_fabsf64(value - expected) < 1.0e-9,
                              "Composed noise differs from the hand-computed value");
}

static void b_noise_test_expect_failure(BNoiseSource source, real64 x, real64 y, real64 z, NexusErrorCode code) {
  NexusError *error;
  real64      value;

  value = 123.0;
  error = blaze_noise_source_generate(source, x, y, z, &value);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code != GLOBAL_NEXUS_ERROR_SUCCESS && value == 123.0, "A failed sample must not publish a value");
  NEXUS_PROGRAM_ASSERT_ALWAYS(b_noise_test_error_contains(error, code), "Composed noise reported the wrong failure");
}

static void b_noise_test_layers(void) {
  BNoiseSource     linear;
  BNoiseSource     source;
  BNoiseTransform  transform;
  BNoiseFbm        fbm;
  BNoiseTurbulence turbulence;
  BNoiseRidged     ridged;
  BNoiseDomainWarp warp;
  BVector3f64      displacement;
  real64           expected;
  real64           signals[3];

  linear = blaze_noise_source_make(b_noise_test_linear_sample, NULL);

  blaze_noise_transform_initialize(&transform, linear);
  source = blaze_noise_transform_source_make(&transform);
  b_noise_test_expect_value(source, 1.0, 2.0, 3.0, 14.0);
  transform.frequency      = 2.0;
  transform.spatial_offset = blaze_vector3f64_make(1.0, 2.0, 3.0);
  transform.amplitude      = 3.0;
  transform.bias           = -1.0;
  /* 3 * N(2p + offset) - 1 with 2p + offset = (3, 6, 9). */
  b_noise_test_expect_value(source, 1.0, 2.0, 3.0, 125.0);
  blaze_noise_transform_initialize(&transform, linear);
  transform.rotation_rows[0] = blaze_vector3f64_make(0.0, -1.0, 0.0);
  transform.rotation_rows[1] = blaze_vector3f64_make(1.0, 0.0, 0.0);
  /* A quarter turn about z maps (1, 2, 3) to (-2, 1, 3). */
  b_noise_test_expect_value(source, 1.0, 2.0, 3.0, 9.0);

  blaze_noise_fbm_initialize(&fbm, linear);
  source = blaze_noise_fbm_source_make(&fbm);
  b_noise_test_expect_value(source, 1.0, 2.0, 3.0, 14.0);
  /* Editing a layer after making its source takes effect. */
  fbm.octaves     = 3U;
  fbm.frequency   = 0.5;
  fbm.lacunarity  = 3.0;
  fbm.persistence = 0.25;
  fbm.amplitude   = 2.0;
  fbm.normalized  = FALSE;
  expected        = 2.0 * 14.0 * 0.5 * (1.0 + 0.75 + 0.5625);
  b_noise_test_expect_value(source, 1.0, 2.0, 3.0, expected);
  fbm.normalized = TRUE;
  b_noise_test_expect_value(source, 1.0, 2.0, 3.0, expected / 1.3125);

  blaze_noise_turbulence_initialize(&turbulence, linear);
  turbulence.octaves     = 3U;
  turbulence.frequency   = 0.5;
  turbulence.lacunarity  = 3.0;
  turbulence.persistence = 0.25;
  turbulence.amplitude   = 2.0;
  b_noise_test_expect_value(blaze_noise_turbulence_source_make(&turbulence), -1.0, -2.0, -3.0, expected / 1.3125);

  blaze_noise_ridged_initialize(&ridged, linear);
  ridged.octaves    = 3U;
  ridged.gain       = 0.5;
  ridged.normalized = FALSE;
  /* Octave values 0.125, 0.25, 0.5; each signal is gated by the previous signal times gain. */
  signals[0] = 0.875 * 0.875;
  signals[1] = 0.75 * 0.75 * (signals[0] * 0.5);
  signals[2] = 0.5 * 0.5 * (signals[1] * 0.5);
  expected   = signals[0] + (0.5 * signals[1]) + (0.25 * signals[2]);
  source     = blaze_noise_ridged_source_make(&ridged);
  b_noise_test_expect_value(source, 0.125, 0.0, 0.0, expected);
  ridged.normalized = TRUE;
  b_noise_test_expect_value(source, 0.125, 0.0, 0.0, expected / 1.75);
  /* Feedback above one clamps, so the second signal is ungated. */
  ridged.gain    = 8.0;
  ridged.octaves = 2U;
  b_noise_test_expect_value(source, 0.125, 0.0, 0.0, (signals[0] + (0.5 * 0.5625)) / 1.5);

  blaze_noise_warp_initialize(&warp, linear);
  source = blaze_noise_warp_source_make(&warp);
  b_noise_test_expect_value(source, 1.0, 2.0, 3.0, 14.0);
  warp.amplitude = 0.5;
  warp.frequency = 2.0;
  /* The linear self-warp samples N(2p + offset) once per displacement axis. */
  displacement.x = 28.0 + warp.component_offsets[0].x + (2.0 * warp.component_offsets[0].y) + (3.0 * warp.component_offsets[0].z);
  displacement.y = 28.0 + warp.component_offsets[1].x + (2.0 * warp.component_offsets[1].y) + (3.0 * warp.component_offsets[1].z);
  displacement.z = 28.0 + warp.component_offsets[2].x + (2.0 * warp.component_offsets[2].y) + (3.0 * warp.component_offsets[2].z);
  expected       = 14.0 + (0.5 * (displacement.x + (2.0 * displacement.y) + (3.0 * displacement.z)));
  b_noise_test_expect_value(source, 1.0, 2.0, 3.0, expected);
}

static void b_noise_test_layer_failures(void) {
  BNoiseSource     linear;
  BNoiseSource     failing;
  BNoiseSource     source;
  BNoiseTransform  transform;
  BNoiseFbm        fbm;
  BNoiseRidged     ridged;
  BNoiseDomainWarp warp;
  BNoiseGenerator  generator;

  linear = blaze_noise_source_make(b_noise_test_linear_sample, NULL);
  /* Any non-NULL context selects the failing path. */
  failing = blaze_noise_source_make(b_noise_test_linear_sample, &linear);

  blaze_noise_transform_initialize(&transform, linear);
  source              = blaze_noise_transform_source_make(&transform);
  transform.frequency = REAL64_MAX_VAL;
  b_noise_test_expect_failure(source, 2.0, 0.0, 0.0, GLOBAL_BLAZE_ERROR_NOISE_COORDINATE_RANGE);
  transform.frequency = 1.0;
  transform.amplitude = REAL64_MAX_VAL;
  b_noise_test_expect_failure(source, 1.0, 2.0, 3.0, GLOBAL_BLAZE_ERROR_NOISE_VALUE_RANGE);
  transform.amplitude = 1.0;
  transform.source    = failing;
  b_noise_test_expect_failure(source, 1.0, 2.0, 3.0, GLOBAL_BLAZE_ERROR_NOISE_SEARCH_LIMIT);

  blaze_noise_fbm_initialize(&fbm, linear);
  source      = blaze_noise_fbm_source_make(&fbm);
  fbm.octaves = 0U;
  b_noise_test_expect_failure(source, 1.0, 2.0, 3.0, GLOBAL_BLAZE_ERROR_NOISE_INVALID_COMPOSITION);
  fbm.octaves = BLAZE_NOISE_OCTAVE_COUNT_MAX + 1U;
  b_noise_test_expect_failure(source, 1.0, 2.0, 3.0, GLOBAL_BLAZE_ERROR_NOISE_INVALID_COMPOSITION);
  fbm.octaves     = 2U;
  fbm.persistence = -1.0;
  b_noise_test_expect_failure(source, 1.0, 2.0, 3.0, GLOBAL_BLAZE_ERROR_NOISE_INVALID_COMPOSITION);
  fbm.persistence = 0.5;
  fbm.source      = failing;
  b_noise_test_expect_failure(source, 1.0, 2.0, 3.0, GLOBAL_BLAZE_ERROR_NOISE_SEARCH_LIMIT);

  blaze_noise_ridged_initialize(&ridged, failing);
  b_noise_test_expect_failure(blaze_noise_ridged_source_make(&ridged), 1.0, 2.0, 3.0, GLOBAL_BLAZE_ERROR_NOISE_SEARCH_LIMIT);

  blaze_noise_warp_initialize(&warp, linear);
  source           = blaze_noise_warp_source_make(&warp);
  warp.warp_source = failing;
  b_noise_test_expect_failure(source, 1.0, 2.0, 3.0, GLOBAL_BLAZE_ERROR_NOISE_SEARCH_LIMIT);

  /* Generator sources report non-finite coordinates instead of asserting. */
  blaze_noise_perlin_initialize(&generator, 1U);
  b_noise_test_expect_failure(blaze_noise_source_make_perlin(&generator), blaze_numerics_expf64(1000.0), 0.0, 0.0,
                              GLOBAL_BLAZE_ERROR_NOISE_COORDINATE_RANGE);
}

static void b_noise_test_generator_sources(void) {
  BNoiseGenerator  perlin;
  BNoiseGenerator  simplex;
  BNoiseGenerator  value;
  BNoiseTransform  transform;
  BNoiseDomainWarp warp;
  BNoiseFbm        fbm;

  blaze_noise_perlin_initialize(&perlin, 3U);
  blaze_noise_simplex_initialize(&simplex, 3U);
  blaze_noise_value_initialize(&value, 3U);

  b_noise_test_expect_value(blaze_noise_source_make_perlin(&perlin), 0.3125, -1.4375, 2.6875,
                            blaze_noise_perlin_generate(&perlin, 0.3125, -1.4375, 2.6875));
  b_noise_test_expect_value(blaze_noise_source_make_simplex(&simplex), 0.3125, -1.4375, 2.6875,
                            blaze_noise_simplex_generate(&simplex, 0.3125, -1.4375, 2.6875));
  b_noise_test_expect_value(blaze_noise_source_make_value(&value), 0.3125, -1.4375, 2.6875,
                            blaze_noise_value_generate(&value, 0.3125, -1.4375, 2.6875));

  /* A chain of neutral layers must reproduce its generator. */
  blaze_noise_transform_initialize(&transform, blaze_noise_source_make_perlin_improved(&perlin));
  blaze_noise_warp_initialize(&warp, blaze_noise_transform_source_make(&transform));
  blaze_noise_fbm_initialize(&fbm, blaze_noise_warp_source_make(&warp));
  b_noise_test_expect_value(blaze_noise_fbm_source_make(&fbm), 0.3125, -1.4375, 2.6875,
                            blaze_noise_perlin_improved_generate(&perlin, 0.3125, -1.4375, 2.6875));
}

static void b_noise_test_voronoi_source(void) {
  real64               weights[3] = {2.0, 3.0, 4.0};
  BNoiseGenerator      generator;
  BNoiseVoronoiSource  settings;
  BNoiseVoronoiFeature features[3];
  BNoiseSource         source;
  NexusError          *error;

  blaze_noise_voronoi_initialize(&generator, 21U);
  blaze_noise_voronoi_source_initialize(&settings, &generator);
  source = blaze_noise_voronoi_source_make(&settings);
  error  = blaze_noise_voronoi_generate(&generator, 0.3125, -1.4375, 2.6875, BNDM_EUCLIDEAN, 2.0, 3U, features);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "Voronoi source reference failed");

  b_noise_test_expect_value(source, 0.3125, -1.4375, 2.6875, features[0].distance);
  settings.rank = 3U;
  b_noise_test_expect_value(source, 0.3125, -1.4375, 2.6875, features[2].distance);
  settings.output = BNVO_DIFFERENCE;
  b_noise_test_expect_value(source, 0.3125, -1.4375, 2.6875, features[1].distance - features[0].distance);
  settings.output = BNVO_FEATURE_VALUE;
  b_noise_test_expect_value(source, 0.3125, -1.4375, 2.6875, (real64)(features[2].identifier >> 11U) / 9007199254740992.0);

  settings.output      = BNVO_DISTANCE;
  settings.distance    = b_noise_test_voronoi_weighted_distance;
  settings.lower_bound = b_noise_test_voronoi_weighted_distance;
  settings.user_data   = weights;
  error                = blaze_noise_voronoi_generate_custom(&generator, 0.3125, -1.4375, 2.6875, b_noise_test_voronoi_weighted_distance,
                                                             b_noise_test_voronoi_weighted_distance, weights, 8U, 3U, features);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "Custom Voronoi source reference failed");
  b_noise_test_expect_value(source, 0.3125, -1.4375, 2.6875, features[2].distance);

  settings.rank = 0U;
  b_noise_test_expect_failure(source, 0.0, 0.0, 0.0, GLOBAL_BLAZE_ERROR_NOISE_INVALID_FEATURE_COUNT);
  settings.rank = BLAZE_NOISE_VORONOI_RANK_MAX + 1U;
  b_noise_test_expect_failure(source, 0.0, 0.0, 0.0, GLOBAL_BLAZE_ERROR_NOISE_INVALID_FEATURE_COUNT);
  settings.rank   = 1U;
  settings.output = BNVO_COUNT;
  b_noise_test_expect_failure(source, 0.0, 0.0, 0.0, GLOBAL_BLAZE_ERROR_NOISE_INVALID_COMPOSITION);
}

/* Compare every path with the scalar reference, including output order. */
static void b_noise_test_bulk_equivalence(BNoiseSource source) {
  BNoiseGrid  grid = {{-0.25, 1.5, 2.75}, {0.125, -0.25, 0.0625}, {0.5, 0.25, -0.125}, {-0.125, 0.5, 0.25}, 3U, 2U, 2U};
  BVector3f64 coordinates[12];
  real64      values[13];
  real64      expected[12];
  uint_large  completed;
  uint_large  index;
  uint_large  x;
  uint_large  y;
  uint_large  z;
  NexusError *error;

  index = 0U;

  for (z = 0U; z < grid.depth; z++) {
    for (y = 0U; y < grid.height; y++) {
      for (x = 0U; x < grid.width; x++) {
        coordinates[index].x = ((grid.origin.x + ((real64)x * grid.step_x.x)) + ((real64)y * grid.step_y.x)) + ((real64)z * grid.step_z.x);
        coordinates[index].y = ((grid.origin.y + ((real64)x * grid.step_x.y)) + ((real64)y * grid.step_y.y)) + ((real64)z * grid.step_z.y);
        coordinates[index].z = ((grid.origin.z + ((real64)x * grid.step_x.z)) + ((real64)y * grid.step_y.z)) + ((real64)z * grid.step_z.z);
        error = blaze_noise_source_generate(source, coordinates[index].x, coordinates[index].y, coordinates[index].z, &expected[index]);
        NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "Bulk scalar reference failed");
        index++;
      }
    }
  }

  values[12] = 123.0;
  error      = blaze_noise_source_generate_batch(source, coordinates, 12U, values, 13U, &completed);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && completed == 12U, "Noise batch failed");

  for (index = 0U; index < 12U; index++) {
    NEXUS_PROGRAM_ASSERT_ALWAYS(values[index] == expected[index], "Noise batch differs from scalar sampling");
    values[index] = 123.0;
  }

  error = blaze_noise_source_generate_grid(source, &grid, values, 13U, &completed);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && completed == 12U, "Noise grid failed");

  for (index = 0U; index < 12U; index++) {
    NEXUS_PROGRAM_ASSERT_ALWAYS(values[index] == expected[index], "Noise grid differs from scalar sampling or order");
  }

  NEXUS_PROGRAM_ASSERT_ALWAYS(values[12] == 123.0, "Bulk generation wrote past its requested output");
}

static void b_noise_test_bulk_sources(void) {
  BNoiseGenerator     generator;
  BNoiseSource        source;
  BNoiseVoronoiSource voronoi;
  BNoiseTransform     transform;
  BNoiseFbm           fbm;
  BNoiseTurbulence    turbulence;
  BNoiseRidged        ridged;
  BNoiseDomainWarp    warp;
  NexusError         *error;

  blaze_noise_perlin_initialize(&generator, 42U);
  b_noise_test_bulk_equivalence(blaze_noise_source_make_perlin(&generator));
  b_noise_test_bulk_equivalence(blaze_noise_source_make_perlin_improved(&generator));
  blaze_noise_simplex_initialize(&generator, 42U);
  b_noise_test_bulk_equivalence(blaze_noise_source_make_simplex(&generator));
  blaze_noise_value_initialize(&generator, 42U);
  b_noise_test_bulk_equivalence(blaze_noise_source_make_value(&generator));
  blaze_noise_voronoi_initialize(&generator, 42U);
  blaze_noise_voronoi_source_initialize(&voronoi, &generator);
  b_noise_test_bulk_equivalence(blaze_noise_voronoi_source_make(&voronoi));
  error = blaze_noise_voronoi_original_initialize(&generator, 42U, 3.0);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "Original Voronoi initialization failed");
  b_noise_test_bulk_equivalence(blaze_noise_voronoi_source_make(&voronoi));

  source = blaze_noise_source_make(b_noise_test_linear_sample, NULL);
  NEXUS_PROGRAM_ASSERT_ALWAYS(source.sample_batch == NULL && source.sample_grid == NULL, "Custom source must initialize optional kernels");
  b_noise_test_bulk_equivalence(source);
  blaze_noise_transform_initialize(&transform, source);
  transform.frequency = 2.0;
  transform.amplitude = 0.5;
  b_noise_test_bulk_equivalence(blaze_noise_transform_source_make(&transform));
  blaze_noise_fbm_initialize(&fbm, source);
  fbm.octaves = 3U;
  b_noise_test_bulk_equivalence(blaze_noise_fbm_source_make(&fbm));
  blaze_noise_turbulence_initialize(&turbulence, source);
  turbulence.octaves = 3U;
  b_noise_test_bulk_equivalence(blaze_noise_turbulence_source_make(&turbulence));
  blaze_noise_ridged_initialize(&ridged, source);
  ridged.octaves = 3U;
  b_noise_test_bulk_equivalence(blaze_noise_ridged_source_make(&ridged));
  blaze_noise_warp_initialize(&warp, blaze_noise_fbm_source_make(&fbm));
  warp.amplitude = 0.25;
  b_noise_test_bulk_equivalence(blaze_noise_warp_source_make(&warp));
}

/* A counted custom kernel with a configurable failure index. */
typedef struct BNoiseTestBulkContext {
  uint_large *calls;
  uint_large  fail_at;
} BNoiseTestBulkContext;

static NexusError *b_noise_test_bulk_sample(const void *context, real64 x, real64 y, real64 z, real64 *out_value) {
  const BNoiseTestBulkContext *state = (const BNoiseTestBulkContext *)context;

  (void)y;
  (void)z;

  if (x == (real64)state->fail_at) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_NOISE_SEARCH_LIMIT, "%s", "deliberate scalar failure");
  }

  *out_value = x;

  return NEXUS_PROGRAM_ERROR_SUCCESS();
}

static NexusError *b_noise_test_bulk_batch(const void *context, const BVector3f64 *coordinates, uint_large count, real64 *out_values,
                                           uint_large *out_completed) {
  const BNoiseTestBulkContext *state = (const BNoiseTestBulkContext *)context;
  uint_large                   index;

  (*state->calls)++;

  for (index = 0U; index < count; index++) {
    if (index == state->fail_at) {
      return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_NOISE_SEARCH_LIMIT, "%s", "deliberate batch failure");
    }

    out_values[index] = coordinates[index].x;
    *out_completed    = index + 1U;
  }

  return NEXUS_PROGRAM_ERROR_SUCCESS();
}

static NexusError *b_noise_test_bulk_grid(const void *context, const BNoiseGrid *grid, real64 *out_values, uint_large *out_completed) {
  const BNoiseTestBulkContext *state = (const BNoiseTestBulkContext *)context;
  uint_large                   index;

  (*state->calls)++;

  for (index = 0U; index < grid->width; index++) {
    if (index == state->fail_at) {
      return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_NOISE_SEARCH_LIMIT, "%s", "deliberate grid failure");
    }

    out_values[index] = grid->origin.x + ((real64)index * grid->step_x.x);
    *out_completed    = index + 1U;
  }

  return NEXUS_PROGRAM_ERROR_SUCCESS();
}

static void b_noise_test_bulk_contracts(void) {
  BNoiseGrid            grid           = {{0.0, 0.0, 0.0}, {1.0, 0.0, 0.0}, {0.0, 0.0, 0.0}, {0.0, 0.0, 0.0}, 4U, 1U, 1U};
  BVector3f64           coordinates[4] = {{0.0, 0.0, 0.0}, {1.0, 0.0, 0.0}, {2.0, 0.0, 0.0}, {3.0, 0.0, 0.0}};
  uint_large            calls          = 0U;
  BNoiseTestBulkContext context;
  BNoiseGenerator       generator;
  BNoiseSource          source;
  NexusError           *error;
  real64                values[4];
  uint_large            completed;
  uint_large            index;
  uint_large            mode;

  context.calls   = &calls;
  context.fail_at = UINT_LARGE_MAX_VAL;
  blaze_noise_value_initialize(&generator, 42U);
  source = blaze_noise_source_make_value(&generator);

  for (index = 0U; index < 4U; index++) {
    values[index] = 123.0;
  }

  error = blaze_noise_source_generate_batch(source, coordinates, 4U, values, 3U, &completed);
  NEXUS_PROGRAM_ASSERT_ALWAYS(b_noise_test_error_contains(error, GLOBAL_BLAZE_ERROR_NOISE_OUTPUT_CAPACITY) && completed == 0U,
                              "Batch capacity failure must complete no samples");
  error = blaze_noise_source_generate_grid(source, &grid, values, 3U, &completed);
  NEXUS_PROGRAM_ASSERT_ALWAYS(b_noise_test_error_contains(error, GLOBAL_BLAZE_ERROR_NOISE_OUTPUT_CAPACITY) && completed == 0U,
                              "Grid capacity failure must complete no samples");
  grid.width  = UINT_LARGE_MAX_VAL;
  grid.height = 2U;
  error       = blaze_noise_source_generate_grid(source, &grid, values, 4U, &completed);
  NEXUS_PROGRAM_ASSERT_ALWAYS(b_noise_test_error_contains(error, GLOBAL_BLAZE_ERROR_NOISE_INVALID_GRID) && completed == 0U,
                              "Grid dimension overflow must fail");
  grid.width  = 1U;
  grid.height = UINT_LARGE_MAX_VAL;
  grid.depth  = 2U;
  error       = blaze_noise_source_generate_grid(source, &grid, values, 4U, &completed);
  NEXUS_PROGRAM_ASSERT_ALWAYS(b_noise_test_error_contains(error, GLOBAL_BLAZE_ERROR_NOISE_INVALID_GRID) && completed == 0U,
                              "Grid volume overflow must fail");
  grid.width  = (UINT_LARGE_MAX_VAL / NEXUS_SIZEOF(real64)) + 1U;
  grid.height = 1U;
  grid.depth  = 1U;
  error       = blaze_noise_source_generate_grid(source, &grid, values, 4U, &completed);
  NEXUS_PROGRAM_ASSERT_ALWAYS(b_noise_test_error_contains(error, GLOBAL_BLAZE_ERROR_NOISE_INVALID_GRID) && completed == 0U,
                              "Grid byte-size overflow must fail");
  grid.width    = 4U;
  grid.step_y.y = blaze_numerics_expf64(1000.0);
  error         = blaze_noise_source_generate_grid(source, &grid, values, 4U, &completed);
  NEXUS_PROGRAM_ASSERT_ALWAYS(b_noise_test_error_contains(error, GLOBAL_BLAZE_ERROR_NOISE_INVALID_GRID) && completed == 0U,
                              "Non-finite grid descriptor must fail");

  for (index = 0U; index < 4U; index++) {
    NEXUS_PROGRAM_ASSERT_ALWAYS(values[index] == 123.0, "Bulk validation failure changed output");
  }

  grid.step_y.y = 0.0;
  grid.step_x.x = REAL64_MAX_VAL;
  error         = blaze_noise_source_generate_grid(source, &grid, values, 4U, &completed);
  NEXUS_PROGRAM_ASSERT_ALWAYS(b_noise_test_error_contains(error, GLOBAL_BLAZE_ERROR_NOISE_COORDINATE_RANGE) && completed == 2U,
                              "Grid coordinate overflow must preserve the completed prefix");
  NEXUS_PROGRAM_ASSERT_ALWAYS(values[2] == 123.0 && values[3] == 123.0, "Grid overflow changed unfinished output");
  grid.step_x.x    = 1.0;
  coordinates[2].x = blaze_numerics_expf64(1000.0);
  error            = blaze_noise_source_generate_batch(source, coordinates, 4U, values, 4U, &completed);
  NEXUS_PROGRAM_ASSERT_ALWAYS(b_noise_test_error_contains(error, GLOBAL_BLAZE_ERROR_NOISE_COORDINATE_RANGE) && completed == 2U,
                              "Batch failure must preserve the completed prefix");
  NEXUS_PROGRAM_ASSERT_ALWAYS(values[2] == 123.0 && values[3] == 123.0, "Batch failure changed unfinished output");
  coordinates[2].x = 2.0;

  source              = blaze_noise_source_make(b_noise_test_bulk_sample, &context);
  source.sample_batch = b_noise_test_bulk_batch;
  source.sample_grid  = b_noise_test_bulk_grid;
  error               = blaze_noise_source_generate_batch(source, NULL, 0U, NULL, 0U, &completed);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && completed == 0U && calls == 0U, "Empty batch must not call a kernel");

  for (mode = 0U; mode < 3U; mode++) {
    grid.width  = mode == 0U ? 0U : UINT_LARGE_MAX_VAL;
    grid.height = mode == 1U ? 0U : UINT_LARGE_MAX_VAL;
    grid.depth  = mode == 2U ? 0U : UINT_LARGE_MAX_VAL;
    error       = blaze_noise_source_generate_grid(source, &grid, NULL, 0U, &completed);
    NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && completed == 0U && calls == 0U,
                                "Any zero grid dimension must be an empty request");
  }

  grid.width  = 4U;
  grid.height = 1U;
  grid.depth  = 1U;

  for (mode = 0U; mode < 4U; mode++) {
    /* Exercise both optimized dispatch and scalar fallback for each API. */
    source.sample_batch = mode < 2U ? b_noise_test_bulk_batch : NULL;
    source.sample_grid  = mode < 2U ? b_noise_test_bulk_grid : NULL;

    for (index = 0U; index <= 4U; index++) {
      uint_large value_index;

      for (value_index = 0U; value_index < 4U; value_index++) {
        values[value_index] = 123.0;
      }

      calls           = 0U;
      context.fail_at = index;
      nexus_program_errors_pool_reset();

      if (mode == 0U || mode == 2U) {
        error = blaze_noise_source_generate_batch(source, coordinates, 4U, values, 4U, &completed);
      } else {
        error = blaze_noise_source_generate_grid(source, &grid, values, 4U, &completed);
      }

      NEXUS_PROGRAM_ASSERT_ALWAYS(completed == index && calls == (mode < 2U ? 1U : 0U), "Bulk kernel must be dispatched exactly once");
      NEXUS_PROGRAM_ASSERT_ALWAYS((index == 4U && error->code == GLOBAL_NEXUS_ERROR_SUCCESS) ||
                                      (index < 4U && b_noise_test_error_contains(error, GLOBAL_BLAZE_ERROR_NOISE_SEARCH_LIMIT)),
                                  "Bulk kernel result was not propagated");

      for (value_index = 0U; value_index < 4U; value_index++) {
        NEXUS_PROGRAM_ASSERT_ALWAYS(values[value_index] == (value_index < index ? (real64)value_index : 123.0),
                                    "Bulk kernel prefix/suffix contract changed");
      }
    }
  }
}

int main(void) {
  BNoiseGenerator generator;
  real64          expected;
  real64          actual;

  b_noise_test_initialization();
  blaze_noise_perlin_initialize(&generator, 42U);
  expected = b_noise_test_reference(&generator, FALSE);
  actual   = blaze_noise_perlin_generate(&generator, 0.3125, 0.4375, 0.6875);
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_fabsf64(expected - actual) < 2.0e-12, "Original Perlin differs from eight-corner cubic reference");
  expected = b_noise_test_reference(&generator, TRUE);
  actual   = blaze_noise_perlin_improved_generate(&generator, 0.3125, 0.4375, 0.6875);
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_fabsf64(expected - actual) < 2.0e-12, "Improved Perlin differs from eight-corner quintic reference");
  b_noise_test_samples(&generator, blaze_noise_perlin_generate);
  b_noise_test_samples(&generator, blaze_noise_perlin_improved_generate);
  b_noise_test_boundaries(&generator, blaze_noise_perlin_generate, FALSE);
  b_noise_test_boundaries(&generator, blaze_noise_perlin_improved_generate, TRUE);
  b_noise_test_simplex();
  b_noise_test_value();
  b_noise_test_voronoi();
  b_noise_test_voronoi_jitter();
  b_noise_test_voronoi_ties();
  b_noise_test_value_interpolation();
  b_noise_test_period();
  b_noise_test_layers();
  b_noise_test_layer_failures();
  b_noise_test_generator_sources();
  b_noise_test_voronoi_source();
  b_noise_test_bulk_sources();
  nexus_program_errors_pool_reset();
  b_noise_test_bulk_contracts();

  return 0;
}
