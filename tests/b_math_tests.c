#include <nexus.h>

#include "../blaze.h"

#define B_MATH_CHECK(condition)                                                                                                                      \
  do {                                                                                                                                               \
    if (!(condition)) {                                                                                                                              \
      (void)nexus_stdio_stderr_write_formatted("Blaze math check failed at line %d: %s\n", __LINE__, #condition);                                    \
      return 1;                                                                                                                                      \
    }                                                                                                                                                \
  } while (0)

static NEXUS_MAYBE_UNUSED int b_math_matrix2f_check(void) {
  BMatrix2f a;
  BMatrix2f b;
  BMatrix2f c;
  BVector2f v;
  BVector2f result;
  uint32    i;
  uint32    j;

  blaze_matrix2f_identity_make(&a);
  blaze_matrix2f_identity_make(&b);
  a.elements[0][1] = 2;
  b.elements[1][0] = 3;
  blaze_matrix2f_multiply(&a, &b, &c);
  B_MATH_CHECK(c.elements[0][0] == 7 && c.elements[0][1] == 2 && c.elements[1][0] == 3);
  blaze_matrix2f_multiply(&a, &b, &a);

  for (i = 0; i < 2; i++) {
    for (j = 0; j < 2; j++) {
      B_MATH_CHECK(a.elements[i][j] == c.elements[i][j]);
    }
  }

  blaze_matrix2f_identity_make(&a);
  B_MATH_CHECK(blaze_matrix2f_trace_get(&a) == 2);
  B_MATH_CHECK(blaze_matrix2f_determinant_get(&a) == 1);
  v = blaze_vector2f_make(1, 2);
  blaze_matrix2f_vector_apply(&a, &v, &result);
  B_MATH_CHECK(result.x == v.x);
  B_MATH_CHECK(result.y == v.y);
  blaze_matrix2f_transpose(&c, &c);
  B_MATH_CHECK(c.elements[0][1] == 3 && c.elements[1][0] == 2);
  a.elements[0][0] = 0;
  a.elements[1][1] = 0;
  a.elements[0][1] = 1;
  a.elements[1][0] = 1;
  B_MATH_CHECK(blaze_matrix2f_invert(&a, &b));
  blaze_matrix2f_multiply(&a, &b, &c);
  B_MATH_CHECK(c.elements[0][0] == 1 && c.elements[1][1] == 1);
  blaze_matrix2f_vector_apply(&a, &v, &result);
  B_MATH_CHECK(blaze_matrix2f_solve(&a, &result, &result));
  B_MATH_CHECK(result.x == v.x);
  B_MATH_CHECK(result.y == v.y);
  blaze_matrix2f_zero_make(&a);
  blaze_matrix2f_identity_make(&b);
  B_MATH_CHECK(!blaze_matrix2f_invert(&a, &b));
  B_MATH_CHECK(b.elements[0][0] == 1);

  return 0;
}

static NEXUS_MAYBE_UNUSED int b_math_matrix2f32_check(void) {
  BMatrix2f32 a;
  BMatrix2f32 b;
  BMatrix2f32 c;
  BVector2f32 v;
  BVector2f32 result;
  uint32      i;
  uint32      j;

  blaze_matrix2f32_identity_make(&a);
  blaze_matrix2f32_identity_make(&b);
  a.elements[0][1] = 2;
  b.elements[1][0] = 3;
  blaze_matrix2f32_multiply(&a, &b, &c);
  B_MATH_CHECK(c.elements[0][0] == 7 && c.elements[0][1] == 2 && c.elements[1][0] == 3);
  blaze_matrix2f32_multiply(&a, &b, &a);

  for (i = 0; i < 2; i++) {
    for (j = 0; j < 2; j++) {
      B_MATH_CHECK(a.elements[i][j] == c.elements[i][j]);
    }
  }

  blaze_matrix2f32_identity_make(&a);
  B_MATH_CHECK(blaze_matrix2f32_trace_get(&a) == 2);
  B_MATH_CHECK(blaze_matrix2f32_determinant_get(&a) == 1);
  v = blaze_vector2f32_make(1, 2);
  blaze_matrix2f32_vector_apply(&a, &v, &result);
  B_MATH_CHECK(result.x == v.x);
  B_MATH_CHECK(result.y == v.y);
  blaze_matrix2f32_transpose(&c, &c);
  B_MATH_CHECK(c.elements[0][1] == 3 && c.elements[1][0] == 2);
  a.elements[0][0] = 0;
  a.elements[1][1] = 0;
  a.elements[0][1] = 1;
  a.elements[1][0] = 1;
  B_MATH_CHECK(blaze_matrix2f32_invert(&a, &b));
  blaze_matrix2f32_multiply(&a, &b, &c);
  B_MATH_CHECK(c.elements[0][0] == 1 && c.elements[1][1] == 1);
  blaze_matrix2f32_vector_apply(&a, &v, &result);
  B_MATH_CHECK(blaze_matrix2f32_solve(&a, &result, &result));
  B_MATH_CHECK(result.x == v.x);
  B_MATH_CHECK(result.y == v.y);
  blaze_matrix2f32_zero_make(&a);
  blaze_matrix2f32_identity_make(&b);
  B_MATH_CHECK(!blaze_matrix2f32_invert(&a, &b));
  B_MATH_CHECK(b.elements[0][0] == 1);

  return 0;
}

static NEXUS_MAYBE_UNUSED int b_math_matrix2f64_check(void) {
  BMatrix2f64 a;
  BMatrix2f64 b;
  BMatrix2f64 c;
  BVector2f64 v;
  BVector2f64 result;
  uint32      i;
  uint32      j;

  blaze_matrix2f64_identity_make(&a);
  blaze_matrix2f64_identity_make(&b);
  a.elements[0][1] = 2;
  b.elements[1][0] = 3;
  blaze_matrix2f64_multiply(&a, &b, &c);
  B_MATH_CHECK(c.elements[0][0] == 7 && c.elements[0][1] == 2 && c.elements[1][0] == 3);
  blaze_matrix2f64_multiply(&a, &b, &a);

  for (i = 0; i < 2; i++) {
    for (j = 0; j < 2; j++) {
      B_MATH_CHECK(a.elements[i][j] == c.elements[i][j]);
    }
  }

  blaze_matrix2f64_identity_make(&a);
  B_MATH_CHECK(blaze_matrix2f64_trace_get(&a) == 2);
  B_MATH_CHECK(blaze_matrix2f64_determinant_get(&a) == 1);
  v = blaze_vector2f64_make(1, 2);
  blaze_matrix2f64_vector_apply(&a, &v, &result);
  B_MATH_CHECK(result.x == v.x);
  B_MATH_CHECK(result.y == v.y);
  blaze_matrix2f64_transpose(&c, &c);
  B_MATH_CHECK(c.elements[0][1] == 3 && c.elements[1][0] == 2);
  a.elements[0][0] = 0;
  a.elements[1][1] = 0;
  a.elements[0][1] = 1;
  a.elements[1][0] = 1;
  B_MATH_CHECK(blaze_matrix2f64_invert(&a, &b));
  blaze_matrix2f64_multiply(&a, &b, &c);
  B_MATH_CHECK(c.elements[0][0] == 1 && c.elements[1][1] == 1);
  blaze_matrix2f64_vector_apply(&a, &v, &result);
  B_MATH_CHECK(blaze_matrix2f64_solve(&a, &result, &result));
  B_MATH_CHECK(result.x == v.x);
  B_MATH_CHECK(result.y == v.y);
  blaze_matrix2f64_zero_make(&a);
  blaze_matrix2f64_identity_make(&b);
  B_MATH_CHECK(!blaze_matrix2f64_invert(&a, &b));
  B_MATH_CHECK(b.elements[0][0] == 1);

  return 0;
}

static NEXUS_MAYBE_UNUSED int b_math_matrix2i8_check(void) {
  BMatrix2i8 a;
  BMatrix2i8 b;
  BMatrix2i8 c;
  BVector2i8 v;
  BVector2i8 result;
  uint32     i;
  uint32     j;

  blaze_matrix2i8_identity_make(&a);
  blaze_matrix2i8_identity_make(&b);
  a.elements[0][1] = 2;
  b.elements[1][0] = 3;
  blaze_matrix2i8_multiply(&a, &b, &c);
  B_MATH_CHECK(c.elements[0][0] == 7 && c.elements[0][1] == 2 && c.elements[1][0] == 3);
  blaze_matrix2i8_multiply(&a, &b, &a);

  for (i = 0; i < 2; i++) {
    for (j = 0; j < 2; j++) {
      B_MATH_CHECK(a.elements[i][j] == c.elements[i][j]);
    }
  }

  blaze_matrix2i8_identity_make(&a);
  B_MATH_CHECK(blaze_matrix2i8_trace_get(&a) == 2);
  B_MATH_CHECK(blaze_matrix2i8_determinant_get(&a) == 1);
  v = blaze_vector2i8_make(1, 2);
  blaze_matrix2i8_vector_apply(&a, &v, &result);
  B_MATH_CHECK(result.x == v.x);
  B_MATH_CHECK(result.y == v.y);
  blaze_matrix2i8_transpose(&c, &c);
  B_MATH_CHECK(c.elements[0][1] == 3 && c.elements[1][0] == 2);

  return 0;
}

static NEXUS_MAYBE_UNUSED int b_math_matrix2i16_check(void) {
  BMatrix2i16 a;
  BMatrix2i16 b;
  BMatrix2i16 c;
  BVector2i16 v;
  BVector2i16 result;
  uint32      i;
  uint32      j;

  blaze_matrix2i16_identity_make(&a);
  blaze_matrix2i16_identity_make(&b);
  a.elements[0][1] = 2;
  b.elements[1][0] = 3;
  blaze_matrix2i16_multiply(&a, &b, &c);
  B_MATH_CHECK(c.elements[0][0] == 7 && c.elements[0][1] == 2 && c.elements[1][0] == 3);
  blaze_matrix2i16_multiply(&a, &b, &a);

  for (i = 0; i < 2; i++) {
    for (j = 0; j < 2; j++) {
      B_MATH_CHECK(a.elements[i][j] == c.elements[i][j]);
    }
  }

  blaze_matrix2i16_identity_make(&a);
  B_MATH_CHECK(blaze_matrix2i16_trace_get(&a) == 2);
  B_MATH_CHECK(blaze_matrix2i16_determinant_get(&a) == 1);
  v = blaze_vector2i16_make(1, 2);
  blaze_matrix2i16_vector_apply(&a, &v, &result);
  B_MATH_CHECK(result.x == v.x);
  B_MATH_CHECK(result.y == v.y);
  blaze_matrix2i16_transpose(&c, &c);
  B_MATH_CHECK(c.elements[0][1] == 3 && c.elements[1][0] == 2);

  return 0;
}

static NEXUS_MAYBE_UNUSED int b_math_matrix2i32_check(void) {
  BMatrix2i32 a;
  BMatrix2i32 b;
  BMatrix2i32 c;
  BVector2i32 v;
  BVector2i32 result;
  uint32      i;
  uint32      j;

  blaze_matrix2i32_identity_make(&a);
  blaze_matrix2i32_identity_make(&b);
  a.elements[0][1] = 2;
  b.elements[1][0] = 3;
  blaze_matrix2i32_multiply(&a, &b, &c);
  B_MATH_CHECK(c.elements[0][0] == 7 && c.elements[0][1] == 2 && c.elements[1][0] == 3);
  blaze_matrix2i32_multiply(&a, &b, &a);

  for (i = 0; i < 2; i++) {
    for (j = 0; j < 2; j++) {
      B_MATH_CHECK(a.elements[i][j] == c.elements[i][j]);
    }
  }

  blaze_matrix2i32_identity_make(&a);
  B_MATH_CHECK(blaze_matrix2i32_trace_get(&a) == 2);
  B_MATH_CHECK(blaze_matrix2i32_determinant_get(&a) == 1);
  v = blaze_vector2i32_make(1, 2);
  blaze_matrix2i32_vector_apply(&a, &v, &result);
  B_MATH_CHECK(result.x == v.x);
  B_MATH_CHECK(result.y == v.y);
  blaze_matrix2i32_transpose(&c, &c);
  B_MATH_CHECK(c.elements[0][1] == 3 && c.elements[1][0] == 2);

  return 0;
}

static NEXUS_MAYBE_UNUSED int b_math_matrix2i64_check(void) {
  BMatrix2i64 a;
  BMatrix2i64 b;
  BMatrix2i64 c;
  BVector2i64 v;
  BVector2i64 result;
  uint32      i;
  uint32      j;

  blaze_matrix2i64_identity_make(&a);
  blaze_matrix2i64_identity_make(&b);
  a.elements[0][1] = 2;
  b.elements[1][0] = 3;
  blaze_matrix2i64_multiply(&a, &b, &c);
  B_MATH_CHECK(c.elements[0][0] == 7 && c.elements[0][1] == 2 && c.elements[1][0] == 3);
  blaze_matrix2i64_multiply(&a, &b, &a);

  for (i = 0; i < 2; i++) {
    for (j = 0; j < 2; j++) {
      B_MATH_CHECK(a.elements[i][j] == c.elements[i][j]);
    }
  }

  blaze_matrix2i64_identity_make(&a);
  B_MATH_CHECK(blaze_matrix2i64_trace_get(&a) == 2);
  B_MATH_CHECK(blaze_matrix2i64_determinant_get(&a) == 1);
  v = blaze_vector2i64_make(1, 2);
  blaze_matrix2i64_vector_apply(&a, &v, &result);
  B_MATH_CHECK(result.x == v.x);
  B_MATH_CHECK(result.y == v.y);
  blaze_matrix2i64_transpose(&c, &c);
  B_MATH_CHECK(c.elements[0][1] == 3 && c.elements[1][0] == 2);

  return 0;
}

static NEXUS_MAYBE_UNUSED int b_math_matrix2u8_check(void) {
  BMatrix2u8 a;
  BMatrix2u8 b;
  BMatrix2u8 c;
  BVector2u8 v;
  BVector2u8 result;
  uint32     i;
  uint32     j;

  blaze_matrix2u8_identity_make(&a);
  blaze_matrix2u8_identity_make(&b);
  a.elements[0][1] = 2;
  b.elements[1][0] = 3;
  blaze_matrix2u8_multiply(&a, &b, &c);
  B_MATH_CHECK(c.elements[0][0] == 7 && c.elements[0][1] == 2 && c.elements[1][0] == 3);
  blaze_matrix2u8_multiply(&a, &b, &a);

  for (i = 0; i < 2; i++) {
    for (j = 0; j < 2; j++) {
      B_MATH_CHECK(a.elements[i][j] == c.elements[i][j]);
    }
  }

  blaze_matrix2u8_identity_make(&a);
  B_MATH_CHECK(blaze_matrix2u8_trace_get(&a) == 2);
  B_MATH_CHECK(blaze_matrix2u8_determinant_get(&a) == 1);
  v = blaze_vector2u8_make(1, 2);
  blaze_matrix2u8_vector_apply(&a, &v, &result);
  B_MATH_CHECK(result.x == v.x);
  B_MATH_CHECK(result.y == v.y);
  blaze_matrix2u8_transpose(&c, &c);
  B_MATH_CHECK(c.elements[0][1] == 3 && c.elements[1][0] == 2);

  return 0;
}

static NEXUS_MAYBE_UNUSED int b_math_matrix2u16_check(void) {
  BMatrix2u16 a;
  BMatrix2u16 b;
  BMatrix2u16 c;
  BVector2u16 v;
  BVector2u16 result;
  uint32      i;
  uint32      j;

  blaze_matrix2u16_identity_make(&a);
  blaze_matrix2u16_identity_make(&b);
  a.elements[0][1] = 2;
  b.elements[1][0] = 3;
  blaze_matrix2u16_multiply(&a, &b, &c);
  B_MATH_CHECK(c.elements[0][0] == 7 && c.elements[0][1] == 2 && c.elements[1][0] == 3);
  blaze_matrix2u16_multiply(&a, &b, &a);

  for (i = 0; i < 2; i++) {
    for (j = 0; j < 2; j++) {
      B_MATH_CHECK(a.elements[i][j] == c.elements[i][j]);
    }
  }

  blaze_matrix2u16_identity_make(&a);
  B_MATH_CHECK(blaze_matrix2u16_trace_get(&a) == 2);
  B_MATH_CHECK(blaze_matrix2u16_determinant_get(&a) == 1);
  v = blaze_vector2u16_make(1, 2);
  blaze_matrix2u16_vector_apply(&a, &v, &result);
  B_MATH_CHECK(result.x == v.x);
  B_MATH_CHECK(result.y == v.y);
  blaze_matrix2u16_transpose(&c, &c);
  B_MATH_CHECK(c.elements[0][1] == 3 && c.elements[1][0] == 2);

  return 0;
}

static NEXUS_MAYBE_UNUSED int b_math_matrix2u32_check(void) {
  BMatrix2u32 a;
  BMatrix2u32 b;
  BMatrix2u32 c;
  BVector2u32 v;
  BVector2u32 result;
  uint32      i;
  uint32      j;

  blaze_matrix2u32_identity_make(&a);
  blaze_matrix2u32_identity_make(&b);
  a.elements[0][1] = 2;
  b.elements[1][0] = 3;
  blaze_matrix2u32_multiply(&a, &b, &c);
  B_MATH_CHECK(c.elements[0][0] == 7 && c.elements[0][1] == 2 && c.elements[1][0] == 3);
  blaze_matrix2u32_multiply(&a, &b, &a);

  for (i = 0; i < 2; i++) {
    for (j = 0; j < 2; j++) {
      B_MATH_CHECK(a.elements[i][j] == c.elements[i][j]);
    }
  }

  blaze_matrix2u32_identity_make(&a);
  B_MATH_CHECK(blaze_matrix2u32_trace_get(&a) == 2);
  B_MATH_CHECK(blaze_matrix2u32_determinant_get(&a) == 1);
  v = blaze_vector2u32_make(1, 2);
  blaze_matrix2u32_vector_apply(&a, &v, &result);
  B_MATH_CHECK(result.x == v.x);
  B_MATH_CHECK(result.y == v.y);
  blaze_matrix2u32_transpose(&c, &c);
  B_MATH_CHECK(c.elements[0][1] == 3 && c.elements[1][0] == 2);

  return 0;
}

static NEXUS_MAYBE_UNUSED int b_math_matrix2u64_check(void) {
  BMatrix2u64 a;
  BMatrix2u64 b;
  BMatrix2u64 c;
  BVector2u64 v;
  BVector2u64 result;
  uint32      i;
  uint32      j;

  blaze_matrix2u64_identity_make(&a);
  blaze_matrix2u64_identity_make(&b);
  a.elements[0][1] = 2;
  b.elements[1][0] = 3;
  blaze_matrix2u64_multiply(&a, &b, &c);
  B_MATH_CHECK(c.elements[0][0] == 7 && c.elements[0][1] == 2 && c.elements[1][0] == 3);
  blaze_matrix2u64_multiply(&a, &b, &a);

  for (i = 0; i < 2; i++) {
    for (j = 0; j < 2; j++) {
      B_MATH_CHECK(a.elements[i][j] == c.elements[i][j]);
    }
  }

  blaze_matrix2u64_identity_make(&a);
  B_MATH_CHECK(blaze_matrix2u64_trace_get(&a) == 2);
  B_MATH_CHECK(blaze_matrix2u64_determinant_get(&a) == 1);
  v = blaze_vector2u64_make(1, 2);
  blaze_matrix2u64_vector_apply(&a, &v, &result);
  B_MATH_CHECK(result.x == v.x);
  B_MATH_CHECK(result.y == v.y);
  blaze_matrix2u64_transpose(&c, &c);
  B_MATH_CHECK(c.elements[0][1] == 3 && c.elements[1][0] == 2);

  return 0;
}

static NEXUS_MAYBE_UNUSED int b_math_matrix3f_check(void) {
  BMatrix3f a;
  BMatrix3f b;
  BMatrix3f c;
  BVector3f v;
  BVector3f result;
  uint32    i;
  uint32    j;

  blaze_matrix3f_identity_make(&a);
  blaze_matrix3f_identity_make(&b);
  a.elements[0][1] = 2;
  b.elements[1][0] = 3;
  blaze_matrix3f_multiply(&a, &b, &c);
  B_MATH_CHECK(c.elements[0][0] == 7 && c.elements[0][1] == 2 && c.elements[1][0] == 3);
  blaze_matrix3f_multiply(&a, &b, &a);

  for (i = 0; i < 3; i++) {
    for (j = 0; j < 3; j++) {
      B_MATH_CHECK(a.elements[i][j] == c.elements[i][j]);
    }
  }

  blaze_matrix3f_identity_make(&a);
  B_MATH_CHECK(blaze_matrix3f_trace_get(&a) == 3);
  B_MATH_CHECK(blaze_matrix3f_determinant_get(&a) == 1);
  v = blaze_vector3f_make(1, 2, 3);
  blaze_matrix3f_vector_apply(&a, &v, &result);
  B_MATH_CHECK(result.x == v.x);
  B_MATH_CHECK(result.y == v.y);
  B_MATH_CHECK(result.z == v.z);
  blaze_matrix3f_transpose(&c, &c);
  B_MATH_CHECK(c.elements[0][1] == 3 && c.elements[1][0] == 2);
  a.elements[0][0] = 0;
  a.elements[1][1] = 0;
  a.elements[0][1] = 1;
  a.elements[1][0] = 1;
  B_MATH_CHECK(blaze_matrix3f_invert(&a, &b));
  blaze_matrix3f_multiply(&a, &b, &c);
  B_MATH_CHECK(c.elements[0][0] == 1 && c.elements[1][1] == 1);
  blaze_matrix3f_vector_apply(&a, &v, &result);
  B_MATH_CHECK(blaze_matrix3f_solve(&a, &result, &result));
  B_MATH_CHECK(result.x == v.x);
  B_MATH_CHECK(result.y == v.y);
  B_MATH_CHECK(result.z == v.z);
  blaze_matrix3f_zero_make(&a);
  blaze_matrix3f_identity_make(&b);
  B_MATH_CHECK(!blaze_matrix3f_invert(&a, &b));
  B_MATH_CHECK(b.elements[0][0] == 1);

  return 0;
}

static NEXUS_MAYBE_UNUSED int b_math_matrix3f32_check(void) {
  BMatrix3f32 a;
  BMatrix3f32 b;
  BMatrix3f32 c;
  BVector3f32 v;
  BVector3f32 result;
  uint32      i;
  uint32      j;

  blaze_matrix3f32_identity_make(&a);
  blaze_matrix3f32_identity_make(&b);
  a.elements[0][1] = 2;
  b.elements[1][0] = 3;
  blaze_matrix3f32_multiply(&a, &b, &c);
  B_MATH_CHECK(c.elements[0][0] == 7 && c.elements[0][1] == 2 && c.elements[1][0] == 3);
  blaze_matrix3f32_multiply(&a, &b, &a);

  for (i = 0; i < 3; i++) {
    for (j = 0; j < 3; j++) {
      B_MATH_CHECK(a.elements[i][j] == c.elements[i][j]);
    }
  }

  blaze_matrix3f32_identity_make(&a);
  B_MATH_CHECK(blaze_matrix3f32_trace_get(&a) == 3);
  B_MATH_CHECK(blaze_matrix3f32_determinant_get(&a) == 1);
  v = blaze_vector3f32_make(1, 2, 3);
  blaze_matrix3f32_vector_apply(&a, &v, &result);
  B_MATH_CHECK(result.x == v.x);
  B_MATH_CHECK(result.y == v.y);
  B_MATH_CHECK(result.z == v.z);
  blaze_matrix3f32_transpose(&c, &c);
  B_MATH_CHECK(c.elements[0][1] == 3 && c.elements[1][0] == 2);
  a.elements[0][0] = 0;
  a.elements[1][1] = 0;
  a.elements[0][1] = 1;
  a.elements[1][0] = 1;
  B_MATH_CHECK(blaze_matrix3f32_invert(&a, &b));
  blaze_matrix3f32_multiply(&a, &b, &c);
  B_MATH_CHECK(c.elements[0][0] == 1 && c.elements[1][1] == 1);
  blaze_matrix3f32_vector_apply(&a, &v, &result);
  B_MATH_CHECK(blaze_matrix3f32_solve(&a, &result, &result));
  B_MATH_CHECK(result.x == v.x);
  B_MATH_CHECK(result.y == v.y);
  B_MATH_CHECK(result.z == v.z);
  blaze_matrix3f32_zero_make(&a);
  blaze_matrix3f32_identity_make(&b);
  B_MATH_CHECK(!blaze_matrix3f32_invert(&a, &b));
  B_MATH_CHECK(b.elements[0][0] == 1);

  return 0;
}

static NEXUS_MAYBE_UNUSED int b_math_matrix3f64_check(void) {
  BMatrix3f64 a;
  BMatrix3f64 b;
  BMatrix3f64 c;
  BVector3f64 v;
  BVector3f64 result;
  uint32      i;
  uint32      j;

  blaze_matrix3f64_identity_make(&a);
  blaze_matrix3f64_identity_make(&b);
  a.elements[0][1] = 2;
  b.elements[1][0] = 3;
  blaze_matrix3f64_multiply(&a, &b, &c);
  B_MATH_CHECK(c.elements[0][0] == 7 && c.elements[0][1] == 2 && c.elements[1][0] == 3);
  blaze_matrix3f64_multiply(&a, &b, &a);

  for (i = 0; i < 3; i++) {
    for (j = 0; j < 3; j++) {
      B_MATH_CHECK(a.elements[i][j] == c.elements[i][j]);
    }
  }

  blaze_matrix3f64_identity_make(&a);
  B_MATH_CHECK(blaze_matrix3f64_trace_get(&a) == 3);
  B_MATH_CHECK(blaze_matrix3f64_determinant_get(&a) == 1);
  v = blaze_vector3f64_make(1, 2, 3);
  blaze_matrix3f64_vector_apply(&a, &v, &result);
  B_MATH_CHECK(result.x == v.x);
  B_MATH_CHECK(result.y == v.y);
  B_MATH_CHECK(result.z == v.z);
  blaze_matrix3f64_transpose(&c, &c);
  B_MATH_CHECK(c.elements[0][1] == 3 && c.elements[1][0] == 2);
  a.elements[0][0] = 0;
  a.elements[1][1] = 0;
  a.elements[0][1] = 1;
  a.elements[1][0] = 1;
  B_MATH_CHECK(blaze_matrix3f64_invert(&a, &b));
  blaze_matrix3f64_multiply(&a, &b, &c);
  B_MATH_CHECK(c.elements[0][0] == 1 && c.elements[1][1] == 1);
  blaze_matrix3f64_vector_apply(&a, &v, &result);
  B_MATH_CHECK(blaze_matrix3f64_solve(&a, &result, &result));
  B_MATH_CHECK(result.x == v.x);
  B_MATH_CHECK(result.y == v.y);
  B_MATH_CHECK(result.z == v.z);
  blaze_matrix3f64_zero_make(&a);
  blaze_matrix3f64_identity_make(&b);
  B_MATH_CHECK(!blaze_matrix3f64_invert(&a, &b));
  B_MATH_CHECK(b.elements[0][0] == 1);

  return 0;
}

static NEXUS_MAYBE_UNUSED int b_math_matrix3i8_check(void) {
  BMatrix3i8 a;
  BMatrix3i8 b;
  BMatrix3i8 c;
  BVector3i8 v;
  BVector3i8 result;
  uint32     i;
  uint32     j;

  blaze_matrix3i8_identity_make(&a);
  blaze_matrix3i8_identity_make(&b);
  a.elements[0][1] = 2;
  b.elements[1][0] = 3;
  blaze_matrix3i8_multiply(&a, &b, &c);
  B_MATH_CHECK(c.elements[0][0] == 7 && c.elements[0][1] == 2 && c.elements[1][0] == 3);
  blaze_matrix3i8_multiply(&a, &b, &a);

  for (i = 0; i < 3; i++) {
    for (j = 0; j < 3; j++) {
      B_MATH_CHECK(a.elements[i][j] == c.elements[i][j]);
    }
  }

  blaze_matrix3i8_identity_make(&a);
  B_MATH_CHECK(blaze_matrix3i8_trace_get(&a) == 3);
  B_MATH_CHECK(blaze_matrix3i8_determinant_get(&a) == 1);
  v = blaze_vector3i8_make(1, 2, 3);
  blaze_matrix3i8_vector_apply(&a, &v, &result);
  B_MATH_CHECK(result.x == v.x);
  B_MATH_CHECK(result.y == v.y);
  B_MATH_CHECK(result.z == v.z);
  blaze_matrix3i8_transpose(&c, &c);
  B_MATH_CHECK(c.elements[0][1] == 3 && c.elements[1][0] == 2);

  return 0;
}

static NEXUS_MAYBE_UNUSED int b_math_matrix3i16_check(void) {
  BMatrix3i16 a;
  BMatrix3i16 b;
  BMatrix3i16 c;
  BVector3i16 v;
  BVector3i16 result;
  uint32      i;
  uint32      j;

  blaze_matrix3i16_identity_make(&a);
  blaze_matrix3i16_identity_make(&b);
  a.elements[0][1] = 2;
  b.elements[1][0] = 3;
  blaze_matrix3i16_multiply(&a, &b, &c);
  B_MATH_CHECK(c.elements[0][0] == 7 && c.elements[0][1] == 2 && c.elements[1][0] == 3);
  blaze_matrix3i16_multiply(&a, &b, &a);

  for (i = 0; i < 3; i++) {
    for (j = 0; j < 3; j++) {
      B_MATH_CHECK(a.elements[i][j] == c.elements[i][j]);
    }
  }

  blaze_matrix3i16_identity_make(&a);
  B_MATH_CHECK(blaze_matrix3i16_trace_get(&a) == 3);
  B_MATH_CHECK(blaze_matrix3i16_determinant_get(&a) == 1);
  v = blaze_vector3i16_make(1, 2, 3);
  blaze_matrix3i16_vector_apply(&a, &v, &result);
  B_MATH_CHECK(result.x == v.x);
  B_MATH_CHECK(result.y == v.y);
  B_MATH_CHECK(result.z == v.z);
  blaze_matrix3i16_transpose(&c, &c);
  B_MATH_CHECK(c.elements[0][1] == 3 && c.elements[1][0] == 2);

  return 0;
}

static NEXUS_MAYBE_UNUSED int b_math_matrix3i32_check(void) {
  BMatrix3i32 a;
  BMatrix3i32 b;
  BMatrix3i32 c;
  BVector3i32 v;
  BVector3i32 result;
  uint32      i;
  uint32      j;

  blaze_matrix3i32_identity_make(&a);
  blaze_matrix3i32_identity_make(&b);
  a.elements[0][1] = 2;
  b.elements[1][0] = 3;
  blaze_matrix3i32_multiply(&a, &b, &c);
  B_MATH_CHECK(c.elements[0][0] == 7 && c.elements[0][1] == 2 && c.elements[1][0] == 3);
  blaze_matrix3i32_multiply(&a, &b, &a);

  for (i = 0; i < 3; i++) {
    for (j = 0; j < 3; j++) {
      B_MATH_CHECK(a.elements[i][j] == c.elements[i][j]);
    }
  }

  blaze_matrix3i32_identity_make(&a);
  B_MATH_CHECK(blaze_matrix3i32_trace_get(&a) == 3);
  B_MATH_CHECK(blaze_matrix3i32_determinant_get(&a) == 1);
  v = blaze_vector3i32_make(1, 2, 3);
  blaze_matrix3i32_vector_apply(&a, &v, &result);
  B_MATH_CHECK(result.x == v.x);
  B_MATH_CHECK(result.y == v.y);
  B_MATH_CHECK(result.z == v.z);
  blaze_matrix3i32_transpose(&c, &c);
  B_MATH_CHECK(c.elements[0][1] == 3 && c.elements[1][0] == 2);

  return 0;
}

static NEXUS_MAYBE_UNUSED int b_math_matrix3i64_check(void) {
  BMatrix3i64 a;
  BMatrix3i64 b;
  BMatrix3i64 c;
  BVector3i64 v;
  BVector3i64 result;
  uint32      i;
  uint32      j;

  blaze_matrix3i64_identity_make(&a);
  blaze_matrix3i64_identity_make(&b);
  a.elements[0][1] = 2;
  b.elements[1][0] = 3;
  blaze_matrix3i64_multiply(&a, &b, &c);
  B_MATH_CHECK(c.elements[0][0] == 7 && c.elements[0][1] == 2 && c.elements[1][0] == 3);
  blaze_matrix3i64_multiply(&a, &b, &a);

  for (i = 0; i < 3; i++) {
    for (j = 0; j < 3; j++) {
      B_MATH_CHECK(a.elements[i][j] == c.elements[i][j]);
    }
  }

  blaze_matrix3i64_identity_make(&a);
  B_MATH_CHECK(blaze_matrix3i64_trace_get(&a) == 3);
  B_MATH_CHECK(blaze_matrix3i64_determinant_get(&a) == 1);
  v = blaze_vector3i64_make(1, 2, 3);
  blaze_matrix3i64_vector_apply(&a, &v, &result);
  B_MATH_CHECK(result.x == v.x);
  B_MATH_CHECK(result.y == v.y);
  B_MATH_CHECK(result.z == v.z);
  blaze_matrix3i64_transpose(&c, &c);
  B_MATH_CHECK(c.elements[0][1] == 3 && c.elements[1][0] == 2);

  return 0;
}

static NEXUS_MAYBE_UNUSED int b_math_matrix3u8_check(void) {
  BMatrix3u8 a;
  BMatrix3u8 b;
  BMatrix3u8 c;
  BVector3u8 v;
  BVector3u8 result;
  uint32     i;
  uint32     j;

  blaze_matrix3u8_identity_make(&a);
  blaze_matrix3u8_identity_make(&b);
  a.elements[0][1] = 2;
  b.elements[1][0] = 3;
  blaze_matrix3u8_multiply(&a, &b, &c);
  B_MATH_CHECK(c.elements[0][0] == 7 && c.elements[0][1] == 2 && c.elements[1][0] == 3);
  blaze_matrix3u8_multiply(&a, &b, &a);

  for (i = 0; i < 3; i++) {
    for (j = 0; j < 3; j++) {
      B_MATH_CHECK(a.elements[i][j] == c.elements[i][j]);
    }
  }

  blaze_matrix3u8_identity_make(&a);
  B_MATH_CHECK(blaze_matrix3u8_trace_get(&a) == 3);
  B_MATH_CHECK(blaze_matrix3u8_determinant_get(&a) == 1);
  v = blaze_vector3u8_make(1, 2, 3);
  blaze_matrix3u8_vector_apply(&a, &v, &result);
  B_MATH_CHECK(result.x == v.x);
  B_MATH_CHECK(result.y == v.y);
  B_MATH_CHECK(result.z == v.z);
  blaze_matrix3u8_transpose(&c, &c);
  B_MATH_CHECK(c.elements[0][1] == 3 && c.elements[1][0] == 2);

  return 0;
}

static NEXUS_MAYBE_UNUSED int b_math_matrix3u16_check(void) {
  BMatrix3u16 a;
  BMatrix3u16 b;
  BMatrix3u16 c;
  BVector3u16 v;
  BVector3u16 result;
  uint32      i;
  uint32      j;

  blaze_matrix3u16_identity_make(&a);
  blaze_matrix3u16_identity_make(&b);
  a.elements[0][1] = 2;
  b.elements[1][0] = 3;
  blaze_matrix3u16_multiply(&a, &b, &c);
  B_MATH_CHECK(c.elements[0][0] == 7 && c.elements[0][1] == 2 && c.elements[1][0] == 3);
  blaze_matrix3u16_multiply(&a, &b, &a);

  for (i = 0; i < 3; i++) {
    for (j = 0; j < 3; j++) {
      B_MATH_CHECK(a.elements[i][j] == c.elements[i][j]);
    }
  }

  blaze_matrix3u16_identity_make(&a);
  B_MATH_CHECK(blaze_matrix3u16_trace_get(&a) == 3);
  B_MATH_CHECK(blaze_matrix3u16_determinant_get(&a) == 1);
  v = blaze_vector3u16_make(1, 2, 3);
  blaze_matrix3u16_vector_apply(&a, &v, &result);
  B_MATH_CHECK(result.x == v.x);
  B_MATH_CHECK(result.y == v.y);
  B_MATH_CHECK(result.z == v.z);
  blaze_matrix3u16_transpose(&c, &c);
  B_MATH_CHECK(c.elements[0][1] == 3 && c.elements[1][0] == 2);

  return 0;
}

static NEXUS_MAYBE_UNUSED int b_math_matrix3u32_check(void) {
  BMatrix3u32 a;
  BMatrix3u32 b;
  BMatrix3u32 c;
  BVector3u32 v;
  BVector3u32 result;
  uint32      i;
  uint32      j;

  blaze_matrix3u32_identity_make(&a);
  blaze_matrix3u32_identity_make(&b);
  a.elements[0][1] = 2;
  b.elements[1][0] = 3;
  blaze_matrix3u32_multiply(&a, &b, &c);
  B_MATH_CHECK(c.elements[0][0] == 7 && c.elements[0][1] == 2 && c.elements[1][0] == 3);
  blaze_matrix3u32_multiply(&a, &b, &a);

  for (i = 0; i < 3; i++) {
    for (j = 0; j < 3; j++) {
      B_MATH_CHECK(a.elements[i][j] == c.elements[i][j]);
    }
  }

  blaze_matrix3u32_identity_make(&a);
  B_MATH_CHECK(blaze_matrix3u32_trace_get(&a) == 3);
  B_MATH_CHECK(blaze_matrix3u32_determinant_get(&a) == 1);
  v = blaze_vector3u32_make(1, 2, 3);
  blaze_matrix3u32_vector_apply(&a, &v, &result);
  B_MATH_CHECK(result.x == v.x);
  B_MATH_CHECK(result.y == v.y);
  B_MATH_CHECK(result.z == v.z);
  blaze_matrix3u32_transpose(&c, &c);
  B_MATH_CHECK(c.elements[0][1] == 3 && c.elements[1][0] == 2);

  return 0;
}

static NEXUS_MAYBE_UNUSED int b_math_matrix3u64_check(void) {
  BMatrix3u64 a;
  BMatrix3u64 b;
  BMatrix3u64 c;
  BVector3u64 v;
  BVector3u64 result;
  uint32      i;
  uint32      j;

  blaze_matrix3u64_identity_make(&a);
  blaze_matrix3u64_identity_make(&b);
  a.elements[0][1] = 2;
  b.elements[1][0] = 3;
  blaze_matrix3u64_multiply(&a, &b, &c);
  B_MATH_CHECK(c.elements[0][0] == 7 && c.elements[0][1] == 2 && c.elements[1][0] == 3);
  blaze_matrix3u64_multiply(&a, &b, &a);

  for (i = 0; i < 3; i++) {
    for (j = 0; j < 3; j++) {
      B_MATH_CHECK(a.elements[i][j] == c.elements[i][j]);
    }
  }

  blaze_matrix3u64_identity_make(&a);
  B_MATH_CHECK(blaze_matrix3u64_trace_get(&a) == 3);
  B_MATH_CHECK(blaze_matrix3u64_determinant_get(&a) == 1);
  v = blaze_vector3u64_make(1, 2, 3);
  blaze_matrix3u64_vector_apply(&a, &v, &result);
  B_MATH_CHECK(result.x == v.x);
  B_MATH_CHECK(result.y == v.y);
  B_MATH_CHECK(result.z == v.z);
  blaze_matrix3u64_transpose(&c, &c);
  B_MATH_CHECK(c.elements[0][1] == 3 && c.elements[1][0] == 2);

  return 0;
}

static NEXUS_MAYBE_UNUSED int b_math_matrix4f_check(void) {
  BMatrix4f a;
  BMatrix4f b;
  BMatrix4f c;
  BVector4f v;
  BVector4f result;
  uint32    i;
  uint32    j;

  blaze_matrix4f_identity_make(&a);
  blaze_matrix4f_identity_make(&b);
  a.elements[0][1] = 2;
  b.elements[1][0] = 3;
  blaze_matrix4f_multiply(&a, &b, &c);
  B_MATH_CHECK(c.elements[0][0] == 7 && c.elements[0][1] == 2 && c.elements[1][0] == 3);
  blaze_matrix4f_multiply(&a, &b, &a);

  for (i = 0; i < 4; i++) {
    for (j = 0; j < 4; j++) {
      B_MATH_CHECK(a.elements[i][j] == c.elements[i][j]);
    }
  }

  blaze_matrix4f_identity_make(&a);
  B_MATH_CHECK(blaze_matrix4f_trace_get(&a) == 4);
  B_MATH_CHECK(blaze_matrix4f_determinant_get(&a) == 1);
  v = blaze_vector4f_make(1, 2, 3, 4);
  blaze_matrix4f_vector_apply(&a, &v, &result);
  B_MATH_CHECK(result.x == v.x);
  B_MATH_CHECK(result.y == v.y);
  B_MATH_CHECK(result.z == v.z);
  B_MATH_CHECK(result.w == v.w);
  blaze_matrix4f_transpose(&c, &c);
  B_MATH_CHECK(c.elements[0][1] == 3 && c.elements[1][0] == 2);
  a.elements[0][0] = 0;
  a.elements[1][1] = 0;
  a.elements[0][1] = 1;
  a.elements[1][0] = 1;
  B_MATH_CHECK(blaze_matrix4f_invert(&a, &b));
  blaze_matrix4f_multiply(&a, &b, &c);
  B_MATH_CHECK(c.elements[0][0] == 1 && c.elements[1][1] == 1);
  blaze_matrix4f_vector_apply(&a, &v, &result);
  B_MATH_CHECK(blaze_matrix4f_solve(&a, &result, &result));
  B_MATH_CHECK(result.x == v.x);
  B_MATH_CHECK(result.y == v.y);
  B_MATH_CHECK(result.z == v.z);
  B_MATH_CHECK(result.w == v.w);
  blaze_matrix4f_zero_make(&a);
  blaze_matrix4f_identity_make(&b);
  B_MATH_CHECK(!blaze_matrix4f_invert(&a, &b));
  B_MATH_CHECK(b.elements[0][0] == 1);

  return 0;
}

static NEXUS_MAYBE_UNUSED int b_math_matrix4f32_check(void) {
  BMatrix4f32 a;
  BMatrix4f32 b;
  BMatrix4f32 c;
  BVector4f32 v;
  BVector4f32 result;
  uint32      i;
  uint32      j;

  blaze_matrix4f32_identity_make(&a);
  blaze_matrix4f32_identity_make(&b);
  a.elements[0][1] = 2;
  b.elements[1][0] = 3;
  blaze_matrix4f32_multiply(&a, &b, &c);
  B_MATH_CHECK(c.elements[0][0] == 7 && c.elements[0][1] == 2 && c.elements[1][0] == 3);
  blaze_matrix4f32_multiply(&a, &b, &a);

  for (i = 0; i < 4; i++) {
    for (j = 0; j < 4; j++) {
      B_MATH_CHECK(a.elements[i][j] == c.elements[i][j]);
    }
  }

  blaze_matrix4f32_identity_make(&a);
  B_MATH_CHECK(blaze_matrix4f32_trace_get(&a) == 4);
  B_MATH_CHECK(blaze_matrix4f32_determinant_get(&a) == 1);
  v = blaze_vector4f32_make(1, 2, 3, 4);
  blaze_matrix4f32_vector_apply(&a, &v, &result);
  B_MATH_CHECK(result.x == v.x);
  B_MATH_CHECK(result.y == v.y);
  B_MATH_CHECK(result.z == v.z);
  B_MATH_CHECK(result.w == v.w);
  blaze_matrix4f32_transpose(&c, &c);
  B_MATH_CHECK(c.elements[0][1] == 3 && c.elements[1][0] == 2);
  a.elements[0][0] = 0;
  a.elements[1][1] = 0;
  a.elements[0][1] = 1;
  a.elements[1][0] = 1;
  B_MATH_CHECK(blaze_matrix4f32_invert(&a, &b));
  blaze_matrix4f32_multiply(&a, &b, &c);
  B_MATH_CHECK(c.elements[0][0] == 1 && c.elements[1][1] == 1);
  blaze_matrix4f32_vector_apply(&a, &v, &result);
  B_MATH_CHECK(blaze_matrix4f32_solve(&a, &result, &result));
  B_MATH_CHECK(result.x == v.x);
  B_MATH_CHECK(result.y == v.y);
  B_MATH_CHECK(result.z == v.z);
  B_MATH_CHECK(result.w == v.w);
  blaze_matrix4f32_zero_make(&a);
  blaze_matrix4f32_identity_make(&b);
  B_MATH_CHECK(!blaze_matrix4f32_invert(&a, &b));
  B_MATH_CHECK(b.elements[0][0] == 1);

  return 0;
}

static NEXUS_MAYBE_UNUSED int b_math_matrix4f64_check(void) {
  BMatrix4f64 a;
  BMatrix4f64 b;
  BMatrix4f64 c;
  BVector4f64 v;
  BVector4f64 result;
  uint32      i;
  uint32      j;

  blaze_matrix4f64_identity_make(&a);
  blaze_matrix4f64_identity_make(&b);
  a.elements[0][1] = 2;
  b.elements[1][0] = 3;
  blaze_matrix4f64_multiply(&a, &b, &c);
  B_MATH_CHECK(c.elements[0][0] == 7 && c.elements[0][1] == 2 && c.elements[1][0] == 3);
  blaze_matrix4f64_multiply(&a, &b, &a);

  for (i = 0; i < 4; i++) {
    for (j = 0; j < 4; j++) {
      B_MATH_CHECK(a.elements[i][j] == c.elements[i][j]);
    }
  }

  blaze_matrix4f64_identity_make(&a);
  B_MATH_CHECK(blaze_matrix4f64_trace_get(&a) == 4);
  B_MATH_CHECK(blaze_matrix4f64_determinant_get(&a) == 1);
  v = blaze_vector4f64_make(1, 2, 3, 4);
  blaze_matrix4f64_vector_apply(&a, &v, &result);
  B_MATH_CHECK(result.x == v.x);
  B_MATH_CHECK(result.y == v.y);
  B_MATH_CHECK(result.z == v.z);
  B_MATH_CHECK(result.w == v.w);
  blaze_matrix4f64_transpose(&c, &c);
  B_MATH_CHECK(c.elements[0][1] == 3 && c.elements[1][0] == 2);
  a.elements[0][0] = 0;
  a.elements[1][1] = 0;
  a.elements[0][1] = 1;
  a.elements[1][0] = 1;
  B_MATH_CHECK(blaze_matrix4f64_invert(&a, &b));
  blaze_matrix4f64_multiply(&a, &b, &c);
  B_MATH_CHECK(c.elements[0][0] == 1 && c.elements[1][1] == 1);
  blaze_matrix4f64_vector_apply(&a, &v, &result);
  B_MATH_CHECK(blaze_matrix4f64_solve(&a, &result, &result));
  B_MATH_CHECK(result.x == v.x);
  B_MATH_CHECK(result.y == v.y);
  B_MATH_CHECK(result.z == v.z);
  B_MATH_CHECK(result.w == v.w);
  blaze_matrix4f64_zero_make(&a);
  blaze_matrix4f64_identity_make(&b);
  B_MATH_CHECK(!blaze_matrix4f64_invert(&a, &b));
  B_MATH_CHECK(b.elements[0][0] == 1);

  return 0;
}

static NEXUS_MAYBE_UNUSED int b_math_matrix4i8_check(void) {
  BMatrix4i8 a;
  BMatrix4i8 b;
  BMatrix4i8 c;
  BVector4i8 v;
  BVector4i8 result;
  uint32     i;
  uint32     j;

  blaze_matrix4i8_identity_make(&a);
  blaze_matrix4i8_identity_make(&b);
  a.elements[0][1] = 2;
  b.elements[1][0] = 3;
  blaze_matrix4i8_multiply(&a, &b, &c);
  B_MATH_CHECK(c.elements[0][0] == 7 && c.elements[0][1] == 2 && c.elements[1][0] == 3);
  blaze_matrix4i8_multiply(&a, &b, &a);

  for (i = 0; i < 4; i++) {
    for (j = 0; j < 4; j++) {
      B_MATH_CHECK(a.elements[i][j] == c.elements[i][j]);
    }
  }

  blaze_matrix4i8_identity_make(&a);
  B_MATH_CHECK(blaze_matrix4i8_trace_get(&a) == 4);
  B_MATH_CHECK(blaze_matrix4i8_determinant_get(&a) == 1);
  v = blaze_vector4i8_make(1, 2, 3, 4);
  blaze_matrix4i8_vector_apply(&a, &v, &result);
  B_MATH_CHECK(result.x == v.x);
  B_MATH_CHECK(result.y == v.y);
  B_MATH_CHECK(result.z == v.z);
  B_MATH_CHECK(result.w == v.w);
  blaze_matrix4i8_transpose(&c, &c);
  B_MATH_CHECK(c.elements[0][1] == 3 && c.elements[1][0] == 2);

  return 0;
}

static NEXUS_MAYBE_UNUSED int b_math_matrix4i16_check(void) {
  BMatrix4i16 a;
  BMatrix4i16 b;
  BMatrix4i16 c;
  BVector4i16 v;
  BVector4i16 result;
  uint32      i;
  uint32      j;

  blaze_matrix4i16_identity_make(&a);
  blaze_matrix4i16_identity_make(&b);
  a.elements[0][1] = 2;
  b.elements[1][0] = 3;
  blaze_matrix4i16_multiply(&a, &b, &c);
  B_MATH_CHECK(c.elements[0][0] == 7 && c.elements[0][1] == 2 && c.elements[1][0] == 3);
  blaze_matrix4i16_multiply(&a, &b, &a);

  for (i = 0; i < 4; i++) {
    for (j = 0; j < 4; j++) {
      B_MATH_CHECK(a.elements[i][j] == c.elements[i][j]);
    }
  }

  blaze_matrix4i16_identity_make(&a);
  B_MATH_CHECK(blaze_matrix4i16_trace_get(&a) == 4);
  B_MATH_CHECK(blaze_matrix4i16_determinant_get(&a) == 1);
  v = blaze_vector4i16_make(1, 2, 3, 4);
  blaze_matrix4i16_vector_apply(&a, &v, &result);
  B_MATH_CHECK(result.x == v.x);
  B_MATH_CHECK(result.y == v.y);
  B_MATH_CHECK(result.z == v.z);
  B_MATH_CHECK(result.w == v.w);
  blaze_matrix4i16_transpose(&c, &c);
  B_MATH_CHECK(c.elements[0][1] == 3 && c.elements[1][0] == 2);

  return 0;
}

static NEXUS_MAYBE_UNUSED int b_math_matrix4i32_check(void) {
  BMatrix4i32 a;
  BMatrix4i32 b;
  BMatrix4i32 c;
  BVector4i32 v;
  BVector4i32 result;
  uint32      i;
  uint32      j;

  blaze_matrix4i32_identity_make(&a);
  blaze_matrix4i32_identity_make(&b);
  a.elements[0][1] = 2;
  b.elements[1][0] = 3;
  blaze_matrix4i32_multiply(&a, &b, &c);
  B_MATH_CHECK(c.elements[0][0] == 7 && c.elements[0][1] == 2 && c.elements[1][0] == 3);
  blaze_matrix4i32_multiply(&a, &b, &a);

  for (i = 0; i < 4; i++) {
    for (j = 0; j < 4; j++) {
      B_MATH_CHECK(a.elements[i][j] == c.elements[i][j]);
    }
  }

  blaze_matrix4i32_identity_make(&a);
  B_MATH_CHECK(blaze_matrix4i32_trace_get(&a) == 4);
  B_MATH_CHECK(blaze_matrix4i32_determinant_get(&a) == 1);
  v = blaze_vector4i32_make(1, 2, 3, 4);
  blaze_matrix4i32_vector_apply(&a, &v, &result);
  B_MATH_CHECK(result.x == v.x);
  B_MATH_CHECK(result.y == v.y);
  B_MATH_CHECK(result.z == v.z);
  B_MATH_CHECK(result.w == v.w);
  blaze_matrix4i32_transpose(&c, &c);
  B_MATH_CHECK(c.elements[0][1] == 3 && c.elements[1][0] == 2);

  return 0;
}

static NEXUS_MAYBE_UNUSED int b_math_matrix4i64_check(void) {
  BMatrix4i64 a;
  BMatrix4i64 b;
  BMatrix4i64 c;
  BVector4i64 v;
  BVector4i64 result;
  uint32      i;
  uint32      j;

  blaze_matrix4i64_identity_make(&a);
  blaze_matrix4i64_identity_make(&b);
  a.elements[0][1] = 2;
  b.elements[1][0] = 3;
  blaze_matrix4i64_multiply(&a, &b, &c);
  B_MATH_CHECK(c.elements[0][0] == 7 && c.elements[0][1] == 2 && c.elements[1][0] == 3);
  blaze_matrix4i64_multiply(&a, &b, &a);

  for (i = 0; i < 4; i++) {
    for (j = 0; j < 4; j++) {
      B_MATH_CHECK(a.elements[i][j] == c.elements[i][j]);
    }
  }

  blaze_matrix4i64_identity_make(&a);
  B_MATH_CHECK(blaze_matrix4i64_trace_get(&a) == 4);
  B_MATH_CHECK(blaze_matrix4i64_determinant_get(&a) == 1);
  v = blaze_vector4i64_make(1, 2, 3, 4);
  blaze_matrix4i64_vector_apply(&a, &v, &result);
  B_MATH_CHECK(result.x == v.x);
  B_MATH_CHECK(result.y == v.y);
  B_MATH_CHECK(result.z == v.z);
  B_MATH_CHECK(result.w == v.w);
  blaze_matrix4i64_transpose(&c, &c);
  B_MATH_CHECK(c.elements[0][1] == 3 && c.elements[1][0] == 2);

  return 0;
}

static NEXUS_MAYBE_UNUSED int b_math_matrix4u8_check(void) {
  BMatrix4u8 a;
  BMatrix4u8 b;
  BMatrix4u8 c;
  BVector4u8 v;
  BVector4u8 result;
  uint32     i;
  uint32     j;

  blaze_matrix4u8_identity_make(&a);
  blaze_matrix4u8_identity_make(&b);
  a.elements[0][1] = 2;
  b.elements[1][0] = 3;
  blaze_matrix4u8_multiply(&a, &b, &c);
  B_MATH_CHECK(c.elements[0][0] == 7 && c.elements[0][1] == 2 && c.elements[1][0] == 3);
  blaze_matrix4u8_multiply(&a, &b, &a);

  for (i = 0; i < 4; i++) {
    for (j = 0; j < 4; j++) {
      B_MATH_CHECK(a.elements[i][j] == c.elements[i][j]);
    }
  }

  blaze_matrix4u8_identity_make(&a);
  B_MATH_CHECK(blaze_matrix4u8_trace_get(&a) == 4);
  B_MATH_CHECK(blaze_matrix4u8_determinant_get(&a) == 1);
  v = blaze_vector4u8_make(1, 2, 3, 4);
  blaze_matrix4u8_vector_apply(&a, &v, &result);
  B_MATH_CHECK(result.x == v.x);
  B_MATH_CHECK(result.y == v.y);
  B_MATH_CHECK(result.z == v.z);
  B_MATH_CHECK(result.w == v.w);
  blaze_matrix4u8_transpose(&c, &c);
  B_MATH_CHECK(c.elements[0][1] == 3 && c.elements[1][0] == 2);

  return 0;
}

static NEXUS_MAYBE_UNUSED int b_math_matrix4u16_check(void) {
  BMatrix4u16 a;
  BMatrix4u16 b;
  BMatrix4u16 c;
  BVector4u16 v;
  BVector4u16 result;
  uint32      i;
  uint32      j;

  blaze_matrix4u16_identity_make(&a);
  blaze_matrix4u16_identity_make(&b);
  a.elements[0][1] = 2;
  b.elements[1][0] = 3;
  blaze_matrix4u16_multiply(&a, &b, &c);
  B_MATH_CHECK(c.elements[0][0] == 7 && c.elements[0][1] == 2 && c.elements[1][0] == 3);
  blaze_matrix4u16_multiply(&a, &b, &a);

  for (i = 0; i < 4; i++) {
    for (j = 0; j < 4; j++) {
      B_MATH_CHECK(a.elements[i][j] == c.elements[i][j]);
    }
  }

  blaze_matrix4u16_identity_make(&a);
  B_MATH_CHECK(blaze_matrix4u16_trace_get(&a) == 4);
  B_MATH_CHECK(blaze_matrix4u16_determinant_get(&a) == 1);
  v = blaze_vector4u16_make(1, 2, 3, 4);
  blaze_matrix4u16_vector_apply(&a, &v, &result);
  B_MATH_CHECK(result.x == v.x);
  B_MATH_CHECK(result.y == v.y);
  B_MATH_CHECK(result.z == v.z);
  B_MATH_CHECK(result.w == v.w);
  blaze_matrix4u16_transpose(&c, &c);
  B_MATH_CHECK(c.elements[0][1] == 3 && c.elements[1][0] == 2);

  return 0;
}

static NEXUS_MAYBE_UNUSED int b_math_matrix4u32_check(void) {
  BMatrix4u32 a;
  BMatrix4u32 b;
  BMatrix4u32 c;
  BVector4u32 v;
  BVector4u32 result;
  uint32      i;
  uint32      j;

  blaze_matrix4u32_identity_make(&a);
  blaze_matrix4u32_identity_make(&b);
  a.elements[0][1] = 2;
  b.elements[1][0] = 3;
  blaze_matrix4u32_multiply(&a, &b, &c);
  B_MATH_CHECK(c.elements[0][0] == 7 && c.elements[0][1] == 2 && c.elements[1][0] == 3);
  blaze_matrix4u32_multiply(&a, &b, &a);

  for (i = 0; i < 4; i++) {
    for (j = 0; j < 4; j++) {
      B_MATH_CHECK(a.elements[i][j] == c.elements[i][j]);
    }
  }

  blaze_matrix4u32_identity_make(&a);
  B_MATH_CHECK(blaze_matrix4u32_trace_get(&a) == 4);
  B_MATH_CHECK(blaze_matrix4u32_determinant_get(&a) == 1);
  v = blaze_vector4u32_make(1, 2, 3, 4);
  blaze_matrix4u32_vector_apply(&a, &v, &result);
  B_MATH_CHECK(result.x == v.x);
  B_MATH_CHECK(result.y == v.y);
  B_MATH_CHECK(result.z == v.z);
  B_MATH_CHECK(result.w == v.w);
  blaze_matrix4u32_transpose(&c, &c);
  B_MATH_CHECK(c.elements[0][1] == 3 && c.elements[1][0] == 2);

  return 0;
}

static NEXUS_MAYBE_UNUSED int b_math_matrix4u64_check(void) {
  BMatrix4u64 a;
  BMatrix4u64 b;
  BMatrix4u64 c;
  BVector4u64 v;
  BVector4u64 result;
  uint32      i;
  uint32      j;

  blaze_matrix4u64_identity_make(&a);
  blaze_matrix4u64_identity_make(&b);
  a.elements[0][1] = 2;
  b.elements[1][0] = 3;
  blaze_matrix4u64_multiply(&a, &b, &c);
  B_MATH_CHECK(c.elements[0][0] == 7 && c.elements[0][1] == 2 && c.elements[1][0] == 3);
  blaze_matrix4u64_multiply(&a, &b, &a);

  for (i = 0; i < 4; i++) {
    for (j = 0; j < 4; j++) {
      B_MATH_CHECK(a.elements[i][j] == c.elements[i][j]);
    }
  }

  blaze_matrix4u64_identity_make(&a);
  B_MATH_CHECK(blaze_matrix4u64_trace_get(&a) == 4);
  B_MATH_CHECK(blaze_matrix4u64_determinant_get(&a) == 1);
  v = blaze_vector4u64_make(1, 2, 3, 4);
  blaze_matrix4u64_vector_apply(&a, &v, &result);
  B_MATH_CHECK(result.x == v.x);
  B_MATH_CHECK(result.y == v.y);
  B_MATH_CHECK(result.z == v.z);
  B_MATH_CHECK(result.w == v.w);
  blaze_matrix4u64_transpose(&c, &c);
  B_MATH_CHECK(c.elements[0][1] == 3 && c.elements[1][0] == 2);

  return 0;
}

static f_real b_math_cubicf(f_real x, const void *context) {
  (void)context;

  return x * x * x;
}

static f_real b_math_rootf(f_real x, const void *context) {
  (void)context;

  return (x * x) - (f_real)2;
}

static int b_math_calculusf_check(void) {
  BCalculusResultf   result;
  BCalculusIntervalf workspace[64];
  f_real             coefficients[5];
  f_real             original[4];
  f_real             tolerance;
  BQuaternionf       quaternion;
  BVector3f          vector;

#if NEXUS_FLOAT_DOUBLE_PRECISION
  tolerance = 1e-8;
#else
  tolerance = 0.002F;
#endif
  B_MATH_CHECK(blaze_calculus_differentiate(b_math_cubicf, NULL, (f_real)2, 0.25, 1U, tolerance, tolerance, 64U, &result) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_numerics_fabs(result.value - (f_real)12) < tolerance);
  B_MATH_CHECK(blaze_calculus_differentiate(b_math_cubicf, NULL, (f_real)2, 0.25, 2U, tolerance, tolerance, 64U, &result) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_numerics_fabs(result.value - (f_real)12) < tolerance);
  B_MATH_CHECK(blaze_calculus_integrate(b_math_cubicf, NULL, (f_real)0, (f_real)2, tolerance, tolerance, 2000U, &result, workspace, 64U) ==
               BMS_SUCCESS);
  B_MATH_CHECK(blaze_numerics_fabs(result.value - (f_real)4) < tolerance);
  B_MATH_CHECK(blaze_calculus_integrate(b_math_cubicf, NULL, (f_real)2, (f_real)0, tolerance, tolerance, 2000U, &result, workspace, 64U) ==
               BMS_SUCCESS);
  B_MATH_CHECK(blaze_numerics_fabs(result.value + (f_real)4) < tolerance);
  B_MATH_CHECK(blaze_calculus_root_find(b_math_rootf, NULL, (f_real)0, (f_real)2, tolerance, tolerance, 128U, &result) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_numerics_fabs((result.value * result.value) - (f_real)2) < (f_real)8 * tolerance);
  B_MATH_CHECK(blaze_calculus_root_find(b_math_rootf, NULL, (f_real)3, (f_real)4, tolerance, tolerance, 128U, &result) == BMS_NOT_BRACKETED);
  B_MATH_CHECK(blaze_calculus_integrate(b_math_cubicf, NULL, (f_real)0, (f_real)2, tolerance, tolerance, 14U, &result, workspace, 64U) == BMS_LIMIT &&
               result.evaluations == 0U);
  coefficients[0] = 1;
  coefficients[1] = 2;
  coefficients[2] = 3;
  coefficients[3] = 4;
  original[0]     = 1;
  original[1]     = 2;
  original[2]     = 3;
  original[3]     = 4;
  B_MATH_CHECK(blaze_polynomial_evaluate(coefficients, 4U, (f_real)2) == (f_real)49);
  B_MATH_CHECK(blaze_polynomial_derivative_evaluate(coefficients, 4U, (f_real)2) == (f_real)62);
  blaze_polynomial_antiderivative_get(coefficients, 4U, (f_real)0, coefficients);
  blaze_polynomial_derivative_get(coefficients, 5U, coefficients);
  B_MATH_CHECK(coefficients[0] == original[0] && coefficients[1] == original[1] && coefficients[2] == original[2] && coefficients[3] == original[3]);
  B_MATH_CHECK(blaze_quaternionf_axis_angle_make(blaze_vector3f_make(0, 0, (f_real)2), 3.14159265358979323846, &quaternion));
  vector = blaze_quaternionf_vector_apply(quaternion, blaze_vector3f_make(1, 0, 0));
  B_MATH_CHECK(blaze_numerics_fabs(vector.x + (f_real)1) < tolerance && blaze_numerics_fabs(vector.y) < tolerance);

  return 0;
}

static real32 b_math_cubicf32(real32 x, const void *context) {
  (void)context;

  return x * x * x;
}

static real32 b_math_rootf32(real32 x, const void *context) {
  (void)context;

  return (x * x) - (real32)2;
}

static int b_math_calculusf32_check(void) {
  BCalculusResultf32   result;
  BCalculusIntervalf32 workspace[64];
  real32               coefficients[5];
  real32               original[4];
  real32               tolerance;
  BQuaternionf32       quaternion;
  BVector3f32          vector;

  tolerance = 0.002F;
  B_MATH_CHECK(blaze_calculus_differentiatef32(b_math_cubicf32, NULL, (real32)2, (real32)0.25, 1U, tolerance, tolerance, 64U, &result) ==
               BMS_SUCCESS);
  B_MATH_CHECK(blaze_numerics_fabsf32(result.value - (real32)12) < tolerance);
  B_MATH_CHECK(blaze_calculus_differentiatef32(b_math_cubicf32, NULL, (real32)2, (real32)0.25, 2U, tolerance, tolerance, 64U, &result) ==
               BMS_SUCCESS);
  B_MATH_CHECK(blaze_numerics_fabsf32(result.value - (real32)12) < tolerance);
  B_MATH_CHECK(blaze_calculus_integratef32(b_math_cubicf32, NULL, (real32)0, (real32)2, tolerance, tolerance, 2000U, &result, workspace, 64U) ==
               BMS_SUCCESS);
  B_MATH_CHECK(blaze_numerics_fabsf32(result.value - (real32)4) < tolerance);
  B_MATH_CHECK(blaze_calculus_integratef32(b_math_cubicf32, NULL, (real32)2, (real32)0, tolerance, tolerance, 2000U, &result, workspace, 64U) ==
               BMS_SUCCESS);
  B_MATH_CHECK(blaze_numerics_fabsf32(result.value + (real32)4) < tolerance);
  B_MATH_CHECK(blaze_calculus_root_findf32(b_math_rootf32, NULL, (real32)0, (real32)2, tolerance, tolerance, 128U, &result) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_numerics_fabsf32((result.value * result.value) - (real32)2) < (real32)8 * tolerance);
  B_MATH_CHECK(blaze_calculus_root_findf32(b_math_rootf32, NULL, (real32)3, (real32)4, tolerance, tolerance, 128U, &result) == BMS_NOT_BRACKETED);
  B_MATH_CHECK(blaze_calculus_integratef32(b_math_cubicf32, NULL, (real32)0, (real32)2, tolerance, tolerance, 14U, &result, workspace, 64U) ==
                   BMS_LIMIT &&
               result.evaluations == 0U);
  coefficients[0] = 1;
  coefficients[1] = 2;
  coefficients[2] = 3;
  coefficients[3] = 4;
  original[0]     = 1;
  original[1]     = 2;
  original[2]     = 3;
  original[3]     = 4;
  B_MATH_CHECK(blaze_polynomial_evaluatef32(coefficients, 4U, (real32)2) == (real32)49);
  B_MATH_CHECK(blaze_polynomial_derivative_evaluatef32(coefficients, 4U, (real32)2) == (real32)62);
  blaze_polynomial_antiderivative_getf32(coefficients, 4U, (real32)0, coefficients);
  blaze_polynomial_derivative_getf32(coefficients, 5U, coefficients);
  B_MATH_CHECK(coefficients[0] == original[0] && coefficients[1] == original[1] && coefficients[2] == original[2] && coefficients[3] == original[3]);
  B_MATH_CHECK(blaze_quaternionf32_axis_angle_make(blaze_vector3f32_make(0, 0, (real32)2), (real32)3.14159265358979323846, &quaternion));
  vector = blaze_quaternionf32_vector_apply(quaternion, blaze_vector3f32_make(1, 0, 0));
  B_MATH_CHECK(blaze_numerics_fabsf32(vector.x + (real32)1) < tolerance && blaze_numerics_fabsf32(vector.y) < tolerance);

  return 0;
}

static real64 b_math_cubicf64(real64 x, const void *context) {
  (void)context;

  return x * x * x;
}

static real64 b_math_rootf64(real64 x, const void *context) {
  (void)context;

  return (x * x) - (real64)2;
}

static int b_math_calculusf64_check(void) {
  BCalculusResultf64   result;
  BCalculusIntervalf64 workspace[64];
  real64               coefficients[5];
  real64               original[4];
  real64               tolerance;
  BQuaternionf64       quaternion;
  BVector3f64          vector;

  tolerance = 1e-8;
  B_MATH_CHECK(blaze_calculus_differentiatef64(b_math_cubicf64, NULL, (real64)2, (real64)0.25, 1U, tolerance, tolerance, 64U, &result) ==
               BMS_SUCCESS);
  B_MATH_CHECK(blaze_numerics_fabsf64(result.value - (real64)12) < tolerance);
  B_MATH_CHECK(blaze_calculus_differentiatef64(b_math_cubicf64, NULL, (real64)2, (real64)0.25, 2U, tolerance, tolerance, 64U, &result) ==
               BMS_SUCCESS);
  B_MATH_CHECK(blaze_numerics_fabsf64(result.value - (real64)12) < tolerance);
  B_MATH_CHECK(blaze_calculus_integratef64(b_math_cubicf64, NULL, (real64)0, (real64)2, tolerance, tolerance, 2000U, &result, workspace, 64U) ==
               BMS_SUCCESS);
  B_MATH_CHECK(blaze_numerics_fabsf64(result.value - (real64)4) < tolerance);
  B_MATH_CHECK(blaze_calculus_integratef64(b_math_cubicf64, NULL, (real64)2, (real64)0, tolerance, tolerance, 2000U, &result, workspace, 64U) ==
               BMS_SUCCESS);
  B_MATH_CHECK(blaze_numerics_fabsf64(result.value + (real64)4) < tolerance);
  B_MATH_CHECK(blaze_calculus_root_findf64(b_math_rootf64, NULL, (real64)0, (real64)2, tolerance, tolerance, 128U, &result) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_numerics_fabsf64((result.value * result.value) - (real64)2) < (real64)8 * tolerance);
  B_MATH_CHECK(blaze_calculus_root_findf64(b_math_rootf64, NULL, (real64)3, (real64)4, tolerance, tolerance, 128U, &result) == BMS_NOT_BRACKETED);
  B_MATH_CHECK(blaze_calculus_integratef64(b_math_cubicf64, NULL, (real64)0, (real64)2, tolerance, tolerance, 14U, &result, workspace, 64U) ==
                   BMS_LIMIT &&
               result.evaluations == 0U);
  coefficients[0] = 1;
  coefficients[1] = 2;
  coefficients[2] = 3;
  coefficients[3] = 4;
  original[0]     = 1;
  original[1]     = 2;
  original[2]     = 3;
  original[3]     = 4;
  B_MATH_CHECK(blaze_polynomial_evaluatef64(coefficients, 4U, (real64)2) == (real64)49);
  B_MATH_CHECK(blaze_polynomial_derivative_evaluatef64(coefficients, 4U, (real64)2) == (real64)62);
  blaze_polynomial_antiderivative_getf64(coefficients, 4U, (real64)0, coefficients);
  blaze_polynomial_derivative_getf64(coefficients, 5U, coefficients);
  B_MATH_CHECK(coefficients[0] == original[0] && coefficients[1] == original[1] && coefficients[2] == original[2] && coefficients[3] == original[3]);
  B_MATH_CHECK(blaze_quaternionf64_axis_angle_make(blaze_vector3f64_make(0, 0, (real64)2), (real64)3.14159265358979323846, &quaternion));
  vector = blaze_quaternionf64_vector_apply(quaternion, blaze_vector3f64_make(1, 0, 0));
  B_MATH_CHECK(blaze_numerics_fabsf64(vector.x + (real64)1) < tolerance && blaze_numerics_fabsf64(vector.y) < tolerance);

  return 0;
}

static int b_math_vector2f_check(void) {
  BVector2f a;
  BVector2f b;
  BVector2f result;

  a = blaze_vector2f_make(1, 1);
  b = blaze_vector2f_make(2, 2);

  result = blaze_vector2f_add(a, b);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);

  result = blaze_vector2f_subtract(b, a);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);

  result = blaze_vector2f_multiply(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);

  result = blaze_vector2f_divide(b, a);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);

  result = blaze_vector2f_add_scalar(a, 2);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);

  result = blaze_vector2f_subtract_scalar(b, 1);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);

  result = blaze_vector2f_multiply_scalar(b, 2);
  B_MATH_CHECK(result.x == 4);
  B_MATH_CHECK(result.y == 4);

  result = blaze_vector2f_divide_scalar(b, 2);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);

  result = blaze_vector2f_min(a, b);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);

  result = blaze_vector2f_max(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);

  result = blaze_vector2f_clamp(a, b, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);

  B_MATH_CHECK(blaze_vector2f_dot(a, b) == 4);
  B_MATH_CHECK(blaze_vector2f_magnitude_squared(a) == 2);

  result = blaze_vector2f_negate(a);
  B_MATH_CHECK(result.x == -1);
  B_MATH_CHECK(result.y == -1);

  b      = blaze_vector2f_make(1, 0);
  result = blaze_vector2f_reflect(a, b);
  B_MATH_CHECK(result.x == -1);
  B_MATH_CHECK(result.y == 1);

  return 0;
}

