/*
The AVX2 paths of the array kernels. Functions here are compiled for AVX2 (and FMA) one by one,
so the library still runs on processors without them; each entry point asks Nexus first.
*/

/* Before nexus.h: the intrinsic headers name C library functions that Nexus forbids afterwards. */
/* BLAZE_KERNEL_PORTABLE_ONLY leaves every entry point declining, so tests reach the portable code. */
#if !defined(BLAZE_KERNEL_PORTABLE_ONLY) && defined(__GNUC__) && (defined(__x86_64__) || defined(__i386__))
#  include <immintrin.h>
#  define B_KERNEL_X86 1
#else
#  define B_KERNEL_X86 0
#endif

#include <nexus.h>

#include "./b_internal.h" /* IWYU pragma: keep */

#if B_KERNEL_X86

#  define B_KERNEL_AVX2 __attribute__((target("avx2")))
#  define B_KERNEL_FMA  __attribute__((target("avx2,fma")))

/* A tile is this many rows; with the six rows' two vectors each, it uses fifteen of the sixteen registers. */
#  define B_KERNEL_ROWS 6U

/* Inner indices per pass, so that one packed panel stays in the first-level cache. */
#  define B_KERNEL_DEPTH 256U

/* Panels packed in one pass along the right-hand rows, so that each row's page is visited once for all of them. */
#  define B_KERNEL_PANELS 4U

/* Multiply-adds below which the plain loops are faster than packing. */
#  define B_KERNEL_PACKING_MINIMUM 512.0

static boolean b_kernel_has_avx2(void) {
  return nexus_platform_cpu_has(NCF_AVX2);
}

static boolean b_kernel_has_fma(void) {
  return (boolean)(nexus_platform_cpu_has(NCF_AVX2) && nexus_platform_cpu_has(NCF_FMA));
}

/* Four registers of partial sums into one value, in the order blaze.h states. */
static B_KERNEL_AVX2 real32 b_kernel_fold_f32(__m256 first, __m256 second, __m256 third, __m256 fourth) {
  __m256 lanes = _mm256_add_ps(_mm256_add_ps(first, second), _mm256_add_ps(third, fourth));
  __m128 half  = _mm_add_ps(_mm256_castps256_ps128(lanes), _mm256_extractf128_ps(lanes, 1));
  __m128 pair  = _mm_add_ps(half, _mm_movehl_ps(half, half));

  return _mm_cvtss_f32(_mm_add_ss(pair, _mm_shuffle_ps(pair, pair, 1)));
}

static B_KERNEL_AVX2 real64 b_kernel_fold_f64(__m256d first, __m256d second, __m256d third, __m256d fourth) {
  __m256d lanes = _mm256_add_pd(_mm256_add_pd(first, second), _mm256_add_pd(third, fourth));
  __m128d half  = _mm_add_pd(_mm256_castpd256_pd128(lanes), _mm256_extractf128_pd(lanes, 1));

  return _mm_cvtsd_f64(_mm_add_sd(half, _mm_unpackhi_pd(half, half)));
}

/* The macros below take type and intrinsic names, which cannot be parenthesised. */
/* The stubs keep the writable signatures of b_internal.h. */
/* NOLINTBEGIN(bugprone-macro-parentheses, readability-non-const-parameter) */

/* Whole vectors go to four registers in turn; what is left over is added one element at a time. */
#  define B_KERNEL_AVX2_REDUCE(VEC, P, S, WIDTH, STEP, TAIL)                                                                                         \
    VEC    first  = _mm256_setzero_##P();                                                                                                            \
    VEC    second = _mm256_setzero_##P();                                                                                                            \
    VEC    third  = _mm256_setzero_##P();                                                                                                            \
    VEC    fourth = _mm256_setzero_##P();                                                                                                            \
    size_t i      = 0;                                                                                                                               \
                                                                                                                                                     \
    for (; i + ((size_t)4 * (WIDTH)) <= count; i += (size_t)4 * (WIDTH)) {                                                                           \
      STEP(P, first, i);                                                                                                                             \
      STEP(P, second, i + (WIDTH));                                                                                                                  \
      STEP(P, third, i + ((size_t)2 * (WIDTH)));                                                                                                     \
      STEP(P, fourth, i + ((size_t)3 * (WIDTH)));                                                                                                    \
    }                                                                                                                                                \
                                                                                                                                                     \
    if (i + (WIDTH) <= count) {                                                                                                                      \
      STEP(P, first, i);                                                                                                                             \
      i += (WIDTH);                                                                                                                                  \
    }                                                                                                                                                \
                                                                                                                                                     \
    if (i + (WIDTH) <= count) {                                                                                                                      \
      STEP(P, second, i);                                                                                                                            \
      i += (WIDTH);                                                                                                                                  \
    }                                                                                                                                                \
                                                                                                                                                     \
    if (i + (WIDTH) <= count) {                                                                                                                      \
      STEP(P, third, i);                                                                                                                             \
      i += (WIDTH);                                                                                                                                  \
    }                                                                                                                                                \
                                                                                                                                                     \
    *out = b_kernel_fold_##S(first, second, third, fourth);                                                                                          \
                                                                                                                                                     \
    for (; i < count; i++) {                                                                                                                         \
      TAIL;                                                                                                                                          \
    }

#  define B_KERNEL_DOT_STEP(P, into, at)   into = _mm256_add_##P(into, _mm256_mul_##P(_mm256_loadu_##P(left + (at)), _mm256_loadu_##P(right + (at))))
#  define B_KERNEL_FUSED_STEP(P, into, at) into = _mm256_fmadd_##P(_mm256_loadu_##P(left + (at)), _mm256_loadu_##P(right + (at)), into)
#  define B_KERNEL_SUM_STEP(P, into, at)   into = _mm256_add_##P(into, _mm256_loadu_##P(values + (at)))

