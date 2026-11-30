#include <nexus.h>

#include "../blaze.h"

extern void blaze_math_reference_bridge_matrix2f_multiply(const BMatrix2f *a, const BMatrix2f *b, BMatrix2f *out);
void        blaze_math_reference_bridge_matrix2f_multiply(const BMatrix2f *a, const BMatrix2f *b, BMatrix2f *out) {
  blaze_matrix2f_multiply(a, b, out);
}

extern void blaze_math_reference_bridge_matrix2f_add(const BMatrix2f *a, const BMatrix2f *b, BMatrix2f *out);
void        blaze_math_reference_bridge_matrix2f_add(const BMatrix2f *a, const BMatrix2f *b, BMatrix2f *out) {
  blaze_matrix2f_add(a, b, out);
}

extern void blaze_math_reference_bridge_matrix2f_subtract(const BMatrix2f *a, const BMatrix2f *b, BMatrix2f *out);
void        blaze_math_reference_bridge_matrix2f_subtract(const BMatrix2f *a, const BMatrix2f *b, BMatrix2f *out) {
  blaze_matrix2f_subtract(a, b, out);
}

extern void blaze_math_reference_bridge_matrix2f_transpose(const BMatrix2f *a, BMatrix2f *out);
void        blaze_math_reference_bridge_matrix2f_transpose(const BMatrix2f *a, BMatrix2f *out) {
  blaze_matrix2f_transpose(a, out);
}

extern void blaze_math_reference_bridge_matrix2f_multiply_scalar(const BMatrix2f *a, f_real scalar, BMatrix2f *out);
void        blaze_math_reference_bridge_matrix2f_multiply_scalar(const BMatrix2f *a, f_real scalar, BMatrix2f *out) {
  blaze_matrix2f_multiply_scalar(a, scalar, out);
}

extern void blaze_math_reference_bridge_matrix2f_vector_apply(const BMatrix2f *a, const BVector2f *b, BVector2f *out);
void        blaze_math_reference_bridge_matrix2f_vector_apply(const BMatrix2f *a, const BVector2f *b, BVector2f *out) {
  blaze_matrix2f_vector_apply(a, b, out);
}

extern f_real blaze_math_reference_bridge_matrix2f_determinant_get(const BMatrix2f *a);
f_real        blaze_math_reference_bridge_matrix2f_determinant_get(const BMatrix2f *a) {
  return blaze_matrix2f_determinant_get(a);
}

extern f_real blaze_math_reference_bridge_vector2f_dot(const BVector2f *a, const BVector2f *b);
f_real        blaze_math_reference_bridge_vector2f_dot(const BVector2f *a, const BVector2f *b) {
  return blaze_vector2f_dot(*a, *b);
}

extern f_real blaze_math_reference_bridge_vector2f_distance(const BVector2f *a, const BVector2f *b);
f_real        blaze_math_reference_bridge_vector2f_distance(const BVector2f *a, const BVector2f *b) {
  return blaze_vector2f_distance(*a, *b);
}

extern boolean blaze_math_reference_bridge_vector2f_normalize(const BVector2f *a, BVector2f *out);
boolean        blaze_math_reference_bridge_vector2f_normalize(const BVector2f *a, BVector2f *out) {
  return blaze_vector2f_normalize(*a, out);
}

extern void blaze_math_reference_bridge_vector2f_lerp(const BVector2f *a, const BVector2f *b, f_real weight, BVector2f *out);
void        blaze_math_reference_bridge_vector2f_lerp(const BVector2f *a, const BVector2f *b, f_real weight, BVector2f *out) {
  *out = blaze_vector2f_lerp(*a, *b, weight);
}

extern f_real blaze_math_reference_bridge_vector2f_cross(const BVector2f *a, const BVector2f *b);
f_real        blaze_math_reference_bridge_vector2f_cross(const BVector2f *a, const BVector2f *b) {
  return blaze_vector2f_cross(*a, *b);
}

extern void blaze_math_reference_bridge_matrix2f32_multiply(const BMatrix2f32 *a, const BMatrix2f32 *b, BMatrix2f32 *out);
void        blaze_math_reference_bridge_matrix2f32_multiply(const BMatrix2f32 *a, const BMatrix2f32 *b, BMatrix2f32 *out) {
  blaze_matrix2f32_multiply(a, b, out);
}

extern void blaze_math_reference_bridge_matrix2f32_add(const BMatrix2f32 *a, const BMatrix2f32 *b, BMatrix2f32 *out);
void        blaze_math_reference_bridge_matrix2f32_add(const BMatrix2f32 *a, const BMatrix2f32 *b, BMatrix2f32 *out) {
  blaze_matrix2f32_add(a, b, out);
}

extern void blaze_math_reference_bridge_matrix2f32_subtract(const BMatrix2f32 *a, const BMatrix2f32 *b, BMatrix2f32 *out);
void        blaze_math_reference_bridge_matrix2f32_subtract(const BMatrix2f32 *a, const BMatrix2f32 *b, BMatrix2f32 *out) {
  blaze_matrix2f32_subtract(a, b, out);
}

extern void blaze_math_reference_bridge_matrix2f32_transpose(const BMatrix2f32 *a, BMatrix2f32 *out);
void        blaze_math_reference_bridge_matrix2f32_transpose(const BMatrix2f32 *a, BMatrix2f32 *out) {
  blaze_matrix2f32_transpose(a, out);
}

extern void blaze_math_reference_bridge_matrix2f32_multiply_scalar(const BMatrix2f32 *a, real32 scalar, BMatrix2f32 *out);
void        blaze_math_reference_bridge_matrix2f32_multiply_scalar(const BMatrix2f32 *a, real32 scalar, BMatrix2f32 *out) {
  blaze_matrix2f32_multiply_scalar(a, scalar, out);
}

extern void blaze_math_reference_bridge_matrix2f32_vector_apply(const BMatrix2f32 *a, const BVector2f32 *b, BVector2f32 *out);
void        blaze_math_reference_bridge_matrix2f32_vector_apply(const BMatrix2f32 *a, const BVector2f32 *b, BVector2f32 *out) {
  blaze_matrix2f32_vector_apply(a, b, out);
}

extern real32 blaze_math_reference_bridge_matrix2f32_determinant_get(const BMatrix2f32 *a);
real32        blaze_math_reference_bridge_matrix2f32_determinant_get(const BMatrix2f32 *a) {
  return blaze_matrix2f32_determinant_get(a);
}

extern real32 blaze_math_reference_bridge_vector2f32_dot(const BVector2f32 *a, const BVector2f32 *b);
real32        blaze_math_reference_bridge_vector2f32_dot(const BVector2f32 *a, const BVector2f32 *b) {
  return blaze_vector2f32_dot(*a, *b);
}

extern real32 blaze_math_reference_bridge_vector2f32_distance(const BVector2f32 *a, const BVector2f32 *b);
real32        blaze_math_reference_bridge_vector2f32_distance(const BVector2f32 *a, const BVector2f32 *b) {
  return blaze_vector2f32_distance(*a, *b);
}

extern boolean blaze_math_reference_bridge_vector2f32_normalize(const BVector2f32 *a, BVector2f32 *out);
boolean        blaze_math_reference_bridge_vector2f32_normalize(const BVector2f32 *a, BVector2f32 *out) {
  return blaze_vector2f32_normalize(*a, out);
}

extern void blaze_math_reference_bridge_vector2f32_lerp(const BVector2f32 *a, const BVector2f32 *b, real32 weight, BVector2f32 *out);
void        blaze_math_reference_bridge_vector2f32_lerp(const BVector2f32 *a, const BVector2f32 *b, real32 weight, BVector2f32 *out) {
  *out = blaze_vector2f32_lerp(*a, *b, weight);
}

extern real32 blaze_math_reference_bridge_vector2f32_cross(const BVector2f32 *a, const BVector2f32 *b);
real32        blaze_math_reference_bridge_vector2f32_cross(const BVector2f32 *a, const BVector2f32 *b) {
  return blaze_vector2f32_cross(*a, *b);
}

extern void blaze_math_reference_bridge_matrix2f64_multiply(const BMatrix2f64 *a, const BMatrix2f64 *b, BMatrix2f64 *out);
void        blaze_math_reference_bridge_matrix2f64_multiply(const BMatrix2f64 *a, const BMatrix2f64 *b, BMatrix2f64 *out) {
  blaze_matrix2f64_multiply(a, b, out);
}

extern void blaze_math_reference_bridge_matrix2f64_add(const BMatrix2f64 *a, const BMatrix2f64 *b, BMatrix2f64 *out);
void        blaze_math_reference_bridge_matrix2f64_add(const BMatrix2f64 *a, const BMatrix2f64 *b, BMatrix2f64 *out) {
  blaze_matrix2f64_add(a, b, out);
}

extern void blaze_math_reference_bridge_matrix2f64_subtract(const BMatrix2f64 *a, const BMatrix2f64 *b, BMatrix2f64 *out);
void        blaze_math_reference_bridge_matrix2f64_subtract(const BMatrix2f64 *a, const BMatrix2f64 *b, BMatrix2f64 *out) {
  blaze_matrix2f64_subtract(a, b, out);
}

extern void blaze_math_reference_bridge_matrix2f64_transpose(const BMatrix2f64 *a, BMatrix2f64 *out);
void        blaze_math_reference_bridge_matrix2f64_transpose(const BMatrix2f64 *a, BMatrix2f64 *out) {
  blaze_matrix2f64_transpose(a, out);
}

extern void blaze_math_reference_bridge_matrix2f64_multiply_scalar(const BMatrix2f64 *a, real64 scalar, BMatrix2f64 *out);
void        blaze_math_reference_bridge_matrix2f64_multiply_scalar(const BMatrix2f64 *a, real64 scalar, BMatrix2f64 *out) {
  blaze_matrix2f64_multiply_scalar(a, scalar, out);
}

extern void blaze_math_reference_bridge_matrix2f64_vector_apply(const BMatrix2f64 *a, const BVector2f64 *b, BVector2f64 *out);
void        blaze_math_reference_bridge_matrix2f64_vector_apply(const BMatrix2f64 *a, const BVector2f64 *b, BVector2f64 *out) {
  blaze_matrix2f64_vector_apply(a, b, out);
}

extern real64 blaze_math_reference_bridge_matrix2f64_determinant_get(const BMatrix2f64 *a);
real64        blaze_math_reference_bridge_matrix2f64_determinant_get(const BMatrix2f64 *a) {
  return blaze_matrix2f64_determinant_get(a);
}

extern real64 blaze_math_reference_bridge_vector2f64_dot(const BVector2f64 *a, const BVector2f64 *b);
real64        blaze_math_reference_bridge_vector2f64_dot(const BVector2f64 *a, const BVector2f64 *b) {
  return blaze_vector2f64_dot(*a, *b);
}

extern real64 blaze_math_reference_bridge_vector2f64_distance(const BVector2f64 *a, const BVector2f64 *b);
real64        blaze_math_reference_bridge_vector2f64_distance(const BVector2f64 *a, const BVector2f64 *b) {
  return blaze_vector2f64_distance(*a, *b);
}

extern boolean blaze_math_reference_bridge_vector2f64_normalize(const BVector2f64 *a, BVector2f64 *out);
boolean        blaze_math_reference_bridge_vector2f64_normalize(const BVector2f64 *a, BVector2f64 *out) {
  return blaze_vector2f64_normalize(*a, out);
}

extern void blaze_math_reference_bridge_vector2f64_lerp(const BVector2f64 *a, const BVector2f64 *b, real64 weight, BVector2f64 *out);
void        blaze_math_reference_bridge_vector2f64_lerp(const BVector2f64 *a, const BVector2f64 *b, real64 weight, BVector2f64 *out) {
  *out = blaze_vector2f64_lerp(*a, *b, weight);
}

extern real64 blaze_math_reference_bridge_vector2f64_cross(const BVector2f64 *a, const BVector2f64 *b);
real64        blaze_math_reference_bridge_vector2f64_cross(const BVector2f64 *a, const BVector2f64 *b) {
  return blaze_vector2f64_cross(*a, *b);
}

extern void blaze_math_reference_bridge_matrix2i8_multiply(const BMatrix2i8 *a, const BMatrix2i8 *b, BMatrix2i8 *out);
void        blaze_math_reference_bridge_matrix2i8_multiply(const BMatrix2i8 *a, const BMatrix2i8 *b, BMatrix2i8 *out) {
  blaze_matrix2i8_multiply(a, b, out);
}

extern void blaze_math_reference_bridge_matrix2i8_add(const BMatrix2i8 *a, const BMatrix2i8 *b, BMatrix2i8 *out);
void        blaze_math_reference_bridge_matrix2i8_add(const BMatrix2i8 *a, const BMatrix2i8 *b, BMatrix2i8 *out) {
  blaze_matrix2i8_add(a, b, out);
}

extern void blaze_math_reference_bridge_matrix2i8_subtract(const BMatrix2i8 *a, const BMatrix2i8 *b, BMatrix2i8 *out);
void        blaze_math_reference_bridge_matrix2i8_subtract(const BMatrix2i8 *a, const BMatrix2i8 *b, BMatrix2i8 *out) {
  blaze_matrix2i8_subtract(a, b, out);
}

extern void blaze_math_reference_bridge_matrix2i8_transpose(const BMatrix2i8 *a, BMatrix2i8 *out);
void        blaze_math_reference_bridge_matrix2i8_transpose(const BMatrix2i8 *a, BMatrix2i8 *out) {
  blaze_matrix2i8_transpose(a, out);
}

extern void blaze_math_reference_bridge_matrix2i8_multiply_scalar(const BMatrix2i8 *a, int8 scalar, BMatrix2i8 *out);
void        blaze_math_reference_bridge_matrix2i8_multiply_scalar(const BMatrix2i8 *a, int8 scalar, BMatrix2i8 *out) {
  blaze_matrix2i8_multiply_scalar(a, scalar, out);
}

extern void blaze_math_reference_bridge_matrix2i8_vector_apply(const BMatrix2i8 *a, const BVector2i8 *b, BVector2i8 *out);
void        blaze_math_reference_bridge_matrix2i8_vector_apply(const BMatrix2i8 *a, const BVector2i8 *b, BVector2i8 *out) {
  blaze_matrix2i8_vector_apply(a, b, out);
}

extern int8 blaze_math_reference_bridge_matrix2i8_determinant_get(const BMatrix2i8 *a);
int8        blaze_math_reference_bridge_matrix2i8_determinant_get(const BMatrix2i8 *a) {
  return blaze_matrix2i8_determinant_get(a);
}

extern int8 blaze_math_reference_bridge_vector2i8_dot(const BVector2i8 *a, const BVector2i8 *b);
int8        blaze_math_reference_bridge_vector2i8_dot(const BVector2i8 *a, const BVector2i8 *b) {
  return blaze_vector2i8_dot(*a, *b);
}

extern real64 blaze_math_reference_bridge_vector2i8_distance(const BVector2i8 *a, const BVector2i8 *b);
real64        blaze_math_reference_bridge_vector2i8_distance(const BVector2i8 *a, const BVector2i8 *b) {
  return blaze_vector2i8_distance(*a, *b);
}

extern void blaze_math_reference_bridge_vector2i8_lerp(const BVector2i8 *a, const BVector2i8 *b, real64 weight, BVector2f64 *out);
void        blaze_math_reference_bridge_vector2i8_lerp(const BVector2i8 *a, const BVector2i8 *b, real64 weight, BVector2f64 *out) {
  *out = blaze_vector2i8_lerp(*a, *b, weight);
}

extern int8 blaze_math_reference_bridge_vector2i8_cross(const BVector2i8 *a, const BVector2i8 *b);
int8        blaze_math_reference_bridge_vector2i8_cross(const BVector2i8 *a, const BVector2i8 *b) {
  return blaze_vector2i8_cross(*a, *b);
}

extern void blaze_math_reference_bridge_matrix2i16_multiply(const BMatrix2i16 *a, const BMatrix2i16 *b, BMatrix2i16 *out);
void        blaze_math_reference_bridge_matrix2i16_multiply(const BMatrix2i16 *a, const BMatrix2i16 *b, BMatrix2i16 *out) {
  blaze_matrix2i16_multiply(a, b, out);
}