static int b_math_vector2f32_check(void) {
  BVector2f32 a;
  BVector2f32 b;
  BVector2f32 result;

  a = blaze_vector2f32_make(1, 1);
  b = blaze_vector2f32_make(2, 2);

  result = blaze_vector2f32_add(a, b);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);

  result = blaze_vector2f32_subtract(b, a);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);

  result = blaze_vector2f32_multiply(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);

  result = blaze_vector2f32_divide(b, a);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);

  result = blaze_vector2f32_add_scalar(a, 2);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);

  result = blaze_vector2f32_subtract_scalar(b, 1);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);

  result = blaze_vector2f32_multiply_scalar(b, 2);
  B_MATH_CHECK(result.x == 4);
  B_MATH_CHECK(result.y == 4);

  result = blaze_vector2f32_divide_scalar(b, 2);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);

  result = blaze_vector2f32_min(a, b);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);

  result = blaze_vector2f32_max(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);

  result = blaze_vector2f32_clamp(a, b, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);

  B_MATH_CHECK(blaze_vector2f32_dot(a, b) == 4);
  B_MATH_CHECK(blaze_vector2f32_magnitude_squared(a) == 2);

  result = blaze_vector2f32_negate(a);
  B_MATH_CHECK(result.x == -1);
  B_MATH_CHECK(result.y == -1);

  b      = blaze_vector2f32_make(1, 0);
  result = blaze_vector2f32_reflect(a, b);
  B_MATH_CHECK(result.x == -1);
  B_MATH_CHECK(result.y == 1);

  return 0;
}

