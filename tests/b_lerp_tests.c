#include <nexus.h>

#include "../blaze.h"

static void b_lerp_test_f32(void) {
  static const real32 cases[][4] = {{2, 10, 0, 2},
                                    {2, 10, 1, 10},
                                    {2, 10, (real32)0.25, 4},
                                    {10, 2, (real32)0.25, 8},
                                    {-10, -2, (real32)0.25, -8},
                                    {-2, 2, (real32)0.5, 0},
                                    {2, 10, -(real32)0.5, -2},
                                    {2, 10, (real32)1.5, 14},
                                    {10, 2, (real32)1.5, -2},
                                    {-2, 2, -(real32)0.5, -4},
                                    {-2, 2, (real32)1.5, 4},
                                    {-REAL32_MAX_VAL, REAL32_MAX_VAL, (real32)0.5, 0},
                                    {REAL32_MAX_VAL, -REAL32_MAX_VAL, (real32)0.5, 0},
                                    {REAL32_MAX_VAL, REAL32_MAX_VAL, REAL32_MAX_VAL, REAL32_MAX_VAL}};
  real32              result;
  real32              previous;
  real32              weight;
  real32              left;
  real32              right;
  real32              tiny;
  uint_large          index;

  for (index = 0; index < NEXUS_SIZEOF(cases) / NEXUS_SIZEOF(cases[0]); index++) {
    result = blaze_numerics_lerpf32(cases[index][0], cases[index][1], cases[index][2]);
    NEXUS_PROGRAM_ASSERT_ALWAYS(result == cases[index][3], "f32 lerp example failed");
  }

  tiny = (real32)(REAL32_MIN_VAL * REAL32_EPSILON);
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_lerpf32(0, tiny, 1) == tiny, "f32 lerp lost subnormal endpoint");
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_lerpf32(tiny, 3 * tiny, (real32)0.5) == 2 * tiny, "f32 lerp lost subnormal midpoint");
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_lerpf32(REAL32_MAX_VAL, tiny, 1) == tiny, "f32 lerp did not reproduce right endpoint");
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_lerpf32(0, (real32)-0.0, 1) == 0 &&
                                  blaze_numerics_copysignf32((real32)1, blaze_numerics_lerpf32(0, (real32)-0.0, 1)) == -1,
                              "f32 lerp lost right zero sign");
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_copysignf32((real32)1, blaze_numerics_lerpf32((real32)-0.0, 0, 0)) == -1,
                              "f32 lerp lost left zero sign");

  /* An ascending and descending extreme interval must stay bounded and monotonic. */
  previous = -REAL32_MAX_VAL;
  for (index = 0; index <= 256U; index++) {
    weight = (real32)index / (real32)256;
    result = blaze_numerics_lerpf32(-REAL32_MAX_VAL, REAL32_MAX_VAL, weight);
    NEXUS_PROGRAM_ASSERT_ALWAYS(result >= previous && result >= -REAL32_MAX_VAL && result <= REAL32_MAX_VAL, "f32 lerp escaped extreme interval");
    previous = result;
  }

  previous = REAL32_MAX_VAL;
  for (index = 0; index <= 256U; index++) {
    weight = (real32)index / (real32)256;
    result = blaze_numerics_lerpf32(REAL32_MAX_VAL, -REAL32_MAX_VAL, weight);
    NEXUS_PROGRAM_ASSERT_ALWAYS(result <= previous && result >= -REAL32_MAX_VAL && result <= REAL32_MAX_VAL, "f32 descending lerp reversed");
    previous = result;
  }

  /* Closely spaced endpoints catch local reversals around weight one. */
  left     = (real32)1;
  right    = left + (real32)REAL32_EPSILON;
  previous = left;
  for (index = 0; index <= 256U; index++) {
    weight = (real32)index / (real32)128;
    result = blaze_numerics_lerpf32(left, right, weight);
    NEXUS_PROGRAM_ASSERT_ALWAYS(result >= previous, "f32 adjacent lerp reversed");
    previous = result;
  }

  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_lerpf32(0, REAL32_MAX_VAL, 2) > REAL32_MAX_VAL, "f32 extrapolation was clamped");
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_lerpf32(0, -REAL32_MAX_VAL, 2) < -REAL32_MAX_VAL, "f32 negative extrapolation was clamped");
}

