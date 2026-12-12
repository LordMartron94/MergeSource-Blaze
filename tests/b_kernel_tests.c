#include <nexus.h>

#include "../blaze.h"

/*
The unfused kernels are checked bit for bit against the orders blaze.h states, written out plainly
here. The same file is built against the AVX2 paths and against the portable code.
*/

#define LONGEST     4097U
#define MATRIX_ROWS 500U
#define INNER       620U
#define COLUMNS     80U
#define PADDING     5U

#define CHECK(condition) NEXUS_PROGRAM_ASSERT_ALWAYS((condition), "%s", #condition)

/* Values of very different sizes, so that any change of summation order changes bits. */
static real64 b_test_value(uint64 *state) {
  static const real64 scales[] = {1.0e-3, 1.0e-2, 0.1, 1.0, 10.0, 100.0, 1.0e3};
  uint64              word     = nexus_random_splitmix64_next(state);

  return (nexus_random_real64_from_uint64(word) - 0.5) * scales[word % 7U];
}

/* The macros below take a type name, which cannot be parenthesised. */
/* NOLINTBEGIN(bugprone-macro-parentheses) */

#define B_TEST_DEFINE(REAL, S, BLOCK, TOLERANCE)                                                                                                     \
  static boolean b_test_same##S(REAL first, REAL second) {                                                                                           \
    return (boolean)((first != first && second != second) || nexus_memory_bytes_equal(&first, &second, sizeof(REAL)));                               \
  }                                                                                                                                                  \
                                                                                                                                                     \
  static REAL b_test_dot##S(const REAL *left, const REAL *right, size_t count) {                                                                     \
    REAL   lanes[(size_t)4 * (BLOCK)] = {0};                                                                                                         \
    REAL   total;                                                                                                                                    \
    size_t whole = count - (count % (BLOCK));                                                                                                        \
    size_t width;                                                                                                                                    \
    size_t i;                                                                                                                                        \
                                                                                                                                                     \
    for (i = 0; i < whole; i++) {                                                                                                                    \
      lanes[i % ((size_t)4 * (BLOCK))] += right == NULL ? left[i] : left[i] * right[i];                                                              \
    }                                                                                                                                                \
                                                                                                                                                     \
    for (i = 0; i < (BLOCK); i++) {                                                                                                                  \
      lanes[i] = (lanes[i] + lanes[i + (BLOCK)]) + (lanes[i + ((size_t)2 * (BLOCK))] + lanes[i + ((size_t)3 * (BLOCK))]);                            \
    }                                                                                                                                                \
                                                                                                                                                     \
    for (width = (BLOCK) / 2; width > 0; width /= 2) {                                                                                               \
      for (i = 0; i < width; i++) {                                                                                                                  \
        lanes[i] += lanes[i + width];                                                                                                                \
      }                                                                                                                                              \
    }                                                                                                                                                \
                                                                                                                                                     \
    total = lanes[0];                                                                                                                                \
                                                                                                                                                     \
    for (i = whole; i < count; i++) {                                                                                                                \
      total += right == NULL ? left[i] : left[i] * right[i];                                                                                         \
    }                                                                                                                                                \
                                                                                                                                                     \
    return total;                                                                                                                                    \
  }                                                                                                                                                  \
                                                                                                                                                     \
  static void b_test_arrays##S(void) {                                                                                                               \
    static REAL left[LONGEST];                                                                                                                       \
    static REAL right[LONGEST];                                                                                                                      \
    static REAL accumulator[LONGEST + 1U];                                                                                                           \
    static REAL fused[LONGEST + 1U];                                                                                                                 \
    static REAL expected[LONGEST];                                                                                                                   \
    uint64      state = 41U;                                                                                                                         \
    size_t      count;                                                                                                                               \
    size_t      i;                                                                                                                                   \
                                                                                                                                                     \
    for (i = 0; i < LONGEST; i++) {                                                                                                                  \
      left[i]  = (REAL)b_test_value(&state);                                                                                                         \
      right[i] = (REAL)b_test_value(&state);                                                                                                         \
    }                                                                                                                                                \
                                                                                                                                                     \
    for (count = 0; count <= LONGEST; count += count < 200U ? 1U : 1299U) {                                                                          \
      real64 magnitude = 0;                                                                                                                          \
      REAL   dot       = b_test_dot##S(left, right, count);                                                                                          \
                                                                                                                                                     \
      CHECK(b_test_same##S(blaze_kernel_dot##S(left, right, count), dot));                                                                           \
      CHECK(b_test_same##S(blaze_kernel_sum##S(left, count), b_test_dot##S(left, NULL, count)));                                                     \
                                                                                                                                                     \
      /* The squared distance is the dot of the differences with themselves, in the same order. */                                                   \
      for (i = 0; i < count; i++) {                                                                                                                  \
        expected[i] = left[i] - right[i];                                                                                                            \
      }                                                                                                                                              \
                                                                                                                                                     \
      CHECK(b_test_same##S(blaze_kernel_squared_distance##S(left, right, count), b_test_dot##S(expected, expected, count)));                         \
      CHECK((real64)blaze_numerics_fabs##S(blaze_kernel_squared_distance_fused##S(left, right, count) - b_test_dot##S(expected, expected, count)) <= \
            (TOLERANCE) * (real64)b_test_dot##S(expected, expected, count));                                                                         \
                                                                                                                                                     \
      for (i = 0; i < count; i++) {                                                                                                                  \
        magnitude += (real64)blaze_numerics_fabs##S(left[i] * right[i]);                                                                             \
      }                                                                                                                                              \
                                                                                                                                                     \
      CHECK((real64)blaze_numerics_fabs##S(blaze_kernel_dot_fused##S(left, right, count) - dot) <= (TOLERANCE) * magnitude);                         \
                                                                                                                                                     \
      for (i = 0; i < count; i++) {                                                                                                                  \
        accumulator[i] = right[i];                                                                                                                   \
        fused[i]       = right[i];                                                                                                                   \
        expected[i]    = right[i] + ((REAL)1.5 * left[i]);                                                                                           \
      }                                                                                                                                              \
                                                                                                                                                     \
      accumulator[count] = 7;                                                                                                                        \
      blaze_kernel_add_scaled##S((REAL)1.5, left, accumulator, count);                                                                               \
      blaze_kernel_add_scaled_fused##S((REAL)1.5, left, fused, count);                                                                               \
      CHECK(accumulator[count] == 7);                                                                                                                \
                                                                                                                                                     \
      for (i = 0; i < count; i++) {                                                                                                                  \
        CHECK(b_test_same##S(accumulator[i], expected[i]));                                                                                          \
        CHECK((real64)blaze_numerics_fabs##S(fused[i] - expected[i]) <= ((TOLERANCE) * (real64)blaze_numerics_fabs##S(expected[i])) + (TOLERANCE));  \
      }                                                                                                                                              \
    }                                                                                                                                                \
                                                                                                                                                     \
    /* An accumulator may be the values themselves. */                                                                                               \
    for (i = 0; i < 100U; i++) {                                                                                                                     \
      accumulator[i] = left[i];                                                                                                                      \
    }                                                                                                                                                \
                                                                                                                                                     \
    blaze_kernel_add_scaled##S((REAL)2, accumulator, accumulator, 100U);                                                                             \
                                                                                                                                                     \
    for (i = 0; i < 100U; i++) {                                                                                                                     \
      CHECK(b_test_same##S(accumulator[i], left[i] + ((REAL)2 * left[i])));                                                                          \
    }                                                                                                                                                \
  }                                                                                                                                                  \
                                                                                                                                                     \
  static void b_test_product##S(const REAL *left, const REAL *right, uint32 rows, uint32 inner, uint32 columns, NexusThreadsPool *pool) {            \
    static REAL out[MATRIX_ROWS * (COLUMNS + PADDING)];                                                                                              \
    static REAL fused[MATRIX_ROWS * (COLUMNS + PADDING)];                                                                                            \
    size_t      left_stride  = (size_t)inner + PADDING;                                                                                              \
    size_t      right_stride = (size_t)columns + PADDING;                                                                                            \
    size_t      out_stride   = (size_t)columns + PADDING;                                                                                            \
    uint32      wrong        = 0;                                                                                                                    \
    uint32      row;                                                                                                                                 \
    uint32      column;                                                                                                                              \
    uint32      k;                                                                                                                                   \
                                                                                                                                                     \
    for (row = 0; row < rows * (uint32)out_stride; row++) {                                                                                          \
      out[row]   = (REAL)123;                                                                                                                        \
      fused[row] = (REAL)123;                                                                                                                        \
    }                                                                                                                                                \
                                                                                                                                                     \
    blaze_kernel_matrix_multiply##S(left, left_stride, right, right_stride, out, out_stride, rows, inner, columns, pool);                            \
    blaze_kernel_matrix_multiply_fused##S(left, left_stride, right, right_stride, fused, out_stride, rows, inner, columns, pool);                    \
                                                                                                                                                     \
    for (row = 0; row < rows; row++) {                                                                                                               \
      for (column = 0; column < columns; column++) {                                                                                                 \
        REAL   sum       = 0;                                                                                                                        \
        real64 magnitude = 0;                                                                                                                        \
                                                                                                                                                     \
        for (k = 0; k < inner; k++) {                                                                                                                \
          REAL term = left[(row * left_stride) + k] * right[(k * right_stride) + column];                                                            \
                                                                                                                                                     \
          sum = sum + term;                                                                                                                          \
          magnitude += (real64)blaze_numerics_fabs##S(term);                                                                                         \
        }                                                                                                                                            \
                                                                                                                                                     \
        wrong += b_test_same##S(out[(row * out_stride) + column], sum) ? 0U : 1U;                                                                    \
        wrong += (real64)blaze_numerics_fabs##S(fused[(row * out_stride) + column] - sum) <= (TOLERANCE) * magnitude ? 0U : 1U;                      \
      }                                                                                                                                              \
                                                                                                                                                     \
      for (; column < out_stride; column++) {                                                                                                        \
        wrong += out[(row * out_stride) + column] == (REAL)123 && fused[(row * out_stride) + column] == (REAL)123 ? 0U : 1U;                         \
      }                                                                                                                                              \
    }                                                                                                                                                \
                                                                                                                                                     \
    NEXUS_PROGRAM_ASSERT_ALWAYS(wrong == 0U, "product %u x %u x %u: %u wrong", rows, inner, columns, wrong);                                         \
  }                                                                                                                                                  \
                                                                                                                                                     \
  static void b_test_matrices##S(NexusThreadsPool *pool) {                                                                                           \
    static const uint32 rows_list[]    = {1, 2, 5, 6, 7, 13, 97, 200};                                                                               \
    static const uint32 inner_list[]   = {0, 1, 3, 17, 255, 256, 257, 600};                                                                          \
    static const uint32 columns_list[] = {1, 3, 4, 7, 8, 9, 15, 16, 17, 31, 33, 80};                                                                 \
    static REAL         left[MATRIX_ROWS * (INNER + PADDING)];                                                                                       \
    static REAL         right[INNER * (COLUMNS + PADDING)];                                                                                          \
    static REAL         vector[INNER];                                                                                                               \
    static REAL         out[MATRIX_ROWS];                                                                                                            \
    uint64              state = 7U;                                                                                                                  \
    size_t              i;                                                                                                                           \
    size_t              j;                                                                                                                           \
    size_t              k;                                                                                                                           \
                                                                                                                                                     \
    for (i = 0; i < (NEXUS_SIZEOF(left) / NEXUS_SIZEOF((left)[0])); i++) {                                                                           \
      left[i] = (REAL)b_test_value(&state);                                                                                                          \
    }                                                                                                                                                \
                                                                                                                                                     \
    for (i = 0; i < (NEXUS_SIZEOF(right) / NEXUS_SIZEOF((right)[0])); i++) {                                                                         \
      right[i] = (REAL)b_test_value(&state);                                                                                                         \
    }                                                                                                                                                \
                                                                                                                                                     \
    for (i = 0; i < INNER; i++) {                                                                                                                    \
      vector[i] = (REAL)b_test_value(&state);                                                                                                        \
    }                                                                                                                                                \
                                                                                                                                                     \
    for (i = 0; i < (NEXUS_SIZEOF(rows_list) / NEXUS_SIZEOF((rows_list)[0])); i++) {                                                                 \
      for (j = 0; j < (NEXUS_SIZEOF(inner_list) / NEXUS_SIZEOF((inner_list)[0])); j++) {                                                             \
        for (k = 0; k < (NEXUS_SIZEOF(columns_list) / NEXUS_SIZEOF((columns_list)[0])); k++) {                                                       \
          b_test_product##S(left, right, rows_list[i], inner_list[j], columns_list[k], NULL);                                                        \
        }                                                                                                                                            \
      }                                                                                                                                              \
    }                                                                                                                                                \
                                                                                                                                                     \
    /* Large enough to be split over the pool. */                                                                                                    \
    b_test_product##S(left, right, 200U, INNER, COLUMNS, pool);                                                                                      \
    b_test_product##S(left, right, 101U, 300U, 37U, pool);                                                                                           \
                                                                                                                                                     \
    /* More rows than the kernel takes in one pass. */                                                                                               \
    b_test_product##S(left, right, 493U, 270U, 40U, NULL);                                                                                           \
                                                                                                                                                     \
    blaze_kernel_matrix_vector##S(left, INNER + PADDING, vector, out, 13U, INNER);                                                                   \
                                                                                                                                                     \
    for (i = 0; i < 13U; i++) {                                                                                                                      \
      CHECK(b_test_same##S(out[i], b_test_dot##S(left + (i * (INNER + PADDING)), vector, INNER)));                                                   \
    }                                                                                                                                                \
                                                                                                                                                     \
    /* Infinities, NaN and signed zeros go through like any value. */                                                                                \
    left[0]  = (REAL)BLAZE_NUMERICS_INFINITY_F64;                                                                                                    \
    left[9]  = (REAL) - 0.0;                                                                                                                         \
    left[21] = (REAL)BLAZE_NUMERICS_NAN_F64;                                                                                                         \
    right[4] = 0;                                                                                                                                    \
    CHECK(b_test_same##S(blaze_kernel_dot##S(left, right, 100U), b_test_dot##S(left, right, 100U)));                                                 \
    CHECK(b_test_same##S(blaze_kernel_sum##S(left + 9, 1U), b_test_dot##S(left + 9, NULL, 1U)));                                                     \
    CHECK(b_test_same##S(blaze_kernel_sum##S(left, 64U), b_test_dot##S(left, NULL, 64U)));                                                           \
  }

B_TEST_DEFINE(real32, f32, 8, 1.0e-5)
B_TEST_DEFINE(real64, f64, 4, 1.0e-13)

/* NOLINTEND(bugprone-macro-parentheses) */

int main(void) {
  NexusThreadsPool *pool  = NULL;
  NexusError       *error = nexus_threads_pool_create(3U, &pool);

  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS, "%s", "could not start the pool");

  b_test_arraysf32();
  b_test_arraysf64();
  b_test_matricesf32(pool);
  b_test_matricesf64(pool);
  nexus_threads_pool_destroy(pool);

  return 0;
}