static int b_math_vector2f64_check(void) {
  BVector2f64 a;
  BVector2f64 b;
  BVector2f64 result;

  a = blaze_vector2f64_make(1, 1);
  b = blaze_vector2f64_make(2, 2);

  result = blaze_vector2f64_add(a, b);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);

  result = blaze_vector2f64_subtract(b, a);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);

  result = blaze_vector2f64_multiply(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);

  result = blaze_vector2f64_divide(b, a);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);

  result = blaze_vector2f64_add_scalar(a, 2);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);

  result = blaze_vector2f64_subtract_scalar(b, 1);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);

  result = blaze_vector2f64_multiply_scalar(b, 2);
  B_MATH_CHECK(result.x == 4);
  B_MATH_CHECK(result.y == 4);

  result = blaze_vector2f64_divide_scalar(b, 2);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);

  result = blaze_vector2f64_min(a, b);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);

  result = blaze_vector2f64_max(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);

  result = blaze_vector2f64_clamp(a, b, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);

  B_MATH_CHECK(blaze_vector2f64_dot(a, b) == 4);
  B_MATH_CHECK(blaze_vector2f64_magnitude_squared(a) == 2);

  result = blaze_vector2f64_negate(a);
  B_MATH_CHECK(result.x == -1);
  B_MATH_CHECK(result.y == -1);

  b      = blaze_vector2f64_make(1, 0);
  result = blaze_vector2f64_reflect(a, b);
  B_MATH_CHECK(result.x == -1);
  B_MATH_CHECK(result.y == 1);

  return 0;
}