static void b_lerp_test_f64(void) {
  static const real64 cases[][4] = {{2, 10, 0, 2},
                                    {2, 10, 1, 10},
                                    {2, 10, 0.25, 4},
                                    {10, 2, 0.25, 8},
                                    {-10, -2, 0.25, -8},
                                    {-2, 2, 0.5, 0},
                                    {2, 10, -0.5, -2},
                                    {2, 10, 1.5, 14},
                                    {10, 2, 1.5, -2},
                                    {-2, 2, -0.5, -4},
                                    {-2, 2, 1.5, 4},
                                    {-REAL64_MAX_VAL, REAL64_MAX_VAL, 0.5, 0},
                                    {REAL64_MAX_VAL, -REAL64_MAX_VAL, 0.5, 0},
                                    {REAL64_MAX_VAL, REAL64_MAX_VAL, REAL64_MAX_VAL, REAL64_MAX_VAL}};
  real64              result;
  real64              previous;
  real64              weight;
  real64              left;
  real64              right;
  real64              tiny;
  uint_large          index;

  for (index = 0; index < NEXUS_SIZEOF(cases) / NEXUS_SIZEOF(cases[0]); index++) {
    result = blaze_numerics_lerpf64(cases[index][0], cases[index][1], cases[index][2]);
    NEXUS_PROGRAM_ASSERT_ALWAYS(result == cases[index][3], "f64 lerp example failed");
  }

  tiny = (real64)(REAL64_MIN_VAL * REAL64_EPSILON);
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_lerpf64(0, tiny, 1) == tiny, "f64 lerp lost subnormal endpoint");
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_lerpf64(tiny, 3 * tiny, (real64)0.5) == 2 * tiny, "f64 lerp lost subnormal midpoint");
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_lerpf64(REAL64_MAX_VAL, tiny, 1) == tiny, "f64 lerp did not reproduce right endpoint");
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_lerpf64(0, (real64)-0.0, 1) == 0 &&
                                  blaze_numerics_copysignf64((real64)1, blaze_numerics_lerpf64(0, (real64)-0.0, 1)) == -1,
                              "f64 lerp lost right zero sign");
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_copysignf64((real64)1, blaze_numerics_lerpf64((real64)-0.0, 0, 0)) == -1,
                              "f64 lerp lost left zero sign");

  /* An ascending and descending extreme interval must stay bounded and monotonic. */
  previous = -REAL64_MAX_VAL;
  for (index = 0; index <= 256U; index++) {
    weight = (real64)index / (real64)256;
    result = blaze_numerics_lerpf64(-REAL64_MAX_VAL, REAL64_MAX_VAL, weight);
    NEXUS_PROGRAM_ASSERT_ALWAYS(result >= previous && result >= -REAL64_MAX_VAL && result <= REAL64_MAX_VAL, "f64 lerp escaped extreme interval");
    previous = result;
  }

  previous = REAL64_MAX_VAL;
  for (index = 0; index <= 256U; index++) {
    weight = (real64)index / (real64)256;
    result = blaze_numerics_lerpf64(REAL64_MAX_VAL, -REAL64_MAX_VAL, weight);
    NEXUS_PROGRAM_ASSERT_ALWAYS(result <= previous && result >= -REAL64_MAX_VAL && result <= REAL64_MAX_VAL, "f64 descending lerp reversed");
    previous = result;
  }

  /* Closely spaced endpoints catch local reversals around weight one. */
  left     = (real64)1;
  right    = left + (real64)REAL64_EPSILON;
  previous = left;
  for (index = 0; index <= 256U; index++) {
    weight = (real64)index / (real64)128;
    result = blaze_numerics_lerpf64(left, right, weight);
    NEXUS_PROGRAM_ASSERT_ALWAYS(result >= previous, "f64 adjacent lerp reversed");
    previous = result;
  }

  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_lerpf64(0, REAL64_MAX_VAL, 2) > REAL64_MAX_VAL, "f64 extrapolation was clamped");
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_lerpf64(0, -REAL64_MAX_VAL, 2) < -REAL64_MAX_VAL, "f64 negative extrapolation was clamped");
}