extern void blaze_math_reference_bridge_matrix2i16_add(const BMatrix2i16 *a, const BMatrix2i16 *b, BMatrix2i16 *out);
void        blaze_math_reference_bridge_matrix2i16_add(const BMatrix2i16 *a, const BMatrix2i16 *b, BMatrix2i16 *out) {
  blaze_matrix2i16_add(a, b, out);
}

extern void blaze_math_reference_bridge_matrix2i16_subtract(const BMatrix2i16 *a, const BMatrix2i16 *b, BMatrix2i16 *out);
void        blaze_math_reference_bridge_matrix2i16_subtract(const BMatrix2i16 *a, const BMatrix2i16 *b, BMatrix2i16 *out) {
  blaze_matrix2i16_subtract(a, b, out);
}

extern void blaze_math_reference_bridge_matrix2i16_transpose(const BMatrix2i16 *a, BMatrix2i16 *out);
void        blaze_math_reference_bridge_matrix2i16_transpose(const BMatrix2i16 *a, BMatrix2i16 *out) {
  blaze_matrix2i16_transpose(a, out);
}

extern void blaze_math_reference_bridge_matrix2i16_multiply_scalar(const BMatrix2i16 *a, int16 scalar, BMatrix2i16 *out);
void        blaze_math_reference_bridge_matrix2i16_multiply_scalar(const BMatrix2i16 *a, int16 scalar, BMatrix2i16 *out) {
  blaze_matrix2i16_multiply_scalar(a, scalar, out);
}

extern void blaze_math_reference_bridge_matrix2i16_vector_apply(const BMatrix2i16 *a, const BVector2i16 *b, BVector2i16 *out);
void        blaze_math_reference_bridge_matrix2i16_vector_apply(const BMatrix2i16 *a, const BVector2i16 *b, BVector2i16 *out) {
  blaze_matrix2i16_vector_apply(a, b, out);
}

extern int16 blaze_math_reference_bridge_matrix2i16_determinant_get(const BMatrix2i16 *a);
int16        blaze_math_reference_bridge_matrix2i16_determinant_get(const BMatrix2i16 *a) {
  return blaze_matrix2i16_determinant_get(a);
}

extern int16 blaze_math_reference_bridge_vector2i16_dot(const BVector2i16 *a, const BVector2i16 *b);
int16        blaze_math_reference_bridge_vector2i16_dot(const BVector2i16 *a, const BVector2i16 *b) {
  return blaze_vector2i16_dot(*a, *b);
}

extern real64 blaze_math_reference_bridge_vector2i16_distance(const BVector2i16 *a, const BVector2i16 *b);
real64        blaze_math_reference_bridge_vector2i16_distance(const BVector2i16 *a, const BVector2i16 *b) {
  return blaze_vector2i16_distance(*a, *b);
}

extern void blaze_math_reference_bridge_vector2i16_lerp(const BVector2i16 *a, const BVector2i16 *b, real64 weight, BVector2f64 *out);
void        blaze_math_reference_bridge_vector2i16_lerp(const BVector2i16 *a, const BVector2i16 *b, real64 weight, BVector2f64 *out) {
  *out = blaze_vector2i16_lerp(*a, *b, weight);
}

extern int16 blaze_math_reference_bridge_vector2i16_cross(const BVector2i16 *a, const BVector2i16 *b);
int16        blaze_math_reference_bridge_vector2i16_cross(const BVector2i16 *a, const BVector2i16 *b) {
  return blaze_vector2i16_cross(*a, *b);
}

extern void blaze_math_reference_bridge_matrix2i32_multiply(const BMatrix2i32 *a, const BMatrix2i32 *b, BMatrix2i32 *out);
void        blaze_math_reference_bridge_matrix2i32_multiply(const BMatrix2i32 *a, const BMatrix2i32 *b, BMatrix2i32 *out) {
  blaze_matrix2i32_multiply(a, b, out);
}

extern void blaze_math_reference_bridge_matrix2i32_add(const BMatrix2i32 *a, const BMatrix2i32 *b, BMatrix2i32 *out);
void        blaze_math_reference_bridge_matrix2i32_add(const BMatrix2i32 *a, const BMatrix2i32 *b, BMatrix2i32 *out) {
  blaze_matrix2i32_add(a, b, out);
}

extern void blaze_math_reference_bridge_matrix2i32_subtract(const BMatrix2i32 *a, const BMatrix2i32 *b, BMatrix2i32 *out);
void        blaze_math_reference_bridge_matrix2i32_subtract(const BMatrix2i32 *a, const BMatrix2i32 *b, BMatrix2i32 *out) {
  blaze_matrix2i32_subtract(a, b, out);
}

extern void blaze_math_reference_bridge_matrix2i32_transpose(const BMatrix2i32 *a, BMatrix2i32 *out);
void        blaze_math_reference_bridge_matrix2i32_transpose(const BMatrix2i32 *a, BMatrix2i32 *out) {
  blaze_matrix2i32_transpose(a, out);
}

extern void blaze_math_reference_bridge_matrix2i32_multiply_scalar(const BMatrix2i32 *a, int32 scalar, BMatrix2i32 *out);
void        blaze_math_reference_bridge_matrix2i32_multiply_scalar(const BMatrix2i32 *a, int32 scalar, BMatrix2i32 *out) {
  blaze_matrix2i32_multiply_scalar(a, scalar, out);
}

extern void blaze_math_reference_bridge_matrix2i32_vector_apply(const BMatrix2i32 *a, const BVector2i32 *b, BVector2i32 *out);
void        blaze_math_reference_bridge_matrix2i32_vector_apply(const BMatrix2i32 *a, const BVector2i32 *b, BVector2i32 *out) {
  blaze_matrix2i32_vector_apply(a, b, out);
}

extern int32 blaze_math_reference_bridge_matrix2i32_determinant_get(const BMatrix2i32 *a);
int32        blaze_math_reference_bridge_matrix2i32_determinant_get(const BMatrix2i32 *a) {
  return blaze_matrix2i32_determinant_get(a);
}

extern int32 blaze_math_reference_bridge_vector2i32_dot(const BVector2i32 *a, const BVector2i32 *b);
int32        blaze_math_reference_bridge_vector2i32_dot(const BVector2i32 *a, const BVector2i32 *b) {
  return blaze_vector2i32_dot(*a, *b);
}

extern real64 blaze_math_reference_bridge_vector2i32_distance(const BVector2i32 *a, const BVector2i32 *b);
real64        blaze_math_reference_bridge_vector2i32_distance(const BVector2i32 *a, const BVector2i32 *b) {
  return blaze_vector2i32_distance(*a, *b);
}

extern void blaze_math_reference_bridge_vector2i32_lerp(const BVector2i32 *a, const BVector2i32 *b, real64 weight, BVector2f64 *out);
void        blaze_math_reference_bridge_vector2i32_lerp(const BVector2i32 *a, const BVector2i32 *b, real64 weight, BVector2f64 *out) {
  *out = blaze_vector2i32_lerp(*a, *b, weight);
}

extern int32 blaze_math_reference_bridge_vector2i32_cross(const BVector2i32 *a, const BVector2i32 *b);
int32        blaze_math_reference_bridge_vector2i32_cross(const BVector2i32 *a, const BVector2i32 *b) {
  return blaze_vector2i32_cross(*a, *b);
}

extern void blaze_math_reference_bridge_matrix2i64_multiply(const BMatrix2i64 *a, const BMatrix2i64 *b, BMatrix2i64 *out);
void        blaze_math_reference_bridge_matrix2i64_multiply(const BMatrix2i64 *a, const BMatrix2i64 *b, BMatrix2i64 *out) {
  blaze_matrix2i64_multiply(a, b, out);
}

extern void blaze_math_reference_bridge_matrix2i64_add(const BMatrix2i64 *a, const BMatrix2i64 *b, BMatrix2i64 *out);
void        blaze_math_reference_bridge_matrix2i64_add(const BMatrix2i64 *a, const BMatrix2i64 *b, BMatrix2i64 *out) {
  blaze_matrix2i64_add(a, b, out);
}

extern void blaze_math_reference_bridge_matrix2i64_subtract(const BMatrix2i64 *a, const BMatrix2i64 *b, BMatrix2i64 *out);
void        blaze_math_reference_bridge_matrix2i64_subtract(const BMatrix2i64 *a, const BMatrix2i64 *b, BMatrix2i64 *out) {
  blaze_matrix2i64_subtract(a, b, out);
}

extern void blaze_math_reference_bridge_matrix2i64_transpose(const BMatrix2i64 *a, BMatrix2i64 *out);
void        blaze_math_reference_bridge_matrix2i64_transpose(const BMatrix2i64 *a, BMatrix2i64 *out) {
  blaze_matrix2i64_transpose(a, out);
}

extern void blaze_math_reference_bridge_matrix2i64_multiply_scalar(const BMatrix2i64 *a, int64 scalar, BMatrix2i64 *out);
void        blaze_math_reference_bridge_matrix2i64_multiply_scalar(const BMatrix2i64 *a, int64 scalar, BMatrix2i64 *out) {
  blaze_matrix2i64_multiply_scalar(a, scalar, out);
}

extern void blaze_math_reference_bridge_matrix2i64_vector_apply(const BMatrix2i64 *a, const BVector2i64 *b, BVector2i64 *out);
void        blaze_math_reference_bridge_matrix2i64_vector_apply(const BMatrix2i64 *a, const BVector2i64 *b, BVector2i64 *out) {
  blaze_matrix2i64_vector_apply(a, b, out);
}

extern int64 blaze_math_reference_bridge_matrix2i64_determinant_get(const BMatrix2i64 *a);
int64        blaze_math_reference_bridge_matrix2i64_determinant_get(const BMatrix2i64 *a) {
  return blaze_matrix2i64_determinant_get(a);
}

extern int64 blaze_math_reference_bridge_vector2i64_dot(const BVector2i64 *a, const BVector2i64 *b);
int64        blaze_math_reference_bridge_vector2i64_dot(const BVector2i64 *a, const BVector2i64 *b) {
  return blaze_vector2i64_dot(*a, *b);
}

extern real64 blaze_math_reference_bridge_vector2i64_distance(const BVector2i64 *a, const BVector2i64 *b);
real64        blaze_math_reference_bridge_vector2i64_distance(const BVector2i64 *a, const BVector2i64 *b) {
  return blaze_vector2i64_distance(*a, *b);
}

extern void blaze_math_reference_bridge_vector2i64_lerp(const BVector2i64 *a, const BVector2i64 *b, real64 weight, BVector2f64 *out);
void        blaze_math_reference_bridge_vector2i64_lerp(const BVector2i64 *a, const BVector2i64 *b, real64 weight, BVector2f64 *out) {
  *out = blaze_vector2i64_lerp(*a, *b, weight);
}

extern int64 blaze_math_reference_bridge_vector2i64_cross(const BVector2i64 *a, const BVector2i64 *b);
int64        blaze_math_reference_bridge_vector2i64_cross(const BVector2i64 *a, const BVector2i64 *b) {
  return blaze_vector2i64_cross(*a, *b);
}

extern void blaze_math_reference_bridge_matrix2u8_multiply(const BMatrix2u8 *a, const BMatrix2u8 *b, BMatrix2u8 *out);
void        blaze_math_reference_bridge_matrix2u8_multiply(const BMatrix2u8 *a, const BMatrix2u8 *b, BMatrix2u8 *out) {
  blaze_matrix2u8_multiply(a, b, out);
}

extern void blaze_math_reference_bridge_matrix2u8_add(const BMatrix2u8 *a, const BMatrix2u8 *b, BMatrix2u8 *out);
void        blaze_math_reference_bridge_matrix2u8_add(const BMatrix2u8 *a, const BMatrix2u8 *b, BMatrix2u8 *out) {
  blaze_matrix2u8_add(a, b, out);
}

extern void blaze_math_reference_bridge_matrix2u8_subtract(const BMatrix2u8 *a, const BMatrix2u8 *b, BMatrix2u8 *out);
void        blaze_math_reference_bridge_matrix2u8_subtract(const BMatrix2u8 *a, const BMatrix2u8 *b, BMatrix2u8 *out) {
  blaze_matrix2u8_subtract(a, b, out);
}

extern void blaze_math_reference_bridge_matrix2u8_transpose(const BMatrix2u8 *a, BMatrix2u8 *out);
void        blaze_math_reference_bridge_matrix2u8_transpose(const BMatrix2u8 *a, BMatrix2u8 *out) {
  blaze_matrix2u8_transpose(a, out);
}

extern void blaze_math_reference_bridge_matrix2u8_multiply_scalar(const BMatrix2u8 *a, uint8 scalar, BMatrix2u8 *out);
void        blaze_math_reference_bridge_matrix2u8_multiply_scalar(const BMatrix2u8 *a, uint8 scalar, BMatrix2u8 *out) {
  blaze_matrix2u8_multiply_scalar(a, scalar, out);
}

extern void blaze_math_reference_bridge_matrix2u8_vector_apply(const BMatrix2u8 *a, const BVector2u8 *b, BVector2u8 *out);
void        blaze_math_reference_bridge_matrix2u8_vector_apply(const BMatrix2u8 *a, const BVector2u8 *b, BVector2u8 *out) {
  blaze_matrix2u8_vector_apply(a, b, out);
}

extern uint8 blaze_math_reference_bridge_matrix2u8_determinant_get(const BMatrix2u8 *a);
uint8        blaze_math_reference_bridge_matrix2u8_determinant_get(const BMatrix2u8 *a) {
  return blaze_matrix2u8_determinant_get(a);
}

extern uint8 blaze_math_reference_bridge_vector2u8_dot(const BVector2u8 *a, const BVector2u8 *b);
uint8        blaze_math_reference_bridge_vector2u8_dot(const BVector2u8 *a, const BVector2u8 *b) {
  return blaze_vector2u8_dot(*a, *b);
}

extern real64 blaze_math_reference_bridge_vector2u8_distance(const BVector2u8 *a, const BVector2u8 *b);
real64        blaze_math_reference_bridge_vector2u8_distance(const BVector2u8 *a, const BVector2u8 *b) {
  return blaze_vector2u8_distance(*a, *b);
}

extern void blaze_math_reference_bridge_vector2u8_lerp(const BVector2u8 *a, const BVector2u8 *b, real64 weight, BVector2f64 *out);
void        blaze_math_reference_bridge_vector2u8_lerp(const BVector2u8 *a, const BVector2u8 *b, real64 weight, BVector2f64 *out) {
  *out = blaze_vector2u8_lerp(*a, *b, weight);
}

extern void blaze_math_reference_bridge_matrix2u16_multiply(const BMatrix2u16 *a, const BMatrix2u16 *b, BMatrix2u16 *out);
void        blaze_math_reference_bridge_matrix2u16_multiply(const BMatrix2u16 *a, const BMatrix2u16 *b, BMatrix2u16 *out) {
  blaze_matrix2u16_multiply(a, b, out);
}

extern void blaze_math_reference_bridge_matrix2u16_add(const BMatrix2u16 *a, const BMatrix2u16 *b, BMatrix2u16 *out);
void        blaze_math_reference_bridge_matrix2u16_add(const BMatrix2u16 *a, const BMatrix2u16 *b, BMatrix2u16 *out) {
  blaze_matrix2u16_add(a, b, out);
}

extern void blaze_math_reference_bridge_matrix2u16_subtract(const BMatrix2u16 *a, const BMatrix2u16 *b, BMatrix2u16 *out);
void        blaze_math_reference_bridge_matrix2u16_subtract(const BMatrix2u16 *a, const BMatrix2u16 *b, BMatrix2u16 *out) {
  blaze_matrix2u16_subtract(a, b, out);
}

extern void blaze_math_reference_bridge_matrix2u16_transpose(const BMatrix2u16 *a, BMatrix2u16 *out);
void        blaze_math_reference_bridge_matrix2u16_transpose(const BMatrix2u16 *a, BMatrix2u16 *out) {
  blaze_matrix2u16_transpose(a, out);
}