#  define B_KERNEL_DIFFERENCE(P, at)                _mm256_sub_##P(_mm256_loadu_##P(left + (at)), _mm256_loadu_##P(right + (at)))
#  define B_KERNEL_DISTANCE_STEP(P, into, at)       into = _mm256_add_##P(into, _mm256_mul_##P(B_KERNEL_DIFFERENCE(P, at), B_KERNEL_DIFFERENCE(P, at)))
#  define B_KERNEL_FUSED_DISTANCE_STEP(P, into, at) into = _mm256_fmadd_##P(B_KERNEL_DIFFERENCE(P, at), B_KERNEL_DIFFERENCE(P, at), into)

#  define B_KERNEL_PLAIN_MADD(P, a, b, c) _mm256_add_##P(c, _mm256_mul_##P(a, b))
#  define B_KERNEL_FUSED_MADD(P, a, b, c) _mm256_fmadd_##P(a, b, c)
/* c - a * b, rounded once: a fused multiply-add by the negated factor. */
#  define B_KERNEL_FUSED_NMADD(P, a, b, c) _mm256_fnmadd_##P(a, b, c)

/*
rows by two vectors of out, each element gaining its products in the order of the inner index. rows
is a constant at every call, so the loops over it unroll and the sums stay in registers.
*/
#  define B_KERNEL_TILE(NAME, TARGET, REAL, VEC, P, WIDTH, MADD)                                                                                     \
    static __inline__ __attribute__((always_inline)) TARGET void NAME(const uint32 rows, const REAL *left, size_t left_stride, const REAL *packed,   \
                                                                      size_t depth, REAL *out, size_t out_stride) {                                  \
      VEC    low[B_KERNEL_ROWS];                                                                                                                     \
      VEC    high[B_KERNEL_ROWS];                                                                                                                    \
      uint32 row;                                                                                                                                    \
      size_t k;                                                                                                                                      \
                                                                                                                                                     \
      _Pragma("GCC unroll 6") for (row = 0; row < rows; row++) {                                                                                     \
        low[row]  = _mm256_loadu_##P(out + (row * out_stride));                                                                                      \
        high[row] = _mm256_loadu_##P(out + (row * out_stride) + (WIDTH));                                                                            \
      }                                                                                                                                              \
                                                                                                                                                     \
      for (k = 0; k < depth; k++) {                                                                                                                  \
        const VEC first  = _mm256_loadu_##P(packed + (k * 2U * (WIDTH)));                                                                            \
        const VEC second = _mm256_loadu_##P(packed + (k * 2U * (WIDTH)) + (WIDTH));                                                                  \
                                                                                                                                                     \
        _Pragma("GCC unroll 6") for (row = 0; row < rows; row++) {                                                                                   \
          const VEC scale = _mm256_set1_##P(left[(row * left_stride) + k]);                                                                          \
                                                                                                                                                     \
          low[row]  = MADD(P, scale, first, low[row]);                                                                                               \
          high[row] = MADD(P, scale, second, high[row]);                                                                                             \
        }                                                                                                                                            \
      }                                                                                                                                              \
                                                                                                                                                     \
      _Pragma("GCC unroll 6") for (row = 0; row < rows; row++) {                                                                                     \
        _mm256_storeu_##P(out + (row * out_stride), low[row]);                                                                                       \
        _mm256_storeu_##P(out + (row * out_stride) + (WIDTH), high[row]);                                                                            \
      }                                                                                                                                              \
    }

