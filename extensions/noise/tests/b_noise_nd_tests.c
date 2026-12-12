#include <nexus.h>

#include <blaze.h>

#include "../blaze_noise.h"

static boolean b_noise_nd_test_error_contains(const NexusError *error, NexusErrorCode code) {
  while (error != NULL) {
    if (error->code == code) {
      return TRUE;
    }

    error = error->contained_error;
  }

  return FALSE;
}

static void b_noise_nd_test_lattice(void) {
  BNoiseSampleNdFunction *functions[4] = {blaze_noise_perlin_generate_nd, blaze_noise_perlin_improved_generate_nd, blaze_noise_simplex_generate_nd,
                                          blaze_noise_value_generate_nd};
  BNoiseGenerator         first;
  BNoiseGenerator         second;
  BNoiseWorkspace         workspace;
  real64                  reals[12U * 65U];
  int64                   integers[3U * 65U];
  real64                  coordinates[65];
  uint_large              dimensions;
  uint_large              axis;
  uint_large              real_count;
  uint_large              integer_count;
  uint32                  kind;
  uint32                  point;
  real64                  actual;
  real64                  expected;
  real64                  replay;
  real64                  shifted;
  NexusError             *error;

  workspace.real_values      = reals;
  workspace.real_capacity    = NEXUS_ARRAY_SIZE_ELEMENTS(reals);
  workspace.integer_values   = integers;
  workspace.integer_capacity = NEXUS_ARRAY_SIZE_ELEMENTS(integers);
  error                      = blaze_noise_workspace_requirements_get(65U, &real_count, &integer_count);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && real_count == 780U && integer_count == 195U,
                              "Workspace requirements impose a fixed dimension limit");

  for (kind = 0U; kind < 4U; kind++) {
    if (kind < 2U) {
      blaze_noise_perlin_initialize(&first, 42U);
      blaze_noise_perlin_initialize(&second, 42U);
    } else if (kind == 2U) {
      blaze_noise_simplex_initialize(&first, 42U);
      blaze_noise_simplex_initialize(&second, 42U);
    } else {
      blaze_noise_value_initialize(&first, 42U);
      blaze_noise_value_initialize(&second, 42U);
    }

    for (dimensions = 1U; dimensions <= 7U; dimensions++) {
      for (point = 0U; point < 4U; point++) {
        for (axis = 0U; axis < dimensions; axis++) {
          coordinates[axis] = -1.3125 + ((real64)axis * 0.1875) + ((real64)point * 0.25);
        }

        error = functions[kind](&first, coordinates, dimensions, &workspace, &actual);
        NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && actual >= -REAL64_MAX_VAL && actual <= REAL64_MAX_VAL,
                                    "Dimensional noise failed or produced a non-finite result");
        error = functions[kind](&second, coordinates, dimensions, &workspace, &replay);
        NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && actual == replay, "Dimensional noise seed replay changed");

        if (dimensions == 1U) {
          if (kind == 0U) {
            error = blaze_noise_perlin_generate_1d(&first, coordinates[0], &expected);
          } else if (kind == 1U) {
            error = blaze_noise_perlin_improved_generate_1d(&first, coordinates[0], &expected);
          } else if (kind == 2U) {
            error = blaze_noise_simplex_generate_1d(&first, coordinates[0], &expected);
          } else {
            error = blaze_noise_value_generate_1d(&first, coordinates[0], &expected);
          }

          NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && expected == actual, "Native 1D differs from ND");
        } else if (dimensions == 2U) {
          if (kind == 0U) {
            error = blaze_noise_perlin_generate_2d(&first, coordinates[0], coordinates[1], &expected);
          } else if (kind == 1U) {
            error = blaze_noise_perlin_improved_generate_2d(&first, coordinates[0], coordinates[1], &expected);
          } else if (kind == 2U) {
            error = blaze_noise_simplex_generate_2d(&first, coordinates[0], coordinates[1], &expected);
          } else {
            error = blaze_noise_value_generate_2d(&first, coordinates[0], coordinates[1], &expected);
          }

          NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && expected == actual, "Native 2D differs from ND");
        } else if (dimensions == 3U) {
          if (kind == 0U) {
            expected = blaze_noise_perlin_generate(&first, coordinates[0], coordinates[1], coordinates[2]);
          } else if (kind == 1U) {
            expected = blaze_noise_perlin_improved_generate(&first, coordinates[0], coordinates[1], coordinates[2]);
          } else if (kind == 2U) {
            expected = blaze_noise_simplex_generate(&first, coordinates[0], coordinates[1], coordinates[2]);
          } else {
            expected = blaze_noise_value_generate(&first, coordinates[0], coordinates[1], coordinates[2]);
          }

          NEXUS_PROGRAM_ASSERT_ALWAYS(expected == actual, "ND must preserve the existing 3D noise field exactly");
        }

        if (kind != 2U) {
          coordinates[dimensions - 1U] += 256.0;
          error = functions[kind](&first, coordinates, dimensions, &workspace, &shifted);
          NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && blaze_numerics_fabsf64(actual - shifted) < 1.0e-11,
                                      "ND lattice periodicity changed");
        }
      }
    }

    /* Integer lattice points prune zero-weight branches rather than 2^65 work. */
    for (axis = 0U; axis < 65U; axis++) {
      coordinates[axis] = 0.0;
    }

    error = functions[kind](&first, coordinates, 65U, &workspace, &actual);
    NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "Noise rejected a dimension above 64");

    if (kind != 3U) {
      NEXUS_PROGRAM_ASSERT_ALWAYS(actual == 0.0, "Gradient noise must vanish at this lattice origin");
    }

    actual = 123.0;
    error  = functions[kind](&first, coordinates, 0U, &workspace, &actual);
    NEXUS_PROGRAM_ASSERT_ALWAYS(b_noise_nd_test_error_contains(error, GLOBAL_BLAZE_ERROR_NOISE_INVALID_DIMENSION) && actual == 123.0,
                                "Zero dimensions must fail without changing output");
    error = functions[kind](&first, coordinates, UINT_LARGE_MAX_VAL, &workspace, &actual);
    NEXUS_PROGRAM_ASSERT_ALWAYS(b_noise_nd_test_error_contains(error, GLOBAL_BLAZE_ERROR_NOISE_INVALID_DIMENSION) && actual == 123.0,
                                "Dimension storage overflow must fail without accessing arrays");
    workspace.real_capacity = 11U;
    error                   = functions[kind](&first, coordinates, 1U, &workspace, &actual);
    NEXUS_PROGRAM_ASSERT_ALWAYS(b_noise_nd_test_error_contains(error, GLOBAL_BLAZE_ERROR_NOISE_WORKSPACE_CAPACITY) && actual == 123.0,
                                "Short real scratch must fail");
    workspace.real_capacity    = NEXUS_ARRAY_SIZE_ELEMENTS(reals);
    workspace.integer_capacity = 2U;
    error                      = functions[kind](&first, coordinates, 1U, &workspace, &actual);
    NEXUS_PROGRAM_ASSERT_ALWAYS(b_noise_nd_test_error_contains(error, GLOBAL_BLAZE_ERROR_NOISE_WORKSPACE_CAPACITY) && actual == 123.0,
                                "Short integer scratch must fail");
    workspace.integer_capacity = NEXUS_ARRAY_SIZE_ELEMENTS(integers);
    coordinates[1]             = blaze_numerics_expf64(1000.0);
    error                      = functions[kind](&first, coordinates, 2U, &workspace, &actual);
    NEXUS_PROGRAM_ASSERT_ALWAYS(b_noise_nd_test_error_contains(error, GLOBAL_BLAZE_ERROR_NOISE_COORDINATE_RANGE) && actual == 123.0,
                                "Non-finite dimensional coordinate must fail");
    nexus_program_errors_pool_reset();
  }
}