extern void blaze_math_reference_bridge_matrix2u16_multiply_scalar(const BMatrix2u16 *a, uint16 scalar, BMatrix2u16 *out);
void        blaze_math_reference_bridge_matrix2u16_multiply_scalar(const BMatrix2u16 *a, uint16 scalar, BMatrix2u16 *out) {
  blaze_matrix2u16_multiply_scalar(a, scalar, out);
}

extern void blaze_math_reference_bridge_matrix2u16_vector_apply(const BMatrix2u16 *a, const BVector2u16 *b, BVector2u16 *out);
void        blaze_math_reference_bridge_matrix2u16_vector_apply(const BMatrix2u16 *a, const BVector2u16 *b, BVector2u16 *out) {
  blaze_matrix2u16_vector_apply(a, b, out);
}

extern uint16 blaze_math_reference_bridge_matrix2u16_determinant_get(const BMatrix2u16 *a);
uint16        blaze_math_reference_bridge_matrix2u16_determinant_get(const BMatrix2u16 *a) {
  return blaze_matrix2u16_determinant_get(a);
}

extern uint16 blaze_math_reference_bridge_vector2u16_dot(const BVector2u16 *a, const BVector2u16 *b);
uint16        blaze_math_reference_bridge_vector2u16_dot(const BVector2u16 *a, const BVector2u16 *b) {
  return blaze_vector2u16_dot(*a, *b);
}

extern real64 blaze_math_reference_bridge_vector2u16_distance(const BVector2u16 *a, const BVector2u16 *b);
real64        blaze_math_reference_bridge_vector2u16_distance(const BVector2u16 *a, const BVector2u16 *b) {
  return blaze_vector2u16_distance(*a, *b);
}

extern void blaze_math_reference_bridge_vector2u16_lerp(const BVector2u16 *a, const BVector2u16 *b, real64 weight, BVector2f64 *out);
void        blaze_math_reference_bridge_vector2u16_lerp(const BVector2u16 *a, const BVector2u16 *b, real64 weight, BVector2f64 *out) {
  *out = blaze_vector2u16_lerp(*a, *b, weight);
}

extern void blaze_math_reference_bridge_matrix2u32_multiply(const BMatrix2u32 *a, const BMatrix2u32 *b, BMatrix2u32 *out);
void        blaze_math_reference_bridge_matrix2u32_multiply(const BMatrix2u32 *a, const BMatrix2u32 *b, BMatrix2u32 *out) {
  blaze_matrix2u32_multiply(a, b, out);
}

extern void blaze_math_reference_bridge_matrix2u32_add(const BMatrix2u32 *a, const BMatrix2u32 *b, BMatrix2u32 *out);
void        blaze_math_reference_bridge_matrix2u32_add(const BMatrix2u32 *a, const BMatrix2u32 *b, BMatrix2u32 *out) {
  blaze_matrix2u32_add(a, b, out);
}

extern void blaze_math_reference_bridge_matrix2u32_subtract(const BMatrix2u32 *a, const BMatrix2u32 *b, BMatrix2u32 *out);
void        blaze_math_reference_bridge_matrix2u32_subtract(const BMatrix2u32 *a, const BMatrix2u32 *b, BMatrix2u32 *out) {
  blaze_matrix2u32_subtract(a, b, out);
}

extern void blaze_math_reference_bridge_matrix2u32_transpose(const BMatrix2u32 *a, BMatrix2u32 *out);
void        blaze_math_reference_bridge_matrix2u32_transpose(const BMatrix2u32 *a, BMatrix2u32 *out) {
  blaze_matrix2u32_transpose(a, out);
}

extern void blaze_math_reference_bridge_matrix2u32_multiply_scalar(const BMatrix2u32 *a, uint32 scalar, BMatrix2u32 *out);
void        blaze_math_reference_bridge_matrix2u32_multiply_scalar(const BMatrix2u32 *a, uint32 scalar, BMatrix2u32 *out) {
  blaze_matrix2u32_multiply_scalar(a, scalar, out);
}

extern void blaze_math_reference_bridge_matrix2u32_vector_apply(const BMatrix2u32 *a, const BVector2u32 *b, BVector2u32 *out);
void        blaze_math_reference_bridge_matrix2u32_vector_apply(const BMatrix2u32 *a, const BVector2u32 *b, BVector2u32 *out) {
  blaze_matrix2u32_vector_apply(a, b, out);
}

extern uint32 blaze_math_reference_bridge_matrix2u32_determinant_get(const BMatrix2u32 *a);
uint32        blaze_math_reference_bridge_matrix2u32_determinant_get(const BMatrix2u32 *a) {
  return blaze_matrix2u32_determinant_get(a);
}

extern uint32 blaze_math_reference_bridge_vector2u32_dot(const BVector2u32 *a, const BVector2u32 *b);
uint32        blaze_math_reference_bridge_vector2u32_dot(const BVector2u32 *a, const BVector2u32 *b) {
  return blaze_vector2u32_dot(*a, *b);
}

extern real64 blaze_math_reference_bridge_vector2u32_distance(const BVector2u32 *a, const BVector2u32 *b);
real64        blaze_math_reference_bridge_vector2u32_distance(const BVector2u32 *a, const BVector2u32 *b) {
  return blaze_vector2u32_distance(*a, *b);
}

extern void blaze_math_reference_bridge_vector2u32_lerp(const BVector2u32 *a, const BVector2u32 *b, real64 weight, BVector2f64 *out);
void        blaze_math_reference_bridge_vector2u32_lerp(const BVector2u32 *a, const BVector2u32 *b, real64 weight, BVector2f64 *out) {
  *out = blaze_vector2u32_lerp(*a, *b, weight);
}

extern void blaze_math_reference_bridge_matrix2u64_multiply(const BMatrix2u64 *a, const BMatrix2u64 *b, BMatrix2u64 *out);
void        blaze_math_reference_bridge_matrix2u64_multiply(const BMatrix2u64 *a, const BMatrix2u64 *b, BMatrix2u64 *out) {
  blaze_matrix2u64_multiply(a, b, out);
}

extern void blaze_math_reference_bridge_matrix2u64_add(const BMatrix2u64 *a, const BMatrix2u64 *b, BMatrix2u64 *out);
void        blaze_math_reference_bridge_matrix2u64_add(const BMatrix2u64 *a, const BMatrix2u64 *b, BMatrix2u64 *out) {
  blaze_matrix2u64_add(a, b, out);
}

extern void blaze_math_reference_bridge_matrix2u64_subtract(const BMatrix2u64 *a, const BMatrix2u64 *b, BMatrix2u64 *out);
void        blaze_math_reference_bridge_matrix2u64_subtract(const BMatrix2u64 *a, const BMatrix2u64 *b, BMatrix2u64 *out) {
  blaze_matrix2u64_subtract(a, b, out);
}

extern void blaze_math_reference_bridge_matrix2u64_transpose(const BMatrix2u64 *a, BMatrix2u64 *out);
void        blaze_math_reference_bridge_matrix2u64_transpose(const BMatrix2u64 *a, BMatrix2u64 *out) {
  blaze_matrix2u64_transpose(a, out);
}

extern void blaze_math_reference_bridge_matrix2u64_multiply_scalar(const BMatrix2u64 *a, uint64 scalar, BMatrix2u64 *out);
void        blaze_math_reference_bridge_matrix2u64_multiply_scalar(const BMatrix2u64 *a, uint64 scalar, BMatrix2u64 *out) {
  blaze_matrix2u64_multiply_scalar(a, scalar, out);
}

extern void blaze_math_reference_bridge_matrix2u64_vector_apply(const BMatrix2u64 *a, const BVector2u64 *b, BVector2u64 *out);
void        blaze_math_reference_bridge_matrix2u64_vector_apply(const BMatrix2u64 *a, const BVector2u64 *b, BVector2u64 *out) {
  blaze_matrix2u64_vector_apply(a, b, out);
}

extern uint64 blaze_math_reference_bridge_matrix2u64_determinant_get(const BMatrix2u64 *a);
uint64        blaze_math_reference_bridge_matrix2u64_determinant_get(const BMatrix2u64 *a) {
  return blaze_matrix2u64_determinant_get(a);
}

extern uint64 blaze_math_reference_bridge_vector2u64_dot(const BVector2u64 *a, const BVector2u64 *b);
uint64        blaze_math_reference_bridge_vector2u64_dot(const BVector2u64 *a, const BVector2u64 *b) {
  return blaze_vector2u64_dot(*a, *b);
}

extern real64 blaze_math_reference_bridge_vector2u64_distance(const BVector2u64 *a, const BVector2u64 *b);
real64        blaze_math_reference_bridge_vector2u64_distance(const BVector2u64 *a, const BVector2u64 *b) {
  return blaze_vector2u64_distance(*a, *b);
}

extern void blaze_math_reference_bridge_vector2u64_lerp(const BVector2u64 *a, const BVector2u64 *b, real64 weight, BVector2f64 *out);
void        blaze_math_reference_bridge_vector2u64_lerp(const BVector2u64 *a, const BVector2u64 *b, real64 weight, BVector2f64 *out) {
  *out = blaze_vector2u64_lerp(*a, *b, weight);
}

extern void blaze_math_reference_bridge_matrix3f_multiply(const BMatrix3f *a, const BMatrix3f *b, BMatrix3f *out);
void        blaze_math_reference_bridge_matrix3f_multiply(const BMatrix3f *a, const BMatrix3f *b, BMatrix3f *out) {
  blaze_matrix3f_multiply(a, b, out);
}

extern void blaze_math_reference_bridge_matrix3f_add(const BMatrix3f *a, const BMatrix3f *b, BMatrix3f *out);
void        blaze_math_reference_bridge_matrix3f_add(const BMatrix3f *a, const BMatrix3f *b, BMatrix3f *out) {
  blaze_matrix3f_add(a, b, out);
}

extern void blaze_math_reference_bridge_matrix3f_subtract(const BMatrix3f *a, const BMatrix3f *b, BMatrix3f *out);
void        blaze_math_reference_bridge_matrix3f_subtract(const BMatrix3f *a, const BMatrix3f *b, BMatrix3f *out) {
  blaze_matrix3f_subtract(a, b, out);
}

extern void blaze_math_reference_bridge_matrix3f_transpose(const BMatrix3f *a, BMatrix3f *out);
void        blaze_math_reference_bridge_matrix3f_transpose(const BMatrix3f *a, BMatrix3f *out) {
  blaze_matrix3f_transpose(a, out);
}

extern void blaze_math_reference_bridge_matrix3f_multiply_scalar(const BMatrix3f *a, f_real scalar, BMatrix3f *out);
void        blaze_math_reference_bridge_matrix3f_multiply_scalar(const BMatrix3f *a, f_real scalar, BMatrix3f *out) {
  blaze_matrix3f_multiply_scalar(a, scalar, out);
}

extern void blaze_math_reference_bridge_matrix3f_vector_apply(const BMatrix3f *a, const BVector3f *b, BVector3f *out);
void        blaze_math_reference_bridge_matrix3f_vector_apply(const BMatrix3f *a, const BVector3f *b, BVector3f *out) {
  blaze_matrix3f_vector_apply(a, b, out);
}

extern f_real blaze_math_reference_bridge_matrix3f_determinant_get(const BMatrix3f *a);
f_real        blaze_math_reference_bridge_matrix3f_determinant_get(const BMatrix3f *a) {
  return blaze_matrix3f_determinant_get(a);
}

extern f_real blaze_math_reference_bridge_vector3f_dot(const BVector3f *a, const BVector3f *b);
f_real        blaze_math_reference_bridge_vector3f_dot(const BVector3f *a, const BVector3f *b) {
  return blaze_vector3f_dot(*a, *b);
}

extern f_real blaze_math_reference_bridge_vector3f_distance(const BVector3f *a, const BVector3f *b);
f_real        blaze_math_reference_bridge_vector3f_distance(const BVector3f *a, const BVector3f *b) {
  return blaze_vector3f_distance(*a, *b);
}

extern boolean blaze_math_reference_bridge_vector3f_normalize(const BVector3f *a, BVector3f *out);
boolean        blaze_math_reference_bridge_vector3f_normalize(const BVector3f *a, BVector3f *out) {
  return blaze_vector3f_normalize(*a, out);
}

extern void blaze_math_reference_bridge_vector3f_lerp(const BVector3f *a, const BVector3f *b, f_real weight, BVector3f *out);
void        blaze_math_reference_bridge_vector3f_lerp(const BVector3f *a, const BVector3f *b, f_real weight, BVector3f *out) {
  *out = blaze_vector3f_lerp(*a, *b, weight);
}

extern void blaze_math_reference_bridge_vector3f_cross(const BVector3f *a, const BVector3f *b, BVector3f *out);
void        blaze_math_reference_bridge_vector3f_cross(const BVector3f *a, const BVector3f *b, BVector3f *out) {
  *out = blaze_vector3f_cross(*a, *b);
}

extern void blaze_math_reference_bridge_matrix3f32_multiply(const BMatrix3f32 *a, const BMatrix3f32 *b, BMatrix3f32 *out);
void        blaze_math_reference_bridge_matrix3f32_multiply(const BMatrix3f32 *a, const BMatrix3f32 *b, BMatrix3f32 *out) {
  blaze_matrix3f32_multiply(a, b, out);
}

extern void blaze_math_reference_bridge_matrix3f32_add(const BMatrix3f32 *a, const BMatrix3f32 *b, BMatrix3f32 *out);
void        blaze_math_reference_bridge_matrix3f32_add(const BMatrix3f32 *a, const BMatrix3f32 *b, BMatrix3f32 *out) {
  blaze_matrix3f32_add(a, b, out);
}

extern void blaze_math_reference_bridge_matrix3f32_subtract(const BMatrix3f32 *a, const BMatrix3f32 *b, BMatrix3f32 *out);
void        blaze_math_reference_bridge_matrix3f32_subtract(const BMatrix3f32 *a, const BMatrix3f32 *b, BMatrix3f32 *out) {
  blaze_matrix3f32_subtract(a, b, out);
}

extern void blaze_math_reference_bridge_matrix3f32_transpose(const BMatrix3f32 *a, BMatrix3f32 *out);
void        blaze_math_reference_bridge_matrix3f32_transpose(const BMatrix3f32 *a, BMatrix3f32 *out) {
  blaze_matrix3f32_transpose(a, out);
}

extern void blaze_math_reference_bridge_matrix3f32_multiply_scalar(const BMatrix3f32 *a, real32 scalar, BMatrix3f32 *out);
void        blaze_math_reference_bridge_matrix3f32_multiply_scalar(const BMatrix3f32 *a, real32 scalar, BMatrix3f32 *out) {
  blaze_matrix3f32_multiply_scalar(a, scalar, out);
}

extern void blaze_math_reference_bridge_matrix3f32_vector_apply(const BMatrix3f32 *a, const BVector3f32 *b, BVector3f32 *out);
void        blaze_math_reference_bridge_matrix3f32_vector_apply(const BMatrix3f32 *a, const BVector3f32 *b, BVector3f32 *out) {
  blaze_matrix3f32_vector_apply(a, b, out);
}

extern real32 blaze_math_reference_bridge_matrix3f32_determinant_get(const BMatrix3f32 *a);
real32        blaze_math_reference_bridge_matrix3f32_determinant_get(const BMatrix3f32 *a) {
  return blaze_matrix3f32_determinant_get(a);
}

extern real32 blaze_math_reference_bridge_vector3f32_dot(const BVector3f32 *a, const BVector3f32 *b);
real32        blaze_math_reference_bridge_vector3f32_dot(const BVector3f32 *a, const BVector3f32 *b) {
  return blaze_vector3f32_dot(*a, *b);
}

extern real32 blaze_math_reference_bridge_vector3f32_distance(const BVector3f32 *a, const BVector3f32 *b);
real32        blaze_math_reference_bridge_vector3f32_distance(const BVector3f32 *a, const BVector3f32 *b) {
  return blaze_vector3f32_distance(*a, *b);
}

extern boolean blaze_math_reference_bridge_vector3f32_normalize(const BVector3f32 *a, BVector3f32 *out);
boolean        blaze_math_reference_bridge_vector3f32_normalize(const BVector3f32 *a, BVector3f32 *out) {
  return blaze_vector3f32_normalize(*a, out);
}