/*
The right-hand matrix is copied a few panels at a time, each two vectors wide, so that its rows are
contiguous whatever its stride. All rows of the result take from one copy before the next is made. A
panel or tile that runs past the last column goes through a zero-padded copy.
*/
#  define B_KERNEL_PRODUCT(NAME, TILE, TARGET, REAL, WIDTH, CLEAR)                                                                                   \
    static TARGET void NAME(const REAL *left, size_t left_stride, const REAL *right, size_t right_stride, REAL *out, size_t out_stride,              \
                            size_t row_begin, size_t row_end, size_t inner, size_t columns) {                                                        \
      const size_t panel = (size_t)2 * (WIDTH);                                                                                                      \
      const size_t strip = B_KERNEL_PANELS * panel;                                                                                                  \
      REAL         packed[(size_t)B_KERNEL_PANELS * B_KERNEL_DEPTH * 2U * (WIDTH)];                                                                  \
      REAL         edge[(size_t)B_KERNEL_ROWS * 2U * (WIDTH)];                                                                                       \
      size_t       first;                                                                                                                            \
      size_t       column;                                                                                                                           \
      size_t       start;                                                                                                                            \
      size_t       row;                                                                                                                              \
      size_t       k;                                                                                                                                \
      size_t       i;                                                                                                                                \
                                                                                                                                                     \
      if (CLEAR) {                                                                                                                                   \
        for (row = row_begin; row < row_end; row++) {                                                                                                \
          nexus_memory_bytes_clear(out + (row * out_stride), columns * sizeof(REAL));                                                                \
        }                                                                                                                                            \
      }                                                                                                                                              \
                                                                                                                                                     \
      for (first = 0; first < columns; first += strip) {                                                                                             \
        const size_t span = columns - first < strip ? columns - first : strip;                                                                       \
                                                                                                                                                     \
        for (start = 0; start < inner; start += B_KERNEL_DEPTH) {                                                                                    \
          const size_t depth = inner - start < B_KERNEL_DEPTH ? inner - start : B_KERNEL_DEPTH;                                                      \
          uint32       rows;                                                                                                                         \
                                                                                                                                                     \
          for (k = 0; k < depth; k++) {                                                                                                              \
            const REAL *source = right + ((start + k) * right_stride) + first;                                                                       \
                                                                                                                                                     \
            for (column = 0; column < span; column += panel) {                                                                                       \
              const size_t width = span - column < panel ? span - column : panel;                                                                    \
              REAL        *into  = packed + (column * depth) + (k * panel);                                                                          \
                                                                                                                                                     \
              for (i = 0; i < width; i++) {                                                                                                          \
                into[i] = source[column + i];                                                                                                        \
              }                                                                                                                                      \
                                                                                                                                                     \
              for (; i < panel; i++) {                                                                                                               \
                into[i] = 0;                                                                                                                         \
              }                                                                                                                                      \
            }                                                                                                                                        \
          }                                                                                                                                          \
                                                                                                                                                     \
          for (row = row_begin; row < row_end; row += rows) {                                                                                        \
            const REAL *factor = left + (row * left_stride) + start;                                                                                 \
                                                                                                                                                     \
            rows = row_end - row < B_KERNEL_ROWS ? (uint32)(row_end - row) : B_KERNEL_ROWS;                                                          \
                                                                                                                                                     \
            for (column = 0; column < span; column += panel) {                                                                                       \
              const size_t width       = span - column < panel ? span - column : panel;                                                              \
              const REAL  *stripe      = packed + (column * depth);                                                                                  \
              REAL        *target      = out + (row * out_stride) + first + column;                                                                  \
              REAL        *tile        = target;                                                                                                     \
              size_t       tile_stride = out_stride;                                                                                                 \
                                                                                                                                                     \
              if (width < panel) {                                                                                                                   \
                tile        = edge;                                                                                                                  \
                tile_stride = panel;                                                                                                                 \
                                                                                                                                                     \
                for (i = 0; i < (size_t)rows * panel; i++) {                                                                                         \
                  edge[i] = i % panel < width ? target[((i / panel) * out_stride) + (i % panel)] : 0;                                                \
                }                                                                                                                                    \
              }                                                                                                                                      \
                                                                                                                                                     \
              switch (rows) {                                                                                                                        \
              case 6U:                                                                                                                               \
                TILE(6U, factor, left_stride, stripe, depth, tile, tile_stride);                                                                     \
                break;                                                                                                                               \
              case 5U:                                                                                                                               \
                TILE(5U, factor, left_stride, stripe, depth, tile, tile_stride);                                                                     \
                break;                                                                                                                               \
              case 4U:                                                                                                                               \
                TILE(4U, factor, left_stride, stripe, depth, tile, tile_stride);                                                                     \
                break;                                                                                                                               \
              case 3U:                                                                                                                               \
                TILE(3U, factor, left_stride, stripe, depth, tile, tile_stride);                                                                     \
                break;                                                                                                                               \
              case 2U:                                                                                                                               \
                TILE(2U, factor, left_stride, stripe, depth, tile, tile_stride);                                                                     \
                break;                                                                                                                               \
              default:                                                                                                                               \
                TILE(1U, factor, left_stride, stripe, depth, tile, tile_stride);                                                                     \
                break;                                                                                                                               \
              }                                                                                                                                      \
                                                                                                                                                     \
              if (width < panel) {                                                                                                                   \
                for (i = 0; i < (size_t)rows * width; i++) {                                                                                         \
                  target[((i / width) * out_stride) + (i % width)] = edge[((i / width) * panel) + (i % width)];                                      \
                }                                                                                                                                    \
              }                                                                                                                                      \
            }                                                                                                                                        \
          }                                                                                                                                          \
        }                                                                                                                                            \
      }                                                                                                                                              \
    }

