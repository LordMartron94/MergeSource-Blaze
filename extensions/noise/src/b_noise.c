#include <nexus.h>

#include <blaze.h>

#include "../blaze_noise.h"

/* -------------------------------------------------------------------------- */
/* SHARED                                                                     */
/* -------------------------------------------------------------------------- */

static boolean b_noise_is_finite(real64 value) {
  return value >= -REAL64_MAX_VAL && value <= REAL64_MAX_VAL;
}

static boolean b_noise_coordinates_are_finite(real64 x, real64 y, real64 z) {
  return b_noise_is_finite(x) && b_noise_is_finite(y) && b_noise_is_finite(z);
}

/* Summary: returns a finite coordinate's cell fraction and writes both periodic lattice indices around it. */
static real64 b_noise_lattice_axis_split(real64 coordinate, uint32 period, uint32 out_lattice[2]) {
  real64 floor_coordinate;
  real64 wrapped_coordinate;

  /* Reduce floating lattice coordinates before any integer conversion. */
  floor_coordinate   = blaze_numerics_floorf64(coordinate);
  wrapped_coordinate = blaze_numerics_fmodf64(floor_coordinate, (real64)period);

  if (wrapped_coordinate < 0.0) {
    wrapped_coordinate += (real64)period;
  }

  out_lattice[0] = (uint32)wrapped_coordinate;
  out_lattice[1] = out_lattice[0] + 1U == period ? 0U : out_lattice[0] + 1U;

  return coordinate - floor_coordinate;
}

static void b_noise_period_reset(BNoiseGenerator *generator) {
  generator->_period[0] = 256U;
  generator->_period[1] = 256U;
  generator->_period[2] = 256U;
}

NexusError *blaze_noise_period_set(BNoiseGenerator *generator, uint32 period_x, uint32 period_y, uint32 period_z) {
  NEXUS_PROGRAM_PRECONDITION(generator != NULL, "Noise generator must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(generator->_initialized, "Noise generator must be initialized");
  NEXUS_PROGRAM_PRECONDITION(generator->kind == BNGK_PERLIN || generator->kind == BNGK_VALUE,
                             "Only Perlin and value generators have a configurable period");

  if (period_x == 0U || period_x > 256U || period_y == 0U || period_y > 256U || period_z == 0U || period_z > 256U) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_NOISE_INVALID_PERIOD, "%s", "noise periods must be in [1, 256]");
  }

  generator->_period[0] = (uint16)period_x;
  generator->_period[1] = (uint16)period_y;
  generator->_period[2] = (uint16)period_z;

  return NEXUS_PROGRAM_ERROR_SUCCESS();
}

/* -------------------------------------------------------------------------- */
/* PERLIN                                                                     */
/* -------------------------------------------------------------------------- */

void blaze_noise_perlin_initialize(BNoiseGenerator *generator, uint64 seed) {
  NexusRandomGenerator random_generator;
  uint32               permutation_index;
  uint32               gradient_index;
  NexusError          *error;

  NEXUS_PROGRAM_PRECONDITION(generator != NULL, "Perlin generator must not be NULL");

  generator->_initialized = FALSE;
  generator->kind         = BNGK_PERLIN;
  generator->_seed        = seed;
  nexus_random_generator_initialize_splitmix64(&random_generator, seed);

  for (permutation_index = 0; permutation_index < 256U; permutation_index++) {
    generator->_permutation_table[permutation_index] = (uint8)permutation_index;
  }

  error = nexus_data_shuffle(generator->_permutation_table, NEXUS_SIZEOF(generator->_permutation_table[0]), 256U, &random_generator);
  if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
    NEXUS_PROGRAM_PANIC_ERROR(error);
  }

  for (gradient_index = 0; gradient_index < 256U; gradient_index++) {
    real64       length_squared;
    BVector3f64 *gradient;

    gradient = &generator->_noise_generator_data._perlin_original._gradient_table[gradient_index];
    for (;;) {
      error = nexus_random_generator_real64_range_get(&random_generator, -1.0, 1.0, &gradient->x);
      if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
        NEXUS_PROGRAM_PANIC_ERROR(error);
      }

      error = nexus_random_generator_real64_range_get(&random_generator, -1.0, 1.0, &gradient->y);
      if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
        NEXUS_PROGRAM_PANIC_ERROR(error);
      }

      error = nexus_random_generator_real64_range_get(&random_generator, -1.0, 1.0, &gradient->z);
      if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
        NEXUS_PROGRAM_PANIC_ERROR(error);
      }

      length_squared = blaze_vector3f64_dot(*gradient, *gradient);
      if (length_squared > 0.0 && length_squared <= 1.0) {
        *gradient = blaze_vector3f64_divide_scalar(*gradient, blaze_numerics_sqrtf64(length_squared));
        break;
      }
    }
  }

  b_noise_period_reset(generator);
  generator->_initialized = TRUE;
}

real64 blaze_noise_perlin_generate(const BNoiseGenerator *generator, real64 x, real64 y, real64 z) {
  uint32 lattice_x[2];
  uint32 lattice_y[2];
  uint32 lattice_z[2];
  real64 offset_x;
  real64 offset_y;
  real64 offset_z;

  uint32       corner_x;
  uint32       corner_y;
  uint32       corner_z;
  const uint8 *permutation_table;
  real64       corner_contributions[8];

  real64 fade_x;
  real64 fade_y;
  real64 fade_z;
  real64 interpolation_x_y0_z0;
  real64 interpolation_x_y1_z0;
  real64 interpolation_x_y0_z1;
  real64 interpolation_x_y1_z1;
  real64 interpolation_y_z0;
  real64 interpolation_y_z1;

  NEXUS_PROGRAM_PRECONDITION(generator != NULL, "Perlin generator must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(generator->_initialized, "Perlin generator must be initialized");
  NEXUS_PROGRAM_PRECONDITION(generator->kind == BNGK_PERLIN, "Perlin sampling requires BNGK_PERLIN state");
  NEXUS_PROGRAM_PRECONDITION(x >= -REAL64_MAX_VAL && x <= REAL64_MAX_VAL, "Perlin x coordinate must be finite");
  NEXUS_PROGRAM_PRECONDITION(y >= -REAL64_MAX_VAL && y <= REAL64_MAX_VAL, "Perlin y coordinate must be finite");
  NEXUS_PROGRAM_PRECONDITION(z >= -REAL64_MAX_VAL && z <= REAL64_MAX_VAL, "Perlin z coordinate must be finite");

  permutation_table = generator->_permutation_table;
  offset_x          = b_noise_lattice_axis_split(x, generator->_period[0], lattice_x);
  offset_y          = b_noise_lattice_axis_split(y, generator->_period[1], lattice_y);
  offset_z          = b_noise_lattice_axis_split(z, generator->_period[2], lattice_z);

  for (corner_x = 0; corner_x < 2U; corner_x++) {
    uint8 hash_x;

    hash_x = permutation_table[lattice_x[corner_x]];
    for (corner_y = 0; corner_y < 2U; corner_y++) {
      uint8 hash_xy;

      hash_xy = permutation_table[(hash_x + lattice_y[corner_y]) & 255U];
      for (corner_z = 0; corner_z < 2U; corner_z++) {
        BVector3f64        displacement;
        uint8              corner_hash;
        const BVector3f64 *gradient;

        corner_hash    = permutation_table[(hash_xy + lattice_z[corner_z]) & 255U];
        displacement.x = offset_x - (real64)corner_x;
        displacement.y = offset_y - (real64)corner_y;
        displacement.z = offset_z - (real64)corner_z;

        gradient = &generator->_noise_generator_data._perlin_original._gradient_table[corner_hash];

        corner_contributions[NEXUS_INDEX_FLATTEN_3D_ROW_MAJOR(corner_x, corner_y, corner_z, 2, 2)] = blaze_vector3f64_dot(*gradient, displacement);
      }
    }
  }

  fade_x = (offset_x * offset_x) * (3.0 - (2.0 * offset_x));
  fade_y = (offset_y * offset_y) * (3.0 - (2.0 * offset_y));
  fade_z = (offset_z * offset_z) * (3.0 - (2.0 * offset_z));

  interpolation_x_y0_z0 = blaze_numerics_lerpf64(corner_contributions[NEXUS_INDEX_FLATTEN_3D_ROW_MAJOR(0, 0, 0, 2, 2)],
                                                 corner_contributions[NEXUS_INDEX_FLATTEN_3D_ROW_MAJOR(1, 0, 0, 2, 2)], fade_x);
  interpolation_x_y1_z0 = blaze_numerics_lerpf64(corner_contributions[NEXUS_INDEX_FLATTEN_3D_ROW_MAJOR(0, 1, 0, 2, 2)],
                                                 corner_contributions[NEXUS_INDEX_FLATTEN_3D_ROW_MAJOR(1, 1, 0, 2, 2)], fade_x);
  interpolation_x_y0_z1 = blaze_numerics_lerpf64(corner_contributions[NEXUS_INDEX_FLATTEN_3D_ROW_MAJOR(0, 0, 1, 2, 2)],
                                                 corner_contributions[NEXUS_INDEX_FLATTEN_3D_ROW_MAJOR(1, 0, 1, 2, 2)], fade_x);
  interpolation_x_y1_z1 = blaze_numerics_lerpf64(corner_contributions[NEXUS_INDEX_FLATTEN_3D_ROW_MAJOR(0, 1, 1, 2, 2)],
                                                 corner_contributions[NEXUS_INDEX_FLATTEN_3D_ROW_MAJOR(1, 1, 1, 2, 2)], fade_x);
  interpolation_y_z0    = blaze_numerics_lerpf64(interpolation_x_y0_z0, interpolation_x_y1_z0, fade_y);
  interpolation_y_z1    = blaze_numerics_lerpf64(interpolation_x_y0_z1, interpolation_x_y1_z1, fade_y);

  return blaze_numerics_lerpf64(interpolation_y_z0, interpolation_y_z1, fade_z);
}

real64 blaze_noise_perlin_improved_generate(const BNoiseGenerator *generator, real64 x, real64 y, real64 z) {
  uint32 lattice_x[2];
  uint32 lattice_y[2];
  uint32 lattice_z[2];
  real64 offset_x;
  real64 offset_y;
  real64 offset_z;

  uint32       corner_x;
  uint32       corner_y;
  uint32       corner_z;
  const uint8 *permutation_table;
  real64       corner_contributions[8];

  real64 fade_x;
  real64 fade_y;
  real64 fade_z;
  real64 interpolation_x_y0_z0;
  real64 interpolation_x_y1_z0;
  real64 interpolation_x_y0_z1;
  real64 interpolation_x_y1_z1;
  real64 interpolation_y_z0;
  real64 interpolation_y_z1;

  NEXUS_PROGRAM_PRECONDITION(generator != NULL, "Perlin generator must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(generator->_initialized, "Perlin generator must be initialized");
  NEXUS_PROGRAM_PRECONDITION(generator->kind == BNGK_PERLIN, "Perlin sampling requires BNGK_PERLIN state");
  NEXUS_PROGRAM_PRECONDITION(x >= -REAL64_MAX_VAL && x <= REAL64_MAX_VAL, "Perlin x coordinate must be finite");
  NEXUS_PROGRAM_PRECONDITION(y >= -REAL64_MAX_VAL && y <= REAL64_MAX_VAL, "Perlin y coordinate must be finite");
  NEXUS_PROGRAM_PRECONDITION(z >= -REAL64_MAX_VAL && z <= REAL64_MAX_VAL, "Perlin z coordinate must be finite");

  permutation_table = generator->_permutation_table;
  offset_x          = b_noise_lattice_axis_split(x, generator->_period[0], lattice_x);
  offset_y          = b_noise_lattice_axis_split(y, generator->_period[1], lattice_y);
  offset_z          = b_noise_lattice_axis_split(z, generator->_period[2], lattice_z);

  for (corner_x = 0; corner_x < 2U; corner_x++) {
    uint8 hash_x;

    hash_x = permutation_table[lattice_x[corner_x]];
    for (corner_y = 0; corner_y < 2U; corner_y++) {
      uint8 hash_xy;

      hash_xy = permutation_table[(hash_x + lattice_y[corner_y]) & 255U];
      for (corner_z = 0; corner_z < 2U; corner_z++) {
        BVector3f64 displacement;
        uint8       corner_hash;
        uint32      gradient_selector;
        real64      first_component;
        real64      second_component;
        real64      gradient_dot;

        corner_hash    = permutation_table[(hash_xy + lattice_z[corner_z]) & 255U];
        displacement.x = offset_x - (real64)corner_x;
        displacement.y = offset_y - (real64)corner_y;
        displacement.z = offset_z - (real64)corner_z;

        gradient_selector = corner_hash & 15U;
        first_component   = gradient_selector < 8U ? displacement.x : displacement.y;
        if (gradient_selector < 4U) {
          second_component = displacement.y;
        } else if (gradient_selector == 12U || gradient_selector == 14U) {
          second_component = displacement.x;
        } else {
          second_component = displacement.z;
        }

        if ((gradient_selector & 1U) != 0) {
          first_component = -first_component;
        }

        if ((gradient_selector & 2U) != 0) {
          second_component = -second_component;
        }

        gradient_dot = first_component + second_component;

        corner_contributions[NEXUS_INDEX_FLATTEN_3D_ROW_MAJOR(corner_x, corner_y, corner_z, 2, 2)] = gradient_dot;
      }
    }
  }

  fade_x = (offset_x * offset_x * offset_x) * ((offset_x * ((6.0 * offset_x) - 15.0)) + 10.0);
  fade_y = (offset_y * offset_y * offset_y) * ((offset_y * ((6.0 * offset_y) - 15.0)) + 10.0);
  fade_z = (offset_z * offset_z * offset_z) * ((offset_z * ((6.0 * offset_z) - 15.0)) + 10.0);

  interpolation_x_y0_z0 = blaze_numerics_lerpf64(corner_contributions[NEXUS_INDEX_FLATTEN_3D_ROW_MAJOR(0, 0, 0, 2, 2)],
                                                 corner_contributions[NEXUS_INDEX_FLATTEN_3D_ROW_MAJOR(1, 0, 0, 2, 2)], fade_x);
  interpolation_x_y1_z0 = blaze_numerics_lerpf64(corner_contributions[NEXUS_INDEX_FLATTEN_3D_ROW_MAJOR(0, 1, 0, 2, 2)],
                                                 corner_contributions[NEXUS_INDEX_FLATTEN_3D_ROW_MAJOR(1, 1, 0, 2, 2)], fade_x);
  interpolation_x_y0_z1 = blaze_numerics_lerpf64(corner_contributions[NEXUS_INDEX_FLATTEN_3D_ROW_MAJOR(0, 0, 1, 2, 2)],
                                                 corner_contributions[NEXUS_INDEX_FLATTEN_3D_ROW_MAJOR(1, 0, 1, 2, 2)], fade_x);
  interpolation_x_y1_z1 = blaze_numerics_lerpf64(corner_contributions[NEXUS_INDEX_FLATTEN_3D_ROW_MAJOR(0, 1, 1, 2, 2)],
                                                 corner_contributions[NEXUS_INDEX_FLATTEN_3D_ROW_MAJOR(1, 1, 1, 2, 2)], fade_x);
  interpolation_y_z0    = blaze_numerics_lerpf64(interpolation_x_y0_z0, interpolation_x_y1_z0, fade_y);
  interpolation_y_z1    = blaze_numerics_lerpf64(interpolation_x_y0_z1, interpolation_x_y1_z1, fade_y);

  return blaze_numerics_lerpf64(interpolation_y_z0, interpolation_y_z1, fade_z);
}

/* -------------------------------------------------------------------------- */
/* SIMPLEX                                                                    */
/* -------------------------------------------------------------------------- */

void blaze_noise_simplex_initialize(BNoiseGenerator *generator, uint64 seed) {
  NexusRandomGenerator random_generator;
  uint32               permutation_index;
  NexusError          *error;

  NEXUS_PROGRAM_PRECONDITION(generator != NULL, "Simplex generator must not be NULL");

  generator->_initialized = FALSE;
  generator->kind         = BNGK_SIMPLEX;
  generator->_seed        = seed;
  nexus_random_generator_initialize_splitmix64(&random_generator, seed);

  for (permutation_index = 0; permutation_index < 256U; permutation_index++) {
    generator->_permutation_table[permutation_index] = (uint8)permutation_index;
  }

  error = nexus_data_shuffle(generator->_permutation_table, NEXUS_SIZEOF(generator->_permutation_table[0]), 256U, &random_generator);
  if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
    NEXUS_PROGRAM_PANIC_ERROR(error);
  }

  generator->_initialized = TRUE;
}

real64 blaze_noise_simplex_generate(const BNoiseGenerator *generator, real64 x, real64 y, real64 z) {
  static const BVector3f64 edge_gradients[12] = {{1, 1, 0},  {-1, 1, 0},  {1, -1, 0}, {-1, -1, 0}, {1, 0, 1},  {-1, 0, 1},
                                                 {1, 0, -1}, {-1, 0, -1}, {0, 1, 1},  {0, -1, 1},  {0, 1, -1}, {0, -1, -1}};
  const real64             skew_factor        = 1.0 / 3.0;
  const real64             unskew_factor      = 1.0 / 6.0;
  const uint8             *permutation_table;
  uint32                   corner_lattice_offsets[4][3] = {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {1, 1, 1}};
  real64                   bounded_x;
  real64                   bounded_y;
  real64                   bounded_z;
  real64                   skew_offset;
  real64                   floor_x;
  real64                   floor_y;
  real64                   floor_z;
  real64                   origin_unskew;
  real64                   origin_offset_x;
  real64                   origin_offset_y;
  real64                   origin_offset_z;
  uint32                   cell_x;
  uint32                   cell_y;
  uint32                   cell_z;
  uint32                   corner_index;
  real64                   contribution_sum;

  NEXUS_PROGRAM_PRECONDITION(generator != NULL, "Simplex generator must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(generator->_initialized, "Simplex generator must be initialized");
  NEXUS_PROGRAM_PRECONDITION(generator->kind == BNGK_SIMPLEX, "Simplex sampling requires BNGK_SIMPLEX state");
  NEXUS_PROGRAM_PRECONDITION(x >= -REAL64_MAX_VAL && x <= REAL64_MAX_VAL, "Simplex x coordinate must be finite");
  NEXUS_PROGRAM_PRECONDITION(y >= -REAL64_MAX_VAL && y <= REAL64_MAX_VAL, "Simplex y coordinate must be finite");
  NEXUS_PROGRAM_PRECONDITION(z >= -REAL64_MAX_VAL && z <= REAL64_MAX_VAL, "Simplex z coordinate must be finite");

  /*
  A 768-unit Cartesian axis shift skews to lattice shifts (1024, 256, 256),
  up to axis order. Each is a multiple of the permutation period. Reduce
  before summing so even extreme finite coordinates cannot overflow the skew.
  Ordinary coordinates need no modulo call.
  */
  bounded_x         = (x <= -768.0 || x >= 768.0) ? blaze_numerics_fmodf64(x, 768.0) : x;
  bounded_y         = (y <= -768.0 || y >= 768.0) ? blaze_numerics_fmodf64(y, 768.0) : y;
  bounded_z         = (z <= -768.0 || z >= 768.0) ? blaze_numerics_fmodf64(z, 768.0) : z;
  permutation_table = generator->_permutation_table;

  skew_offset     = (bounded_x + bounded_y + bounded_z) * skew_factor;
  floor_x         = blaze_numerics_floorf64(bounded_x + skew_offset);
  floor_y         = blaze_numerics_floorf64(bounded_y + skew_offset);
  floor_z         = blaze_numerics_floorf64(bounded_z + skew_offset);
  origin_unskew   = (floor_x + floor_y + floor_z) * unskew_factor;
  origin_offset_x = bounded_x - (floor_x - origin_unskew);
  origin_offset_y = bounded_y - (floor_y - origin_unskew);
  origin_offset_z = bounded_z - (floor_z - origin_unskew);

  /* Rank the offsets to select one of the six enclosing tetrahedra. */
  if (origin_offset_x >= origin_offset_y) {
    if (origin_offset_y >= origin_offset_z) {
      /* X, Y, Z traversal. */
      corner_lattice_offsets[1][0] = 1U;
      corner_lattice_offsets[2][0] = 1U;
      corner_lattice_offsets[2][1] = 1U;
    } else if (origin_offset_x >= origin_offset_z) {
      /* X, Z, Y traversal. */
      corner_lattice_offsets[1][0] = 1U;
      corner_lattice_offsets[2][0] = 1U;
      corner_lattice_offsets[2][2] = 1U;
    } else {
      /* Z, X, Y traversal. */
      corner_lattice_offsets[1][2] = 1U;
      corner_lattice_offsets[2][0] = 1U;
      corner_lattice_offsets[2][2] = 1U;
    }
  } else {
    if (origin_offset_y < origin_offset_z) {
      /* Z, Y, X traversal. */
      corner_lattice_offsets[1][2] = 1U;
      corner_lattice_offsets[2][1] = 1U;
      corner_lattice_offsets[2][2] = 1U;
    } else if (origin_offset_x < origin_offset_z) {
      /* Y, Z, X traversal. */
      corner_lattice_offsets[1][1] = 1U;
      corner_lattice_offsets[2][1] = 1U;
      corner_lattice_offsets[2][2] = 1U;
    } else {
      /* Y, X, Z traversal. */
      corner_lattice_offsets[1][1] = 1U;
      corner_lattice_offsets[2][0] = 1U;
      corner_lattice_offsets[2][1] = 1U;
    }
  }

  /* Bounded floors lie in [-1536, 1536]; convert signed before masking. */
  cell_x           = (uint32)(int32)floor_x & 255U;
  cell_y           = (uint32)(int32)floor_y & 255U;
  cell_z           = (uint32)(int32)floor_z & 255U;
  contribution_sum = 0.0;

  for (corner_index = 0; corner_index < 4U; corner_index++) {
    BVector3f64        displacement;
    const BVector3f64 *gradient;
    real64             corner_unskew;
    real64             attenuation;
    real64             gradient_projection;
    uint8              hash_x;
    uint8              hash_xy;
    uint8              corner_hash;

    corner_unskew  = (real64)corner_index * unskew_factor;
    displacement.x = origin_offset_x - (real64)corner_lattice_offsets[corner_index][0] + corner_unskew;
    displacement.y = origin_offset_y - (real64)corner_lattice_offsets[corner_index][1] + corner_unskew;
    displacement.z = origin_offset_z - (real64)corner_lattice_offsets[corner_index][2] + corner_unskew;
    attenuation    = 0.6 - (displacement.x * displacement.x) - (displacement.y * displacement.y) - (displacement.z * displacement.z);

    if (attenuation > 0.0) {
      hash_x              = permutation_table[(cell_x + corner_lattice_offsets[corner_index][0]) & 255U];
      hash_xy             = permutation_table[(hash_x + cell_y + corner_lattice_offsets[corner_index][1]) & 255U];
      corner_hash         = permutation_table[(hash_xy + cell_z + corner_lattice_offsets[corner_index][2]) & 255U];
      gradient            = &edge_gradients[corner_hash % 12U];
      gradient_projection = (gradient->x * displacement.x) + (gradient->y * displacement.y) + (gradient->z * displacement.z);
      attenuation *= attenuation;
      contribution_sum += attenuation * attenuation * gradient_projection;
    }
  }

  return 32.0 * contribution_sum;
}

/* -------------------------------------------------------------------------- */
/* VALUE                                                                      */
/* -------------------------------------------------------------------------- */

static real64 b_noise_value_weight(BNoiseInterpolation interpolation, real64 offset) {
  if (interpolation == BNI_LINEAR) {
    return offset;
  }

  if (interpolation == BNI_CUBIC) {
    return (offset * offset) * (3.0 - (2.0 * offset));
  }

  return (offset * offset * offset) * ((offset * ((6.0 * offset) - 15.0)) + 10.0);
}

void blaze_noise_value_initialize(BNoiseGenerator *generator, uint64 seed) {
  NexusRandomGenerator random_generator;
  uint32               permutation_index;
  uint32               value_index;
  NexusError          *error;

  NEXUS_PROGRAM_PRECONDITION(generator != NULL, "Value generator must not be NULL");

  generator->_initialized = FALSE;
  generator->kind         = BNGK_VALUE;
  generator->_seed        = seed;
  nexus_random_generator_initialize_splitmix64(&random_generator, seed);

  for (permutation_index = 0; permutation_index < 256U; permutation_index++) {
    generator->_permutation_table[permutation_index] = (uint8)permutation_index;
  }

  error = nexus_data_shuffle(generator->_permutation_table, NEXUS_SIZEOF(generator->_permutation_table[0]), 256U, &random_generator);
  if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
    NEXUS_PROGRAM_PANIC_ERROR(error);
  }

  for (value_index = 0; value_index < 256U; value_index++) {
    error = nexus_random_generator_real64_range_get(&random_generator, -1.0, 1.0, &generator->_noise_generator_data._value._value_table[value_index]);
    if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
      NEXUS_PROGRAM_PANIC_ERROR(error);
    }
  }

  generator->_noise_generator_data._value._interpolation = BNI_QUINTIC;
  b_noise_period_reset(generator);
  generator->_initialized = TRUE;
}