static void b_noise_nd_test_value_reference(void) {
  BNoiseGenerator generator;
  BNoiseWorkspace workspace;
  real64          reals[72];
  int64           integers[18];
  real64          coordinates[6];
  uint_large      dimensions;
  uint_large      axis;
  uint32          entry;
  uint32          corner;
  uint32          corner_count;
  uint32          hash;
  uint32          period;
  int64           lattice;
  real64          fraction;
  real64          weight;
  real64          expected;
  real64          actual;
  NexusError     *error;

  blaze_noise_value_initialize(&generator, 17U);
  error = blaze_noise_value_interpolation_set(&generator, BNI_LINEAR);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "Linear value interpolation failed");
  error = blaze_noise_period_set(&generator, 3U, 5U, 7U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "Short value periods failed");
  workspace.real_values      = reals;
  workspace.real_capacity    = NEXUS_ARRAY_SIZE_ELEMENTS(reals);
  workspace.integer_values   = integers;
  workspace.integer_capacity = NEXUS_ARRAY_SIZE_ELEMENTS(integers);

  for (entry = 0U; entry < 256U; entry++) {
    generator._noise_generator_data._value._value_table[entry] = ((real64)entry / 128.0) - 1.0;
  }

  for (dimensions = 1U; dimensions <= 6U; dimensions++) {
    for (axis = 0U; axis < dimensions; axis++) {
      coordinates[axis] = -2.6875 + ((real64)axis * 0.375);
    }

    expected     = 0.0;
    corner_count = 1U << (uint32)dimensions;

    for (corner = 0U; corner < corner_count; corner++) {
      weight = 1.0;
      hash   = 0U;

      for (axis = 0U; axis < dimensions; axis++) {
        lattice  = (int64)blaze_numerics_floorf64(coordinates[axis]);
        fraction = coordinates[axis] - (real64)lattice;
        period   = axis < 3U ? generator._period[axis] : 256U;
        lattice += (int64)((corner >> (uint32)axis) & 1U);
        lattice %= (int64)period;

        if (lattice < 0) {
          lattice += (int64)period;
        }

        hash = generator._permutation_table[(hash + (uint32)lattice) % 256U];
        weight *= ((corner >> (uint32)axis) & 1U) != 0U ? fraction : 1.0 - fraction;
      }

      expected += weight * generator._noise_generator_data._value._value_table[hash];
    }

    error = blaze_noise_value_generate_nd(&generator, coordinates, dimensions, &workspace, &actual);
    NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && blaze_numerics_fabsf64(actual - expected) < 1.0e-12,
                                "ND value noise differs from independently weighted lattice corners");
  }
}

