#include <nexus.h>

#include "../blaze.h"     /* IWYU pragma: keep */
#include "./b_internal.h" /* IWYU pragma: keep */

/* The unfused kernels promise a rounding after every operation, so the compiler must not merge any. */
#ifdef __clang__
#  pragma STDC FP_CONTRACT OFF
#endif

/* Matrix products are split over a pool in runs of this many rows, the height of one AVX2 tile. */
#define B_KERNEL_TILE_ROWS 6U

/* Multiply-adds below which a product is not worth handing to a pool. */
#define B_KERNEL_PARALLEL_MINIMUM 2000000.0

typedef struct BKernelProduct {
  const void *left;
  const void *right;
  void       *out;
  size_t      left_stride;
  size_t      right_stride;
  size_t      out_stride;
  uint32      rows;
  uint32      inner;
  uint32      columns;
  boolean     fused;
} BKernelProduct;

static NEXUS_MAYBE_UNUSED boolean b_kernel_matrix_is_readable(const void *elements, size_t row_stride, uint32 rows, uint32 columns) {
  return (boolean)(rows == 0U || columns == 0U || (elements != NULL && row_stride >= columns));
}

static NEXUS_MAYBE_UNUSED size_t b_kernel_matrix_span(size_t row_stride, uint32 rows, uint32 columns, size_t size) {
  return rows == 0U || columns == 0U ? 0U : (((size_t)(rows - 1U) * row_stride) + columns) * size;
}

/* The macros below take type names, which cannot be parenthesised. */
/* NOLINTBEGIN(bugprone-macro-parentheses) */

/*
The reference order of a reduction. LANES is four times BLOCK, the lanes of one vector register,
so that the AVX2 path keeps the same partial sums in four registers.
*/
#define B_KERNEL_REDUCE(REAL, BLOCK, LANES, TERM)                                                                                                    \
  REAL   lanes[LANES];                                                                                                                               \
  REAL   total;                                                                                                                                      \
  size_t whole = count - (count % (BLOCK));                                                                                                          \
  size_t width;                                                                                                                                      \
  size_t lane;                                                                                                                                       \
  size_t i;                                                                                                                                          \
                                                                                                                                                     \
  for (lane = 0; lane < (LANES); lane++) {                                                                                                           \
    lanes[lane] = 0;                                                                                                                                 \
  }                                                                                                                                                  \
                                                                                                                                                     \
  for (i = 0; i + (LANES) <= whole; i += (LANES)) {                                                                                                  \
    for (lane = 0; lane < (LANES); lane++) {                                                                                                         \
      lanes[lane] += TERM(i + lane);                                                                                                                 \
    }                                                                                                                                                \
  }                                                                                                                                                  \
                                                                                                                                                     \
  for (; i < whole; i++) {                                                                                                                           \
    lanes[i % (LANES)] += TERM(i);                                                                                                                   \
  }                                                                                                                                                  \
                                                                                                                                                     \
  for (lane = 0; lane < (BLOCK); lane++) {                                                                                                           \
    lanes[lane] = (lanes[lane] + lanes[lane + (BLOCK)]) + (lanes[lane + ((size_t)2 * (BLOCK))] + lanes[lane + ((size_t)3 * (BLOCK))]);               \
  }                                                                                                                                                  \
                                                                                                                                                     \
  for (width = (BLOCK) / 2; width > 0; width /= 2) {                                                                                                 \
    for (lane = 0; lane < width; lane++) {                                                                                                           \
      lanes[lane] += lanes[lane + width];                                                                                                            \
    }                                                                                                                                                \
  }                                                                                                                                                  \
                                                                                                                                                     \
  total = lanes[0];                                                                                                                                  \
                                                                                                                                                     \
  for (i = whole; i < count; i++) {                                                                                                                  \
    total += TERM(i);                                                                                                                                \
  }                                                                                                                                                  \
                                                                                                                                                     \
  return total

#define B_KERNEL_DOT_TERM(at)      (left[at] * right[at])
#define B_KERNEL_SUM_TERM(at)      (values[at])
#define B_KERNEL_DISTANCE_TERM(at) ((left[at] - right[at]) * (left[at] - right[at]))