NexusError *blaze_noise_value_interpolation_set(BNoiseGenerator *generator, BNoiseInterpolation interpolation) {
  NEXUS_PROGRAM_PRECONDITION(generator != NULL, "Value generator must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(generator->_initialized, "Value generator must be initialized");
  NEXUS_PROGRAM_PRECONDITION(generator->kind == BNGK_VALUE, "Interpolation applies to BNGK_VALUE state");

  if ((uint32)interpolation >= (uint32)BNI_COUNT) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_NOISE_INVALID_INTERPOLATION, "%s", "unknown value noise interpolation");
  }

  generator->_noise_generator_data._value._interpolation = interpolation;

  return NEXUS_PROGRAM_ERROR_SUCCESS();
}

real64 blaze_noise_value_generate(const BNoiseGenerator *generator, real64 x, real64 y, real64 z) {
  const uint8  *permutation_table;
  const real64 *value_table;
  uint32        lattice_x[2];
  uint32        lattice_y[2];
  uint32        lattice_z[2];
  real64        offset_x;
  real64        offset_y;
  real64        offset_z;
  uint32        corner_x;
  uint32        corner_y;
  uint32        corner_z;
  real64        corner_values[8];
  real64        fade_x;
  real64        fade_y;
  real64        fade_z;
  real64        interpolation_x_y0_z0;
  real64        interpolation_x_y1_z0;
  real64        interpolation_x_y0_z1;
  real64        interpolation_x_y1_z1;
  real64        interpolation_y_z0;
  real64        interpolation_y_z1;

  NEXUS_PROGRAM_PRECONDITION(generator != NULL, "Value generator must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(generator->_initialized, "Value generator must be initialized");
  NEXUS_PROGRAM_PRECONDITION(generator->kind == BNGK_VALUE, "Value sampling requires BNGK_VALUE state");
  NEXUS_PROGRAM_PRECONDITION(x >= -REAL64_MAX_VAL && x <= REAL64_MAX_VAL, "Value x coordinate must be finite");
  NEXUS_PROGRAM_PRECONDITION(y >= -REAL64_MAX_VAL && y <= REAL64_MAX_VAL, "Value y coordinate must be finite");
  NEXUS_PROGRAM_PRECONDITION(z >= -REAL64_MAX_VAL && z <= REAL64_MAX_VAL, "Value z coordinate must be finite");

  permutation_table = generator->_permutation_table;
  value_table       = generator->_noise_generator_data._value._value_table;
  offset_x          = b_noise_lattice_axis_split(x, generator->_period[0], lattice_x);
  offset_y          = b_noise_lattice_axis_split(y, generator->_period[1], lattice_y);
  offset_z          = b_noise_lattice_axis_split(z, generator->_period[2], lattice_z);

  for (corner_x = 0; corner_x < 2U; corner_x++) {
    uint8 hash_x;

    hash_x = permutation_table[lattice_x[corner_x]];

    for (corner_y = 0; corner_y < 2U; corner_y++) {
      uint8 hash_xy;

      hash_xy = permutation_table[(hash_x + lattice_y[corner_y]) & 255U];

      for (corner_z = 0; corner_z < 2U; corner_z++) {
        uint8 corner_hash;

        corner_hash = permutation_table[(hash_xy + lattice_z[corner_z]) & 255U];
        corner_values[NEXUS_INDEX_FLATTEN_3D_ROW_MAJOR(corner_x, corner_y, corner_z, 2, 2)] = value_table[corner_hash];
      }
    }
  }

  fade_x = b_noise_value_weight(generator->_noise_generator_data._value._interpolation, offset_x);
  fade_y = b_noise_value_weight(generator->_noise_generator_data._value._interpolation, offset_y);
  fade_z = b_noise_value_weight(generator->_noise_generator_data._value._interpolation, offset_z);

  interpolation_x_y0_z0 = blaze_numerics_lerpf64(corner_values[NEXUS_INDEX_FLATTEN_3D_ROW_MAJOR(0, 0, 0, 2, 2)],
                                                 corner_values[NEXUS_INDEX_FLATTEN_3D_ROW_MAJOR(1, 0, 0, 2, 2)], fade_x);
  interpolation_x_y1_z0 = blaze_numerics_lerpf64(corner_values[NEXUS_INDEX_FLATTEN_3D_ROW_MAJOR(0, 1, 0, 2, 2)],
                                                 corner_values[NEXUS_INDEX_FLATTEN_3D_ROW_MAJOR(1, 1, 0, 2, 2)], fade_x);
  interpolation_x_y0_z1 = blaze_numerics_lerpf64(corner_values[NEXUS_INDEX_FLATTEN_3D_ROW_MAJOR(0, 0, 1, 2, 2)],
                                                 corner_values[NEXUS_INDEX_FLATTEN_3D_ROW_MAJOR(1, 0, 1, 2, 2)], fade_x);
  interpolation_x_y1_z1 = blaze_numerics_lerpf64(corner_values[NEXUS_INDEX_FLATTEN_3D_ROW_MAJOR(0, 1, 1, 2, 2)],
                                                 corner_values[NEXUS_INDEX_FLATTEN_3D_ROW_MAJOR(1, 1, 1, 2, 2)], fade_x);
  interpolation_y_z0    = blaze_numerics_lerpf64(interpolation_x_y0_z0, interpolation_x_y1_z0, fade_y);
  interpolation_y_z1    = blaze_numerics_lerpf64(interpolation_x_y0_z1, interpolation_x_y1_z1, fade_y);

  return blaze_numerics_lerpf64(interpolation_y_z0, interpolation_y_z1, fade_z);
}

/* -------------------------------------------------------------------------- */
/* VORONOI                                                                    */
/* -------------------------------------------------------------------------- */

/*
A search ranks features by distance, then by canonical position: cell shells outward from the origin cell, cell
offsets lexicographically (x, y, z) within a shell, then feature index within the cell. Positions, not the order
cells are visited in, settle equal distances, so the traversal is free to visit likely cells first.
The per-cell functions are force-inlined into both traversals: left out of line, the search measured slower.
*/
#define B_NOISE_VORONOI_CELL_POSITIONS 16U /* more than the nine features a cell may hold */
#define B_NOISE_VORONOI_OUTER_RANK     28U /* first cell rank past the origin cell and its 3x3x3 block */

/* Relative margin of the inexact Minkowski shortcuts, far wider than the rounding error of the norm. */
#define B_NOISE_VORONOI_BOUND_MARGIN 1.0e-12
/* Above this many axes the norm's rounding error nears that margin, so the Euclidean shortcut is switched off. */
#define B_NOISE_VORONOI_HOELDER_AXES_MAX 1024U

typedef struct BNoiseVoronoiMetric {
  BNoiseDistanceMethod method;
  real64               minkowski_exponent;
} BNoiseVoronoiMetric;

/* State of one search, shared by the shell traversal and the per-cell visit. */
typedef struct BNoiseVoronoiSearch {
  const BNoiseGenerator            *generator;
  BNoiseDistanceFunction           *distance;
  BNoiseDistanceLowerBoundFunction *lower_bound;
  void                             *user_data;
  /* The default metrics: distance and bound are the squared length, computed in place of both callbacks. */
  boolean squared_euclidean;
  /* The built-in Minkowski metric: cheaper norms decide most cells and features without its powers. */
  boolean minkowski;
  real64  minkowski_square_scale; /* squared factor at which the Euclidean norm bounds it from below */

  int64  origin_cell[3];
  real64 fractions[3];
  real64 jitter;

  BNoiseVoronoiFeature features[BLAZE_NOISE_VORONOI_RANK_MAX]; /* nearest first */
  uint64               positions[BLAZE_NOISE_VORONOI_RANK_MAX];
  uint32               feature_count;
  uint32               found_count;
} BNoiseVoronoiSearch;

/* Shared by point distances and box bounds for the monotone built-in norms. */
static real64 b_noise_voronoi_metric_distance(real64 displacement_x, real64 displacement_y, real64 displacement_z, void *user_data) {
  const BNoiseVoronoiMetric *metric;
  real64                     absolute_x;
  real64                     absolute_y;
  real64                     absolute_z;
  real64                     maximum_component;
  real64                     powered_sum;

  metric     = (const BNoiseVoronoiMetric *)user_data;
  absolute_x = blaze_numerics_fabsf64(displacement_x);
  absolute_y = blaze_numerics_fabsf64(displacement_y);
  absolute_z = blaze_numerics_fabsf64(displacement_z);

  if (metric->method == BNDM_SQUARED_EUCLIDEAN) {
    return (absolute_x * absolute_x) + (absolute_y * absolute_y) + (absolute_z * absolute_z);
  }

  if (metric->method == BNDM_MANHATTAN) {
    return absolute_x + absolute_y + absolute_z;
  }

  maximum_component = absolute_x > absolute_y ? absolute_x : absolute_y;
  maximum_component = maximum_component > absolute_z ? maximum_component : absolute_z;

  if (metric->method == BNDM_CHEBYSHEV || maximum_component == 0.0) {
    return maximum_component;
  }

  powered_sum = blaze_numerics_powf64(absolute_x / maximum_component, metric->minkowski_exponent) +
                blaze_numerics_powf64(absolute_y / maximum_component, metric->minkowski_exponent) +
                blaze_numerics_powf64(absolute_z / maximum_component, metric->minkowski_exponent);

  return maximum_component * blaze_numerics_powf64(powered_sum, 1.0 / metric->minkowski_exponent);
}

/* Summary: writes one axis of a cell key. Canonical byte order keeps cell seeds independent of host endianness. */
static NEXUS_FORCE_INLINE void b_noise_voronoi_cell_key_set(uint64 *key_words, uint_large axis, int64 cell) {
  static const union {
    uint16 value;
    byte   bytes[2];
  } host_order = {1U};

  if (host_order.bytes[0] == 1U) {
    key_words[axis] = (uint64)cell;
  } else {
    nexus_bits_uint64_to_bytes_lsb((byte *)(key_words + axis), (uint64)cell);
  }
}

/*
Summary: whether a Euclidean length proves that a Minkowski norm exceeds worst, beyond a rounding margin.
Description:
  By Hoelder the norm is at least that length, times n^(1/p - 1/2) over n axes when p exceeds two.
Params: square_scale  the square of that factor; zero switches the test off
*/
static boolean b_noise_voronoi_minkowski_rejects(real64 worst, real64 squared_sum, real64 square_scale) {
  /* The square of a tinier worst distance could underflow, so the test stands down there. */
  return worst > 1.0e-100 && (squared_sum * square_scale) > (worst * worst) * (1.0 + B_NOISE_VORONOI_BOUND_MARGIN);
}

/* Summary: smallest absolute displacement on one axis to any feature of the cell at offset. */
static real64 b_noise_voronoi_axis_minimum(int64 offset, real64 fraction, real64 feature_low, real64 feature_high) {
  real64 ahead;
  real64 behind;

  ahead  = ((real64)offset + feature_low) - fraction;
  behind = fraction - ((real64)offset + feature_high);
  /* At most one of the two is positive, so their maximum is that one; written to compile without branches. */
  ahead = ahead > behind ? ahead : behind;

  return ahead > 0.0 ? ahead : 0.0;
}

static real64 b_noise_voronoi_squared_length(real64 x, real64 y, real64 z) {
  return (x * x) + (y * y) + (z * z);
}

static boolean b_noise_voronoi_precedes(real64 distance, uint64 position, real64 other_distance, uint64 other_position) {
  return distance < other_distance || (distance == other_distance && position < other_position);
}

/*
Summary: whether a full Minkowski search can keep nothing at this displacement or farther, decided without powers.
Description:
  A p-norm is at least its largest component, and the norm computed above is so exactly. The Euclidean test of
  b_noise_voronoi_minkowski_rejects excludes more.
Params: position  canonical position of the first feature that could lie there
*/
static boolean b_noise_voronoi_minkowski_excludes(const BNoiseVoronoiSearch *search, real64 x, real64 y, real64 z, uint64 position) {
  real64 worst;
  real64 largest;
  real64 component;

  worst     = search->features[search->feature_count - 1U].distance;
  largest   = blaze_numerics_fabsf64(x);
  component = blaze_numerics_fabsf64(y);
  largest   = component > largest ? component : largest;
  component = blaze_numerics_fabsf64(z);
  largest   = component > largest ? component : largest;

  if (b_noise_voronoi_precedes(worst, search->positions[search->feature_count - 1U], largest, position)) {
    return TRUE;
  }

  return b_noise_voronoi_minkowski_rejects(worst, b_noise_voronoi_squared_length(x, y, z), search->minkowski_square_scale);
}

/* Summary: keeps the nearest features sorted by distance, then canonical position. */
static NEXUS_FORCE_INLINE void b_noise_voronoi_feature_insert(BNoiseVoronoiSearch *search, const BNoiseVoronoiFeature *candidate, uint64 position) {
  uint32 slot;

  slot = search->found_count;

  if (slot == search->feature_count) {
    if (!b_noise_voronoi_precedes(candidate->distance, position, search->features[slot - 1U].distance, search->positions[slot - 1U])) {
      return;
    }

    slot--;
  } else {
    search->found_count++;
  }

  while (slot > 0U && b_noise_voronoi_precedes(candidate->distance, position, search->features[slot - 1U].distance, search->positions[slot - 1U])) {
    search->features[slot]  = search->features[slot - 1U];
    search->positions[slot] = search->positions[slot - 1U];
    slot--;
  }

  search->features[slot]  = *candidate;
  search->positions[slot] = position;
}

/* Summary: regenerates one cell's feature points from the seed and offers each to the search. */
static NEXUS_FORCE_INLINE NexusError *b_noise_voronoi_cell_visit(BNoiseVoronoiSearch *search, const int64 offsets[3], uint64 position) {
  uint64 cell_key[3];
  uint64 stream;
  uint32 axis;
  uint32 point_count;
  uint32 point_index;
  real64 count_draw;

  for (axis = 0U; axis < 3U; axis++) {
    b_noise_voronoi_cell_key_set(cell_key, axis, search->origin_cell[axis] + offsets[axis]);
  }

  /* The cell seed opens a SplitMix64 stream, drawn inline: this runs for every cell of every sample. */
  stream      = nexus_hash_xxh3_64_seeded(cell_key, NEXUS_SIZEOF(cell_key), search->generator->_noise_generator_data._voronoi._seed);
  point_count = 1U;

  if (search->generator->kind == BNGK_VORONOI_ORIGINAL) {
    count_draw = nexus_random_real64_from_uint64(nexus_random_splitmix64_next(&stream));

    while (point_count < 9U && count_draw >= search->generator->_noise_generator_data._voronoi._count_cdf[point_count - 1U]) {
      point_count++;
    }
  }

  for (point_index = 0U; point_index < point_count; point_index++) {
    BNoiseVoronoiFeature candidate;
    real64               displacement[3];
    real64               random_offset;

    for (axis = 0U; axis < 3U; axis++) {
      random_offset = nexus_random_real64_from_uint64(nexus_random_splitmix64_next(&stream));

      /* Evaluated as (cell + point) - fraction, matching the per-axis search bound under rounding. */
      displacement[axis] = ((real64)offsets[axis] + (0.5 + (search->jitter * (random_offset - 0.5)))) - search->fractions[axis];
    }

    /* Drawn from the stream, so features sharing a cell get unrelated identifiers. */
    candidate.identifier = nexus_random_splitmix64_next(&stream);

    if (search->minkowski && search->found_count == search->feature_count &&
        b_noise_voronoi_minkowski_excludes(search, displacement[0], displacement[1], displacement[2], position + point_index)) {
      continue;
    }

    candidate.displacement = blaze_vector3f64_make(displacement[0], displacement[1], displacement[2]);
    candidate.distance     = search->squared_euclidean ? b_noise_voronoi_squared_length(displacement[0], displacement[1], displacement[2])
                                                       : search->distance(displacement[0], displacement[1], displacement[2], search->user_data);

    if (!(candidate.distance >= 0.0 && candidate.distance <= REAL64_MAX_VAL)) {
      return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_NOISE_INVALID_DISTANCE_RESULT, "%s",
                                         "Voronoi distance callback returned an invalid value");
    }

    b_noise_voronoi_feature_insert(search, &candidate, position + point_index);
  }

  return NEXUS_PROGRAM_ERROR_SUCCESS();
}