static void b_noise_nd_test_continuity(void) {
  BNoiseGenerator generator;
  BNoiseWorkspace workspace;
  real64          reals[48];
  int64           integers[12];
  real64          coordinates[4];
  real64          left;
  real64          right;
  uint_large      axis;
  uint_large      dimensions;
  NexusError     *error;

  workspace.real_values      = reals;
  workspace.real_capacity    = NEXUS_ARRAY_SIZE_ELEMENTS(reals);
  workspace.integer_values   = integers;
  workspace.integer_capacity = NEXUS_ARRAY_SIZE_ELEMENTS(integers);
  blaze_noise_simplex_initialize(&generator, 17U);

  for (dimensions = 1U; dimensions <= 4U; dimensions++) {
    for (axis = 0U; axis < dimensions; axis++) {
      coordinates[axis] = 0.25;
    }

    /* Cross the equal-offset simplex ordering plane (a lattice edge in 1D). */
    coordinates[0] = dimensions == 1U ? -1.0e-7 : 0.25 - 1.0e-7;
    error          = blaze_noise_simplex_generate_nd(&generator, coordinates, dimensions, &workspace, &left);
    NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "Left simplex boundary sample failed");
    coordinates[0] = dimensions == 1U ? 1.0e-7 : 0.25 + 1.0e-7;
    error          = blaze_noise_simplex_generate_nd(&generator, coordinates, dimensions, &workspace, &right);
    NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && blaze_numerics_fabsf64(left - right) < 1.0e-4,
                                "Dimensional simplex noise jumps across its ordering boundary");
  }
}

