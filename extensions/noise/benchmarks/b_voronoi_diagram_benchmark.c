#include <nexus.h>

#include <blaze.h>

#include "../blaze_noise.h"

/* Independent, exhaustive baseline with exactly the same sites, ties and output. */
static void b_noise_diagram_reference(const BVector2i32 *sites, uint32 site_count, uint32 width, uint32 height, uint32 *output) {
  uint32 x;
  uint32 y;
  uint32 site;
  uint32 winner;
  int64  dx;
  int64  dy;
  uint64 distance;
  uint64 best;

  for (y = 0U; y < height; y++) {
    for (x = 0U; x < width; x++) {
      best   = UINT64_MAX_VAL;
      winner = 0U;

      for (site = 0U; site < site_count; site++) {
        dx       = (int64)x - (int64)sites[site].x;
        dy       = (int64)y - (int64)sites[site].y;
        distance = (uint64)(dx * dx) + (uint64)(dy * dy);

        if (distance < best) {
          best   = distance;
          winner = site;
        }
      }

      output[((uint_large)y * (uint_large)width) + (uint_large)x] = winner;
    }
  }
}

int main(void) {
  static const uint32 cases[][3] = {{512U, 512U, 1U}, {1024U, 1024U, 64U}, {513U, 257U, 128U}, {1U, 1024U, 16U}, {64U, 64U, 4096U}};
  BVector2i32        *sites;
  uint32             *reference;
  uint32             *adaptive;
  uint32              case_index;
  uint32              width;
  uint32              height;
  uint32              site_count;
  uint32              site;
  uint32              state;
  uint32              round;
  uint32              order;
  uint32              method;
  uint32              sample;
  uint32              insertion;
  uint_large          pixels;
  uint_large          pixel;
  int64               timings[2][7];
  int64               elapsed;
  int64               temporary;
  NexusTime           start;
  NexusTime           end;
  NexusDuration       duration;
  NexusError         *error;

  for (case_index = 0U; case_index < NEXUS_ARRAY_SIZE_ELEMENTS(cases); case_index++) {
    width      = cases[case_index][0];
    height     = cases[case_index][1];
    site_count = cases[case_index][2];
    pixels     = (uint_large)width * (uint_large)height;
    sites      = (BVector2i32 *)nexus_memory_allocate((uint_large)site_count * NEXUS_SIZEOF(*sites));
    reference  = (uint32 *)nexus_memory_allocate(pixels * NEXUS_SIZEOF(*reference));
    adaptive   = (uint32 *)nexus_memory_allocate(pixels * NEXUS_SIZEOF(*adaptive));
    state      = 42U;

    for (site = 0U; site < site_count; site++) {
      state         = (state * 1664525U) + 1013904223U;
      sites[site].x = (int32)((state >> 8U) % width);
      state         = (state * 1664525U) + 1013904223U;
      sites[site].y = (int32)((state >> 8U) % height);

      if (site_count == pixels) {
        sites[site].x = (int32)(site % width);
        sites[site].y = (int32)(site / width);
      }
    }

    /* Warm both methods once; alternate order for seven retained paired runs.
       Allocation, site construction, equality checks and printing are untimed. */
    for (round = 0U; round < 8U; round++) {
      for (order = 0U; order < 2U; order++) {
        method = (round + order) % 2U;
        error  = NEXUS_PROGRAM_ERROR_SUCCESS();
        start  = nexus_time_get_monotonic();

        if (method == 0U) {
          b_noise_diagram_reference(sites, site_count, width, height, reference);
        } else {
          error = blaze_noise_voronoi_diagram_generate(sites, site_count, width, height, adaptive, pixels);
        }

        end = nexus_time_get_monotonic();
        NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "Diagram benchmark failed");
        duration = nexus_time_duration_between(start, end);
        elapsed  = duration.nanoseconds;

        if (round != 0U) {
          timings[method][round - 1U] = elapsed;
        }
      }

      for (pixel = 0U; pixel < pixels; pixel++) {
        NEXUS_PROGRAM_ASSERT_ALWAYS(reference[pixel] == adaptive[pixel], "Benchmark methods produced different diagrams");
      }
    }

    for (method = 0U; method < 2U; method++) {
      for (sample = 1U; sample < 7U; sample++) {
        temporary = timings[method][sample];
        insertion = sample;

        while (insertion != 0U && temporary < timings[method][insertion - 1U]) {
          timings[method][insertion] = timings[method][insertion - 1U];
          insertion--;
        }

        timings[method][insertion] = temporary;
      }
    }

    error = nexus_stdio_stdout_write_formatted("%u x %u, %u sites: exhaustive %.3f ms; adaptive %.3f ms; ratio %.2fx (7-run medians)\n",
                                               (unsigned int)width, (unsigned int)height, (unsigned int)site_count, (real64)timings[0][3] / 1.0e6,
                                               (real64)timings[1][3] / 1.0e6, (real64)timings[0][3] / (real64)timings[1][3]);
    NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "Benchmark output failed");
    nexus_memory_deallocate(adaptive);
    nexus_memory_deallocate(reference);
    nexus_memory_deallocate(sites);
  }

  return 0;
}