void blaze_noise_voronoi_initialize(BNoiseGenerator *generator, uint64 seed) {
  NEXUS_PROGRAM_PRECONDITION(generator != NULL, "Voronoi generator must not be NULL");

  generator->_initialized                           = FALSE;
  generator->kind                                   = BNGK_VORONOI;
  generator->_seed                                  = seed;
  generator->_noise_generator_data._voronoi._seed   = seed;
  generator->_noise_generator_data._voronoi._jitter = 1.0;
  generator->_initialized                           = TRUE;
}

NexusError *blaze_noise_voronoi_original_initialize(BNoiseGenerator *generator, uint64 seed, real64 mean_feature_count) {
  real64 probability;
  real64 cumulative_probability;
  uint32 feature_count;

  NEXUS_PROGRAM_PRECONDITION(generator != NULL, "Original Voronoi generator must not be NULL");

  if (!(mean_feature_count > 0.0 && mean_feature_count <= REAL64_MAX_VAL)) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_NOISE_INVALID_DENSITY, "%s", "Poisson mean must be positive and finite");
  }

  generator->_initialized                           = FALSE;
  generator->kind                                   = BNGK_VORONOI_ORIGINAL;
  generator->_seed                                  = seed;
  generator->_noise_generator_data._voronoi._seed   = seed;
  generator->_noise_generator_data._voronoi._jitter = 1.0;
  probability                                       = blaze_numerics_expf64(-mean_feature_count);
  cumulative_probability                            = probability;

  /* Fold counts zero and one together; the tail above eight becomes nine. */
  for (feature_count = 1U; feature_count <= 8U; feature_count++) {
    probability *= mean_feature_count / (real64)feature_count;
    cumulative_probability += probability;
    generator->_noise_generator_data._voronoi._count_cdf[feature_count - 1U] = cumulative_probability < 1.0 ? cumulative_probability : 1.0;
  }

  generator->_initialized = TRUE;

  return NEXUS_PROGRAM_ERROR_SUCCESS();
}

NexusError *blaze_noise_voronoi_jitter_set(BNoiseGenerator *generator, real64 jitter) {
  NEXUS_PROGRAM_PRECONDITION(generator != NULL, "Voronoi generator must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(generator->_initialized, "Voronoi generator must be initialized");
  NEXUS_PROGRAM_PRECONDITION(generator->kind == BNGK_VORONOI, "Jitter applies to BNGK_VORONOI state");

  if (!(jitter >= 0.0 && jitter <= 1.0)) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_NOISE_INVALID_JITTER, "%s", "Voronoi jitter must be in [0, 1]");
  }

  generator->_noise_generator_data._voronoi._jitter = jitter;

  return NEXUS_PROGRAM_ERROR_SUCCESS();
}

/*
Summary: visits a cell unless its bounding box proves that none of its features can enter the search.
Description:
  Success is the shared success object, which callers compare by address: once this is inlined, that test costs a
  skipped cell nothing, where reading the code through the pointer measurably slowed searches that skip many cells.
Params: minima    smallest displacement per axis to any feature of the cell
  position  canonical position of the cell's first feature
Errors: an invalid bound callback result, or a forwarded failure of the visit.
*/
static NEXUS_FORCE_INLINE NexusError *b_noise_voronoi_cell_consider(BNoiseVoronoiSearch *search, const int64 offsets[3], const real64 minima[3],
                                                                    uint64 position) {
  NexusError *error;
  real64      worst;
  real64      bound;

  if (search->found_count == search->feature_count) {
    worst = search->features[search->feature_count - 1U].distance;

    /* The Manhattan norm bounds a Minkowski norm from above: a box well inside the worst distance needs no powers. */
    if (!(search->minkowski && (minima[0] + minima[1] + minima[2]) < worst * (1.0 - B_NOISE_VORONOI_BOUND_MARGIN))) {
      if (search->minkowski && b_noise_voronoi_minkowski_excludes(search, minima[0], minima[1], minima[2], position)) {
        return NEXUS_PROGRAM_ERROR_SUCCESS();
      }

      bound = search->squared_euclidean ? b_noise_voronoi_squared_length(minima[0], minima[1], minima[2])
                                        : search->lower_bound(minima[0], minima[1], minima[2], search->user_data);

      if (!(bound >= 0.0 && bound <= REAL64_MAX_VAL)) {
        return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_NOISE_INVALID_DISTANCE_RESULT, "%s",
                                           "Voronoi bound callback returned an invalid value");
      }

      /* As b_noise_voronoi_precedes, spelled out so the held position is read only on a tie. */
      if (bound > worst || (bound == worst && search->positions[search->feature_count - 1U] < position)) {
        return NEXUS_PROGRAM_ERROR_SUCCESS();
      }
    }
  }

  error = b_noise_voronoi_cell_visit(search, offsets, position);

  if (error != NEXUS_PROGRAM_ERROR_SUCCESS()) {
    return NEXUS_PROGRAM_ERRORS_FORWARD(error);
  }

  return NEXUS_PROGRAM_ERROR_SUCCESS();
}

/*
The 26 neighbours of the origin cell, likeliest first. On each axis 1 stands for the side the sample is nearer to
and -1 for the other, so cells across near faces come first: close to sorting them by bound, at no cost.
*/
static const int8 b_noise_voronoi_neighbour_steps[26][3] = {{0, 0, 1},   {0, 1, 0},   {1, 0, 0},   {0, 1, 1},   {1, 0, 1},   {1, 1, 0},   {1, 1, 1},
                                                            {-1, 0, 0},  {0, -1, 0},  {0, 0, -1},  {-1, 0, 1},  {-1, 1, 0},  {0, -1, 1},  {0, 1, -1},
                                                            {1, -1, 0},  {1, 0, -1},  {-1, 1, 1},  {1, -1, 1},  {1, 1, -1},  {-1, -1, 0}, {-1, 0, -1},
                                                            {0, -1, -1}, {-1, -1, 1}, {-1, 1, -1}, {1, -1, -1}, {-1, -1, -1}};

/* Summary: considers the origin cell's neighbours in b_noise_voronoi_neighbour_steps order. */
static NexusError *b_noise_voronoi_neighbours_search(BNoiseVoronoiSearch *search, real64 feature_low, real64 feature_high) {
  NexusError *error;
  real64      axis_minima[3][3]; /* [axis][offset + 1] */
  real64      minima[3];
  int64       offsets[3];
  int64       sides[3];
  int64       offset;
  int64       cell_rank;
  uint32      axis;
  uint32      neighbour;

  for (axis = 0U; axis < 3U; axis++) {
    sides[axis] = search->fractions[axis] > 0.5 ? 1 : -1;

    for (offset = -1; offset <= 1; offset++) {
      axis_minima[axis][offset + 1] = b_noise_voronoi_axis_minimum(offset, search->fractions[axis], feature_low, feature_high);
    }
  }

  for (neighbour = 0U; neighbour < NEXUS_ARRAY_SIZE_ELEMENTS(b_noise_voronoi_neighbour_steps); neighbour++) {
    for (axis = 0U; axis < 3U; axis++) {
      offsets[axis] = (int64)b_noise_voronoi_neighbour_steps[neighbour][axis] * sides[axis];
      minima[axis]  = axis_minima[axis][offsets[axis] + 1];
    }

    /* Lexicographic rank within the 3x3x3 block, after the origin cell's rank zero. */
    cell_rank = 1 + ((offsets[0] + 1) * 9) + ((offsets[1] + 1) * 3) + (offsets[2] + 1);
    error     = b_noise_voronoi_cell_consider(search, offsets, minima, (uint64)cell_rank * B_NOISE_VORONOI_CELL_POSITIONS);

    if (error != NEXUS_PROGRAM_ERROR_SUCCESS()) {
      return error;
    }
  }

  return NEXUS_PROGRAM_ERROR_SUCCESS();
}

/*
Summary: whether a full search can keep nothing from a row or plane of a shell past the neighbours.
Description: the bound is asked with a zero minimum on each free axis; every kept feature precedes these cells.
Errors: an invalid bound callback result.
*/
static NexusError *b_noise_voronoi_slab_check(const BNoiseVoronoiSearch *search, real64 minimum_x, real64 minimum_y, boolean *out_excluded) {
  real64 bound;

  bound = search->lower_bound(minimum_x, minimum_y, 0.0, search->user_data);

  if (!(bound >= 0.0 && bound <= REAL64_MAX_VAL)) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_NOISE_INVALID_DISTANCE_RESULT, "%s", "Voronoi bound callback returned an invalid value");
  }

  *out_excluded = bound >= search->features[search->feature_count - 1U].distance;

  return NEXUS_PROGRAM_ERROR_SUCCESS();
}