static real64 b_noise_nd_test_weighted_distance(const real64 *displacements, uint_large dimensions, void *user_data) {
  real64     sum;
  uint_large axis;

  (void)user_data;
  sum = 0.0;

  for (axis = 0U; axis < dimensions; axis++) {
    sum += (real64)(axis + 1U) * blaze_numerics_fabsf64(displacements[axis]);
  }

  return sum;
}

static real64 b_noise_nd_test_zero_bound(const real64 *displacements, uint_large dimensions, void *user_data) {
  (void)displacements;
  (void)dimensions;
  (void)user_data;

  return 0.0;
}

static real64 b_noise_nd_test_invalid_distance(const real64 *displacements, uint_large dimensions, void *user_data) {
  (void)displacements;
  (void)dimensions;
  (void)user_data;

  return -1.0;
}

/* Enumerate an entire radius-three cube, without pruning or shell traversal. */
static void b_noise_nd_test_voronoi_reference(const BNoiseGenerator *generator, uint_large dimensions) {
  BNoiseWorkspace        workspace;
  BNoiseVoronoiFeatureNd actual[2];
  BNoiseVoronoiFeatureNd expected[2];
  NexusRandomGenerator   random;
  NexusError            *error;
  real64                 coordinates[4] = {-0.3125, 0.4375, -1.1875, 2.0625};
  real64                 reals[48];
  int64                  integers[12];
  real64                 actual_displacements[8];
  real64                 expected_displacements[8];
  real64                 candidate_displacements[4];
  byte                   key[32];
  uint64                 word;
  uint64                 identifier;
  uint64                 seed;
  uint_large             axis;
  uint_large             cell;
  uint_large             cells;
  uint_large             digits;
  uint32                 byte_index;
  uint32                 point;
  uint32                 points;
  uint32                 slot;
  uint32                 rank;
  int64                  offset;
  int64                  origin;
  real64                 floor_value;
  real64                 draw;
  real64                 distance;

  for (axis = 0U; axis < 8U; axis++) {
    expected_displacements[axis] = 0.0;
  }

  expected[0].identifier = 0U;
  expected[1].identifier = 0U;
  expected[0].distance   = REAL64_MAX_VAL;
  expected[1].distance   = REAL64_MAX_VAL;
  cells                  = 1U;

  for (axis = 0U; axis < dimensions; axis++) {
    cells *= 7U;
  }

  for (cell = 0U; cell < cells; cell++) {
    digits = cell;

    for (axis = 0U; axis < dimensions; axis++) {
      offset = (int64)(digits % 7U) - 3;
      digits /= 7U;
      origin = (int64)blaze_numerics_floorf64(coordinates[axis]);
      word   = (uint64)(origin + offset);

      for (byte_index = 0U; byte_index < 8U; byte_index++) {
        key[(axis * 8U) + byte_index] = (byte)(word >> (byte_index * 8U));
      }
    }

    seed = nexus_hash_xxh3_64_seeded(key, dimensions * 8U, generator->_noise_generator_data._voronoi._seed);
    nexus_random_generator_initialize_splitmix64(&random, seed);
    points = 1U;

    if (generator->kind == BNGK_VORONOI_ORIGINAL) {
      error = nexus_random_generator_real64_get(&random, &draw);
      NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "Reference count RNG failed");

      while (points < 9U && draw >= generator->_noise_generator_data._voronoi._count_cdf[points - 1U]) {
        points++;
      }
    }

    for (point = 0U; point < points; point++) {
      digits   = cell;
      distance = 0.0;

      for (axis = 0U; axis < dimensions; axis++) {
        offset = (int64)(digits % 7U) - 3;
        digits /= 7U;
        floor_value = blaze_numerics_floorf64(coordinates[axis]);
        error       = nexus_random_generator_real64_get(&random, &draw);
        NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "Reference feature RNG failed");
        candidate_displacements[axis] = ((real64)offset + draw) - (coordinates[axis] - floor_value);
        distance += candidate_displacements[axis] * candidate_displacements[axis];
      }

      error = nexus_random_generator_uint64_get(&random, &identifier);
      NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "Reference identifier RNG failed");

      if (distance < expected[1].distance) {
        slot = distance < expected[0].distance ? 0U : 1U;

        if (slot == 0U) {
          expected[1] = expected[0];

          for (axis = 0U; axis < dimensions; axis++) {
            expected_displacements[dimensions + axis] = expected_displacements[axis];
          }
        }

        expected[slot].distance   = distance;
        expected[slot].identifier = identifier;

        for (axis = 0U; axis < dimensions; axis++) {
          expected_displacements[((uint_large)slot * dimensions) + axis] = candidate_displacements[axis];
        }
      }
    }
  }

  /* Every outside cell is at least three units away on one axis. */
  NEXUS_PROGRAM_ASSERT_ALWAYS(expected[1].distance < 9.0, "Reference cube does not prove the global two nearest features");
  workspace.real_values      = reals;
  workspace.real_capacity    = NEXUS_ARRAY_SIZE_ELEMENTS(reals);
  workspace.integer_values   = integers;
  workspace.integer_capacity = NEXUS_ARRAY_SIZE_ELEMENTS(integers);
  error = blaze_noise_voronoi_generate_nd(generator, coordinates, dimensions, BNDM_SQUARED_EUCLIDEAN, 2.0, 8U, 2U, actual, actual_displacements,
                                          NEXUS_ARRAY_SIZE_ELEMENTS(actual_displacements), &workspace);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "ND reference comparison failed");

  for (rank = 0U; rank < 2U; rank++) {
    NEXUS_PROGRAM_ASSERT_ALWAYS(actual[rank].identifier == expected[rank].identifier &&
                                    blaze_numerics_fabsf64(actual[rank].distance - expected[rank].distance) < 1.0e-12,
                                "ND Voronoi differs from the exhaustive reference");

    for (axis = 0U; axis < dimensions; axis++) {
      NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_fabsf64(actual_displacements[((uint_large)rank * dimensions) + axis] -
                                                         expected_displacements[((uint_large)rank * dimensions) + axis]) < 1.0e-12,
                                  "ND reference displacement differs");
    }
  }
}

