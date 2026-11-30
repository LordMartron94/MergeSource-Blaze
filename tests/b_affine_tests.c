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

int main(void) {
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
  transform = blaze_affine2f32_rotation_make(1.57079632679F);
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

  inverse = blaze_affine2f32_identity_make();
  B_AFFINE_REQUIRE(!blaze_affine2f32_invert(blaze_affine2f32_make(1.0F, 2.0F, 2.0F, 4.0F, 1.0F, 1.0F), &inverse));
  B_AFFINE_REQUIRE(!blaze_affine2f32_invert(blaze_affine2f32_scale_make(0.0F, 1.0F), &inverse));
  B_AFFINE_REQUIRE(!blaze_affine2f32_invert(blaze_affine2f32_scale_make(1e-30F, 1e-30F), &inverse));
  B_AFFINE_REQUIRE(!blaze_affine2f32_invert(blaze_affine2f32_scale_make(1e30F, 1e30F), &inverse));
  B_AFFINE_REQUIRE(inverse.xx == 1.0F && inverse.tx == 0.0F);

  return 0;
}