#  define B_KERNEL_AVX2_DEFINE(REAL, VEC, P, S, WIDTH, FMA)                                                                                          \
    static B_KERNEL_AVX2 void b_kernel_avx2_dot_##S(const REAL *left, const REAL *right, size_t count, REAL *out) {                                  \
      B_KERNEL_AVX2_REDUCE(VEC, P, S, WIDTH, B_KERNEL_DOT_STEP, *out += left[i] * right[i])                                                          \
    }                                                                                                                                                \
                                                                                                                                                     \
    static B_KERNEL_FMA void b_kernel_fma_dot_##S(const REAL *left, const REAL *right, size_t count, REAL *out) {                                    \
      B_KERNEL_AVX2_REDUCE(VEC, P, S, WIDTH, B_KERNEL_FUSED_STEP, *out = FMA(left[i], right[i], *out))                                               \
    }                                                                                                                                                \
                                                                                                                                                     \
    static B_KERNEL_AVX2 void b_kernel_avx2_squared_distance_##S(const REAL *left, const REAL *right, size_t count, REAL *out) {                     \
      B_KERNEL_AVX2_REDUCE(VEC, P, S, WIDTH, B_KERNEL_DISTANCE_STEP, *out += (left[i] - right[i]) * (left[i] - right[i]))                            \
    }                                                                                                                                                \
                                                                                                                                                     \
    static B_KERNEL_FMA void b_kernel_fma_squared_distance_##S(const REAL *left, const REAL *right, size_t count, REAL *out) {                       \
      B_KERNEL_AVX2_REDUCE(VEC, P, S, WIDTH, B_KERNEL_FUSED_DISTANCE_STEP, *out = FMA(left[i] - right[i], left[i] - right[i], *out))                 \
    }                                                                                                                                                \
                                                                                                                                                     \
    static B_KERNEL_AVX2 void b_kernel_avx2_sum_##S(const REAL *values, size_t count, REAL *out) {                                                   \
      B_KERNEL_AVX2_REDUCE(VEC, P, S, WIDTH, B_KERNEL_SUM_STEP, *out += values[i])                                                                   \
    }                                                                                                                                                \
                                                                                                                                                     \
    static B_KERNEL_AVX2 void b_kernel_avx2_add_scaled_##S(REAL scale, const REAL *values, REAL *accumulator, size_t count) {                        \
      const VEC factor = _mm256_set1_##P(scale);                                                                                                     \
      size_t    i      = 0;                                                                                                                          \
                                                                                                                                                     \
      for (; i + (WIDTH) <= count; i += (WIDTH)) {                                                                                                   \
        _mm256_storeu_##P(accumulator + i, B_KERNEL_PLAIN_MADD(P, factor, _mm256_loadu_##P(values + i), _mm256_loadu_##P(accumulator + i)));         \
      }                                                                                                                                              \
                                                                                                                                                     \
      for (; i < count; i++) {                                                                                                                       \
        accumulator[i] = accumulator[i] + (scale * values[i]);                                                                                       \
      }                                                                                                                                              \
    }                                                                                                                                                \
                                                                                                                                                     \
    static B_KERNEL_FMA void b_kernel_fma_add_scaled_##S(REAL scale, const REAL *values, REAL *accumulator, size_t count) {                          \
      const VEC factor = _mm256_set1_##P(scale);                                                                                                     \
      size_t    i      = 0;                                                                                                                          \
                                                                                                                                                     \
      for (; i + (WIDTH) <= count; i += (WIDTH)) {                                                                                                   \
        _mm256_storeu_##P(accumulator + i, B_KERNEL_FUSED_MADD(P, factor, _mm256_loadu_##P(values + i), _mm256_loadu_##P(accumulator + i)));         \
      }                                                                                                                                              \
                                                                                                                                                     \
      for (; i < count; i++) {                                                                                                                       \
        accumulator[i] = FMA(scale, values[i], accumulator[i]);                                                                                      \
      }                                                                                                                                              \
    }                                                                                                                                                \
                                                                                                                                                     \
    B_KERNEL_TILE(b_kernel_avx2_tile_##S, B_KERNEL_AVX2, REAL, VEC, P, WIDTH, B_KERNEL_PLAIN_MADD)                                                   \
    B_KERNEL_TILE(b_kernel_fma_tile_##S, B_KERNEL_FMA, REAL, VEC, P, WIDTH, B_KERNEL_FUSED_MADD)                                                     \
    B_KERNEL_PRODUCT(b_kernel_avx2_product_##S, b_kernel_avx2_tile_##S, B_KERNEL_AVX2, REAL, WIDTH, 1)                                               \
    B_KERNEL_PRODUCT(b_kernel_fma_product_##S, b_kernel_fma_tile_##S, B_KERNEL_FMA, REAL, WIDTH, 1)                                                  \
    B_KERNEL_TILE(b_kernel_fma_tile_down_##S, B_KERNEL_FMA, REAL, VEC, P, WIDTH, B_KERNEL_FUSED_NMADD)                                               \
    B_KERNEL_PRODUCT(b_kernel_fma_product_down_##S, b_kernel_fma_tile_down_##S, B_KERNEL_FMA, REAL, WIDTH, 0)

B_KERNEL_AVX2_DEFINE(real32, __m256, ps, f32, 8U, __builtin_fmaf)
B_KERNEL_AVX2_DEFINE(real64, __m256d, pd, f64, 4U, __builtin_fma)

/* Narrow or tiny products are left to the plain loops. */
static boolean b_kernel_is_worth_packing(uint32 row_begin, uint32 row_end, uint32 inner, uint32 columns, uint32 width) {
  return (boolean)(columns >= 2U * width && (real64)(row_end - row_begin) * (real64)inner * (real64)columns >= B_KERNEL_PACKING_MINIMUM);
}

#  define B_KERNEL_PLATFORM_DEFINE(REAL, S, WIDTH)                                                                                                   \
    boolean b_kernel_platform_dot##S(const REAL *left, const REAL *right, size_t count, REAL *out) {                                                 \
      if (!(b_kernel_has_avx2())) {                                                                                                                  \
        return FALSE;                                                                                                                                \
      }                                                                                                                                              \
      b_kernel_avx2_dot_##S(left, right, count, out);                                                                                                \
      return TRUE;                                                                                                                                   \
    }                                                                                                                                                \
    boolean b_kernel_platform_dot_fused##S(const REAL *left, const REAL *right, size_t count, REAL *out) {                                           \
      if (!(b_kernel_has_fma())) {                                                                                                                   \
        return FALSE;                                                                                                                                \
      }                                                                                                                                              \
      b_kernel_fma_dot_##S(left, right, count, out);                                                                                                 \
      return TRUE;                                                                                                                                   \
    }                                                                                                                                                \
    boolean b_kernel_platform_squared_distance##S(const REAL *left, const REAL *right, size_t count, REAL *out) {                                    \
      if (!(b_kernel_has_avx2())) {                                                                                                                  \
        return FALSE;                                                                                                                                \
      }                                                                                                                                              \
      b_kernel_avx2_squared_distance_##S(left, right, count, out);                                                                                   \
      return TRUE;                                                                                                                                   \
    }                                                                                                                                                \
    boolean b_kernel_platform_squared_distance_fused##S(const REAL *left, const REAL *right, size_t count, REAL *out) {                              \
      if (!(b_kernel_has_fma())) {                                                                                                                   \
        return FALSE;                                                                                                                                \
      }                                                                                                                                              \
      b_kernel_fma_squared_distance_##S(left, right, count, out);                                                                                    \
      return TRUE;                                                                                                                                   \
    }                                                                                                                                                \
    boolean b_kernel_platform_sum##S(const REAL *values, size_t count, REAL *out) {                                                                  \
      if (!(b_kernel_has_avx2())) {                                                                                                                  \
        return FALSE;                                                                                                                                \
      }                                                                                                                                              \
      b_kernel_avx2_sum_##S(values, count, out);                                                                                                     \
      return TRUE;                                                                                                                                   \
    }                                                                                                                                                \
    boolean b_kernel_platform_matrix_subtract_fused##S(const REAL *left, size_t left_stride, const REAL *right, size_t right_stride, REAL *out,      \
                                                       size_t out_stride, size_t rows, size_t inner, size_t columns) {                               \
      if (!(b_kernel_has_fma())) {                                                                                                                   \
        return FALSE;                                                                                                                                \
      }                                                                                                                                              \
      b_kernel_fma_product_down_##S(left, left_stride, right, right_stride, out, out_stride, 0, rows, inner, columns);                               \
      return TRUE;                                                                                                                                   \
    }                                                                                                                                                \
    boolean b_kernel_platform_add_scaled##S(REAL scale, const REAL *values, REAL *accumulator, size_t count) {                                       \
      if (!(b_kernel_has_avx2())) {                                                                                                                  \
        return FALSE;                                                                                                                                \
      }                                                                                                                                              \
      b_kernel_avx2_add_scaled_##S(scale, values, accumulator, count);                                                                               \
      return TRUE;                                                                                                                                   \
    }                                                                                                                                                \
    boolean b_kernel_platform_add_scaled_fused##S(REAL scale, const REAL *values, REAL *accumulator, size_t count) {                                 \
      if (!(b_kernel_has_fma())) {                                                                                                                   \
        return FALSE;                                                                                                                                \
      }                                                                                                                                              \
      b_kernel_fma_add_scaled_##S(scale, values, accumulator, count);                                                                                \
      return TRUE;                                                                                                                                   \
    }                                                                                                                                                \
    boolean b_kernel_platform_matrix_rows##S(const REAL *left, size_t left_stride, const REAL *right, size_t right_stride, REAL *out,                \
                                             size_t out_stride, uint32 row_begin, uint32 row_end, uint32 inner, uint32 columns) {                    \
      if (!(b_kernel_is_worth_packing(row_begin, row_end, inner, columns, (WIDTH)) && b_kernel_has_avx2())) {                                        \
        return FALSE;                                                                                                                                \
      }                                                                                                                                              \
      b_kernel_avx2_product_##S(left, left_stride, right, right_stride, out, out_stride, row_begin, row_end, inner, columns);                        \
      return TRUE;                                                                                                                                   \
    }                                                                                                                                                \
    boolean b_kernel_platform_matrix_rows_fused##S(const REAL *left, size_t left_stride, const REAL *right, size_t right_stride, REAL *out,          \
                                                   size_t out_stride, uint32 row_begin, uint32 row_end, uint32 inner, uint32 columns) {              \
      if (!(b_kernel_is_worth_packing(row_begin, row_end, inner, columns, (WIDTH)) && b_kernel_has_fma())) {                                         \
        return FALSE;                                                                                                                                \
      }                                                                                                                                              \
      b_kernel_fma_product_##S(left, left_stride, right, right_stride, out, out_stride, row_begin, row_end, inner, columns);                         \
      return TRUE;                                                                                                                                   \
    }