extern void blaze_math_reference_bridge_vector3f32_lerp(const BVector3f32 *a, const BVector3f32 *b, real32 weight, BVector3f32 *out);
void        blaze_math_reference_bridge_vector3f32_lerp(const BVector3f32 *a, const BVector3f32 *b, real32 weight, BVector3f32 *out) {
  *out = blaze_vector3f32_lerp(*a, *b, weight);
}

extern void blaze_math_reference_bridge_vector3f32_cross(const BVector3f32 *a, const BVector3f32 *b, BVector3f32 *out);
void        blaze_math_reference_bridge_vector3f32_cross(const BVector3f32 *a, const BVector3f32 *b, BVector3f32 *out) {
  *out = blaze_vector3f32_cross(*a, *b);
}

extern void blaze_math_reference_bridge_matrix3f64_multiply(const BMatrix3f64 *a, const BMatrix3f64 *b, BMatrix3f64 *out);
void        blaze_math_reference_bridge_matrix3f64_multiply(const BMatrix3f64 *a, const BMatrix3f64 *b, BMatrix3f64 *out) {
  blaze_matrix3f64_multiply(a, b, out);
}

extern void blaze_math_reference_bridge_matrix3f64_add(const BMatrix3f64 *a, const BMatrix3f64 *b, BMatrix3f64 *out);
void        blaze_math_reference_bridge_matrix3f64_add(const BMatrix3f64 *a, const BMatrix3f64 *b, BMatrix3f64 *out) {
  blaze_matrix3f64_add(a, b, out);
}

extern void blaze_math_reference_bridge_matrix3f64_subtract(const BMatrix3f64 *a, const BMatrix3f64 *b, BMatrix3f64 *out);
void        blaze_math_reference_bridge_matrix3f64_subtract(const BMatrix3f64 *a, const BMatrix3f64 *b, BMatrix3f64 *out) {
  blaze_matrix3f64_subtract(a, b, out);
}

extern void blaze_math_reference_bridge_matrix3f64_transpose(const BMatrix3f64 *a, BMatrix3f64 *out);
void        blaze_math_reference_bridge_matrix3f64_transpose(const BMatrix3f64 *a, BMatrix3f64 *out) {
  blaze_matrix3f64_transpose(a, out);
}

extern void blaze_math_reference_bridge_matrix3f64_multiply_scalar(const BMatrix3f64 *a, real64 scalar, BMatrix3f64 *out);
void        blaze_math_reference_bridge_matrix3f64_multiply_scalar(const BMatrix3f64 *a, real64 scalar, BMatrix3f64 *out) {
  blaze_matrix3f64_multiply_scalar(a, scalar, out);
}

extern void blaze_math_reference_bridge_matrix3f64_vector_apply(const BMatrix3f64 *a, const BVector3f64 *b, BVector3f64 *out);
void        blaze_math_reference_bridge_matrix3f64_vector_apply(const BMatrix3f64 *a, const BVector3f64 *b, BVector3f64 *out) {
  blaze_matrix3f64_vector_apply(a, b, out);
}

extern real64 blaze_math_reference_bridge_matrix3f64_determinant_get(const BMatrix3f64 *a);
real64        blaze_math_reference_bridge_matrix3f64_determinant_get(const BMatrix3f64 *a) {
  return blaze_matrix3f64_determinant_get(a);
}

extern real64 blaze_math_reference_bridge_vector3f64_dot(const BVector3f64 *a, const BVector3f64 *b);
real64        blaze_math_reference_bridge_vector3f64_dot(const BVector3f64 *a, const BVector3f64 *b) {
  return blaze_vector3f64_dot(*a, *b);
}

extern real64 blaze_math_reference_bridge_vector3f64_distance(const BVector3f64 *a, const BVector3f64 *b);
real64        blaze_math_reference_bridge_vector3f64_distance(const BVector3f64 *a, const BVector3f64 *b) {
  return blaze_vector3f64_distance(*a, *b);
}

extern boolean blaze_math_reference_bridge_vector3f64_normalize(const BVector3f64 *a, BVector3f64 *out);
boolean        blaze_math_reference_bridge_vector3f64_normalize(const BVector3f64 *a, BVector3f64 *out) {
  return blaze_vector3f64_normalize(*a, out);
}

extern void blaze_math_reference_bridge_vector3f64_lerp(const BVector3f64 *a, const BVector3f64 *b, real64 weight, BVector3f64 *out);
void        blaze_math_reference_bridge_vector3f64_lerp(const BVector3f64 *a, const BVector3f64 *b, real64 weight, BVector3f64 *out) {
  *out = blaze_vector3f64_lerp(*a, *b, weight);
}

extern void blaze_math_reference_bridge_vector3f64_cross(const BVector3f64 *a, const BVector3f64 *b, BVector3f64 *out);
void        blaze_math_reference_bridge_vector3f64_cross(const BVector3f64 *a, const BVector3f64 *b, BVector3f64 *out) {
  *out = blaze_vector3f64_cross(*a, *b);
}

extern void blaze_math_reference_bridge_matrix3i8_multiply(const BMatrix3i8 *a, const BMatrix3i8 *b, BMatrix3i8 *out);
void        blaze_math_reference_bridge_matrix3i8_multiply(const BMatrix3i8 *a, const BMatrix3i8 *b, BMatrix3i8 *out) {
  blaze_matrix3i8_multiply(a, b, out);
}

extern void blaze_math_reference_bridge_matrix3i8_add(const BMatrix3i8 *a, const BMatrix3i8 *b, BMatrix3i8 *out);
void        blaze_math_reference_bridge_matrix3i8_add(const BMatrix3i8 *a, const BMatrix3i8 *b, BMatrix3i8 *out) {
  blaze_matrix3i8_add(a, b, out);
}

extern void blaze_math_reference_bridge_matrix3i8_subtract(const BMatrix3i8 *a, const BMatrix3i8 *b, BMatrix3i8 *out);
void        blaze_math_reference_bridge_matrix3i8_subtract(const BMatrix3i8 *a, const BMatrix3i8 *b, BMatrix3i8 *out) {
  blaze_matrix3i8_subtract(a, b, out);
}

extern void blaze_math_reference_bridge_matrix3i8_transpose(const BMatrix3i8 *a, BMatrix3i8 *out);
void        blaze_math_reference_bridge_matrix3i8_transpose(const BMatrix3i8 *a, BMatrix3i8 *out) {
  blaze_matrix3i8_transpose(a, out);
}

extern void blaze_math_reference_bridge_matrix3i8_multiply_scalar(const BMatrix3i8 *a, int8 scalar, BMatrix3i8 *out);
void        blaze_math_reference_bridge_matrix3i8_multiply_scalar(const BMatrix3i8 *a, int8 scalar, BMatrix3i8 *out) {
  blaze_matrix3i8_multiply_scalar(a, scalar, out);
}

extern void blaze_math_reference_bridge_matrix3i8_vector_apply(const BMatrix3i8 *a, const BVector3i8 *b, BVector3i8 *out);
void        blaze_math_reference_bridge_matrix3i8_vector_apply(const BMatrix3i8 *a, const BVector3i8 *b, BVector3i8 *out) {
  blaze_matrix3i8_vector_apply(a, b, out);
}

extern int8 blaze_math_reference_bridge_matrix3i8_determinant_get(const BMatrix3i8 *a);
int8        blaze_math_reference_bridge_matrix3i8_determinant_get(const BMatrix3i8 *a) {
  return blaze_matrix3i8_determinant_get(a);
}

extern int8 blaze_math_reference_bridge_vector3i8_dot(const BVector3i8 *a, const BVector3i8 *b);
int8        blaze_math_reference_bridge_vector3i8_dot(const BVector3i8 *a, const BVector3i8 *b) {
  return blaze_vector3i8_dot(*a, *b);
}

extern real64 blaze_math_reference_bridge_vector3i8_distance(const BVector3i8 *a, const BVector3i8 *b);
real64        blaze_math_reference_bridge_vector3i8_distance(const BVector3i8 *a, const BVector3i8 *b) {
  return blaze_vector3i8_distance(*a, *b);
}

extern void blaze_math_reference_bridge_vector3i8_lerp(const BVector3i8 *a, const BVector3i8 *b, real64 weight, BVector3f64 *out);
void        blaze_math_reference_bridge_vector3i8_lerp(const BVector3i8 *a, const BVector3i8 *b, real64 weight, BVector3f64 *out) {
  *out = blaze_vector3i8_lerp(*a, *b, weight);
}

extern void blaze_math_reference_bridge_vector3i8_cross(const BVector3i8 *a, const BVector3i8 *b, BVector3i8 *out);
void        blaze_math_reference_bridge_vector3i8_cross(const BVector3i8 *a, const BVector3i8 *b, BVector3i8 *out) {
  *out = blaze_vector3i8_cross(*a, *b);
}

extern void blaze_math_reference_bridge_matrix3i16_multiply(const BMatrix3i16 *a, const BMatrix3i16 *b, BMatrix3i16 *out);
void        blaze_math_reference_bridge_matrix3i16_multiply(const BMatrix3i16 *a, const BMatrix3i16 *b, BMatrix3i16 *out) {
  blaze_matrix3i16_multiply(a, b, out);
}

extern void blaze_math_reference_bridge_matrix3i16_add(const BMatrix3i16 *a, const BMatrix3i16 *b, BMatrix3i16 *out);
void        blaze_math_reference_bridge_matrix3i16_add(const BMatrix3i16 *a, const BMatrix3i16 *b, BMatrix3i16 *out) {
  blaze_matrix3i16_add(a, b, out);
}

extern void blaze_math_reference_bridge_matrix3i16_subtract(const BMatrix3i16 *a, const BMatrix3i16 *b, BMatrix3i16 *out);
void        blaze_math_reference_bridge_matrix3i16_subtract(const BMatrix3i16 *a, const BMatrix3i16 *b, BMatrix3i16 *out) {
  blaze_matrix3i16_subtract(a, b, out);
}

extern void blaze_math_reference_bridge_matrix3i16_transpose(const BMatrix3i16 *a, BMatrix3i16 *out);
void        blaze_math_reference_bridge_matrix3i16_transpose(const BMatrix3i16 *a, BMatrix3i16 *out) {
  blaze_matrix3i16_transpose(a, out);
}

extern void blaze_math_reference_bridge_matrix3i16_multiply_scalar(const BMatrix3i16 *a, int16 scalar, BMatrix3i16 *out);
void        blaze_math_reference_bridge_matrix3i16_multiply_scalar(const BMatrix3i16 *a, int16 scalar, BMatrix3i16 *out) {
  blaze_matrix3i16_multiply_scalar(a, scalar, out);
}

extern void blaze_math_reference_bridge_matrix3i16_vector_apply(const BMatrix3i16 *a, const BVector3i16 *b, BVector3i16 *out);
void        blaze_math_reference_bridge_matrix3i16_vector_apply(const BMatrix3i16 *a, const BVector3i16 *b, BVector3i16 *out) {
  blaze_matrix3i16_vector_apply(a, b, out);
}

extern int16 blaze_math_reference_bridge_matrix3i16_determinant_get(const BMatrix3i16 *a);
int16        blaze_math_reference_bridge_matrix3i16_determinant_get(const BMatrix3i16 *a) {
  return blaze_matrix3i16_determinant_get(a);
}

extern int16 blaze_math_reference_bridge_vector3i16_dot(const BVector3i16 *a, const BVector3i16 *b);
int16        blaze_math_reference_bridge_vector3i16_dot(const BVector3i16 *a, const BVector3i16 *b) {
  return blaze_vector3i16_dot(*a, *b);
}

extern real64 blaze_math_reference_bridge_vector3i16_distance(const BVector3i16 *a, const BVector3i16 *b);
real64        blaze_math_reference_bridge_vector3i16_distance(const BVector3i16 *a, const BVector3i16 *b) {
  return blaze_vector3i16_distance(*a, *b);
}

extern void blaze_math_reference_bridge_vector3i16_lerp(const BVector3i16 *a, const BVector3i16 *b, real64 weight, BVector3f64 *out);
void        blaze_math_reference_bridge_vector3i16_lerp(const BVector3i16 *a, const BVector3i16 *b, real64 weight, BVector3f64 *out) {
  *out = blaze_vector3i16_lerp(*a, *b, weight);
}

extern void blaze_math_reference_bridge_vector3i16_cross(const BVector3i16 *a, const BVector3i16 *b, BVector3i16 *out);
void        blaze_math_reference_bridge_vector3i16_cross(const BVector3i16 *a, const BVector3i16 *b, BVector3i16 *out) {
  *out = blaze_vector3i16_cross(*a, *b);
}

extern void blaze_math_reference_bridge_matrix3i32_multiply(const BMatrix3i32 *a, const BMatrix3i32 *b, BMatrix3i32 *out);
void        blaze_math_reference_bridge_matrix3i32_multiply(const BMatrix3i32 *a, const BMatrix3i32 *b, BMatrix3i32 *out) {
  blaze_matrix3i32_multiply(a, b, out);
}

extern void blaze_math_reference_bridge_matrix3i32_add(const BMatrix3i32 *a, const BMatrix3i32 *b, BMatrix3i32 *out);
void        blaze_math_reference_bridge_matrix3i32_add(const BMatrix3i32 *a, const BMatrix3i32 *b, BMatrix3i32 *out) {
  blaze_matrix3i32_add(a, b, out);
}

extern void blaze_math_reference_bridge_matrix3i32_subtract(const BMatrix3i32 *a, const BMatrix3i32 *b, BMatrix3i32 *out);
void        blaze_math_reference_bridge_matrix3i32_subtract(const BMatrix3i32 *a, const BMatrix3i32 *b, BMatrix3i32 *out) {
  blaze_matrix3i32_subtract(a, b, out);
}

extern void blaze_math_reference_bridge_matrix3i32_transpose(const BMatrix3i32 *a, BMatrix3i32 *out);
void        blaze_math_reference_bridge_matrix3i32_transpose(const BMatrix3i32 *a, BMatrix3i32 *out) {
  blaze_matrix3i32_transpose(a, out);
}

extern void blaze_math_reference_bridge_matrix3i32_multiply_scalar(const BMatrix3i32 *a, int32 scalar, BMatrix3i32 *out);
void        blaze_math_reference_bridge_matrix3i32_multiply_scalar(const BMatrix3i32 *a, int32 scalar, BMatrix3i32 *out) {
  blaze_matrix3i32_multiply_scalar(a, scalar, out);
}

extern void blaze_math_reference_bridge_matrix3i32_vector_apply(const BMatrix3i32 *a, const BVector3i32 *b, BVector3i32 *out);
void        blaze_math_reference_bridge_matrix3i32_vector_apply(const BMatrix3i32 *a, const BVector3i32 *b, BVector3i32 *out) {
  blaze_matrix3i32_vector_apply(a, b, out);
}

extern int32 blaze_math_reference_bridge_matrix3i32_determinant_get(const BMatrix3i32 *a);
int32        blaze_math_reference_bridge_matrix3i32_determinant_get(const BMatrix3i32 *a) {
  return blaze_matrix3i32_determinant_get(a);
}

extern int32 blaze_math_reference_bridge_vector3i32_dot(const BVector3i32 *a, const BVector3i32 *b);
int32        blaze_math_reference_bridge_vector3i32_dot(const BVector3i32 *a, const BVector3i32 *b) {
  return blaze_vector3i32_dot(*a, *b);
}

extern real64 blaze_math_reference_bridge_vector3i32_distance(const BVector3i32 *a, const BVector3i32 *b);
real64        blaze_math_reference_bridge_vector3i32_distance(const BVector3i32 *a, const BVector3i32 *b) {
  return blaze_vector3i32_distance(*a, *b);
}

extern void blaze_math_reference_bridge_vector3i32_lerp(const BVector3i32 *a, const BVector3i32 *b, real64 weight, BVector3f64 *out);
void        blaze_math_reference_bridge_vector3i32_lerp(const BVector3i32 *a, const BVector3i32 *b, real64 weight, BVector3f64 *out) {
  *out = blaze_vector3i32_lerp(*a, *b, weight);
}