static void b_noise_nd_test_voronoi(void) {
  BNoiseGenerator        generator;
  BNoiseWorkspace        workspace;
  BNoiseVoronoiFeature   legacy[8];
  BNoiseVoronoiFeature   native[8];
  BNoiseVoronoiFeatureNd features[8];
  real64                 reals[12U * 65U];
  int64                  integers[3U * 65U];
  real64                 coordinates[65];
  real64                 displacements[65U * 8U];
  uint32                 kind;
  uint32                 method;
  uint32                 rank;
  uint_large             dimensions;
  uint_large             axis;
  NexusError            *error;

  workspace.real_values      = reals;
  workspace.real_capacity    = NEXUS_ARRAY_SIZE_ELEMENTS(reals);
  workspace.integer_values   = integers;
  workspace.integer_capacity = NEXUS_ARRAY_SIZE_ELEMENTS(integers);

  for (kind = 0U; kind < 2U; kind++) {
    if (kind == 0U) {
      blaze_noise_voronoi_initialize(&generator, 42U);
    } else {
      error = blaze_noise_voronoi_original_initialize(&generator, 42U, 3.0);
      NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "Worley initialization failed");
    }

    for (dimensions = 1U; dimensions <= 4U; dimensions++) {
      b_noise_nd_test_voronoi_reference(&generator, dimensions);
    }

    for (axis = 0U; axis < 4U; axis++) {
      coordinates[axis] = -0.3125 + ((real64)axis * 0.25);
    }

    for (method = 0U; method < (uint32)BNDM_COUNT; method++) {
      error = blaze_noise_voronoi_generate(&generator, coordinates[0], coordinates[1], coordinates[2], (BNoiseDistanceMethod)method, 3.0, 8U, legacy);
      NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "Legacy Voronoi reference failed");
      error = blaze_noise_voronoi_generate_nd(&generator, coordinates, 3U, (BNoiseDistanceMethod)method, 3.0, 5U, 8U, features, displacements,
                                              NEXUS_ARRAY_SIZE_ELEMENTS(displacements), &workspace);
      NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "3D Voronoi ND search failed");

      for (rank = 0U; rank < 8U; rank++) {
        NEXUS_PROGRAM_ASSERT_ALWAYS(features[rank].distance == legacy[rank].distance && features[rank].identifier == legacy[rank].identifier &&
                                        displacements[(uint_large)rank * 3U] == legacy[rank].displacement.x &&
                                        displacements[((uint_large)rank * 3U) + 1U] == legacy[rank].displacement.y &&
                                        displacements[((uint_large)rank * 3U) + 2U] == legacy[rank].displacement.z,
                                    "ND Voronoi must preserve the existing 3D field, ranks and identifiers exactly");
      }

      for (dimensions = 1U; dimensions <= 2U; dimensions++) {
        error = blaze_noise_voronoi_generate_nd(&generator, coordinates, dimensions, (BNoiseDistanceMethod)method, 3.0, (uint32)dimensions + 8U, 8U,
                                                features, displacements, NEXUS_ARRAY_SIZE_ELEMENTS(displacements), &workspace);
        NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "Low-dimensional Voronoi search failed");

        if (dimensions == 1U) {
          error = blaze_noise_voronoi_generate_1d(&generator, coordinates[0], (BNoiseDistanceMethod)method, 3.0, 8U, native);
        } else {
          error = blaze_noise_voronoi_generate_2d(&generator, coordinates[0], coordinates[1], (BNoiseDistanceMethod)method, 3.0, 8U, native);
        }

        NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "Native dimensional Voronoi search failed");

        for (rank = 0U; rank < 8U; rank++) {
          NEXUS_PROGRAM_ASSERT_ALWAYS(features[rank].distance == native[rank].distance && features[rank].identifier == native[rank].identifier &&
                                          displacements[(uint_large)rank * dimensions] == native[rank].displacement.x &&
                                          native[rank].displacement.z == 0.0,
                                      "Native dimensional Voronoi differs from ND");
          NEXUS_PROGRAM_ASSERT_ALWAYS(dimensions == 2U || native[rank].displacement.y == 0.0, "Unused 1D axis must be zero");
          NEXUS_PROGRAM_ASSERT_ALWAYS(dimensions == 1U || displacements[((uint_large)rank * 2U) + 1U] == native[rank].displacement.y,
                                      "Native 2D displacement differs from ND");
        }
      }
    }

    error = blaze_noise_voronoi_generate_custom_nd(&generator, coordinates, 4U, b_noise_nd_test_weighted_distance, b_noise_nd_test_weighted_distance,
                                                   NULL, 8U, 2U, features, displacements, NEXUS_ARRAY_SIZE_ELEMENTS(displacements), &workspace);
    NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && features[0].distance <= features[1].distance,
                                "4D custom Voronoi metric failed");
  }

  blaze_noise_voronoi_initialize(&generator, 42U);
  error = blaze_noise_voronoi_jitter_set(&generator, 0.0);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "Zero Voronoi jitter failed");

  for (axis = 0U; axis < 65U; axis++) {
    coordinates[axis] = 0.5;
  }

  error = blaze_noise_voronoi_generate_nd(&generator, coordinates, 65U, BNDM_EUCLIDEAN, 2.0, 1U, 1U, features, displacements,
                                          NEXUS_ARRAY_SIZE_ELEMENTS(displacements), &workspace);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && features[0].distance == 0.0,
                              "Voronoi must support dimensions beyond a machine word");

  for (axis = 0U; axis < 65U; axis++) {
    NEXUS_PROGRAM_ASSERT_ALWAYS(displacements[axis] == 0.0, "Centered high-dimensional feature has a nonzero displacement");
  }

  features[0].distance   = 123.0;
  features[0].identifier = 456U;
  displacements[0]       = 789.0;
  error = blaze_noise_voronoi_generate_nd(&generator, coordinates, 2U, BNDM_EUCLIDEAN, 2.0, 2U, 1U, features, displacements, 1U, &workspace);
  NEXUS_PROGRAM_ASSERT_ALWAYS(b_noise_nd_test_error_contains(error, GLOBAL_BLAZE_ERROR_NOISE_OUTPUT_CAPACITY), "Short displacement output must fail");
  error = blaze_noise_voronoi_generate_nd(&generator, coordinates, 2U, BNDM_COUNT, 2.0, 2U, 1U, features, displacements,
                                          NEXUS_ARRAY_SIZE_ELEMENTS(displacements), &workspace);
  NEXUS_PROGRAM_ASSERT_ALWAYS(b_noise_nd_test_error_contains(error, GLOBAL_BLAZE_ERROR_NOISE_INVALID_DISTANCE), "Invalid ND metric must fail");
  error = blaze_noise_voronoi_generate_custom_nd(&generator, coordinates, 1U, b_noise_nd_test_invalid_distance, b_noise_nd_test_zero_bound, NULL, 1U,
                                                 1U, features, displacements, NEXUS_ARRAY_SIZE_ELEMENTS(displacements), &workspace);
  NEXUS_PROGRAM_ASSERT_ALWAYS(b_noise_nd_test_error_contains(error, GLOBAL_BLAZE_ERROR_NOISE_INVALID_DISTANCE_RESULT),
                              "Invalid callback result must fail");
  coordinates[0] = 0.25;
  error = blaze_noise_voronoi_generate_custom_nd(&generator, coordinates, 1U, b_noise_nd_test_weighted_distance, b_noise_nd_test_zero_bound, NULL, 1U,
                                                 1U, features, displacements, NEXUS_ARRAY_SIZE_ELEMENTS(displacements), &workspace);
  NEXUS_PROGRAM_ASSERT_ALWAYS(b_noise_nd_test_error_contains(error, GLOBAL_BLAZE_ERROR_NOISE_SEARCH_LIMIT), "Weak ND bound must exhaust its budget");
  NEXUS_PROGRAM_ASSERT_ALWAYS(features[0].distance == 123.0 && features[0].identifier == 456U && displacements[0] == 789.0,
                              "Failed ND Voronoi search modified output");
}