#else

/* Without the instructions every entry point declines. */
#  define B_KERNEL_PLATFORM_DEFINE(REAL, S, WIDTH)                                                                                                   \
    boolean b_kernel_platform_dot##S(const REAL *left, const REAL *right, size_t count, REAL *out) {                                                 \
      (void)left;                                                                                                                                    \
      (void)right;                                                                                                                                   \
      (void)count;                                                                                                                                   \
      (void)out;                                                                                                                                     \
      return FALSE;                                                                                                                                  \
    }                                                                                                                                                \
    boolean b_kernel_platform_dot_fused##S(const REAL *left, const REAL *right, size_t count, REAL *out) {                                           \
      (void)left;                                                                                                                                    \
      (void)right;                                                                                                                                   \
      (void)count;                                                                                                                                   \
      (void)out;                                                                                                                                     \
      return FALSE;                                                                                                                                  \
    }                                                                                                                                                \
    boolean b_kernel_platform_squared_distance##S(const REAL *left, const REAL *right, size_t count, REAL *out) {                                    \
      (void)left;                                                                                                                                    \
      (void)right;                                                                                                                                   \
      (void)count;                                                                                                                                   \
      (void)out;                                                                                                                                     \
      return FALSE;                                                                                                                                  \
    }                                                                                                                                                \
    boolean b_kernel_platform_squared_distance_fused##S(const REAL *left, const REAL *right, size_t count, REAL *out) {                              \
      (void)left;                                                                                                                                    \
      (void)right;                                                                                                                                   \
      (void)count;                                                                                                                                   \
      (void)out;                                                                                                                                     \
      return FALSE;                                                                                                                                  \
    }                                                                                                                                                \
    boolean b_kernel_platform_sum##S(const REAL *values, size_t count, REAL *out) {                                                                  \
      (void)values;                                                                                                                                  \
      (void)count;                                                                                                                                   \
      (void)out;                                                                                                                                     \
      return FALSE;                                                                                                                                  \
    }                                                                                                                                                \
    boolean b_kernel_platform_matrix_subtract_fused##S(const REAL *left, size_t left_stride, const REAL *right, size_t right_stride, REAL *out,      \
                                                       size_t out_stride, size_t rows, size_t inner, size_t columns) {                               \
      (void)left;                                                                                                                                    \
      (void)left_stride;                                                                                                                             \
      (void)right;                                                                                                                                   \
      (void)right_stride;                                                                                                                            \
      (void)out;                                                                                                                                     \
      (void)out_stride;                                                                                                                              \
      (void)rows;                                                                                                                                    \
      (void)inner;                                                                                                                                   \
      (void)columns;                                                                                                                                 \
      return FALSE;                                                                                                                                  \
    }                                                                                                                                                \
    boolean b_kernel_platform_add_scaled##S(REAL scale, const REAL *values, REAL *accumulator, size_t count) {                                       \
      (void)scale;                                                                                                                                   \
      (void)values;                                                                                                                                  \
      (void)accumulator;                                                                                                                             \
      (void)count;                                                                                                                                   \
      return FALSE;                                                                                                                                  \
    }                                                                                                                                                \
    boolean b_kernel_platform_add_scaled_fused##S(REAL scale, const REAL *values, REAL *accumulator, size_t count) {                                 \
      (void)scale;                                                                                                                                   \
      (void)values;                                                                                                                                  \
      (void)accumulator;                                                                                                                             \
      (void)count;                                                                                                                                   \
      return FALSE;                                                                                                                                  \
    }                                                                                                                                                \
    boolean b_kernel_platform_matrix_rows##S(const REAL *left, size_t left_stride, const REAL *right, size_t right_stride, REAL *out,                \
                                             size_t out_stride, uint32 row_begin, uint32 row_end, uint32 inner, uint32 columns) {                    \
      (void)left;                                                                                                                                    \
      (void)left_stride;                                                                                                                             \
      (void)right;                                                                                                                                   \
      (void)right_stride;                                                                                                                            \
      (void)out;                                                                                                                                     \
      (void)out_stride;                                                                                                                              \
      (void)row_begin;                                                                                                                               \
      (void)row_end;                                                                                                                                 \
      (void)inner;                                                                                                                                   \
      (void)columns;                                                                                                                                 \
      return FALSE;                                                                                                                                  \
    }                                                                                                                                                \
    boolean b_kernel_platform_matrix_rows_fused##S(const REAL *left, size_t left_stride, const REAL *right, size_t right_stride, REAL *out,          \
                                                   size_t out_stride, uint32 row_begin, uint32 row_end, uint32 inner, uint32 columns) {              \
      (void)left;                                                                                                                                    \
      (void)left_stride;                                                                                                                             \
      (void)right;                                                                                                                                   \
      (void)right_stride;                                                                                                                            \
      (void)out;                                                                                                                                     \
      (void)out_stride;                                                                                                                              \
      (void)row_begin;                                                                                                                               \
      (void)row_end;                                                                                                                                 \
      (void)inner;                                                                                                                                   \
      (void)columns;                                                                                                                                 \
      return FALSE;                                                                                                                                  \
    }