static void b_lerp_test_configured(void) {
  static const f_real cases[][4] = {{2, 10, 0, 2},
                                    {2, 10, 1, 10},
                                    {2, 10, (f_real)0.25, 4},
                                    {10, 2, (f_real)0.25, 8},
                                    {-10, -2, (f_real)0.25, -8},
                                    {-2, 2, (f_real)0.5, 0},
                                    {2, 10, -(f_real)0.5, -2},
                                    {2, 10, (f_real)1.5, 14},
                                    {10, 2, (f_real)1.5, -2},
                                    {-2, 2, -(f_real)0.5, -4},
                                    {-2, 2, (f_real)1.5, 4},
                                    {-F_REAL_MAX, F_REAL_MAX, (f_real)0.5, 0},
                                    {F_REAL_MAX, -F_REAL_MAX, (f_real)0.5, 0},
                                    {F_REAL_MAX, F_REAL_MAX, F_REAL_MAX, F_REAL_MAX}};
  f_real              result;
  f_real              previous;
  f_real              weight;
  f_real              left;
  f_real              right;
  f_real              tiny;
  uint_large          index;

  for (index = 0; index < NEXUS_SIZEOF(cases) / NEXUS_SIZEOF(cases[0]); index++) {
    result = blaze_numerics_lerp(cases[index][0], cases[index][1], cases[index][2]);
    NEXUS_PROGRAM_ASSERT_ALWAYS(result == cases[index][3], "configured lerp example failed");
  }

  tiny = (f_real)(F_REAL_MIN * F_REAL_EPSILON);
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_lerp(0, tiny, 1) == tiny, "configured lerp lost subnormal endpoint");
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_lerp(tiny, 3 * tiny, (f_real)0.5) == 2 * tiny, "configured lerp lost subnormal midpoint");
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_lerp(F_REAL_MAX, tiny, 1) == tiny, "configured lerp did not reproduce right endpoint");
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_lerp(0, (f_real)-0.0, 1) == 0 &&
                                  blaze_numerics_copysign((f_real)1, blaze_numerics_lerp(0, (f_real)-0.0, 1)) == -1,
                              "configured lerp lost right zero sign");
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_copysign((f_real)1, blaze_numerics_lerp((f_real)-0.0, 0, 0)) == -1,
                              "configured lerp lost left zero sign");

  /* An ascending and descending extreme interval must stay bounded and monotonic. */
  previous = -F_REAL_MAX;
  for (index = 0; index <= 256U; index++) {
    weight = (f_real)index / (f_real)256;
    result = blaze_numerics_lerp(-F_REAL_MAX, F_REAL_MAX, weight);
    NEXUS_PROGRAM_ASSERT_ALWAYS(result >= previous && result >= -F_REAL_MAX && result <= F_REAL_MAX, "configured lerp escaped extreme interval");
    previous = result;
  }

  previous = F_REAL_MAX;
  for (index = 0; index <= 256U; index++) {
    weight = (f_real)index / (f_real)256;
    result = blaze_numerics_lerp(F_REAL_MAX, -F_REAL_MAX, weight);
    NEXUS_PROGRAM_ASSERT_ALWAYS(result <= previous && result >= -F_REAL_MAX && result <= F_REAL_MAX, "configured descending lerp reversed");
    previous = result;
  }

  /* Closely spaced endpoints catch local reversals around weight one. */
  left     = (f_real)1;
  right    = left + (f_real)F_REAL_EPSILON;
  previous = left;
  for (index = 0; index <= 256U; index++) {
    weight = (f_real)index / (f_real)128;
    result = blaze_numerics_lerp(left, right, weight);
    NEXUS_PROGRAM_ASSERT_ALWAYS(result >= previous, "configured adjacent lerp reversed");
    previous = result;
  }

  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_lerp(0, F_REAL_MAX, 2) > F_REAL_MAX, "configured extrapolation was clamped");
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_lerp(0, -F_REAL_MAX, 2) < -F_REAL_MAX, "configured negative extrapolation was clamped");
}

