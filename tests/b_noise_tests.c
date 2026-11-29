#include <nexus.h>

#include "../blaze.h"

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

  return 0;
}