/* Everything that differs between the two precisions is the type and the lane counts. */
#define B_KERNEL_DEFINE(REAL, S, BLOCK, LANES)                                                                                                       \
  static REAL b_kernel_portable_dot##S(const REAL *left, const REAL *right, size_t count) {                                                          \
    B_KERNEL_REDUCE(REAL, BLOCK, LANES, B_KERNEL_DOT_TERM);                                                                                          \
  }                                                                                                                                                  \
                                                                                                                                                     \
  static REAL b_kernel_portable_squared_distance##S(const REAL *left, const REAL *right, size_t count) {                                             \
    B_KERNEL_REDUCE(REAL, BLOCK, LANES, B_KERNEL_DISTANCE_TERM);                                                                                     \
  }                                                                                                                                                  \
                                                                                                                                                     \
  static REAL b_kernel_portable_sum##S(const REAL *values, size_t count) {                                                                           \
    B_KERNEL_REDUCE(REAL, BLOCK, LANES, B_KERNEL_SUM_TERM);                                                                                          \
  }                                                                                                                                                  \
                                                                                                                                                     \
  static void b_kernel_portable_rows##S(const BKernelProduct *product, uint32 row_begin, uint32 row_end) {                                           \
    /* Held in locals: the job could otherwise alias the output, which keeps the loops scalar. */                                                    \
    const REAL  *lefts        = (const REAL *)product->left;                                                                                         \
    const REAL  *rights       = (const REAL *)product->right;                                                                                        \
    REAL        *out          = (REAL *)product->out;                                                                                                \
    const size_t left_stride  = product->left_stride;                                                                                                \
    const size_t right_stride = product->right_stride;                                                                                               \
    const size_t out_stride   = product->out_stride;                                                                                                 \
    const uint32 inner        = product->inner;                                                                                                      \
    const uint32 columns      = product->columns;                                                                                                    \
    uint32       row;                                                                                                                                \
    uint32       column;                                                                                                                             \
    uint32       k;                                                                                                                                  \
                                                                                                                                                     \
    for (row = row_begin; row < row_end; row++) {                                                                                                    \
      const REAL *left   = lefts + ((size_t)row * left_stride);                                                                                      \
      REAL       *target = out + ((size_t)row * out_stride);                                                                                         \
                                                                                                                                                     \
      for (column = 0; column < columns; column++) {                                                                                                 \
        target[column] = 0;                                                                                                                          \
      }                                                                                                                                              \
                                                                                                                                                     \
      for (k = 0; k < inner; k++) {                                                                                                                  \
        const REAL *right = rights + ((size_t)k * right_stride);                                                                                     \
        const REAL  scale = left[k];                                                                                                                 \
                                                                                                                                                     \
        for (column = 0; column < columns; column++) {                                                                                               \
          target[column] = target[column] + (scale * right[column]);                                                                                 \
        }                                                                                                                                            \
      }                                                                                                                                              \
    }                                                                                                                                                \
  }                                                                                                                                                  \
                                                                                                                                                     \
  static void b_kernel_product_rows##S(const BKernelProduct *product, uint32 row_begin, uint32 row_end) {                                            \
    const REAL *left  = (const REAL *)product->left;                                                                                                 \
    const REAL *right = (const REAL *)product->right;                                                                                                \
    REAL       *out   = (REAL *)product->out;                                                                                                        \
                                                                                                                                                     \
    if (product->fused && b_kernel_platform_matrix_rows_fused##S(left, product->left_stride, right, product->right_stride, out, product->out_stride, \
                                                                 row_begin, row_end, product->inner, product->columns)) {                            \
      return;                                                                                                                                        \
    }                                                                                                                                                \
                                                                                                                                                     \
    if (!b_kernel_platform_matrix_rows##S(left, product->left_stride, right, product->right_stride, out, product->out_stride, row_begin, row_end,    \
                                          product->inner, product->columns)) {                                                                       \
      b_kernel_portable_rows##S(product, row_begin, row_end);                                                                                        \
    }                                                                                                                                                \
  }                                                                                                                                                  \
                                                                                                                                                     \
  static void b_kernel_product_range##S(uint_large begin, uint_large end, uint32 participant, void *user_data) {                                     \
    const BKernelProduct *product = (const BKernelProduct *)user_data;                                                                               \
    uint_large            last    = end * B_KERNEL_TILE_ROWS;                                                                                        \
                                                                                                                                                     \
    (void)participant;                                                                                                                               \
    b_kernel_product_rows##S(product, (uint32)(begin * B_KERNEL_TILE_ROWS), last < product->rows ? (uint32)last : product->rows);                    \
  }                                                                                                                                                  \
                                                                                                                                                     \
  static void b_kernel_product_run##S(const REAL *left, size_t left_stride, const REAL *right, size_t right_stride, REAL *out, size_t out_stride,    \
                                      uint32 rows, uint32 inner, uint32 columns, NexusThreadsPool *pool, boolean fused) {                            \
    BKernelProduct product;                                                                                                                          \
    uint_large     tiles = ((uint_large)rows + B_KERNEL_TILE_ROWS - 1U) / B_KERNEL_TILE_ROWS;                                                        \
                                                                                                                                                     \
    NEXUS_PROGRAM_PRECONDITION(b_kernel_matrix_is_readable(left, left_stride, rows, inner), "left must hold rows by inner elements");                \
    NEXUS_PROGRAM_PRECONDITION(b_kernel_matrix_is_readable(right, right_stride, inner, columns), "right must hold inner by columns elements");       \
    NEXUS_PROGRAM_PRECONDITION(b_kernel_matrix_is_readable(out, out_stride, rows, columns), "out must hold rows by columns elements");               \
    NEXUS_PROGRAM_PRECONDITION(!nexus_memory_ranges_overlap(out, b_kernel_matrix_span(out_stride, rows, columns, sizeof(REAL)), left,                \
                                                            b_kernel_matrix_span(left_stride, rows, inner, sizeof(REAL))) &&                         \
                                   !nexus_memory_ranges_overlap(out, b_kernel_matrix_span(out_stride, rows, columns, sizeof(REAL)), right,           \
                                                                b_kernel_matrix_span(right_stride, inner, columns, sizeof(REAL))),                   \
                               "out must not overlap an input");                                                                                     \
                                                                                                                                                     \
    if (rows == 0U || columns == 0U) {                                                                                                               \
      return;                                                                                                                                        \
    }                                                                                                                                                \
                                                                                                                                                     \
    product.left         = left;                                                                                                                     \
    product.right        = right;                                                                                                                    \
    product.out          = out;                                                                                                                      \
    product.left_stride  = left_stride;                                                                                                              \
    product.right_stride = right_stride;                                                                                                             \
    product.out_stride   = out_stride;                                                                                                               \
    product.rows         = rows;                                                                                                                     \
    product.inner        = inner;                                                                                                                    \
    product.columns      = columns;                                                                                                                  \
    product.fused        = fused;                                                                                                                    \
                                                                                                                                                     \
    if (pool != NULL && (real64)rows * (real64)inner * (real64)columns >= B_KERNEL_PARALLEL_MINIMUM) {                                               \
      uint_large grain = (tiles / (4U * ((uint_large)nexus_threads_pool_worker_count_get(pool) + 1U))) + 1U;                                         \
                                                                                                                                                     \
      nexus_threads_pool_range_run(pool, tiles, grain, b_kernel_product_range##S, &product);                                                         \
    } else {                                                                                                                                         \
      b_kernel_product_rows##S(&product, 0U, rows);                                                                                                  \
    }                                                                                                                                                \
  }                                                                                                                                                  \
                                                                                                                                                     \
  REAL blaze_kernel_dot##S(const REAL *left, const REAL *right, size_t count) {                                                                      \
    REAL result;                                                                                                                                     \
                                                                                                                                                     \
    NEXUS_PROGRAM_PRECONDITION(count == 0 || (left != NULL && right != NULL), "arrays must not be NULL");                                            \
                                                                                                                                                     \
    return b_kernel_platform_dot##S(left, right, count, &result) ? result : b_kernel_portable_dot##S(left, right, count);                            \
  }                                                                                                                                                  \
                                                                                                                                                     \
  REAL blaze_kernel_dot_fused##S(const REAL *left, const REAL *right, size_t count) {                                                                \
    REAL result;                                                                                                                                     \
                                                                                                                                                     \
    NEXUS_PROGRAM_PRECONDITION(count == 0 || (left != NULL && right != NULL), "arrays must not be NULL");                                            \
                                                                                                                                                     \
    return b_kernel_platform_dot_fused##S(left, right, count, &result) ? result : blaze_kernel_dot##S(left, right, count);                           \
  }                                                                                                                                                  \
                                                                                                                                                     \
  REAL blaze_kernel_squared_distance##S(const REAL *left, const REAL *right, size_t count) {                                                         \
    REAL result;                                                                                                                                     \
                                                                                                                                                     \
    NEXUS_PROGRAM_PRECONDITION(count == 0 || (left != NULL && right != NULL), "arrays must not be NULL");                                            \
                                                                                                                                                     \
    return b_kernel_platform_squared_distance##S(left, right, count, &result) ? result : b_kernel_portable_squared_distance##S(left, right, count);  \
  }                                                                                                                                                  \
                                                                                                                                                     \
  REAL blaze_kernel_squared_distance_fused##S(const REAL *left, const REAL *right, size_t count) {                                                   \
    REAL result;                                                                                                                                     \
                                                                                                                                                     \
    NEXUS_PROGRAM_PRECONDITION(count == 0 || (left != NULL && right != NULL), "arrays must not be NULL");                                            \
                                                                                                                                                     \
    return b_kernel_platform_squared_distance_fused##S(left, right, count, &result) ? result : blaze_kernel_squared_distance##S(left, right, count); \
  }                                                                                                                                                  \
                                                                                                                                                     \
  REAL blaze_kernel_sum##S(const REAL *values, size_t count) {                                                                                       \
    REAL result;                                                                                                                                     \
                                                                                                                                                     \
    NEXUS_PROGRAM_PRECONDITION(count == 0 || values != NULL, "values must not be NULL");                                                             \
                                                                                                                                                     \
    return b_kernel_platform_sum##S(values, count, &result) ? result : b_kernel_portable_sum##S(values, count);                                      \
  }                                                                                                                                                  \
                                                                                                                                                     \
  void blaze_kernel_add_scaled##S(REAL scale, const REAL *values, REAL *accumulator, size_t count) {                                                 \
    size_t i;                                                                                                                                        \
                                                                                                                                                     \
    NEXUS_PROGRAM_PRECONDITION(count == 0 || (values != NULL && accumulator != NULL), "arrays must not be NULL");                                    \
    NEXUS_PROGRAM_PRECONDITION(values == accumulator ||                                                                                              \
                                   !nexus_memory_ranges_overlap(values, count * sizeof(REAL), accumulator, count * sizeof(REAL)),                    \
                               "accumulator must be values or apart from it");                                                                       \
                                                                                                                                                     \
    if (b_kernel_platform_add_scaled##S(scale, values, accumulator, count)) {                                                                        \
      return;                                                                                                                                        \
    }                                                                                                                                                \
                                                                                                                                                     \
    for (i = 0; i < count; i++) {                                                                                                                    \
      accumulator[i] = accumulator[i] + (scale * values[i]);                                                                                         \
    }                                                                                                                                                \
  }                                                                                                                                                  \
                                                                                                                                                     \
  void blaze_kernel_add_scaled_fused##S(REAL scale, const REAL *values, REAL *accumulator, size_t count) {                                           \
    NEXUS_PROGRAM_PRECONDITION(count == 0 || (values != NULL && accumulator != NULL), "arrays must not be NULL");                                    \
    NEXUS_PROGRAM_PRECONDITION(values == accumulator ||                                                                                              \
                                   !nexus_memory_ranges_overlap(values, count * sizeof(REAL), accumulator, count * sizeof(REAL)),                    \
                               "accumulator must be values or apart from it");                                                                       \
                                                                                                                                                     \
    if (!b_kernel_platform_add_scaled_fused##S(scale, values, accumulator, count)) {                                                                 \
      blaze_kernel_add_scaled##S(scale, values, accumulator, count);                                                                                 \
    }                                                                                                                                                \
  }                                                                                                                                                  \
                                                                                                                                                     \
  void blaze_kernel_matrix_vector##S(const REAL *matrix, size_t row_stride, const REAL *vector, REAL *out, uint32 rows, uint32 columns) {            \
    uint32 row;                                                                                                                                      \
                                                                                                                                                     \
    NEXUS_PROGRAM_PRECONDITION(b_kernel_matrix_is_readable(matrix, row_stride, rows, columns), "matrix must hold rows by columns elements");         \
    NEXUS_PROGRAM_PRECONDITION((columns == 0U || vector != NULL) && (rows == 0U || out != NULL), "vector and out must not be NULL");                 \
    NEXUS_PROGRAM_PRECONDITION(                                                                                                                      \
        !nexus_memory_ranges_overlap(out, rows * sizeof(REAL), matrix, b_kernel_matrix_span(row_stride, rows, columns, sizeof(REAL))) &&             \
            !nexus_memory_ranges_overlap(out, rows * sizeof(REAL), vector, columns * sizeof(REAL)),                                                  \
        "out must not overlap an input");                                                                                                            \
                                                                                                                                                     \
    for (row = 0; row < rows; row++) {                                                                                                               \
      out[row] = blaze_kernel_dot##S(matrix + ((size_t)row * row_stride), vector, columns);                                                          \
    }                                                                                                                                                \
  }                                                                                                                                                  \
                                                                                                                                                     \
  void blaze_kernel_matrix_vector_fused##S(const REAL *matrix, size_t row_stride, const REAL *vector, REAL *out, uint32 rows, uint32 columns) {      \
    uint32 row;                                                                                                                                      \
                                                                                                                                                     \
    NEXUS_PROGRAM_PRECONDITION(b_kernel_matrix_is_readable(matrix, row_stride, rows, columns), "matrix must hold rows by columns elements");         \
    NEXUS_PROGRAM_PRECONDITION((columns == 0U || vector != NULL) && (rows == 0U || out != NULL), "vector and out must not be NULL");                 \
    NEXUS_PROGRAM_PRECONDITION(                                                                                                                      \
        !nexus_memory_ranges_overlap(out, rows * sizeof(REAL), matrix, b_kernel_matrix_span(row_stride, rows, columns, sizeof(REAL))) &&             \
            !nexus_memory_ranges_overlap(out, rows * sizeof(REAL), vector, columns * sizeof(REAL)),                                                  \
        "out must not overlap an input");                                                                                                            \
                                                                                                                                                     \
    for (row = 0; row < rows; row++) {                                                                                                               \
      out[row] = blaze_kernel_dot_fused##S(matrix + ((size_t)row * row_stride), vector, columns);                                                    \
    }                                                                                                                                                \
  }                                                                                                                                                  \
                                                                                                                                                     \
  void blaze_kernel_matrix_multiply##S(const REAL *left, size_t left_stride, const REAL *right, size_t right_stride, REAL *out, size_t out_stride,   \
                                       uint32 rows, uint32 inner, uint32 columns, NexusThreadsPool *pool) {                                          \
    b_kernel_product_run##S(left, left_stride, right, right_stride, out, out_stride, rows, inner, columns, pool, FALSE);                             \
  }                                                                                                                                                  \
                                                                                                                                                     \
  void blaze_kernel_matrix_multiply_fused##S(const REAL *left, size_t left_stride, const REAL *right, size_t right_stride, REAL *out,                \
                                             size_t out_stride, uint32 rows, uint32 inner, uint32 columns, NexusThreadsPool *pool) {                 \
    b_kernel_product_run##S(left, left_stride, right, right_stride, out, out_stride, rows, inner, columns, pool, TRUE);                              \
  }

B_KERNEL_DEFINE(real32, f32, 8, 32)
B_KERNEL_DEFINE(real64, f64, 4, 16)

/* NOLINTEND(bugprone-macro-parentheses) */
