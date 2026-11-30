#include <nexus.h>
#include "../blaze.h"

#define B_AFFINE_REQUIRE(condition)                                                                                                                  \
  do {                                                                                                                                               \
    if (!(condition)) {                                                                                                                              \
      (void)nexus_stdio_stderr_write_formatted("Blaze affine test failed at line %d: %s\n", __LINE__, #condition);                                   \
      return 1;                                                                                                                                      \
    }                                                                                                                                                \
  } while (0)

#define B_AFFINE_ROUNDS 2000U

static uint32 b_affine_random_state = 7U;

/* A value in [-4, 4). */
static real32 b_affine_random(void) {
  b_affine_random_state = (b_affine_random_state * 1664525U) + 1013904223U;

  return ((real32)(b_affine_random_state >> 16U) / 8192.0F) - 4.0F;
}

static boolean b_affine_close(BVector2f32 point, real32 x, real32 y, real32 tolerance) {
  return blaze_numerics_fabsf32(point.x - x) <= tolerance && blaze_numerics_fabsf32(point.y - y) <= tolerance;
}

static BAffine2f32 b_affine_random_make(void) {
  real32 xx;
  real32 yx;
  real32 xy;
  real32 yy;

  do {
    xx = b_affine_random();
    yx = b_affine_random();
    xy = b_affine_random();
    yy = b_affine_random();
  } while (blaze_numerics_fabsf32((xx * yy) - (xy * yx)) < 0.5F);

  return blaze_affine2f32_make(xx, yx, xy, yy, b_affine_random() * 8.0F, b_affine_random() * 8.0F);
}

/* Unimodular transforms must invert exactly; their composition must act as one after the other. */
#define B_AFFINE_INTEGER_CHECK(suffix, scalar)                                                                                                       \
  static int b_affine_check_##suffix(void) {                                                                                                         \
    BAffine2##suffix transform;                                                                                                                      \
    BAffine2##suffix inverse;                                                                                                                        \
    BAffine2##suffix first;                                                                                                                          \
    BAffine2##suffix second;                                                                                                                         \
    BVector2##suffix point;                                                                                                                          \
    BVector2##suffix once;                                                                                                                           \
    BVector2##suffix twice;                                                                                                                          \
    int              a;                                                                                                                              \
    int              b;                                                                                                                              \
                                                                                                                                                     \
    point = blaze_vector2##suffix##_make((scalar)4, (scalar) - 2);                                                                                   \
    once  = blaze_affine2##suffix##_point_apply(blaze_affine2##suffix##_identity_make(), point);                                                     \
    B_AFFINE_REQUIRE(once.x == point.x && once.y == point.y);                                                                                        \
    once = blaze_affine2##suffix##_point_apply(blaze_affine2##suffix##_translation_make((scalar)1, (scalar)5), point);                               \
    B_AFFINE_REQUIRE(once.x == (scalar)5 && once.y == (scalar)3);                                                                                    \
    once = blaze_affine2##suffix##_vector_apply(blaze_affine2##suffix##_translation_make((scalar)1, (scalar)5), point);                              \
    B_AFFINE_REQUIRE(once.x == point.x && once.y == point.y);                                                                                        \
    B_AFFINE_REQUIRE(blaze_affine2##suffix##_determinant_get(blaze_affine2##suffix##_scale_make((scalar)2, (scalar) - 3)) == (scalar) - 6);          \
                                                                                                                                                     \
    for (a = -3; a <= 3; a++) {                                                                                                                      \
      for (b = -3; b <= 3; b++) {                                                                                                                    \
        first     = blaze_affine2##suffix##_make((scalar)1, (scalar)0, (scalar)a, (scalar)1, (scalar)5, (scalar) - 7);                               \
        second    = blaze_affine2##suffix##_make((scalar)0, (scalar)1, (scalar)1, (scalar)b, (scalar)2, (scalar)3);                                  \
        transform = blaze_affine2##suffix##_multiply(first, second);                                                                                 \
        once      = blaze_affine2##suffix##_point_apply(transform, point);                                                                           \
        twice     = blaze_affine2##suffix##_point_apply(first, blaze_affine2##suffix##_point_apply(second, point));                                  \
        B_AFFINE_REQUIRE(once.x == twice.x && once.y == twice.y);                                                                                    \
        B_AFFINE_REQUIRE(blaze_affine2##suffix##_invert(transform, &inverse));                                                                       \
        twice = blaze_affine2##suffix##_point_apply(inverse, once);                                                                                  \
        B_AFFINE_REQUIRE(twice.x == point.x && twice.y == point.y);                                                                                  \
      }                                                                                                                                              \
    }                                                                                                                                                \
                                                                                                                                                     \
    B_AFFINE_REQUIRE(!blaze_affine2##suffix##_invert(blaze_affine2##suffix##_scale_make((scalar)2, (scalar)1), &inverse));                           \
    B_AFFINE_REQUIRE(!blaze_affine2##suffix##_invert(blaze_affine2##suffix##_scale_make((scalar)0, (scalar)1), &inverse));                           \
                                                                                                                                                     \
    return 0;                                                                                                                                        \
  }

B_AFFINE_INTEGER_CHECK(i8, int8)
B_AFFINE_INTEGER_CHECK(i16, int16)
B_AFFINE_INTEGER_CHECK(i32, int32)
B_AFFINE_INTEGER_CHECK(i64, int64)

#define B_AFFINE_REAL_CHECK(suffix, scalar)                                                                                                          \
  static int b_affine_check_##suffix(void) {                                                                                                         \
    BAffine2##suffix transform;                                                                                                                      \
    BAffine2##suffix inverse;                                                                                                                        \
    BVector2##suffix point;                                                                                                                          \
                                                                                                                                                     \
    transform = blaze_affine2##suffix##_multiply(blaze_affine2##suffix##_translation_make((scalar)3, (scalar) - 1),                                  \
                                                 blaze_affine2##suffix##_multiply(blaze_affine2##suffix##_rotation_make((scalar)0.5),                \
                                                                                  blaze_affine2##suffix##_scale_make((scalar)2, (scalar)4)));        \
    B_AFFINE_REQUIRE(blaze_affine2##suffix##_invert(transform, &inverse));                                                                           \
    point = blaze_affine2##suffix##_point_apply(inverse,                                                                                             \
                                                blaze_affine2##suffix##_point_apply(transform, blaze_vector2##suffix##_make((scalar)7, (scalar)2))); \
    B_AFFINE_REQUIRE((real64)point.x > 6.9999 && (real64)point.x < 7.0001 && (real64)point.y > 1.9999 && (real64)point.y < 2.0001);                  \
    point = blaze_affine2##suffix##_vector_apply(blaze_affine2##suffix##_identity_make(), blaze_vector2##suffix##_make((scalar)1, (scalar)2));       \
    B_AFFINE_REQUIRE((real64)point.x == 1.0 && (real64)point.y == 2.0);                                                                              \
    B_AFFINE_REQUIRE((real64)blaze_affine2##suffix##_determinant_get(blaze_affine2##suffix##_scale_make((scalar)2, (scalar)3)) == 6.0);              \
    B_AFFINE_REQUIRE(!blaze_affine2##suffix##_invert(blaze_affine2##suffix##_scale_make((scalar)0, (scalar)1), &inverse));                           \
                                                                                                                                                     \
    return 0;                                                                                                                                        \
  }

B_AFFINE_REAL_CHECK(f, f_real)
B_AFFINE_REAL_CHECK(f64, real64)

int main(void) {
  BAffine2i64 integer_inverse;
  BVector2i64 integer_point;
  BAffine2i64 large;
  int64       big;
  BAffine2f32 transform;
  BAffine2f32 inverse;
  BVector2f32 point;
  BVector2f32 expected;
  uint32      round;

  point = blaze_vector2f32_make(3.0F, -2.0F);
  B_AFFINE_REQUIRE(b_affine_close(blaze_affine2f32_point_apply(blaze_affine2f32_identity_make(), point), 3.0F, -2.0F, 0.0F));
  B_AFFINE_REQUIRE(b_affine_close(blaze_affine2f32_point_apply(blaze_affine2f32_translation_make(1.0F, 5.0F), point), 4.0F, 3.0F, 0.0F));
  B_AFFINE_REQUIRE(b_affine_close(blaze_affine2f32_vector_apply(blaze_affine2f32_translation_make(1.0F, 5.0F), point), 3.0F, -2.0F, 0.0F));
  B_AFFINE_REQUIRE(b_affine_close(blaze_affine2f32_point_apply(blaze_affine2f32_scale_make(2.0F, -3.0F), point), 6.0F, 6.0F, 0.0F));

  /* A quarter turn takes the x axis onto the y axis. */
  transform = blaze_affine2f32_rotation_make(BLAZE_NUMERICS_HALF_PI_F32);
  B_AFFINE_REQUIRE(b_affine_close(blaze_affine2f32_point_apply(transform, blaze_vector2f32_make(1.0F, 0.0F)), 0.0F, 1.0F, 1e-6F));
  B_AFFINE_REQUIRE(blaze_numerics_fabsf32(blaze_affine2f32_determinant_get(transform) - 1.0F) < 1e-6F);
  B_AFFINE_REQUIRE(blaze_affine2f32_determinant_get(blaze_affine2f32_scale_make(2.0F, -3.0F)) == -6.0F);

  for (round = 0U; round < B_AFFINE_ROUNDS; round++) {
    BAffine2f32 outer;
    BAffine2f32 inner;

    outer    = b_affine_random_make();
    inner    = b_affine_random_make();
    point    = blaze_vector2f32_make(b_affine_random(), b_affine_random());
    expected = blaze_affine2f32_point_apply(outer, blaze_affine2f32_point_apply(inner, point));
    B_AFFINE_REQUIRE(b_affine_close(blaze_affine2f32_point_apply(blaze_affine2f32_multiply(outer, inner), point), expected.x, expected.y, 1e-3F));

    B_AFFINE_REQUIRE(blaze_affine2f32_invert(outer, &inverse));
    expected = blaze_affine2f32_point_apply(inverse, blaze_affine2f32_point_apply(outer, point));
    B_AFFINE_REQUIRE(b_affine_close(expected, point.x, point.y, 2e-3F));
  }

  if (b_affine_check_i8() != 0 || b_affine_check_i16() != 0 || b_affine_check_i32() != 0 || b_affine_check_i64() != 0 || b_affine_check_f() != 0 ||
      b_affine_check_f64() != 0) {
    return 1;
  }

  /* A unimodular transform whose products exceed 64 bits still inverts... */
  big   = (int64)1 << 40;
  large = blaze_affine2i64_make(big, big + 1, big - 1, big, 9, -4);
  B_AFFINE_REQUIRE(blaze_affine2i64_invert(large, &integer_inverse));
  integer_point = blaze_affine2i64_point_apply(integer_inverse, blaze_affine2i64_point_apply(large, blaze_vector2i64_make(3, 8)));
  B_AFFINE_REQUIRE(integer_point.x == 3 && integer_point.y == 8);

  /* ...and a determinant of 2^64 + 1, which wraps to 1, is refused. */
  big   = (int64)1 << 32;
  large = blaze_affine2i64_make(big, 1, -1, big, 0, 0);
  B_AFFINE_REQUIRE(!blaze_affine2i64_invert(large, &integer_inverse));

  inverse = blaze_affine2f32_identity_make();
  B_AFFINE_REQUIRE(!blaze_affine2f32_invert(blaze_affine2f32_make(1.0F, 2.0F, 2.0F, 4.0F, 1.0F, 1.0F), &inverse));
  B_AFFINE_REQUIRE(!blaze_affine2f32_invert(blaze_affine2f32_scale_make(0.0F, 1.0F), &inverse));
  B_AFFINE_REQUIRE(!blaze_affine2f32_invert(blaze_affine2f32_scale_make(1e-30F, 1e-30F), &inverse));
  B_AFFINE_REQUIRE(!blaze_affine2f32_invert(blaze_affine2f32_scale_make(1e30F, 1e30F), &inverse));
  B_AFFINE_REQUIRE(inverse.xx == 1.0F && inverse.tx == 0.0F);

  return 0;
}