/*
Summary: the center-out shell search behind both public samplers.
Description: the caller sets generator, callbacks, user_data, the two metric shortcuts and feature_count.
*/
static NexusError *b_noise_voronoi_search_run(BNoiseVoronoiSearch *search, real64 x, real64 y, real64 z, uint32 max_search_radius,
                                              BNoiseVoronoiFeature *out_features) {
  NexusError *error;
  real64      coordinates[3];
  real64      minima[3];
  real64      floor_coordinate;
  real64      feature_low;
  real64      feature_high;
  real64      bound;
  real64      outside_bound;
  int64       offsets[3];
  int64       radius;
  int64       offset_z_step;
  uint32      axis;
  uint32      side;
  uint32      search_radius;
  uint32      feature_index;
  uint64      position;
  boolean     check_slabs;
  boolean     excluded;

  if (max_search_radius == 0U || max_search_radius >= (uint32)INT32_MAX_VAL) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_NOISE_INVALID_SEARCH_LIMIT, "%s", "Voronoi radius must be in [1, INT32_MAX_VAL-1]");
  }

  if (search->feature_count == 0U || search->feature_count > BLAZE_NOISE_VORONOI_RANK_MAX) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_NOISE_INVALID_FEATURE_COUNT, "%s",
                                       "Voronoi feature count must be in [1, BLAZE_NOISE_VORONOI_RANK_MAX]");
  }

  coordinates[0] = x;
  coordinates[1] = y;
  coordinates[2] = z;

  for (axis = 0U; axis < 3U; axis++) {
    /* The positive int64 endpoint rounds up in real64, so its test is strict. */
    if (!(coordinates[axis] >= -9223372036854775808.0 && coordinates[axis] < 9223372036854775808.0)) {
      return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_NOISE_COORDINATE_RANGE, "%s", "Voronoi coordinates must have representable int64 floors");
    }

    floor_coordinate          = blaze_numerics_floorf64(coordinates[axis]);
    search->fractions[axis]   = coordinates[axis] - floor_coordinate;
    search->origin_cell[axis] = (int64)floor_coordinate;

    if (search->origin_cell[axis] < INT64_MIN_VAL + (int64)max_search_radius ||
        search->origin_cell[axis] > INT64_MAX_VAL - (int64)max_search_radius) {
      return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_NOISE_COORDINATE_RANGE, "%s", "Voronoi cell lacks the requested search margin");
    }
  }

  search->jitter      = search->generator->kind == BNGK_VORONOI ? search->generator->_noise_generator_data._voronoi._jitter : 1.0;
  search->found_count = 0U;

  /* Every feature of a cell lies in [feature_low, feature_high] on each axis. */
  feature_low  = 0.5 - (0.5 * search->jitter);
  feature_high = 0.5 + (0.5 * search->jitter);

  position = 0U;
  /* Custom bounds are worth asking about whole rows; built-in searches rarely leave the neighbours. */
  check_slabs = search->lower_bound != b_noise_voronoi_metric_distance;

  for (search_radius = 0U; search_radius <= max_search_radius; search_radius++) {
    radius = (int64)search_radius;

    if (search_radius == 1U) {
      error = b_noise_voronoi_neighbours_search(search, feature_low, feature_high);

      if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
        return error;
      }

      position = (uint64)B_NOISE_VORONOI_OUTER_RANK * B_NOISE_VORONOI_CELL_POSITIONS;
    } else {
      /* The origin cell, then every shell past the neighbours, in canonical order. */
      for (offsets[0] = -radius; offsets[0] <= radius; offsets[0]++) {
        minima[0] = b_noise_voronoi_axis_minimum(offsets[0], search->fractions[0], feature_low, feature_high);

        if (check_slabs && radius > 1 && search->found_count == search->feature_count) {
          error = b_noise_voronoi_slab_check(search, minima[0], 0.0, &excluded);

          if (error != NEXUS_PROGRAM_ERROR_SUCCESS()) {
            return error;
          }

          if (excluded) {
            continue;
          }
        }

        for (offsets[1] = -radius; offsets[1] <= radius; offsets[1]++) {
          minima[1] = b_noise_voronoi_axis_minimum(offsets[1], search->fractions[1], feature_low, feature_high);

          if (check_slabs && radius > 1 && search->found_count == search->feature_count) {
            error = b_noise_voronoi_slab_check(search, minima[0], minima[1], &excluded);

            if (error != NEXUS_PROGRAM_ERROR_SUCCESS()) {
              return error;
            }

            if (excluded) {
              continue;
            }
          }

          /* Interior columns need only the two shell faces, never a cube rescan. */
          offset_z_step = radius != 0 && offsets[0] > -radius && offsets[0] < radius && offsets[1] > -radius && offsets[1] < radius ? 2 * radius : 1;

          for (offsets[2] = -radius; offsets[2] <= radius; offsets[2] += offset_z_step) {
            minima[2] = b_noise_voronoi_axis_minimum(offsets[2], search->fractions[2], feature_low, feature_high);
            error     = b_noise_voronoi_cell_consider(search, offsets, minima, position);

            if (error != NEXUS_PROGRAM_ERROR_SUCCESS()) {
              return error;
            }

            position += B_NOISE_VORONOI_CELL_POSITIONS;
          }
        }
      }
    }

    if (search->found_count == search->feature_count) {
      outside_bound = REAL64_MAX_VAL;

      /* The unvisited cells lie in the union of six outside half-spaces. */
      for (axis = 0U; axis < 3U; axis++) {
        for (side = 0U; side < 2U; side++) {
          minima[0]    = 0.0;
          minima[1]    = 0.0;
          minima[2]    = 0.0;
          minima[axis] = b_noise_voronoi_axis_minimum(side == 0U ? -(radius + 1) : radius + 1, search->fractions[axis], feature_low, feature_high);
          bound        = search->squared_euclidean ? b_noise_voronoi_squared_length(minima[0], minima[1], minima[2])
                                                   : search->lower_bound(minima[0], minima[1], minima[2], search->user_data);

          if (!(bound >= 0.0 && bound <= REAL64_MAX_VAL)) {
            return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_NOISE_INVALID_DISTANCE_RESULT, "%s",
                                               "Voronoi outside bound callback returned an invalid value");
          }

          outside_bound = bound < outside_bound ? bound : outside_bound;
        }
      }

      if (outside_bound >= search->features[search->feature_count - 1U].distance) {
        for (feature_index = 0U; feature_index < search->feature_count; feature_index++) {
          out_features[feature_index] = search->features[feature_index];
        }

        return NEXUS_PROGRAM_ERROR_SUCCESS();
      }
    }
  }

  return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_NOISE_SEARCH_LIMIT, "%s", "Voronoi search limit reached before proving the nearest features");
}

NexusError *blaze_noise_voronoi_generate(const BNoiseGenerator *generator, real64 x, real64 y, real64 z, BNoiseDistanceMethod distance_method,
                                         real64 minkowski_exponent, uint32 feature_count, BNoiseVoronoiFeature *out_features) {
  BNoiseVoronoiSearch search;
  BNoiseVoronoiMetric metric;
  NexusError         *error;
  uint32              feature_index;

  NEXUS_PROGRAM_PRECONDITION(generator != NULL, "Voronoi generator must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(generator->_initialized, "Voronoi generator must be initialized");
  NEXUS_PROGRAM_PRECONDITION(generator->kind == BNGK_VORONOI || generator->kind == BNGK_VORONOI_ORIGINAL,
                             "Voronoi sampling requires a Voronoi generator kind");
  NEXUS_PROGRAM_PRECONDITION(out_features != NULL, "Voronoi feature output must not be NULL");

  if ((uint32)distance_method >= (uint32)BNDM_COUNT ||
      (distance_method == BNDM_MINKOWSKI && !(minkowski_exponent >= 1.0 && minkowski_exponent <= REAL64_MAX_VAL))) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_NOISE_INVALID_DISTANCE, "%s", "invalid Voronoi distance method or Minkowski exponent");
  }

  /* Search in squared units for Euclidean; convert only the returned features. */
  metric.method                 = distance_method == BNDM_EUCLIDEAN ? BNDM_SQUARED_EUCLIDEAN : distance_method;
  metric.minkowski_exponent     = minkowski_exponent;
  search.generator              = generator;
  search.distance               = b_noise_voronoi_metric_distance;
  search.lower_bound            = b_noise_voronoi_metric_distance;
  search.user_data              = &metric;
  search.squared_euclidean      = metric.method == BNDM_SQUARED_EUCLIDEAN;
  search.minkowski              = metric.method == BNDM_MINKOWSKI;
  search.minkowski_square_scale = search.minkowski && minkowski_exponent > 2.0 ? blaze_numerics_powf64(3.0, (2.0 / minkowski_exponent) - 1.0) : 1.0;
  search.feature_count          = feature_count;
  error                         = b_noise_voronoi_search_run(&search, x, y, z, 5U, out_features);

  if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
    return NEXUS_PROGRAM_ERRORS_FORWARD(error);
  }

  if (distance_method == BNDM_EUCLIDEAN) {
    for (feature_index = 0U; feature_index < feature_count; feature_index++) {
      out_features[feature_index].distance = blaze_numerics_sqrtf64(out_features[feature_index].distance);
    }
  }

  return NEXUS_PROGRAM_ERROR_SUCCESS();
}

NexusError *blaze_noise_voronoi_generate_custom(const BNoiseGenerator *generator, real64 x, real64 y, real64 z, BNoiseDistanceFunction *distance,
                                                BNoiseDistanceLowerBoundFunction *lower_bound, void *user_data, uint32 max_search_radius,
                                                uint32 feature_count, BNoiseVoronoiFeature *out_features) {
  BNoiseVoronoiSearch search;

  NEXUS_PROGRAM_PRECONDITION(generator != NULL, "Voronoi generator must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(generator->_initialized, "Voronoi generator must be initialized");
  NEXUS_PROGRAM_PRECONDITION(generator->kind == BNGK_VORONOI || generator->kind == BNGK_VORONOI_ORIGINAL,
                             "Voronoi sampling requires a Voronoi generator kind");
  NEXUS_PROGRAM_PRECONDITION(distance != NULL && lower_bound != NULL, "Voronoi distance and lower-bound callbacks must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(out_features != NULL, "Voronoi feature output must not be NULL");

  search.generator              = generator;
  search.distance               = distance;
  search.lower_bound            = lower_bound;
  search.user_data              = user_data;
  search.squared_euclidean      = FALSE;
  search.minkowski              = FALSE;
  search.minkowski_square_scale = 1.0;
  search.feature_count          = feature_count;

  return b_noise_voronoi_search_run(&search, x, y, z, max_search_radius, out_features);
}

/* -------------------------------------------------------------------------- */
/* EXPLICIT-SITE VORONOI DIAGRAMS                                              */
/* -------------------------------------------------------------------------- */

typedef struct BNoiseVoronoiRectangle {
  uint32 x_begin;
  uint32 y_begin;
  uint32 x_end;
  uint32 y_end;
} BNoiseVoronoiRectangle;

NexusError *blaze_noise_voronoi_diagram_generate(const BVector2i32 *sites, uint32 site_count, uint32 width, uint32 height, uint32 *out_site_indices,
                                                 uint_large output_capacity) {
  BNoiseVoronoiRectangle stack[94];
  BNoiseVoronoiRectangle rectangle;
  uint_large             pixel_count;
  uint_large             pixel;
  uint32                 pending;
  uint32                 site;
  uint32                 winner;
  uint32                 first_winner;
  uint32                 corner;
  uint32                 corner_count;
  uint32                 x;
  uint32                 y;
  uint32                 x_parts;
  uint32                 y_parts;
  uint32                 x_part;
  uint32                 y_part;
  uint32                 middle_x;
  uint32                 middle_y;
  int64                  dx;
  int64                  dy;
  uint64                 distance;
  uint64                 best_distance;

  NEXUS_PROGRAM_PRECONDITION(width == 0U || height == 0U || sites != NULL, "Nonempty Voronoi sites must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(width == 0U || height == 0U || out_site_indices != NULL, "Nonempty Voronoi output must not be NULL");

  if (width == 0U || height == 0U) {
    return NEXUS_PROGRAM_ERROR_SUCCESS();
  }

  if (width > (uint32)INT32_MAX_VAL || height > (uint32)INT32_MAX_VAL || (uint_large)width > UINT_LARGE_MAX_VAL / (uint_large)height) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_NOISE_INVALID_GRID, "%s", "Voronoi image dimensions exceed the exact integer range");
  }

  pixel_count = (uint_large)width * (uint_large)height;

  if (pixel_count > UINT_LARGE_MAX_VAL / NEXUS_SIZEOF(*out_site_indices)) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_NOISE_INVALID_GRID, "%s", "Voronoi image byte size overflows");
  }

  if (pixel_count > output_capacity) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_NOISE_OUTPUT_CAPACITY, "%s", "Voronoi image exceeds output capacity");
  }

  if (site_count == 0U || (uint_large)site_count > UINT_LARGE_MAX_VAL / NEXUS_SIZEOF(*sites)) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_NOISE_INVALID_SITES, "%s", "Voronoi site array is empty or too large");
  }

  for (site = 0U; site < site_count; site++) {
    if (sites[site].x < 0 || sites[site].y < 0 || (uint32)sites[site].x >= width || (uint32)sites[site].y >= height) {
      return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_NOISE_INVALID_SITES, "%s", "Voronoi site lies outside the image");
    }
  }

  /* No valid site index equals this sentinel, even when site_count is UINT32_MAX. */
  for (pixel = 0U; pixel < pixel_count; pixel++) {
    out_site_indices[pixel] = UINT32_MAX_VAL;
  }

  stack[0].x_begin = 0U;
  stack[0].y_begin = 0U;
  stack[0].x_end   = width;
  stack[0].y_end   = height;
  pending          = 1U;

  while (pending != 0U) {
    rectangle    = stack[--pending];
    x_parts      = rectangle.x_end - rectangle.x_begin > 1U ? 2U : 1U;
    y_parts      = rectangle.y_end - rectangle.y_begin > 1U ? 2U : 1U;
    corner_count = x_parts * y_parts;
    first_winner = UINT32_MAX_VAL;

    for (corner = 0U; corner < corner_count; corner++) {
      x      = corner % x_parts == 0U ? rectangle.x_begin : rectangle.x_end - 1U;
      y      = corner / x_parts == 0U ? rectangle.y_begin : rectangle.y_end - 1U;
      pixel  = ((uint_large)y * (uint_large)width) + (uint_large)x;
      winner = out_site_indices[pixel];

      if (winner == UINT32_MAX_VAL) {
        best_distance = UINT64_MAX_VAL;

        for (site = 0U; site < site_count; site++) {
          dx       = (int64)x - (int64)sites[site].x;
          dy       = (int64)y - (int64)sites[site].y;
          distance = (uint64)(dx * dx) + (uint64)(dy * dy);

          if (distance < best_distance) {
            best_distance = distance;
            winner        = site;
          }
        }

        out_site_indices[pixel] = winner;
      }

      if (corner == 0U) {
        first_winner = winner;
      } else if (winner != first_winner) {
        break;
      }
    }

    if (corner == corner_count) {
      /* Pairwise squared-distance differences are affine; corner agreement
         proves the same winner throughout this rectangle, including ties. */
      for (y = rectangle.y_begin; y < rectangle.y_end; y++) {
        pixel = ((uint_large)y * (uint_large)width) + (uint_large)rectangle.x_begin;

        for (x = rectangle.x_begin; x < rectangle.x_end; x++) {
          out_site_indices[pixel++] = first_winner;
        }
      }
    } else {
      middle_x = rectangle.x_begin + ((rectangle.x_end - rectangle.x_begin) / 2U);
      middle_y = rectangle.y_begin + ((rectangle.y_end - rectangle.y_begin) / 2U);

      for (y_part = 0U; y_part < y_parts; y_part++) {
        for (x_part = 0U; x_part < x_parts; x_part++) {
          /* At most 31 levels, three pending siblings per level, plus root. */
          NEXUS_PROGRAM_INVARIANT(pending < NEXUS_ARRAY_SIZE_ELEMENTS(stack), "Voronoi rectangle stack bound was exceeded");
          stack[pending].x_begin = x_part == 0U ? rectangle.x_begin : middle_x;
          stack[pending].x_end   = x_parts == 1U || x_part != 0U ? rectangle.x_end : middle_x;
          stack[pending].y_begin = y_part == 0U ? rectangle.y_begin : middle_y;
          stack[pending].y_end   = y_parts == 1U || y_part != 0U ? rectangle.y_end : middle_y;
          pending++;
        }
      }
    }
  }

  return NEXUS_PROGRAM_ERROR_SUCCESS();
}