static int b_math_vector2i8_check(void) {
  BVector2i8 a;
  BVector2i8 b;
  BVector2i8 result;

  a = blaze_vector2i8_make(1, 1);
  b = blaze_vector2i8_make(2, 2);

  result = blaze_vector2i8_add(a, b);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);

  result = blaze_vector2i8_subtract(b, a);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);

  result = blaze_vector2i8_multiply(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);

  result = blaze_vector2i8_divide(b, a);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);

  result = blaze_vector2i8_add_scalar(a, 2);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);

  result = blaze_vector2i8_subtract_scalar(b, 1);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);

  result = blaze_vector2i8_multiply_scalar(b, 2);
  B_MATH_CHECK(result.x == 4);
  B_MATH_CHECK(result.y == 4);

  result = blaze_vector2i8_divide_scalar(b, 2);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);

  result = blaze_vector2i8_min(a, b);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);

  result = blaze_vector2i8_max(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);

  result = blaze_vector2i8_clamp(a, b, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);

  B_MATH_CHECK(blaze_vector2i8_dot(a, b) == 4);
  B_MATH_CHECK(blaze_vector2i8_magnitude_squared(a) == 2);

  result = blaze_vector2i8_negate(a);
  B_MATH_CHECK(result.x == -1);
  B_MATH_CHECK(result.y == -1);

  return 0;
}

static int b_math_vector2i16_check(void) {
  BVector2i16 a;
  BVector2i16 b;
  BVector2i16 result;

  a = blaze_vector2i16_make(1, 1);
  b = blaze_vector2i16_make(2, 2);

  result = blaze_vector2i16_add(a, b);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);

  result = blaze_vector2i16_subtract(b, a);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);

  result = blaze_vector2i16_multiply(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);

  result = blaze_vector2i16_divide(b, a);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);

  result = blaze_vector2i16_add_scalar(a, 2);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);

  result = blaze_vector2i16_subtract_scalar(b, 1);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);

  result = blaze_vector2i16_multiply_scalar(b, 2);
  B_MATH_CHECK(result.x == 4);
  B_MATH_CHECK(result.y == 4);

  result = blaze_vector2i16_divide_scalar(b, 2);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);

  result = blaze_vector2i16_min(a, b);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);

  result = blaze_vector2i16_max(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);

  result = blaze_vector2i16_clamp(a, b, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);

  B_MATH_CHECK(blaze_vector2i16_dot(a, b) == 4);
  B_MATH_CHECK(blaze_vector2i16_magnitude_squared(a) == 2);

  result = blaze_vector2i16_negate(a);
  B_MATH_CHECK(result.x == -1);
  B_MATH_CHECK(result.y == -1);

  return 0;
}

static int b_math_vector2i32_check(void) {
  BVector2i32 a;
  BVector2i32 b;
  BVector2i32 result;

  a = blaze_vector2i32_make(1, 1);
  b = blaze_vector2i32_make(2, 2);

  result = blaze_vector2i32_add(a, b);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);

  result = blaze_vector2i32_subtract(b, a);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);

  result = blaze_vector2i32_multiply(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);

  result = blaze_vector2i32_divide(b, a);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);

  result = blaze_vector2i32_add_scalar(a, 2);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);

  result = blaze_vector2i32_subtract_scalar(b, 1);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);

  result = blaze_vector2i32_multiply_scalar(b, 2);
  B_MATH_CHECK(result.x == 4);
  B_MATH_CHECK(result.y == 4);

  result = blaze_vector2i32_divide_scalar(b, 2);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);

  result = blaze_vector2i32_min(a, b);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);

  result = blaze_vector2i32_max(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);

  result = blaze_vector2i32_clamp(a, b, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);

  B_MATH_CHECK(blaze_vector2i32_dot(a, b) == 4);
  B_MATH_CHECK(blaze_vector2i32_magnitude_squared(a) == 2);

  result = blaze_vector2i32_negate(a);
  B_MATH_CHECK(result.x == -1);
  B_MATH_CHECK(result.y == -1);

  return 0;
}

static int b_math_vector2i64_check(void) {
  BVector2i64 a;
  BVector2i64 b;
  BVector2i64 result;

  a = blaze_vector2i64_make(1, 1);
  b = blaze_vector2i64_make(2, 2);

  result = blaze_vector2i64_add(a, b);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);

  result = blaze_vector2i64_subtract(b, a);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);

  result = blaze_vector2i64_multiply(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);

  result = blaze_vector2i64_divide(b, a);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);

  result = blaze_vector2i64_add_scalar(a, 2);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);

  result = blaze_vector2i64_subtract_scalar(b, 1);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);

  result = blaze_vector2i64_multiply_scalar(b, 2);
  B_MATH_CHECK(result.x == 4);
  B_MATH_CHECK(result.y == 4);

  result = blaze_vector2i64_divide_scalar(b, 2);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);

  result = blaze_vector2i64_min(a, b);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);

  result = blaze_vector2i64_max(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);

  result = blaze_vector2i64_clamp(a, b, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);

  B_MATH_CHECK(blaze_vector2i64_dot(a, b) == 4);
  B_MATH_CHECK(blaze_vector2i64_magnitude_squared(a) == 2);

  result = blaze_vector2i64_negate(a);
  B_MATH_CHECK(result.x == -1);
  B_MATH_CHECK(result.y == -1);

  return 0;
}

static int b_math_vector2u8_check(void) {
  BVector2u8 a;
  BVector2u8 b;
  BVector2u8 result;

  a = blaze_vector2u8_make(1, 1);
  b = blaze_vector2u8_make(2, 2);

  result = blaze_vector2u8_add(a, b);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);

  result = blaze_vector2u8_subtract(b, a);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);

  result = blaze_vector2u8_multiply(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);

  result = blaze_vector2u8_divide(b, a);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);

  result = blaze_vector2u8_add_scalar(a, 2);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);

  result = blaze_vector2u8_subtract_scalar(b, 1);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);

  result = blaze_vector2u8_multiply_scalar(b, 2);
  B_MATH_CHECK(result.x == 4);
  B_MATH_CHECK(result.y == 4);

  result = blaze_vector2u8_divide_scalar(b, 2);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);

  result = blaze_vector2u8_min(a, b);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);

  result = blaze_vector2u8_max(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);

  result = blaze_vector2u8_clamp(a, b, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);

  B_MATH_CHECK(blaze_vector2u8_dot(a, b) == 4);
  B_MATH_CHECK(blaze_vector2u8_magnitude_squared(a) == 2);

  return 0;
}

static int b_math_vector2u16_check(void) {
  BVector2u16 a;
  BVector2u16 b;
  BVector2u16 result;

  a = blaze_vector2u16_make(1, 1);
  b = blaze_vector2u16_make(2, 2);

  result = blaze_vector2u16_add(a, b);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);

  result = blaze_vector2u16_subtract(b, a);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);

  result = blaze_vector2u16_multiply(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);

  result = blaze_vector2u16_divide(b, a);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);

  result = blaze_vector2u16_add_scalar(a, 2);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);

  result = blaze_vector2u16_subtract_scalar(b, 1);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);

  result = blaze_vector2u16_multiply_scalar(b, 2);
  B_MATH_CHECK(result.x == 4);
  B_MATH_CHECK(result.y == 4);

  result = blaze_vector2u16_divide_scalar(b, 2);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);

  result = blaze_vector2u16_min(a, b);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);

  result = blaze_vector2u16_max(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);

  result = blaze_vector2u16_clamp(a, b, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);

  B_MATH_CHECK(blaze_vector2u16_dot(a, b) == 4);
  B_MATH_CHECK(blaze_vector2u16_magnitude_squared(a) == 2);

  return 0;
}

static int b_math_vector2u32_check(void) {
  BVector2u32 a;
  BVector2u32 b;
  BVector2u32 result;

  a = blaze_vector2u32_make(1, 1);
  b = blaze_vector2u32_make(2, 2);

  result = blaze_vector2u32_add(a, b);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);

  result = blaze_vector2u32_subtract(b, a);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);

  result = blaze_vector2u32_multiply(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);

  result = blaze_vector2u32_divide(b, a);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);

  result = blaze_vector2u32_add_scalar(a, 2);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);

  result = blaze_vector2u32_subtract_scalar(b, 1);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);

  result = blaze_vector2u32_multiply_scalar(b, 2);
  B_MATH_CHECK(result.x == 4);
  B_MATH_CHECK(result.y == 4);

  result = blaze_vector2u32_divide_scalar(b, 2);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);

  result = blaze_vector2u32_min(a, b);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);

  result = blaze_vector2u32_max(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);

  result = blaze_vector2u32_clamp(a, b, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);

  B_MATH_CHECK(blaze_vector2u32_dot(a, b) == 4);
  B_MATH_CHECK(blaze_vector2u32_magnitude_squared(a) == 2);

  return 0;
}

static int b_math_vector2u64_check(void) {
  BVector2u64 a;
  BVector2u64 b;
  BVector2u64 result;

  a = blaze_vector2u64_make(1, 1);
  b = blaze_vector2u64_make(2, 2);

  result = blaze_vector2u64_add(a, b);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);

  result = blaze_vector2u64_subtract(b, a);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);

  result = blaze_vector2u64_multiply(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);

  result = blaze_vector2u64_divide(b, a);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);

  result = blaze_vector2u64_add_scalar(a, 2);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);

  result = blaze_vector2u64_subtract_scalar(b, 1);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);

  result = blaze_vector2u64_multiply_scalar(b, 2);
  B_MATH_CHECK(result.x == 4);
  B_MATH_CHECK(result.y == 4);

  result = blaze_vector2u64_divide_scalar(b, 2);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);

  result = blaze_vector2u64_min(a, b);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);

  result = blaze_vector2u64_max(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);

  result = blaze_vector2u64_clamp(a, b, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);

  B_MATH_CHECK(blaze_vector2u64_dot(a, b) == 4);
  B_MATH_CHECK(blaze_vector2u64_magnitude_squared(a) == 2);

  return 0;
}

static int b_math_vector3f_check(void) {
  BVector3f a;
  BVector3f b;
  BVector3f result;

  a = blaze_vector3f_make(1, 1, 1);
  b = blaze_vector3f_make(2, 2, 2);

  result = blaze_vector3f_add(a, b);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);
  B_MATH_CHECK(result.z == 3);

  result = blaze_vector3f_subtract(b, a);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);

  result = blaze_vector3f_multiply(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);

  result = blaze_vector3f_divide(b, a);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);

  result = blaze_vector3f_add_scalar(a, 2);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);
  B_MATH_CHECK(result.z == 3);

  result = blaze_vector3f_subtract_scalar(b, 1);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);

  result = blaze_vector3f_multiply_scalar(b, 2);
  B_MATH_CHECK(result.x == 4);
  B_MATH_CHECK(result.y == 4);
  B_MATH_CHECK(result.z == 4);

  result = blaze_vector3f_divide_scalar(b, 2);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);

  result = blaze_vector3f_min(a, b);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);

  result = blaze_vector3f_max(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);

  result = blaze_vector3f_clamp(a, b, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);

  B_MATH_CHECK(blaze_vector3f_dot(a, b) == 6);
  B_MATH_CHECK(blaze_vector3f_magnitude_squared(a) == 3);

  result = blaze_vector3f_negate(a);
  B_MATH_CHECK(result.x == -1);
  B_MATH_CHECK(result.y == -1);
  B_MATH_CHECK(result.z == -1);

  b      = blaze_vector3f_make(1, 0, 0);
  result = blaze_vector3f_reflect(a, b);
  B_MATH_CHECK(result.x == -1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);

  return 0;
}

static int b_math_vector3f32_check(void) {
  BVector3f32 a;
  BVector3f32 b;
  BVector3f32 result;

  a = blaze_vector3f32_make(1, 1, 1);
  b = blaze_vector3f32_make(2, 2, 2);

  result = blaze_vector3f32_add(a, b);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);
  B_MATH_CHECK(result.z == 3);

  result = blaze_vector3f32_subtract(b, a);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);

  result = blaze_vector3f32_multiply(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);

  result = blaze_vector3f32_divide(b, a);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);

  result = blaze_vector3f32_add_scalar(a, 2);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);
  B_MATH_CHECK(result.z == 3);

  result = blaze_vector3f32_subtract_scalar(b, 1);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);

  result = blaze_vector3f32_multiply_scalar(b, 2);
  B_MATH_CHECK(result.x == 4);
  B_MATH_CHECK(result.y == 4);
  B_MATH_CHECK(result.z == 4);

  result = blaze_vector3f32_divide_scalar(b, 2);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);

  result = blaze_vector3f32_min(a, b);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);

  result = blaze_vector3f32_max(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);

  result = blaze_vector3f32_clamp(a, b, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);

  B_MATH_CHECK(blaze_vector3f32_dot(a, b) == 6);
  B_MATH_CHECK(blaze_vector3f32_magnitude_squared(a) == 3);

  result = blaze_vector3f32_negate(a);
  B_MATH_CHECK(result.x == -1);
  B_MATH_CHECK(result.y == -1);
  B_MATH_CHECK(result.z == -1);

  b      = blaze_vector3f32_make(1, 0, 0);
  result = blaze_vector3f32_reflect(a, b);
  B_MATH_CHECK(result.x == -1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);

  return 0;
}

static int b_math_vector3f64_check(void) {
  BVector3f64 a;
  BVector3f64 b;
  BVector3f64 result;

  a = blaze_vector3f64_make(1, 1, 1);
  b = blaze_vector3f64_make(2, 2, 2);

  result = blaze_vector3f64_add(a, b);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);
  B_MATH_CHECK(result.z == 3);

  result = blaze_vector3f64_subtract(b, a);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);

  result = blaze_vector3f64_multiply(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);

  result = blaze_vector3f64_divide(b, a);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);

  result = blaze_vector3f64_add_scalar(a, 2);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);
  B_MATH_CHECK(result.z == 3);

  result = blaze_vector3f64_subtract_scalar(b, 1);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);

  result = blaze_vector3f64_multiply_scalar(b, 2);
  B_MATH_CHECK(result.x == 4);
  B_MATH_CHECK(result.y == 4);
  B_MATH_CHECK(result.z == 4);

  result = blaze_vector3f64_divide_scalar(b, 2);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);

  result = blaze_vector3f64_min(a, b);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);

  result = blaze_vector3f64_max(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);

  result = blaze_vector3f64_clamp(a, b, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);

  B_MATH_CHECK(blaze_vector3f64_dot(a, b) == 6);
  B_MATH_CHECK(blaze_vector3f64_magnitude_squared(a) == 3);

  result = blaze_vector3f64_negate(a);
  B_MATH_CHECK(result.x == -1);
  B_MATH_CHECK(result.y == -1);
  B_MATH_CHECK(result.z == -1);

  b      = blaze_vector3f64_make(1, 0, 0);
  result = blaze_vector3f64_reflect(a, b);
  B_MATH_CHECK(result.x == -1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);

  return 0;
}

static int b_math_vector3i8_check(void) {
  BVector3i8 a;
  BVector3i8 b;
  BVector3i8 result;

  a = blaze_vector3i8_make(1, 1, 1);
  b = blaze_vector3i8_make(2, 2, 2);

  result = blaze_vector3i8_add(a, b);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);
  B_MATH_CHECK(result.z == 3);

  result = blaze_vector3i8_subtract(b, a);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);

  result = blaze_vector3i8_multiply(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);

  result = blaze_vector3i8_divide(b, a);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);

  result = blaze_vector3i8_add_scalar(a, 2);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);
  B_MATH_CHECK(result.z == 3);

  result = blaze_vector3i8_subtract_scalar(b, 1);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);

  result = blaze_vector3i8_multiply_scalar(b, 2);
  B_MATH_CHECK(result.x == 4);
  B_MATH_CHECK(result.y == 4);
  B_MATH_CHECK(result.z == 4);

  result = blaze_vector3i8_divide_scalar(b, 2);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);

  result = blaze_vector3i8_min(a, b);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);

  result = blaze_vector3i8_max(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);

  result = blaze_vector3i8_clamp(a, b, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);

  B_MATH_CHECK(blaze_vector3i8_dot(a, b) == 6);
  B_MATH_CHECK(blaze_vector3i8_magnitude_squared(a) == 3);

  result = blaze_vector3i8_negate(a);
  B_MATH_CHECK(result.x == -1);
  B_MATH_CHECK(result.y == -1);
  B_MATH_CHECK(result.z == -1);

  return 0;
}