#endif

B_KERNEL_PLATFORM_DEFINE(real32, f32, 8U)
B_KERNEL_PLATFORM_DEFINE(real64, f64, 4U)

#if B_KERNEL_X86

/*
first' = cosine first - sine second and second' = sine first + cosine second, fused as the portable code is.
With 'squares' the sums of squares of the two results are gathered on the way.
*/
#  define B_KERNEL_ROTATE_STEP(P, VEC, at, one_total, two_total)                                                                                     \
    do {                                                                                                                                             \
      VEC left  = _mm256_loadu_##P(first + (at));                                                                                                    \
      VEC right = _mm256_loadu_##P(second + (at));                                                                                                   \
      VEC one   = _mm256_fnmadd_##P(sines, right, _mm256_mul_##P(cosines, left));                                                                    \
      VEC two   = _mm256_fmadd_##P(sines, left, _mm256_mul_##P(cosines, right));                                                                     \
                                                                                                                                                     \
      _mm256_storeu_##P(first + (at), one);                                                                                                          \
      _mm256_storeu_##P(second + (at), two);                                                                                                         \
      if (measure) {                                                                                                                                 \
        one_total = _mm256_fmadd_##P(one, one, one_total);                                                                                           \
        two_total = _mm256_fmadd_##P(two, two, two_total);                                                                                           \
      }                                                                                                                                              \
    } while (0)

#  define B_KERNEL_ROTATE_DEFINE(REAL, VEC, P, S, WIDTH, FMA)                                                                                        \
    static B_KERNEL_FMA __attribute__((always_inline)) __inline__ void b_kernel_rotate_##S(REAL *first, REAL *second, size_t count, REAL cosine,     \
                                                                                           REAL sine, const int measure, REAL *squares) {            \
      VEC    cosines  = _mm256_set1_##P(cosine);                                                                                                     \
      VEC    sines    = _mm256_set1_##P(sine);                                                                                                       \
      VEC    one_near = _mm256_setzero_##P();                                                                                                        \
      VEC    one_far  = _mm256_setzero_##P();                                                                                                        \
      VEC    two_near = _mm256_setzero_##P();                                                                                                        \
      VEC    two_far  = _mm256_setzero_##P();                                                                                                        \
      REAL   one_rest = 0;                                                                                                                           \
      REAL   two_rest = 0;                                                                                                                           \
      size_t i        = 0;                                                                                                                           \
      size_t lane;                                                                                                                                   \
                                                                                                                                                     \
      for (; i + ((size_t)2 * (WIDTH)) <= count; i += (size_t)2 * (WIDTH)) {                                                                         \
        B_KERNEL_ROTATE_STEP(P, VEC, i, one_near, two_near);                                                                                         \
        B_KERNEL_ROTATE_STEP(P, VEC, i + (WIDTH), one_far, two_far);                                                                                 \
      }                                                                                                                                              \
      if (i + (WIDTH) <= count) {                                                                                                                    \
        B_KERNEL_ROTATE_STEP(P, VEC, i, one_near, two_near);                                                                                         \
        i += (WIDTH);                                                                                                                                \
      }                                                                                                                                              \
                                                                                                                                                     \
      for (; i < count; i++) {                                                                                                                       \
        REAL left  = first[i];                                                                                                                       \
        REAL right = second[i];                                                                                                                      \
                                                                                                                                                     \
        first[i]  = FMA(-sine, right, cosine * left);                                                                                                \
        second[i] = FMA(sine, left, cosine * right);                                                                                                 \
        if (measure) {                                                                                                                               \
          one_rest = FMA(first[i], first[i], one_rest);                                                                                              \
          two_rest = FMA(second[i], second[i], two_rest);                                                                                            \
        }                                                                                                                                            \
      }                                                                                                                                              \
                                                                                                                                                     \
      if (measure) {                                                                                                                                 \
        REAL ones[WIDTH];                                                                                                                            \
        REAL twos[WIDTH];                                                                                                                            \
                                                                                                                                                     \
        _mm256_storeu_##P(ones, _mm256_add_##P(one_near, one_far));                                                                                  \
        _mm256_storeu_##P(twos, _mm256_add_##P(two_near, two_far));                                                                                  \
        for (lane = 0; lane < (WIDTH); lane++) {                                                                                                     \
          one_rest += ones[lane];                                                                                                                    \
          two_rest += twos[lane];                                                                                                                    \
        }                                                                                                                                            \
        squares[0] = one_rest;                                                                                                                       \
        squares[1] = two_rest;                                                                                                                       \
      }                                                                                                                                              \
    }                                                                                                                                                \
                                                                                                                                                     \
    static B_KERNEL_FMA void b_kernel_rotate_measured_##S(REAL *first, REAL *second, size_t count, REAL cosine, REAL sine, REAL *squares) {          \
      b_kernel_rotate_##S(first, second, count, cosine, sine, 1, squares);                                                                           \
    }                                                                                                                                                \
                                                                                                                                                     \
    static B_KERNEL_FMA void b_kernel_rotate_plain_##S(REAL *first, REAL *second, size_t count, REAL cosine, REAL sine) {                            \
      b_kernel_rotate_##S(first, second, count, cosine, sine, 0, NULL);                                                                              \
    }                                                                                                                                                \
                                                                                                                                                     \
    boolean b_kernel_platform_rotate##S(REAL *first, REAL *second, size_t count, REAL cosine, REAL sine, REAL *squares) {                            \
      if (!b_kernel_has_fma()) {                                                                                                                     \
        return FALSE;                                                                                                                                \
      }                                                                                                                                              \
      if (squares != NULL) {                                                                                                                         \
        b_kernel_rotate_measured_##S(first, second, count, cosine, sine, squares);                                                                   \
      } else {                                                                                                                                       \
        b_kernel_rotate_plain_##S(first, second, count, cosine, sine);                                                                               \
      }                                                                                                                                              \
      return TRUE;                                                                                                                                   \
    }