/* -------------------------------------------------------------------------- */
/* DIMENSIONAL NOISE                                                          */
/* -------------------------------------------------------------------------- */

NexusError *blaze_noise_workspace_requirements_get(uint_large dimensions, uint_large *out_real_count, uint_large *out_integer_count) {
  NEXUS_PROGRAM_PRECONDITION(out_real_count != NULL && out_integer_count != NULL, "Noise workspace count outputs must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(out_real_count != out_integer_count, "Noise workspace count outputs must be distinct");

  *out_real_count    = 0U;
  *out_integer_count = 0U;

  if (dimensions == 0U || dimensions > UINT_LARGE_MAX_VAL / (12U * NEXUS_SIZEOF(real64)) ||
      dimensions > UINT_LARGE_MAX_VAL / (3U * NEXUS_SIZEOF(int64))) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_NOISE_INVALID_DIMENSION, "%s", "Noise dimension or scratch byte size is unrepresentable");
  }

  *out_real_count    = 12U * dimensions;
  *out_integer_count = 3U * dimensions;

  return NEXUS_PROGRAM_ERROR_SUCCESS();
}

static NexusError *b_noise_nd_workspace_validate(const real64 *coordinates, uint_large dimensions, BNoiseWorkspace *workspace) {
  NexusError *error;
  uint_large  real_count;
  uint_large  integer_count;
  uint_large  axis;

  NEXUS_PROGRAM_PRECONDITION(coordinates != NULL, "Noise coordinates must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(workspace != NULL, "Noise workspace must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(workspace->real_values != NULL && workspace->integer_values != NULL, "Noise workspace arrays must not be NULL");

  error = blaze_noise_workspace_requirements_get(dimensions, &real_count, &integer_count);

  if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
    return NEXUS_PROGRAM_ERRORS_FORWARD(error);
  }

  if (workspace->real_capacity < real_count || workspace->integer_capacity < integer_count) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_NOISE_WORKSPACE_CAPACITY, "%s", "Noise workspace arrays are too small");
  }

  for (axis = 0U; axis < dimensions; axis++) {
    if (!b_noise_is_finite(coordinates[axis])) {
      return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_NOISE_COORDINATE_RANGE, "%s", "Noise coordinates must be finite");
    }
  }

  return NEXUS_PROGRAM_ERROR_SUCCESS();
}

/* A fixed stream per lattice gradient avoids a dimension-sized retained table. */
static real64 b_noise_nd_gradient_dot(uint64 seed, uint8 hash, const real64 *displacements, uint_large dimensions, boolean improved) {
  uint64     stream;
  uint_large axis;
  uint_large zero_axis;
  real64     component;
  real64     norm;
  real64     dot;

  /* A SplitMix64 stream per gradient, drawn inline: this runs for every corner of every sample. */
  stream    = seed ^ ((uint64)hash * 0x9e3779b97f4a7c15ULL) ^ (uint64)dimensions;
  zero_axis = dimensions;

  if (improved && dimensions > 1U) {
    zero_axis = (uint_large)(nexus_random_splitmix64_next(&stream) % (uint64)dimensions);
  }

  norm = 0.0;
  dot  = 0.0;

  for (axis = 0U; axis < dimensions; axis++) {
    component = nexus_random_real64_from_uint64(nexus_random_splitmix64_next(&stream));

    if (improved) {
      component = component < 0.5 ? -1.0 : 1.0;

      if (axis == zero_axis) {
        component = 0.0;
      }
    } else {
      component = (2.0 * component) - 1.0;
    }

    norm += component * component;
    dot += component * displacements[axis];
  }

  if (!improved) {
    dot = norm > 0.0 ? dot / blaze_numerics_sqrtf64(norm) : displacements[0];
  }

  return dot;
}

static NexusError *b_noise_lattice_sample_nd(const BNoiseGenerator *generator, const real64 *coordinates, uint_large dimensions, boolean improved,
                                             BNoiseWorkspace *workspace, real64 *out_value) {
  NexusError *error;
  real64     *fractions;
  real64     *fades;
  real64     *displacements;
  int64      *lower;
  int64      *upper;
  int64      *bits;
  uint_large  axis;
  uint32      period;
  uint32      lattice[2];
  uint8       hash;
  real64      weight;
  real64      fade;
  real64      contribution;
  real64      result;

  NEXUS_PROGRAM_PRECONDITION(out_value != NULL, "Noise output must not be NULL");

  error = b_noise_nd_workspace_validate(coordinates, dimensions, workspace);

  if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
    return NEXUS_PROGRAM_ERRORS_FORWARD(error);
  }

  if (dimensions == 3U) {
    if (generator->kind == BNGK_VALUE) {
      *out_value = blaze_noise_value_generate(generator, coordinates[0], coordinates[1], coordinates[2]);
    } else {
      *out_value = improved ? blaze_noise_perlin_improved_generate(generator, coordinates[0], coordinates[1], coordinates[2])
                            : blaze_noise_perlin_generate(generator, coordinates[0], coordinates[1], coordinates[2]);
    }

    return NEXUS_PROGRAM_ERROR_SUCCESS();
  }

  fractions     = workspace->real_values;
  fades         = fractions + dimensions;
  displacements = fades + dimensions;
  lower         = workspace->integer_values;
  upper         = lower + dimensions;
  bits          = upper + dimensions;

  for (axis = 0U; axis < dimensions; axis++) {
    period          = axis < 3U ? generator->_period[axis] : 256U;
    fractions[axis] = b_noise_lattice_axis_split(coordinates[axis], period, lattice);
    lower[axis]     = (int64)lattice[0];
    upper[axis]     = (int64)lattice[1];
    bits[axis]      = 0;
    fade            = fractions[axis];

    if (generator->kind == BNGK_VALUE && generator->_noise_generator_data._value._interpolation == BNI_LINEAR) {
      fades[axis] = fade;
    } else if ((generator->kind == BNGK_VALUE && generator->_noise_generator_data._value._interpolation == BNI_CUBIC) ||
               (generator->kind == BNGK_PERLIN && !improved)) {
      fades[axis] = fade * fade * (3.0 - (2.0 * fade));
    } else {
      fades[axis] = fade * fade * fade * ((fade * ((6.0 * fade) - 15.0)) + 10.0);
    }

    bits[axis] = fades[axis] == 1.0 ? 1 : 0;
  }

  result = 0.0;

  for (;;) {
    hash   = 0U;
    weight = 1.0;

    for (axis = 0U; axis < dimensions; axis++) {
      hash = generator->_permutation_table[((uint32)hash + (uint32)(bits[axis] != 0 ? upper[axis] : lower[axis])) & 255U];
      weight *= bits[axis] != 0 ? fades[axis] : 1.0 - fades[axis];
      displacements[axis] = fractions[axis] - (real64)bits[axis];
    }

    if (generator->kind == BNGK_VALUE) {
      contribution = generator->_noise_generator_data._value._value_table[hash];
    } else {
      contribution = b_noise_nd_gradient_dot(generator->_seed, hash, displacements, dimensions, improved);
    }

    result += weight * contribution;

    /* Fixed interpolation weights need only one corner on that axis. The
       arbitrary-length odometer also avoids a machine-word corner cap. */
    for (axis = 0U; axis < dimensions; axis++) {
      if (fades[axis] == 0.0 || fades[axis] == 1.0) {
        continue;
      }

      bits[axis] = bits[axis] == 0 ? 1 : 0;

      if (bits[axis] != 0) {
        break;
      }
    }

    if (axis == dimensions) {
      break;
    }
  }

  *out_value = result;

  return NEXUS_PROGRAM_ERROR_SUCCESS();
}

NexusError *blaze_noise_perlin_generate_nd(const BNoiseGenerator *generator, const real64 *coordinates, uint_large dimensions,
                                           BNoiseWorkspace *workspace, real64 *out_value) {
  NEXUS_PROGRAM_PRECONDITION(generator != NULL, "Noise generator must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(generator->_initialized && generator->kind == BNGK_PERLIN, "Noise generator state does not match sampler");

  return b_noise_lattice_sample_nd(generator, coordinates, dimensions, FALSE, workspace, out_value);
}

NexusError *blaze_noise_perlin_improved_generate_nd(const BNoiseGenerator *generator, const real64 *coordinates, uint_large dimensions,
                                                    BNoiseWorkspace *workspace, real64 *out_value) {
  NEXUS_PROGRAM_PRECONDITION(generator != NULL, "Noise generator must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(generator->_initialized && generator->kind == BNGK_PERLIN, "Noise generator state does not match sampler");

  return b_noise_lattice_sample_nd(generator, coordinates, dimensions, TRUE, workspace, out_value);
}

NexusError *blaze_noise_value_generate_nd(const BNoiseGenerator *generator, const real64 *coordinates, uint_large dimensions,
                                          BNoiseWorkspace *workspace, real64 *out_value) {
  NEXUS_PROGRAM_PRECONDITION(generator != NULL, "Noise generator must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(generator->_initialized && generator->kind == BNGK_VALUE, "Noise generator state does not match sampler");

  return b_noise_lattice_sample_nd(generator, coordinates, dimensions, FALSE, workspace, out_value);
}

NexusError *blaze_noise_simplex_generate_nd(const BNoiseGenerator *generator, const real64 *coordinates, uint_large dimensions,
                                            BNoiseWorkspace *workspace, real64 *out_value) {
  NexusError *error;
  real64     *origin;
  real64     *displacements;
  int64      *lattice;
  int64      *ranks;
  uint_large  axis;
  uint_large  other;
  uint_large  corner;
  uint8       hash;
  uint32      index;
  real64      root;
  real64      skew_factor;
  real64      unskew_factor;
  real64      skew;
  real64      unskew;
  real64      floor_value;
  real64      wrapped;
  real64      attenuation;
  real64      dot;
  real64      result;
  boolean     step;

  NEXUS_PROGRAM_PRECONDITION(generator != NULL, "Simplex generator must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(generator->_initialized && generator->kind == BNGK_SIMPLEX, "Simplex generator state does not match sampler");
  NEXUS_PROGRAM_PRECONDITION(out_value != NULL, "Noise output must not be NULL");

  error = b_noise_nd_workspace_validate(coordinates, dimensions, workspace);

  if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
    return NEXUS_PROGRAM_ERRORS_FORWARD(error);
  }

  if (dimensions == 3U) {
    *out_value = blaze_noise_simplex_generate(generator, coordinates[0], coordinates[1], coordinates[2]);

    return NEXUS_PROGRAM_ERROR_SUCCESS();
  }

  origin        = workspace->real_values;
  displacements = origin + dimensions;
  lattice       = workspace->integer_values;
  ranks         = lattice + dimensions;
  root          = blaze_numerics_sqrtf64((real64)dimensions + 1.0);
  skew_factor   = dimensions == 1U ? 0.0 : 1.0 / (root + 1.0);
  unskew_factor = skew_factor / root;
  skew          = 0.0;

  for (axis = 0U; axis < dimensions; axis++) {
    skew += coordinates[axis] * skew_factor;
  }

  unskew = 0.0;

  for (axis = 0U; axis < dimensions; axis++) {
    floor_value = blaze_numerics_floorf64(coordinates[axis] + skew);

    if (!b_noise_is_finite(floor_value)) {
      return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_NOISE_COORDINATE_RANGE, "%s", "Simplex skew exceeds the finite coordinate range");
    }

    origin[axis] = coordinates[axis] - floor_value;
    unskew += floor_value * unskew_factor;
    wrapped       = blaze_numerics_fmodf64(floor_value, 256.0);
    lattice[axis] = (int64)(wrapped < 0.0 ? wrapped + 256.0 : wrapped);
  }

  if (!b_noise_is_finite(unskew)) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_NOISE_COORDINATE_RANGE, "%s", "Simplex unskew exceeds the finite coordinate range");
  }

  for (axis = 0U; axis < dimensions; axis++) {
    origin[axis] += unskew;
  }

  for (axis = 0U; axis < dimensions; axis++) {
    ranks[axis] = 0;

    for (other = 0U; other < dimensions; other++) {
      if (origin[axis] > origin[other] || (origin[axis] == origin[other] && axis < other)) {
        ranks[axis]++;
      }
    }
  }

  result = 0.0;

  for (corner = 0U; corner <= dimensions; corner++) {
    hash        = 0U;
    attenuation = dimensions == 1U ? 1.0 : 0.5;

    for (axis = 0U; axis < dimensions; axis++) {
      step                = (uint_large)ranks[axis] >= dimensions - corner;
      index               = ((uint32)lattice[axis] + (step ? 1U : 0U)) & 255U;
      hash                = generator->_permutation_table[((uint32)hash + index) & 255U];
      displacements[axis] = (origin[axis] - (step ? 1.0 : 0.0)) + ((real64)corner * unskew_factor);
      attenuation -= displacements[axis] * displacements[axis];
    }

    if (attenuation > 0.0) {
      dot = b_noise_nd_gradient_dot(generator->_seed, hash, displacements, dimensions, FALSE);
      attenuation *= attenuation;
      result += attenuation * attenuation * dot;
    }
  }

  *out_value = (dimensions == 1U ? 2.0 : 32.0) * result;

  return NEXUS_PROGRAM_ERROR_SUCCESS();
}

NexusError *blaze_noise_perlin_generate_1d(const BNoiseGenerator *generator, real64 x, real64 *out_value) {
  real64          coordinates[1];
  real64          reals[12];
  int64           integers[3];
  BNoiseWorkspace workspace;

  coordinates[0]             = x;
  workspace.real_values      = reals;
  workspace.real_capacity    = NEXUS_ARRAY_SIZE_ELEMENTS(reals);
  workspace.integer_values   = integers;
  workspace.integer_capacity = NEXUS_ARRAY_SIZE_ELEMENTS(integers);

  return blaze_noise_perlin_generate_nd(generator, coordinates, 1U, &workspace, out_value);
}

NexusError *blaze_noise_perlin_generate_2d(const BNoiseGenerator *generator, real64 x, real64 y, real64 *out_value) {
  real64          coordinates[2];
  real64          reals[24];
  int64           integers[6];
  BNoiseWorkspace workspace;

  coordinates[0]             = x;
  coordinates[1]             = y;
  workspace.real_values      = reals;
  workspace.real_capacity    = NEXUS_ARRAY_SIZE_ELEMENTS(reals);
  workspace.integer_values   = integers;
  workspace.integer_capacity = NEXUS_ARRAY_SIZE_ELEMENTS(integers);

  return blaze_noise_perlin_generate_nd(generator, coordinates, 2U, &workspace, out_value);
}

NexusError *blaze_noise_perlin_improved_generate_1d(const BNoiseGenerator *generator, real64 x, real64 *out_value) {
  real64          coordinates[1];
  real64          reals[12];
  int64           integers[3];
  BNoiseWorkspace workspace;

  coordinates[0]             = x;
  workspace.real_values      = reals;
  workspace.real_capacity    = NEXUS_ARRAY_SIZE_ELEMENTS(reals);
  workspace.integer_values   = integers;
  workspace.integer_capacity = NEXUS_ARRAY_SIZE_ELEMENTS(integers);

  return blaze_noise_perlin_improved_generate_nd(generator, coordinates, 1U, &workspace, out_value);
}

NexusError *blaze_noise_perlin_improved_generate_2d(const BNoiseGenerator *generator, real64 x, real64 y, real64 *out_value) {
  real64          coordinates[2];
  real64          reals[24];
  int64           integers[6];
  BNoiseWorkspace workspace;

  coordinates[0]             = x;
  coordinates[1]             = y;
  workspace.real_values      = reals;
  workspace.real_capacity    = NEXUS_ARRAY_SIZE_ELEMENTS(reals);
  workspace.integer_values   = integers;
  workspace.integer_capacity = NEXUS_ARRAY_SIZE_ELEMENTS(integers);

  return blaze_noise_perlin_improved_generate_nd(generator, coordinates, 2U, &workspace, out_value);
}

NexusError *blaze_noise_simplex_generate_1d(const BNoiseGenerator *generator, real64 x, real64 *out_value) {
  real64          coordinates[1];
  real64          reals[12];
  int64           integers[3];
  BNoiseWorkspace workspace;

  coordinates[0]             = x;
  workspace.real_values      = reals;
  workspace.real_capacity    = NEXUS_ARRAY_SIZE_ELEMENTS(reals);
  workspace.integer_values   = integers;
  workspace.integer_capacity = NEXUS_ARRAY_SIZE_ELEMENTS(integers);

  return blaze_noise_simplex_generate_nd(generator, coordinates, 1U, &workspace, out_value);
}