extern void blaze_math_reference_bridge_vector3i32_cross(const BVector3i32 *a, const BVector3i32 *b, BVector3i32 *out);
void        blaze_math_reference_bridge_vector3i32_cross(const BVector3i32 *a, const BVector3i32 *b, BVector3i32 *out) {
  *out = blaze_vector3i32_cross(*a, *b);
}

extern void blaze_math_reference_bridge_matrix3i64_multiply(const BMatrix3i64 *a, const BMatrix3i64 *b, BMatrix3i64 *out);
void        blaze_math_reference_bridge_matrix3i64_multiply(const BMatrix3i64 *a, const BMatrix3i64 *b, BMatrix3i64 *out) {
  blaze_matrix3i64_multiply(a, b, out);
}

extern void blaze_math_reference_bridge_matrix3i64_add(const BMatrix3i64 *a, const BMatrix3i64 *b, BMatrix3i64 *out);
void        blaze_math_reference_bridge_matrix3i64_add(const BMatrix3i64 *a, const BMatrix3i64 *b, BMatrix3i64 *out) {
  blaze_matrix3i64_add(a, b, out);
}

extern void blaze_math_reference_bridge_matrix3i64_subtract(const BMatrix3i64 *a, const BMatrix3i64 *b, BMatrix3i64 *out);
void        blaze_math_reference_bridge_matrix3i64_subtract(const BMatrix3i64 *a, const BMatrix3i64 *b, BMatrix3i64 *out) {
  blaze_matrix3i64_subtract(a, b, out);
}

extern void blaze_math_reference_bridge_matrix3i64_transpose(const BMatrix3i64 *a, BMatrix3i64 *out);
void        blaze_math_reference_bridge_matrix3i64_transpose(const BMatrix3i64 *a, BMatrix3i64 *out) {
  blaze_matrix3i64_transpose(a, out);
}

extern void blaze_math_reference_bridge_matrix3i64_multiply_scalar(const BMatrix3i64 *a, int64 scalar, BMatrix3i64 *out);
void        blaze_math_reference_bridge_matrix3i64_multiply_scalar(const BMatrix3i64 *a, int64 scalar, BMatrix3i64 *out) {
  blaze_matrix3i64_multiply_scalar(a, scalar, out);
}

extern void blaze_math_reference_bridge_matrix3i64_vector_apply(const BMatrix3i64 *a, const BVector3i64 *b, BVector3i64 *out);
void        blaze_math_reference_bridge_matrix3i64_vector_apply(const BMatrix3i64 *a, const BVector3i64 *b, BVector3i64 *out) {
  blaze_matrix3i64_vector_apply(a, b, out);
}

extern int64 blaze_math_reference_bridge_matrix3i64_determinant_get(const BMatrix3i64 *a);
int64        blaze_math_reference_bridge_matrix3i64_determinant_get(const BMatrix3i64 *a) {
  return blaze_matrix3i64_determinant_get(a);
}

extern int64 blaze_math_reference_bridge_vector3i64_dot(const BVector3i64 *a, const BVector3i64 *b);
int64        blaze_math_reference_bridge_vector3i64_dot(const BVector3i64 *a, const BVector3i64 *b) {
  return blaze_vector3i64_dot(*a, *b);
}

extern real64 blaze_math_reference_bridge_vector3i64_distance(const BVector3i64 *a, const BVector3i64 *b);
real64        blaze_math_reference_bridge_vector3i64_distance(const BVector3i64 *a, const BVector3i64 *b) {
  return blaze_vector3i64_distance(*a, *b);
}

extern void blaze_math_reference_bridge_vector3i64_lerp(const BVector3i64 *a, const BVector3i64 *b, real64 weight, BVector3f64 *out);
void        blaze_math_reference_bridge_vector3i64_lerp(const BVector3i64 *a, const BVector3i64 *b, real64 weight, BVector3f64 *out) {
  *out = blaze_vector3i64_lerp(*a, *b, weight);
}

extern void blaze_math_reference_bridge_vector3i64_cross(const BVector3i64 *a, const BVector3i64 *b, BVector3i64 *out);
void        blaze_math_reference_bridge_vector3i64_cross(const BVector3i64 *a, const BVector3i64 *b, BVector3i64 *out) {
  *out = blaze_vector3i64_cross(*a, *b);
}

extern void blaze_math_reference_bridge_matrix3u8_multiply(const BMatrix3u8 *a, const BMatrix3u8 *b, BMatrix3u8 *out);
void        blaze_math_reference_bridge_matrix3u8_multiply(const BMatrix3u8 *a, const BMatrix3u8 *b, BMatrix3u8 *out) {
  blaze_matrix3u8_multiply(a, b, out);
}

extern void blaze_math_reference_bridge_matrix3u8_add(const BMatrix3u8 *a, const BMatrix3u8 *b, BMatrix3u8 *out);
void        blaze_math_reference_bridge_matrix3u8_add(const BMatrix3u8 *a, const BMatrix3u8 *b, BMatrix3u8 *out) {
  blaze_matrix3u8_add(a, b, out);
}

extern void blaze_math_reference_bridge_matrix3u8_subtract(const BMatrix3u8 *a, const BMatrix3u8 *b, BMatrix3u8 *out);
void        blaze_math_reference_bridge_matrix3u8_subtract(const BMatrix3u8 *a, const BMatrix3u8 *b, BMatrix3u8 *out) {
  blaze_matrix3u8_subtract(a, b, out);
}

extern void blaze_math_reference_bridge_matrix3u8_transpose(const BMatrix3u8 *a, BMatrix3u8 *out);
void        blaze_math_reference_bridge_matrix3u8_transpose(const BMatrix3u8 *a, BMatrix3u8 *out) {
  blaze_matrix3u8_transpose(a, out);
}

extern void blaze_math_reference_bridge_matrix3u8_multiply_scalar(const BMatrix3u8 *a, uint8 scalar, BMatrix3u8 *out);
void        blaze_math_reference_bridge_matrix3u8_multiply_scalar(const BMatrix3u8 *a, uint8 scalar, BMatrix3u8 *out) {
  blaze_matrix3u8_multiply_scalar(a, scalar, out);
}

extern void blaze_math_reference_bridge_matrix3u8_vector_apply(const BMatrix3u8 *a, const BVector3u8 *b, BVector3u8 *out);
void        blaze_math_reference_bridge_matrix3u8_vector_apply(const BMatrix3u8 *a, const BVector3u8 *b, BVector3u8 *out) {
  blaze_matrix3u8_vector_apply(a, b, out);
}

extern uint8 blaze_math_reference_bridge_matrix3u8_determinant_get(const BMatrix3u8 *a);
uint8        blaze_math_reference_bridge_matrix3u8_determinant_get(const BMatrix3u8 *a) {
  return blaze_matrix3u8_determinant_get(a);
}

extern uint8 blaze_math_reference_bridge_vector3u8_dot(const BVector3u8 *a, const BVector3u8 *b);
uint8        blaze_math_reference_bridge_vector3u8_dot(const BVector3u8 *a, const BVector3u8 *b) {
  return blaze_vector3u8_dot(*a, *b);
}

extern real64 blaze_math_reference_bridge_vector3u8_distance(const BVector3u8 *a, const BVector3u8 *b);
real64        blaze_math_reference_bridge_vector3u8_distance(const BVector3u8 *a, const BVector3u8 *b) {
  return blaze_vector3u8_distance(*a, *b);
}

extern void blaze_math_reference_bridge_vector3u8_lerp(const BVector3u8 *a, const BVector3u8 *b, real64 weight, BVector3f64 *out);
void        blaze_math_reference_bridge_vector3u8_lerp(const BVector3u8 *a, const BVector3u8 *b, real64 weight, BVector3f64 *out) {
  *out = blaze_vector3u8_lerp(*a, *b, weight);
}

extern void blaze_math_reference_bridge_matrix3u16_multiply(const BMatrix3u16 *a, const BMatrix3u16 *b, BMatrix3u16 *out);
void        blaze_math_reference_bridge_matrix3u16_multiply(const BMatrix3u16 *a, const BMatrix3u16 *b, BMatrix3u16 *out) {
  blaze_matrix3u16_multiply(a, b, out);
}

extern void blaze_math_reference_bridge_matrix3u16_add(const BMatrix3u16 *a, const BMatrix3u16 *b, BMatrix3u16 *out);
void        blaze_math_reference_bridge_matrix3u16_add(const BMatrix3u16 *a, const BMatrix3u16 *b, BMatrix3u16 *out) {
  blaze_matrix3u16_add(a, b, out);
}

extern void blaze_math_reference_bridge_matrix3u16_subtract(const BMatrix3u16 *a, const BMatrix3u16 *b, BMatrix3u16 *out);
void        blaze_math_reference_bridge_matrix3u16_subtract(const BMatrix3u16 *a, const BMatrix3u16 *b, BMatrix3u16 *out) {
  blaze_matrix3u16_subtract(a, b, out);
}

extern void blaze_math_reference_bridge_matrix3u16_transpose(const BMatrix3u16 *a, BMatrix3u16 *out);
void        blaze_math_reference_bridge_matrix3u16_transpose(const BMatrix3u16 *a, BMatrix3u16 *out) {
  blaze_matrix3u16_transpose(a, out);
}

extern void blaze_math_reference_bridge_matrix3u16_multiply_scalar(const BMatrix3u16 *a, uint16 scalar, BMatrix3u16 *out);
void        blaze_math_reference_bridge_matrix3u16_multiply_scalar(const BMatrix3u16 *a, uint16 scalar, BMatrix3u16 *out) {
  blaze_matrix3u16_multiply_scalar(a, scalar, out);
}

extern void blaze_math_reference_bridge_matrix3u16_vector_apply(const BMatrix3u16 *a, const BVector3u16 *b, BVector3u16 *out);
void        blaze_math_reference_bridge_matrix3u16_vector_apply(const BMatrix3u16 *a, const BVector3u16 *b, BVector3u16 *out) {
  blaze_matrix3u16_vector_apply(a, b, out);
}

extern uint16 blaze_math_reference_bridge_matrix3u16_determinant_get(const BMatrix3u16 *a);
uint16        blaze_math_reference_bridge_matrix3u16_determinant_get(const BMatrix3u16 *a) {
  return blaze_matrix3u16_determinant_get(a);
}

extern uint16 blaze_math_reference_bridge_vector3u16_dot(const BVector3u16 *a, const BVector3u16 *b);
uint16        blaze_math_reference_bridge_vector3u16_dot(const BVector3u16 *a, const BVector3u16 *b) {
  return blaze_vector3u16_dot(*a, *b);
}

extern real64 blaze_math_reference_bridge_vector3u16_distance(const BVector3u16 *a, const BVector3u16 *b);
real64        blaze_math_reference_bridge_vector3u16_distance(const BVector3u16 *a, const BVector3u16 *b) {
  return blaze_vector3u16_distance(*a, *b);
}

extern void blaze_math_reference_bridge_vector3u16_lerp(const BVector3u16 *a, const BVector3u16 *b, real64 weight, BVector3f64 *out);
void        blaze_math_reference_bridge_vector3u16_lerp(const BVector3u16 *a, const BVector3u16 *b, real64 weight, BVector3f64 *out) {
  *out = blaze_vector3u16_lerp(*a, *b, weight);
}

extern void blaze_math_reference_bridge_matrix3u32_multiply(const BMatrix3u32 *a, const BMatrix3u32 *b, BMatrix3u32 *out);
void        blaze_math_reference_bridge_matrix3u32_multiply(const BMatrix3u32 *a, const BMatrix3u32 *b, BMatrix3u32 *out) {
  blaze_matrix3u32_multiply(a, b, out);
}

extern void blaze_math_reference_bridge_matrix3u32_add(const BMatrix3u32 *a, const BMatrix3u32 *b, BMatrix3u32 *out);
void        blaze_math_reference_bridge_matrix3u32_add(const BMatrix3u32 *a, const BMatrix3u32 *b, BMatrix3u32 *out) {
  blaze_matrix3u32_add(a, b, out);
}

extern void blaze_math_reference_bridge_matrix3u32_subtract(const BMatrix3u32 *a, const BMatrix3u32 *b, BMatrix3u32 *out);
void        blaze_math_reference_bridge_matrix3u32_subtract(const BMatrix3u32 *a, const BMatrix3u32 *b, BMatrix3u32 *out) {
  blaze_matrix3u32_subtract(a, b, out);
}

extern void blaze_math_reference_bridge_matrix3u32_transpose(const BMatrix3u32 *a, BMatrix3u32 *out);
void        blaze_math_reference_bridge_matrix3u32_transpose(const BMatrix3u32 *a, BMatrix3u32 *out) {
  blaze_matrix3u32_transpose(a, out);
}

extern void blaze_math_reference_bridge_matrix3u32_multiply_scalar(const BMatrix3u32 *a, uint32 scalar, BMatrix3u32 *out);
void        blaze_math_reference_bridge_matrix3u32_multiply_scalar(const BMatrix3u32 *a, uint32 scalar, BMatrix3u32 *out) {
  blaze_matrix3u32_multiply_scalar(a, scalar, out);
}

extern void blaze_math_reference_bridge_matrix3u32_vector_apply(const BMatrix3u32 *a, const BVector3u32 *b, BVector3u32 *out);
void        blaze_math_reference_bridge_matrix3u32_vector_apply(const BMatrix3u32 *a, const BVector3u32 *b, BVector3u32 *out) {
  blaze_matrix3u32_vector_apply(a, b, out);
}

extern uint32 blaze_math_reference_bridge_matrix3u32_determinant_get(const BMatrix3u32 *a);
uint32        blaze_math_reference_bridge_matrix3u32_determinant_get(const BMatrix3u32 *a) {
  return blaze_matrix3u32_determinant_get(a);
}

extern uint32 blaze_math_reference_bridge_vector3u32_dot(const BVector3u32 *a, const BVector3u32 *b);
uint32        blaze_math_reference_bridge_vector3u32_dot(const BVector3u32 *a, const BVector3u32 *b) {
  return blaze_vector3u32_dot(*a, *b);
}

extern real64 blaze_math_reference_bridge_vector3u32_distance(const BVector3u32 *a, const BVector3u32 *b);
real64        blaze_math_reference_bridge_vector3u32_distance(const BVector3u32 *a, const BVector3u32 *b) {
  return blaze_vector3u32_distance(*a, *b);
}

extern void blaze_math_reference_bridge_vector3u32_lerp(const BVector3u32 *a, const BVector3u32 *b, real64 weight, BVector3f64 *out);
void        blaze_math_reference_bridge_vector3u32_lerp(const BVector3u32 *a, const BVector3u32 *b, real64 weight, BVector3f64 *out) {
  *out = blaze_vector3u32_lerp(*a, *b, weight);
}

extern void blaze_math_reference_bridge_matrix3u64_multiply(const BMatrix3u64 *a, const BMatrix3u64 *b, BMatrix3u64 *out);
void        blaze_math_reference_bridge_matrix3u64_multiply(const BMatrix3u64 *a, const BMatrix3u64 *b, BMatrix3u64 *out) {
  blaze_matrix3u64_multiply(a, b, out);
}

extern void blaze_math_reference_bridge_matrix3u64_add(const BMatrix3u64 *a, const BMatrix3u64 *b, BMatrix3u64 *out);
void        blaze_math_reference_bridge_matrix3u64_add(const BMatrix3u64 *a, const BMatrix3u64 *b, BMatrix3u64 *out) {
  blaze_matrix3u64_add(a, b, out);
}

extern void blaze_math_reference_bridge_matrix3u64_subtract(const BMatrix3u64 *a, const BMatrix3u64 *b, BMatrix3u64 *out);
void        blaze_math_reference_bridge_matrix3u64_subtract(const BMatrix3u64 *a, const BMatrix3u64 *b, BMatrix3u64 *out) {
  blaze_matrix3u64_subtract(a, b, out);
}

extern void blaze_math_reference_bridge_matrix3u64_transpose(const BMatrix3u64 *a, BMatrix3u64 *out);
void        blaze_math_reference_bridge_matrix3u64_transpose(const BMatrix3u64 *a, BMatrix3u64 *out) {
  blaze_matrix3u64_transpose(a, out);
}