static void b_lerp_test_integers(void) {
  uint128 left;
  uint128 right;

  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_lerpi8(2, 5, 0.5) == 3.5, "i8 lerp discarded fraction");
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_lerpi8(5, 2, 0.5) == 3.5, "i8 lerp wrapped descending endpoints");
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_lerpi8(2, 5, -1) == -1, "i8 lerp clamped negative extrapolation");
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_lerpi16(2, 5, 0.5) == 3.5, "i16 lerp discarded fraction");
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_lerpi16(5, 2, 0.5) == 3.5, "i16 lerp wrapped descending endpoints");
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_lerpi16(2, 5, -1) == -1, "i16 lerp clamped negative extrapolation");
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_lerpi32(2, 5, 0.5) == 3.5, "i32 lerp discarded fraction");
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_lerpi32(5, 2, 0.5) == 3.5, "i32 lerp wrapped descending endpoints");
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_lerpi32(2, 5, -1) == -1, "i32 lerp clamped negative extrapolation");
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_lerpi64(2, 5, 0.5) == 3.5, "i64 lerp discarded fraction");
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_lerpi64(5, 2, 0.5) == 3.5, "i64 lerp wrapped descending endpoints");
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_lerpi64(2, 5, -1) == -1, "i64 lerp clamped negative extrapolation");
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_lerpu8(2, 5, 0.5) == 3.5, "u8 lerp discarded fraction");
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_lerpu8(5, 2, 0.5) == 3.5, "u8 lerp wrapped descending endpoints");
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_lerpu8(2, 5, -1) == -1, "u8 lerp clamped negative extrapolation");
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_lerpu16(2, 5, 0.5) == 3.5, "u16 lerp discarded fraction");
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_lerpu16(5, 2, 0.5) == 3.5, "u16 lerp wrapped descending endpoints");
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_lerpu16(2, 5, -1) == -1, "u16 lerp clamped negative extrapolation");
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_lerpu32(2, 5, 0.5) == 3.5, "u32 lerp discarded fraction");
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_lerpu32(5, 2, 0.5) == 3.5, "u32 lerp wrapped descending endpoints");
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_lerpu32(2, 5, -1) == -1, "u32 lerp clamped negative extrapolation");
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_lerpu64(2, 5, 0.5) == 3.5, "u64 lerp discarded fraction");
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_lerpu64(5, 2, 0.5) == 3.5, "u64 lerp wrapped descending endpoints");
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_lerpu64(2, 5, -1) == -1, "u64 lerp clamped negative extrapolation");
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_lerpilarge(2, 5, 0.5) == 3.5, "ilarge lerp discarded fraction");
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_lerpilarge(5, 2, 0.5) == 3.5, "ilarge lerp wrapped descending endpoints");
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_lerpilarge(2, 5, -1) == -1, "ilarge lerp clamped negative extrapolation");
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_lerpularge(2, 5, 0.5) == 3.5, "ularge lerp discarded fraction");
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_lerpularge(5, 2, 0.5) == 3.5, "ularge lerp wrapped descending endpoints");
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_lerpularge(2, 5, -1) == -1, "ularge lerp clamped negative extrapolation");

  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_lerpi32(INT32_MIN_VAL, INT32_MAX_VAL, 0.5) == -0.5, "signed interpolation overflowed");
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_lerpu32(0, UINT32_MAX_VAL, 0.5) == 2147483647.5, "unsigned interpolation lost fraction");
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_lerpi64(INT64_MIN_VAL, INT64_MAX_VAL, 0) == (real64)INT64_MIN_VAL,
                              "i64 left endpoint conversion changed");
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_lerpi64(INT64_MIN_VAL, INT64_MAX_VAL, 1) == (real64)INT64_MAX_VAL,
                              "i64 right endpoint conversion changed");
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_lerpu64(UINT64_MAX_VAL, 0, 0.5) == 9223372036854775808.0, "u64 interpolation overflowed");
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_lerpilarge(INT_LARGE_MIN_VAL, INT_LARGE_MAX_VAL, 0) == (real64)INT_LARGE_MIN_VAL,
                              "native integer left conversion changed");
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_lerpularge(UINT_LARGE_MAX_VAL, 0, 1) == 0, "native unsigned lerp wrapped");

  left  = nexus_uint128_make(2U, 0);
  right = nexus_uint128_make(5U, 0);
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_lerpu128(left, right, 0.5) == 3.5, "u128 lerp discarded fraction");
  left  = nexus_uint128_make(5U, 0);
  right = nexus_uint128_make(2U, 0);
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_lerpu128(left, right, -1) == 8, "u128 lerp lost descending extrapolation");
  left  = nexus_uint128_make(0, 1U);
  right = nexus_uint128_make(0, 2U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_lerpu128(left, right, 0.5) == 27670116110564327424.0, "u128 high word was ignored");
  left  = nexus_uint128_make(UINT64_MAX_VAL, UINT64_MAX_VAL);
  right = nexus_uint128_make(0, 0);
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_lerpu128(left, right, 0) == 340282366920938463463374607431768211456.0, "u128 conversion overflowed");
}

int main(void) {
  b_lerp_test_f32();
  b_lerp_test_f64();
  b_lerp_test_configured();
  b_lerp_test_integers();

  return 0;
}