NexusError *blaze_noise_simplex_generate_2d(const BNoiseGenerator *generator, real64 x, real64 y, real64 *out_value) {
  real64          coordinates[2];
  real64          reals[24];
  int64           integers[6];
  BNoiseWorkspace workspace;

  coordinates[0]             = x;
  coordinates[1]             = y;
  workspace.real_values      = reals;
  workspace.real_capacity    = NEXUS_ARRAY_SIZE_ELEMENTS(reals);
  workspace.integer_values   = integers;
  workspace.integer_capacity = NEXUS_ARRAY_SIZE_ELEMENTS(integers);

  return blaze_noise_simplex_generate_nd(generator, coordinates, 2U, &workspace, out_value);
}

NexusError *blaze_noise_value_generate_1d(const BNoiseGenerator *generator, real64 x, real64 *out_value) {
  real64          coordinates[1];
  real64          reals[12];
  int64           integers[3];
  BNoiseWorkspace workspace;

  coordinates[0]             = x;
  workspace.real_values      = reals;
  workspace.real_capacity    = NEXUS_ARRAY_SIZE_ELEMENTS(reals);
  workspace.integer_values   = integers;
  workspace.integer_capacity = NEXUS_ARRAY_SIZE_ELEMENTS(integers);

  return blaze_noise_value_generate_nd(generator, coordinates, 1U, &workspace, out_value);
}

NexusError *blaze_noise_value_generate_2d(const BNoiseGenerator *generator, real64 x, real64 y, real64 *out_value) {
  real64          coordinates[2];
  real64          reals[24];
  int64           integers[6];
  BNoiseWorkspace workspace;

  coordinates[0]             = x;
  coordinates[1]             = y;
  workspace.real_values      = reals;
  workspace.real_capacity    = NEXUS_ARRAY_SIZE_ELEMENTS(reals);
  workspace.integer_values   = integers;
  workspace.integer_capacity = NEXUS_ARRAY_SIZE_ELEMENTS(integers);

  return blaze_noise_value_generate_nd(generator, coordinates, 2U, &workspace, out_value);
}

static real64 b_noise_voronoi_metric_distance_nd(const real64 *displacements, uint_large dimensions, void *user_data) {
  const BNoiseVoronoiMetric *metric;
  uint_large                 axis;
  real64                     absolute;
  real64                     maximum;
  real64                     sum;

  metric  = (const BNoiseVoronoiMetric *)user_data;
  maximum = 0.0;
  sum     = 0.0;

  for (axis = 0U; axis < dimensions; axis++) {
    absolute = blaze_numerics_fabsf64(displacements[axis]);

    if (metric->method == BNDM_SQUARED_EUCLIDEAN) {
      sum += absolute * absolute;
    } else if (metric->method == BNDM_MANHATTAN) {
      sum += absolute;
    } else {
      maximum = absolute > maximum ? absolute : maximum;
    }
  }

  if (metric->method == BNDM_SQUARED_EUCLIDEAN || metric->method == BNDM_MANHATTAN) {
    return sum;
  }

  if (metric->method == BNDM_CHEBYSHEV || maximum == 0.0) {
    return maximum;
  }

  for (axis = 0U; axis < dimensions; axis++) {
    sum += blaze_numerics_powf64(blaze_numerics_fabsf64(displacements[axis]) / maximum, metric->minkowski_exponent);
  }

  return maximum * blaze_numerics_powf64(sum, 1.0 / metric->minkowski_exponent);
}

/* State of one N-dimensional search; its arrays are carved from the caller's
 * workspace. */
typedef struct BNoiseVoronoiNdSearch {
  const BNoiseGenerator    *generator;
  BNoiseDistanceNdFunction *distance;
  BNoiseDistanceNdFunction *lower_bound;
  void                     *user_data;
  /* NULL for custom callbacks. Otherwise the built-in metric, computed in place
   * of both callbacks. */
  const BNoiseVoronoiMetric *metric;
  real64                     minkowski_square_scale; /* squared factor at which the Euclidean norm
                                    bounds it from below */

  uint_large dimensions;
  real64    *fractions;
  real64    *minima;         /* smallest displacement per axis; zero on every axis deeper
                     than the one being decided */
  real64    *partial_bounds; /* built-in metrics: the bound accumulated over the
                             axes up to each one */
  real64    *candidate_displacements;
  real64    *stored_displacements; /* rank-major, nearest first */
  int64     *origin;
  int64     *offsets;
  uint64    *cell_key; /* canonical bytes of origin + offsets */
  real64     jitter;
  real64     feature_low;
  real64     feature_high;

  BNoiseVoronoiFeatureNd features[BLAZE_NOISE_VORONOI_RANK_MAX];
  uint32                 feature_count;
  uint32                 found_count;
} BNoiseVoronoiNdSearch;

/* Summary: sets one axis of the cell being decided: its minimum, its key word
 * and the built-in partial bound. */
static NEXUS_FORCE_INLINE void b_noise_voronoi_nd_axis_set(BNoiseVoronoiNdSearch *search, uint_large axis) {
  real64 minimum;
  real64 previous;

  minimum              = b_noise_voronoi_axis_minimum(search->offsets[axis], search->fractions[axis], search->feature_low, search->feature_high);
  search->minima[axis] = minimum;
  b_noise_voronoi_cell_key_set(search->cell_key, axis, search->origin[axis] + search->offsets[axis]);

  if (search->metric != NULL) {
    previous = axis == 0U ? 0.0 : search->partial_bounds[axis - 1U];

    if (search->metric->method == BNDM_SQUARED_EUCLIDEAN) {
      search->partial_bounds[axis] = previous + (minimum * minimum);
    } else if (search->metric->method == BNDM_MANHATTAN) {
      search->partial_bounds[axis] = previous + minimum;
    } else {
      search->partial_bounds[axis] = minimum > previous ? minimum : previous;
    }
  }
}

/*
Summary: whether a full search can keep nothing from the cells sharing the
offsets of the axes up to depth. Description: deeper axes count as free, so one
test can discard a whole slab of cells. Errors: an invalid bound callback
result.
*/
static NexusError *b_noise_voronoi_nd_excluded(const BNoiseVoronoiNdSearch *search, uint_large depth, boolean *out_excluded) {
  real64     worst;
  real64     bound;
  real64     squared_sum;
  real64     sum;
  uint_large axis;

  worst = search->features[search->feature_count - 1U].distance;

  if (search->metric == NULL) {
    bound = search->lower_bound(search->minima, search->dimensions, search->user_data);

    if (!(bound >= 0.0 && bound <= REAL64_MAX_VAL)) {
      return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_NOISE_INVALID_DISTANCE_RESULT, "%s", "Voronoi cell bound is invalid");
    }
  } else {
    bound = search->partial_bounds[depth];

    /* The partial bound is the metric itself, except for Minkowski, where it is only the largest component:
       cheaper norms from both sides settle most slabs before any power is taken. */
    if (search->metric->method == BNDM_MINKOWSKI && bound < worst) {
      squared_sum = 0.0;
      sum         = 0.0;

      for (axis = 0U; axis <= depth; axis++) {
        squared_sum += search->minima[axis] * search->minima[axis];
        sum += search->minima[axis];
      }

      if (b_noise_voronoi_minkowski_rejects(worst, squared_sum, search->minkowski_square_scale)) {
        bound = worst;
      } else if (!(sum < worst * (1.0 - B_NOISE_VORONOI_BOUND_MARGIN))) {
        bound = b_noise_voronoi_metric_distance_nd(search->minima, search->dimensions, search->user_data);
      }
    }
  }

  *out_excluded = bound >= worst;

  return NEXUS_PROGRAM_ERROR_SUCCESS();
}

/*
Summary: the distance of the candidate displacements.
Description:
  A candidate that a full built-in Minkowski search cannot keep gets the worst kept distance, which insertion
  ignores, so that no power is taken for it.
*/
static NEXUS_FORCE_INLINE real64 b_noise_voronoi_nd_distance(const BNoiseVoronoiNdSearch *search) {
  const real64 *displacements;
  uint_large    axis;
  real64        absolute;
  real64        sum;
  real64        largest;
  real64        squared_sum;

  displacements = search->candidate_displacements;

  if (search->metric == NULL) {
    return search->distance(displacements, search->dimensions, search->user_data);
  }

  sum = 0.0;

  if (search->metric->method == BNDM_SQUARED_EUCLIDEAN) {
    for (axis = 0U; axis < search->dimensions; axis++) {
      sum += displacements[axis] * displacements[axis];
    }

    return sum;
  }

  if (search->metric->method == BNDM_MANHATTAN) {
    for (axis = 0U; axis < search->dimensions; axis++) {
      sum += blaze_numerics_fabsf64(displacements[axis]);
    }

    return sum;
  }

  if (search->metric->method == BNDM_MINKOWSKI && search->found_count == search->feature_count) {
    largest     = 0.0;
    squared_sum = 0.0;

    for (axis = 0U; axis < search->dimensions; axis++) {
      absolute = blaze_numerics_fabsf64(displacements[axis]);
      largest  = absolute > largest ? absolute : largest;
      squared_sum += absolute * absolute;
    }

    sum = search->features[search->feature_count - 1U].distance;

    if (largest >= sum || b_noise_voronoi_minkowski_rejects(sum, squared_sum, search->minkowski_square_scale)) {
      return sum;
    }
  }

  return b_noise_voronoi_metric_distance_nd(displacements, search->dimensions, search->user_data);
}

/* Summary: keeps the nearest features and their displacements sorted; an equal
 * distance never displaces an earlier one. */
static void b_noise_voronoi_nd_feature_insert(BNoiseVoronoiNdSearch *search, const BNoiseVoronoiFeatureNd *candidate) {
  uint_large dimensions;
  uint_large axis;
  uint32     slot;

  dimensions = search->dimensions;
  slot       = search->found_count;

  if (slot == search->feature_count) {
    if (!(candidate->distance < search->features[slot - 1U].distance)) {
      return;
    }

    slot--;
  } else {
    search->found_count++;
  }

  while (slot > 0U && candidate->distance < search->features[slot - 1U].distance) {
    search->features[slot] = search->features[slot - 1U];

    for (axis = 0U; axis < dimensions; axis++) {
      search->stored_displacements[((uint_large)slot * dimensions) + axis] =
          search->stored_displacements[((uint_large)(slot - 1U) * dimensions) + axis];
    }

    slot--;
  }

  search->features[slot] = *candidate;

  for (axis = 0U; axis < dimensions; axis++) {
    search->stored_displacements[((uint_large)slot * dimensions) + axis] = search->candidate_displacements[axis];
  }
}

/* Summary: regenerates the cell's feature points from the seed and offers each
 * to the search. */
static NexusError *b_noise_voronoi_nd_cell_visit(BNoiseVoronoiNdSearch *search) {
  BNoiseVoronoiFeatureNd candidate;
  uint64                 stream;
  uint_large             axis;
  uint32                 point_count;
  uint32                 point_index;
  real64                 draw;

  stream      = nexus_hash_xxh3_64_seeded(search->cell_key, search->dimensions * 8U, search->generator->_noise_generator_data._voronoi._seed);
  point_count = 1U;

  if (search->generator->kind == BNGK_VORONOI_ORIGINAL) {
    draw = nexus_random_real64_from_uint64(nexus_random_splitmix64_next(&stream));

    while (point_count < 9U && draw >= search->generator->_noise_generator_data._voronoi._count_cdf[point_count - 1U]) {
      point_count++;
    }
  }

  for (point_index = 0U; point_index < point_count; point_index++) {
    for (axis = 0U; axis < search->dimensions; axis++) {
      draw = nexus_random_real64_from_uint64(nexus_random_splitmix64_next(&stream));

      /* Evaluated as (cell + point) - fraction, matching the per-axis search
       * bound under rounding. */
      search->candidate_displacements[axis] = ((real64)search->offsets[axis] + (0.5 + (search->jitter * (draw - 0.5)))) - search->fractions[axis];
    }

    candidate.identifier = nexus_random_splitmix64_next(&stream);
    candidate.distance   = b_noise_voronoi_nd_distance(search);

    if (!(candidate.distance >= 0.0 && candidate.distance <= REAL64_MAX_VAL)) {
      return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_NOISE_INVALID_DISTANCE_RESULT, "%s", "Voronoi point distance is invalid");
    }

    b_noise_voronoi_nd_feature_insert(search, &candidate);
  }

  return NEXUS_PROGRAM_ERROR_SUCCESS();
}

/*
Summary: searches one shell in lexicographic order, skipping every slab of cells
that its bound excludes. Description: an odometer over the axes, not recursion,
so the dimension count is not limited by the stack.
*/
static NexusError *b_noise_voronoi_nd_shell_search(BNoiseVoronoiNdSearch *search, int64 radius) {
  NexusError *error;
  uint_large  depth;
  uint_large  last;
  uint_large  faces; /* axes above depth that already lie on a shell face */
  boolean     excluded;

  last               = search->dimensions - 1U;
  depth              = 0U;
  faces              = 0U;
  search->offsets[0] = -radius;

  for (;;) {
    if (search->offsets[depth] > radius) {
      search->minima[depth] = 0.0;

      if (depth == 0U) {
        return NEXUS_PROGRAM_ERROR_SUCCESS();
      }

      depth--;

      if (search->offsets[depth] == -radius || search->offsets[depth] == radius) {
        faces--;
      }
    } else {
      b_noise_voronoi_nd_axis_set(search, depth);
      excluded = FALSE;

      if (search->found_count == search->feature_count) {
        error = b_noise_voronoi_nd_excluded(search, depth, &excluded);

        if (error != NEXUS_PROGRAM_ERROR_SUCCESS()) {
          return error;
        }
      }

      if (!excluded) {
        if (depth < last) {
          if (search->offsets[depth] == -radius || search->offsets[depth] == radius) {
            faces++;
          }

          depth++;
          search->offsets[depth] = -radius;
          continue;
        }

        error = b_noise_voronoi_nd_cell_visit(search);

        if (error != NEXUS_PROGRAM_ERROR_SUCCESS()) {
          return error;
        }
      }
    }

    /* Off every other face, the last axis has only its own two faces to visit,
     * never a cube rescan. */
    search->offsets[depth] += depth == last && faces == 0U && radius != 0 ? 2 * radius : 1;
  }
}