extern void blaze_math_reference_bridge_matrix3u64_multiply_scalar(const BMatrix3u64 *a, uint64 scalar, BMatrix3u64 *out);
void        blaze_math_reference_bridge_matrix3u64_multiply_scalar(const BMatrix3u64 *a, uint64 scalar, BMatrix3u64 *out) {
  blaze_matrix3u64_multiply_scalar(a, scalar, out);
}

extern void blaze_math_reference_bridge_matrix3u64_vector_apply(const BMatrix3u64 *a, const BVector3u64 *b, BVector3u64 *out);
void        blaze_math_reference_bridge_matrix3u64_vector_apply(const BMatrix3u64 *a, const BVector3u64 *b, BVector3u64 *out) {
  blaze_matrix3u64_vector_apply(a, b, out);
}

extern uint64 blaze_math_reference_bridge_matrix3u64_determinant_get(const BMatrix3u64 *a);
uint64        blaze_math_reference_bridge_matrix3u64_determinant_get(const BMatrix3u64 *a) {
  return blaze_matrix3u64_determinant_get(a);
}

extern uint64 blaze_math_reference_bridge_vector3u64_dot(const BVector3u64 *a, const BVector3u64 *b);
uint64        blaze_math_reference_bridge_vector3u64_dot(const BVector3u64 *a, const BVector3u64 *b) {
  return blaze_vector3u64_dot(*a, *b);
}

extern real64 blaze_math_reference_bridge_vector3u64_distance(const BVector3u64 *a, const BVector3u64 *b);
real64        blaze_math_reference_bridge_vector3u64_distance(const BVector3u64 *a, const BVector3u64 *b) {
  return blaze_vector3u64_distance(*a, *b);
}

extern void blaze_math_reference_bridge_vector3u64_lerp(const BVector3u64 *a, const BVector3u64 *b, real64 weight, BVector3f64 *out);
void        blaze_math_reference_bridge_vector3u64_lerp(const BVector3u64 *a, const BVector3u64 *b, real64 weight, BVector3f64 *out) {
  *out = blaze_vector3u64_lerp(*a, *b, weight);
}

extern void blaze_math_reference_bridge_matrix4f_multiply(const BMatrix4f *a, const BMatrix4f *b, BMatrix4f *out);
void        blaze_math_reference_bridge_matrix4f_multiply(const BMatrix4f *a, const BMatrix4f *b, BMatrix4f *out) {
  blaze_matrix4f_multiply(a, b, out);
}

extern void blaze_math_reference_bridge_matrix4f_add(const BMatrix4f *a, const BMatrix4f *b, BMatrix4f *out);
void        blaze_math_reference_bridge_matrix4f_add(const BMatrix4f *a, const BMatrix4f *b, BMatrix4f *out) {
  blaze_matrix4f_add(a, b, out);
}

extern void blaze_math_reference_bridge_matrix4f_subtract(const BMatrix4f *a, const BMatrix4f *b, BMatrix4f *out);
void        blaze_math_reference_bridge_matrix4f_subtract(const BMatrix4f *a, const BMatrix4f *b, BMatrix4f *out) {
  blaze_matrix4f_subtract(a, b, out);
}

extern void blaze_math_reference_bridge_matrix4f_transpose(const BMatrix4f *a, BMatrix4f *out);
void        blaze_math_reference_bridge_matrix4f_transpose(const BMatrix4f *a, BMatrix4f *out) {
  blaze_matrix4f_transpose(a, out);
}

extern void blaze_math_reference_bridge_matrix4f_multiply_scalar(const BMatrix4f *a, f_real scalar, BMatrix4f *out);
void        blaze_math_reference_bridge_matrix4f_multiply_scalar(const BMatrix4f *a, f_real scalar, BMatrix4f *out) {
  blaze_matrix4f_multiply_scalar(a, scalar, out);
}

extern void blaze_math_reference_bridge_matrix4f_vector_apply(const BMatrix4f *a, const BVector4f *b, BVector4f *out);
void        blaze_math_reference_bridge_matrix4f_vector_apply(const BMatrix4f *a, const BVector4f *b, BVector4f *out) {
  blaze_matrix4f_vector_apply(a, b, out);
}

extern f_real blaze_math_reference_bridge_matrix4f_determinant_get(const BMatrix4f *a);
f_real        blaze_math_reference_bridge_matrix4f_determinant_get(const BMatrix4f *a) {
  return blaze_matrix4f_determinant_get(a);
}

extern f_real blaze_math_reference_bridge_vector4f_dot(const BVector4f *a, const BVector4f *b);
f_real        blaze_math_reference_bridge_vector4f_dot(const BVector4f *a, const BVector4f *b) {
  return blaze_vector4f_dot(*a, *b);
}

extern f_real blaze_math_reference_bridge_vector4f_distance(const BVector4f *a, const BVector4f *b);
f_real        blaze_math_reference_bridge_vector4f_distance(const BVector4f *a, const BVector4f *b) {
  return blaze_vector4f_distance(*a, *b);
}

extern boolean blaze_math_reference_bridge_vector4f_normalize(const BVector4f *a, BVector4f *out);
boolean        blaze_math_reference_bridge_vector4f_normalize(const BVector4f *a, BVector4f *out) {
  return blaze_vector4f_normalize(*a, out);
}

extern void blaze_math_reference_bridge_vector4f_lerp(const BVector4f *a, const BVector4f *b, f_real weight, BVector4f *out);
void        blaze_math_reference_bridge_vector4f_lerp(const BVector4f *a, const BVector4f *b, f_real weight, BVector4f *out) {
  *out = blaze_vector4f_lerp(*a, *b, weight);
}

extern void blaze_math_reference_bridge_matrix4f32_multiply(const BMatrix4f32 *a, const BMatrix4f32 *b, BMatrix4f32 *out);
void        blaze_math_reference_bridge_matrix4f32_multiply(const BMatrix4f32 *a, const BMatrix4f32 *b, BMatrix4f32 *out) {
  blaze_matrix4f32_multiply(a, b, out);
}

extern void blaze_math_reference_bridge_matrix4f32_add(const BMatrix4f32 *a, const BMatrix4f32 *b, BMatrix4f32 *out);
void        blaze_math_reference_bridge_matrix4f32_add(const BMatrix4f32 *a, const BMatrix4f32 *b, BMatrix4f32 *out) {
  blaze_matrix4f32_add(a, b, out);
}

extern void blaze_math_reference_bridge_matrix4f32_subtract(const BMatrix4f32 *a, const BMatrix4f32 *b, BMatrix4f32 *out);
void        blaze_math_reference_bridge_matrix4f32_subtract(const BMatrix4f32 *a, const BMatrix4f32 *b, BMatrix4f32 *out) {
  blaze_matrix4f32_subtract(a, b, out);
}

extern void blaze_math_reference_bridge_matrix4f32_transpose(const BMatrix4f32 *a, BMatrix4f32 *out);
void        blaze_math_reference_bridge_matrix4f32_transpose(const BMatrix4f32 *a, BMatrix4f32 *out) {
  blaze_matrix4f32_transpose(a, out);
}

extern void blaze_math_reference_bridge_matrix4f32_multiply_scalar(const BMatrix4f32 *a, real32 scalar, BMatrix4f32 *out);
void        blaze_math_reference_bridge_matrix4f32_multiply_scalar(const BMatrix4f32 *a, real32 scalar, BMatrix4f32 *out) {
  blaze_matrix4f32_multiply_scalar(a, scalar, out);
}

extern void blaze_math_reference_bridge_matrix4f32_vector_apply(const BMatrix4f32 *a, const BVector4f32 *b, BVector4f32 *out);
void        blaze_math_reference_bridge_matrix4f32_vector_apply(const BMatrix4f32 *a, const BVector4f32 *b, BVector4f32 *out) {
  blaze_matrix4f32_vector_apply(a, b, out);
}

extern real32 blaze_math_reference_bridge_matrix4f32_determinant_get(const BMatrix4f32 *a);
real32        blaze_math_reference_bridge_matrix4f32_determinant_get(const BMatrix4f32 *a) {
  return blaze_matrix4f32_determinant_get(a);
}

extern real32 blaze_math_reference_bridge_vector4f32_dot(const BVector4f32 *a, const BVector4f32 *b);
real32        blaze_math_reference_bridge_vector4f32_dot(const BVector4f32 *a, const BVector4f32 *b) {
  return blaze_vector4f32_dot(*a, *b);
}

extern real32 blaze_math_reference_bridge_vector4f32_distance(const BVector4f32 *a, const BVector4f32 *b);
real32        blaze_math_reference_bridge_vector4f32_distance(const BVector4f32 *a, const BVector4f32 *b) {
  return blaze_vector4f32_distance(*a, *b);
}

extern boolean blaze_math_reference_bridge_vector4f32_normalize(const BVector4f32 *a, BVector4f32 *out);
boolean        blaze_math_reference_bridge_vector4f32_normalize(const BVector4f32 *a, BVector4f32 *out) {
  return blaze_vector4f32_normalize(*a, out);
}

extern void blaze_math_reference_bridge_vector4f32_lerp(const BVector4f32 *a, const BVector4f32 *b, real32 weight, BVector4f32 *out);
void        blaze_math_reference_bridge_vector4f32_lerp(const BVector4f32 *a, const BVector4f32 *b, real32 weight, BVector4f32 *out) {
  *out = blaze_vector4f32_lerp(*a, *b, weight);
}

extern void blaze_math_reference_bridge_matrix4f64_multiply(const BMatrix4f64 *a, const BMatrix4f64 *b, BMatrix4f64 *out);
void        blaze_math_reference_bridge_matrix4f64_multiply(const BMatrix4f64 *a, const BMatrix4f64 *b, BMatrix4f64 *out) {
  blaze_matrix4f64_multiply(a, b, out);
}

extern void blaze_math_reference_bridge_matrix4f64_add(const BMatrix4f64 *a, const BMatrix4f64 *b, BMatrix4f64 *out);
void        blaze_math_reference_bridge_matrix4f64_add(const BMatrix4f64 *a, const BMatrix4f64 *b, BMatrix4f64 *out) {
  blaze_matrix4f64_add(a, b, out);
}

extern void blaze_math_reference_bridge_matrix4f64_subtract(const BMatrix4f64 *a, const BMatrix4f64 *b, BMatrix4f64 *out);
void        blaze_math_reference_bridge_matrix4f64_subtract(const BMatrix4f64 *a, const BMatrix4f64 *b, BMatrix4f64 *out) {
  blaze_matrix4f64_subtract(a, b, out);
}

extern void blaze_math_reference_bridge_matrix4f64_transpose(const BMatrix4f64 *a, BMatrix4f64 *out);
void        blaze_math_reference_bridge_matrix4f64_transpose(const BMatrix4f64 *a, BMatrix4f64 *out) {
  blaze_matrix4f64_transpose(a, out);
}

extern void blaze_math_reference_bridge_matrix4f64_multiply_scalar(const BMatrix4f64 *a, real64 scalar, BMatrix4f64 *out);
void        blaze_math_reference_bridge_matrix4f64_multiply_scalar(const BMatrix4f64 *a, real64 scalar, BMatrix4f64 *out) {
  blaze_matrix4f64_multiply_scalar(a, scalar, out);
}

extern void blaze_math_reference_bridge_matrix4f64_vector_apply(const BMatrix4f64 *a, const BVector4f64 *b, BVector4f64 *out);
void        blaze_math_reference_bridge_matrix4f64_vector_apply(const BMatrix4f64 *a, const BVector4f64 *b, BVector4f64 *out) {
  blaze_matrix4f64_vector_apply(a, b, out);
}

extern real64 blaze_math_reference_bridge_matrix4f64_determinant_get(const BMatrix4f64 *a);
real64        blaze_math_reference_bridge_matrix4f64_determinant_get(const BMatrix4f64 *a) {
  return blaze_matrix4f64_determinant_get(a);
}

extern real64 blaze_math_reference_bridge_vector4f64_dot(const BVector4f64 *a, const BVector4f64 *b);
real64        blaze_math_reference_bridge_vector4f64_dot(const BVector4f64 *a, const BVector4f64 *b) {
  return blaze_vector4f64_dot(*a, *b);
}

extern real64 blaze_math_reference_bridge_vector4f64_distance(const BVector4f64 *a, const BVector4f64 *b);
real64        blaze_math_reference_bridge_vector4f64_distance(const BVector4f64 *a, const BVector4f64 *b) {
  return blaze_vector4f64_distance(*a, *b);
}

extern boolean blaze_math_reference_bridge_vector4f64_normalize(const BVector4f64 *a, BVector4f64 *out);
boolean        blaze_math_reference_bridge_vector4f64_normalize(const BVector4f64 *a, BVector4f64 *out) {
  return blaze_vector4f64_normalize(*a, out);
}

extern void blaze_math_reference_bridge_vector4f64_lerp(const BVector4f64 *a, const BVector4f64 *b, real64 weight, BVector4f64 *out);
void        blaze_math_reference_bridge_vector4f64_lerp(const BVector4f64 *a, const BVector4f64 *b, real64 weight, BVector4f64 *out) {
  *out = blaze_vector4f64_lerp(*a, *b, weight);
}

extern void blaze_math_reference_bridge_matrix4i8_multiply(const BMatrix4i8 *a, const BMatrix4i8 *b, BMatrix4i8 *out);
void        blaze_math_reference_bridge_matrix4i8_multiply(const BMatrix4i8 *a, const BMatrix4i8 *b, BMatrix4i8 *out) {
  blaze_matrix4i8_multiply(a, b, out);
}

extern void blaze_math_reference_bridge_matrix4i8_add(const BMatrix4i8 *a, const BMatrix4i8 *b, BMatrix4i8 *out);
void        blaze_math_reference_bridge_matrix4i8_add(const BMatrix4i8 *a, const BMatrix4i8 *b, BMatrix4i8 *out) {
  blaze_matrix4i8_add(a, b, out);
}

extern void blaze_math_reference_bridge_matrix4i8_subtract(const BMatrix4i8 *a, const BMatrix4i8 *b, BMatrix4i8 *out);
void        blaze_math_reference_bridge_matrix4i8_subtract(const BMatrix4i8 *a, const BMatrix4i8 *b, BMatrix4i8 *out) {
  blaze_matrix4i8_subtract(a, b, out);
}

extern void blaze_math_reference_bridge_matrix4i8_transpose(const BMatrix4i8 *a, BMatrix4i8 *out);
void        blaze_math_reference_bridge_matrix4i8_transpose(const BMatrix4i8 *a, BMatrix4i8 *out) {
  blaze_matrix4i8_transpose(a, out);
}

extern void blaze_math_reference_bridge_matrix4i8_multiply_scalar(const BMatrix4i8 *a, int8 scalar, BMatrix4i8 *out);
void        blaze_math_reference_bridge_matrix4i8_multiply_scalar(const BMatrix4i8 *a, int8 scalar, BMatrix4i8 *out) {
  blaze_matrix4i8_multiply_scalar(a, scalar, out);
}

extern void blaze_math_reference_bridge_matrix4i8_vector_apply(const BMatrix4i8 *a, const BVector4i8 *b, BVector4i8 *out);
void        blaze_math_reference_bridge_matrix4i8_vector_apply(const BMatrix4i8 *a, const BVector4i8 *b, BVector4i8 *out) {
  blaze_matrix4i8_vector_apply(a, b, out);
}

extern int8 blaze_math_reference_bridge_matrix4i8_determinant_get(const BMatrix4i8 *a);
int8        blaze_math_reference_bridge_matrix4i8_determinant_get(const BMatrix4i8 *a) {
  return blaze_matrix4i8_determinant_get(a);
}

extern int8 blaze_math_reference_bridge_vector4i8_dot(const BVector4i8 *a, const BVector4i8 *b);
int8        blaze_math_reference_bridge_vector4i8_dot(const BVector4i8 *a, const BVector4i8 *b) {
  return blaze_vector4i8_dot(*a, *b);
}