static real64 b_noise_nd_test_manhattan(const real64 *displacements, uint_large dimensions, void *user_data) {
  real64     sum;
  uint_large axis;

  (void)user_data;
  sum = 0.0;

  for (axis = 0U; axis < dimensions; axis++) {
    sum += blaze_numerics_fabsf64(displacements[axis]);
  }

  return sum;
}

/* Zero jitter puts every feature at its cell center, so sampling a cell's center names that cell's feature. */
static uint64 b_noise_nd_test_cell_identifier(const BNoiseGenerator *generator, const int32 *cell, uint_large dimensions,
                                              BNoiseWorkspace *workspace) {
  BNoiseVoronoiFeatureNd nearest;
  NexusError            *error;
  real64                 center[40];
  real64                 displacements[40];
  uint_large             axis;

  for (axis = 0U; axis < dimensions; axis++) {
    center[axis] = (real64)cell[axis] + 0.5;
  }

  error = blaze_noise_voronoi_generate_nd(generator, center, dimensions, BNDM_EUCLIDEAN, 2.0, 1U, 1U, &nearest, displacements, 40U, workspace);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && nearest.distance == 0.0, "A cell center must find its own feature");

  return nearest.identifier;
}

/*
Equal distances rank by shell, then by lexicographic cell offset, however many slabs the search skips. With zero jitter
a lattice corner is equidistant from 2^n cells, and a cell center from its 2n face neighbours.
*/
static void b_noise_nd_test_voronoi_ties(void) {
  static const uint_large dimension_counts[] = {1U, 2U, 4U};
  BNoiseGenerator         generator;
  BNoiseWorkspace         workspace;
  BNoiseVoronoiFeatureNd  features[BLAZE_NOISE_VORONOI_RANK_MAX];
  NexusError             *error;
  real64                  reals[12U * 40U];
  int64                   integers[3U * 40U];
  real64                  coordinates[40];
  real64                  displacements[40U * BLAZE_NOISE_VORONOI_RANK_MAX];
  int32                   cell[40];
  uint_large              dimensions;
  uint_large              axis;
  uint_large              count_index;
  uint32                  method;
  uint32                  rank;
  uint32                  count;
  uint32                  limit;

  workspace.real_values      = reals;
  workspace.real_capacity    = NEXUS_ARRAY_SIZE_ELEMENTS(reals);
  workspace.integer_values   = integers;
  workspace.integer_capacity = NEXUS_ARRAY_SIZE_ELEMENTS(integers);
  blaze_noise_voronoi_initialize(&generator, 23U);
  error = blaze_noise_voronoi_jitter_set(&generator, 0.0);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "Zero jitter was rejected");

  for (count_index = 0U; count_index < NEXUS_ARRAY_SIZE_ELEMENTS(dimension_counts); count_index++) {
    dimensions = dimension_counts[count_index];
    limit      = 1U << (uint32)dimensions;
    limit      = limit < BLAZE_NOISE_VORONOI_RANK_MAX ? limit : BLAZE_NOISE_VORONOI_RANK_MAX;

    for (axis = 0U; axis < dimensions; axis++) {
      coordinates[axis] = 0.0;
    }

    for (count = 1U; count <= limit; count++) {
      for (method = 0U; method < (uint32)BNDM_COUNT; method++) {
        error = blaze_noise_voronoi_generate_nd(&generator, coordinates, dimensions, (BNoiseDistanceMethod)method, 3.0, 6U, count, features,
                                                displacements, NEXUS_ARRAY_SIZE_ELEMENTS(displacements), &workspace);
        NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "Corner tie search failed");

        for (rank = 0U; rank < count; rank++) {
          /* The origin cell first, then the neighbours with offsets in {-1, 0}, the first axis most significant. */
          for (axis = 0U; axis < dimensions; axis++) {
            cell[axis] = rank != 0U && (((rank - 1U) >> (uint32)(dimensions - 1U - axis)) & 1U) == 0U ? -1 : 0;
          }

          NEXUS_PROGRAM_ASSERT_ALWAYS(features[rank].identifier == b_noise_nd_test_cell_identifier(&generator, cell, dimensions, &workspace),
                                      "Equal N-dimensional distances left canonical order");
        }
      }
    }
  }

  /* Forty dimensions: only skipping slabs makes the 3^40 neighbourhood searchable at all. */
  dimensions = 40U;

  for (axis = 0U; axis < dimensions; axis++) {
    coordinates[axis] = 0.5;
  }

  for (method = 0U; method < 2U; method++) {
    if (method == 0U) {
      error = blaze_noise_voronoi_generate_nd(&generator, coordinates, dimensions, BNDM_EUCLIDEAN, 2.0, 2U, 4U, features, displacements,
                                              NEXUS_ARRAY_SIZE_ELEMENTS(displacements), &workspace);
    } else {
      error = blaze_noise_voronoi_generate_custom_nd(&generator, coordinates, dimensions, b_noise_nd_test_manhattan, b_noise_nd_test_manhattan, NULL,
                                                     2U, 4U, features, displacements, NEXUS_ARRAY_SIZE_ELEMENTS(displacements), &workspace);
    }

    NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "High-dimensional tie search failed");

    for (rank = 0U; rank < 4U; rank++) {
      for (axis = 0U; axis < dimensions; axis++) {
        cell[axis] = rank != 0U && axis == (uint_large)(rank - 1U) ? -1 : 0;
      }

      NEXUS_PROGRAM_ASSERT_ALWAYS(features[rank].identifier == b_noise_nd_test_cell_identifier(&generator, cell, dimensions, &workspace),
                                  "High-dimensional ties left canonical order");
    }
  }
}

int main(void) {
  b_noise_nd_test_lattice();
  b_noise_nd_test_value_reference();
  b_noise_nd_test_continuity();
  b_noise_nd_test_voronoi();
  b_noise_nd_test_voronoi_ties();

  return 0;
}