/*
Summary: the center-out shell search behind both N-dimensional samplers.
Description: the caller sets generator, callbacks, user_data, metric,
minkowski_square_scale and feature_count.
*/
static NexusError *b_noise_voronoi_nd_search_run(BNoiseVoronoiNdSearch *search, const real64 *coordinates, uint_large dimensions,
                                                 uint32 max_search_radius, BNoiseVoronoiFeatureNd *out_features, real64 *out_displacements,
                                                 uint_large displacement_capacity, BNoiseWorkspace *workspace) {
  NexusError *error;
  uint_large  axis;
  uint_large  displacement_count;
  uint32      search_radius;
  uint32      rank;
  uint32      side;
  int64       radius;
  real64      floor_coordinate;
  real64      minimum;
  real64      bound;
  real64      outside_bound;

  NEXUS_PROGRAM_PRECONDITION(search->generator != NULL, "Voronoi generator must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(search->generator->_initialized &&
                                 (search->generator->kind == BNGK_VORONOI || search->generator->kind == BNGK_VORONOI_ORIGINAL),
                             "Voronoi generator state does not match sampler");
  NEXUS_PROGRAM_PRECONDITION(out_features != NULL && out_displacements != NULL, "Voronoi feature outputs must not be NULL");

  error = b_noise_nd_workspace_validate(coordinates, dimensions, workspace);

  if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
    return NEXUS_PROGRAM_ERRORS_FORWARD(error);
  }

  if (max_search_radius == 0U || max_search_radius >= (uint32)INT32_MAX_VAL) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_NOISE_INVALID_SEARCH_LIMIT, "%s", "Voronoi search radius is outside its range");
  }

  if (search->feature_count == 0U || search->feature_count > BLAZE_NOISE_VORONOI_RANK_MAX) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_NOISE_INVALID_FEATURE_COUNT, "%s", "Voronoi feature count is outside its range");
  }

  displacement_count = dimensions * (uint_large)search->feature_count;

  if (displacement_count > displacement_capacity) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_NOISE_OUTPUT_CAPACITY, "%s", "Voronoi displacement output is too small");
  }

  /* Reals: fractions, minima, one candidate, up to eight kept displacements and
   * the partial bounds, at most 12 per axis. */
  search->dimensions              = dimensions;
  search->fractions               = workspace->real_values;
  search->minima                  = search->fractions + dimensions;
  search->candidate_displacements = search->minima + dimensions;
  search->stored_displacements    = search->candidate_displacements + dimensions;
  search->partial_bounds          = search->stored_displacements + displacement_count;
  search->origin                  = workspace->integer_values;
  search->offsets                 = search->origin + dimensions;
  search->cell_key                = (uint64 *)(search->offsets + dimensions);

  for (axis = 0U; axis < dimensions; axis++) {
    if (!(coordinates[axis] >= -9223372036854775808.0 && coordinates[axis] < 9223372036854775808.0)) {
      return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_NOISE_COORDINATE_RANGE, "%s", "Voronoi coordinate has no int64 floor");
    }

    floor_coordinate        = blaze_numerics_floorf64(coordinates[axis]);
    search->origin[axis]    = (int64)floor_coordinate;
    search->fractions[axis] = coordinates[axis] - floor_coordinate;
    search->minima[axis]    = 0.0;

    if (search->origin[axis] < INT64_MIN_VAL + (int64)max_search_radius || search->origin[axis] > INT64_MAX_VAL - (int64)max_search_radius) {
      return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_NOISE_COORDINATE_RANGE, "%s", "Voronoi coordinate lacks search margin");
    }
  }

  search->jitter       = search->generator->kind == BNGK_VORONOI ? search->generator->_noise_generator_data._voronoi._jitter : 1.0;
  search->feature_low  = 0.5 - (0.5 * search->jitter);
  search->feature_high = 0.5 + (0.5 * search->jitter);
  search->found_count  = 0U;

  for (search_radius = 0U; search_radius <= max_search_radius; search_radius++) {
    radius = (int64)search_radius;
    error  = b_noise_voronoi_nd_shell_search(search, radius);

    if (error != NEXUS_PROGRAM_ERROR_SUCCESS()) {
      return error;
    }

    if (search->found_count != search->feature_count) {
      continue;
    }

    outside_bound = REAL64_MAX_VAL;

    /* The unvisited cells lie in the union of the outside half-spaces; the
     * shell search left every minimum zero. */
    for (axis = 0U; axis < dimensions; axis++) {
      for (side = 0U; side < 2U; side++) {
        minimum =
            b_noise_voronoi_axis_minimum(side == 0U ? -(radius + 1) : radius + 1, search->fractions[axis], search->feature_low, search->feature_high);

        if (search->metric != NULL) {
          /* Every built-in norm of a single component is that component. */
          bound = search->metric->method == BNDM_SQUARED_EUCLIDEAN ? minimum * minimum : minimum;
        } else {
          search->minima[axis] = minimum;
          bound                = search->lower_bound(search->minima, dimensions, search->user_data);
        }

        if (!(bound >= 0.0 && bound <= REAL64_MAX_VAL)) {
          return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_NOISE_INVALID_DISTANCE_RESULT, "%s", "Voronoi outside bound is invalid");
        }

        outside_bound = bound < outside_bound ? bound : outside_bound;
      }

      search->minima[axis] = 0.0;
    }

    if (outside_bound >= search->features[search->feature_count - 1U].distance) {
      for (rank = 0U; rank < search->feature_count; rank++) {
        out_features[rank] = search->features[rank];
      }

      for (axis = 0U; axis < displacement_count; axis++) {
        out_displacements[axis] = search->stored_displacements[axis];
      }

      return NEXUS_PROGRAM_ERROR_SUCCESS();
    }
  }

  return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_NOISE_SEARCH_LIMIT, "%s", "Voronoi search budget exhausted before proving the result");
}

NexusError *blaze_noise_voronoi_generate_custom_nd(const BNoiseGenerator *generator, const real64 *coordinates, uint_large dimensions,
                                                   BNoiseDistanceNdFunction *distance, BNoiseDistanceNdFunction *lower_bound, void *user_data,
                                                   uint32 max_search_radius, uint32 feature_count, BNoiseVoronoiFeatureNd *out_features,
                                                   real64 *out_displacements, uint_large displacement_capacity, BNoiseWorkspace *workspace) {
  BNoiseVoronoiNdSearch search;

  NEXUS_PROGRAM_PRECONDITION(distance != NULL && lower_bound != NULL, "Voronoi metric callbacks must not be NULL");

  search.generator              = generator;
  search.distance               = distance;
  search.lower_bound            = lower_bound;
  search.user_data              = user_data;
  search.metric                 = NULL;
  search.minkowski_square_scale = 1.0;
  search.feature_count          = feature_count;

  return b_noise_voronoi_nd_search_run(&search, coordinates, dimensions, max_search_radius, out_features, out_displacements, displacement_capacity,
                                       workspace);
}

NexusError *blaze_noise_voronoi_generate_nd(const BNoiseGenerator *generator, const real64 *coordinates, uint_large dimensions,
                                            BNoiseDistanceMethod distance_method, real64 minkowski_exponent, uint32 max_search_radius,
                                            uint32 feature_count, BNoiseVoronoiFeatureNd *out_features, real64 *out_displacements,
                                            uint_large displacement_capacity, BNoiseWorkspace *workspace) {
  BNoiseVoronoiNdSearch search;
  BNoiseVoronoiMetric   metric;
  NexusError           *error;
  uint32                rank;

  if ((uint32)distance_method >= (uint32)BNDM_COUNT ||
      (distance_method == BNDM_MINKOWSKI && !(minkowski_exponent >= 1.0 && minkowski_exponent <= REAL64_MAX_VAL))) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_NOISE_INVALID_DISTANCE, "%s", "Voronoi metric or exponent is invalid");
  }

  metric.method                 = distance_method == BNDM_EUCLIDEAN ? BNDM_SQUARED_EUCLIDEAN : distance_method;
  metric.minkowski_exponent     = minkowski_exponent;
  search.generator              = generator;
  search.distance               = NULL;
  search.lower_bound            = NULL;
  search.user_data              = &metric;
  search.metric                 = &metric;
  search.minkowski_square_scale = 0.0;
  search.feature_count          = feature_count;

  if (metric.method == BNDM_MINKOWSKI && dimensions <= B_NOISE_VORONOI_HOELDER_AXES_MAX) {
    search.minkowski_square_scale = minkowski_exponent > 2.0 ? blaze_numerics_powf64((real64)dimensions, (2.0 / minkowski_exponent) - 1.0) : 1.0;
  }

  error = b_noise_voronoi_nd_search_run(&search, coordinates, dimensions, max_search_radius, out_features, out_displacements, displacement_capacity,
                                        workspace);

  if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
    return NEXUS_PROGRAM_ERRORS_FORWARD(error);
  }

  if (distance_method == BNDM_EUCLIDEAN) {
    for (rank = 0U; rank < feature_count; rank++) {
      /* False positive: success implies every rank was written; the analyzer pairs a failing search with a success code. */
      /* NOLINTNEXTLINE(clang-analyzer-core.CallAndMessage) */
      out_features[rank].distance = blaze_numerics_sqrtf64(out_features[rank].distance);
    }
  }

  return NEXUS_PROGRAM_ERROR_SUCCESS();
}
NexusError *blaze_noise_voronoi_generate_1d(const BNoiseGenerator *generator, real64 x, BNoiseDistanceMethod distance_method,
                                            real64 minkowski_exponent, uint32 feature_count, BNoiseVoronoiFeature *out_features) {
  BNoiseVoronoiFeatureNd features[BLAZE_NOISE_VORONOI_RANK_MAX];
  real64                 displacements[1U * BLAZE_NOISE_VORONOI_RANK_MAX];
  real64                 coordinates[1];
  real64                 reals[12];
  int64                  integers[3];
  BNoiseWorkspace        workspace;
  NexusError            *error;
  uint32                 rank;

  NEXUS_PROGRAM_PRECONDITION(out_features != NULL, "Voronoi feature output must not be NULL");

  if (feature_count == 0U || feature_count > BLAZE_NOISE_VORONOI_RANK_MAX) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_NOISE_INVALID_FEATURE_COUNT, "%s", "Voronoi feature count is outside its range");
  }

  if ((uint32)distance_method >= (uint32)BNDM_COUNT ||
      (distance_method == BNDM_MINKOWSKI && !(minkowski_exponent >= 1.0 && minkowski_exponent <= REAL64_MAX_VAL))) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_NOISE_INVALID_DISTANCE, "%s", "Voronoi metric or exponent is invalid");
  }

  coordinates[0]             = x;
  workspace.real_values      = reals;
  workspace.real_capacity    = NEXUS_ARRAY_SIZE_ELEMENTS(reals);
  workspace.integer_values   = integers;
  workspace.integer_capacity = NEXUS_ARRAY_SIZE_ELEMENTS(integers);
  error = blaze_noise_voronoi_generate_nd(generator, coordinates, 1U, distance_method, minkowski_exponent, 1U + feature_count, feature_count,
                                          features, displacements, NEXUS_ARRAY_SIZE_ELEMENTS(displacements), &workspace);

  if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
    return NEXUS_PROGRAM_ERRORS_FORWARD(error);
  }

  for (rank = 0U; rank < feature_count; rank++) {
    /* False positive: success implies every rank was written; the analyzer pairs a failing search with a success code. */
    /* NOLINTNEXTLINE(clang-analyzer-core.uninitialized.Assign) */
    out_features[rank].distance       = features[rank].distance;
    out_features[rank].identifier     = features[rank].identifier;
    out_features[rank].displacement.x = displacements[(uint_large)rank * 1U];
    out_features[rank].displacement.y = 0.0;
    out_features[rank].displacement.z = 0.0;
  }

  return NEXUS_PROGRAM_ERROR_SUCCESS();
}

NexusError *blaze_noise_voronoi_generate_2d(const BNoiseGenerator *generator, real64 x, real64 y, BNoiseDistanceMethod distance_method,
                                            real64 minkowski_exponent, uint32 feature_count, BNoiseVoronoiFeature *out_features) {
  BNoiseVoronoiFeatureNd features[BLAZE_NOISE_VORONOI_RANK_MAX];
  real64                 displacements[2U * BLAZE_NOISE_VORONOI_RANK_MAX];
  real64                 coordinates[2];
  real64                 reals[24];
  int64                  integers[6];
  BNoiseWorkspace        workspace;
  NexusError            *error;
  uint32                 rank;

  NEXUS_PROGRAM_PRECONDITION(out_features != NULL, "Voronoi feature output must not be NULL");

  if (feature_count == 0U || feature_count > BLAZE_NOISE_VORONOI_RANK_MAX) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_NOISE_INVALID_FEATURE_COUNT, "%s", "Voronoi feature count is outside its range");
  }

  if ((uint32)distance_method >= (uint32)BNDM_COUNT ||
      (distance_method == BNDM_MINKOWSKI && !(minkowski_exponent >= 1.0 && minkowski_exponent <= REAL64_MAX_VAL))) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_NOISE_INVALID_DISTANCE, "%s", "Voronoi metric or exponent is invalid");
  }

  coordinates[0]             = x;
  coordinates[1]             = y;
  workspace.real_values      = reals;
  workspace.real_capacity    = NEXUS_ARRAY_SIZE_ELEMENTS(reals);
  workspace.integer_values   = integers;
  workspace.integer_capacity = NEXUS_ARRAY_SIZE_ELEMENTS(integers);
  error = blaze_noise_voronoi_generate_nd(generator, coordinates, 2U, distance_method, minkowski_exponent, 2U + feature_count, feature_count,
                                          features, displacements, NEXUS_ARRAY_SIZE_ELEMENTS(displacements), &workspace);

  if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
    return NEXUS_PROGRAM_ERRORS_FORWARD(error);
  }

  for (rank = 0U; rank < feature_count; rank++) {
    /* False positive: success implies every rank was written; the analyzer pairs a failing search with a success code. */
    /* NOLINTNEXTLINE(clang-analyzer-core.uninitialized.Assign) */
    out_features[rank].distance       = features[rank].distance;
    out_features[rank].identifier     = features[rank].identifier;
    out_features[rank].displacement.x = displacements[(uint_large)rank * 2U];
    out_features[rank].displacement.y = displacements[((uint_large)rank * 2U) + 1U];
    out_features[rank].displacement.z = 0.0;
  }

  return NEXUS_PROGRAM_ERROR_SUCCESS();
}

/* -------------------------------------------------------------------------- */
/* SOURCES                                                                    */
/* -------------------------------------------------------------------------- */

static NexusError *b_noise_coordinates_check(real64 x, real64 y, real64 z) {
  if (!b_noise_coordinates_are_finite(x, y, z)) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_NOISE_COORDINATE_RANGE, "%s", "composed noise coordinates must be finite");
  }

  return NEXUS_PROGRAM_ERROR_SUCCESS();
}

static NexusError *b_noise_value_publish(real64 value, real64 *out_value) {
  if (!b_noise_is_finite(value)) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_NOISE_VALUE_RANGE, "%s", "composed noise value is not finite");
  }

  *out_value = value;

  return NEXUS_PROGRAM_ERROR_SUCCESS();
}

NexusError *blaze_noise_source_generate_batch(BNoiseSource source, const BVector3f64 *coordinates, uint_large count, real64 *out_values,
                                              uint_large output_capacity, uint_large *out_completed) {
  NexusError *error;
  uint_large  index;
  real64      value;

  NEXUS_PROGRAM_PRECONDITION(source.sample != NULL, "Noise source must have a sample function");
  NEXUS_PROGRAM_PRECONDITION(out_completed != NULL, "Noise completion output must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(count == 0U || coordinates != NULL, "Nonempty noise coordinates must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(count == 0U || out_values != NULL, "Nonempty noise output must not be NULL");

  *out_completed = 0U;

  if (count > output_capacity || count > UINT_LARGE_MAX_VAL / NEXUS_SIZEOF(*coordinates) || count > UINT_LARGE_MAX_VAL / NEXUS_SIZEOF(*out_values)) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_NOISE_OUTPUT_CAPACITY, "%s", "Noise batch exceeds array capacity");
  }

  if (count == 0U) {
    return NEXUS_PROGRAM_ERROR_SUCCESS();
  }

  if (source.sample_batch != NULL) {
    error = source.sample_batch(source.context, coordinates, count, out_values, out_completed);
    NEXUS_PROGRAM_POSTCONDITION(*out_completed <= count, "Noise batch kernel completion exceeds count");
    NEXUS_PROGRAM_POSTCONDITION((error->code == GLOBAL_NEXUS_ERROR_SUCCESS && *out_completed == count) ||
                                    (error->code != GLOBAL_NEXUS_ERROR_SUCCESS && *out_completed < count),
                                "Noise batch kernel must report a complete success or an incomplete failure");

    if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
      return NEXUS_PROGRAM_ERRORS_FORWARD(error);
    }

    return error;
  }

  for (index = 0U; index < count; index++) {
    error = source.sample(source.context, coordinates[index].x, coordinates[index].y, coordinates[index].z, &value);

    if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
      return NEXUS_PROGRAM_ERRORS_FORWARD(error);
    }

    out_values[index] = value;
    *out_completed    = index + 1U;
  }

  return NEXUS_PROGRAM_ERROR_SUCCESS();
}

NexusError *blaze_noise_source_generate_grid(BNoiseSource source, const BNoiseGrid *grid, real64 *out_values, uint_large output_capacity,
                                             uint_large *out_completed) {
  NexusError *error;
  uint_large  count;
  uint_large  x;
  uint_large  y;
  uint_large  z;
  BVector3f64 position;
  BVector3f64 row_offset;
  BVector3f64 plane_offset;
  real64      value;

  NEXUS_PROGRAM_PRECONDITION(source.sample != NULL, "Noise source must have a sample function");
  NEXUS_PROGRAM_PRECONDITION(grid != NULL, "Noise grid must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(out_completed != NULL, "Noise completion output must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(grid->width == 0U || grid->height == 0U || grid->depth == 0U || out_values != NULL,
                             "Nonempty noise output must not be NULL");

  *out_completed = 0U;

  if (grid->width == 0U || grid->height == 0U || grid->depth == 0U) {
    return NEXUS_PROGRAM_ERROR_SUCCESS();
  }

  if (grid->width > UINT_LARGE_MAX_VAL / grid->height || grid->width * grid->height > UINT_LARGE_MAX_VAL / grid->depth) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_NOISE_INVALID_GRID, "%s", "Noise grid dimensions overflow");
  }

  count = grid->width * grid->height * grid->depth;

  if (count > UINT_LARGE_MAX_VAL / NEXUS_SIZEOF(*out_values) || !b_noise_coordinates_are_finite(grid->origin.x, grid->origin.y, grid->origin.z) ||
      !b_noise_coordinates_are_finite(grid->step_x.x, grid->step_x.y, grid->step_x.z) ||
      !b_noise_coordinates_are_finite(grid->step_y.x, grid->step_y.y, grid->step_y.z) ||
      !b_noise_coordinates_are_finite(grid->step_z.x, grid->step_z.y, grid->step_z.z)) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_NOISE_INVALID_GRID, "%s", "Noise grid vectors or byte size are invalid");
  }

  if (count > output_capacity) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_NOISE_OUTPUT_CAPACITY, "%s", "Noise grid exceeds output capacity");
  }

  if (source.sample_grid != NULL) {
    error = source.sample_grid(source.context, grid, out_values, out_completed);
    NEXUS_PROGRAM_POSTCONDITION(*out_completed <= count, "Noise grid kernel completion exceeds count");
    NEXUS_PROGRAM_POSTCONDITION((error->code == GLOBAL_NEXUS_ERROR_SUCCESS && *out_completed == count) ||
                                    (error->code != GLOBAL_NEXUS_ERROR_SUCCESS && *out_completed < count),
                                "Noise grid kernel must report a complete success or an incomplete failure");

    if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
      return NEXUS_PROGRAM_ERRORS_FORWARD(error);
    }

    return error;
  }

  for (z = 0U; z < grid->depth; z++) {
    plane_offset.x = (real64)z * grid->step_z.x;
    plane_offset.y = (real64)z * grid->step_z.y;
    plane_offset.z = (real64)z * grid->step_z.z;

    for (y = 0U; y < grid->height; y++) {
      row_offset.x = (real64)y * grid->step_y.x;
      row_offset.y = (real64)y * grid->step_y.y;
      row_offset.z = (real64)y * grid->step_y.z;

      for (x = 0U; x < grid->width; x++) {
        /* Derive each position from its index: no accumulated step drift. */
        position.x = ((grid->origin.x + ((real64)x * grid->step_x.x)) + row_offset.x) + plane_offset.x;
        position.y = ((grid->origin.y + ((real64)x * grid->step_x.y)) + row_offset.y) + plane_offset.y;
        position.z = ((grid->origin.z + ((real64)x * grid->step_x.z)) + row_offset.z) + plane_offset.z;
        error      = b_noise_coordinates_check(position.x, position.y, position.z);

        if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
          return NEXUS_PROGRAM_ERRORS_FORWARD(error);
        }

        error = source.sample(source.context, position.x, position.y, position.z, &value);

        if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
          return NEXUS_PROGRAM_ERRORS_FORWARD(error);
        }

        out_values[*out_completed] = value;
        (*out_completed)++;
      }
    }
  }

  return NEXUS_PROGRAM_ERROR_SUCCESS();
}