static int b_math_vector3i16_check(void) {
  BVector3i16 a;
  BVector3i16 b;
  BVector3i16 result;

  a = blaze_vector3i16_make(1, 1, 1);
  b = blaze_vector3i16_make(2, 2, 2);

  result = blaze_vector3i16_add(a, b);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);
  B_MATH_CHECK(result.z == 3);

  result = blaze_vector3i16_subtract(b, a);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);

  result = blaze_vector3i16_multiply(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);

  result = blaze_vector3i16_divide(b, a);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);

  result = blaze_vector3i16_add_scalar(a, 2);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);
  B_MATH_CHECK(result.z == 3);

  result = blaze_vector3i16_subtract_scalar(b, 1);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);

  result = blaze_vector3i16_multiply_scalar(b, 2);
  B_MATH_CHECK(result.x == 4);
  B_MATH_CHECK(result.y == 4);
  B_MATH_CHECK(result.z == 4);

  result = blaze_vector3i16_divide_scalar(b, 2);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);

  result = blaze_vector3i16_min(a, b);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);

  result = blaze_vector3i16_max(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);

  result = blaze_vector3i16_clamp(a, b, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);

  B_MATH_CHECK(blaze_vector3i16_dot(a, b) == 6);
  B_MATH_CHECK(blaze_vector3i16_magnitude_squared(a) == 3);

  result = blaze_vector3i16_negate(a);
  B_MATH_CHECK(result.x == -1);
  B_MATH_CHECK(result.y == -1);
  B_MATH_CHECK(result.z == -1);

  return 0;
}

static int b_math_vector3i32_check(void) {
  BVector3i32 a;
  BVector3i32 b;
  BVector3i32 result;

  a = blaze_vector3i32_make(1, 1, 1);
  b = blaze_vector3i32_make(2, 2, 2);

  result = blaze_vector3i32_add(a, b);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);
  B_MATH_CHECK(result.z == 3);

  result = blaze_vector3i32_subtract(b, a);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);

  result = blaze_vector3i32_multiply(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);

  result = blaze_vector3i32_divide(b, a);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);

  result = blaze_vector3i32_add_scalar(a, 2);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);
  B_MATH_CHECK(result.z == 3);

  result = blaze_vector3i32_subtract_scalar(b, 1);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);

  result = blaze_vector3i32_multiply_scalar(b, 2);
  B_MATH_CHECK(result.x == 4);
  B_MATH_CHECK(result.y == 4);
  B_MATH_CHECK(result.z == 4);

  result = blaze_vector3i32_divide_scalar(b, 2);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);

  result = blaze_vector3i32_min(a, b);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);

  result = blaze_vector3i32_max(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);

  result = blaze_vector3i32_clamp(a, b, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);

  B_MATH_CHECK(blaze_vector3i32_dot(a, b) == 6);
  B_MATH_CHECK(blaze_vector3i32_magnitude_squared(a) == 3);

  result = blaze_vector3i32_negate(a);
  B_MATH_CHECK(result.x == -1);
  B_MATH_CHECK(result.y == -1);
  B_MATH_CHECK(result.z == -1);

  return 0;
}

static int b_math_vector3i64_check(void) {
  BVector3i64 a;
  BVector3i64 b;
  BVector3i64 result;

  a = blaze_vector3i64_make(1, 1, 1);
  b = blaze_vector3i64_make(2, 2, 2);

  result = blaze_vector3i64_add(a, b);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);
  B_MATH_CHECK(result.z == 3);

  result = blaze_vector3i64_subtract(b, a);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);

  result = blaze_vector3i64_multiply(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);

  result = blaze_vector3i64_divide(b, a);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);

  result = blaze_vector3i64_add_scalar(a, 2);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);
  B_MATH_CHECK(result.z == 3);

  result = blaze_vector3i64_subtract_scalar(b, 1);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);

  result = blaze_vector3i64_multiply_scalar(b, 2);
  B_MATH_CHECK(result.x == 4);
  B_MATH_CHECK(result.y == 4);
  B_MATH_CHECK(result.z == 4);

  result = blaze_vector3i64_divide_scalar(b, 2);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);

  result = blaze_vector3i64_min(a, b);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);

  result = blaze_vector3i64_max(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);

  result = blaze_vector3i64_clamp(a, b, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);

  B_MATH_CHECK(blaze_vector3i64_dot(a, b) == 6);
  B_MATH_CHECK(blaze_vector3i64_magnitude_squared(a) == 3);

  result = blaze_vector3i64_negate(a);
  B_MATH_CHECK(result.x == -1);
  B_MATH_CHECK(result.y == -1);
  B_MATH_CHECK(result.z == -1);

  return 0;
}

static int b_math_vector3u8_check(void) {
  BVector3u8 a;
  BVector3u8 b;
  BVector3u8 result;

  a = blaze_vector3u8_make(1, 1, 1);
  b = blaze_vector3u8_make(2, 2, 2);

  result = blaze_vector3u8_add(a, b);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);
  B_MATH_CHECK(result.z == 3);

  result = blaze_vector3u8_subtract(b, a);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);

  result = blaze_vector3u8_multiply(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);

  result = blaze_vector3u8_divide(b, a);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);

  result = blaze_vector3u8_add_scalar(a, 2);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);
  B_MATH_CHECK(result.z == 3);

  result = blaze_vector3u8_subtract_scalar(b, 1);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);

  result = blaze_vector3u8_multiply_scalar(b, 2);
  B_MATH_CHECK(result.x == 4);
  B_MATH_CHECK(result.y == 4);
  B_MATH_CHECK(result.z == 4);

  result = blaze_vector3u8_divide_scalar(b, 2);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);

  result = blaze_vector3u8_min(a, b);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);

  result = blaze_vector3u8_max(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);

  result = blaze_vector3u8_clamp(a, b, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);

  B_MATH_CHECK(blaze_vector3u8_dot(a, b) == 6);
  B_MATH_CHECK(blaze_vector3u8_magnitude_squared(a) == 3);

  return 0;
}

static int b_math_vector3u16_check(void) {
  BVector3u16 a;
  BVector3u16 b;
  BVector3u16 result;

  a = blaze_vector3u16_make(1, 1, 1);
  b = blaze_vector3u16_make(2, 2, 2);

  result = blaze_vector3u16_add(a, b);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);
  B_MATH_CHECK(result.z == 3);

  result = blaze_vector3u16_subtract(b, a);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);

  result = blaze_vector3u16_multiply(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);

  result = blaze_vector3u16_divide(b, a);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);

  result = blaze_vector3u16_add_scalar(a, 2);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);
  B_MATH_CHECK(result.z == 3);

  result = blaze_vector3u16_subtract_scalar(b, 1);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);

  result = blaze_vector3u16_multiply_scalar(b, 2);
  B_MATH_CHECK(result.x == 4);
  B_MATH_CHECK(result.y == 4);
  B_MATH_CHECK(result.z == 4);

  result = blaze_vector3u16_divide_scalar(b, 2);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);

  result = blaze_vector3u16_min(a, b);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);

  result = blaze_vector3u16_max(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);

  result = blaze_vector3u16_clamp(a, b, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);

  B_MATH_CHECK(blaze_vector3u16_dot(a, b) == 6);
  B_MATH_CHECK(blaze_vector3u16_magnitude_squared(a) == 3);

  return 0;
}

static int b_math_vector3u32_check(void) {
  BVector3u32 a;
  BVector3u32 b;
  BVector3u32 result;

  a = blaze_vector3u32_make(1, 1, 1);
  b = blaze_vector3u32_make(2, 2, 2);

  result = blaze_vector3u32_add(a, b);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);
  B_MATH_CHECK(result.z == 3);

  result = blaze_vector3u32_subtract(b, a);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);

  result = blaze_vector3u32_multiply(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);

  result = blaze_vector3u32_divide(b, a);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);

  result = blaze_vector3u32_add_scalar(a, 2);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);
  B_MATH_CHECK(result.z == 3);

  result = blaze_vector3u32_subtract_scalar(b, 1);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);

  result = blaze_vector3u32_multiply_scalar(b, 2);
  B_MATH_CHECK(result.x == 4);
  B_MATH_CHECK(result.y == 4);
  B_MATH_CHECK(result.z == 4);

  result = blaze_vector3u32_divide_scalar(b, 2);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);

  result = blaze_vector3u32_min(a, b);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);

  result = blaze_vector3u32_max(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);

  result = blaze_vector3u32_clamp(a, b, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);

  B_MATH_CHECK(blaze_vector3u32_dot(a, b) == 6);
  B_MATH_CHECK(blaze_vector3u32_magnitude_squared(a) == 3);

  return 0;
}

static int b_math_vector3u64_check(void) {
  BVector3u64 a;
  BVector3u64 b;
  BVector3u64 result;

  a = blaze_vector3u64_make(1, 1, 1);
  b = blaze_vector3u64_make(2, 2, 2);

  result = blaze_vector3u64_add(a, b);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);
  B_MATH_CHECK(result.z == 3);

  result = blaze_vector3u64_subtract(b, a);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);

  result = blaze_vector3u64_multiply(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);

  result = blaze_vector3u64_divide(b, a);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);

  result = blaze_vector3u64_add_scalar(a, 2);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);
  B_MATH_CHECK(result.z == 3);

  result = blaze_vector3u64_subtract_scalar(b, 1);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);

  result = blaze_vector3u64_multiply_scalar(b, 2);
  B_MATH_CHECK(result.x == 4);
  B_MATH_CHECK(result.y == 4);
  B_MATH_CHECK(result.z == 4);

  result = blaze_vector3u64_divide_scalar(b, 2);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);

  result = blaze_vector3u64_min(a, b);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);

  result = blaze_vector3u64_max(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);

  result = blaze_vector3u64_clamp(a, b, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);

  B_MATH_CHECK(blaze_vector3u64_dot(a, b) == 6);
  B_MATH_CHECK(blaze_vector3u64_magnitude_squared(a) == 3);

  return 0;
}

static int b_math_vector4f_check(void) {
  BVector4f a;
  BVector4f b;
  BVector4f result;

  a = blaze_vector4f_make(1, 1, 1, 1);
  b = blaze_vector4f_make(2, 2, 2, 2);

  result = blaze_vector4f_add(a, b);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);
  B_MATH_CHECK(result.z == 3);
  B_MATH_CHECK(result.w == 3);

  result = blaze_vector4f_subtract(b, a);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);
  B_MATH_CHECK(result.w == 1);

  result = blaze_vector4f_multiply(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);
  B_MATH_CHECK(result.w == 2);

  result = blaze_vector4f_divide(b, a);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);
  B_MATH_CHECK(result.w == 2);

  result = blaze_vector4f_add_scalar(a, 2);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);
  B_MATH_CHECK(result.z == 3);
  B_MATH_CHECK(result.w == 3);

  result = blaze_vector4f_subtract_scalar(b, 1);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);
  B_MATH_CHECK(result.w == 1);

  result = blaze_vector4f_multiply_scalar(b, 2);
  B_MATH_CHECK(result.x == 4);
  B_MATH_CHECK(result.y == 4);
  B_MATH_CHECK(result.z == 4);
  B_MATH_CHECK(result.w == 4);

  result = blaze_vector4f_divide_scalar(b, 2);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);
  B_MATH_CHECK(result.w == 1);

  result = blaze_vector4f_min(a, b);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);
  B_MATH_CHECK(result.w == 1);

  result = blaze_vector4f_max(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);
  B_MATH_CHECK(result.w == 2);

  result = blaze_vector4f_clamp(a, b, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);
  B_MATH_CHECK(result.w == 2);

  B_MATH_CHECK(blaze_vector4f_dot(a, b) == 8);
  B_MATH_CHECK(blaze_vector4f_magnitude_squared(a) == 4);

  result = blaze_vector4f_negate(a);
  B_MATH_CHECK(result.x == -1);
  B_MATH_CHECK(result.y == -1);
  B_MATH_CHECK(result.z == -1);
  B_MATH_CHECK(result.w == -1);

  b      = blaze_vector4f_make(1, 0, 0, 0);
  result = blaze_vector4f_reflect(a, b);
  B_MATH_CHECK(result.x == -1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);
  B_MATH_CHECK(result.w == 1);

  return 0;
}

static int b_math_vector4f32_check(void) {
  BVector4f32 a;
  BVector4f32 b;
  BVector4f32 result;

  a = blaze_vector4f32_make(1, 1, 1, 1);
  b = blaze_vector4f32_make(2, 2, 2, 2);

  result = blaze_vector4f32_add(a, b);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);
  B_MATH_CHECK(result.z == 3);
  B_MATH_CHECK(result.w == 3);

  result = blaze_vector4f32_subtract(b, a);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);
  B_MATH_CHECK(result.w == 1);

  result = blaze_vector4f32_multiply(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);
  B_MATH_CHECK(result.w == 2);

  result = blaze_vector4f32_divide(b, a);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);
  B_MATH_CHECK(result.w == 2);

  result = blaze_vector4f32_add_scalar(a, 2);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);
  B_MATH_CHECK(result.z == 3);
  B_MATH_CHECK(result.w == 3);

  result = blaze_vector4f32_subtract_scalar(b, 1);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);
  B_MATH_CHECK(result.w == 1);

  result = blaze_vector4f32_multiply_scalar(b, 2);
  B_MATH_CHECK(result.x == 4);
  B_MATH_CHECK(result.y == 4);
  B_MATH_CHECK(result.z == 4);
  B_MATH_CHECK(result.w == 4);

  result = blaze_vector4f32_divide_scalar(b, 2);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);
  B_MATH_CHECK(result.w == 1);

  result = blaze_vector4f32_min(a, b);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);
  B_MATH_CHECK(result.w == 1);

  result = blaze_vector4f32_max(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);
  B_MATH_CHECK(result.w == 2);

  result = blaze_vector4f32_clamp(a, b, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);
  B_MATH_CHECK(result.w == 2);

  B_MATH_CHECK(blaze_vector4f32_dot(a, b) == 8);
  B_MATH_CHECK(blaze_vector4f32_magnitude_squared(a) == 4);

  result = blaze_vector4f32_negate(a);
  B_MATH_CHECK(result.x == -1);
  B_MATH_CHECK(result.y == -1);
  B_MATH_CHECK(result.z == -1);
  B_MATH_CHECK(result.w == -1);

  b      = blaze_vector4f32_make(1, 0, 0, 0);
  result = blaze_vector4f32_reflect(a, b);
  B_MATH_CHECK(result.x == -1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);
  B_MATH_CHECK(result.w == 1);

  return 0;
}

static int b_math_vector4f64_check(void) {
  BVector4f64 a;
  BVector4f64 b;
  BVector4f64 result;

  a = blaze_vector4f64_make(1, 1, 1, 1);
  b = blaze_vector4f64_make(2, 2, 2, 2);

  result = blaze_vector4f64_add(a, b);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);
  B_MATH_CHECK(result.z == 3);
  B_MATH_CHECK(result.w == 3);

  result = blaze_vector4f64_subtract(b, a);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);
  B_MATH_CHECK(result.w == 1);

  result = blaze_vector4f64_multiply(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);
  B_MATH_CHECK(result.w == 2);

  result = blaze_vector4f64_divide(b, a);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);
  B_MATH_CHECK(result.w == 2);

  result = blaze_vector4f64_add_scalar(a, 2);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);
  B_MATH_CHECK(result.z == 3);
  B_MATH_CHECK(result.w == 3);

  result = blaze_vector4f64_subtract_scalar(b, 1);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);
  B_MATH_CHECK(result.w == 1);

  result = blaze_vector4f64_multiply_scalar(b, 2);
  B_MATH_CHECK(result.x == 4);
  B_MATH_CHECK(result.y == 4);
  B_MATH_CHECK(result.z == 4);
  B_MATH_CHECK(result.w == 4);

  result = blaze_vector4f64_divide_scalar(b, 2);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);
  B_MATH_CHECK(result.w == 1);

  result = blaze_vector4f64_min(a, b);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);
  B_MATH_CHECK(result.w == 1);

  result = blaze_vector4f64_max(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);
  B_MATH_CHECK(result.w == 2);

  result = blaze_vector4f64_clamp(a, b, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);
  B_MATH_CHECK(result.w == 2);

  B_MATH_CHECK(blaze_vector4f64_dot(a, b) == 8);
  B_MATH_CHECK(blaze_vector4f64_magnitude_squared(a) == 4);

  result = blaze_vector4f64_negate(a);
  B_MATH_CHECK(result.x == -1);
  B_MATH_CHECK(result.y == -1);
  B_MATH_CHECK(result.z == -1);
  B_MATH_CHECK(result.w == -1);

  b      = blaze_vector4f64_make(1, 0, 0, 0);
  result = blaze_vector4f64_reflect(a, b);
  B_MATH_CHECK(result.x == -1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);
  B_MATH_CHECK(result.w == 1);

  return 0;
}

static int b_math_vector4i8_check(void) {
  BVector4i8 a;
  BVector4i8 b;
  BVector4i8 result;

  a = blaze_vector4i8_make(1, 1, 1, 1);
  b = blaze_vector4i8_make(2, 2, 2, 2);

  result = blaze_vector4i8_add(a, b);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);
  B_MATH_CHECK(result.z == 3);
  B_MATH_CHECK(result.w == 3);

  result = blaze_vector4i8_subtract(b, a);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);
  B_MATH_CHECK(result.w == 1);

  result = blaze_vector4i8_multiply(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);
  B_MATH_CHECK(result.w == 2);

  result = blaze_vector4i8_divide(b, a);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);
  B_MATH_CHECK(result.w == 2);

  result = blaze_vector4i8_add_scalar(a, 2);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);
  B_MATH_CHECK(result.z == 3);
  B_MATH_CHECK(result.w == 3);

  result = blaze_vector4i8_subtract_scalar(b, 1);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);
  B_MATH_CHECK(result.w == 1);

  result = blaze_vector4i8_multiply_scalar(b, 2);
  B_MATH_CHECK(result.x == 4);
  B_MATH_CHECK(result.y == 4);
  B_MATH_CHECK(result.z == 4);
  B_MATH_CHECK(result.w == 4);

  result = blaze_vector4i8_divide_scalar(b, 2);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);
  B_MATH_CHECK(result.w == 1);

  result = blaze_vector4i8_min(a, b);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);
  B_MATH_CHECK(result.w == 1);

  result = blaze_vector4i8_max(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);
  B_MATH_CHECK(result.w == 2);

  result = blaze_vector4i8_clamp(a, b, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);
  B_MATH_CHECK(result.w == 2);

  B_MATH_CHECK(blaze_vector4i8_dot(a, b) == 8);
  B_MATH_CHECK(blaze_vector4i8_magnitude_squared(a) == 4);

  result = blaze_vector4i8_negate(a);
  B_MATH_CHECK(result.x == -1);
  B_MATH_CHECK(result.y == -1);
  B_MATH_CHECK(result.z == -1);
  B_MATH_CHECK(result.w == -1);

  return 0;
}

static int b_math_vector4i16_check(void) {
  BVector4i16 a;
  BVector4i16 b;
  BVector4i16 result;

  a = blaze_vector4i16_make(1, 1, 1, 1);
  b = blaze_vector4i16_make(2, 2, 2, 2);

  result = blaze_vector4i16_add(a, b);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);
  B_MATH_CHECK(result.z == 3);
  B_MATH_CHECK(result.w == 3);

  result = blaze_vector4i16_subtract(b, a);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);
  B_MATH_CHECK(result.w == 1);

  result = blaze_vector4i16_multiply(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);
  B_MATH_CHECK(result.w == 2);

  result = blaze_vector4i16_divide(b, a);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);
  B_MATH_CHECK(result.w == 2);

  result = blaze_vector4i16_add_scalar(a, 2);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);
  B_MATH_CHECK(result.z == 3);
  B_MATH_CHECK(result.w == 3);

  result = blaze_vector4i16_subtract_scalar(b, 1);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);
  B_MATH_CHECK(result.w == 1);

  result = blaze_vector4i16_multiply_scalar(b, 2);
  B_MATH_CHECK(result.x == 4);
  B_MATH_CHECK(result.y == 4);
  B_MATH_CHECK(result.z == 4);
  B_MATH_CHECK(result.w == 4);

  result = blaze_vector4i16_divide_scalar(b, 2);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);
  B_MATH_CHECK(result.w == 1);

  result = blaze_vector4i16_min(a, b);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);
  B_MATH_CHECK(result.w == 1);

  result = blaze_vector4i16_max(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);
  B_MATH_CHECK(result.w == 2);

  result = blaze_vector4i16_clamp(a, b, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);
  B_MATH_CHECK(result.w == 2);

  B_MATH_CHECK(blaze_vector4i16_dot(a, b) == 8);
  B_MATH_CHECK(blaze_vector4i16_magnitude_squared(a) == 4);

  result = blaze_vector4i16_negate(a);
  B_MATH_CHECK(result.x == -1);
  B_MATH_CHECK(result.y == -1);
  B_MATH_CHECK(result.z == -1);
  B_MATH_CHECK(result.w == -1);

  return 0;
}

static int b_math_vector4i32_check(void) {
  BVector4i32 a;
  BVector4i32 b;
  BVector4i32 result;

  a = blaze_vector4i32_make(1, 1, 1, 1);
  b = blaze_vector4i32_make(2, 2, 2, 2);

  result = blaze_vector4i32_add(a, b);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);
  B_MATH_CHECK(result.z == 3);
  B_MATH_CHECK(result.w == 3);

  result = blaze_vector4i32_subtract(b, a);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);
  B_MATH_CHECK(result.w == 1);

  result = blaze_vector4i32_multiply(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);
  B_MATH_CHECK(result.w == 2);

  result = blaze_vector4i32_divide(b, a);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);
  B_MATH_CHECK(result.w == 2);

  result = blaze_vector4i32_add_scalar(a, 2);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);
  B_MATH_CHECK(result.z == 3);
  B_MATH_CHECK(result.w == 3);

  result = blaze_vector4i32_subtract_scalar(b, 1);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);
  B_MATH_CHECK(result.w == 1);

  result = blaze_vector4i32_multiply_scalar(b, 2);
  B_MATH_CHECK(result.x == 4);
  B_MATH_CHECK(result.y == 4);
  B_MATH_CHECK(result.z == 4);
  B_MATH_CHECK(result.w == 4);

  result = blaze_vector4i32_divide_scalar(b, 2);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);
  B_MATH_CHECK(result.w == 1);

  result = blaze_vector4i32_min(a, b);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);
  B_MATH_CHECK(result.w == 1);

  result = blaze_vector4i32_max(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);
  B_MATH_CHECK(result.w == 2);

  result = blaze_vector4i32_clamp(a, b, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);
  B_MATH_CHECK(result.w == 2);

  B_MATH_CHECK(blaze_vector4i32_dot(a, b) == 8);
  B_MATH_CHECK(blaze_vector4i32_magnitude_squared(a) == 4);

  result = blaze_vector4i32_negate(a);
  B_MATH_CHECK(result.x == -1);
  B_MATH_CHECK(result.y == -1);
  B_MATH_CHECK(result.z == -1);
  B_MATH_CHECK(result.w == -1);

  return 0;
}