B_KERNEL_ROTATE_DEFINE(real32, __m256, ps, f32, 8U, __builtin_fmaf)
B_KERNEL_ROTATE_DEFINE(real64, __m256d, pd, f64, 4U, __builtin_fma)

#else

#  define B_KERNEL_ROTATE_STUB(REAL, S)                                                                                                              \
    boolean b_kernel_platform_rotate##S(REAL *first, REAL *second, size_t count, REAL cosine, REAL sine, REAL *squares) {                            \
      (void)first;                                                                                                                                   \
      (void)second;                                                                                                                                  \
      (void)count;                                                                                                                                   \
      (void)cosine;                                                                                                                                  \
      (void)sine;                                                                                                                                    \
      (void)squares;                                                                                                                                 \
      return FALSE;                                                                                                                                  \
    }

B_KERNEL_ROTATE_STUB(real32, f32)
B_KERNEL_ROTATE_STUB(real64, f64)

#endif

#if B_KERNEL_X86

#  define B_KERNEL_SQUARES_DEFINE(REAL, VEC, P, S, WIDTH, FMA)                                                                                       \
    static B_KERNEL_FMA void b_kernel_add_squares_##S(const REAL *values, REAL *accumulator, size_t count) {                                         \
      size_t i = 0;                                                                                                                                  \
                                                                                                                                                     \
      for (; i + (WIDTH) <= count; i += (WIDTH)) {                                                                                                   \
        VEC value = _mm256_loadu_##P(values + i);                                                                                                    \
                                                                                                                                                     \
        _mm256_storeu_##P(accumulator + i, _mm256_fmadd_##P(value, value, _mm256_loadu_##P(accumulator + i)));                                       \
      }                                                                                                                                              \
      for (; i < count; i++) {                                                                                                                       \
        accumulator[i] = FMA(values[i], values[i], accumulator[i]);                                                                                  \
      }                                                                                                                                              \
    }                                                                                                                                                \
                                                                                                                                                     \
    boolean b_kernel_platform_add_squares##S(const REAL *values, REAL *accumulator, size_t count) {                                                  \
      if (!b_kernel_has_fma()) {                                                                                                                     \
        return FALSE;                                                                                                                                \
      }                                                                                                                                              \
      b_kernel_add_squares_##S(values, accumulator, count);                                                                                          \
      return TRUE;                                                                                                                                   \
    }

B_KERNEL_SQUARES_DEFINE(real32, __m256, ps, f32, 8U, __builtin_fmaf)
B_KERNEL_SQUARES_DEFINE(real64, __m256d, pd, f64, 4U, __builtin_fma)

#else

#  define B_KERNEL_SQUARES_STUB(REAL, S)                                                                                                             \
    boolean b_kernel_platform_add_squares##S(const REAL *values, REAL *accumulator, size_t count) {                                                  \
      (void)values;                                                                                                                                  \
      (void)accumulator;                                                                                                                             \
      (void)count;                                                                                                                                   \
      return FALSE;                                                                                                                                  \
    }

B_KERNEL_SQUARES_STUB(real32, f32)
B_KERNEL_SQUARES_STUB(real64, f64)

#endif

#if B_KERNEL_X86