static BNoiseSource b_noise_source_bind_generator(BNoiseSampleFunction *sample, const BNoiseGenerator *generator, BNoiseGeneratorKind kind) {
  NEXUS_PROGRAM_PRECONDITION(generator != NULL, "Noise source generator must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(generator->_initialized, "Noise source generator must be initialized");
  NEXUS_PROGRAM_PRECONDITION(generator->kind == kind, "Noise source generator kind does not match the sampler");
  (void)kind; /* Read only by developer-mode checks. */

  return blaze_noise_source_make(sample, generator);
}

static NexusError *b_noise_source_sample_perlin(const void *context, real64 x, real64 y, real64 z, real64 *out_value) {
  NexusError *error;

  error = b_noise_coordinates_check(x, y, z);

  if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
    return NEXUS_PROGRAM_ERRORS_FORWARD(error);
  }

  *out_value = blaze_noise_perlin_generate((const BNoiseGenerator *)context, x, y, z);

  return NEXUS_PROGRAM_ERROR_SUCCESS();
}

static NexusError *b_noise_source_sample_perlin_improved(const void *context, real64 x, real64 y, real64 z, real64 *out_value) {
  NexusError *error;

  error = b_noise_coordinates_check(x, y, z);

  if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
    return NEXUS_PROGRAM_ERRORS_FORWARD(error);
  }

  *out_value = blaze_noise_perlin_improved_generate((const BNoiseGenerator *)context, x, y, z);

  return NEXUS_PROGRAM_ERROR_SUCCESS();
}

static NexusError *b_noise_source_sample_simplex(const void *context, real64 x, real64 y, real64 z, real64 *out_value) {
  NexusError *error;

  error = b_noise_coordinates_check(x, y, z);

  if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
    return NEXUS_PROGRAM_ERRORS_FORWARD(error);
  }

  *out_value = blaze_noise_simplex_generate((const BNoiseGenerator *)context, x, y, z);

  return NEXUS_PROGRAM_ERROR_SUCCESS();
}

static NexusError *b_noise_source_sample_value(const void *context, real64 x, real64 y, real64 z, real64 *out_value) {
  NexusError *error;

  error = b_noise_coordinates_check(x, y, z);

  if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
    return NEXUS_PROGRAM_ERRORS_FORWARD(error);
  }

  *out_value = blaze_noise_value_generate((const BNoiseGenerator *)context, x, y, z);

  return NEXUS_PROGRAM_ERROR_SUCCESS();
}

static NexusError *b_noise_source_sample_voronoi(const void *context, real64 x, real64 y, real64 z, real64 *out_value) {
  const BNoiseVoronoiSource *voronoi;
  BNoiseVoronoiFeature       features[BLAZE_NOISE_VORONOI_RANK_MAX];
  NexusError                *error;
  uint32                     feature_count;
  real64                     value;

  voronoi = (const BNoiseVoronoiSource *)context;

  if ((uint32)voronoi->output >= (uint32)BNVO_COUNT) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_NOISE_INVALID_COMPOSITION, "%s", "unknown Voronoi source output");
  }

  feature_count = voronoi->output == BNVO_DIFFERENCE ? 2U : voronoi->rank;

  if (feature_count == 0U || feature_count > BLAZE_NOISE_VORONOI_RANK_MAX) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_NOISE_INVALID_FEATURE_COUNT, "%s",
                                       "Voronoi source rank must be in [1, BLAZE_NOISE_VORONOI_RANK_MAX]");
  }

  /* A successful search overwrites every element read below, so only those are cleared. */
  nexus_memory_bytes_clear(features, (uint_large)feature_count * NEXUS_SIZEOF(features[0]));

  if (voronoi->distance == NULL) {
    error = blaze_noise_voronoi_generate(voronoi->generator, x, y, z, voronoi->distance_method, voronoi->minkowski_exponent, feature_count, features);
  } else {
    error = blaze_noise_voronoi_generate_custom(voronoi->generator, x, y, z, voronoi->distance, voronoi->lower_bound, voronoi->user_data,
                                                voronoi->max_search_radius, feature_count, features);
  }

  if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
    return NEXUS_PROGRAM_ERRORS_FORWARD(error);
  }

  if (voronoi->output == BNVO_DIFFERENCE) {
    value = features[1].distance - features[0].distance;
  } else if (voronoi->output == BNVO_DISTANCE) {
    value = features[feature_count - 1U].distance;
  } else {
    /* The top 53 bits give an exactly representable value in [0, 1). */
    value = (real64)(features[feature_count - 1U].identifier >> 11U) / 9007199254740992.0;
  }

  return b_noise_value_publish(value, out_value);
}

BNoiseSource blaze_noise_source_make_perlin(const BNoiseGenerator *generator) {
  return b_noise_source_bind_generator(b_noise_source_sample_perlin, generator, BNGK_PERLIN);
}

BNoiseSource blaze_noise_source_make_perlin_improved(const BNoiseGenerator *generator) {
  return b_noise_source_bind_generator(b_noise_source_sample_perlin_improved, generator, BNGK_PERLIN);
}

BNoiseSource blaze_noise_source_make_simplex(const BNoiseGenerator *generator) {
  return b_noise_source_bind_generator(b_noise_source_sample_simplex, generator, BNGK_SIMPLEX);
}

BNoiseSource blaze_noise_source_make_value(const BNoiseGenerator *generator) {
  return b_noise_source_bind_generator(b_noise_source_sample_value, generator, BNGK_VALUE);
}

BNoiseSource blaze_noise_voronoi_source_make(const BNoiseVoronoiSource *voronoi_source) {
  NEXUS_PROGRAM_PRECONDITION(voronoi_source != NULL, "Voronoi source settings must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(voronoi_source->generator != NULL, "Voronoi source generator must not be NULL");

  return blaze_noise_source_make(b_noise_source_sample_voronoi, voronoi_source);
}

/* -------------------------------------------------------------------------- */
/* COMPOSITION LAYERS                                                         */
/* -------------------------------------------------------------------------- */

static NexusError *b_noise_transform_sample(const void *context, real64 x, real64 y, real64 z, real64 *out_value) {
  const BNoiseTransform *transform;
  BVector3f64            position;
  BVector3f64            rotated;
  BVector3f64            transformed;
  NexusError            *error;
  real64                 value;

  transform = (const BNoiseTransform *)context;
  position  = blaze_vector3f64_make(x, y, z);
  rotated =
      blaze_vector3f64_make(blaze_vector3f64_dot(transform->rotation_rows[0], position), blaze_vector3f64_dot(transform->rotation_rows[1], position),
                            blaze_vector3f64_dot(transform->rotation_rows[2], position));
  transformed = blaze_vector3f64_add(blaze_vector3f64_multiply_scalar(rotated, transform->frequency), transform->spatial_offset);
  error       = b_noise_coordinates_check(transformed.x, transformed.y, transformed.z);

  if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
    return NEXUS_PROGRAM_ERRORS_FORWARD(error);
  }

  error = blaze_noise_source_generate(transform->source, transformed.x, transformed.y, transformed.z, &value);

  if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
    return NEXUS_PROGRAM_ERRORS_FORWARD(error);
  }

  return b_noise_value_publish((transform->amplitude * value) + transform->bias, out_value);
}

static NexusError *b_noise_octave_sample(BNoiseSource source, real64 frequency, real64 x, real64 y, real64 z, real64 *out_value) {
  NexusError *error;

  error = b_noise_coordinates_check(frequency * x, frequency * y, frequency * z);

  if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
    return NEXUS_PROGRAM_ERRORS_FORWARD(error);
  }

  return blaze_noise_source_generate(source, frequency * x, frequency * y, frequency * z, out_value);
}

static NexusError *b_noise_octaves_check(uint32 octaves, real64 persistence) {
  if (octaves == 0U || octaves > BLAZE_NOISE_OCTAVE_COUNT_MAX || !(persistence >= 0.0 && persistence <= REAL64_MAX_VAL)) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_NOISE_INVALID_COMPOSITION, "%s",
                                       "fractal noise needs a supported octave count and a finite nonnegative persistence");
  }

  return NEXUS_PROGRAM_ERROR_SUCCESS();
}

/* Shared by fBm and turbulence, which differ only in folding each octave to its magnitude. */
static NexusError *b_noise_fbm_accumulate(const BNoiseFbm *fbm, boolean use_magnitude, real64 x, real64 y, real64 z, real64 *out_value) {
  NexusError *error;
  real64      frequency;
  real64      weight;
  real64      weight_sum;
  real64      total;
  real64      value;
  uint32      octave;

  error = b_noise_octaves_check(fbm->octaves, fbm->persistence);

  if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
    return NEXUS_PROGRAM_ERRORS_FORWARD(error);
  }

  frequency  = fbm->frequency;
  weight     = 1.0;
  weight_sum = 0.0;
  total      = 0.0;
  value      = 0.0;

  for (octave = 0U; octave < fbm->octaves; octave++) {
    error = b_noise_octave_sample(fbm->source, frequency, x, y, z, &value);

    if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
      return NEXUS_PROGRAM_ERRORS_FORWARD(error);
    }

    total += weight * (use_magnitude ? blaze_numerics_fabsf64(value) : value);
    weight_sum += weight;
    frequency *= fbm->lacunarity;
    weight *= fbm->persistence;
  }

  /* The first weight is 1, so the sum cannot be zero. */
  if (fbm->normalized) {
    total /= weight_sum;
  }

  return b_noise_value_publish(fbm->amplitude * total, out_value);
}

static NexusError *b_noise_fbm_sample(const void *context, real64 x, real64 y, real64 z, real64 *out_value) {
  return b_noise_fbm_accumulate((const BNoiseFbm *)context, FALSE, x, y, z, out_value);
}

static NexusError *b_noise_turbulence_sample(const void *context, real64 x, real64 y, real64 z, real64 *out_value) {
  return b_noise_fbm_accumulate((const BNoiseTurbulence *)context, TRUE, x, y, z, out_value);
}

static NexusError *b_noise_ridged_sample(const void *context, real64 x, real64 y, real64 z, real64 *out_value) {
  const BNoiseRidged *ridged;
  NexusError         *error;
  real64              frequency;
  real64              weight;
  real64              weight_sum;
  real64              total;
  real64              value;
  real64              signal;
  real64              feedback;
  uint32              octave;

  ridged = (const BNoiseRidged *)context;
  error  = b_noise_octaves_check(ridged->octaves, ridged->persistence);

  if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
    return NEXUS_PROGRAM_ERRORS_FORWARD(error);
  }

  frequency  = ridged->frequency;
  weight     = 1.0;
  weight_sum = 0.0;
  total      = 0.0;
  value      = 0.0;
  feedback   = 1.0;

  for (octave = 0U; octave < ridged->octaves; octave++) {
    error = b_noise_octave_sample(ridged->source, frequency, x, y, z, &value);

    if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
      return NEXUS_PROGRAM_ERRORS_FORWARD(error);
    }

    signal = ridged->ridge_offset - blaze_numerics_fabsf64(value);
    signal = signal * signal * feedback;
    total += weight * signal;
    weight_sum += weight;

    /* The weighted signal gates the next octave, so detail gathers on ridges. */
    feedback = signal * ridged->gain;

    if (feedback > 1.0) {
      feedback = 1.0;
    }

    if (feedback < 0.0) {
      feedback = 0.0;
    }

    frequency *= ridged->lacunarity;
    weight *= ridged->persistence;
  }

  if (ridged->normalized) {
    total /= weight_sum;
  }

  return b_noise_value_publish(ridged->amplitude * total, out_value);
}

static NexusError *b_noise_warp_sample(const void *context, real64 x, real64 y, real64 z, real64 *out_value) {
  const BNoiseDomainWarp *warp;
  BVector3f64             position;
  BVector3f64             warp_position;
  BVector3f64             displaced;
  NexusError             *error;
  real64                  components[3];
  uint32                  axis;

  warp     = (const BNoiseDomainWarp *)context;
  position = blaze_vector3f64_make(x, y, z);

  for (axis = 0U; axis < 3U; axis++) {
    warp_position = blaze_vector3f64_add(blaze_vector3f64_multiply_scalar(position, warp->frequency), warp->component_offsets[axis]);
    error         = b_noise_coordinates_check(warp_position.x, warp_position.y, warp_position.z);

    if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
      return NEXUS_PROGRAM_ERRORS_FORWARD(error);
    }

    error = blaze_noise_source_generate(warp->warp_source, warp_position.x, warp_position.y, warp_position.z, &components[axis]);

    if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
      return NEXUS_PROGRAM_ERRORS_FORWARD(error);
    }
  }

  displaced = blaze_vector3f64_add(
      position, blaze_vector3f64_multiply_scalar(blaze_vector3f64_make(components[0], components[1], components[2]), warp->amplitude));
  error = b_noise_coordinates_check(displaced.x, displaced.y, displaced.z);

  if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
    return NEXUS_PROGRAM_ERRORS_FORWARD(error);
  }

  return blaze_noise_source_generate(warp->source, displaced.x, displaced.y, displaced.z, out_value);
}

BNoiseSource blaze_noise_transform_source_make(const BNoiseTransform *transform) {
  NEXUS_PROGRAM_PRECONDITION(transform != NULL, "Noise transform must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(transform->source.sample != NULL, "Noise transform needs a source");

  return blaze_noise_source_make(b_noise_transform_sample, transform);
}

BNoiseSource blaze_noise_fbm_source_make(const BNoiseFbm *fbm) {
  NEXUS_PROGRAM_PRECONDITION(fbm != NULL, "Noise fBm must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(fbm->source.sample != NULL, "Noise fBm needs a source");

  return blaze_noise_source_make(b_noise_fbm_sample, fbm);
}

BNoiseSource blaze_noise_turbulence_source_make(const BNoiseTurbulence *turbulence) {
  NEXUS_PROGRAM_PRECONDITION(turbulence != NULL, "Noise turbulence must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(turbulence->source.sample != NULL, "Noise turbulence needs a source");

  return blaze_noise_source_make(b_noise_turbulence_sample, turbulence);
}

BNoiseSource blaze_noise_ridged_source_make(const BNoiseRidged *ridged) {
  NEXUS_PROGRAM_PRECONDITION(ridged != NULL, "Ridged noise must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(ridged->source.sample != NULL, "Ridged noise needs a source");

  return blaze_noise_source_make(b_noise_ridged_sample, ridged);
}

BNoiseSource blaze_noise_warp_source_make(const BNoiseDomainWarp *warp) {
  NEXUS_PROGRAM_PRECONDITION(warp != NULL, "Noise warp must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(warp->source.sample != NULL, "Noise warp needs a source");
  NEXUS_PROGRAM_PRECONDITION(warp->warp_source.sample != NULL, "Noise warp needs a warp source");

  return blaze_noise_source_make(b_noise_warp_sample, warp);
}
