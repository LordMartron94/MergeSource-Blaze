#include <nexus.h>

#include "../blaze.h" /* IWYU pragma: keep */

/* Median of seven timings of each array kernel, beside the plain loop it replaces. */

#define ROUNDS  7U
#define LONGEST 1048576U
#define LARGEST 1024U

typedef enum BBenchmarkKernel {
  BBK_PLAIN,
  BBK_KERNEL,
  BBK_FUSED,
  BBK_POOL,
  BBK_COUNT
} BBenchmarkKernel;

static real64 b_benchmark_median(real64 *values) {
  uint32 i;
  uint32 j;

  for (i = 1; i < ROUNDS; i++) {
    for (j = i; j > 0 && values[j] < values[j - 1U]; j--) {
      real64 swapped = values[j];

      values[j]      = values[j - 1U];
      values[j - 1U] = swapped;
    }
  }

  return values[ROUNDS / 2U];
}

/* The macro takes a type name, which cannot be parenthesised. */
/* NOLINTBEGIN(bugprone-macro-parentheses) */

/* The loops the matrix multiply used before the kernels, and a dot product as usually written. */
#define B_BENCHMARK_PLAIN(REAL, S)                                                                                                                   \
  static void b_benchmark_product##S(const REAL *left, const REAL *right, REAL *out, uint32 size) {                                                  \
    uint32 row;                                                                                                                                      \
    uint32 column;                                                                                                                                   \
    uint32 k;                                                                                                                                        \
                                                                                                                                                     \
    for (row = 0; row < size; row++) {                                                                                                               \
      for (column = 0; column < size; column++) {                                                                                                    \
        out[((size_t)row * size) + column] = 0;                                                                                                      \
      }                                                                                                                                              \
                                                                                                                                                     \
      for (k = 0; k < size; k++) {                                                                                                                   \
        REAL scale = left[((size_t)row * size) + k];                                                                                                 \
                                                                                                                                                     \
        for (column = 0; column < size; column++) {                                                                                                  \
          out[((size_t)row * size) + column] += scale * right[((size_t)k * size) + column];                                                          \
        }                                                                                                                                            \
      }                                                                                                                                              \
    }                                                                                                                                                \
  }                                                                                                                                                  \
                                                                                                                                                     \
  static REAL b_benchmark_dot##S(const REAL *left, const REAL *right, size_t count) {                                                                \
    REAL   total = 0;                                                                                                                                \
    size_t i;                                                                                                                                        \
                                                                                                                                                     \
    for (i = 0; i < count; i++) {                                                                                                                    \
      total += left[i] * right[i];                                                                                                                   \
    }                                                                                                                                                \
                                                                                                                                                     \
    return total;                                                                                                                                    \
  }                                                                                                                                                  \
                                                                                                                                                     \
  static real64 b_benchmark_dots##S(NexusThreadsPool *pool) {                                                                                        \
    static REAL   left[LONGEST];                                                                                                                     \
    static REAL   right[LONGEST];                                                                                                                    \
    static size_t counts[] = {256U, 4096U, 65536U, LONGEST};                                                                                         \
    real64        times[3][ROUNDS];                                                                                                                  \
    real64        sink  = 0;                                                                                                                         \
    uint64        state = 3U;                                                                                                                        \
    size_t        i;                                                                                                                                 \
    uint32        size;                                                                                                                              \
    uint32        round;                                                                                                                             \
    uint32        mode;                                                                                                                              \
                                                                                                                                                     \
    (void)pool;                                                                                                                                      \
                                                                                                                                                     \
    for (i = 0; i < LONGEST; i++) {                                                                                                                  \
      left[i]  = (REAL)nexus_random_real64_from_uint64(nexus_random_splitmix64_next(&state));                                                        \
      right[i] = (REAL)nexus_random_real64_from_uint64(nexus_random_splitmix64_next(&state));                                                        \
    }                                                                                                                                                \
                                                                                                                                                     \
    for (size = 0; size < 4U; size++) {                                                                                                              \
      size_t count  = counts[size];                                                                                                                  \
      uint32 repeat = (uint32)(((size_t)16 * LONGEST) / count);                                                                                      \
                                                                                                                                                     \
      for (round = 0; round < ROUNDS; round++) {                                                                                                     \
        for (mode = 0; mode < 3U; mode++) {                                                                                                          \
          NexusTime begin = nexus_time_get_monotonic();                                                                                              \
          uint32    iteration;                                                                                                                       \
                                                                                                                                                     \
          for (iteration = 0; iteration < repeat; iteration++) {                                                                                     \
            left[iteration % count] += (REAL)1.0e-6;                                                                                                 \
            sink += (real64)(mode == BBK_PLAIN    ? b_benchmark_dot##S(left, right, count)                                                           \
                             : mode == BBK_KERNEL ? blaze_kernel_dot##S(left, right, count)                                                          \
                                                  : blaze_kernel_dot_fused##S(left, right, count));                                                  \
          }                                                                                                                                          \
                                                                                                                                                     \
          times[mode][round] = (real64)nexus_time_duration_between(begin, nexus_time_get_monotonic()).nanoseconds / (real64)repeat;                  \
        }                                                                                                                                            \
      }                                                                                                                                              \
                                                                                                                                                     \
      (void)nexus_stdio_stdout_write_formatted("dot    " #S " %8zu: plain %10.1f ns, kernel %10.1f ns, fused %10.1f ns\n", count,                    \
                                               b_benchmark_median(times[BBK_PLAIN]), b_benchmark_median(times[BBK_KERNEL]),                          \
                                               b_benchmark_median(times[BBK_FUSED]));                                                                \
    }                                                                                                                                                \
                                                                                                                                                     \
    return sink;                                                                                                                                     \
  }                                                                                                                                                  \
                                                                                                                                                     \
  static real64 b_benchmark_products##S(NexusThreadsPool *pool) {                                                                                    \
    static REAL   left[(size_t)LARGEST * LARGEST];                                                                                                   \
    static REAL   right[(size_t)LARGEST * LARGEST];                                                                                                  \
    static REAL   out[(size_t)LARGEST * LARGEST];                                                                                                    \
    static uint32 sizes[] = {8U, 16U, 64U, 256U, LARGEST};                                                                                           \
    real64        times[BBK_COUNT][ROUNDS];                                                                                                          \
    real64        sink  = 0;                                                                                                                         \
    uint64        state = 5U;                                                                                                                        \
    size_t        i;                                                                                                                                 \
    uint32        at;                                                                                                                                \
    uint32        round;                                                                                                                             \
    uint32        mode;                                                                                                                              \
                                                                                                                                                     \
    for (i = 0; i < (size_t)LARGEST * LARGEST; i++) {                                                                                                \
      left[i]  = (REAL)nexus_random_real64_from_uint64(nexus_random_splitmix64_next(&state));                                                        \
      right[i] = (REAL)nexus_random_real64_from_uint64(nexus_random_splitmix64_next(&state));                                                        \
    }                                                                                                                                                \
                                                                                                                                                     \
    for (at = 0; at < 5U; at++) {                                                                                                                    \
      uint32 size   = sizes[at];                                                                                                                     \
      uint32 repeat = size >= LARGEST ? 1U : (uint32)(33554432U / (size * size * size)) + 1U;                                                        \
                                                                                                                                                     \
      for (round = 0; round < ROUNDS; round++) {                                                                                                     \
        for (mode = 0; mode < BBK_COUNT; mode++) {                                                                                                   \
          NexusTime begin = nexus_time_get_monotonic();                                                                                              \
          uint32    iteration;                                                                                                                       \
                                                                                                                                                     \
          for (iteration = 0; iteration < repeat; iteration++) {                                                                                     \
            left[iteration % ((size_t)size * size)] += (REAL)1.0e-6;                                                                                 \
                                                                                                                                                     \
            if (mode == BBK_PLAIN) {                                                                                                                 \
              b_benchmark_product##S(left, right, out, size);                                                                                        \
            } else if (mode == BBK_FUSED) {                                                                                                          \
              blaze_kernel_matrix_multiply_fused##S(left, size, right, size, out, size, size, size, size, NULL);                                     \
            } else {                                                                                                                                 \
              blaze_kernel_matrix_multiply##S(left, size, right, size, out, size, size, size, size, mode == BBK_POOL ? pool : NULL);                 \
            }                                                                                                                                        \
                                                                                                                                                     \
            sink += (real64)out[0];                                                                                                                  \
          }                                                                                                                                          \
                                                                                                                                                     \
          times[mode][round] = (real64)nexus_time_duration_between(begin, nexus_time_get_monotonic()).nanoseconds / (real64)repeat / 1000.0;         \
        }                                                                                                                                            \
      }                                                                                                                                              \
                                                                                                                                                     \
      (void)nexus_stdio_stdout_write_formatted("matrix " #S " %8u: plain %10.2f us, kernel %10.2f us, fused %10.2f us, pool %10.2f us\n", size,      \
                                               b_benchmark_median(times[BBK_PLAIN]), b_benchmark_median(times[BBK_KERNEL]),                          \
                                               b_benchmark_median(times[BBK_FUSED]), b_benchmark_median(times[BBK_POOL]));                           \
    }                                                                                                                                                \
                                                                                                                                                     \
    return sink;                                                                                                                                     \
  }

B_BENCHMARK_PLAIN(real32, f32)
B_BENCHMARK_PLAIN(real64, f64)

/* NOLINTEND(bugprone-macro-parentheses) */

int main(void) {
  NexusThreadsPool *pool  = NULL;
  NexusError       *error = nexus_threads_pool_create(3U, &pool);
  volatile real64   sink;

  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "%s", "could not start the pool");

  sink = b_benchmark_dotsf32(pool);
  sink = b_benchmark_dotsf64(pool);
  sink = b_benchmark_productsf32(pool);
  sink = b_benchmark_productsf64(pool);
  nexus_threads_pool_destroy(pool);

  return sink != 0 ? 0 : 1;
}