/*
Eight registers of running values cover 32 columns in the first pass and, with
four of scales, 16 in the second, so no row waits for the one before it.
*/
#  define B_KERNEL_COLUMNS_DEFINE(REAL, VEC, P, S, WIDTH, FMA)                                                                                       \
    static B_KERNEL_FMA void b_kernel_column_dots_##S(const REAL *vector, size_t vector_stride, const REAL *block, size_t block_stride, size_t rows, \
                                                      size_t width, REAL *sums) {                                                                    \
      size_t column = 0;                                                                                                                             \
      size_t row;                                                                                                                                    \
                                                                                                                                                     \
      for (; column + ((size_t)8 * (WIDTH)) <= width; column += (size_t)8 * (WIDTH)) {                                                               \
        VEC total[8];                                                                                                                                \
        int part;                                                                                                                                    \
                                                                                                                                                     \
        for (part = 0; part < 8; part++) {                                                                                                           \
          total[part] = _mm256_loadu_##P(sums + column + ((size_t)part * (WIDTH)));                                                                  \
        }                                                                                                                                            \
        for (row = 0; row < rows; row++) {                                                                                                           \
          const VEC   scale = _mm256_set1_##P(vector[row * vector_stride]);                                                                          \
          const REAL *line  = block + (row * block_stride) + column;                                                                                 \
                                                                                                                                                     \
          for (part = 0; part < 8; part++) {                                                                                                         \
            total[part] = _mm256_fmadd_##P(scale, _mm256_loadu_##P(line + ((size_t)part * (WIDTH))), total[part]);                                   \
          }                                                                                                                                          \
        }                                                                                                                                            \
        for (part = 0; part < 8; part++) {                                                                                                           \
          _mm256_storeu_##P(sums + column + ((size_t)part * (WIDTH)), total[part]);                                                                  \
        }                                                                                                                                            \
      }                                                                                                                                              \
      for (; column + (WIDTH) <= width; column += (WIDTH)) {                                                                                         \
        VEC total = _mm256_loadu_##P(sums + column);                                                                                                 \
                                                                                                                                                     \
        for (row = 0; row < rows; row++) {                                                                                                           \
          total = _mm256_fmadd_##P(_mm256_set1_##P(vector[row * vector_stride]), _mm256_loadu_##P(block + (row * block_stride) + column), total);    \
        }                                                                                                                                            \
        _mm256_storeu_##P(sums + column, total);                                                                                                     \
      }                                                                                                                                              \
      for (; column < width; column++) {                                                                                                             \
        for (row = 0; row < rows; row++) {                                                                                                           \
          sums[column] = FMA(vector[row * vector_stride], block[(row * block_stride) + column], sums[column]);                                       \
        }                                                                                                                                            \
      }                                                                                                                                              \
    }                                                                                                                                                \
                                                                                                                                                     \
    static B_KERNEL_FMA void b_kernel_column_update_##S(const REAL *vector, size_t vector_stride, const REAL *scales, REAL *block,                   \
                                                        size_t block_stride, size_t rows, size_t width, REAL *squares) {                             \
      size_t column = 0;                                                                                                                             \
      size_t row;                                                                                                                                    \
                                                                                                                                                     \
      for (; column + ((size_t)4 * (WIDTH)) <= width; column += (size_t)4 * (WIDTH)) {                                                               \
        VEC factor[4];                                                                                                                               \
        VEC total[4];                                                                                                                                \
        int part;                                                                                                                                    \
                                                                                                                                                     \
        for (part = 0; part < 4; part++) {                                                                                                           \
          factor[part] = _mm256_loadu_##P(scales + column + ((size_t)part * (WIDTH)));                                                               \
          total[part]  = _mm256_loadu_##P(squares + column + ((size_t)part * (WIDTH)));                                                              \
        }                                                                                                                                            \
        for (row = 0; row < rows; row++) {                                                                                                           \
          const VEC scale = _mm256_set1_##P(vector[row * vector_stride]);                                                                            \
          REAL     *line  = block + (row * block_stride) + column;                                                                                   \
                                                                                                                                                     \
          for (part = 0; part < 4; part++) {                                                                                                         \
            const VEC value = _mm256_fmadd_##P(scale, factor[part], _mm256_loadu_##P(line + ((size_t)part * (WIDTH))));                              \
                                                                                                                                                     \
            _mm256_storeu_##P(line + ((size_t)part * (WIDTH)), value);                                                                               \
            total[part] = _mm256_fmadd_##P(value, value, total[part]);                                                                               \
          }                                                                                                                                          \
        }                                                                                                                                            \
        for (part = 0; part < 4; part++) {                                                                                                           \
          _mm256_storeu_##P(squares + column + ((size_t)part * (WIDTH)), total[part]);                                                               \
        }                                                                                                                                            \
      }                                                                                                                                              \
      for (; column < width; column++) {                                                                                                             \
        for (row = 0; row < rows; row++) {                                                                                                           \
          REAL *value = block + (row * block_stride) + column;                                                                                       \
                                                                                                                                                     \
          *value          = FMA(vector[row * vector_stride], scales[column], *value);                                                                \
          squares[column] = FMA(*value, *value, squares[column]);                                                                                    \
        }                                                                                                                                            \
      }                                                                                                                                              \
    }                                                                                                                                                \
                                                                                                                                                     \
    boolean b_kernel_platform_column_dots##S(const REAL *vector, size_t vector_stride, const REAL *block, size_t block_stride, size_t rows,          \
                                             size_t width, REAL *sums) {                                                                             \
      if (!b_kernel_has_fma()) {                                                                                                                     \
        return FALSE;                                                                                                                                \
      }                                                                                                                                              \
      b_kernel_column_dots_##S(vector, vector_stride, block, block_stride, rows, width, sums);                                                       \
      return TRUE;                                                                                                                                   \
    }                                                                                                                                                \
                                                                                                                                                     \
    boolean b_kernel_platform_column_update##S(const REAL *vector, size_t vector_stride, const REAL *scales, REAL *block, size_t block_stride,       \
                                               size_t rows, size_t width, REAL *squares) {                                                           \
      if (!b_kernel_has_fma()) {                                                                                                                     \
        return FALSE;                                                                                                                                \
      }                                                                                                                                              \
      b_kernel_column_update_##S(vector, vector_stride, scales, block, block_stride, rows, width, squares);                                          \
      return TRUE;                                                                                                                                   \
    }

B_KERNEL_COLUMNS_DEFINE(real32, __m256, ps, f32, 8U, __builtin_fmaf)
B_KERNEL_COLUMNS_DEFINE(real64, __m256d, pd, f64, 4U, __builtin_fma)

#else

#  define B_KERNEL_COLUMNS_STUB(REAL, S)                                                                                                             \
    boolean b_kernel_platform_column_dots##S(const REAL *vector, size_t vector_stride, const REAL *block, size_t block_stride, size_t rows,          \
                                             size_t width, REAL *sums) {                                                                             \
      (void)vector;                                                                                                                                  \
      (void)vector_stride;                                                                                                                           \
      (void)block;                                                                                                                                   \
      (void)block_stride;                                                                                                                            \
      (void)rows;                                                                                                                                    \
      (void)width;                                                                                                                                   \
      (void)sums;                                                                                                                                    \
      return FALSE;                                                                                                                                  \
    }                                                                                                                                                \
                                                                                                                                                     \
    boolean b_kernel_platform_column_update##S(const REAL *vector, size_t vector_stride, const REAL *scales, REAL *block, size_t block_stride,       \
                                               size_t rows, size_t width, REAL *squares) {                                                           \
      (void)vector;                                                                                                                                  \
      (void)vector_stride;                                                                                                                           \
      (void)scales;                                                                                                                                  \
      (void)block;                                                                                                                                   \
      (void)block_stride;                                                                                                                            \
      (void)rows;                                                                                                                                    \
      (void)width;                                                                                                                                   \
      (void)squares;                                                                                                                                 \
      return FALSE;                                                                                                                                  \
    }

B_KERNEL_COLUMNS_STUB(real32, f32)
B_KERNEL_COLUMNS_STUB(real64, f64)

#endif

/* NOLINTEND(bugprone-macro-parentheses, readability-non-const-parameter) */
