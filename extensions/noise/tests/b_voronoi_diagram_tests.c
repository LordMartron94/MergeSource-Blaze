#include <nexus.h>

#include <blaze.h>

#include "../blaze_noise.h"

static void b_noise_diagram_check(const BVector2i32 *sites, uint32 site_count, uint32 width, uint32 height) {
  uint32      output[1025];
  uint32      x;
  uint32      y;
  uint32      site;
  uint32      winner;
  int64       dx;
  int64       dy;
  uint64      distance;
  uint64      best;
  NexusError *error;

  NEXUS_PROGRAM_ASSERT_ALWAYS((uint_large)width * (uint_large)height < NEXUS_ARRAY_SIZE_ELEMENTS(output), "Diagram fixture is too large");
  output[(uint_large)width * (uint_large)height] = 12345U;
  error = blaze_noise_voronoi_diagram_generate(sites, site_count, width, height, output, NEXUS_ARRAY_SIZE_ELEMENTS(output));
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "Diagram generation failed");

  for (y = 0U; y < height; y++) {
    for (x = 0U; x < width; x++) {
      winner = 0U;
      best   = UINT64_MAX_VAL;

      for (site = 0U; site < site_count; site++) {
        dx       = (int64)x - (int64)sites[site].x;
        dy       = (int64)y - (int64)sites[site].y;
        distance = (uint64)(dx * dx) + (uint64)(dy * dy);

        if (distance < best) {
          best   = distance;
          winner = site;
        }
      }

      NEXUS_PROGRAM_ASSERT_ALWAYS(output[((uint_large)y * (uint_large)width) + (uint_large)x] == winner,
                                  "Adaptive diagram differs from exhaustive squared distances");
    }
  }

  NEXUS_PROGRAM_ASSERT_ALWAYS(output[(uint_large)width * (uint_large)height] == 12345U, "Diagram wrote past its image");
}

static void b_noise_diagram_test_wide_distances(void) {
  BVector2i32 sites[2] = {{0, 0}, {100000, 0}};
  uint32     *output;
  uint32      x;
  NexusError *error;

  output = (uint32 *)nexus_memory_allocate(100001U * NEXUS_SIZEOF(*output));
  error  = blaze_noise_voronoi_diagram_generate(sites, 2U, 100001U, 1U, output, 100001U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "Wide integer-distance diagram failed");

  for (x = 0U; x < 100001U; x++) {
    NEXUS_PROGRAM_ASSERT_ALWAYS(output[x] == (x <= 50000U ? 0U : 1U), "Squared distances overflowed or the midpoint tie changed");
  }

  nexus_memory_deallocate(output);
}

int main(void) {
  BVector2i32 sites[16];
  uint32      width;
  uint32      height;
  uint32      seed;
  uint32      site;
  uint32      state;
  uint32      output[9];
  NexusError *error;

  b_noise_diagram_test_wide_distances();

  /* Every small shape, including single rows/columns, odd sizes and duplicates. */
  for (width = 1U; width <= 17U; width++) {
    for (height = 1U; height <= 15U; height++) {
      for (seed = 0U; seed < 8U; seed++) {
        state = seed + 1U;

        for (site = 0U; site < 16U; site++) {
          state         = (state * 1664525U) + 1013904223U;
          sites[site].x = (int32)(state % width);
          state         = (state * 1664525U) + 1013904223U;
          sites[site].y = (int32)(state % height);
        }

        b_noise_diagram_check(sites, 16U, width, height);
      }
    }
  }

  /* Four identical corner labels must fill the whole coherent image. */
  sites[0] = blaze_vector2i32_make(7, 11);
  b_noise_diagram_check(sites, 1U, 31U, 33U);
  sites[0] = blaze_vector2i32_make(0, 0);
  sites[1] = blaze_vector2i32_make(2, 0);
  b_noise_diagram_check(sites, 2U, 3U, 3U);
  sites[0] = blaze_vector2i32_make(2, 0);
  sites[1] = blaze_vector2i32_make(0, 0);
  b_noise_diagram_check(sites, 2U, 3U, 3U);
  sites[1] = sites[0];
  b_noise_diagram_check(sites, 2U, 3U, 3U);

  for (site = 0U; site < 9U; site++) {
    output[site] = 12345U;
  }

  error = blaze_noise_voronoi_diagram_generate(NULL, 0U, 0U, UINT32_MAX_VAL, NULL, 0U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "Zero width must produce an empty diagram");
  error = blaze_noise_voronoi_diagram_generate(NULL, 0U, UINT32_MAX_VAL, 0U, NULL, 0U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "Zero height must produce an empty diagram");
  error = blaze_noise_voronoi_diagram_generate(sites, 0U, 3U, 3U, output, 9U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_BLAZE_ERROR_NOISE_INVALID_SITES, "Empty sites must fail");
  sites[0].x = -1;
  error      = blaze_noise_voronoi_diagram_generate(sites, 1U, 3U, 3U, output, 9U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_BLAZE_ERROR_NOISE_INVALID_SITES, "Negative site must fail");
  sites[0].x = 3;
  error      = blaze_noise_voronoi_diagram_generate(sites, 1U, 3U, 3U, output, 9U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_BLAZE_ERROR_NOISE_INVALID_SITES, "Out-of-image site must fail");
  sites[0].x = 0;
  error      = blaze_noise_voronoi_diagram_generate(sites, 1U, 3U, 3U, output, 8U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_BLAZE_ERROR_NOISE_OUTPUT_CAPACITY, "Short diagram output must fail");
  error = blaze_noise_voronoi_diagram_generate(sites, 1U, UINT32_MAX_VAL, 1U, output, 9U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_BLAZE_ERROR_NOISE_INVALID_GRID, "Oversized diagram dimensions must fail");
  error = blaze_noise_voronoi_diagram_generate(sites, 1U, (uint32)INT32_MAX_VAL, (uint32)INT32_MAX_VAL, output, 9U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code != GLOBAL_NEXUS_ERROR_SUCCESS, "Oversized diagram output must fail without access");

  for (site = 0U; site < 9U; site++) {
    NEXUS_PROGRAM_ASSERT_ALWAYS(output[site] == 12345U, "Failed diagram modified output");
  }

  return 0;
}
