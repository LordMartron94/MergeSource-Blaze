#include <nexus.h>

#include "../blaze.h"

void blaze_noise_perlin_initialize(BNoiseGenerator *generator, uint64 seed) {
  NexusRandomGenerator random_generator;
  uint32               permutation_index;
  uint32               gradient_index;
  NexusError          *error;

  NEXUS_PROGRAM_PRECONDITION(generator != NULL, "Perlin generator must not be NULL");

  generator->_initialized = FALSE;
  generator->kind         = BNGK_PERLIN;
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

  generator->_initialized = TRUE;
}

real64 blaze_noise_perlin_generate(const BNoiseGenerator *generator, real64 x, real64 y, real64 z) {
  real64 floor_x;
  real64 floor_y;
  real64 floor_z;
  real64 wrapped_x;
  real64 wrapped_y;
  real64 wrapped_z;

  uint32 cell_x;
  uint32 cell_y;
  uint32 cell_z;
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
  floor_x           = blaze_numerics_floorf64(x);
  floor_y           = blaze_numerics_floorf64(y);
  floor_z           = blaze_numerics_floorf64(z);
  offset_x          = x - floor_x;
  offset_y          = y - floor_y;
  offset_z          = z - floor_z;

  /* Reduce floating lattice coordinates before any integer conversion. */
  wrapped_x = blaze_numerics_fmodf64(floor_x, 256.0);
  wrapped_y = blaze_numerics_fmodf64(floor_y, 256.0);
  wrapped_z = blaze_numerics_fmodf64(floor_z, 256.0);

  if (wrapped_x < 0.0) {
    wrapped_x += 256.0;
  }

  if (wrapped_y < 0.0) {
    wrapped_y += 256.0;
  }

  if (wrapped_z < 0.0) {
    wrapped_z += 256.0;
  }

  cell_x = (uint32)wrapped_x;
  cell_y = (uint32)wrapped_y;
  cell_z = (uint32)wrapped_z;

  for (corner_x = 0; corner_x < 2U; corner_x++) {
    uint8 hash_x;

    hash_x = permutation_table[(cell_x + corner_x) & 255U];
    for (corner_y = 0; corner_y < 2U; corner_y++) {
      uint8 hash_xy;

      hash_xy = permutation_table[(hash_x + cell_y + corner_y) & 255U];
      for (corner_z = 0; corner_z < 2U; corner_z++) {
        BVector3f64        displacement;
        uint8              corner_hash;
        const BVector3f64 *gradient;

        corner_hash    = permutation_table[(hash_xy + cell_z + corner_z) & 255U];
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
  real64 floor_x;
  real64 floor_y;
  real64 floor_z;
  real64 wrapped_x;
  real64 wrapped_y;
  real64 wrapped_z;

  uint32 cell_x;
  uint32 cell_y;
  uint32 cell_z;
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
  floor_x           = blaze_numerics_floorf64(x);
  floor_y           = blaze_numerics_floorf64(y);
  floor_z           = blaze_numerics_floorf64(z);
  offset_x          = x - floor_x;
  offset_y          = y - floor_y;
  offset_z          = z - floor_z;

  /* Reduce floating lattice coordinates before any integer conversion. */
  wrapped_x = blaze_numerics_fmodf64(floor_x, 256.0);
  wrapped_y = blaze_numerics_fmodf64(floor_y, 256.0);
  wrapped_z = blaze_numerics_fmodf64(floor_z, 256.0);

  if (wrapped_x < 0.0) {
    wrapped_x += 256.0;
  }

  if (wrapped_y < 0.0) {
    wrapped_y += 256.0;
  }

  if (wrapped_z < 0.0) {
    wrapped_z += 256.0;
  }

  cell_x = (uint32)wrapped_x;
  cell_y = (uint32)wrapped_y;
  cell_z = (uint32)wrapped_z;

  for (corner_x = 0; corner_x < 2U; corner_x++) {
    uint8 hash_x;

    hash_x = permutation_table[(cell_x + corner_x) & 255U];
    for (corner_y = 0; corner_y < 2U; corner_y++) {
      uint8 hash_xy;

      hash_xy = permutation_table[(hash_x + cell_y + corner_y) & 255U];
      for (corner_z = 0; corner_z < 2U; corner_z++) {
        BVector3f64 displacement;
        uint8       corner_hash;
        uint32      gradient_selector;
        real64      first_component;
        real64      second_component;
        real64      gradient_dot;

        corner_hash    = permutation_table[(hash_xy + cell_z + corner_z) & 255U];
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

void blaze_noise_simplex_initialize(BNoiseGenerator *generator, uint64 seed) {
  NexusRandomGenerator random_generator;
  uint32               permutation_index;
  NexusError          *error;

  NEXUS_PROGRAM_PRECONDITION(generator != NULL, "Simplex generator must not be NULL");

  generator->_initialized = FALSE;
  generator->kind         = BNGK_SIMPLEX;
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

void blaze_noise_value_initialize(BNoiseGenerator *generator, uint64 seed) {
  NexusRandomGenerator random_generator;
  uint32               permutation_index;
  uint32               value_index;
  NexusError          *error;

  NEXUS_PROGRAM_PRECONDITION(generator != NULL, "Value generator must not be NULL");

  generator->_initialized = FALSE;
  generator->kind         = BNGK_VALUE;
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

  generator->_initialized = TRUE;
}

real64 blaze_noise_value_generate(const BNoiseGenerator *generator, real64 x, real64 y, real64 z) {
  const uint8  *permutation_table;
  const real64 *value_table;
  real64        floor_x;
  real64        floor_y;
  real64        floor_z;
  real64        wrapped_x;
  real64        wrapped_y;
  real64        wrapped_z;
  uint32        cell_x;
  uint32        cell_y;
  uint32        cell_z;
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
  floor_x           = blaze_numerics_floorf64(x);
  floor_y           = blaze_numerics_floorf64(y);
  floor_z           = blaze_numerics_floorf64(z);
  offset_x          = x - floor_x;
  offset_y          = y - floor_y;
  offset_z          = z - floor_z;

  wrapped_x = blaze_numerics_fmodf64(floor_x, 256.0);
  wrapped_y = blaze_numerics_fmodf64(floor_y, 256.0);
  wrapped_z = blaze_numerics_fmodf64(floor_z, 256.0);

  if (wrapped_x < 0.0) {
    wrapped_x += 256.0;
  }

  if (wrapped_y < 0.0) {
    wrapped_y += 256.0;
  }

  if (wrapped_z < 0.0) {
    wrapped_z += 256.0;
  }

  cell_x = (uint32)wrapped_x;
  cell_y = (uint32)wrapped_y;
  cell_z = (uint32)wrapped_z;

  for (corner_x = 0; corner_x < 2U; corner_x++) {
    uint8 hash_x;

    hash_x = permutation_table[(cell_x + corner_x) & 255U];

    for (corner_y = 0; corner_y < 2U; corner_y++) {
      uint8 hash_xy;

      hash_xy = permutation_table[(hash_x + cell_y + corner_y) & 255U];

      for (corner_z = 0; corner_z < 2U; corner_z++) {
        uint8 corner_hash;

        corner_hash                                                                         = permutation_table[(hash_xy + cell_z + corner_z) & 255U];
        corner_values[NEXUS_INDEX_FLATTEN_3D_ROW_MAJOR(corner_x, corner_y, corner_z, 2, 2)] = value_table[corner_hash];
      }
    }
  }

  fade_x = (offset_x * offset_x * offset_x) * ((offset_x * ((6.0 * offset_x) - 15.0)) + 10.0);
  fade_y = (offset_y * offset_y * offset_y) * ((offset_y * ((6.0 * offset_y) - 15.0)) + 10.0);
  fade_z = (offset_z * offset_z * offset_z) * ((offset_z * ((6.0 * offset_z) - 15.0)) + 10.0);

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