extern real64 blaze_math_reference_bridge_vector4i8_distance(const BVector4i8 *a, const BVector4i8 *b);
real64        blaze_math_reference_bridge_vector4i8_distance(const BVector4i8 *a, const BVector4i8 *b) {
  return blaze_vector4i8_distance(*a, *b);
}

extern void blaze_math_reference_bridge_vector4i8_lerp(const BVector4i8 *a, const BVector4i8 *b, real64 weight, BVector4f64 *out);
void        blaze_math_reference_bridge_vector4i8_lerp(const BVector4i8 *a, const BVector4i8 *b, real64 weight, BVector4f64 *out) {
  *out = blaze_vector4i8_lerp(*a, *b, weight);
}

extern void blaze_math_reference_bridge_matrix4i16_multiply(const BMatrix4i16 *a, const BMatrix4i16 *b, BMatrix4i16 *out);
void        blaze_math_reference_bridge_matrix4i16_multiply(const BMatrix4i16 *a, const BMatrix4i16 *b, BMatrix4i16 *out) {
  blaze_matrix4i16_multiply(a, b, out);
}

extern void blaze_math_reference_bridge_matrix4i16_add(const BMatrix4i16 *a, const BMatrix4i16 *b, BMatrix4i16 *out);
void        blaze_math_reference_bridge_matrix4i16_add(const BMatrix4i16 *a, const BMatrix4i16 *b, BMatrix4i16 *out) {
  blaze_matrix4i16_add(a, b, out);
}

extern void blaze_math_reference_bridge_matrix4i16_subtract(const BMatrix4i16 *a, const BMatrix4i16 *b, BMatrix4i16 *out);
void        blaze_math_reference_bridge_matrix4i16_subtract(const BMatrix4i16 *a, const BMatrix4i16 *b, BMatrix4i16 *out) {
  blaze_matrix4i16_subtract(a, b, out);
}

extern void blaze_math_reference_bridge_matrix4i16_transpose(const BMatrix4i16 *a, BMatrix4i16 *out);
void        blaze_math_reference_bridge_matrix4i16_transpose(const BMatrix4i16 *a, BMatrix4i16 *out) {
  blaze_matrix4i16_transpose(a, out);
}

extern void blaze_math_reference_bridge_matrix4i16_multiply_scalar(const BMatrix4i16 *a, int16 scalar, BMatrix4i16 *out);
void        blaze_math_reference_bridge_matrix4i16_multiply_scalar(const BMatrix4i16 *a, int16 scalar, BMatrix4i16 *out) {
  blaze_matrix4i16_multiply_scalar(a, scalar, out);
}

extern void blaze_math_reference_bridge_matrix4i16_vector_apply(const BMatrix4i16 *a, const BVector4i16 *b, BVector4i16 *out);
void        blaze_math_reference_bridge_matrix4i16_vector_apply(const BMatrix4i16 *a, const BVector4i16 *b, BVector4i16 *out) {
  blaze_matrix4i16_vector_apply(a, b, out);
}

extern int16 blaze_math_reference_bridge_matrix4i16_determinant_get(const BMatrix4i16 *a);
int16        blaze_math_reference_bridge_matrix4i16_determinant_get(const BMatrix4i16 *a) {
  return blaze_matrix4i16_determinant_get(a);
}

extern int16 blaze_math_reference_bridge_vector4i16_dot(const BVector4i16 *a, const BVector4i16 *b);
int16        blaze_math_reference_bridge_vector4i16_dot(const BVector4i16 *a, const BVector4i16 *b) {
  return blaze_vector4i16_dot(*a, *b);
}

extern real64 blaze_math_reference_bridge_vector4i16_distance(const BVector4i16 *a, const BVector4i16 *b);
real64        blaze_math_reference_bridge_vector4i16_distance(const BVector4i16 *a, const BVector4i16 *b) {
  return blaze_vector4i16_distance(*a, *b);
}

extern void blaze_math_reference_bridge_vector4i16_lerp(const BVector4i16 *a, const BVector4i16 *b, real64 weight, BVector4f64 *out);
void        blaze_math_reference_bridge_vector4i16_lerp(const BVector4i16 *a, const BVector4i16 *b, real64 weight, BVector4f64 *out) {
  *out = blaze_vector4i16_lerp(*a, *b, weight);
}

extern void blaze_math_reference_bridge_matrix4i32_multiply(const BMatrix4i32 *a, const BMatrix4i32 *b, BMatrix4i32 *out);
void        blaze_math_reference_bridge_matrix4i32_multiply(const BMatrix4i32 *a, const BMatrix4i32 *b, BMatrix4i32 *out) {
  blaze_matrix4i32_multiply(a, b, out);
}

extern void blaze_math_reference_bridge_matrix4i32_add(const BMatrix4i32 *a, const BMatrix4i32 *b, BMatrix4i32 *out);
void        blaze_math_reference_bridge_matrix4i32_add(const BMatrix4i32 *a, const BMatrix4i32 *b, BMatrix4i32 *out) {
  blaze_matrix4i32_add(a, b, out);
}

extern void blaze_math_reference_bridge_matrix4i32_subtract(const BMatrix4i32 *a, const BMatrix4i32 *b, BMatrix4i32 *out);
void        blaze_math_reference_bridge_matrix4i32_subtract(const BMatrix4i32 *a, const BMatrix4i32 *b, BMatrix4i32 *out) {
  blaze_matrix4i32_subtract(a, b, out);
}

extern void blaze_math_reference_bridge_matrix4i32_transpose(const BMatrix4i32 *a, BMatrix4i32 *out);
void        blaze_math_reference_bridge_matrix4i32_transpose(const BMatrix4i32 *a, BMatrix4i32 *out) {
  blaze_matrix4i32_transpose(a, out);
}

extern void blaze_math_reference_bridge_matrix4i32_multiply_scalar(const BMatrix4i32 *a, int32 scalar, BMatrix4i32 *out);
void        blaze_math_reference_bridge_matrix4i32_multiply_scalar(const BMatrix4i32 *a, int32 scalar, BMatrix4i32 *out) {
  blaze_matrix4i32_multiply_scalar(a, scalar, out);
}

extern void blaze_math_reference_bridge_matrix4i32_vector_apply(const BMatrix4i32 *a, const BVector4i32 *b, BVector4i32 *out);
void        blaze_math_reference_bridge_matrix4i32_vector_apply(const BMatrix4i32 *a, const BVector4i32 *b, BVector4i32 *out) {
  blaze_matrix4i32_vector_apply(a, b, out);
}

extern int32 blaze_math_reference_bridge_matrix4i32_determinant_get(const BMatrix4i32 *a);
int32        blaze_math_reference_bridge_matrix4i32_determinant_get(const BMatrix4i32 *a) {
  return blaze_matrix4i32_determinant_get(a);
}

extern int32 blaze_math_reference_bridge_vector4i32_dot(const BVector4i32 *a, const BVector4i32 *b);
int32        blaze_math_reference_bridge_vector4i32_dot(const BVector4i32 *a, const BVector4i32 *b) {
  return blaze_vector4i32_dot(*a, *b);
}

extern real64 blaze_math_reference_bridge_vector4i32_distance(const BVector4i32 *a, const BVector4i32 *b);
real64        blaze_math_reference_bridge_vector4i32_distance(const BVector4i32 *a, const BVector4i32 *b) {
  return blaze_vector4i32_distance(*a, *b);
}

extern void blaze_math_reference_bridge_vector4i32_lerp(const BVector4i32 *a, const BVector4i32 *b, real64 weight, BVector4f64 *out);
void        blaze_math_reference_bridge_vector4i32_lerp(const BVector4i32 *a, const BVector4i32 *b, real64 weight, BVector4f64 *out) {
  *out = blaze_vector4i32_lerp(*a, *b, weight);
}

extern void blaze_math_reference_bridge_matrix4i64_multiply(const BMatrix4i64 *a, const BMatrix4i64 *b, BMatrix4i64 *out);
void        blaze_math_reference_bridge_matrix4i64_multiply(const BMatrix4i64 *a, const BMatrix4i64 *b, BMatrix4i64 *out) {
  blaze_matrix4i64_multiply(a, b, out);
}

extern void blaze_math_reference_bridge_matrix4i64_add(const BMatrix4i64 *a, const BMatrix4i64 *b, BMatrix4i64 *out);
void        blaze_math_reference_bridge_matrix4i64_add(const BMatrix4i64 *a, const BMatrix4i64 *b, BMatrix4i64 *out) {
  blaze_matrix4i64_add(a, b, out);
}

extern void blaze_math_reference_bridge_matrix4i64_subtract(const BMatrix4i64 *a, const BMatrix4i64 *b, BMatrix4i64 *out);
void        blaze_math_reference_bridge_matrix4i64_subtract(const BMatrix4i64 *a, const BMatrix4i64 *b, BMatrix4i64 *out) {
  blaze_matrix4i64_subtract(a, b, out);
}

extern void blaze_math_reference_bridge_matrix4i64_transpose(const BMatrix4i64 *a, BMatrix4i64 *out);
void        blaze_math_reference_bridge_matrix4i64_transpose(const BMatrix4i64 *a, BMatrix4i64 *out) {
  blaze_matrix4i64_transpose(a, out);
}

extern void blaze_math_reference_bridge_matrix4i64_multiply_scalar(const BMatrix4i64 *a, int64 scalar, BMatrix4i64 *out);
void        blaze_math_reference_bridge_matrix4i64_multiply_scalar(const BMatrix4i64 *a, int64 scalar, BMatrix4i64 *out) {
  blaze_matrix4i64_multiply_scalar(a, scalar, out);
}

extern void blaze_math_reference_bridge_matrix4i64_vector_apply(const BMatrix4i64 *a, const BVector4i64 *b, BVector4i64 *out);
void        blaze_math_reference_bridge_matrix4i64_vector_apply(const BMatrix4i64 *a, const BVector4i64 *b, BVector4i64 *out) {
  blaze_matrix4i64_vector_apply(a, b, out);
}

extern int64 blaze_math_reference_bridge_matrix4i64_determinant_get(const BMatrix4i64 *a);
int64        blaze_math_reference_bridge_matrix4i64_determinant_get(const BMatrix4i64 *a) {
  return blaze_matrix4i64_determinant_get(a);
}

extern int64 blaze_math_reference_bridge_vector4i64_dot(const BVector4i64 *a, const BVector4i64 *b);
int64        blaze_math_reference_bridge_vector4i64_dot(const BVector4i64 *a, const BVector4i64 *b) {
  return blaze_vector4i64_dot(*a, *b);
}

extern real64 blaze_math_reference_bridge_vector4i64_distance(const BVector4i64 *a, const BVector4i64 *b);
real64        blaze_math_reference_bridge_vector4i64_distance(const BVector4i64 *a, const BVector4i64 *b) {
  return blaze_vector4i64_distance(*a, *b);
}

extern void blaze_math_reference_bridge_vector4i64_lerp(const BVector4i64 *a, const BVector4i64 *b, real64 weight, BVector4f64 *out);
void        blaze_math_reference_bridge_vector4i64_lerp(const BVector4i64 *a, const BVector4i64 *b, real64 weight, BVector4f64 *out) {
  *out = blaze_vector4i64_lerp(*a, *b, weight);
}

extern void blaze_math_reference_bridge_matrix4u8_multiply(const BMatrix4u8 *a, const BMatrix4u8 *b, BMatrix4u8 *out);
void        blaze_math_reference_bridge_matrix4u8_multiply(const BMatrix4u8 *a, const BMatrix4u8 *b, BMatrix4u8 *out) {
  blaze_matrix4u8_multiply(a, b, out);
}

extern void blaze_math_reference_bridge_matrix4u8_add(const BMatrix4u8 *a, const BMatrix4u8 *b, BMatrix4u8 *out);
void        blaze_math_reference_bridge_matrix4u8_add(const BMatrix4u8 *a, const BMatrix4u8 *b, BMatrix4u8 *out) {
  blaze_matrix4u8_add(a, b, out);
}

extern void blaze_math_reference_bridge_matrix4u8_subtract(const BMatrix4u8 *a, const BMatrix4u8 *b, BMatrix4u8 *out);
void        blaze_math_reference_bridge_matrix4u8_subtract(const BMatrix4u8 *a, const BMatrix4u8 *b, BMatrix4u8 *out) {
  blaze_matrix4u8_subtract(a, b, out);
}

extern void blaze_math_reference_bridge_matrix4u8_transpose(const BMatrix4u8 *a, BMatrix4u8 *out);
void        blaze_math_reference_bridge_matrix4u8_transpose(const BMatrix4u8 *a, BMatrix4u8 *out) {
  blaze_matrix4u8_transpose(a, out);
}

extern void blaze_math_reference_bridge_matrix4u8_multiply_scalar(const BMatrix4u8 *a, uint8 scalar, BMatrix4u8 *out);
void        blaze_math_reference_bridge_matrix4u8_multiply_scalar(const BMatrix4u8 *a, uint8 scalar, BMatrix4u8 *out) {
  blaze_matrix4u8_multiply_scalar(a, scalar, out);
}

extern void blaze_math_reference_bridge_matrix4u8_vector_apply(const BMatrix4u8 *a, const BVector4u8 *b, BVector4u8 *out);
void        blaze_math_reference_bridge_matrix4u8_vector_apply(const BMatrix4u8 *a, const BVector4u8 *b, BVector4u8 *out) {
  blaze_matrix4u8_vector_apply(a, b, out);
}

extern uint8 blaze_math_reference_bridge_matrix4u8_determinant_get(const BMatrix4u8 *a);
uint8        blaze_math_reference_bridge_matrix4u8_determinant_get(const BMatrix4u8 *a) {
  return blaze_matrix4u8_determinant_get(a);
}

extern uint8 blaze_math_reference_bridge_vector4u8_dot(const BVector4u8 *a, const BVector4u8 *b);
uint8        blaze_math_reference_bridge_vector4u8_dot(const BVector4u8 *a, const BVector4u8 *b) {
  return blaze_vector4u8_dot(*a, *b);
}

extern real64 blaze_math_reference_bridge_vector4u8_distance(const BVector4u8 *a, const BVector4u8 *b);
real64        blaze_math_reference_bridge_vector4u8_distance(const BVector4u8 *a, const BVector4u8 *b) {
  return blaze_vector4u8_distance(*a, *b);
}

extern void blaze_math_reference_bridge_vector4u8_lerp(const BVector4u8 *a, const BVector4u8 *b, real64 weight, BVector4f64 *out);
void        blaze_math_reference_bridge_vector4u8_lerp(const BVector4u8 *a, const BVector4u8 *b, real64 weight, BVector4f64 *out) {
  *out = blaze_vector4u8_lerp(*a, *b, weight);
}

extern void blaze_math_reference_bridge_matrix4u16_multiply(const BMatrix4u16 *a, const BMatrix4u16 *b, BMatrix4u16 *out);
void        blaze_math_reference_bridge_matrix4u16_multiply(const BMatrix4u16 *a, const BMatrix4u16 *b, BMatrix4u16 *out) {
  blaze_matrix4u16_multiply(a, b, out);
}

extern void blaze_math_reference_bridge_matrix4u16_add(const BMatrix4u16 *a, const BMatrix4u16 *b, BMatrix4u16 *out);
void        blaze_math_reference_bridge_matrix4u16_add(const BMatrix4u16 *a, const BMatrix4u16 *b, BMatrix4u16 *out) {
  blaze_matrix4u16_add(a, b, out);
}

extern void blaze_math_reference_bridge_matrix4u16_subtract(const BMatrix4u16 *a, const BMatrix4u16 *b, BMatrix4u16 *out);
void        blaze_math_reference_bridge_matrix4u16_subtract(const BMatrix4u16 *a, const BMatrix4u16 *b, BMatrix4u16 *out) {
  blaze_matrix4u16_subtract(a, b, out);
}

extern void blaze_math_reference_bridge_matrix4u16_transpose(const BMatrix4u16 *a, BMatrix4u16 *out);
void        blaze_math_reference_bridge_matrix4u16_transpose(const BMatrix4u16 *a, BMatrix4u16 *out) {
  blaze_matrix4u16_transpose(a, out);
}