static int b_math_vector4i64_check(void) {
  BVector4i64 a;
  BVector4i64 b;
  BVector4i64 result;

  a = blaze_vector4i64_make(1, 1, 1, 1);
  b = blaze_vector4i64_make(2, 2, 2, 2);

  result = blaze_vector4i64_add(a, b);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);
  B_MATH_CHECK(result.z == 3);
  B_MATH_CHECK(result.w == 3);

  result = blaze_vector4i64_subtract(b, a);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);
  B_MATH_CHECK(result.w == 1);

  result = blaze_vector4i64_multiply(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);
  B_MATH_CHECK(result.w == 2);

  result = blaze_vector4i64_divide(b, a);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);
  B_MATH_CHECK(result.w == 2);

  result = blaze_vector4i64_add_scalar(a, 2);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);
  B_MATH_CHECK(result.z == 3);
  B_MATH_CHECK(result.w == 3);

  result = blaze_vector4i64_subtract_scalar(b, 1);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);
  B_MATH_CHECK(result.w == 1);

  result = blaze_vector4i64_multiply_scalar(b, 2);
  B_MATH_CHECK(result.x == 4);
  B_MATH_CHECK(result.y == 4);
  B_MATH_CHECK(result.z == 4);
  B_MATH_CHECK(result.w == 4);

  result = blaze_vector4i64_divide_scalar(b, 2);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);
  B_MATH_CHECK(result.w == 1);

  result = blaze_vector4i64_min(a, b);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);
  B_MATH_CHECK(result.w == 1);

  result = blaze_vector4i64_max(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);
  B_MATH_CHECK(result.w == 2);

  result = blaze_vector4i64_clamp(a, b, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);
  B_MATH_CHECK(result.w == 2);

  B_MATH_CHECK(blaze_vector4i64_dot(a, b) == 8);
  B_MATH_CHECK(blaze_vector4i64_magnitude_squared(a) == 4);

  result = blaze_vector4i64_negate(a);
  B_MATH_CHECK(result.x == -1);
  B_MATH_CHECK(result.y == -1);
  B_MATH_CHECK(result.z == -1);
  B_MATH_CHECK(result.w == -1);

  return 0;
}

static int b_math_vector4u8_check(void) {
  BVector4u8 a;
  BVector4u8 b;
  BVector4u8 result;

  a = blaze_vector4u8_make(1, 1, 1, 1);
  b = blaze_vector4u8_make(2, 2, 2, 2);

  result = blaze_vector4u8_add(a, b);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);
  B_MATH_CHECK(result.z == 3);
  B_MATH_CHECK(result.w == 3);

  result = blaze_vector4u8_subtract(b, a);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);
  B_MATH_CHECK(result.w == 1);

  result = blaze_vector4u8_multiply(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);
  B_MATH_CHECK(result.w == 2);

  result = blaze_vector4u8_divide(b, a);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);
  B_MATH_CHECK(result.w == 2);

  result = blaze_vector4u8_add_scalar(a, 2);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);
  B_MATH_CHECK(result.z == 3);
  B_MATH_CHECK(result.w == 3);

  result = blaze_vector4u8_subtract_scalar(b, 1);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);
  B_MATH_CHECK(result.w == 1);

  result = blaze_vector4u8_multiply_scalar(b, 2);
  B_MATH_CHECK(result.x == 4);
  B_MATH_CHECK(result.y == 4);
  B_MATH_CHECK(result.z == 4);
  B_MATH_CHECK(result.w == 4);

  result = blaze_vector4u8_divide_scalar(b, 2);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);
  B_MATH_CHECK(result.w == 1);

  result = blaze_vector4u8_min(a, b);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);
  B_MATH_CHECK(result.w == 1);

  result = blaze_vector4u8_max(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);
  B_MATH_CHECK(result.w == 2);

  result = blaze_vector4u8_clamp(a, b, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);
  B_MATH_CHECK(result.w == 2);

  B_MATH_CHECK(blaze_vector4u8_dot(a, b) == 8);
  B_MATH_CHECK(blaze_vector4u8_magnitude_squared(a) == 4);

  a      = blaze_vector4u8_make(UINT8_MAX_VAL, UINT8_MAX_VAL, UINT8_MAX_VAL, UINT8_MAX_VAL);
  result = blaze_vector4u8_multiply(a, a);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);
  B_MATH_CHECK(result.w == 1);

  return 0;
}

static int b_math_vector4u16_check(void) {
  BVector4u16 a;
  BVector4u16 b;
  BVector4u16 result;

  a = blaze_vector4u16_make(1, 1, 1, 1);
  b = blaze_vector4u16_make(2, 2, 2, 2);

  result = blaze_vector4u16_add(a, b);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);
  B_MATH_CHECK(result.z == 3);
  B_MATH_CHECK(result.w == 3);

  result = blaze_vector4u16_subtract(b, a);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);
  B_MATH_CHECK(result.w == 1);

  result = blaze_vector4u16_multiply(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);
  B_MATH_CHECK(result.w == 2);

  result = blaze_vector4u16_divide(b, a);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);
  B_MATH_CHECK(result.w == 2);

  result = blaze_vector4u16_add_scalar(a, 2);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);
  B_MATH_CHECK(result.z == 3);
  B_MATH_CHECK(result.w == 3);

  result = blaze_vector4u16_subtract_scalar(b, 1);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);
  B_MATH_CHECK(result.w == 1);

  result = blaze_vector4u16_multiply_scalar(b, 2);
  B_MATH_CHECK(result.x == 4);
  B_MATH_CHECK(result.y == 4);
  B_MATH_CHECK(result.z == 4);
  B_MATH_CHECK(result.w == 4);

  result = blaze_vector4u16_divide_scalar(b, 2);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);
  B_MATH_CHECK(result.w == 1);

  result = blaze_vector4u16_min(a, b);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);
  B_MATH_CHECK(result.w == 1);

  result = blaze_vector4u16_max(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);
  B_MATH_CHECK(result.w == 2);

  result = blaze_vector4u16_clamp(a, b, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);
  B_MATH_CHECK(result.w == 2);

  B_MATH_CHECK(blaze_vector4u16_dot(a, b) == 8);
  B_MATH_CHECK(blaze_vector4u16_magnitude_squared(a) == 4);

  a      = blaze_vector4u16_make(UINT16_MAX_VAL, UINT16_MAX_VAL, UINT16_MAX_VAL, UINT16_MAX_VAL);
  result = blaze_vector4u16_multiply(a, a);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);
  B_MATH_CHECK(result.w == 1);

  return 0;
}

static int b_math_vector4u32_check(void) {
  BVector4u32 a;
  BVector4u32 b;
  BVector4u32 result;

  a = blaze_vector4u32_make(1, 1, 1, 1);
  b = blaze_vector4u32_make(2, 2, 2, 2);

  result = blaze_vector4u32_add(a, b);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);
  B_MATH_CHECK(result.z == 3);
  B_MATH_CHECK(result.w == 3);

  result = blaze_vector4u32_subtract(b, a);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);
  B_MATH_CHECK(result.w == 1);

  result = blaze_vector4u32_multiply(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);
  B_MATH_CHECK(result.w == 2);

  result = blaze_vector4u32_divide(b, a);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);
  B_MATH_CHECK(result.w == 2);

  result = blaze_vector4u32_add_scalar(a, 2);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);
  B_MATH_CHECK(result.z == 3);
  B_MATH_CHECK(result.w == 3);

  result = blaze_vector4u32_subtract_scalar(b, 1);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);
  B_MATH_CHECK(result.w == 1);

  result = blaze_vector4u32_multiply_scalar(b, 2);
  B_MATH_CHECK(result.x == 4);
  B_MATH_CHECK(result.y == 4);
  B_MATH_CHECK(result.z == 4);
  B_MATH_CHECK(result.w == 4);

  result = blaze_vector4u32_divide_scalar(b, 2);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);
  B_MATH_CHECK(result.w == 1);

  result = blaze_vector4u32_min(a, b);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);
  B_MATH_CHECK(result.w == 1);

  result = blaze_vector4u32_max(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);
  B_MATH_CHECK(result.w == 2);

  result = blaze_vector4u32_clamp(a, b, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);
  B_MATH_CHECK(result.w == 2);

  B_MATH_CHECK(blaze_vector4u32_dot(a, b) == 8);
  B_MATH_CHECK(blaze_vector4u32_magnitude_squared(a) == 4);

  a      = blaze_vector4u32_make(UINT32_MAX_VAL, UINT32_MAX_VAL, UINT32_MAX_VAL, UINT32_MAX_VAL);
  result = blaze_vector4u32_multiply(a, a);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);
  B_MATH_CHECK(result.w == 1);

  return 0;
}

static int b_math_vector4u64_check(void) {
  BVector4u64 a;
  BVector4u64 b;
  BVector4u64 result;

  a = blaze_vector4u64_make(1, 1, 1, 1);
  b = blaze_vector4u64_make(2, 2, 2, 2);

  result = blaze_vector4u64_add(a, b);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);
  B_MATH_CHECK(result.z == 3);
  B_MATH_CHECK(result.w == 3);

  result = blaze_vector4u64_subtract(b, a);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);
  B_MATH_CHECK(result.w == 1);

  result = blaze_vector4u64_multiply(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);
  B_MATH_CHECK(result.w == 2);

  result = blaze_vector4u64_divide(b, a);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);
  B_MATH_CHECK(result.w == 2);

  result = blaze_vector4u64_add_scalar(a, 2);
  B_MATH_CHECK(result.x == 3);
  B_MATH_CHECK(result.y == 3);
  B_MATH_CHECK(result.z == 3);
  B_MATH_CHECK(result.w == 3);

  result = blaze_vector4u64_subtract_scalar(b, 1);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);
  B_MATH_CHECK(result.w == 1);

  result = blaze_vector4u64_multiply_scalar(b, 2);
  B_MATH_CHECK(result.x == 4);
  B_MATH_CHECK(result.y == 4);
  B_MATH_CHECK(result.z == 4);
  B_MATH_CHECK(result.w == 4);

  result = blaze_vector4u64_divide_scalar(b, 2);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);
  B_MATH_CHECK(result.w == 1);

  result = blaze_vector4u64_min(a, b);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);
  B_MATH_CHECK(result.w == 1);

  result = blaze_vector4u64_max(a, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);
  B_MATH_CHECK(result.w == 2);

  result = blaze_vector4u64_clamp(a, b, b);
  B_MATH_CHECK(result.x == 2);
  B_MATH_CHECK(result.y == 2);
  B_MATH_CHECK(result.z == 2);
  B_MATH_CHECK(result.w == 2);

  B_MATH_CHECK(blaze_vector4u64_dot(a, b) == 8);
  B_MATH_CHECK(blaze_vector4u64_magnitude_squared(a) == 4);

  a      = blaze_vector4u64_make(UINT64_MAX_VAL, UINT64_MAX_VAL, UINT64_MAX_VAL, UINT64_MAX_VAL);
  result = blaze_vector4u64_multiply(a, a);
  B_MATH_CHECK(result.x == 1);
  B_MATH_CHECK(result.y == 1);
  B_MATH_CHECK(result.z == 1);
  B_MATH_CHECK(result.w == 1);

  return 0;
}

static f_real b_math_constantf(f_real x, const void *context) {
  (void)x;
  (void)context;

  return 1;
}

static int b_math_subnormalf_check(void) {
  f_real             tiny;
  BCalculusResultf   result;
  BCalculusIntervalf workspace[1];

  tiny = F_REAL_MIN * F_REAL_EPSILON;
  B_MATH_CHECK(tiny > 0);
  B_MATH_CHECK(blaze_numerics_midpoint(tiny, tiny * 3) == tiny * 2);
  B_MATH_CHECK(blaze_numerics_midpoint(-tiny, tiny * 3) == tiny);
  B_MATH_CHECK(blaze_calculus_integrate(b_math_constantf, NULL, tiny, tiny * 3, tiny, 0, 15U, &result, workspace, 1U) == BMS_SUCCESS);
  B_MATH_CHECK(result.value == tiny * 2 && result.evaluations == 15U);

  return 0;
}

static real32 b_math_constantf32(real32 x, const void *context) {
  (void)x;
  (void)context;

  return 1;
}

static int b_math_subnormalf32_check(void) {
  real32               tiny;
  BCalculusResultf32   result;
  BCalculusIntervalf32 workspace[1];

  tiny = REAL32_MIN_VAL * REAL32_EPSILON;
  B_MATH_CHECK(tiny > 0);
  B_MATH_CHECK(blaze_numerics_midpointf32(tiny, tiny * 3) == tiny * 2);
  B_MATH_CHECK(blaze_numerics_midpointf32(-tiny, tiny * 3) == tiny);
  B_MATH_CHECK(blaze_calculus_integratef32(b_math_constantf32, NULL, tiny, tiny * 3, tiny, 0, 15U, &result, workspace, 1U) == BMS_SUCCESS);
  B_MATH_CHECK(result.value == tiny * 2 && result.evaluations == 15U);

  return 0;
}

static real64 b_math_constantf64(real64 x, const void *context) {
  (void)x;
  (void)context;

  return 1;
}

static int b_math_subnormalf64_check(void) {
  real64               tiny;
  BCalculusResultf64   result;
  BCalculusIntervalf64 workspace[1];

  tiny = REAL64_MIN_VAL * REAL64_EPSILON;
  B_MATH_CHECK(tiny > 0);
  B_MATH_CHECK(blaze_numerics_midpointf64(tiny, tiny * 3) == tiny * 2);
  B_MATH_CHECK(blaze_numerics_midpointf64(-tiny, tiny * 3) == tiny);
  B_MATH_CHECK(blaze_calculus_integratef64(b_math_constantf64, NULL, tiny, tiny * 3, tiny, 0, 15U, &result, workspace, 1U) == BMS_SUCCESS);
  B_MATH_CHECK(result.value == tiny * 2 && result.evaluations == 15U);

  return 0;
}

static int b_math_matrixndf_check(void) {
  f_real          left_data[18];
  f_real          right_data[15];
  f_real          out_data[9];
  f_real          transpose_data[20];
  BMatrixNdf      left;
  BMatrixNdf      output;
  BMatrixNdf      transposed;
  BMatrixNdConstf a;
  BMatrixNdConstf b;
  uint32          i;
  uint32          j;

  for (i = 0; i < 18U; i++) {
    left_data[i] = 7;
  }

  for (i = 0; i < 15U; i++) {
    right_data[i] = 7;
  }

  for (i = 0; i < 9U; i++) {
    out_data[i] = 7;
  }

  for (i = 0; i < 20U; i++) {
    transpose_data[i] = 7;
  }

  for (i = 0; i < 3U; i++) {
    for (j = 0; j < 5U; j++) {
      left_data[((size_t)i * 6U) + j] = 1;
    }
  }

  for (i = 0; i < 5U; i++) {
    for (j = 0; j < 2U; j++) {
      right_data[((size_t)i * 3U) + j] = 2;
    }
  }

  B_MATH_CHECK(blaze_matrixndf_view_make(left_data, 3U, 5U, 6U, 18U, &left) == BMS_SUCCESS);
  blaze_matrixndf_read_view_get(&left, &a);
  B_MATH_CHECK(blaze_matrixndf_const_view_make(right_data, 5U, 2U, 3U, 15U, &b) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_matrixndf_view_make(out_data, 3U, 2U, 3U, 9U, &output) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_matrixndf_multiply(&a, &b, &output) == BMS_SUCCESS);

  for (i = 0; i < 3U; i++) {
    B_MATH_CHECK(out_data[((size_t)i * 3U)] == 10 && out_data[((size_t)i * 3U) + 1U] == 10 && out_data[((size_t)i * 3U) + 2U] == 7);
  }

  B_MATH_CHECK(blaze_matrixndf_view_make(transpose_data, 5U, 3U, 4U, 20U, &transposed) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_matrixndf_transpose(&a, &transposed) == BMS_SUCCESS);

  for (i = 0; i < 5U; i++) {
    B_MATH_CHECK(transpose_data[((size_t)i * 4U)] == 1 && transpose_data[((size_t)i * 4U) + 1U] == 1 && transpose_data[((size_t)i * 4U) + 2U] == 1 &&
                 transpose_data[((size_t)i * 4U) + 3U] == 7);
  }

  B_MATH_CHECK(blaze_matrixndf_add(&a, &a, &left) == BMS_SUCCESS);
  B_MATH_CHECK(left_data[0] == 2 && left_data[5] == 7);
  B_MATH_CHECK(blaze_matrixndf_multiply_scalar(&a, 2, &left) == BMS_SUCCESS);
  B_MATH_CHECK(left_data[0] == 4 && left_data[5] == 7);
  B_MATH_CHECK(blaze_matrixndf_subtract(&a, &a, &left) == BMS_SUCCESS);
  B_MATH_CHECK(left_data[0] == 0 && left_data[5] == 7);
  B_MATH_CHECK(blaze_matrixndf_view_make(left_data, 3U, 2U, 6U, 18U, &output) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_matrixndf_multiply(&a, &b, &output) == BMS_OVERLAP);
  B_MATH_CHECK(blaze_matrixndf_view_make(left_data, 0U, 2U, 6U, 18U, &output) == BMS_INVALID_ARGUMENT);
  B_MATH_CHECK(blaze_matrixndf_view_make(left_data, 3U, 5U, 4U, 18U, &output) == BMS_INVALID_ARGUMENT);
  B_MATH_CHECK(blaze_matrixndf_view_make(left_data, 3U, 5U, 6U, 16U, &output) == BMS_INVALID_ARGUMENT);

  return 0;
}

static int b_math_matrixndf32_check(void) {
  real32            left_data[18];
  real32            right_data[15];
  real32            out_data[9];
  real32            transpose_data[20];
  BMatrixNdf32      left;
  BMatrixNdf32      output;
  BMatrixNdf32      transposed;
  BMatrixNdConstf32 a;
  BMatrixNdConstf32 b;
  uint32            i;
  uint32            j;

  for (i = 0; i < 18U; i++) {
    left_data[i] = 7;
  }

  for (i = 0; i < 15U; i++) {
    right_data[i] = 7;
  }

  for (i = 0; i < 9U; i++) {
    out_data[i] = 7;
  }

  for (i = 0; i < 20U; i++) {
    transpose_data[i] = 7;
  }

  for (i = 0; i < 3U; i++) {
    for (j = 0; j < 5U; j++) {
      left_data[((size_t)i * 6U) + j] = 1;
    }
  }

  for (i = 0; i < 5U; i++) {
    for (j = 0; j < 2U; j++) {
      right_data[((size_t)i * 3U) + j] = 2;
    }
  }

  B_MATH_CHECK(blaze_matrixndf32_view_make(left_data, 3U, 5U, 6U, 18U, &left) == BMS_SUCCESS);
  blaze_matrixndf32_read_view_get(&left, &a);
  B_MATH_CHECK(blaze_matrixndf32_const_view_make(right_data, 5U, 2U, 3U, 15U, &b) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_matrixndf32_view_make(out_data, 3U, 2U, 3U, 9U, &output) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_matrixndf32_multiply(&a, &b, &output) == BMS_SUCCESS);

  for (i = 0; i < 3U; i++) {
    B_MATH_CHECK(out_data[((size_t)i * 3U)] == 10 && out_data[((size_t)i * 3U) + 1U] == 10 && out_data[((size_t)i * 3U) + 2U] == 7);
  }

  B_MATH_CHECK(blaze_matrixndf32_view_make(transpose_data, 5U, 3U, 4U, 20U, &transposed) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_matrixndf32_transpose(&a, &transposed) == BMS_SUCCESS);

  for (i = 0; i < 5U; i++) {
    B_MATH_CHECK(transpose_data[((size_t)i * 4U)] == 1 && transpose_data[((size_t)i * 4U) + 1U] == 1 && transpose_data[((size_t)i * 4U) + 2U] == 1 &&
                 transpose_data[((size_t)i * 4U) + 3U] == 7);
  }

  B_MATH_CHECK(blaze_matrixndf32_add(&a, &a, &left) == BMS_SUCCESS);
  B_MATH_CHECK(left_data[0] == 2 && left_data[5] == 7);
  B_MATH_CHECK(blaze_matrixndf32_multiply_scalar(&a, 2, &left) == BMS_SUCCESS);
  B_MATH_CHECK(left_data[0] == 4 && left_data[5] == 7);
  B_MATH_CHECK(blaze_matrixndf32_subtract(&a, &a, &left) == BMS_SUCCESS);
  B_MATH_CHECK(left_data[0] == 0 && left_data[5] == 7);
  B_MATH_CHECK(blaze_matrixndf32_view_make(left_data, 3U, 2U, 6U, 18U, &output) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_matrixndf32_multiply(&a, &b, &output) == BMS_OVERLAP);
  B_MATH_CHECK(blaze_matrixndf32_view_make(left_data, 0U, 2U, 6U, 18U, &output) == BMS_INVALID_ARGUMENT);
  B_MATH_CHECK(blaze_matrixndf32_view_make(left_data, 3U, 5U, 4U, 18U, &output) == BMS_INVALID_ARGUMENT);
  B_MATH_CHECK(blaze_matrixndf32_view_make(left_data, 3U, 5U, 6U, 16U, &output) == BMS_INVALID_ARGUMENT);

  return 0;
}

static int b_math_matrixndf64_check(void) {
  real64            left_data[18];
  real64            right_data[15];
  real64            out_data[9];
  real64            transpose_data[20];
  BMatrixNdf64      left;
  BMatrixNdf64      output;
  BMatrixNdf64      transposed;
  BMatrixNdConstf64 a;
  BMatrixNdConstf64 b;
  uint32            i;
  uint32            j;

  for (i = 0; i < 18U; i++) {
    left_data[i] = 7;
  }

  for (i = 0; i < 15U; i++) {
    right_data[i] = 7;
  }

  for (i = 0; i < 9U; i++) {
    out_data[i] = 7;
  }

  for (i = 0; i < 20U; i++) {
    transpose_data[i] = 7;
  }

  for (i = 0; i < 3U; i++) {
    for (j = 0; j < 5U; j++) {
      left_data[((size_t)i * 6U) + j] = 1;
    }
  }

  for (i = 0; i < 5U; i++) {
    for (j = 0; j < 2U; j++) {
      right_data[((size_t)i * 3U) + j] = 2;
    }
  }

  B_MATH_CHECK(blaze_matrixndf64_view_make(left_data, 3U, 5U, 6U, 18U, &left) == BMS_SUCCESS);
  blaze_matrixndf64_read_view_get(&left, &a);
  B_MATH_CHECK(blaze_matrixndf64_const_view_make(right_data, 5U, 2U, 3U, 15U, &b) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_matrixndf64_view_make(out_data, 3U, 2U, 3U, 9U, &output) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_matrixndf64_multiply(&a, &b, &output) == BMS_SUCCESS);

  for (i = 0; i < 3U; i++) {
    B_MATH_CHECK(out_data[((size_t)i * 3U)] == 10 && out_data[((size_t)i * 3U) + 1U] == 10 && out_data[((size_t)i * 3U) + 2U] == 7);
  }

  B_MATH_CHECK(blaze_matrixndf64_view_make(transpose_data, 5U, 3U, 4U, 20U, &transposed) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_matrixndf64_transpose(&a, &transposed) == BMS_SUCCESS);

  for (i = 0; i < 5U; i++) {
    B_MATH_CHECK(transpose_data[((size_t)i * 4U)] == 1 && transpose_data[((size_t)i * 4U) + 1U] == 1 && transpose_data[((size_t)i * 4U) + 2U] == 1 &&
                 transpose_data[((size_t)i * 4U) + 3U] == 7);
  }

  B_MATH_CHECK(blaze_matrixndf64_add(&a, &a, &left) == BMS_SUCCESS);
  B_MATH_CHECK(left_data[0] == 2 && left_data[5] == 7);
  B_MATH_CHECK(blaze_matrixndf64_multiply_scalar(&a, 2, &left) == BMS_SUCCESS);
  B_MATH_CHECK(left_data[0] == 4 && left_data[5] == 7);
  B_MATH_CHECK(blaze_matrixndf64_subtract(&a, &a, &left) == BMS_SUCCESS);
  B_MATH_CHECK(left_data[0] == 0 && left_data[5] == 7);
  B_MATH_CHECK(blaze_matrixndf64_view_make(left_data, 3U, 2U, 6U, 18U, &output) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_matrixndf64_multiply(&a, &b, &output) == BMS_OVERLAP);
  B_MATH_CHECK(blaze_matrixndf64_view_make(left_data, 0U, 2U, 6U, 18U, &output) == BMS_INVALID_ARGUMENT);
  B_MATH_CHECK(blaze_matrixndf64_view_make(left_data, 3U, 5U, 4U, 18U, &output) == BMS_INVALID_ARGUMENT);
  B_MATH_CHECK(blaze_matrixndf64_view_make(left_data, 3U, 5U, 6U, 16U, &output) == BMS_INVALID_ARGUMENT);

  return 0;
}

