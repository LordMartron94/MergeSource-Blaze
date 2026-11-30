#include <nexus.h>

#include "../blaze.h"

#define B_MATH_BENCHMARK_ITERATIONS 1000000U

static void b_math_benchmark_reference(const BMatrix4f32 *a, const BMatrix4f32 *b, BMatrix4f32 *out) {
  BMatrix4f32 result;
  uint32      i;
  uint32      j;
  uint32      k;

  for (i = 0; i < 4U; i++) {
    for (j = 0; j < 4U; j++) {
      result.elements[i][j] = a->elements[i][0] * b->elements[0][j];

      for (k = 1; k < 4U; k++) {
        result.elements[i][j] += a->elements[i][k] * b->elements[k][j];
      }
    }
  }

  *out = result;
}

#define B_MATH_ND_DIMENSION  128U
#define B_MATH_ND_ITERATIONS 16U

static void b_math_benchmark_nd_reference(const real32 *left, const real32 *right, real32 *out) {
  uint32 i;
  uint32 j;
  uint32 k;
  real32 value;

  for (i = 0; i < B_MATH_ND_DIMENSION; i++) {
    for (j = 0; j < B_MATH_ND_DIMENSION; j++) {
      value = 0;

      for (k = 0; k < B_MATH_ND_DIMENSION; k++) {
        value += left[((size_t)i * B_MATH_ND_DIMENSION) + k] * right[((size_t)k * B_MATH_ND_DIMENSION) + j];
      }

      out[((size_t)i * B_MATH_ND_DIMENSION) + j] = value;
    }
  }
}

static int b_math_benchmark_nd_run(void) {
  static real32     left[((size_t)B_MATH_ND_DIMENSION * B_MATH_ND_DIMENSION)];
  static real32     right[((size_t)B_MATH_ND_DIMENSION * B_MATH_ND_DIMENSION)];
  static real32     out[((size_t)B_MATH_ND_DIMENSION * B_MATH_ND_DIMENSION)];
  BMatrixNdConstf32 a;
  BMatrixNdConstf32 b;
  BMatrixNdf32      output;
  BMathStatus       status;
  NexusTime         begin;
  NexusDuration     duration;
  volatile real64   sink;
  real64            checksum;
  uint32            index;
  uint32            iteration;
  uint32            round;
  uint32            pass;
  uint32            mode;
  uint32            state;

  state = 7U;

  for (index = 0; index < ((size_t)B_MATH_ND_DIMENSION * B_MATH_ND_DIMENSION); index++) {
    state        = (state * 1664525U) + 1013904223U;
    left[index]  = 0;
    right[index] = (real32)(state >> 16U) * 0.0000152587890625F;
    out[index]   = 0;
  }

  status = blaze_matrixndf32_const_view_make(left, B_MATH_ND_DIMENSION, B_MATH_ND_DIMENSION, B_MATH_ND_DIMENSION,
                                             ((size_t)B_MATH_ND_DIMENSION * B_MATH_ND_DIMENSION), &a);

  if (status != BMS_SUCCESS) {
    return 1;
  }

  status = blaze_matrixndf32_const_view_make(right, B_MATH_ND_DIMENSION, B_MATH_ND_DIMENSION, B_MATH_ND_DIMENSION,
                                             ((size_t)B_MATH_ND_DIMENSION * B_MATH_ND_DIMENSION), &b);

  if (status != BMS_SUCCESS) {
    return 1;
  }

  status = blaze_matrixndf32_view_make(out, B_MATH_ND_DIMENSION, B_MATH_ND_DIMENSION, B_MATH_ND_DIMENSION,
                                       ((size_t)B_MATH_ND_DIMENSION * B_MATH_ND_DIMENSION), &output);

  if (status != BMS_SUCCESS) {
    return 1;
  }

  sink = 0;

  for (round = 0; round < 5U; round++) {
    for (pass = 0; pass < 2U; pass++) {
      mode     = (round + pass) & 1U;
      state    = 19U;
      checksum = 0;
      begin    = nexus_time_get_monotonic();

      for (iteration = 0; iteration < B_MATH_ND_ITERATIONS; iteration++) {
        for (index = 0; index < ((size_t)B_MATH_ND_DIMENSION * B_MATH_ND_DIMENSION); index++) {
          state       = (state * 1664525U) + 1013904223U;
          left[index] = (real32)(state >> 16U) * 0.0000152587890625F;
        }

        if (mode == 0U) {
          status = blaze_matrixndf32_multiply(&a, &b, &output);

          if (status != BMS_SUCCESS) {
            return 1;
          }
        } else {
          b_math_benchmark_nd_reference(left, right, out);
        }

        for (index = 0; index < ((size_t)B_MATH_ND_DIMENSION * B_MATH_ND_DIMENSION); index++) {
          checksum += (real64)out[index];
        }
      }

      duration = nexus_time_duration_between(begin, nexus_time_get_monotonic());
      sink     = checksum;
      (void)nexus_stdio_stdout_write_formatted("dimension=%u round=%u kernel=%s ns_per_matrix=%.3f checksum=%.9f\n", B_MATH_ND_DIMENSION, round,
                                               mode == 0U ? "blaze_nd" : "column_loop", (real64)duration.nanoseconds / (real64)B_MATH_ND_ITERATIONS,
                                               checksum);
    }
  }

  return sink > 0 ? 0 : 1;
}

int main(void) {
  BMatrix4f32     left[64];
  BMatrix4f32     right[64];
  BMatrix4f32     result;
  NexusTime       begin;
  NexusDuration   duration;
  volatile real64 sink;
  real64          checksum;
  uint32          i;
  uint32          j;
  uint32          k;
  uint32          iteration;
  uint32          round;
  uint32          mode;

  for (i = 0; i < 64U; i++) {
    for (j = 0; j < 4U; j++) {
      for (k = 0; k < 4U; k++) {
        left[i].elements[j][k]  = (real32)(i + j + k + 1U) * 0.015625F;
        right[i].elements[j][k] = (real32)(i + (j * 3U) + k + 1U) * 0.0078125F;
      }
    }
  }

  sink = 0;

  for (round = 0; round < 5U; round++) {
    for (mode = 0; mode < 2U; mode++) {
      checksum = 0;
      begin    = nexus_time_get_monotonic();

      for (iteration = 0; iteration < B_MATH_BENCHMARK_ITERATIONS; iteration++) {
        if (mode == 0U) {
          blaze_matrix4f32_multiply(&left[iteration & 63U], &right[(iteration >> 6U) & 63U], &result);
        } else {
          b_math_benchmark_reference(&left[iteration & 63U], &right[(iteration >> 6U) & 63U], &result);
        }

        for (j = 0; j < 4U; j++) {
          for (k = 0; k < 4U; k++) {
            checksum += (real64)result.elements[j][k];
          }
        }
      }

      duration = nexus_time_duration_between(begin, nexus_time_get_monotonic());
      sink     = checksum;
      (void)nexus_stdio_stdout_write_formatted("round=%u kernel=%s ns_per_matrix=%.3f checksum=%.9f\n", round, mode == 0U ? "blaze" : "fixed_loop",
                                               (real64)duration.nanoseconds / (real64)B_MATH_BENCHMARK_ITERATIONS, checksum);
    }
  }

  if (sink <= 0) {
    return 1;
  }

  return b_math_benchmark_nd_run();
}