extern void blaze_math_reference_bridge_matrix4u16_multiply_scalar(const BMatrix4u16 *a, uint16 scalar, BMatrix4u16 *out);
void        blaze_math_reference_bridge_matrix4u16_multiply_scalar(const BMatrix4u16 *a, uint16 scalar, BMatrix4u16 *out) {
  blaze_matrix4u16_multiply_scalar(a, scalar, out);
}

extern void blaze_math_reference_bridge_matrix4u16_vector_apply(const BMatrix4u16 *a, const BVector4u16 *b, BVector4u16 *out);
void        blaze_math_reference_bridge_matrix4u16_vector_apply(const BMatrix4u16 *a, const BVector4u16 *b, BVector4u16 *out) {
  blaze_matrix4u16_vector_apply(a, b, out);
}

extern uint16 blaze_math_reference_bridge_matrix4u16_determinant_get(const BMatrix4u16 *a);
uint16        blaze_math_reference_bridge_matrix4u16_determinant_get(const BMatrix4u16 *a) {
  return blaze_matrix4u16_determinant_get(a);
}

extern uint16 blaze_math_reference_bridge_vector4u16_dot(const BVector4u16 *a, const BVector4u16 *b);
uint16        blaze_math_reference_bridge_vector4u16_dot(const BVector4u16 *a, const BVector4u16 *b) {
  return blaze_vector4u16_dot(*a, *b);
}

extern real64 blaze_math_reference_bridge_vector4u16_distance(const BVector4u16 *a, const BVector4u16 *b);
real64        blaze_math_reference_bridge_vector4u16_distance(const BVector4u16 *a, const BVector4u16 *b) {
  return blaze_vector4u16_distance(*a, *b);
}

extern void blaze_math_reference_bridge_vector4u16_lerp(const BVector4u16 *a, const BVector4u16 *b, real64 weight, BVector4f64 *out);
void        blaze_math_reference_bridge_vector4u16_lerp(const BVector4u16 *a, const BVector4u16 *b, real64 weight, BVector4f64 *out) {
  *out = blaze_vector4u16_lerp(*a, *b, weight);
}

extern void blaze_math_reference_bridge_matrix4u32_multiply(const BMatrix4u32 *a, const BMatrix4u32 *b, BMatrix4u32 *out);
void        blaze_math_reference_bridge_matrix4u32_multiply(const BMatrix4u32 *a, const BMatrix4u32 *b, BMatrix4u32 *out) {
  blaze_matrix4u32_multiply(a, b, out);
}

extern void blaze_math_reference_bridge_matrix4u32_add(const BMatrix4u32 *a, const BMatrix4u32 *b, BMatrix4u32 *out);
void        blaze_math_reference_bridge_matrix4u32_add(const BMatrix4u32 *a, const BMatrix4u32 *b, BMatrix4u32 *out) {
  blaze_matrix4u32_add(a, b, out);
}

extern void blaze_math_reference_bridge_matrix4u32_subtract(const BMatrix4u32 *a, const BMatrix4u32 *b, BMatrix4u32 *out);
void        blaze_math_reference_bridge_matrix4u32_subtract(const BMatrix4u32 *a, const BMatrix4u32 *b, BMatrix4u32 *out) {
  blaze_matrix4u32_subtract(a, b, out);
}

extern void blaze_math_reference_bridge_matrix4u32_transpose(const BMatrix4u32 *a, BMatrix4u32 *out);
void        blaze_math_reference_bridge_matrix4u32_transpose(const BMatrix4u32 *a, BMatrix4u32 *out) {
  blaze_matrix4u32_transpose(a, out);
}

extern void blaze_math_reference_bridge_matrix4u32_multiply_scalar(const BMatrix4u32 *a, uint32 scalar, BMatrix4u32 *out);
void        blaze_math_reference_bridge_matrix4u32_multiply_scalar(const BMatrix4u32 *a, uint32 scalar, BMatrix4u32 *out) {
  blaze_matrix4u32_multiply_scalar(a, scalar, out);
}

extern void blaze_math_reference_bridge_matrix4u32_vector_apply(const BMatrix4u32 *a, const BVector4u32 *b, BVector4u32 *out);
void        blaze_math_reference_bridge_matrix4u32_vector_apply(const BMatrix4u32 *a, const BVector4u32 *b, BVector4u32 *out) {
  blaze_matrix4u32_vector_apply(a, b, out);
}

extern uint32 blaze_math_reference_bridge_matrix4u32_determinant_get(const BMatrix4u32 *a);
uint32        blaze_math_reference_bridge_matrix4u32_determinant_get(const BMatrix4u32 *a) {
  return blaze_matrix4u32_determinant_get(a);
}

extern uint32 blaze_math_reference_bridge_vector4u32_dot(const BVector4u32 *a, const BVector4u32 *b);
uint32        blaze_math_reference_bridge_vector4u32_dot(const BVector4u32 *a, const BVector4u32 *b) {
  return blaze_vector4u32_dot(*a, *b);
}

extern real64 blaze_math_reference_bridge_vector4u32_distance(const BVector4u32 *a, const BVector4u32 *b);
real64        blaze_math_reference_bridge_vector4u32_distance(const BVector4u32 *a, const BVector4u32 *b) {
  return blaze_vector4u32_distance(*a, *b);
}

extern void blaze_math_reference_bridge_vector4u32_lerp(const BVector4u32 *a, const BVector4u32 *b, real64 weight, BVector4f64 *out);
void        blaze_math_reference_bridge_vector4u32_lerp(const BVector4u32 *a, const BVector4u32 *b, real64 weight, BVector4f64 *out) {
  *out = blaze_vector4u32_lerp(*a, *b, weight);
}

extern void blaze_math_reference_bridge_matrix4u64_multiply(const BMatrix4u64 *a, const BMatrix4u64 *b, BMatrix4u64 *out);
void        blaze_math_reference_bridge_matrix4u64_multiply(const BMatrix4u64 *a, const BMatrix4u64 *b, BMatrix4u64 *out) {
  blaze_matrix4u64_multiply(a, b, out);
}

extern void blaze_math_reference_bridge_matrix4u64_add(const BMatrix4u64 *a, const BMatrix4u64 *b, BMatrix4u64 *out);
void        blaze_math_reference_bridge_matrix4u64_add(const BMatrix4u64 *a, const BMatrix4u64 *b, BMatrix4u64 *out) {
  blaze_matrix4u64_add(a, b, out);
}

extern void blaze_math_reference_bridge_matrix4u64_subtract(const BMatrix4u64 *a, const BMatrix4u64 *b, BMatrix4u64 *out);
void        blaze_math_reference_bridge_matrix4u64_subtract(const BMatrix4u64 *a, const BMatrix4u64 *b, BMatrix4u64 *out) {
  blaze_matrix4u64_subtract(a, b, out);
}

extern void blaze_math_reference_bridge_matrix4u64_transpose(const BMatrix4u64 *a, BMatrix4u64 *out);
void        blaze_math_reference_bridge_matrix4u64_transpose(const BMatrix4u64 *a, BMatrix4u64 *out) {
  blaze_matrix4u64_transpose(a, out);
}

extern void blaze_math_reference_bridge_matrix4u64_multiply_scalar(const BMatrix4u64 *a, uint64 scalar, BMatrix4u64 *out);
void        blaze_math_reference_bridge_matrix4u64_multiply_scalar(const BMatrix4u64 *a, uint64 scalar, BMatrix4u64 *out) {
  blaze_matrix4u64_multiply_scalar(a, scalar, out);
}

extern void blaze_math_reference_bridge_matrix4u64_vector_apply(const BMatrix4u64 *a, const BVector4u64 *b, BVector4u64 *out);
void        blaze_math_reference_bridge_matrix4u64_vector_apply(const BMatrix4u64 *a, const BVector4u64 *b, BVector4u64 *out) {
  blaze_matrix4u64_vector_apply(a, b, out);
}

extern uint64 blaze_math_reference_bridge_matrix4u64_determinant_get(const BMatrix4u64 *a);
uint64        blaze_math_reference_bridge_matrix4u64_determinant_get(const BMatrix4u64 *a) {
  return blaze_matrix4u64_determinant_get(a);
}

extern uint64 blaze_math_reference_bridge_vector4u64_dot(const BVector4u64 *a, const BVector4u64 *b);
uint64        blaze_math_reference_bridge_vector4u64_dot(const BVector4u64 *a, const BVector4u64 *b) {
  return blaze_vector4u64_dot(*a, *b);
}

extern real64 blaze_math_reference_bridge_vector4u64_distance(const BVector4u64 *a, const BVector4u64 *b);
real64        blaze_math_reference_bridge_vector4u64_distance(const BVector4u64 *a, const BVector4u64 *b) {
  return blaze_vector4u64_distance(*a, *b);
}

extern void blaze_math_reference_bridge_vector4u64_lerp(const BVector4u64 *a, const BVector4u64 *b, real64 weight, BVector4f64 *out);
void        blaze_math_reference_bridge_vector4u64_lerp(const BVector4u64 *a, const BVector4u64 *b, real64 weight, BVector4f64 *out) {
  *out = blaze_vector4u64_lerp(*a, *b, weight);
}

extern void blaze_math_reference_bridge_quaternionf_multiply(const BQuaternionf *a, const BQuaternionf *b, BQuaternionf *out);
void        blaze_math_reference_bridge_quaternionf_multiply(const BQuaternionf *a, const BQuaternionf *b, BQuaternionf *out) {
  *out = blaze_quaternionf_multiply(*a, *b);
}

extern boolean blaze_math_reference_bridge_quaternionf_normalize(const BQuaternionf *a, BQuaternionf *out);
boolean        blaze_math_reference_bridge_quaternionf_normalize(const BQuaternionf *a, BQuaternionf *out) {
  return blaze_quaternionf_normalize(*a, out);
}

extern boolean blaze_math_reference_bridge_quaternionf_axis_angle_make(const BVector3f *axis, f_real angle, BQuaternionf *out);
boolean        blaze_math_reference_bridge_quaternionf_axis_angle_make(const BVector3f *axis, f_real angle, BQuaternionf *out) {
  return blaze_quaternionf_axis_angle_make(*axis, angle, out);
}

extern void blaze_math_reference_bridge_quaternionf_vector_apply(const BQuaternionf *a, const BVector3f *vector, BVector3f *out);
void        blaze_math_reference_bridge_quaternionf_vector_apply(const BQuaternionf *a, const BVector3f *vector, BVector3f *out) {
  *out = blaze_quaternionf_vector_apply(*a, *vector);
}

extern void blaze_math_reference_bridge_quaternionf32_multiply(const BQuaternionf32 *a, const BQuaternionf32 *b, BQuaternionf32 *out);
void        blaze_math_reference_bridge_quaternionf32_multiply(const BQuaternionf32 *a, const BQuaternionf32 *b, BQuaternionf32 *out) {
  *out = blaze_quaternionf32_multiply(*a, *b);
}

extern boolean blaze_math_reference_bridge_quaternionf32_normalize(const BQuaternionf32 *a, BQuaternionf32 *out);
boolean        blaze_math_reference_bridge_quaternionf32_normalize(const BQuaternionf32 *a, BQuaternionf32 *out) {
  return blaze_quaternionf32_normalize(*a, out);
}

extern boolean blaze_math_reference_bridge_quaternionf32_axis_angle_make(const BVector3f32 *axis, real32 angle, BQuaternionf32 *out);
boolean        blaze_math_reference_bridge_quaternionf32_axis_angle_make(const BVector3f32 *axis, real32 angle, BQuaternionf32 *out) {
  return blaze_quaternionf32_axis_angle_make(*axis, angle, out);
}

extern void blaze_math_reference_bridge_quaternionf32_vector_apply(const BQuaternionf32 *a, const BVector3f32 *vector, BVector3f32 *out);
void        blaze_math_reference_bridge_quaternionf32_vector_apply(const BQuaternionf32 *a, const BVector3f32 *vector, BVector3f32 *out) {
  *out = blaze_quaternionf32_vector_apply(*a, *vector);
}

extern void blaze_math_reference_bridge_quaternionf64_multiply(const BQuaternionf64 *a, const BQuaternionf64 *b, BQuaternionf64 *out);
void        blaze_math_reference_bridge_quaternionf64_multiply(const BQuaternionf64 *a, const BQuaternionf64 *b, BQuaternionf64 *out) {
  *out = blaze_quaternionf64_multiply(*a, *b);
}

extern boolean blaze_math_reference_bridge_quaternionf64_normalize(const BQuaternionf64 *a, BQuaternionf64 *out);
boolean        blaze_math_reference_bridge_quaternionf64_normalize(const BQuaternionf64 *a, BQuaternionf64 *out) {
  return blaze_quaternionf64_normalize(*a, out);
}

extern boolean blaze_math_reference_bridge_quaternionf64_axis_angle_make(const BVector3f64 *axis, real64 angle, BQuaternionf64 *out);
boolean        blaze_math_reference_bridge_quaternionf64_axis_angle_make(const BVector3f64 *axis, real64 angle, BQuaternionf64 *out) {
  return blaze_quaternionf64_axis_angle_make(*axis, angle, out);
}

extern void blaze_math_reference_bridge_quaternionf64_vector_apply(const BQuaternionf64 *a, const BVector3f64 *vector, BVector3f64 *out);
void        blaze_math_reference_bridge_quaternionf64_vector_apply(const BQuaternionf64 *a, const BVector3f64 *vector, BVector3f64 *out) {
  *out = blaze_quaternionf64_vector_apply(*a, *vector);
}

extern boolean blaze_math_reference_bridge_matrix2f_invert(const BMatrix2f *matrix, BMatrix2f *out);
boolean        blaze_math_reference_bridge_matrix2f_invert(const BMatrix2f *matrix, BMatrix2f *out) {
  return blaze_matrix2f_invert(matrix, out);
}

extern boolean blaze_math_reference_bridge_matrix2f_solve(const BMatrix2f *matrix, const BVector2f *right, BVector2f *out);
boolean        blaze_math_reference_bridge_matrix2f_solve(const BMatrix2f *matrix, const BVector2f *right, BVector2f *out) {
  return blaze_matrix2f_solve(matrix, right, out);
}

extern boolean blaze_math_reference_bridge_matrix3f_invert(const BMatrix3f *matrix, BMatrix3f *out);
boolean        blaze_math_reference_bridge_matrix3f_invert(const BMatrix3f *matrix, BMatrix3f *out) {
  return blaze_matrix3f_invert(matrix, out);
}

extern boolean blaze_math_reference_bridge_matrix3f_solve(const BMatrix3f *matrix, const BVector3f *right, BVector3f *out);
boolean        blaze_math_reference_bridge_matrix3f_solve(const BMatrix3f *matrix, const BVector3f *right, BVector3f *out) {
  return blaze_matrix3f_solve(matrix, right, out);
}

extern boolean blaze_math_reference_bridge_matrix4f_invert(const BMatrix4f *matrix, BMatrix4f *out);
boolean        blaze_math_reference_bridge_matrix4f_invert(const BMatrix4f *matrix, BMatrix4f *out) {
  return blaze_matrix4f_invert(matrix, out);
}

extern boolean blaze_math_reference_bridge_matrix4f_solve(const BMatrix4f *matrix, const BVector4f *right, BVector4f *out);
boolean        blaze_math_reference_bridge_matrix4f_solve(const BMatrix4f *matrix, const BVector4f *right, BVector4f *out) {
  return blaze_matrix4f_solve(matrix, right, out);
}
extern f_real blaze_math_reference_bridge_midpoint(f_real left, f_real right);
f_real        blaze_math_reference_bridge_midpoint(f_real left, f_real right) {
  return blaze_numerics_midpoint(left, right);
}

extern real32 blaze_math_reference_bridge_midpointf32(real32 left, real32 right);
real32        blaze_math_reference_bridge_midpointf32(real32 left, real32 right) {
  return blaze_numerics_midpointf32(left, right);
}

extern real64 blaze_math_reference_bridge_midpointf64(real64 left, real64 right);
real64        blaze_math_reference_bridge_midpointf64(real64 left, real64 right) {
  return blaze_numerics_midpointf64(left, right);
}