static int b_math_matrixndi8_check(void) {
  int8             left_data[18];
  int8             right_data[15];
  int8             out_data[9];
  int8             transpose_data[20];
  BMatrixNdi8      left;
  BMatrixNdi8      output;
  BMatrixNdi8      transposed;
  BMatrixNdConsti8 a;
  BMatrixNdConsti8 b;
  uint32           i;
  uint32           j;

  for (i = 0; i < 18U; i++) {
    left_data[i] = 7;
  }

  for (i = 0; i < 15U; i++) {
    right_data[i] = 7;
  }

  for (i = 0; i < 9U; i++) {
    out_data[i] = 7;
  }

  for (i = 0; i < 20U; i++) {
    transpose_data[i] = 7;
  }

  for (i = 0; i < 3U; i++) {
    for (j = 0; j < 5U; j++) {
      left_data[((size_t)i * 6U) + j] = 1;
    }
  }

  for (i = 0; i < 5U; i++) {
    for (j = 0; j < 2U; j++) {
      right_data[((size_t)i * 3U) + j] = 2;
    }
  }

  B_MATH_CHECK(blaze_matrixndi8_view_make(left_data, 3U, 5U, 6U, 18U, &left) == BMS_SUCCESS);
  blaze_matrixndi8_read_view_get(&left, &a);
  B_MATH_CHECK(blaze_matrixndi8_const_view_make(right_data, 5U, 2U, 3U, 15U, &b) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_matrixndi8_view_make(out_data, 3U, 2U, 3U, 9U, &output) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_matrixndi8_multiply(&a, &b, &output) == BMS_SUCCESS);

  for (i = 0; i < 3U; i++) {
    B_MATH_CHECK(out_data[((size_t)i * 3U)] == 10 && out_data[((size_t)i * 3U) + 1U] == 10 && out_data[((size_t)i * 3U) + 2U] == 7);
  }

  B_MATH_CHECK(blaze_matrixndi8_view_make(transpose_data, 5U, 3U, 4U, 20U, &transposed) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_matrixndi8_transpose(&a, &transposed) == BMS_SUCCESS);

  for (i = 0; i < 5U; i++) {
    B_MATH_CHECK(transpose_data[((size_t)i * 4U)] == 1 && transpose_data[((size_t)i * 4U) + 1U] == 1 && transpose_data[((size_t)i * 4U) + 2U] == 1 &&
                 transpose_data[((size_t)i * 4U) + 3U] == 7);
  }

  B_MATH_CHECK(blaze_matrixndi8_add(&a, &a, &left) == BMS_SUCCESS);
  B_MATH_CHECK(left_data[0] == 2 && left_data[5] == 7);
  B_MATH_CHECK(blaze_matrixndi8_multiply_scalar(&a, 2, &left) == BMS_SUCCESS);
  B_MATH_CHECK(left_data[0] == 4 && left_data[5] == 7);
  B_MATH_CHECK(blaze_matrixndi8_subtract(&a, &a, &left) == BMS_SUCCESS);
  B_MATH_CHECK(left_data[0] == 0 && left_data[5] == 7);
  B_MATH_CHECK(blaze_matrixndi8_view_make(left_data, 3U, 2U, 6U, 18U, &output) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_matrixndi8_multiply(&a, &b, &output) == BMS_OVERLAP);
  B_MATH_CHECK(blaze_matrixndi8_view_make(left_data, 0U, 2U, 6U, 18U, &output) == BMS_INVALID_ARGUMENT);
  B_MATH_CHECK(blaze_matrixndi8_view_make(left_data, 3U, 5U, 4U, 18U, &output) == BMS_INVALID_ARGUMENT);
  B_MATH_CHECK(blaze_matrixndi8_view_make(left_data, 3U, 5U, 6U, 16U, &output) == BMS_INVALID_ARGUMENT);

  return 0;
}

static int b_math_matrixndi16_check(void) {
  int16             left_data[18];
  int16             right_data[15];
  int16             out_data[9];
  int16             transpose_data[20];
  BMatrixNdi16      left;
  BMatrixNdi16      output;
  BMatrixNdi16      transposed;
  BMatrixNdConsti16 a;
  BMatrixNdConsti16 b;
  uint32            i;
  uint32            j;

  for (i = 0; i < 18U; i++) {
    left_data[i] = 7;
  }

  for (i = 0; i < 15U; i++) {
    right_data[i] = 7;
  }

  for (i = 0; i < 9U; i++) {
    out_data[i] = 7;
  }

  for (i = 0; i < 20U; i++) {
    transpose_data[i] = 7;
  }

  for (i = 0; i < 3U; i++) {
    for (j = 0; j < 5U; j++) {
      left_data[((size_t)i * 6U) + j] = 1;
    }
  }

  for (i = 0; i < 5U; i++) {
    for (j = 0; j < 2U; j++) {
      right_data[((size_t)i * 3U) + j] = 2;
    }
  }

  B_MATH_CHECK(blaze_matrixndi16_view_make(left_data, 3U, 5U, 6U, 18U, &left) == BMS_SUCCESS);
  blaze_matrixndi16_read_view_get(&left, &a);
  B_MATH_CHECK(blaze_matrixndi16_const_view_make(right_data, 5U, 2U, 3U, 15U, &b) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_matrixndi16_view_make(out_data, 3U, 2U, 3U, 9U, &output) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_matrixndi16_multiply(&a, &b, &output) == BMS_SUCCESS);

  for (i = 0; i < 3U; i++) {
    B_MATH_CHECK(out_data[((size_t)i * 3U)] == 10 && out_data[((size_t)i * 3U) + 1U] == 10 && out_data[((size_t)i * 3U) + 2U] == 7);
  }

  B_MATH_CHECK(blaze_matrixndi16_view_make(transpose_data, 5U, 3U, 4U, 20U, &transposed) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_matrixndi16_transpose(&a, &transposed) == BMS_SUCCESS);

  for (i = 0; i < 5U; i++) {
    B_MATH_CHECK(transpose_data[((size_t)i * 4U)] == 1 && transpose_data[((size_t)i * 4U) + 1U] == 1 && transpose_data[((size_t)i * 4U) + 2U] == 1 &&
                 transpose_data[((size_t)i * 4U) + 3U] == 7);
  }

  B_MATH_CHECK(blaze_matrixndi16_add(&a, &a, &left) == BMS_SUCCESS);
  B_MATH_CHECK(left_data[0] == 2 && left_data[5] == 7);
  B_MATH_CHECK(blaze_matrixndi16_multiply_scalar(&a, 2, &left) == BMS_SUCCESS);
  B_MATH_CHECK(left_data[0] == 4 && left_data[5] == 7);
  B_MATH_CHECK(blaze_matrixndi16_subtract(&a, &a, &left) == BMS_SUCCESS);
  B_MATH_CHECK(left_data[0] == 0 && left_data[5] == 7);
  B_MATH_CHECK(blaze_matrixndi16_view_make(left_data, 3U, 2U, 6U, 18U, &output) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_matrixndi16_multiply(&a, &b, &output) == BMS_OVERLAP);
  B_MATH_CHECK(blaze_matrixndi16_view_make(left_data, 0U, 2U, 6U, 18U, &output) == BMS_INVALID_ARGUMENT);
  B_MATH_CHECK(blaze_matrixndi16_view_make(left_data, 3U, 5U, 4U, 18U, &output) == BMS_INVALID_ARGUMENT);
  B_MATH_CHECK(blaze_matrixndi16_view_make(left_data, 3U, 5U, 6U, 16U, &output) == BMS_INVALID_ARGUMENT);

  return 0;
}

static int b_math_matrixndi32_check(void) {
  int32             left_data[18];
  int32             right_data[15];
  int32             out_data[9];
  int32             transpose_data[20];
  BMatrixNdi32      left;
  BMatrixNdi32      output;
  BMatrixNdi32      transposed;
  BMatrixNdConsti32 a;
  BMatrixNdConsti32 b;
  uint32            i;
  uint32            j;

  for (i = 0; i < 18U; i++) {
    left_data[i] = 7;
  }

  for (i = 0; i < 15U; i++) {
    right_data[i] = 7;
  }

  for (i = 0; i < 9U; i++) {
    out_data[i] = 7;
  }

  for (i = 0; i < 20U; i++) {
    transpose_data[i] = 7;
  }

  for (i = 0; i < 3U; i++) {
    for (j = 0; j < 5U; j++) {
      left_data[((size_t)i * 6U) + j] = 1;
    }
  }

  for (i = 0; i < 5U; i++) {
    for (j = 0; j < 2U; j++) {
      right_data[((size_t)i * 3U) + j] = 2;
    }
  }

  B_MATH_CHECK(blaze_matrixndi32_view_make(left_data, 3U, 5U, 6U, 18U, &left) == BMS_SUCCESS);
  blaze_matrixndi32_read_view_get(&left, &a);
  B_MATH_CHECK(blaze_matrixndi32_const_view_make(right_data, 5U, 2U, 3U, 15U, &b) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_matrixndi32_view_make(out_data, 3U, 2U, 3U, 9U, &output) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_matrixndi32_multiply(&a, &b, &output) == BMS_SUCCESS);

  for (i = 0; i < 3U; i++) {
    B_MATH_CHECK(out_data[((size_t)i * 3U)] == 10 && out_data[((size_t)i * 3U) + 1U] == 10 && out_data[((size_t)i * 3U) + 2U] == 7);
  }

  B_MATH_CHECK(blaze_matrixndi32_view_make(transpose_data, 5U, 3U, 4U, 20U, &transposed) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_matrixndi32_transpose(&a, &transposed) == BMS_SUCCESS);

  for (i = 0; i < 5U; i++) {
    B_MATH_CHECK(transpose_data[((size_t)i * 4U)] == 1 && transpose_data[((size_t)i * 4U) + 1U] == 1 && transpose_data[((size_t)i * 4U) + 2U] == 1 &&
                 transpose_data[((size_t)i * 4U) + 3U] == 7);
  }

  B_MATH_CHECK(blaze_matrixndi32_add(&a, &a, &left) == BMS_SUCCESS);
  B_MATH_CHECK(left_data[0] == 2 && left_data[5] == 7);
  B_MATH_CHECK(blaze_matrixndi32_multiply_scalar(&a, 2, &left) == BMS_SUCCESS);
  B_MATH_CHECK(left_data[0] == 4 && left_data[5] == 7);
  B_MATH_CHECK(blaze_matrixndi32_subtract(&a, &a, &left) == BMS_SUCCESS);
  B_MATH_CHECK(left_data[0] == 0 && left_data[5] == 7);
  B_MATH_CHECK(blaze_matrixndi32_view_make(left_data, 3U, 2U, 6U, 18U, &output) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_matrixndi32_multiply(&a, &b, &output) == BMS_OVERLAP);
  B_MATH_CHECK(blaze_matrixndi32_view_make(left_data, 0U, 2U, 6U, 18U, &output) == BMS_INVALID_ARGUMENT);
  B_MATH_CHECK(blaze_matrixndi32_view_make(left_data, 3U, 5U, 4U, 18U, &output) == BMS_INVALID_ARGUMENT);
  B_MATH_CHECK(blaze_matrixndi32_view_make(left_data, 3U, 5U, 6U, 16U, &output) == BMS_INVALID_ARGUMENT);

  return 0;
}

static int b_math_matrixndi64_check(void) {
  int64             left_data[18];
  int64             right_data[15];
  int64             out_data[9];
  int64             transpose_data[20];
  BMatrixNdi64      left;
  BMatrixNdi64      output;
  BMatrixNdi64      transposed;
  BMatrixNdConsti64 a;
  BMatrixNdConsti64 b;
  uint32            i;
  uint32            j;

  for (i = 0; i < 18U; i++) {
    left_data[i] = 7;
  }

  for (i = 0; i < 15U; i++) {
    right_data[i] = 7;
  }

  for (i = 0; i < 9U; i++) {
    out_data[i] = 7;
  }

  for (i = 0; i < 20U; i++) {
    transpose_data[i] = 7;
  }

  for (i = 0; i < 3U; i++) {
    for (j = 0; j < 5U; j++) {
      left_data[((size_t)i * 6U) + j] = 1;
    }
  }

  for (i = 0; i < 5U; i++) {
    for (j = 0; j < 2U; j++) {
      right_data[((size_t)i * 3U) + j] = 2;
    }
  }

  B_MATH_CHECK(blaze_matrixndi64_view_make(left_data, 3U, 5U, 6U, 18U, &left) == BMS_SUCCESS);
  blaze_matrixndi64_read_view_get(&left, &a);
  B_MATH_CHECK(blaze_matrixndi64_const_view_make(right_data, 5U, 2U, 3U, 15U, &b) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_matrixndi64_view_make(out_data, 3U, 2U, 3U, 9U, &output) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_matrixndi64_multiply(&a, &b, &output) == BMS_SUCCESS);

  for (i = 0; i < 3U; i++) {
    B_MATH_CHECK(out_data[((size_t)i * 3U)] == 10 && out_data[((size_t)i * 3U) + 1U] == 10 && out_data[((size_t)i * 3U) + 2U] == 7);
  }

  B_MATH_CHECK(blaze_matrixndi64_view_make(transpose_data, 5U, 3U, 4U, 20U, &transposed) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_matrixndi64_transpose(&a, &transposed) == BMS_SUCCESS);

  for (i = 0; i < 5U; i++) {
    B_MATH_CHECK(transpose_data[((size_t)i * 4U)] == 1 && transpose_data[((size_t)i * 4U) + 1U] == 1 && transpose_data[((size_t)i * 4U) + 2U] == 1 &&
                 transpose_data[((size_t)i * 4U) + 3U] == 7);
  }

  B_MATH_CHECK(blaze_matrixndi64_add(&a, &a, &left) == BMS_SUCCESS);
  B_MATH_CHECK(left_data[0] == 2 && left_data[5] == 7);
  B_MATH_CHECK(blaze_matrixndi64_multiply_scalar(&a, 2, &left) == BMS_SUCCESS);
  B_MATH_CHECK(left_data[0] == 4 && left_data[5] == 7);
  B_MATH_CHECK(blaze_matrixndi64_subtract(&a, &a, &left) == BMS_SUCCESS);
  B_MATH_CHECK(left_data[0] == 0 && left_data[5] == 7);
  B_MATH_CHECK(blaze_matrixndi64_view_make(left_data, 3U, 2U, 6U, 18U, &output) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_matrixndi64_multiply(&a, &b, &output) == BMS_OVERLAP);
  B_MATH_CHECK(blaze_matrixndi64_view_make(left_data, 0U, 2U, 6U, 18U, &output) == BMS_INVALID_ARGUMENT);
  B_MATH_CHECK(blaze_matrixndi64_view_make(left_data, 3U, 5U, 4U, 18U, &output) == BMS_INVALID_ARGUMENT);
  B_MATH_CHECK(blaze_matrixndi64_view_make(left_data, 3U, 5U, 6U, 16U, &output) == BMS_INVALID_ARGUMENT);

  return 0;
}

static int b_math_matrixndu8_check(void) {
  uint8            left_data[18];
  uint8            right_data[15];
  uint8            out_data[9];
  uint8            transpose_data[20];
  BMatrixNdu8      left;
  BMatrixNdu8      output;
  BMatrixNdu8      transposed;
  BMatrixNdConstu8 a;
  BMatrixNdConstu8 b;
  uint32           i;
  uint32           j;

  for (i = 0; i < 18U; i++) {
    left_data[i] = 7;
  }

  for (i = 0; i < 15U; i++) {
    right_data[i] = 7;
  }

  for (i = 0; i < 9U; i++) {
    out_data[i] = 7;
  }

  for (i = 0; i < 20U; i++) {
    transpose_data[i] = 7;
  }

  for (i = 0; i < 3U; i++) {
    for (j = 0; j < 5U; j++) {
      left_data[((size_t)i * 6U) + j] = 1;
    }
  }

  for (i = 0; i < 5U; i++) {
    for (j = 0; j < 2U; j++) {
      right_data[((size_t)i * 3U) + j] = 2;
    }
  }

  B_MATH_CHECK(blaze_matrixndu8_view_make(left_data, 3U, 5U, 6U, 18U, &left) == BMS_SUCCESS);
  blaze_matrixndu8_read_view_get(&left, &a);
  B_MATH_CHECK(blaze_matrixndu8_const_view_make(right_data, 5U, 2U, 3U, 15U, &b) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_matrixndu8_view_make(out_data, 3U, 2U, 3U, 9U, &output) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_matrixndu8_multiply(&a, &b, &output) == BMS_SUCCESS);

  for (i = 0; i < 3U; i++) {
    B_MATH_CHECK(out_data[((size_t)i * 3U)] == 10 && out_data[((size_t)i * 3U) + 1U] == 10 && out_data[((size_t)i * 3U) + 2U] == 7);
  }

  B_MATH_CHECK(blaze_matrixndu8_view_make(transpose_data, 5U, 3U, 4U, 20U, &transposed) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_matrixndu8_transpose(&a, &transposed) == BMS_SUCCESS);

  for (i = 0; i < 5U; i++) {
    B_MATH_CHECK(transpose_data[((size_t)i * 4U)] == 1 && transpose_data[((size_t)i * 4U) + 1U] == 1 && transpose_data[((size_t)i * 4U) + 2U] == 1 &&
                 transpose_data[((size_t)i * 4U) + 3U] == 7);
  }

  B_MATH_CHECK(blaze_matrixndu8_add(&a, &a, &left) == BMS_SUCCESS);
  B_MATH_CHECK(left_data[0] == 2 && left_data[5] == 7);
  B_MATH_CHECK(blaze_matrixndu8_multiply_scalar(&a, 2, &left) == BMS_SUCCESS);
  B_MATH_CHECK(left_data[0] == 4 && left_data[5] == 7);
  B_MATH_CHECK(blaze_matrixndu8_subtract(&a, &a, &left) == BMS_SUCCESS);
  B_MATH_CHECK(left_data[0] == 0 && left_data[5] == 7);
  B_MATH_CHECK(blaze_matrixndu8_view_make(left_data, 3U, 2U, 6U, 18U, &output) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_matrixndu8_multiply(&a, &b, &output) == BMS_OVERLAP);
  B_MATH_CHECK(blaze_matrixndu8_view_make(left_data, 0U, 2U, 6U, 18U, &output) == BMS_INVALID_ARGUMENT);
  B_MATH_CHECK(blaze_matrixndu8_view_make(left_data, 3U, 5U, 4U, 18U, &output) == BMS_INVALID_ARGUMENT);
  B_MATH_CHECK(blaze_matrixndu8_view_make(left_data, 3U, 5U, 6U, 16U, &output) == BMS_INVALID_ARGUMENT);

  return 0;
}

static int b_math_matrixndu16_check(void) {
  uint16            left_data[18];
  uint16            right_data[15];
  uint16            out_data[9];
  uint16            transpose_data[20];
  BMatrixNdu16      left;
  BMatrixNdu16      output;
  BMatrixNdu16      transposed;
  BMatrixNdConstu16 a;
  BMatrixNdConstu16 b;
  uint32            i;
  uint32            j;

  for (i = 0; i < 18U; i++) {
    left_data[i] = 7;
  }

  for (i = 0; i < 15U; i++) {
    right_data[i] = 7;
  }

  for (i = 0; i < 9U; i++) {
    out_data[i] = 7;
  }

  for (i = 0; i < 20U; i++) {
    transpose_data[i] = 7;
  }

  for (i = 0; i < 3U; i++) {
    for (j = 0; j < 5U; j++) {
      left_data[((size_t)i * 6U) + j] = 1;
    }
  }

  for (i = 0; i < 5U; i++) {
    for (j = 0; j < 2U; j++) {
      right_data[((size_t)i * 3U) + j] = 2;
    }
  }

  B_MATH_CHECK(blaze_matrixndu16_view_make(left_data, 3U, 5U, 6U, 18U, &left) == BMS_SUCCESS);
  blaze_matrixndu16_read_view_get(&left, &a);
  B_MATH_CHECK(blaze_matrixndu16_const_view_make(right_data, 5U, 2U, 3U, 15U, &b) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_matrixndu16_view_make(out_data, 3U, 2U, 3U, 9U, &output) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_matrixndu16_multiply(&a, &b, &output) == BMS_SUCCESS);

  for (i = 0; i < 3U; i++) {
    B_MATH_CHECK(out_data[((size_t)i * 3U)] == 10 && out_data[((size_t)i * 3U) + 1U] == 10 && out_data[((size_t)i * 3U) + 2U] == 7);
  }

  B_MATH_CHECK(blaze_matrixndu16_view_make(transpose_data, 5U, 3U, 4U, 20U, &transposed) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_matrixndu16_transpose(&a, &transposed) == BMS_SUCCESS);

  for (i = 0; i < 5U; i++) {
    B_MATH_CHECK(transpose_data[((size_t)i * 4U)] == 1 && transpose_data[((size_t)i * 4U) + 1U] == 1 && transpose_data[((size_t)i * 4U) + 2U] == 1 &&
                 transpose_data[((size_t)i * 4U) + 3U] == 7);
  }

  B_MATH_CHECK(blaze_matrixndu16_add(&a, &a, &left) == BMS_SUCCESS);
  B_MATH_CHECK(left_data[0] == 2 && left_data[5] == 7);
  B_MATH_CHECK(blaze_matrixndu16_multiply_scalar(&a, 2, &left) == BMS_SUCCESS);
  B_MATH_CHECK(left_data[0] == 4 && left_data[5] == 7);
  B_MATH_CHECK(blaze_matrixndu16_subtract(&a, &a, &left) == BMS_SUCCESS);
  B_MATH_CHECK(left_data[0] == 0 && left_data[5] == 7);
  B_MATH_CHECK(blaze_matrixndu16_view_make(left_data, 3U, 2U, 6U, 18U, &output) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_matrixndu16_multiply(&a, &b, &output) == BMS_OVERLAP);
  B_MATH_CHECK(blaze_matrixndu16_view_make(left_data, 0U, 2U, 6U, 18U, &output) == BMS_INVALID_ARGUMENT);
  B_MATH_CHECK(blaze_matrixndu16_view_make(left_data, 3U, 5U, 4U, 18U, &output) == BMS_INVALID_ARGUMENT);
  B_MATH_CHECK(blaze_matrixndu16_view_make(left_data, 3U, 5U, 6U, 16U, &output) == BMS_INVALID_ARGUMENT);

  return 0;
}

static int b_math_matrixndu32_check(void) {
  uint32            left_data[18];
  uint32            right_data[15];
  uint32            out_data[9];
  uint32            transpose_data[20];
  BMatrixNdu32      left;
  BMatrixNdu32      output;
  BMatrixNdu32      transposed;
  BMatrixNdConstu32 a;
  BMatrixNdConstu32 b;
  uint32            i;
  uint32            j;

  for (i = 0; i < 18U; i++) {
    left_data[i] = 7;
  }

  for (i = 0; i < 15U; i++) {
    right_data[i] = 7;
  }

  for (i = 0; i < 9U; i++) {
    out_data[i] = 7;
  }

  for (i = 0; i < 20U; i++) {
    transpose_data[i] = 7;
  }

  for (i = 0; i < 3U; i++) {
    for (j = 0; j < 5U; j++) {
      left_data[((size_t)i * 6U) + j] = 1;
    }
  }

  for (i = 0; i < 5U; i++) {
    for (j = 0; j < 2U; j++) {
      right_data[((size_t)i * 3U) + j] = 2;
    }
  }

  B_MATH_CHECK(blaze_matrixndu32_view_make(left_data, 3U, 5U, 6U, 18U, &left) == BMS_SUCCESS);
  blaze_matrixndu32_read_view_get(&left, &a);
  B_MATH_CHECK(blaze_matrixndu32_const_view_make(right_data, 5U, 2U, 3U, 15U, &b) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_matrixndu32_view_make(out_data, 3U, 2U, 3U, 9U, &output) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_matrixndu32_multiply(&a, &b, &output) == BMS_SUCCESS);

  for (i = 0; i < 3U; i++) {
    B_MATH_CHECK(out_data[((size_t)i * 3U)] == 10 && out_data[((size_t)i * 3U) + 1U] == 10 && out_data[((size_t)i * 3U) + 2U] == 7);
  }

  B_MATH_CHECK(blaze_matrixndu32_view_make(transpose_data, 5U, 3U, 4U, 20U, &transposed) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_matrixndu32_transpose(&a, &transposed) == BMS_SUCCESS);

  for (i = 0; i < 5U; i++) {
    B_MATH_CHECK(transpose_data[((size_t)i * 4U)] == 1 && transpose_data[((size_t)i * 4U) + 1U] == 1 && transpose_data[((size_t)i * 4U) + 2U] == 1 &&
                 transpose_data[((size_t)i * 4U) + 3U] == 7);
  }

  B_MATH_CHECK(blaze_matrixndu32_add(&a, &a, &left) == BMS_SUCCESS);
  B_MATH_CHECK(left_data[0] == 2 && left_data[5] == 7);
  B_MATH_CHECK(blaze_matrixndu32_multiply_scalar(&a, 2, &left) == BMS_SUCCESS);
  B_MATH_CHECK(left_data[0] == 4 && left_data[5] == 7);
  B_MATH_CHECK(blaze_matrixndu32_subtract(&a, &a, &left) == BMS_SUCCESS);
  B_MATH_CHECK(left_data[0] == 0 && left_data[5] == 7);
  B_MATH_CHECK(blaze_matrixndu32_view_make(left_data, 3U, 2U, 6U, 18U, &output) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_matrixndu32_multiply(&a, &b, &output) == BMS_OVERLAP);
  B_MATH_CHECK(blaze_matrixndu32_view_make(left_data, 0U, 2U, 6U, 18U, &output) == BMS_INVALID_ARGUMENT);
  B_MATH_CHECK(blaze_matrixndu32_view_make(left_data, 3U, 5U, 4U, 18U, &output) == BMS_INVALID_ARGUMENT);
  B_MATH_CHECK(blaze_matrixndu32_view_make(left_data, 3U, 5U, 6U, 16U, &output) == BMS_INVALID_ARGUMENT);

  return 0;
}

static int b_math_matrixndu64_check(void) {
  uint64            left_data[18];
  uint64            right_data[15];
  uint64            out_data[9];
  uint64            transpose_data[20];
  BMatrixNdu64      left;
  BMatrixNdu64      output;
  BMatrixNdu64      transposed;
  BMatrixNdConstu64 a;
  BMatrixNdConstu64 b;
  uint32            i;
  uint32            j;

  for (i = 0; i < 18U; i++) {
    left_data[i] = 7;
  }

  for (i = 0; i < 15U; i++) {
    right_data[i] = 7;
  }

  for (i = 0; i < 9U; i++) {
    out_data[i] = 7;
  }

  for (i = 0; i < 20U; i++) {
    transpose_data[i] = 7;
  }

  for (i = 0; i < 3U; i++) {
    for (j = 0; j < 5U; j++) {
      left_data[((size_t)i * 6U) + j] = 1;
    }
  }

  for (i = 0; i < 5U; i++) {
    for (j = 0; j < 2U; j++) {
      right_data[((size_t)i * 3U) + j] = 2;
    }
  }

  B_MATH_CHECK(blaze_matrixndu64_view_make(left_data, 3U, 5U, 6U, 18U, &left) == BMS_SUCCESS);
  blaze_matrixndu64_read_view_get(&left, &a);
  B_MATH_CHECK(blaze_matrixndu64_const_view_make(right_data, 5U, 2U, 3U, 15U, &b) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_matrixndu64_view_make(out_data, 3U, 2U, 3U, 9U, &output) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_matrixndu64_multiply(&a, &b, &output) == BMS_SUCCESS);

  for (i = 0; i < 3U; i++) {
    B_MATH_CHECK(out_data[((size_t)i * 3U)] == 10 && out_data[((size_t)i * 3U) + 1U] == 10 && out_data[((size_t)i * 3U) + 2U] == 7);
  }

  B_MATH_CHECK(blaze_matrixndu64_view_make(transpose_data, 5U, 3U, 4U, 20U, &transposed) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_matrixndu64_transpose(&a, &transposed) == BMS_SUCCESS);

  for (i = 0; i < 5U; i++) {
    B_MATH_CHECK(transpose_data[((size_t)i * 4U)] == 1 && transpose_data[((size_t)i * 4U) + 1U] == 1 && transpose_data[((size_t)i * 4U) + 2U] == 1 &&
                 transpose_data[((size_t)i * 4U) + 3U] == 7);
  }

  B_MATH_CHECK(blaze_matrixndu64_add(&a, &a, &left) == BMS_SUCCESS);
  B_MATH_CHECK(left_data[0] == 2 && left_data[5] == 7);
  B_MATH_CHECK(blaze_matrixndu64_multiply_scalar(&a, 2, &left) == BMS_SUCCESS);
  B_MATH_CHECK(left_data[0] == 4 && left_data[5] == 7);
  B_MATH_CHECK(blaze_matrixndu64_subtract(&a, &a, &left) == BMS_SUCCESS);
  B_MATH_CHECK(left_data[0] == 0 && left_data[5] == 7);
  B_MATH_CHECK(blaze_matrixndu64_view_make(left_data, 3U, 2U, 6U, 18U, &output) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_matrixndu64_multiply(&a, &b, &output) == BMS_OVERLAP);
  B_MATH_CHECK(blaze_matrixndu64_view_make(left_data, 0U, 2U, 6U, 18U, &output) == BMS_INVALID_ARGUMENT);
  B_MATH_CHECK(blaze_matrixndu64_view_make(left_data, 3U, 5U, 4U, 18U, &output) == BMS_INVALID_ARGUMENT);
  B_MATH_CHECK(blaze_matrixndu64_view_make(left_data, 3U, 5U, 6U, 16U, &output) == BMS_INVALID_ARGUMENT);

  return 0;
}

static int b_math_matrixnd_floatf_check(void) {
  f_real          matrix_data[25];
  f_real          right_data[10];
  f_real          out_data[10];
  f_real          workspace[50];
  f_real          determinant;
  BMatrixNdf      matrix;
  BMatrixNdf      output;
  BMatrixNdConstf a;
  BMatrixNdConstf right;
  size_t          required;
  uint32          i;

  B_MATH_CHECK(blaze_matrixndf_view_make(matrix_data, 5U, 5U, 5U, 25U, &matrix) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_matrixndf_identity_set(&matrix) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_matrixndf_fill(&matrix, 0) == BMS_SUCCESS);

  for (i = 0; i < 5U; i++) {
    matrix_data[((size_t)i * 5U) + i] = 2;
    right_data[(size_t)i * 2U]        = 2;
    right_data[((size_t)i * 2U) + 1U] = 4;
    out_data[(size_t)i * 2U]          = 7;
    out_data[((size_t)i * 2U) + 1U]   = 7;
  }

  matrix_data[0] = 0;
  matrix_data[6] = 0;
  matrix_data[1] = 2;
  matrix_data[5] = 2;
  blaze_matrixndf_read_view_get(&matrix, &a);
  B_MATH_CHECK(blaze_matrixndf_const_view_make(right_data, 5U, 2U, 2U, 10U, &right) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_matrixndf_view_make(out_data, 5U, 2U, 2U, 10U, &output) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_matrixndf_workspace_count_get(5U, 2U, &required) == BMS_SUCCESS && required == 35U);
  B_MATH_CHECK(blaze_matrixndf_solve(&a, &right, &output, workspace, 34U) == BMS_WORKSPACE_TOO_SMALL);
  B_MATH_CHECK(out_data[0] == 7);
  B_MATH_CHECK(blaze_matrixndf_solve(&a, &right, &output, workspace, 50U) == BMS_SUCCESS);

  for (i = 0; i < 5U; i++) {
    B_MATH_CHECK(out_data[(size_t)i * 2U] == 1 && out_data[((size_t)i * 2U) + 1U] == 2);
  }

  B_MATH_CHECK(blaze_matrixndf_determinant_get(&a, &determinant, workspace, 50U) == BMS_SUCCESS && determinant == -32);
  B_MATH_CHECK(blaze_matrixndf_invert(&a, &matrix, workspace, 50U) == BMS_SUCCESS);
  B_MATH_CHECK(matrix_data[1] == 0.5F && matrix_data[5] == 0.5F && matrix_data[12] == 0.5F);
  B_MATH_CHECK(blaze_matrixndf_fill(&matrix, 0) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_matrixndf_invert(&a, &matrix, workspace, 50U) == BMS_SINGULAR);
  B_MATH_CHECK(matrix_data[0] == 0);
  B_MATH_CHECK(blaze_matrixndf_determinant_get(&a, &determinant, workspace, 50U) == BMS_SUCCESS && determinant == 0);

  return 0;
}

static int b_math_matrixnd_floatf32_check(void) {
  real32            matrix_data[25];
  real32            right_data[10];
  real32            out_data[10];
  real32            workspace[50];
  real32            determinant;
  BMatrixNdf32      matrix;
  BMatrixNdf32      output;
  BMatrixNdConstf32 a;
  BMatrixNdConstf32 right;
  size_t            required;
  uint32            i;

  B_MATH_CHECK(blaze_matrixndf32_view_make(matrix_data, 5U, 5U, 5U, 25U, &matrix) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_matrixndf32_identity_set(&matrix) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_matrixndf32_fill(&matrix, 0) == BMS_SUCCESS);

  for (i = 0; i < 5U; i++) {
    matrix_data[((size_t)i * 5U) + i] = 2;
    right_data[(size_t)i * 2U]        = 2;
    right_data[((size_t)i * 2U) + 1U] = 4;
    out_data[(size_t)i * 2U]          = 7;
    out_data[((size_t)i * 2U) + 1U]   = 7;
  }

  matrix_data[0] = 0;
  matrix_data[6] = 0;
  matrix_data[1] = 2;
  matrix_data[5] = 2;
  blaze_matrixndf32_read_view_get(&matrix, &a);
  B_MATH_CHECK(blaze_matrixndf32_const_view_make(right_data, 5U, 2U, 2U, 10U, &right) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_matrixndf32_view_make(out_data, 5U, 2U, 2U, 10U, &output) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_matrixndf32_workspace_count_get(5U, 2U, &required) == BMS_SUCCESS && required == 35U);
  B_MATH_CHECK(blaze_matrixndf32_solve(&a, &right, &output, workspace, 34U) == BMS_WORKSPACE_TOO_SMALL);
  B_MATH_CHECK(out_data[0] == 7);
  B_MATH_CHECK(blaze_matrixndf32_solve(&a, &right, &output, workspace, 50U) == BMS_SUCCESS);

  for (i = 0; i < 5U; i++) {
    B_MATH_CHECK(out_data[(size_t)i * 2U] == 1 && out_data[((size_t)i * 2U) + 1U] == 2);
  }

  B_MATH_CHECK(blaze_matrixndf32_determinant_get(&a, &determinant, workspace, 50U) == BMS_SUCCESS && determinant == -32);
  B_MATH_CHECK(blaze_matrixndf32_invert(&a, &matrix, workspace, 50U) == BMS_SUCCESS);
  B_MATH_CHECK(matrix_data[1] == 0.5F && matrix_data[5] == 0.5F && matrix_data[12] == 0.5F);
  B_MATH_CHECK(blaze_matrixndf32_fill(&matrix, 0) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_matrixndf32_invert(&a, &matrix, workspace, 50U) == BMS_SINGULAR);
  B_MATH_CHECK(matrix_data[0] == 0);
  B_MATH_CHECK(blaze_matrixndf32_determinant_get(&a, &determinant, workspace, 50U) == BMS_SUCCESS && determinant == 0);

  return 0;
}

static int b_math_matrixnd_floatf64_check(void) {
  real64            matrix_data[25];
  real64            right_data[10];
  real64            out_data[10];
  real64            workspace[50];
  real64            determinant;
  BMatrixNdf64      matrix;
  BMatrixNdf64      output;
  BMatrixNdConstf64 a;
  BMatrixNdConstf64 right;
  size_t            required;
  uint32            i;

  B_MATH_CHECK(blaze_matrixndf64_view_make(matrix_data, 5U, 5U, 5U, 25U, &matrix) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_matrixndf64_identity_set(&matrix) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_matrixndf64_fill(&matrix, 0) == BMS_SUCCESS);

  for (i = 0; i < 5U; i++) {
    matrix_data[((size_t)i * 5U) + i] = 2;
    right_data[(size_t)i * 2U]        = 2;
    right_data[((size_t)i * 2U) + 1U] = 4;
    out_data[(size_t)i * 2U]          = 7;
    out_data[((size_t)i * 2U) + 1U]   = 7;
  }

  matrix_data[0] = 0;
  matrix_data[6] = 0;
  matrix_data[1] = 2;
  matrix_data[5] = 2;
  blaze_matrixndf64_read_view_get(&matrix, &a);
  B_MATH_CHECK(blaze_matrixndf64_const_view_make(right_data, 5U, 2U, 2U, 10U, &right) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_matrixndf64_view_make(out_data, 5U, 2U, 2U, 10U, &output) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_matrixndf64_workspace_count_get(5U, 2U, &required) == BMS_SUCCESS && required == 35U);
  B_MATH_CHECK(blaze_matrixndf64_solve(&a, &right, &output, workspace, 34U) == BMS_WORKSPACE_TOO_SMALL);
  B_MATH_CHECK(out_data[0] == 7);
  B_MATH_CHECK(blaze_matrixndf64_solve(&a, &right, &output, workspace, 50U) == BMS_SUCCESS);

  for (i = 0; i < 5U; i++) {
    B_MATH_CHECK(out_data[(size_t)i * 2U] == 1 && out_data[((size_t)i * 2U) + 1U] == 2);
  }

  B_MATH_CHECK(blaze_matrixndf64_determinant_get(&a, &determinant, workspace, 50U) == BMS_SUCCESS && determinant == -32);
  B_MATH_CHECK(blaze_matrixndf64_invert(&a, &matrix, workspace, 50U) == BMS_SUCCESS);
  B_MATH_CHECK(matrix_data[1] == 0.5F && matrix_data[5] == 0.5F && matrix_data[12] == 0.5F);
  B_MATH_CHECK(blaze_matrixndf64_fill(&matrix, 0) == BMS_SUCCESS);
  B_MATH_CHECK(blaze_matrixndf64_invert(&a, &matrix, workspace, 50U) == BMS_SINGULAR);
  B_MATH_CHECK(matrix_data[0] == 0);
  B_MATH_CHECK(blaze_matrixndf64_determinant_get(&a, &determinant, workspace, 50U) == BMS_SUCCESS && determinant == 0);

  return 0;
}

int main(void) {
  B_MATH_CHECK(b_math_matrixndf_check() == 0);
  B_MATH_CHECK(b_math_matrixndf32_check() == 0);
  B_MATH_CHECK(b_math_matrixndf64_check() == 0);
  B_MATH_CHECK(b_math_matrixndi8_check() == 0);
  B_MATH_CHECK(b_math_matrixndi16_check() == 0);
  B_MATH_CHECK(b_math_matrixndi32_check() == 0);
  B_MATH_CHECK(b_math_matrixndi64_check() == 0);
  B_MATH_CHECK(b_math_matrixndu8_check() == 0);
  B_MATH_CHECK(b_math_matrixndu16_check() == 0);
  B_MATH_CHECK(b_math_matrixndu32_check() == 0);
  B_MATH_CHECK(b_math_matrixndu64_check() == 0);
  B_MATH_CHECK(b_math_matrixnd_floatf_check() == 0);
  B_MATH_CHECK(b_math_matrixnd_floatf32_check() == 0);
  B_MATH_CHECK(b_math_matrixnd_floatf64_check() == 0);

  B_MATH_CHECK(b_math_subnormalf_check() == 0);
  B_MATH_CHECK(b_math_subnormalf32_check() == 0);
  B_MATH_CHECK(b_math_subnormalf64_check() == 0);
  B_MATH_CHECK(b_math_vector2f_check() == 0);
  B_MATH_CHECK(b_math_vector2f32_check() == 0);
  B_MATH_CHECK(b_math_vector2f64_check() == 0);
  B_MATH_CHECK(b_math_vector2i8_check() == 0);
  B_MATH_CHECK(b_math_vector2i16_check() == 0);
  B_MATH_CHECK(b_math_vector2i32_check() == 0);
  B_MATH_CHECK(b_math_vector2i64_check() == 0);
  B_MATH_CHECK(b_math_vector2u8_check() == 0);
  B_MATH_CHECK(b_math_vector2u16_check() == 0);
  B_MATH_CHECK(b_math_vector2u32_check() == 0);
  B_MATH_CHECK(b_math_vector2u64_check() == 0);
  B_MATH_CHECK(b_math_vector3f_check() == 0);
  B_MATH_CHECK(b_math_vector3f32_check() == 0);
  B_MATH_CHECK(b_math_vector3f64_check() == 0);
  B_MATH_CHECK(b_math_vector3i8_check() == 0);
  B_MATH_CHECK(b_math_vector3i16_check() == 0);
  B_MATH_CHECK(b_math_vector3i32_check() == 0);
  B_MATH_CHECK(b_math_vector3i64_check() == 0);
  B_MATH_CHECK(b_math_vector3u8_check() == 0);
  B_MATH_CHECK(b_math_vector3u16_check() == 0);
  B_MATH_CHECK(b_math_vector3u32_check() == 0);
  B_MATH_CHECK(b_math_vector3u64_check() == 0);
  B_MATH_CHECK(b_math_vector4f_check() == 0);
  B_MATH_CHECK(b_math_vector4f32_check() == 0);
  B_MATH_CHECK(b_math_vector4f64_check() == 0);
  B_MATH_CHECK(b_math_vector4i8_check() == 0);
  B_MATH_CHECK(b_math_vector4i16_check() == 0);
  B_MATH_CHECK(b_math_vector4i32_check() == 0);
  B_MATH_CHECK(b_math_vector4i64_check() == 0);
  B_MATH_CHECK(b_math_vector4u8_check() == 0);
  B_MATH_CHECK(b_math_vector4u16_check() == 0);
  B_MATH_CHECK(b_math_vector4u32_check() == 0);
  B_MATH_CHECK(b_math_vector4u64_check() == 0);

  B_MATH_CHECK(b_math_matrix2f_check() == 0);
  B_MATH_CHECK(b_math_matrix2f32_check() == 0);
  B_MATH_CHECK(b_math_matrix2f64_check() == 0);
  B_MATH_CHECK(b_math_matrix2i8_check() == 0);
  B_MATH_CHECK(b_math_matrix2i16_check() == 0);
  B_MATH_CHECK(b_math_matrix2i32_check() == 0);
  B_MATH_CHECK(b_math_matrix2i64_check() == 0);
  B_MATH_CHECK(b_math_matrix2u8_check() == 0);
  B_MATH_CHECK(b_math_matrix2u16_check() == 0);
  B_MATH_CHECK(b_math_matrix2u32_check() == 0);
  B_MATH_CHECK(b_math_matrix2u64_check() == 0);
  B_MATH_CHECK(b_math_matrix3f_check() == 0);
  B_MATH_CHECK(b_math_matrix3f32_check() == 0);
  B_MATH_CHECK(b_math_matrix3f64_check() == 0);
  B_MATH_CHECK(b_math_matrix3i8_check() == 0);
  B_MATH_CHECK(b_math_matrix3i16_check() == 0);
  B_MATH_CHECK(b_math_matrix3i32_check() == 0);
  B_MATH_CHECK(b_math_matrix3i64_check() == 0);
  B_MATH_CHECK(b_math_matrix3u8_check() == 0);
  B_MATH_CHECK(b_math_matrix3u16_check() == 0);
  B_MATH_CHECK(b_math_matrix3u32_check() == 0);
  B_MATH_CHECK(b_math_matrix3u64_check() == 0);
  B_MATH_CHECK(b_math_matrix4f_check() == 0);
  B_MATH_CHECK(b_math_matrix4f32_check() == 0);
  B_MATH_CHECK(b_math_matrix4f64_check() == 0);
  B_MATH_CHECK(b_math_matrix4i8_check() == 0);
  B_MATH_CHECK(b_math_matrix4i16_check() == 0);
  B_MATH_CHECK(b_math_matrix4i32_check() == 0);
  B_MATH_CHECK(b_math_matrix4i64_check() == 0);
  B_MATH_CHECK(b_math_matrix4u8_check() == 0);
  B_MATH_CHECK(b_math_matrix4u16_check() == 0);
  B_MATH_CHECK(b_math_matrix4u32_check() == 0);
  B_MATH_CHECK(b_math_matrix4u64_check() == 0);
  B_MATH_CHECK(b_math_calculusf_check() == 0);
  B_MATH_CHECK(b_math_calculusf32_check() == 0);
  B_MATH_CHECK(b_math_calculusf64_check() == 0);

  return 0;
}
