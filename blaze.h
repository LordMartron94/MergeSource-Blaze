#pragma once

#include <nexus.h>
#include <math.h>

/* All angles are in radians. C99 <math.h> functions are required. */

/* -------------------------------------------------------------------------- */
/* CONSTANTS                                                                  */
/* -------------------------------------------------------------------------- */

/*
Each constant comes as BLAZE_NUMERICS_<name>_F32, BLAZE_NUMERICS_<name>_F64 and
BLAZE_NUMERICS_<name>, the last in f_real precision.
*/

/* Summary: pi, half a turn in radians. */
#define BLAZE_NUMERICS_PI_F32 3.14159265358979323846264338327950288F
#define BLAZE_NUMERICS_PI_F64 3.14159265358979323846264338327950288

/* Summary: tau, a full turn in radians. */
#define BLAZE_NUMERICS_TAU_F32 6.28318530717958647692528676655900577F
#define BLAZE_NUMERICS_TAU_F64 6.28318530717958647692528676655900577

/* Summary: pi / 2. */
#define BLAZE_NUMERICS_HALF_PI_F32 1.57079632679489661923132169163975144F
#define BLAZE_NUMERICS_HALF_PI_F64 1.57079632679489661923132169163975144

/* Summary: pi / 4. */
#define BLAZE_NUMERICS_QUARTER_PI_F32 0.785398163397448309615660845819875721F
#define BLAZE_NUMERICS_QUARTER_PI_F64 0.785398163397448309615660845819875721

/* Summary: 1 / pi. */
#define BLAZE_NUMERICS_ONE_OVER_PI_F32 0.318309886183790671537767526745028724F
#define BLAZE_NUMERICS_ONE_OVER_PI_F64 0.318309886183790671537767526745028724

/* Summary: the base of natural logarithms. */
#define BLAZE_NUMERICS_E_F32 2.71828182845904523536028747135266250F
#define BLAZE_NUMERICS_E_F64 2.71828182845904523536028747135266250

/* Summary: the natural logarithm of 2. */
#define BLAZE_NUMERICS_LN_2_F32 0.693147180559945309417232121458176568F
#define BLAZE_NUMERICS_LN_2_F64 0.693147180559945309417232121458176568

/* Summary: the natural logarithm of 10. */
#define BLAZE_NUMERICS_LN_10_F32 2.30258509299404568401799145468436421F
#define BLAZE_NUMERICS_LN_10_F64 2.30258509299404568401799145468436421

/* Summary: the base-2 logarithm of e. */
#define BLAZE_NUMERICS_LOG2_E_F32 1.44269504088896340735992468100189214F
#define BLAZE_NUMERICS_LOG2_E_F64 1.44269504088896340735992468100189214

/* Summary: the base-10 logarithm of e. */
#define BLAZE_NUMERICS_LOG10_E_F32 0.434294481903251827651128918916605082F
#define BLAZE_NUMERICS_LOG10_E_F64 0.434294481903251827651128918916605082

/* Summary: the square root of 2. */
#define BLAZE_NUMERICS_SQRT_2_F32 1.41421356237309504880168872420969808F
#define BLAZE_NUMERICS_SQRT_2_F64 1.41421356237309504880168872420969808

/* Summary: the square root of 1 / 2. */
#define BLAZE_NUMERICS_SQRT_ONE_HALF_F32 0.707106781186547524400844362104849039F
#define BLAZE_NUMERICS_SQRT_ONE_HALF_F64 0.707106781186547524400844362104849039

/* Summary: the square root of 3. */
#define BLAZE_NUMERICS_SQRT_3_F32 1.73205080756887729352744634150587237F
#define BLAZE_NUMERICS_SQRT_3_F64 1.73205080756887729352744634150587237

/* Summary: degrees times this are radians. */
#define BLAZE_NUMERICS_RADIANS_PER_DEGREE_F32 0.0174532925199432957692369076848861271F
#define BLAZE_NUMERICS_RADIANS_PER_DEGREE_F64 0.0174532925199432957692369076848861271

/* Summary: radians times this are degrees. */
#define BLAZE_NUMERICS_DEGREES_PER_RADIAN_F32 57.2957795130823208767981548141051703F
#define BLAZE_NUMERICS_DEGREES_PER_RADIAN_F64 57.2957795130823208767981548141051703

#if NEXUS_FLOAT_DOUBLE_PRECISION
#  define BLAZE_NUMERICS_PI                 BLAZE_NUMERICS_PI_F64
#  define BLAZE_NUMERICS_TAU                BLAZE_NUMERICS_TAU_F64
#  define BLAZE_NUMERICS_HALF_PI            BLAZE_NUMERICS_HALF_PI_F64
#  define BLAZE_NUMERICS_QUARTER_PI         BLAZE_NUMERICS_QUARTER_PI_F64
#  define BLAZE_NUMERICS_ONE_OVER_PI        BLAZE_NUMERICS_ONE_OVER_PI_F64
#  define BLAZE_NUMERICS_E                  BLAZE_NUMERICS_E_F64
#  define BLAZE_NUMERICS_LN_2               BLAZE_NUMERICS_LN_2_F64
#  define BLAZE_NUMERICS_LN_10              BLAZE_NUMERICS_LN_10_F64
#  define BLAZE_NUMERICS_LOG2_E             BLAZE_NUMERICS_LOG2_E_F64
#  define BLAZE_NUMERICS_LOG10_E            BLAZE_NUMERICS_LOG10_E_F64
#  define BLAZE_NUMERICS_SQRT_2             BLAZE_NUMERICS_SQRT_2_F64
#  define BLAZE_NUMERICS_SQRT_ONE_HALF      BLAZE_NUMERICS_SQRT_ONE_HALF_F64
#  define BLAZE_NUMERICS_SQRT_3             BLAZE_NUMERICS_SQRT_3_F64
#  define BLAZE_NUMERICS_RADIANS_PER_DEGREE BLAZE_NUMERICS_RADIANS_PER_DEGREE_F64
#  define BLAZE_NUMERICS_DEGREES_PER_RADIAN BLAZE_NUMERICS_DEGREES_PER_RADIAN_F64
#else
#  define BLAZE_NUMERICS_PI                 BLAZE_NUMERICS_PI_F32
#  define BLAZE_NUMERICS_TAU                BLAZE_NUMERICS_TAU_F32
#  define BLAZE_NUMERICS_HALF_PI            BLAZE_NUMERICS_HALF_PI_F32
#  define BLAZE_NUMERICS_QUARTER_PI         BLAZE_NUMERICS_QUARTER_PI_F32
#  define BLAZE_NUMERICS_ONE_OVER_PI        BLAZE_NUMERICS_ONE_OVER_PI_F32
#  define BLAZE_NUMERICS_E                  BLAZE_NUMERICS_E_F32
#  define BLAZE_NUMERICS_LN_2               BLAZE_NUMERICS_LN_2_F32
#  define BLAZE_NUMERICS_LN_10              BLAZE_NUMERICS_LN_10_F32
#  define BLAZE_NUMERICS_LOG2_E             BLAZE_NUMERICS_LOG2_E_F32
#  define BLAZE_NUMERICS_LOG10_E            BLAZE_NUMERICS_LOG10_E_F32
#  define BLAZE_NUMERICS_SQRT_2             BLAZE_NUMERICS_SQRT_2_F32
#  define BLAZE_NUMERICS_SQRT_ONE_HALF      BLAZE_NUMERICS_SQRT_ONE_HALF_F32
#  define BLAZE_NUMERICS_SQRT_3             BLAZE_NUMERICS_SQRT_3_F32
#  define BLAZE_NUMERICS_RADIANS_PER_DEGREE BLAZE_NUMERICS_RADIANS_PER_DEGREE_F32
#  define BLAZE_NUMERICS_DEGREES_PER_RADIAN BLAZE_NUMERICS_DEGREES_PER_RADIAN_F32
#endif

/* -------------------------------------------------------------------------- */
/* NUMERICS                                                                   */
/* -------------------------------------------------------------------------- */

/*
The compiler's own forms expand inline under every C standard, where the library
names would call libm in C89 mode.
*/
#ifdef __GNUC__
#  define BLAZE_NUMERICS_MATH(name) __builtin_##name
#else
#  define BLAZE_NUMERICS_MATH(name) name
#endif

/* --- Unary functions --- */

static NEXUS_MAYBE_UNUSED f_real blaze_numerics_fabs(f_real value) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return BLAZE_NUMERICS_MATH(fabs)(value);
#else
  return BLAZE_NUMERICS_MATH(fabsf)(value);
#endif
}

static NEXUS_MAYBE_UNUSED real32 blaze_numerics_fabsf32(real32 value) {
  return BLAZE_NUMERICS_MATH(fabsf)(value);
}

static NEXUS_MAYBE_UNUSED real64 blaze_numerics_fabsf64(real64 value) {
  return BLAZE_NUMERICS_MATH(fabs)(value);
}

static NEXUS_MAYBE_UNUSED f_real blaze_numerics_sqrt(f_real value) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return BLAZE_NUMERICS_MATH(sqrt)(value);
#else
  return BLAZE_NUMERICS_MATH(sqrtf)(value);
#endif
}

static NEXUS_MAYBE_UNUSED real32 blaze_numerics_sqrtf32(real32 value) {
  return BLAZE_NUMERICS_MATH(sqrtf)(value);
}

static NEXUS_MAYBE_UNUSED real64 blaze_numerics_sqrtf64(real64 value) {
  return BLAZE_NUMERICS_MATH(sqrt)(value);
}

static NEXUS_MAYBE_UNUSED f_real blaze_numerics_cbrt(f_real value) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return cbrt(value);
#else
  return cbrtf(value);
#endif
}

static NEXUS_MAYBE_UNUSED real32 blaze_numerics_cbrtf32(real32 value) {
  return cbrtf(value);
}

static NEXUS_MAYBE_UNUSED real64 blaze_numerics_cbrtf64(real64 value) {
  return cbrt(value);
}

static NEXUS_MAYBE_UNUSED f_real blaze_numerics_ceil(f_real value) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return BLAZE_NUMERICS_MATH(ceil)(value);
#else
  return BLAZE_NUMERICS_MATH(ceilf)(value);
#endif
}

static NEXUS_MAYBE_UNUSED real32 blaze_numerics_ceilf32(real32 value) {
  return BLAZE_NUMERICS_MATH(ceilf)(value);
}

static NEXUS_MAYBE_UNUSED real64 blaze_numerics_ceilf64(real64 value) {
  return BLAZE_NUMERICS_MATH(ceil)(value);
}

static NEXUS_MAYBE_UNUSED f_real blaze_numerics_floor(f_real value) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return BLAZE_NUMERICS_MATH(floor)(value);
#else
  return BLAZE_NUMERICS_MATH(floorf)(value);
#endif
}

static NEXUS_MAYBE_UNUSED real32 blaze_numerics_floorf32(real32 value) {
  return BLAZE_NUMERICS_MATH(floorf)(value);
}

static NEXUS_MAYBE_UNUSED real64 blaze_numerics_floorf64(real64 value) {
  return BLAZE_NUMERICS_MATH(floor)(value);
}

static NEXUS_MAYBE_UNUSED f_real blaze_numerics_trunc(f_real value) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return BLAZE_NUMERICS_MATH(trunc)(value);
#else
  return BLAZE_NUMERICS_MATH(truncf)(value);
#endif
}

static NEXUS_MAYBE_UNUSED real32 blaze_numerics_truncf32(real32 value) {
  return BLAZE_NUMERICS_MATH(truncf)(value);
}

static NEXUS_MAYBE_UNUSED real64 blaze_numerics_truncf64(real64 value) {
  return BLAZE_NUMERICS_MATH(trunc)(value);
}

static NEXUS_MAYBE_UNUSED real32 blaze_numerics_roundf32(real32 value) {
#if defined(__GNUC__) && __FLT_EVAL_METHOD__ == 0
  /* Adding the largest value below a half, away from zero, then truncating rounds halves away from zero. */
  return __builtin_truncf(value + __builtin_copysignf(0.49999997F, value));
#else
  return roundf(value);
#endif
}

static NEXUS_MAYBE_UNUSED real64 blaze_numerics_roundf64(real64 value) {
#if defined(__GNUC__) && __FLT_EVAL_METHOD__ == 0
  return __builtin_trunc(value + __builtin_copysign(0.49999999999999994, value));
#else
  return round(value);
#endif
}

static NEXUS_MAYBE_UNUSED f_real blaze_numerics_round(f_real value) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return blaze_numerics_roundf64(value);
#else
  return blaze_numerics_roundf32(value);
#endif
}

static NEXUS_MAYBE_UNUSED f_real blaze_numerics_nearbyint(f_real value) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return BLAZE_NUMERICS_MATH(nearbyint)(value);
#else
  return BLAZE_NUMERICS_MATH(nearbyintf)(value);
#endif
}

static NEXUS_MAYBE_UNUSED real32 blaze_numerics_nearbyintf32(real32 value) {
  return BLAZE_NUMERICS_MATH(nearbyintf)(value);
}

static NEXUS_MAYBE_UNUSED real64 blaze_numerics_nearbyintf64(real64 value) {
  return BLAZE_NUMERICS_MATH(nearbyint)(value);
}

static NEXUS_MAYBE_UNUSED f_real blaze_numerics_rint(f_real value) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return BLAZE_NUMERICS_MATH(rint)(value);
#else
  return BLAZE_NUMERICS_MATH(rintf)(value);
#endif
}

static NEXUS_MAYBE_UNUSED real32 blaze_numerics_rintf32(real32 value) {
  return BLAZE_NUMERICS_MATH(rintf)(value);
}

static NEXUS_MAYBE_UNUSED real64 blaze_numerics_rintf64(real64 value) {
  return BLAZE_NUMERICS_MATH(rint)(value);
}

static NEXUS_MAYBE_UNUSED f_real blaze_numerics_exp(f_real value) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return exp(value);
#else
  return expf(value);
#endif
}

static NEXUS_MAYBE_UNUSED real32 blaze_numerics_expf32(real32 value) {
  return expf(value);
}

static NEXUS_MAYBE_UNUSED real64 blaze_numerics_expf64(real64 value) {
  return exp(value);
}

static NEXUS_MAYBE_UNUSED f_real blaze_numerics_exp2(f_real value) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return exp2(value);
#else
  return exp2f(value);
#endif
}

static NEXUS_MAYBE_UNUSED real32 blaze_numerics_exp2f32(real32 value) {
  return exp2f(value);
}

static NEXUS_MAYBE_UNUSED real64 blaze_numerics_exp2f64(real64 value) {
  return exp2(value);
}

static NEXUS_MAYBE_UNUSED f_real blaze_numerics_expm1(f_real value) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return expm1(value);
#else
  return expm1f(value);
#endif
}

static NEXUS_MAYBE_UNUSED real32 blaze_numerics_expm1f32(real32 value) {
  return expm1f(value);
}

static NEXUS_MAYBE_UNUSED real64 blaze_numerics_expm1f64(real64 value) {
  return expm1(value);
}

static NEXUS_MAYBE_UNUSED f_real blaze_numerics_log(f_real value) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return log(value);
#else
  return logf(value);
#endif
}

static NEXUS_MAYBE_UNUSED real32 blaze_numerics_logf32(real32 value) {
  return logf(value);
}

static NEXUS_MAYBE_UNUSED real64 blaze_numerics_logf64(real64 value) {
  return log(value);
}

static NEXUS_MAYBE_UNUSED f_real blaze_numerics_log2(f_real value) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return log2(value);
#else
  return log2f(value);
#endif
}

static NEXUS_MAYBE_UNUSED real32 blaze_numerics_log2f32(real32 value) {
  return log2f(value);
}

static NEXUS_MAYBE_UNUSED real64 blaze_numerics_log2f64(real64 value) {
  return log2(value);
}

static NEXUS_MAYBE_UNUSED f_real blaze_numerics_log10(f_real value) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return log10(value);
#else
  return log10f(value);
#endif
}

static NEXUS_MAYBE_UNUSED real32 blaze_numerics_log10f32(real32 value) {
  return log10f(value);
}

static NEXUS_MAYBE_UNUSED real64 blaze_numerics_log10f64(real64 value) {
  return log10(value);
}

static NEXUS_MAYBE_UNUSED f_real blaze_numerics_log1p(f_real value) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return log1p(value);
#else
  return log1pf(value);
#endif
}

static NEXUS_MAYBE_UNUSED real32 blaze_numerics_log1pf32(real32 value) {
  return log1pf(value);
}

static NEXUS_MAYBE_UNUSED real64 blaze_numerics_log1pf64(real64 value) {
  return log1p(value);
}

static NEXUS_MAYBE_UNUSED f_real blaze_numerics_sin(f_real value) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return sin(value);
#else
  return sinf(value);
#endif
}

static NEXUS_MAYBE_UNUSED real32 blaze_numerics_sinf32(real32 value) {
  return sinf(value);
}

static NEXUS_MAYBE_UNUSED real64 blaze_numerics_sinf64(real64 value) {
  return sin(value);
}

static NEXUS_MAYBE_UNUSED f_real blaze_numerics_cos(f_real value) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return cos(value);
#else
  return cosf(value);
#endif
}

static NEXUS_MAYBE_UNUSED real32 blaze_numerics_cosf32(real32 value) {
  return cosf(value);
}

static NEXUS_MAYBE_UNUSED real64 blaze_numerics_cosf64(real64 value) {
  return cos(value);
}

static NEXUS_MAYBE_UNUSED f_real blaze_numerics_tan(f_real value) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return tan(value);
#else
  return tanf(value);
#endif
}

static NEXUS_MAYBE_UNUSED real32 blaze_numerics_tanf32(real32 value) {
  return tanf(value);
}

static NEXUS_MAYBE_UNUSED real64 blaze_numerics_tanf64(real64 value) {
  return tan(value);
}

static NEXUS_MAYBE_UNUSED f_real blaze_numerics_asin(f_real value) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return asin(value);
#else
  return asinf(value);
#endif
}

static NEXUS_MAYBE_UNUSED real32 blaze_numerics_asinf32(real32 value) {
  return asinf(value);
}

static NEXUS_MAYBE_UNUSED real64 blaze_numerics_asinf64(real64 value) {
  return asin(value);
}

static NEXUS_MAYBE_UNUSED f_real blaze_numerics_acos(f_real value) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return acos(value);
#else
  return acosf(value);
#endif
}

static NEXUS_MAYBE_UNUSED real32 blaze_numerics_acosf32(real32 value) {
  return acosf(value);
}

static NEXUS_MAYBE_UNUSED real64 blaze_numerics_acosf64(real64 value) {
  return acos(value);
}

static NEXUS_MAYBE_UNUSED f_real blaze_numerics_atan(f_real value) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return atan(value);
#else
  return atanf(value);
#endif
}

static NEXUS_MAYBE_UNUSED real32 blaze_numerics_atanf32(real32 value) {
  return atanf(value);
}

static NEXUS_MAYBE_UNUSED real64 blaze_numerics_atanf64(real64 value) {
  return atan(value);
}

static NEXUS_MAYBE_UNUSED f_real blaze_numerics_sinh(f_real value) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return sinh(value);
#else
  return sinhf(value);
#endif
}

static NEXUS_MAYBE_UNUSED real32 blaze_numerics_sinhf32(real32 value) {
  return sinhf(value);
}

static NEXUS_MAYBE_UNUSED real64 blaze_numerics_sinhf64(real64 value) {
  return sinh(value);
}

static NEXUS_MAYBE_UNUSED f_real blaze_numerics_cosh(f_real value) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return cosh(value);
#else
  return coshf(value);
#endif
}

static NEXUS_MAYBE_UNUSED real32 blaze_numerics_coshf32(real32 value) {
  return coshf(value);
}

static NEXUS_MAYBE_UNUSED real64 blaze_numerics_coshf64(real64 value) {
  return cosh(value);
}

static NEXUS_MAYBE_UNUSED f_real blaze_numerics_tanh(f_real value) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return tanh(value);
#else
  return tanhf(value);
#endif
}

static NEXUS_MAYBE_UNUSED real32 blaze_numerics_tanhf32(real32 value) {
  return tanhf(value);
}

static NEXUS_MAYBE_UNUSED real64 blaze_numerics_tanhf64(real64 value) {
  return tanh(value);
}

static NEXUS_MAYBE_UNUSED f_real blaze_numerics_asinh(f_real value) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return asinh(value);
#else
  return asinhf(value);
#endif
}

static NEXUS_MAYBE_UNUSED real32 blaze_numerics_asinhf32(real32 value) {
  return asinhf(value);
}

static NEXUS_MAYBE_UNUSED real64 blaze_numerics_asinhf64(real64 value) {
  return asinh(value);
}

static NEXUS_MAYBE_UNUSED f_real blaze_numerics_acosh(f_real value) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return acosh(value);
#else
  return acoshf(value);
#endif
}

static NEXUS_MAYBE_UNUSED real32 blaze_numerics_acoshf32(real32 value) {
  return acoshf(value);
}

static NEXUS_MAYBE_UNUSED real64 blaze_numerics_acoshf64(real64 value) {
  return acosh(value);
}

static NEXUS_MAYBE_UNUSED f_real blaze_numerics_atanh(f_real value) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return atanh(value);
#else
  return atanhf(value);
#endif
}

static NEXUS_MAYBE_UNUSED real32 blaze_numerics_atanhf32(real32 value) {
  return atanhf(value);
}

static NEXUS_MAYBE_UNUSED real64 blaze_numerics_atanhf64(real64 value) {
  return atanh(value);
}

static NEXUS_MAYBE_UNUSED f_real blaze_numerics_erf(f_real value) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return erf(value);
#else
  return erff(value);
#endif
}

static NEXUS_MAYBE_UNUSED real32 blaze_numerics_erff32(real32 value) {
  return erff(value);
}

static NEXUS_MAYBE_UNUSED real64 blaze_numerics_erff64(real64 value) {
  return erf(value);
}

static NEXUS_MAYBE_UNUSED f_real blaze_numerics_erfc(f_real value) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return erfc(value);
#else
  return erfcf(value);
#endif
}

static NEXUS_MAYBE_UNUSED real32 blaze_numerics_erfcf32(real32 value) {
  return erfcf(value);
}

static NEXUS_MAYBE_UNUSED real64 blaze_numerics_erfcf64(real64 value) {
  return erfc(value);
}

static NEXUS_MAYBE_UNUSED f_real blaze_numerics_tgamma(f_real value) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return tgamma(value);
#else
  return tgammaf(value);
#endif
}

static NEXUS_MAYBE_UNUSED real32 blaze_numerics_tgammaf32(real32 value) {
  return tgammaf(value);
}

static NEXUS_MAYBE_UNUSED real64 blaze_numerics_tgammaf64(real64 value) {
  return tgamma(value);
}

static NEXUS_MAYBE_UNUSED f_real blaze_numerics_lgamma(f_real value) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return lgamma(value);
#else
  return lgammaf(value);
#endif
}

static NEXUS_MAYBE_UNUSED real32 blaze_numerics_lgammaf32(real32 value) {
  return lgammaf(value);
}

static NEXUS_MAYBE_UNUSED real64 blaze_numerics_lgammaf64(real64 value) {
  return lgamma(value);
}

/* --- Binary functions --- */

static NEXUS_MAYBE_UNUSED f_real blaze_numerics_atan2(f_real left, f_real right) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return atan2(left, right);
#else
  return atan2f(left, right);
#endif
}

static NEXUS_MAYBE_UNUSED real32 blaze_numerics_atan2f32(real32 left, real32 right) {
  return atan2f(left, right);
}

static NEXUS_MAYBE_UNUSED real64 blaze_numerics_atan2f64(real64 left, real64 right) {
  return atan2(left, right);
}

static NEXUS_MAYBE_UNUSED f_real blaze_numerics_pow(f_real left, f_real right) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return pow(left, right);
#else
  return powf(left, right);
#endif
}

static NEXUS_MAYBE_UNUSED real32 blaze_numerics_powf32(real32 left, real32 right) {
  return powf(left, right);
}

static NEXUS_MAYBE_UNUSED real64 blaze_numerics_powf64(real64 left, real64 right) {
  return pow(left, right);
}

static NEXUS_MAYBE_UNUSED f_real blaze_numerics_hypot(f_real left, f_real right) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return hypot(left, right);
#else
  return hypotf(left, right);
#endif
}

static NEXUS_MAYBE_UNUSED real32 blaze_numerics_hypotf32(real32 left, real32 right) {
  return hypotf(left, right);
}

static NEXUS_MAYBE_UNUSED real64 blaze_numerics_hypotf64(real64 left, real64 right) {
  return hypot(left, right);
}

static NEXUS_MAYBE_UNUSED f_real blaze_numerics_fmod(f_real left, f_real right) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return fmod(left, right);
#else
  return fmodf(left, right);
#endif
}

static NEXUS_MAYBE_UNUSED real32 blaze_numerics_fmodf32(real32 left, real32 right) {
  return fmodf(left, right);
}

static NEXUS_MAYBE_UNUSED real64 blaze_numerics_fmodf64(real64 left, real64 right) {
  return fmod(left, right);
}

static NEXUS_MAYBE_UNUSED f_real blaze_numerics_remainder(f_real left, f_real right) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return remainder(left, right);
#else
  return remainderf(left, right);
#endif
}

static NEXUS_MAYBE_UNUSED real32 blaze_numerics_remainderf32(real32 left, real32 right) {
  return remainderf(left, right);
}

static NEXUS_MAYBE_UNUSED real64 blaze_numerics_remainderf64(real64 left, real64 right) {
  return remainder(left, right);
}

static NEXUS_MAYBE_UNUSED real32 blaze_numerics_fminf32(real32 left, real32 right) {
#ifdef __GNUC__
  /* NaN stands for a missing operand, and equal operands give the second, as in glibc. */
  return left < right || __builtin_isnan(right) ? left : right;
#else
  return fminf(left, right);
#endif
}

static NEXUS_MAYBE_UNUSED real64 blaze_numerics_fminf64(real64 left, real64 right) {
#ifdef __GNUC__
  return left < right || __builtin_isnan(right) ? left : right;
#else
  return fmin(left, right);
#endif
}

static NEXUS_MAYBE_UNUSED f_real blaze_numerics_fmin(f_real left, f_real right) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return blaze_numerics_fminf64(left, right);
#else
  return blaze_numerics_fminf32(left, right);
#endif
}

static NEXUS_MAYBE_UNUSED real32 blaze_numerics_fmaxf32(real32 left, real32 right) {
#ifdef __GNUC__
  return left > right || __builtin_isnan(right) ? left : right;
#else
  return fmaxf(left, right);
#endif
}

static NEXUS_MAYBE_UNUSED real64 blaze_numerics_fmaxf64(real64 left, real64 right) {
#ifdef __GNUC__
  return left > right || __builtin_isnan(right) ? left : right;
#else
  return fmax(left, right);
#endif
}

static NEXUS_MAYBE_UNUSED f_real blaze_numerics_fmax(f_real left, f_real right) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return blaze_numerics_fmaxf64(left, right);
#else
  return blaze_numerics_fmaxf32(left, right);
#endif
}

static NEXUS_MAYBE_UNUSED f_real blaze_numerics_fdim(f_real left, f_real right) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return fdim(left, right);
#else
  return fdimf(left, right);
#endif
}

static NEXUS_MAYBE_UNUSED real32 blaze_numerics_fdimf32(real32 left, real32 right) {
  return fdimf(left, right);
}

static NEXUS_MAYBE_UNUSED real64 blaze_numerics_fdimf64(real64 left, real64 right) {
  return fdim(left, right);
}

static NEXUS_MAYBE_UNUSED f_real blaze_numerics_copysign(f_real left, f_real right) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return BLAZE_NUMERICS_MATH(copysign)(left, right);
#else
  return BLAZE_NUMERICS_MATH(copysignf)(left, right);
#endif
}

static NEXUS_MAYBE_UNUSED real32 blaze_numerics_copysignf32(real32 left, real32 right) {
  return BLAZE_NUMERICS_MATH(copysignf)(left, right);
}

static NEXUS_MAYBE_UNUSED real64 blaze_numerics_copysignf64(real64 left, real64 right) {
  return BLAZE_NUMERICS_MATH(copysign)(left, right);
}

static NEXUS_MAYBE_UNUSED f_real blaze_numerics_nextafter(f_real left, f_real right) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return nextafter(left, right);
#else
  return nextafterf(left, right);
#endif
}

static NEXUS_MAYBE_UNUSED real32 blaze_numerics_nextafterf32(real32 left, real32 right) {
  return nextafterf(left, right);
}

static NEXUS_MAYBE_UNUSED real64 blaze_numerics_nextafterf64(real64 left, real64 right) {
  return nextafter(left, right);
}

/* --- Ternary functions --- */

static NEXUS_MAYBE_UNUSED f_real blaze_numerics_fma(f_real a, f_real b, f_real c) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return BLAZE_NUMERICS_MATH(fma)(a, b, c);
#else
  return BLAZE_NUMERICS_MATH(fmaf)(a, b, c);
#endif
}

static NEXUS_MAYBE_UNUSED real32 blaze_numerics_fmaf32(real32 a, real32 b, real32 c) {
  return BLAZE_NUMERICS_MATH(fmaf)(a, b, c);
}

static NEXUS_MAYBE_UNUSED real64 blaze_numerics_fmaf64(real64 a, real64 b, real64 c) {
  return BLAZE_NUMERICS_MATH(fma)(a, b, c);
}

/* --- Minimum, maximum, and clamp --- */

/*
Summary: blaze_numerics_min returns the floating minimum with fmin semantics.
*/
static NEXUS_MAYBE_UNUSED f_real blaze_numerics_min(f_real left, f_real right) {
  return blaze_numerics_fmin(left, right);
}

/*
Summary: blaze_numerics_max returns the floating maximum with fmax semantics.
*/
static NEXUS_MAYBE_UNUSED f_real blaze_numerics_max(f_real left, f_real right) {
  return blaze_numerics_fmax(left, right);
}

/*
Summary: blaze_numerics_clamp bounds a value inclusively, preserving NaN and signed zero.
Errors: unordered or NaN bounds are programmer errors (asserts).
*/
static NEXUS_MAYBE_UNUSED f_real blaze_numerics_clamp(f_real value, f_real minimum, f_real maximum) {
  NEXUS_PROGRAM_PRECONDITION(minimum <= maximum, "Clamp bounds must be ordered and not NaN");

  if (value < minimum) {
    return minimum;
  }

  if (value > maximum) {
    return maximum;
  }

  return value;
}

/*
Summary: blaze_numerics_minf32 returns the floating minimum with fmin semantics.
*/
static NEXUS_MAYBE_UNUSED real32 blaze_numerics_minf32(real32 left, real32 right) {
  return blaze_numerics_fminf32(left, right);
}

/*
Summary: blaze_numerics_maxf32 returns the floating maximum with fmax semantics.
*/
static NEXUS_MAYBE_UNUSED real32 blaze_numerics_maxf32(real32 left, real32 right) {
  return blaze_numerics_fmaxf32(left, right);
}

/*
Summary: blaze_numerics_clampf32 bounds a value inclusively, preserving NaN and signed zero.
Errors: unordered or NaN bounds are programmer errors (asserts).
*/
static NEXUS_MAYBE_UNUSED real32 blaze_numerics_clampf32(real32 value, real32 minimum, real32 maximum) {
  NEXUS_PROGRAM_PRECONDITION(minimum <= maximum, "Clamp bounds must be ordered and not NaN");

  if (value < minimum) {
    return minimum;
  }

  if (value > maximum) {
    return maximum;
  }

  return value;
}

/*
Summary: blaze_numerics_minf64 returns the floating minimum with fmin semantics.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_minf64(real64 left, real64 right) {
  return blaze_numerics_fminf64(left, right);
}

/*
Summary: blaze_numerics_maxf64 returns the floating maximum with fmax semantics.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_maxf64(real64 left, real64 right) {
  return blaze_numerics_fmaxf64(left, right);
}

/*
Summary: blaze_numerics_clampf64 bounds a value inclusively, preserving NaN and signed zero.
Errors: unordered or NaN bounds are programmer errors (asserts).
*/
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_clampf64(real64 value, real64 minimum, real64 maximum) {
  NEXUS_PROGRAM_PRECONDITION(minimum <= maximum, "Clamp bounds must be ordered and not NaN");

  if (value < minimum) {
    return minimum;
  }

  if (value > maximum) {
    return maximum;
  }

  return value;
}

/*
Summary: blaze_numerics_mini8 returns the smaller integer without conversion.
*/
static NEXUS_MAYBE_UNUSED int8 blaze_numerics_mini8(int8 left, int8 right) {
  if (left < right) {
    return left;
  }

  return right;
}

/*
Summary: blaze_numerics_maxi8 returns the larger integer without conversion.
*/
static NEXUS_MAYBE_UNUSED int8 blaze_numerics_maxi8(int8 left, int8 right) {
  if (left > right) {
    return left;
  }

  return right;
}

/*
Summary: blaze_numerics_clampi8 bounds an integer inclusively.
Errors: minimum greater than maximum is a programmer error (asserts).
*/
static NEXUS_MAYBE_UNUSED int8 blaze_numerics_clampi8(int8 value, int8 minimum, int8 maximum) {
  NEXUS_PROGRAM_PRECONDITION(minimum <= maximum, "Clamp bounds must be ordered");

  if (value < minimum) {
    return minimum;
  }

  if (value > maximum) {
    return maximum;
  }

  return value;
}

/*
Summary: blaze_numerics_mini16 returns the smaller integer without conversion.
*/
static NEXUS_MAYBE_UNUSED int16 blaze_numerics_mini16(int16 left, int16 right) {
  if (left < right) {
    return left;
  }

  return right;
}

/*
Summary: blaze_numerics_maxi16 returns the larger integer without conversion.
*/
static NEXUS_MAYBE_UNUSED int16 blaze_numerics_maxi16(int16 left, int16 right) {
  if (left > right) {
    return left;
  }

  return right;
}

/*
Summary: blaze_numerics_clampi16 bounds an integer inclusively.
Errors: minimum greater than maximum is a programmer error (asserts).
*/
static NEXUS_MAYBE_UNUSED int16 blaze_numerics_clampi16(int16 value, int16 minimum, int16 maximum) {
  NEXUS_PROGRAM_PRECONDITION(minimum <= maximum, "Clamp bounds must be ordered");

  if (value < minimum) {
    return minimum;
  }

  if (value > maximum) {
    return maximum;
  }

  return value;
}

/*
Summary: blaze_numerics_mini32 returns the smaller integer without conversion.
*/
static NEXUS_MAYBE_UNUSED int32 blaze_numerics_mini32(int32 left, int32 right) {
  if (left < right) {
    return left;
  }

  return right;
}

/*
Summary: blaze_numerics_maxi32 returns the larger integer without conversion.
*/
static NEXUS_MAYBE_UNUSED int32 blaze_numerics_maxi32(int32 left, int32 right) {
  if (left > right) {
    return left;
  }

  return right;
}

/*
Summary: blaze_numerics_clampi32 bounds an integer inclusively.
Errors: minimum greater than maximum is a programmer error (asserts).
*/
static NEXUS_MAYBE_UNUSED int32 blaze_numerics_clampi32(int32 value, int32 minimum, int32 maximum) {
  NEXUS_PROGRAM_PRECONDITION(minimum <= maximum, "Clamp bounds must be ordered");

  if (value < minimum) {
    return minimum;
  }

  if (value > maximum) {
    return maximum;
  }

  return value;
}

/*
Summary: blaze_numerics_mini64 returns the smaller integer without conversion.
*/
static NEXUS_MAYBE_UNUSED int64 blaze_numerics_mini64(int64 left, int64 right) {
  if (left < right) {
    return left;
  }

  return right;
}

/*
Summary: blaze_numerics_maxi64 returns the larger integer without conversion.
*/
static NEXUS_MAYBE_UNUSED int64 blaze_numerics_maxi64(int64 left, int64 right) {
  if (left > right) {
    return left;
  }

  return right;
}

/*
Summary: blaze_numerics_clampi64 bounds an integer inclusively.
Errors: minimum greater than maximum is a programmer error (asserts).
*/
static NEXUS_MAYBE_UNUSED int64 blaze_numerics_clampi64(int64 value, int64 minimum, int64 maximum) {
  NEXUS_PROGRAM_PRECONDITION(minimum <= maximum, "Clamp bounds must be ordered");

  if (value < minimum) {
    return minimum;
  }

  if (value > maximum) {
    return maximum;
  }

  return value;
}

/*
Summary: blaze_numerics_minu8 returns the smaller integer without conversion.
*/
static NEXUS_MAYBE_UNUSED uint8 blaze_numerics_minu8(uint8 left, uint8 right) {
  if (left < right) {
    return left;
  }

  return right;
}

/*
Summary: blaze_numerics_maxu8 returns the larger integer without conversion.
*/
static NEXUS_MAYBE_UNUSED uint8 blaze_numerics_maxu8(uint8 left, uint8 right) {
  if (left > right) {
    return left;
  }

  return right;
}

/*
Summary: blaze_numerics_clampu8 bounds an integer inclusively.
Errors: minimum greater than maximum is a programmer error (asserts).
*/
static NEXUS_MAYBE_UNUSED uint8 blaze_numerics_clampu8(uint8 value, uint8 minimum, uint8 maximum) {
  NEXUS_PROGRAM_PRECONDITION(minimum <= maximum, "Clamp bounds must be ordered");

  if (value < minimum) {
    return minimum;
  }

  if (value > maximum) {
    return maximum;
  }

  return value;
}

/*
Summary: blaze_numerics_minu16 returns the smaller integer without conversion.
*/
static NEXUS_MAYBE_UNUSED uint16 blaze_numerics_minu16(uint16 left, uint16 right) {
  if (left < right) {
    return left;
  }

  return right;
}

/*
Summary: blaze_numerics_maxu16 returns the larger integer without conversion.
*/
static NEXUS_MAYBE_UNUSED uint16 blaze_numerics_maxu16(uint16 left, uint16 right) {
  if (left > right) {
    return left;
  }

  return right;
}

/*
Summary: blaze_numerics_clampu16 bounds an integer inclusively.
Errors: minimum greater than maximum is a programmer error (asserts).
*/
static NEXUS_MAYBE_UNUSED uint16 blaze_numerics_clampu16(uint16 value, uint16 minimum, uint16 maximum) {
  NEXUS_PROGRAM_PRECONDITION(minimum <= maximum, "Clamp bounds must be ordered");

  if (value < minimum) {
    return minimum;
  }

  if (value > maximum) {
    return maximum;
  }

  return value;
}

/*
Summary: blaze_numerics_minu32 returns the smaller integer without conversion.
*/
static NEXUS_MAYBE_UNUSED uint32 blaze_numerics_minu32(uint32 left, uint32 right) {
  if (left < right) {
    return left;
  }

  return right;
}

/*
Summary: blaze_numerics_maxu32 returns the larger integer without conversion.
*/
static NEXUS_MAYBE_UNUSED uint32 blaze_numerics_maxu32(uint32 left, uint32 right) {
  if (left > right) {
    return left;
  }

  return right;
}

/*
Summary: blaze_numerics_clampu32 bounds an integer inclusively.
Errors: minimum greater than maximum is a programmer error (asserts).
*/
static NEXUS_MAYBE_UNUSED uint32 blaze_numerics_clampu32(uint32 value, uint32 minimum, uint32 maximum) {
  NEXUS_PROGRAM_PRECONDITION(minimum <= maximum, "Clamp bounds must be ordered");

  if (value < minimum) {
    return minimum;
  }

  if (value > maximum) {
    return maximum;
  }

  return value;
}

/*
Summary: blaze_numerics_minu64 returns the smaller integer without conversion.
*/
static NEXUS_MAYBE_UNUSED uint64 blaze_numerics_minu64(uint64 left, uint64 right) {
  if (left < right) {
    return left;
  }

  return right;
}

/*
Summary: blaze_numerics_maxu64 returns the larger integer without conversion.
*/
static NEXUS_MAYBE_UNUSED uint64 blaze_numerics_maxu64(uint64 left, uint64 right) {
  if (left > right) {
    return left;
  }

  return right;
}

/*
Summary: blaze_numerics_clampu64 bounds an integer inclusively.
Errors: minimum greater than maximum is a programmer error (asserts).
*/
static NEXUS_MAYBE_UNUSED uint64 blaze_numerics_clampu64(uint64 value, uint64 minimum, uint64 maximum) {
  NEXUS_PROGRAM_PRECONDITION(minimum <= maximum, "Clamp bounds must be ordered");

  if (value < minimum) {
    return minimum;
  }

  if (value > maximum) {
    return maximum;
  }

  return value;
}

/*
Summary: blaze_numerics_minilarge returns the smaller integer without conversion.
*/
static NEXUS_MAYBE_UNUSED int_large blaze_numerics_minilarge(int_large left, int_large right) {
  if (left < right) {
    return left;
  }

  return right;
}

/*
Summary: blaze_numerics_maxilarge returns the larger integer without conversion.
*/
static NEXUS_MAYBE_UNUSED int_large blaze_numerics_maxilarge(int_large left, int_large right) {
  if (left > right) {
    return left;
  }

  return right;
}

/*
Summary: blaze_numerics_clampilarge bounds an integer inclusively.
Errors: minimum greater than maximum is a programmer error (asserts).
*/
static NEXUS_MAYBE_UNUSED int_large blaze_numerics_clampilarge(int_large value, int_large minimum, int_large maximum) {
  NEXUS_PROGRAM_PRECONDITION(minimum <= maximum, "Clamp bounds must be ordered");

  if (value < minimum) {
    return minimum;
  }

  if (value > maximum) {
    return maximum;
  }

  return value;
}

/*
Summary: blaze_numerics_minularge returns the smaller integer without conversion.
*/
static NEXUS_MAYBE_UNUSED uint_large blaze_numerics_minularge(uint_large left, uint_large right) {
  if (left < right) {
    return left;
  }

  return right;
}

/*
Summary: blaze_numerics_maxularge returns the larger integer without conversion.
*/
static NEXUS_MAYBE_UNUSED uint_large blaze_numerics_maxularge(uint_large left, uint_large right) {
  if (left > right) {
    return left;
  }

  return right;
}

/*
Summary: blaze_numerics_clampularge bounds an integer inclusively.
Errors: minimum greater than maximum is a programmer error (asserts).
*/
static NEXUS_MAYBE_UNUSED uint_large blaze_numerics_clampularge(uint_large value, uint_large minimum, uint_large maximum) {
  NEXUS_PROGRAM_PRECONDITION(minimum <= maximum, "Clamp bounds must be ordered");

  if (value < minimum) {
    return minimum;
  }

  if (value > maximum) {
    return maximum;
  }

  return value;
}

/*
Summary: blaze_numerics_minu128 returns the smaller unsigned 128-bit integer.
*/
static NEXUS_MAYBE_UNUSED uint128 blaze_numerics_minu128(uint128 left, uint128 right) {
  return left.hi < right.hi || (left.hi == right.hi && left.lo < right.lo) ? left : right;
}

/*
Summary: blaze_numerics_maxu128 returns the larger unsigned 128-bit integer.
*/
static NEXUS_MAYBE_UNUSED uint128 blaze_numerics_maxu128(uint128 left, uint128 right) {
  return left.hi > right.hi || (left.hi == right.hi && left.lo > right.lo) ? left : right;
}

/*
Summary: blaze_numerics_clampu128 bounds an unsigned 128-bit integer inclusively.
Errors: minimum greater than maximum is a programmer error (asserts).
*/
static NEXUS_MAYBE_UNUSED uint128 blaze_numerics_clampu128(uint128 value, uint128 minimum, uint128 maximum) {
  NEXUS_PROGRAM_PRECONDITION(minimum.hi < maximum.hi || (minimum.hi == maximum.hi && minimum.lo <= maximum.lo), "Clamp bounds must be ordered");

  if (value.hi < minimum.hi || (value.hi == minimum.hi && value.lo < minimum.lo)) {
    return minimum;
  }

  if (value.hi > maximum.hi || (value.hi == maximum.hi && value.lo > maximum.lo)) {
    return maximum;
  }

  return value;
}

/* --- Linear interpolation --- */

/*
Summary: blaze_numerics_lerp linearly interpolates finite real endpoints.
Description:
  Weight zero returns left exactly; weight one returns right exactly,
  including their zero signs. Weights outside [0, 1] extrapolate without
  clamping. Equal endpoints return that value for every finite weight.
  Interpolation stays finite and between the endpoints, even when their
  difference would overflow. Results are monotonic in weight; rounding may
  produce plateaus. Extrapolation may overflow to infinity.
Returns: an approximation to left + weight * (right - left).
Errors: non-finite endpoints or weight are programmer errors (asserts).
*/
static NEXUS_MAYBE_UNUSED f_real blaze_numerics_lerp(f_real left, f_real right, f_real weight) {
  f_real value;

  NEXUS_PROGRAM_PRECONDITION(left >= -F_REAL_MAX && left <= F_REAL_MAX, "Lerp left endpoint must be finite");
  NEXUS_PROGRAM_PRECONDITION(right >= -F_REAL_MAX && right <= F_REAL_MAX, "Lerp right endpoint must be finite");
  NEXUS_PROGRAM_PRECONDITION(weight >= -F_REAL_MAX && weight <= F_REAL_MAX, "Lerp weight must be finite");

  if (weight == (f_real)0) {
    return left;
  }

  if (weight == (f_real)1) {
    return right;
  }

  if (left == right) {
    return left;
  }

  /* Weighted endpoints avoid overflowing a difference across zero. */
  if ((left <= (f_real)0 && right >= (f_real)0) || (left >= (f_real)0 && right <= (f_real)0)) {
    return (weight * right) + (((f_real)1 - weight) * left);
  }

  value = left + (weight * (right - left));

  /* Keep rounding near the right endpoint from reversing monotonicity. */
  if ((weight > (f_real)1) == (right > left)) {
    return value > right ? value : right;
  }

  return value < right ? value : right;
}

/*
Summary: blaze_numerics_lerpf32 linearly interpolates finite real endpoints.
Description:
  Weight zero returns left exactly; weight one returns right exactly,
  including their zero signs. Weights outside [0, 1] extrapolate without
  clamping. Equal endpoints return that value for every finite weight.
  Interpolation stays finite and between the endpoints, even when their
  difference would overflow. Results are monotonic in weight; rounding may
  produce plateaus. Extrapolation may overflow to infinity.
Returns: an approximation to left + weight * (right - left).
Errors: non-finite endpoints or weight are programmer errors (asserts).
*/
static NEXUS_MAYBE_UNUSED real32 blaze_numerics_lerpf32(real32 left, real32 right, real32 weight) {
  real32 value;

  NEXUS_PROGRAM_PRECONDITION(left >= -REAL32_MAX_VAL && left <= REAL32_MAX_VAL, "Lerp left endpoint must be finite");
  NEXUS_PROGRAM_PRECONDITION(right >= -REAL32_MAX_VAL && right <= REAL32_MAX_VAL, "Lerp right endpoint must be finite");
  NEXUS_PROGRAM_PRECONDITION(weight >= -REAL32_MAX_VAL && weight <= REAL32_MAX_VAL, "Lerp weight must be finite");

  if (weight == 0.0F) {
    return left;
  }

  if (weight == 1.0F) {
    return right;
  }

  if (left == right) {
    return left;
  }

  /* Weighted endpoints avoid overflowing a difference across zero. */
  if ((left <= 0.0F && right >= 0.0F) || (left >= 0.0F && right <= 0.0F)) {
    return (weight * right) + ((1.0F - weight) * left);
  }

  value = left + (weight * (right - left));

  /* Keep rounding near the right endpoint from reversing monotonicity. */
  if ((weight > 1.0F) == (right > left)) {
    return value > right ? value : right;
  }

  return value < right ? value : right;
}

/*
Summary: blaze_numerics_lerpf64 linearly interpolates finite real endpoints.
Description:
  Weight zero returns left exactly; weight one returns right exactly,
  including their zero signs. Weights outside [0, 1] extrapolate without
  clamping. Equal endpoints return that value for every finite weight.
  Interpolation stays finite and between the endpoints, even when their
  difference would overflow. Results are monotonic in weight; rounding may
  produce plateaus. Extrapolation may overflow to infinity.
Returns: an approximation to left + weight * (right - left).
Errors: non-finite endpoints or weight are programmer errors (asserts).
*/
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_lerpf64(real64 left, real64 right, real64 weight) {
  real64 value;

  NEXUS_PROGRAM_PRECONDITION(left >= -REAL64_MAX_VAL && left <= REAL64_MAX_VAL, "Lerp left endpoint must be finite");
  NEXUS_PROGRAM_PRECONDITION(right >= -REAL64_MAX_VAL && right <= REAL64_MAX_VAL, "Lerp right endpoint must be finite");
  NEXUS_PROGRAM_PRECONDITION(weight >= -REAL64_MAX_VAL && weight <= REAL64_MAX_VAL, "Lerp weight must be finite");

  if (weight == 0.0) {
    return left;
  }

  if (weight == 1.0) {
    return right;
  }

  if (left == right) {
    return left;
  }

  /* Weighted endpoints avoid overflowing a difference across zero. */
  if ((left <= 0.0 && right >= 0.0) || (left >= 0.0 && right <= 0.0)) {
    return (weight * right) + ((1.0 - weight) * left);
  }

  value = left + (weight * (right - left));

  /* Keep rounding near the right endpoint from reversing monotonicity. */
  if ((weight > 1.0) == (right > left)) {
    return value > right ? value : right;
  }

  return value < right ? value : right;
}

/*
Summary: blaze_numerics_lerpi8 interpolates int8 endpoints as real64.
Description:
  Endpoints are converted to real64 before interpolation.
  Weight semantics and finite-weight checks follow blaze_numerics_lerpf64.
Returns: a real64 result retaining fractional interpolation.
Errors: a non-finite weight is a programmer error (asserts).
*/
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_lerpi8(int8 left, int8 right, real64 weight) {
  return blaze_numerics_lerpf64((real64)left, (real64)right, weight);
}

/*
Summary: blaze_numerics_lerpi16 interpolates int16 endpoints as real64.
Description:
  Endpoints are converted to real64 before interpolation.
  Weight semantics and finite-weight checks follow blaze_numerics_lerpf64.
Returns: a real64 result retaining fractional interpolation.
Errors: a non-finite weight is a programmer error (asserts).
*/
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_lerpi16(int16 left, int16 right, real64 weight) {
  return blaze_numerics_lerpf64((real64)left, (real64)right, weight);
}

/*
Summary: blaze_numerics_lerpi32 interpolates int32 endpoints as real64.
Description:
  Endpoints are converted to real64 before interpolation.
  Weight semantics and finite-weight checks follow blaze_numerics_lerpf64.
Returns: a real64 result retaining fractional interpolation.
Errors: a non-finite weight is a programmer error (asserts).
*/
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_lerpi32(int32 left, int32 right, real64 weight) {
  return blaze_numerics_lerpf64((real64)left, (real64)right, weight);
}

/*
Summary: blaze_numerics_lerpi64 interpolates int64 endpoints as real64.
Description:
  Endpoints are converted to real64 before interpolation.
  Values beyond 53 significant binary digits may round on conversion;
  endpoint and monotonicity guarantees apply to those converted values.
  Weight semantics and finite-weight checks follow blaze_numerics_lerpf64.
Returns: a real64 result retaining fractional interpolation.
Errors: a non-finite weight is a programmer error (asserts).
*/
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_lerpi64(int64 left, int64 right, real64 weight) {
  return blaze_numerics_lerpf64((real64)left, (real64)right, weight);
}

/*
Summary: blaze_numerics_lerpu8 interpolates uint8 endpoints as real64.
Description:
  Endpoints are converted to real64 before interpolation.
  Weight semantics and finite-weight checks follow blaze_numerics_lerpf64.
Returns: a real64 result retaining fractional interpolation.
Errors: a non-finite weight is a programmer error (asserts).
*/
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_lerpu8(uint8 left, uint8 right, real64 weight) {
  return blaze_numerics_lerpf64((real64)left, (real64)right, weight);
}

/*
Summary: blaze_numerics_lerpu16 interpolates uint16 endpoints as real64.
Description:
  Endpoints are converted to real64 before interpolation.
  Weight semantics and finite-weight checks follow blaze_numerics_lerpf64.
Returns: a real64 result retaining fractional interpolation.
Errors: a non-finite weight is a programmer error (asserts).
*/
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_lerpu16(uint16 left, uint16 right, real64 weight) {
  return blaze_numerics_lerpf64((real64)left, (real64)right, weight);
}

/*
Summary: blaze_numerics_lerpu32 interpolates uint32 endpoints as real64.
Description:
  Endpoints are converted to real64 before interpolation.
  Weight semantics and finite-weight checks follow blaze_numerics_lerpf64.
Returns: a real64 result retaining fractional interpolation.
Errors: a non-finite weight is a programmer error (asserts).
*/
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_lerpu32(uint32 left, uint32 right, real64 weight) {
  return blaze_numerics_lerpf64((real64)left, (real64)right, weight);
}

/*
Summary: blaze_numerics_lerpu64 interpolates uint64 endpoints as real64.
Description:
  Endpoints are converted to real64 before interpolation.
  Values beyond 53 significant binary digits may round on conversion;
  endpoint and monotonicity guarantees apply to those converted values.
  Weight semantics and finite-weight checks follow blaze_numerics_lerpf64.
Returns: a real64 result retaining fractional interpolation.
Errors: a non-finite weight is a programmer error (asserts).
*/
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_lerpu64(uint64 left, uint64 right, real64 weight) {
  return blaze_numerics_lerpf64((real64)left, (real64)right, weight);
}

/*
Summary: blaze_numerics_lerpilarge interpolates int_large endpoints as real64.
Description:
  Endpoints are converted to real64 before interpolation.
  Values beyond 53 significant binary digits may round on conversion;
  endpoint and monotonicity guarantees apply to those converted values.
  Weight semantics and finite-weight checks follow blaze_numerics_lerpf64.
Returns: a real64 result retaining fractional interpolation.
Errors: a non-finite weight is a programmer error (asserts).
*/
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_lerpilarge(int_large left, int_large right, real64 weight) {
  return blaze_numerics_lerpf64((real64)left, (real64)right, weight);
}

/*
Summary: blaze_numerics_lerpularge interpolates uint_large endpoints as real64.
Description:
  Endpoints are converted to real64 before interpolation.
  Values beyond 53 significant binary digits may round on conversion;
  endpoint and monotonicity guarantees apply to those converted values.
  Weight semantics and finite-weight checks follow blaze_numerics_lerpf64.
Returns: a real64 result retaining fractional interpolation.
Errors: a non-finite weight is a programmer error (asserts).
*/
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_lerpularge(uint_large left, uint_large right, real64 weight) {
  return blaze_numerics_lerpf64((real64)left, (real64)right, weight);
}

/*
Summary: blaze_numerics_lerpu128 interpolates uint128 endpoints as real64.
Description:
  Endpoints are converted to real64 before interpolation.
  Values beyond 53 significant binary digits may round on conversion;
  endpoint and monotonicity guarantees apply to those converted values.
  Weight semantics and finite-weight checks follow blaze_numerics_lerpf64.
Returns: a real64 result retaining fractional interpolation.
Errors: a non-finite weight is a programmer error (asserts).
*/
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_lerpu128(uint128 left, uint128 right, real64 weight) {
  real64 left_real;
  real64 right_real;

  left_real  = ((real64)left.hi * 18446744073709551616.0) + (real64)left.lo;
  right_real = ((real64)right.hi * 18446744073709551616.0) + (real64)right.lo;

  return blaze_numerics_lerpf64(left_real, right_real, weight);
}

/* --- Integer exponent functions --- */

static NEXUS_MAYBE_UNUSED f_real blaze_numerics_ldexp(f_real value, int32 exponent) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return ldexp(value, exponent);
#else
  return ldexpf(value, exponent);
#endif
}

static NEXUS_MAYBE_UNUSED real32 blaze_numerics_ldexpf32(real32 value, int32 exponent) {
  return ldexpf(value, exponent);
}

static NEXUS_MAYBE_UNUSED real64 blaze_numerics_ldexpf64(real64 value, int32 exponent) {
  return ldexp(value, exponent);
}

static NEXUS_MAYBE_UNUSED f_real blaze_numerics_scalbn(f_real value, int32 exponent) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return scalbn(value, exponent);
#else
  return scalbnf(value, exponent);
#endif
}

static NEXUS_MAYBE_UNUSED real32 blaze_numerics_scalbnf32(real32 value, int32 exponent) {
  return scalbnf(value, exponent);
}

static NEXUS_MAYBE_UNUSED real64 blaze_numerics_scalbnf64(real64 value, int32 exponent) {
  return scalbn(value, exponent);
}

/* --- Long integer exponent functions --- */

static NEXUS_MAYBE_UNUSED f_real blaze_numerics_scalbln(f_real value, long exponent) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return scalbln(value, exponent);
#else
  return scalblnf(value, exponent);
#endif
}

static NEXUS_MAYBE_UNUSED real32 blaze_numerics_scalblnf32(real32 value, long exponent) {
  return scalblnf(value, exponent);
}

static NEXUS_MAYBE_UNUSED real64 blaze_numerics_scalblnf64(real64 value, long exponent) {
  return scalbln(value, exponent);
}

/* --- Decomposition functions --- */

static NEXUS_MAYBE_UNUSED f_real blaze_numerics_frexp(f_real value, int32 *exponent) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return frexp(value, exponent);
#else
  return frexpf(value, exponent);
#endif
}

static NEXUS_MAYBE_UNUSED real32 blaze_numerics_frexpf32(real32 value, int32 *exponent) {
  return frexpf(value, exponent);
}

static NEXUS_MAYBE_UNUSED real64 blaze_numerics_frexpf64(real64 value, int32 *exponent) {
  return frexp(value, exponent);
}

/* --- Fraction decomposition functions --- */

static NEXUS_MAYBE_UNUSED f_real blaze_numerics_modf(f_real value, f_real *integer_part) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return modf(value, integer_part);
#else
  return modff(value, integer_part);
#endif
}

static NEXUS_MAYBE_UNUSED real32 blaze_numerics_modff32(real32 value, real32 *integer_part) {
  return modff(value, integer_part);
}

static NEXUS_MAYBE_UNUSED real64 blaze_numerics_modff64(real64 value, real64 *integer_part) {
  return modf(value, integer_part);
}

/* -------------------------------------------------------------------------- */
/* PROJECTION                                                                 */
/* -------------------------------------------------------------------------- */

/*
Summary: variants for extrapolating equally spaced numeric observations.
Values: BPV_AVERAGE_CHANGE uses mean consecutive change; BPV_COUNT is a sentinel.
*/
typedef enum BProjectionVariant {
  BPV_AVERAGE_CHANGE = 0,

  BPV_COUNT
} BProjectionVariant;

/*
Summary: one series within a caller-owned flat history buffer.
Description: sample order is chronological; sample intervals are caller-selected.
Fields:
  history_start_offset  element offset of the first observation
  history_size  number of observations; at least one for projection
Ownership: a plain value owned by the caller; retains no pointers.
*/
typedef struct BProjectionSeries {
  uint32 history_start_offset;
  uint32 history_size;
} BProjectionSeries;

/*
Summary: Blaze's BLAZ library identifier for Nexus error codes.
*/
#define BLAZE_ERROR_LIBRARY_IDENTIFIER NEXUS_PROGRAM_ERROR_LIBRARY_IDENTIFIER_CREATE((uint32)'B', (uint32)'L', (uint32)'A', (uint32)'Z')

/*
Summary: the PROJ facility for numeric projection errors.
*/
#define BLAZE_ERROR_PROJECTION_FACILITY NEXUS_PROGRAM_ERROR_FACILITY_IDENTIFIER_CREATE((uint32)'P', (uint32)'R', (uint32)'O', (uint32)'J')

/*
Summary: categories of numeric projection failures.
*/
typedef enum BProjectionErrorCategory {
  BPEC_INPUT,

  BPEC_COUNT
} BProjectionErrorCategory;

/*
Summary: recoverable input errors returned by numeric projections.
*/
#define BLAZE_PROJECTION_ERROR_LIST(X, library, facility)                                                                                            \
  X(BLAZE_ERROR_PROJECTION_EMPTY_HISTORY, (uint32)BPEC_INPUT, 1u, library, facility)                                                                 \
  X(BLAZE_ERROR_PROJECTION_ZERO_SERIES, (uint32)BPEC_INPUT, 2u, library, facility)                                                                   \
  X(BLAZE_ERROR_PROJECTION_ZERO_PERIODS, (uint32)BPEC_INPUT, 3u, library, facility)                                                                  \
  X(BLAZE_ERROR_PROJECTION_UNSUPPORTED_VARIANT, (uint32)BPEC_INPUT, 4u, library, facility)                                                           \
  X(BLAZE_ERROR_PROJECTION_OUTPUT_TOO_LARGE, (uint32)BPEC_INPUT, 5u, library, facility)                                                              \
  X(BLAZE_ERROR_PROJECTION_NONFINITE_HISTORY, (uint32)BPEC_INPUT, 6u, library, facility)

NEXUS_ERROR_FACILITY_DEFINE(BProjectionError, BLAZE_ERROR_LIBRARY_IDENTIFIER, BLAZE_ERROR_PROJECTION_FACILITY, BLAZE_PROJECTION_ERROR_LIST)

/*
Summary: extrapolates a batch of int8 series with exact integer arithmetic.
Description:
  Uses the same batch layout and validation as blaze_projection_extrapolate_u32.
  Rounds halfway cases away from zero and saturates to the int8 range.
  Retains every input bit, including near the type's limits.
Ownership: buffers remain caller-owned; output must not overlap input buffers.
Errors:
  NULL buffers assert in developer mode. Returns the projection input errors
  documented by blaze_projection_extrapolate_u32, leaving output untouched.
Thread-safety: valid calls are independent; failures follow Nexus's error-pool policy.
Complexity: O(series_count * required_projection) time and O(1) auxiliary space.
See: blaze_projection_extrapolate_u32
*/
extern NexusError *blaze_projection_extrapolate_i8(BProjectionVariant variant, const int8 *history, const BProjectionSeries *series,
                                                   uint32 series_count, uint32 required_projection, int8 *out_projection);

/*
Summary: extrapolates a batch of uint8 series with exact integer arithmetic.
Description:
  Uses the same batch layout and validation as blaze_projection_extrapolate_u32.
  Rounds halfway cases away from zero and saturates to the uint8 range.
  Retains every input bit, including near the type's limits.
Ownership: buffers remain caller-owned; output must not overlap input buffers.
Errors:
  NULL buffers assert in developer mode. Returns the projection input errors
  documented by blaze_projection_extrapolate_u32, leaving output untouched.
Thread-safety: valid calls are independent; failures follow Nexus's error-pool policy.
Complexity: O(series_count * required_projection) time and O(1) auxiliary space.
See: blaze_projection_extrapolate_u32
*/
extern NexusError *blaze_projection_extrapolate_u8(BProjectionVariant variant, const uint8 *history, const BProjectionSeries *series,
                                                   uint32 series_count, uint32 required_projection, uint8 *out_projection);

/*
Summary: extrapolates a batch of int16 series with exact integer arithmetic.
Description:
  Uses the same batch layout and validation as blaze_projection_extrapolate_u32.
  Rounds halfway cases away from zero and saturates to the int16 range.
  Retains every input bit, including near the type's limits.
Ownership: buffers remain caller-owned; output must not overlap input buffers.
Errors:
  NULL buffers assert in developer mode. Returns the projection input errors
  documented by blaze_projection_extrapolate_u32, leaving output untouched.
Thread-safety: valid calls are independent; failures follow Nexus's error-pool policy.
Complexity: O(series_count * required_projection) time and O(1) auxiliary space.
See: blaze_projection_extrapolate_u32
*/
extern NexusError *blaze_projection_extrapolate_i16(BProjectionVariant variant, const int16 *history, const BProjectionSeries *series,
                                                    uint32 series_count, uint32 required_projection, int16 *out_projection);

/*
Summary: extrapolates a batch of uint16 series with exact integer arithmetic.
Description:
  Uses the same batch layout and validation as blaze_projection_extrapolate_u32.
  Rounds halfway cases away from zero and saturates to the uint16 range.
  Retains every input bit, including near the type's limits.
Ownership: buffers remain caller-owned; output must not overlap input buffers.
Errors:
  NULL buffers assert in developer mode. Returns the projection input errors
  documented by blaze_projection_extrapolate_u32, leaving output untouched.
Thread-safety: valid calls are independent; failures follow Nexus's error-pool policy.
Complexity: O(series_count * required_projection) time and O(1) auxiliary space.
See: blaze_projection_extrapolate_u32
*/
extern NexusError *blaze_projection_extrapolate_u16(BProjectionVariant variant, const uint16 *history, const BProjectionSeries *series,
                                                    uint32 series_count, uint32 required_projection, uint16 *out_projection);

/*
Summary: extrapolates a batch of int32 series with exact integer arithmetic.
Description:
  Uses the same batch layout and validation as blaze_projection_extrapolate_u32.
  Rounds halfway cases away from zero and saturates to the int32 range.
  Retains every input bit, including near the type's limits.
Ownership: buffers remain caller-owned; output must not overlap input buffers.
Errors:
  NULL buffers assert in developer mode. Returns the projection input errors
  documented by blaze_projection_extrapolate_u32, leaving output untouched.
Thread-safety: valid calls are independent; failures follow Nexus's error-pool policy.
Complexity: O(series_count * required_projection) time and O(1) auxiliary space.
See: blaze_projection_extrapolate_u32
*/
extern NexusError *blaze_projection_extrapolate_i32(BProjectionVariant variant, const int32 *history, const BProjectionSeries *series,
                                                    uint32 series_count, uint32 required_projection, int32 *out_projection);

/*
Summary: extrapolates a batch of uint32 series into densely packed output rows.
Description:
  BPV_AVERAGE_CHANGE uses drift = (last - first) / (size - 1), or zero for
  a single observation. Future sample k is last + drift * k, starting at k = 1.
  Integer arithmetic preserves the full input width. Results round halfway
  cases away from zero and saturate to the uint32 range.
  Validates the complete batch before writing; dispatches the variant once.
Params:
  history  borrowed flat observations; each series range must fit this buffer
  series  borrowed array of series_count ranges; ranges may overlap each other
  required_projection  number of future observations per series, at least one
  out_projection  writable series_count * required_projection elements;
    row i begins at i * required_projection, independent of history offsets
Ownership:
  All buffers remain caller-owned. Output must not overlap history or descriptors.
Errors:
  NULL buffers are programmer errors (asserts in developer mode).
  Returns GLOBAL_BLAZE_ERROR_PROJECTION_EMPTY_HISTORY for an empty series,
  GLOBAL_BLAZE_ERROR_PROJECTION_ZERO_SERIES for zero series,
  GLOBAL_BLAZE_ERROR_PROJECTION_ZERO_PERIODS for zero projection length,
  GLOBAL_BLAZE_ERROR_PROJECTION_UNSUPPORTED_VARIANT for an unknown variant, or
  GLOBAL_BLAZE_ERROR_PROJECTION_OUTPUT_TOO_LARGE if output bytes exceed size_t.
  Input errors leave every output element untouched.
Thread-safety:
  Independent for disjoint outputs. Serialize failures with other Nexus
  error-pool users unless the pool is configured for concurrent access.
Complexity:
  O(series_count * required_projection) time, O(1) auxiliary space; no heap allocation.
*/
extern NexusError *blaze_projection_extrapolate_u32(BProjectionVariant variant, const uint32 *history, const BProjectionSeries *series,
                                                    uint32 series_count, uint32 required_projection, uint32 *out_projection);

/*
Summary: extrapolates a batch of int64 series with exact integer arithmetic.
Description:
  Uses the same batch layout and validation as blaze_projection_extrapolate_u32.
  Rounds halfway cases away from zero and saturates to the int64 range.
  Retains every input bit, including near the type's limits.
Ownership: buffers remain caller-owned; output must not overlap input buffers.
Errors:
  NULL buffers assert in developer mode. Returns the projection input errors
  documented by blaze_projection_extrapolate_u32, leaving output untouched.
Thread-safety: valid calls are independent; failures follow Nexus's error-pool policy.
Complexity: O(series_count * required_projection) time and O(1) auxiliary space.
See: blaze_projection_extrapolate_u32
*/
extern NexusError *blaze_projection_extrapolate_i64(BProjectionVariant variant, const int64 *history, const BProjectionSeries *series,
                                                    uint32 series_count, uint32 required_projection, int64 *out_projection);

/*
Summary: extrapolates a batch of uint64 series with exact integer arithmetic.
Description:
  Uses the same batch layout and validation as blaze_projection_extrapolate_u32.
  Rounds halfway cases away from zero and saturates to the uint64 range.
  Retains every input bit, including near the type's limits.
Ownership: buffers remain caller-owned; output must not overlap input buffers.
Errors:
  NULL buffers assert in developer mode. Returns the projection input errors
  documented by blaze_projection_extrapolate_u32, leaving output untouched.
Thread-safety: valid calls are independent; failures follow Nexus's error-pool policy.
Complexity: O(series_count * required_projection) time and O(1) auxiliary space.
See: blaze_projection_extrapolate_u32
*/
extern NexusError *blaze_projection_extrapolate_u64(BProjectionVariant variant, const uint64 *history, const BProjectionSeries *series,
                                                    uint32 series_count, uint32 required_projection, uint64 *out_projection);

/*
Summary: extrapolates a batch of uint128 series with exact integer arithmetic.
Description:
  Uses the same batch layout and validation as blaze_projection_extrapolate_u32.
  Rounds halfway cases away from zero and saturates to the uint128 range.
  Retains every input bit, including near the type's limits.
Ownership: buffers remain caller-owned; output must not overlap input buffers.
Errors:
  NULL buffers assert in developer mode. Returns the projection input errors
  documented by blaze_projection_extrapolate_u32, leaving output untouched.
Thread-safety: valid calls are independent; failures follow Nexus's error-pool policy.
Complexity: O(series_count * required_projection) time and O(1) auxiliary space.
See: blaze_projection_extrapolate_u32
*/
extern NexusError *blaze_projection_extrapolate_u128(BProjectionVariant variant, const uint128 *history, const BProjectionSeries *series,
                                                     uint32 series_count, uint32 required_projection, uint128 *out_projection);

/*
Summary: extrapolates a batch of real32 series, retaining fractional results.
Description:
  Uses the same batch layout as blaze_projection_extrapolate_u32. The
  average-change variant uses only each history's first and last observations.
  Those endpoints must be finite; interior samples are not read. Arithmetic
  uses real64 and fused multiply-add; output saturates to finite real32 bounds.
  A constant series preserves its final observation, including signed zero.
Ownership: buffers remain caller-owned; output must not overlap input buffers.
Errors:
  NULL buffers assert in developer mode. Returns the projection input errors
  documented by blaze_projection_extrapolate_u32, plus
  GLOBAL_BLAZE_ERROR_PROJECTION_NONFINITE_HISTORY for NaN or infinite endpoints.
  Validation of the complete batch precedes all output writes.
Thread-safety: valid calls are independent; failures follow Nexus's error-pool policy.
Complexity: O(series_count * required_projection) time and O(1) auxiliary space.
See: blaze_projection_extrapolate_u32
*/
extern NexusError *blaze_projection_extrapolate_f32(BProjectionVariant variant, const real32 *history, const BProjectionSeries *series,
                                                    uint32 series_count, uint32 required_projection, real32 *out_projection);

/*
Summary: extrapolates a batch of real64 series, retaining fractional results.
Description:
  Uses the same batch layout as blaze_projection_extrapolate_u32. The
  average-change variant uses only each history's first and last observations.
  Those endpoints must be finite; interior samples are not read. Arithmetic
  uses real64 and fused multiply-add; output saturates to finite real64 bounds.
  A constant series preserves its final observation, including signed zero.
Ownership: buffers remain caller-owned; output must not overlap input buffers.
Errors:
  NULL buffers assert in developer mode. Returns the projection input errors
  documented by blaze_projection_extrapolate_u32, plus
  GLOBAL_BLAZE_ERROR_PROJECTION_NONFINITE_HISTORY for NaN or infinite endpoints.
  Validation of the complete batch precedes all output writes.
Thread-safety: valid calls are independent; failures follow Nexus's error-pool policy.
Complexity: O(series_count * required_projection) time and O(1) auxiliary space.
See: blaze_projection_extrapolate_u32
*/
extern NexusError *blaze_projection_extrapolate_f64(BProjectionVariant variant, const real64 *history, const BProjectionSeries *series,
                                                    uint32 series_count, uint32 required_projection, real64 *out_projection);

/*
Summary: extrapolates f_real series using the including translation unit's precision.
Description: aliases the fixed-precision operation without changing the library ABI.
See: blaze_projection_extrapolate_f32, blaze_projection_extrapolate_f64
*/
#if NEXUS_FLOAT_DOUBLE_PRECISION
#  define blaze_projection_extrapolate blaze_projection_extrapolate_f64
#else
#  define blaze_projection_extrapolate blaze_projection_extrapolate_f32
#endif

/*
Summary: extrapolates native-width signed integer series without narrowing.
See: blaze_projection_extrapolate_i32, blaze_projection_extrapolate_i64
*/
#if NEXUS_ARCHITECTURE_IS_64_BIT
#  define blaze_projection_extrapolate_ilarge blaze_projection_extrapolate_i64
#else
#  define blaze_projection_extrapolate_ilarge blaze_projection_extrapolate_i32
#endif

/*
Summary: extrapolates native-width unsigned integer series without narrowing.
See: blaze_projection_extrapolate_u32, blaze_projection_extrapolate_u64
*/
#if NEXUS_ARCHITECTURE_IS_64_BIT
#  define blaze_projection_extrapolate_ularge blaze_projection_extrapolate_u64
#else
#  define blaze_projection_extrapolate_ularge blaze_projection_extrapolate_u32
#endif

/*
Summary: average two finite f_real values without premature overflow or underflow.
Returns: their floating midpoint, within the closed endpoint interval.
Errors: non-finite endpoints assert.
*/
static NEXUS_MAYBE_UNUSED f_real blaze_numerics_midpoint(f_real left, f_real right) {
  NEXUS_PROGRAM_PRECONDITION(left >= -F_REAL_MAX && left <= F_REAL_MAX && right >= -F_REAL_MAX && right <= F_REAL_MAX,
                             "Midpoint endpoints must be finite");

  if (blaze_numerics_fabs(left) > (F_REAL_MAX * 0.5F) || blaze_numerics_fabs(right) > (F_REAL_MAX * 0.5F)) {
    return (left * 0.5F) + (right * 0.5F);
  }

  return (left + right) * 0.5F;
}

/*
Summary: average two finite real32 values without premature overflow or underflow.
Returns: their floating midpoint, within the closed endpoint interval.
Errors: non-finite endpoints assert.
*/
static NEXUS_MAYBE_UNUSED real32 blaze_numerics_midpointf32(real32 left, real32 right) {
  NEXUS_PROGRAM_PRECONDITION(left >= -REAL32_MAX_VAL && left <= REAL32_MAX_VAL && right >= -REAL32_MAX_VAL && right <= REAL32_MAX_VAL,
                             "Midpoint endpoints must be finite");

  if (blaze_numerics_fabsf32(left) > (REAL32_MAX_VAL * 0.5F) || blaze_numerics_fabsf32(right) > (REAL32_MAX_VAL * 0.5F)) {
    return (left * 0.5F) + (right * 0.5F);
  }

  return (left + right) * 0.5F;
}

/*
Summary: average two finite real64 values without premature overflow or underflow.
Returns: their floating midpoint, within the closed endpoint interval.
Errors: non-finite endpoints assert.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_midpointf64(real64 left, real64 right) {
  NEXUS_PROGRAM_PRECONDITION(left >= -REAL64_MAX_VAL && left <= REAL64_MAX_VAL && right >= -REAL64_MAX_VAL && right <= REAL64_MAX_VAL,
                             "Midpoint endpoints must be finite");

  if (blaze_numerics_fabsf64(left) > (REAL64_MAX_VAL * 0.5F) || blaze_numerics_fabsf64(right) > (REAL64_MAX_VAL * 0.5F)) {
    return (left * 0.5F) + (right * 0.5F);
  }

  return (left + right) * 0.5F;
}

/* -------------------------------------------------------------------------- */
/* COMPLEX                                                                    */
/* -------------------------------------------------------------------------- */

typedef struct BComplex32 {
  real32 real;
  real32 imaginary;
} BComplex32;

typedef struct BComplex64 {
  real64 real;
  real64 imaginary;
} BComplex64;

/* --- 32-bit Complex Arithmetic --- */

static NEXUS_MAYBE_UNUSED BComplex32 blaze_complex32_make(real32 real, real32 imaginary) {
  BComplex32 result;
  result.real      = real;
  result.imaginary = imaginary;
  return result;
}

static NEXUS_MAYBE_UNUSED BComplex32 blaze_complex32_add(BComplex32 a, BComplex32 b) {
  return blaze_complex32_make(a.real + b.real, a.imaginary + b.imaginary);
}

static NEXUS_MAYBE_UNUSED BComplex32 blaze_complex32_subtract(BComplex32 a, BComplex32 b) {
  return blaze_complex32_make(a.real - b.real, a.imaginary - b.imaginary);
}

static NEXUS_MAYBE_UNUSED BComplex32 blaze_complex32_multiply(BComplex32 a, BComplex32 b) {
  return blaze_complex32_make((a.real * b.real) - (a.imaginary * b.imaginary), (a.real * b.imaginary) + (a.imaginary * b.real));
}

static NEXUS_MAYBE_UNUSED BComplex32 blaze_complex32_divide(BComplex32 a, BComplex32 b) {
  real64 denominator;

  denominator = ((real64)b.real * b.real) + ((real64)b.imaginary * b.imaginary);
  NEXUS_PROGRAM_PRECONDITION(denominator != 0.0, "Complex division by zero");

  return blaze_complex32_make((real32)((((real64)a.real * b.real) + ((real64)a.imaginary * b.imaginary)) / denominator),
                              (real32)((((real64)a.imaginary * b.real) - ((real64)a.real * b.imaginary)) / denominator));
}

static NEXUS_MAYBE_UNUSED BComplex32 blaze_complex32_scale(BComplex32 value, real32 scalar) {
  return blaze_complex32_make(value.real * scalar, value.imaginary * scalar);
}

static NEXUS_MAYBE_UNUSED BComplex32 blaze_complex32_negate(BComplex32 value) {
  return blaze_complex32_make(-value.real, -value.imaginary);
}

static NEXUS_MAYBE_UNUSED BComplex32 blaze_complex32_conjugate(BComplex32 value) {
  return blaze_complex32_make(value.real, -value.imaginary);
}

static NEXUS_MAYBE_UNUSED real32 blaze_complex32_magnitude_squared(BComplex32 value) {
  return (value.real * value.real) + (value.imaginary * value.imaginary);
}

static NEXUS_MAYBE_UNUSED real32 blaze_complex32_magnitude(BComplex32 value) {
  return (real32)hypot((real64)value.real, (real64)value.imaginary);
}

static NEXUS_MAYBE_UNUSED real32 blaze_complex32_phase(BComplex32 value) {
  return (real32)atan2((real64)value.imaginary, (real64)value.real);
}

static NEXUS_MAYBE_UNUSED BComplex32 blaze_complex32_from_polar(real32 magnitude, real32 angle) {
  return blaze_complex32_make(magnitude * (real32)cos((real64)angle), magnitude * (real32)sin((real64)angle));
}

static NEXUS_MAYBE_UNUSED BComplex32 blaze_complex32_from_angle(real32 angle) {
  return blaze_complex32_from_polar(1.0f, angle);
}

/* --- 64-bit Complex Arithmetic --- */

static NEXUS_MAYBE_UNUSED BComplex64 blaze_complex64_make(real64 real, real64 imaginary) {
  BComplex64 result;
  result.real      = real;
  result.imaginary = imaginary;
  return result;
}

static NEXUS_MAYBE_UNUSED BComplex64 blaze_complex64_add(BComplex64 a, BComplex64 b) {
  return blaze_complex64_make(a.real + b.real, a.imaginary + b.imaginary);
}

static NEXUS_MAYBE_UNUSED BComplex64 blaze_complex64_subtract(BComplex64 a, BComplex64 b) {
  return blaze_complex64_make(a.real - b.real, a.imaginary - b.imaginary);
}

static NEXUS_MAYBE_UNUSED BComplex64 blaze_complex64_multiply(BComplex64 a, BComplex64 b) {
  return blaze_complex64_make((a.real * b.real) - (a.imaginary * b.imaginary), (a.real * b.imaginary) + (a.imaginary * b.real));
}

static NEXUS_MAYBE_UNUSED BComplex64 blaze_complex64_divide(BComplex64 a, BComplex64 b) {
  real64 ratio;
  real64 denominator;

  NEXUS_PROGRAM_PRECONDITION(b.real != 0.0 || b.imaginary != 0.0, "Complex division by zero");

  if (blaze_numerics_fabsf64(b.real) >= blaze_numerics_fabsf64(b.imaginary)) {
    ratio       = b.imaginary / b.real;
    denominator = b.real + (b.imaginary * ratio);

    return blaze_complex64_make((a.real + (a.imaginary * ratio)) / denominator, (a.imaginary - (a.real * ratio)) / denominator);
  }

  ratio       = b.real / b.imaginary;
  denominator = b.imaginary + (b.real * ratio);

  return blaze_complex64_make(((a.real * ratio) + a.imaginary) / denominator, ((a.imaginary * ratio) - a.real) / denominator);
}

static NEXUS_MAYBE_UNUSED BComplex64 blaze_complex64_scale(BComplex64 value, real64 scalar) {
  return blaze_complex64_make(value.real * scalar, value.imaginary * scalar);
}

static NEXUS_MAYBE_UNUSED BComplex64 blaze_complex64_negate(BComplex64 value) {
  return blaze_complex64_make(-value.real, -value.imaginary);
}

static NEXUS_MAYBE_UNUSED BComplex64 blaze_complex64_conjugate(BComplex64 value) {
  return blaze_complex64_make(value.real, -value.imaginary);
}

static NEXUS_MAYBE_UNUSED real64 blaze_complex64_magnitude_squared(BComplex64 value) {
  return (value.real * value.real) + (value.imaginary * value.imaginary);
}

static NEXUS_MAYBE_UNUSED real64 blaze_complex64_magnitude(BComplex64 value) {
  return hypot(value.real, value.imaginary);
}

static NEXUS_MAYBE_UNUSED real64 blaze_complex64_phase(BComplex64 value) {
  return atan2(value.imaginary, value.real);
}

static NEXUS_MAYBE_UNUSED BComplex64 blaze_complex64_from_polar(real64 magnitude, real64 angle) {
  return blaze_complex64_make(magnitude * cos(angle), magnitude * sin(angle));
}

static NEXUS_MAYBE_UNUSED BComplex64 blaze_complex64_from_angle(real64 angle) {
  return blaze_complex64_from_polar(1.0, angle);
}

/* -------------------------------------------------------------------------- */
/* VECTORS                                                                    */
/* -------------------------------------------------------------------------- */

/*
Componentwise arithmetic; multiply is the Hadamard product, not a dot product.
Scalar operations apply the right-hand scalar to every component.
Signed integer add/subtract/multiply and dot products require representable
products and partial sums; unsigned arithmetic wraps modulo the component
width. Dot products return the component type. Integer division truncates toward
zero. Division asserts nonzero divisors and rejects signed MIN / -1 in
NEXUS_DEVELOPER_MODE; these remain caller preconditions in release builds.
Integer magnitudes convert to real64 before arithmetic; 64-bit components may
round during that conversion. Floating magnitudes use hypot to avoid needless
intermediate overflow and underflow. Values own no resources or shared state.
*/

/*
Summary: a 2D vector with the selected component type.
*/
#define B_VECTOR2(component_type, label)                                                                                                             \
  typedef struct BVector2##label {                                                                                                                   \
    component_type x;                                                                                                                                \
    component_type y;                                                                                                                                \
  } BVector2##label;

/* Floating-point vectors. */
B_VECTOR2(f_real, f)
B_VECTOR2(real32, f32)
B_VECTOR2(real64, f64)

/* Signed integer vectors. */
B_VECTOR2(int8, i8)
B_VECTOR2(int16, i16)
B_VECTOR2(int32, i32)
B_VECTOR2(int64, i64)

/* Unsigned integer vectors. */
B_VECTOR2(uint8, u8)
B_VECTOR2(uint16, u16)
B_VECTOR2(uint32, u32)
B_VECTOR2(uint64, u64)

#undef B_VECTOR2

/*
Summary: construct a BVector2f from its components.
*/
static NEXUS_MAYBE_UNUSED BVector2f blaze_vector2f_make(f_real x_value, f_real y_value) {
  BVector2f result;

  result.x = x_value;
  result.y = y_value;

  return result;
}

/*
Summary: add two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector2f blaze_vector2f_add(BVector2f a, BVector2f b) {
  BVector2f result;

  result.x = a.x + b.x;
  result.y = a.y + b.y;

  return result;
}

/*
Summary: subtract two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector2f blaze_vector2f_subtract(BVector2f a, BVector2f b) {
  BVector2f result;

  result.x = a.x - b.x;
  result.y = a.y - b.y;

  return result;
}

/*
Summary: multiply two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector2f blaze_vector2f_multiply(BVector2f a, BVector2f b) {
  BVector2f result;

  result.x = a.x * b.x;
  result.y = a.y * b.y;

  return result;
}

/*
Summary: divide two vectors componentwise.
Errors: zero divisor components are programmer errors (asserts in developer mode).
*/
static NEXUS_MAYBE_UNUSED BVector2f blaze_vector2f_divide(BVector2f a, BVector2f b) {
  BVector2f result;

  NEXUS_PROGRAM_PRECONDITION(b.x != 0 && b.y != 0, "Vector division by zero");

  result.x = a.x / b.x;
  result.y = a.y / b.y;

  return result;
}

/*
Summary: add a scalar componentwise with a vector.
*/
static NEXUS_MAYBE_UNUSED BVector2f blaze_vector2f_add_scalar(BVector2f vector, f_real scalar) {
  BVector2f result;

  result.x = vector.x + scalar;
  result.y = vector.y + scalar;

  return result;
}

/*
Summary: subtract a scalar from every vector component.
*/
static NEXUS_MAYBE_UNUSED BVector2f blaze_vector2f_subtract_scalar(BVector2f vector, f_real scalar) {
  BVector2f result;

  result.x = vector.x - scalar;
  result.y = vector.y - scalar;

  return result;
}

/*
Summary: multiply a scalar componentwise with a vector.
*/
static NEXUS_MAYBE_UNUSED BVector2f blaze_vector2f_multiply_scalar(BVector2f vector, f_real scalar) {
  BVector2f result;

  result.x = vector.x * scalar;
  result.y = vector.y * scalar;

  return result;
}

/*
Summary: divide every vector component by a scalar.
Errors: a zero scalar is a programmer error (asserts in developer mode).
*/
static NEXUS_MAYBE_UNUSED BVector2f blaze_vector2f_divide_scalar(BVector2f vector, f_real scalar) {
  BVector2f result;

  NEXUS_PROGRAM_PRECONDITION(scalar != 0, "Vector division by zero");

  result.x = vector.x / scalar;
  result.y = vector.y / scalar;

  return result;
}

/*
Summary: compute the scalar dot product of two BVector2f values.
*/
static NEXUS_MAYBE_UNUSED f_real blaze_vector2f_dot(BVector2f a, BVector2f b) {
  return (a.x * b.x) + (a.y * b.y);
}

/*
Summary: compute the Euclidean length of a BVector2f.
*/
static NEXUS_MAYBE_UNUSED f_real blaze_vector2f_magnitude(BVector2f vector) {
  return blaze_numerics_hypot(vector.x, vector.y);
}

/*
Summary: construct a BVector2f32 from its components.
*/
static NEXUS_MAYBE_UNUSED BVector2f32 blaze_vector2f32_make(real32 x_value, real32 y_value) {
  BVector2f32 result;

  result.x = x_value;
  result.y = y_value;

  return result;
}

/*
Summary: add two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector2f32 blaze_vector2f32_add(BVector2f32 a, BVector2f32 b) {
  BVector2f32 result;

  result.x = a.x + b.x;
  result.y = a.y + b.y;

  return result;
}

/*
Summary: subtract two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector2f32 blaze_vector2f32_subtract(BVector2f32 a, BVector2f32 b) {
  BVector2f32 result;

  result.x = a.x - b.x;
  result.y = a.y - b.y;

  return result;
}

/*
Summary: multiply two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector2f32 blaze_vector2f32_multiply(BVector2f32 a, BVector2f32 b) {
  BVector2f32 result;

  result.x = a.x * b.x;
  result.y = a.y * b.y;

  return result;
}

/*
Summary: divide two vectors componentwise.
Errors: zero divisor components are programmer errors (asserts in developer mode).
*/
static NEXUS_MAYBE_UNUSED BVector2f32 blaze_vector2f32_divide(BVector2f32 a, BVector2f32 b) {
  BVector2f32 result;

  NEXUS_PROGRAM_PRECONDITION(b.x != 0 && b.y != 0, "Vector division by zero");

  result.x = a.x / b.x;
  result.y = a.y / b.y;

  return result;
}

/*
Summary: add a scalar componentwise with a vector.
*/
static NEXUS_MAYBE_UNUSED BVector2f32 blaze_vector2f32_add_scalar(BVector2f32 vector, real32 scalar) {
  BVector2f32 result;

  result.x = vector.x + scalar;
  result.y = vector.y + scalar;

  return result;
}

/*
Summary: subtract a scalar from every vector component.
*/
static NEXUS_MAYBE_UNUSED BVector2f32 blaze_vector2f32_subtract_scalar(BVector2f32 vector, real32 scalar) {
  BVector2f32 result;

  result.x = vector.x - scalar;
  result.y = vector.y - scalar;

  return result;
}

/*
Summary: multiply a scalar componentwise with a vector.
*/
static NEXUS_MAYBE_UNUSED BVector2f32 blaze_vector2f32_multiply_scalar(BVector2f32 vector, real32 scalar) {
  BVector2f32 result;

  result.x = vector.x * scalar;
  result.y = vector.y * scalar;

  return result;
}

/*
Summary: divide every vector component by a scalar.
Errors: a zero scalar is a programmer error (asserts in developer mode).
*/
static NEXUS_MAYBE_UNUSED BVector2f32 blaze_vector2f32_divide_scalar(BVector2f32 vector, real32 scalar) {
  BVector2f32 result;

  NEXUS_PROGRAM_PRECONDITION(scalar != 0, "Vector division by zero");

  result.x = vector.x / scalar;
  result.y = vector.y / scalar;

  return result;
}

/*
Summary: compute the scalar dot product of two BVector2f32 values.
*/
static NEXUS_MAYBE_UNUSED real32 blaze_vector2f32_dot(BVector2f32 a, BVector2f32 b) {
  return (a.x * b.x) + (a.y * b.y);
}

/*
Summary: compute the Euclidean length of a BVector2f32.
*/
static NEXUS_MAYBE_UNUSED real32 blaze_vector2f32_magnitude(BVector2f32 vector) {
  return blaze_numerics_hypotf32(vector.x, vector.y);
}

/*
Summary: construct a BVector2f64 from its components.
*/
static NEXUS_MAYBE_UNUSED BVector2f64 blaze_vector2f64_make(real64 x_value, real64 y_value) {
  BVector2f64 result;

  result.x = x_value;
  result.y = y_value;

  return result;
}

/*
Summary: add two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector2f64 blaze_vector2f64_add(BVector2f64 a, BVector2f64 b) {
  BVector2f64 result;

  result.x = a.x + b.x;
  result.y = a.y + b.y;

  return result;
}

/*
Summary: subtract two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector2f64 blaze_vector2f64_subtract(BVector2f64 a, BVector2f64 b) {
  BVector2f64 result;

  result.x = a.x - b.x;
  result.y = a.y - b.y;

  return result;
}

/*
Summary: multiply two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector2f64 blaze_vector2f64_multiply(BVector2f64 a, BVector2f64 b) {
  BVector2f64 result;

  result.x = a.x * b.x;
  result.y = a.y * b.y;

  return result;
}

/*
Summary: divide two vectors componentwise.
Errors: zero divisor components are programmer errors (asserts in developer mode).
*/
static NEXUS_MAYBE_UNUSED BVector2f64 blaze_vector2f64_divide(BVector2f64 a, BVector2f64 b) {
  BVector2f64 result;

  NEXUS_PROGRAM_PRECONDITION(b.x != 0 && b.y != 0, "Vector division by zero");

  result.x = a.x / b.x;
  result.y = a.y / b.y;

  return result;
}

/*
Summary: add a scalar componentwise with a vector.
*/
static NEXUS_MAYBE_UNUSED BVector2f64 blaze_vector2f64_add_scalar(BVector2f64 vector, real64 scalar) {
  BVector2f64 result;

  result.x = vector.x + scalar;
  result.y = vector.y + scalar;

  return result;
}

/*
Summary: subtract a scalar from every vector component.
*/
static NEXUS_MAYBE_UNUSED BVector2f64 blaze_vector2f64_subtract_scalar(BVector2f64 vector, real64 scalar) {
  BVector2f64 result;

  result.x = vector.x - scalar;
  result.y = vector.y - scalar;

  return result;
}

/*
Summary: multiply a scalar componentwise with a vector.
*/
static NEXUS_MAYBE_UNUSED BVector2f64 blaze_vector2f64_multiply_scalar(BVector2f64 vector, real64 scalar) {
  BVector2f64 result;

  result.x = vector.x * scalar;
  result.y = vector.y * scalar;

  return result;
}

/*
Summary: divide every vector component by a scalar.
Errors: a zero scalar is a programmer error (asserts in developer mode).
*/
static NEXUS_MAYBE_UNUSED BVector2f64 blaze_vector2f64_divide_scalar(BVector2f64 vector, real64 scalar) {
  BVector2f64 result;

  NEXUS_PROGRAM_PRECONDITION(scalar != 0, "Vector division by zero");

  result.x = vector.x / scalar;
  result.y = vector.y / scalar;

  return result;
}

/*
Summary: compute the scalar dot product of two BVector2f64 values.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_vector2f64_dot(BVector2f64 a, BVector2f64 b) {
  return (a.x * b.x) + (a.y * b.y);
}

/*
Summary: compute the Euclidean length of a BVector2f64.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_vector2f64_magnitude(BVector2f64 vector) {
  return blaze_numerics_hypotf64(vector.x, vector.y);
}

/*
Summary: construct a BVector2i8 from its components.
*/
static NEXUS_MAYBE_UNUSED BVector2i8 blaze_vector2i8_make(int8 x_value, int8 y_value) {
  BVector2i8 result;

  result.x = x_value;
  result.y = y_value;

  return result;
}

/*
Summary: add two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector2i8 blaze_vector2i8_add(BVector2i8 a, BVector2i8 b) {
  BVector2i8 result;

  result.x = (int8)((int32)a.x + (int32)b.x);
  result.y = (int8)((int32)a.y + (int32)b.y);

  return result;
}

/*
Summary: subtract two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector2i8 blaze_vector2i8_subtract(BVector2i8 a, BVector2i8 b) {
  BVector2i8 result;

  result.x = (int8)((int32)a.x - (int32)b.x);
  result.y = (int8)((int32)a.y - (int32)b.y);

  return result;
}

/*
Summary: multiply two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector2i8 blaze_vector2i8_multiply(BVector2i8 a, BVector2i8 b) {
  BVector2i8 result;

  result.x = (int8)((int32)a.x * (int32)b.x);
  result.y = (int8)((int32)a.y * (int32)b.y);

  return result;
}

/*
Summary: divide two vectors componentwise.
Errors: zero divisor components are programmer errors (asserts in developer mode).
  A minimum signed component divided by -1 also asserts in developer mode.
*/
static NEXUS_MAYBE_UNUSED BVector2i8 blaze_vector2i8_divide(BVector2i8 a, BVector2i8 b) {
  BVector2i8 result;

  NEXUS_PROGRAM_PRECONDITION(b.x != 0 && b.y != 0, "Vector division by zero");
  NEXUS_PROGRAM_PRECONDITION(!(a.x == INT8_MIN_VAL && b.x == -1) && !(a.y == INT8_MIN_VAL && b.y == -1), "Signed vector division overflow");

  result.x = (int8)((int32)a.x / (int32)b.x);
  result.y = (int8)((int32)a.y / (int32)b.y);

  return result;
}

/*
Summary: add a scalar componentwise with a vector.
*/
static NEXUS_MAYBE_UNUSED BVector2i8 blaze_vector2i8_add_scalar(BVector2i8 vector, int8 scalar) {
  BVector2i8 result;

  result.x = (int8)((int32)vector.x + (int32)scalar);
  result.y = (int8)((int32)vector.y + (int32)scalar);

  return result;
}

/*
Summary: subtract a scalar from every vector component.
*/
static NEXUS_MAYBE_UNUSED BVector2i8 blaze_vector2i8_subtract_scalar(BVector2i8 vector, int8 scalar) {
  BVector2i8 result;

  result.x = (int8)((int32)vector.x - (int32)scalar);
  result.y = (int8)((int32)vector.y - (int32)scalar);

  return result;
}

/*
Summary: multiply a scalar componentwise with a vector.
*/
static NEXUS_MAYBE_UNUSED BVector2i8 blaze_vector2i8_multiply_scalar(BVector2i8 vector, int8 scalar) {
  BVector2i8 result;

  result.x = (int8)((int32)vector.x * (int32)scalar);
  result.y = (int8)((int32)vector.y * (int32)scalar);

  return result;
}

/*
Summary: divide every vector component by a scalar.
Errors: a zero scalar is a programmer error (asserts in developer mode).
  A minimum signed component divided by -1 also asserts in developer mode.
*/
static NEXUS_MAYBE_UNUSED BVector2i8 blaze_vector2i8_divide_scalar(BVector2i8 vector, int8 scalar) {
  BVector2i8 result;

  NEXUS_PROGRAM_PRECONDITION(scalar != 0, "Vector division by zero");
  NEXUS_PROGRAM_PRECONDITION(!(vector.x == INT8_MIN_VAL && scalar == -1) && !(vector.y == INT8_MIN_VAL && scalar == -1),
                             "Signed vector division overflow");

  result.x = (int8)((int32)vector.x / (int32)scalar);
  result.y = (int8)((int32)vector.y / (int32)scalar);

  return result;
}

/*
Summary: compute the scalar dot product of two BVector2i8 values.
*/
static NEXUS_MAYBE_UNUSED int8 blaze_vector2i8_dot(BVector2i8 a, BVector2i8 b) {
  return (int8)(((int32)a.x * (int32)b.x) + ((int32)a.y * (int32)b.y));
}

/*
Summary: compute the Euclidean length of a BVector2i8.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_vector2i8_magnitude(BVector2i8 vector) {
  return blaze_numerics_hypotf64((real64)vector.x, (real64)vector.y);
}

/*
Summary: construct a BVector2i16 from its components.
*/
static NEXUS_MAYBE_UNUSED BVector2i16 blaze_vector2i16_make(int16 x_value, int16 y_value) {
  BVector2i16 result;

  result.x = x_value;
  result.y = y_value;

  return result;
}

/*
Summary: add two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector2i16 blaze_vector2i16_add(BVector2i16 a, BVector2i16 b) {
  BVector2i16 result;

  result.x = (int16)((int32)a.x + (int32)b.x);
  result.y = (int16)((int32)a.y + (int32)b.y);

  return result;
}

/*
Summary: subtract two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector2i16 blaze_vector2i16_subtract(BVector2i16 a, BVector2i16 b) {
  BVector2i16 result;

  result.x = (int16)((int32)a.x - (int32)b.x);
  result.y = (int16)((int32)a.y - (int32)b.y);

  return result;
}

/*
Summary: multiply two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector2i16 blaze_vector2i16_multiply(BVector2i16 a, BVector2i16 b) {
  BVector2i16 result;

  result.x = (int16)((int32)a.x * (int32)b.x);
  result.y = (int16)((int32)a.y * (int32)b.y);

  return result;
}

/*
Summary: divide two vectors componentwise.
Errors: zero divisor components are programmer errors (asserts in developer mode).
  A minimum signed component divided by -1 also asserts in developer mode.
*/
static NEXUS_MAYBE_UNUSED BVector2i16 blaze_vector2i16_divide(BVector2i16 a, BVector2i16 b) {
  BVector2i16 result;

  NEXUS_PROGRAM_PRECONDITION(b.x != 0 && b.y != 0, "Vector division by zero");
  NEXUS_PROGRAM_PRECONDITION(!(a.x == INT16_MIN_VAL && b.x == -1) && !(a.y == INT16_MIN_VAL && b.y == -1), "Signed vector division overflow");

  result.x = (int16)((int32)a.x / (int32)b.x);
  result.y = (int16)((int32)a.y / (int32)b.y);

  return result;
}

/*
Summary: add a scalar componentwise with a vector.
*/
static NEXUS_MAYBE_UNUSED BVector2i16 blaze_vector2i16_add_scalar(BVector2i16 vector, int16 scalar) {
  BVector2i16 result;

  result.x = (int16)((int32)vector.x + (int32)scalar);
  result.y = (int16)((int32)vector.y + (int32)scalar);

  return result;
}

/*
Summary: subtract a scalar from every vector component.
*/
static NEXUS_MAYBE_UNUSED BVector2i16 blaze_vector2i16_subtract_scalar(BVector2i16 vector, int16 scalar) {
  BVector2i16 result;

  result.x = (int16)((int32)vector.x - (int32)scalar);
  result.y = (int16)((int32)vector.y - (int32)scalar);

  return result;
}

/*
Summary: multiply a scalar componentwise with a vector.
*/
static NEXUS_MAYBE_UNUSED BVector2i16 blaze_vector2i16_multiply_scalar(BVector2i16 vector, int16 scalar) {
  BVector2i16 result;

  result.x = (int16)((int32)vector.x * (int32)scalar);
  result.y = (int16)((int32)vector.y * (int32)scalar);

  return result;
}

/*
Summary: divide every vector component by a scalar.
Errors: a zero scalar is a programmer error (asserts in developer mode).
  A minimum signed component divided by -1 also asserts in developer mode.
*/
static NEXUS_MAYBE_UNUSED BVector2i16 blaze_vector2i16_divide_scalar(BVector2i16 vector, int16 scalar) {
  BVector2i16 result;

  NEXUS_PROGRAM_PRECONDITION(scalar != 0, "Vector division by zero");
  NEXUS_PROGRAM_PRECONDITION(!(vector.x == INT16_MIN_VAL && scalar == -1) && !(vector.y == INT16_MIN_VAL && scalar == -1),
                             "Signed vector division overflow");

  result.x = (int16)((int32)vector.x / (int32)scalar);
  result.y = (int16)((int32)vector.y / (int32)scalar);

  return result;
}

/*
Summary: compute the scalar dot product of two BVector2i16 values.
*/
static NEXUS_MAYBE_UNUSED int16 blaze_vector2i16_dot(BVector2i16 a, BVector2i16 b) {
  return (int16)(((int32)a.x * (int32)b.x) + ((int32)a.y * (int32)b.y));
}

/*
Summary: compute the Euclidean length of a BVector2i16.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_vector2i16_magnitude(BVector2i16 vector) {
  return blaze_numerics_hypotf64((real64)vector.x, (real64)vector.y);
}

/*
Summary: construct a BVector2i32 from its components.
*/
static NEXUS_MAYBE_UNUSED BVector2i32 blaze_vector2i32_make(int32 x_value, int32 y_value) {
  BVector2i32 result;

  result.x = x_value;
  result.y = y_value;

  return result;
}

/*
Summary: add two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector2i32 blaze_vector2i32_add(BVector2i32 a, BVector2i32 b) {
  BVector2i32 result;

  result.x = a.x + b.x;
  result.y = a.y + b.y;

  return result;
}

/*
Summary: subtract two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector2i32 blaze_vector2i32_subtract(BVector2i32 a, BVector2i32 b) {
  BVector2i32 result;

  result.x = a.x - b.x;
  result.y = a.y - b.y;

  return result;
}

/*
Summary: multiply two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector2i32 blaze_vector2i32_multiply(BVector2i32 a, BVector2i32 b) {
  BVector2i32 result;

  result.x = a.x * b.x;
  result.y = a.y * b.y;

  return result;
}

/*
Summary: divide two vectors componentwise.
Errors: zero divisor components are programmer errors (asserts in developer mode).
  A minimum signed component divided by -1 also asserts in developer mode.
*/
static NEXUS_MAYBE_UNUSED BVector2i32 blaze_vector2i32_divide(BVector2i32 a, BVector2i32 b) {
  BVector2i32 result;

  NEXUS_PROGRAM_PRECONDITION(b.x != 0 && b.y != 0, "Vector division by zero");
  NEXUS_PROGRAM_PRECONDITION(!(a.x == INT32_MIN_VAL && b.x == -1) && !(a.y == INT32_MIN_VAL && b.y == -1), "Signed vector division overflow");

  result.x = a.x / b.x;
  result.y = a.y / b.y;

  return result;
}

/*
Summary: add a scalar componentwise with a vector.
*/
static NEXUS_MAYBE_UNUSED BVector2i32 blaze_vector2i32_add_scalar(BVector2i32 vector, int32 scalar) {
  BVector2i32 result;

  result.x = vector.x + scalar;
  result.y = vector.y + scalar;

  return result;
}

/*
Summary: subtract a scalar from every vector component.
*/
static NEXUS_MAYBE_UNUSED BVector2i32 blaze_vector2i32_subtract_scalar(BVector2i32 vector, int32 scalar) {
  BVector2i32 result;

  result.x = vector.x - scalar;
  result.y = vector.y - scalar;

  return result;
}

/*
Summary: multiply a scalar componentwise with a vector.
*/
static NEXUS_MAYBE_UNUSED BVector2i32 blaze_vector2i32_multiply_scalar(BVector2i32 vector, int32 scalar) {
  BVector2i32 result;

  result.x = vector.x * scalar;
  result.y = vector.y * scalar;

  return result;
}

/*
Summary: divide every vector component by a scalar.
Errors: a zero scalar is a programmer error (asserts in developer mode).
  A minimum signed component divided by -1 also asserts in developer mode.
*/
static NEXUS_MAYBE_UNUSED BVector2i32 blaze_vector2i32_divide_scalar(BVector2i32 vector, int32 scalar) {
  BVector2i32 result;

  NEXUS_PROGRAM_PRECONDITION(scalar != 0, "Vector division by zero");
  NEXUS_PROGRAM_PRECONDITION(!(vector.x == INT32_MIN_VAL && scalar == -1) && !(vector.y == INT32_MIN_VAL && scalar == -1),
                             "Signed vector division overflow");

  result.x = vector.x / scalar;
  result.y = vector.y / scalar;

  return result;
}

/*
Summary: compute the scalar dot product of two BVector2i32 values.
*/
static NEXUS_MAYBE_UNUSED int32 blaze_vector2i32_dot(BVector2i32 a, BVector2i32 b) {
  return (a.x * b.x) + (a.y * b.y);
}

/*
Summary: compute the Euclidean length of a BVector2i32.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_vector2i32_magnitude(BVector2i32 vector) {
  return blaze_numerics_hypotf64((real64)vector.x, (real64)vector.y);
}

/*
Summary: construct a BVector2i64 from its components.
*/
static NEXUS_MAYBE_UNUSED BVector2i64 blaze_vector2i64_make(int64 x_value, int64 y_value) {
  BVector2i64 result;

  result.x = x_value;
  result.y = y_value;

  return result;
}

/*
Summary: add two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector2i64 blaze_vector2i64_add(BVector2i64 a, BVector2i64 b) {
  BVector2i64 result;

  result.x = a.x + b.x;
  result.y = a.y + b.y;

  return result;
}

/*
Summary: subtract two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector2i64 blaze_vector2i64_subtract(BVector2i64 a, BVector2i64 b) {
  BVector2i64 result;

  result.x = a.x - b.x;
  result.y = a.y - b.y;

  return result;
}

/*
Summary: multiply two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector2i64 blaze_vector2i64_multiply(BVector2i64 a, BVector2i64 b) {
  BVector2i64 result;

  result.x = a.x * b.x;
  result.y = a.y * b.y;

  return result;
}

/*
Summary: divide two vectors componentwise.
Errors: zero divisor components are programmer errors (asserts in developer mode).
  A minimum signed component divided by -1 also asserts in developer mode.
*/
static NEXUS_MAYBE_UNUSED BVector2i64 blaze_vector2i64_divide(BVector2i64 a, BVector2i64 b) {
  BVector2i64 result;

  NEXUS_PROGRAM_PRECONDITION(b.x != 0 && b.y != 0, "Vector division by zero");
  NEXUS_PROGRAM_PRECONDITION(!(a.x == INT64_MIN_VAL && b.x == -1) && !(a.y == INT64_MIN_VAL && b.y == -1), "Signed vector division overflow");

  result.x = a.x / b.x;
  result.y = a.y / b.y;

  return result;
}

/*
Summary: add a scalar componentwise with a vector.
*/
static NEXUS_MAYBE_UNUSED BVector2i64 blaze_vector2i64_add_scalar(BVector2i64 vector, int64 scalar) {
  BVector2i64 result;

  result.x = vector.x + scalar;
  result.y = vector.y + scalar;

  return result;
}

/*
Summary: subtract a scalar from every vector component.
*/
static NEXUS_MAYBE_UNUSED BVector2i64 blaze_vector2i64_subtract_scalar(BVector2i64 vector, int64 scalar) {
  BVector2i64 result;

  result.x = vector.x - scalar;
  result.y = vector.y - scalar;

  return result;
}

/*
Summary: multiply a scalar componentwise with a vector.
*/
static NEXUS_MAYBE_UNUSED BVector2i64 blaze_vector2i64_multiply_scalar(BVector2i64 vector, int64 scalar) {
  BVector2i64 result;

  result.x = vector.x * scalar;
  result.y = vector.y * scalar;

  return result;
}

/*
Summary: divide every vector component by a scalar.
Errors: a zero scalar is a programmer error (asserts in developer mode).
  A minimum signed component divided by -1 also asserts in developer mode.
*/
static NEXUS_MAYBE_UNUSED BVector2i64 blaze_vector2i64_divide_scalar(BVector2i64 vector, int64 scalar) {
  BVector2i64 result;

  NEXUS_PROGRAM_PRECONDITION(scalar != 0, "Vector division by zero");
  NEXUS_PROGRAM_PRECONDITION(!(vector.x == INT64_MIN_VAL && scalar == -1) && !(vector.y == INT64_MIN_VAL && scalar == -1),
                             "Signed vector division overflow");

  result.x = vector.x / scalar;
  result.y = vector.y / scalar;

  return result;
}

/*
Summary: compute the scalar dot product of two BVector2i64 values.
*/
static NEXUS_MAYBE_UNUSED int64 blaze_vector2i64_dot(BVector2i64 a, BVector2i64 b) {
  return (a.x * b.x) + (a.y * b.y);
}

/*
Summary: compute the Euclidean length of a BVector2i64.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_vector2i64_magnitude(BVector2i64 vector) {
  return blaze_numerics_hypotf64((real64)vector.x, (real64)vector.y);
}

/*
Summary: construct a BVector2u8 from its components.
*/
static NEXUS_MAYBE_UNUSED BVector2u8 blaze_vector2u8_make(uint8 x_value, uint8 y_value) {
  BVector2u8 result;

  result.x = x_value;
  result.y = y_value;

  return result;
}

/*
Summary: add two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector2u8 blaze_vector2u8_add(BVector2u8 a, BVector2u8 b) {
  BVector2u8 result;

  result.x = (uint8)((uint32)a.x + (uint32)b.x);
  result.y = (uint8)((uint32)a.y + (uint32)b.y);

  return result;
}

/*
Summary: subtract two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector2u8 blaze_vector2u8_subtract(BVector2u8 a, BVector2u8 b) {
  BVector2u8 result;

  result.x = (uint8)((uint32)a.x - (uint32)b.x);
  result.y = (uint8)((uint32)a.y - (uint32)b.y);

  return result;
}

/*
Summary: multiply two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector2u8 blaze_vector2u8_multiply(BVector2u8 a, BVector2u8 b) {
  BVector2u8 result;

  result.x = (uint8)((uint32)a.x * (uint32)b.x);
  result.y = (uint8)((uint32)a.y * (uint32)b.y);

  return result;
}

/*
Summary: divide two vectors componentwise.
Errors: zero divisor components are programmer errors (asserts in developer mode).
*/
static NEXUS_MAYBE_UNUSED BVector2u8 blaze_vector2u8_divide(BVector2u8 a, BVector2u8 b) {
  BVector2u8 result;

  NEXUS_PROGRAM_PRECONDITION(b.x != 0 && b.y != 0, "Vector division by zero");

  result.x = (uint8)((uint32)a.x / (uint32)b.x);
  result.y = (uint8)((uint32)a.y / (uint32)b.y);

  return result;
}

/*
Summary: add a scalar componentwise with a vector.
*/
static NEXUS_MAYBE_UNUSED BVector2u8 blaze_vector2u8_add_scalar(BVector2u8 vector, uint8 scalar) {
  BVector2u8 result;

  result.x = (uint8)((uint32)vector.x + (uint32)scalar);
  result.y = (uint8)((uint32)vector.y + (uint32)scalar);

  return result;
}

/*
Summary: subtract a scalar from every vector component.
*/
static NEXUS_MAYBE_UNUSED BVector2u8 blaze_vector2u8_subtract_scalar(BVector2u8 vector, uint8 scalar) {
  BVector2u8 result;

  result.x = (uint8)((uint32)vector.x - (uint32)scalar);
  result.y = (uint8)((uint32)vector.y - (uint32)scalar);

  return result;
}

/*
Summary: multiply a scalar componentwise with a vector.
*/
static NEXUS_MAYBE_UNUSED BVector2u8 blaze_vector2u8_multiply_scalar(BVector2u8 vector, uint8 scalar) {
  BVector2u8 result;

  result.x = (uint8)((uint32)vector.x * (uint32)scalar);
  result.y = (uint8)((uint32)vector.y * (uint32)scalar);

  return result;
}

/*
Summary: divide every vector component by a scalar.
Errors: a zero scalar is a programmer error (asserts in developer mode).
*/
static NEXUS_MAYBE_UNUSED BVector2u8 blaze_vector2u8_divide_scalar(BVector2u8 vector, uint8 scalar) {
  BVector2u8 result;

  NEXUS_PROGRAM_PRECONDITION(scalar != 0, "Vector division by zero");

  result.x = (uint8)((uint32)vector.x / (uint32)scalar);
  result.y = (uint8)((uint32)vector.y / (uint32)scalar);

  return result;
}

/*
Summary: compute the scalar dot product of two BVector2u8 values.
*/
static NEXUS_MAYBE_UNUSED uint8 blaze_vector2u8_dot(BVector2u8 a, BVector2u8 b) {
  return (uint8)(((uint32)a.x * (uint32)b.x) + ((uint32)a.y * (uint32)b.y));
}

/*
Summary: compute the Euclidean length of a BVector2u8.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_vector2u8_magnitude(BVector2u8 vector) {
  return blaze_numerics_hypotf64((real64)vector.x, (real64)vector.y);
}

/*
Summary: construct a BVector2u16 from its components.
*/
static NEXUS_MAYBE_UNUSED BVector2u16 blaze_vector2u16_make(uint16 x_value, uint16 y_value) {
  BVector2u16 result;

  result.x = x_value;
  result.y = y_value;

  return result;
}

/*
Summary: add two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector2u16 blaze_vector2u16_add(BVector2u16 a, BVector2u16 b) {
  BVector2u16 result;

  result.x = (uint16)((uint32)a.x + (uint32)b.x);
  result.y = (uint16)((uint32)a.y + (uint32)b.y);

  return result;
}

/*
Summary: subtract two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector2u16 blaze_vector2u16_subtract(BVector2u16 a, BVector2u16 b) {
  BVector2u16 result;

  result.x = (uint16)((uint32)a.x - (uint32)b.x);
  result.y = (uint16)((uint32)a.y - (uint32)b.y);

  return result;
}

/*
Summary: multiply two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector2u16 blaze_vector2u16_multiply(BVector2u16 a, BVector2u16 b) {
  BVector2u16 result;

  result.x = (uint16)((uint32)a.x * (uint32)b.x);
  result.y = (uint16)((uint32)a.y * (uint32)b.y);

  return result;
}

/*
Summary: divide two vectors componentwise.
Errors: zero divisor components are programmer errors (asserts in developer mode).
*/
static NEXUS_MAYBE_UNUSED BVector2u16 blaze_vector2u16_divide(BVector2u16 a, BVector2u16 b) {
  BVector2u16 result;

  NEXUS_PROGRAM_PRECONDITION(b.x != 0 && b.y != 0, "Vector division by zero");

  result.x = (uint16)((uint32)a.x / (uint32)b.x);
  result.y = (uint16)((uint32)a.y / (uint32)b.y);

  return result;
}

/*
Summary: add a scalar componentwise with a vector.
*/
static NEXUS_MAYBE_UNUSED BVector2u16 blaze_vector2u16_add_scalar(BVector2u16 vector, uint16 scalar) {
  BVector2u16 result;

  result.x = (uint16)((uint32)vector.x + (uint32)scalar);
  result.y = (uint16)((uint32)vector.y + (uint32)scalar);

  return result;
}

/*
Summary: subtract a scalar from every vector component.
*/
static NEXUS_MAYBE_UNUSED BVector2u16 blaze_vector2u16_subtract_scalar(BVector2u16 vector, uint16 scalar) {
  BVector2u16 result;

  result.x = (uint16)((uint32)vector.x - (uint32)scalar);
  result.y = (uint16)((uint32)vector.y - (uint32)scalar);

  return result;
}

/*
Summary: multiply a scalar componentwise with a vector.
*/
static NEXUS_MAYBE_UNUSED BVector2u16 blaze_vector2u16_multiply_scalar(BVector2u16 vector, uint16 scalar) {
  BVector2u16 result;

  result.x = (uint16)((uint32)vector.x * (uint32)scalar);
  result.y = (uint16)((uint32)vector.y * (uint32)scalar);

  return result;
}

/*
Summary: divide every vector component by a scalar.
Errors: a zero scalar is a programmer error (asserts in developer mode).
*/
static NEXUS_MAYBE_UNUSED BVector2u16 blaze_vector2u16_divide_scalar(BVector2u16 vector, uint16 scalar) {
  BVector2u16 result;

  NEXUS_PROGRAM_PRECONDITION(scalar != 0, "Vector division by zero");

  result.x = (uint16)((uint32)vector.x / (uint32)scalar);
  result.y = (uint16)((uint32)vector.y / (uint32)scalar);

  return result;
}

/*
Summary: compute the scalar dot product of two BVector2u16 values.
*/
static NEXUS_MAYBE_UNUSED uint16 blaze_vector2u16_dot(BVector2u16 a, BVector2u16 b) {
  return (uint16)(((uint32)a.x * (uint32)b.x) + ((uint32)a.y * (uint32)b.y));
}

/*
Summary: compute the Euclidean length of a BVector2u16.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_vector2u16_magnitude(BVector2u16 vector) {
  return blaze_numerics_hypotf64((real64)vector.x, (real64)vector.y);
}

/*
Summary: construct a BVector2u32 from its components.
*/
static NEXUS_MAYBE_UNUSED BVector2u32 blaze_vector2u32_make(uint32 x_value, uint32 y_value) {
  BVector2u32 result;

  result.x = x_value;
  result.y = y_value;

  return result;
}

/*
Summary: add two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector2u32 blaze_vector2u32_add(BVector2u32 a, BVector2u32 b) {
  BVector2u32 result;

  result.x = a.x + b.x;
  result.y = a.y + b.y;

  return result;
}

/*
Summary: subtract two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector2u32 blaze_vector2u32_subtract(BVector2u32 a, BVector2u32 b) {
  BVector2u32 result;

  result.x = a.x - b.x;
  result.y = a.y - b.y;

  return result;
}

/*
Summary: multiply two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector2u32 blaze_vector2u32_multiply(BVector2u32 a, BVector2u32 b) {
  BVector2u32 result;

  result.x = a.x * b.x;
  result.y = a.y * b.y;

  return result;
}

/*
Summary: divide two vectors componentwise.
Errors: zero divisor components are programmer errors (asserts in developer mode).
*/
static NEXUS_MAYBE_UNUSED BVector2u32 blaze_vector2u32_divide(BVector2u32 a, BVector2u32 b) {
  BVector2u32 result;

  NEXUS_PROGRAM_PRECONDITION(b.x != 0 && b.y != 0, "Vector division by zero");

  result.x = a.x / b.x;
  result.y = a.y / b.y;

  return result;
}

/*
Summary: add a scalar componentwise with a vector.
*/
static NEXUS_MAYBE_UNUSED BVector2u32 blaze_vector2u32_add_scalar(BVector2u32 vector, uint32 scalar) {
  BVector2u32 result;

  result.x = vector.x + scalar;
  result.y = vector.y + scalar;

  return result;
}

/*
Summary: subtract a scalar from every vector component.
*/
static NEXUS_MAYBE_UNUSED BVector2u32 blaze_vector2u32_subtract_scalar(BVector2u32 vector, uint32 scalar) {
  BVector2u32 result;

  result.x = vector.x - scalar;
  result.y = vector.y - scalar;

  return result;
}

/*
Summary: multiply a scalar componentwise with a vector.
*/
static NEXUS_MAYBE_UNUSED BVector2u32 blaze_vector2u32_multiply_scalar(BVector2u32 vector, uint32 scalar) {
  BVector2u32 result;

  result.x = vector.x * scalar;
  result.y = vector.y * scalar;

  return result;
}

/*
Summary: divide every vector component by a scalar.
Errors: a zero scalar is a programmer error (asserts in developer mode).
*/
static NEXUS_MAYBE_UNUSED BVector2u32 blaze_vector2u32_divide_scalar(BVector2u32 vector, uint32 scalar) {
  BVector2u32 result;

  NEXUS_PROGRAM_PRECONDITION(scalar != 0, "Vector division by zero");

  result.x = vector.x / scalar;
  result.y = vector.y / scalar;

  return result;
}

/*
Summary: compute the scalar dot product of two BVector2u32 values.
*/
static NEXUS_MAYBE_UNUSED uint32 blaze_vector2u32_dot(BVector2u32 a, BVector2u32 b) {
  return (a.x * b.x) + (a.y * b.y);
}

/*
Summary: compute the Euclidean length of a BVector2u32.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_vector2u32_magnitude(BVector2u32 vector) {
  return blaze_numerics_hypotf64((real64)vector.x, (real64)vector.y);
}

/*
Summary: construct a BVector2u64 from its components.
*/
static NEXUS_MAYBE_UNUSED BVector2u64 blaze_vector2u64_make(uint64 x_value, uint64 y_value) {
  BVector2u64 result;

  result.x = x_value;
  result.y = y_value;

  return result;
}

/*
Summary: add two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector2u64 blaze_vector2u64_add(BVector2u64 a, BVector2u64 b) {
  BVector2u64 result;

  result.x = a.x + b.x;
  result.y = a.y + b.y;

  return result;
}

/*
Summary: subtract two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector2u64 blaze_vector2u64_subtract(BVector2u64 a, BVector2u64 b) {
  BVector2u64 result;

  result.x = a.x - b.x;
  result.y = a.y - b.y;

  return result;
}

/*
Summary: multiply two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector2u64 blaze_vector2u64_multiply(BVector2u64 a, BVector2u64 b) {
  BVector2u64 result;

  result.x = a.x * b.x;
  result.y = a.y * b.y;

  return result;
}

/*
Summary: divide two vectors componentwise.
Errors: zero divisor components are programmer errors (asserts in developer mode).
*/
static NEXUS_MAYBE_UNUSED BVector2u64 blaze_vector2u64_divide(BVector2u64 a, BVector2u64 b) {
  BVector2u64 result;

  NEXUS_PROGRAM_PRECONDITION(b.x != 0 && b.y != 0, "Vector division by zero");

  result.x = a.x / b.x;
  result.y = a.y / b.y;

  return result;
}

/*
Summary: add a scalar componentwise with a vector.
*/
static NEXUS_MAYBE_UNUSED BVector2u64 blaze_vector2u64_add_scalar(BVector2u64 vector, uint64 scalar) {
  BVector2u64 result;

  result.x = vector.x + scalar;
  result.y = vector.y + scalar;

  return result;
}

/*
Summary: subtract a scalar from every vector component.
*/
static NEXUS_MAYBE_UNUSED BVector2u64 blaze_vector2u64_subtract_scalar(BVector2u64 vector, uint64 scalar) {
  BVector2u64 result;

  result.x = vector.x - scalar;
  result.y = vector.y - scalar;

  return result;
}

/*
Summary: multiply a scalar componentwise with a vector.
*/
static NEXUS_MAYBE_UNUSED BVector2u64 blaze_vector2u64_multiply_scalar(BVector2u64 vector, uint64 scalar) {
  BVector2u64 result;

  result.x = vector.x * scalar;
  result.y = vector.y * scalar;

  return result;
}

/*
Summary: divide every vector component by a scalar.
Errors: a zero scalar is a programmer error (asserts in developer mode).
*/
static NEXUS_MAYBE_UNUSED BVector2u64 blaze_vector2u64_divide_scalar(BVector2u64 vector, uint64 scalar) {
  BVector2u64 result;

  NEXUS_PROGRAM_PRECONDITION(scalar != 0, "Vector division by zero");

  result.x = vector.x / scalar;
  result.y = vector.y / scalar;

  return result;
}

/*
Summary: compute the scalar dot product of two BVector2u64 values.
*/
static NEXUS_MAYBE_UNUSED uint64 blaze_vector2u64_dot(BVector2u64 a, BVector2u64 b) {
  return (a.x * b.x) + (a.y * b.y);
}

/*
Summary: compute the Euclidean length of a BVector2u64.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_vector2u64_magnitude(BVector2u64 vector) {
  return blaze_numerics_hypotf64((real64)vector.x, (real64)vector.y);
}

/*
Summary: a 3D vector with the selected component type.
*/
#define B_VECTOR3(component_type, label)                                                                                                             \
  typedef struct BVector3##label {                                                                                                                   \
    component_type x;                                                                                                                                \
    component_type y;                                                                                                                                \
    component_type z;                                                                                                                                \
  } BVector3##label;

/* Floating-point vectors. */
B_VECTOR3(f_real, f)
B_VECTOR3(real32, f32)
B_VECTOR3(real64, f64)

/* Signed integer vectors. */
B_VECTOR3(int8, i8)
B_VECTOR3(int16, i16)
B_VECTOR3(int32, i32)
B_VECTOR3(int64, i64)

/* Unsigned integer vectors. */
B_VECTOR3(uint8, u8)
B_VECTOR3(uint16, u16)
B_VECTOR3(uint32, u32)
B_VECTOR3(uint64, u64)

#undef B_VECTOR3

/*
Summary: construct a BVector3f from its components.
*/
static NEXUS_MAYBE_UNUSED BVector3f blaze_vector3f_make(f_real x_value, f_real y_value, f_real z_value) {
  BVector3f result;

  result.x = x_value;
  result.y = y_value;
  result.z = z_value;

  return result;
}

/*
Summary: add two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector3f blaze_vector3f_add(BVector3f a, BVector3f b) {
  BVector3f result;

  result.x = a.x + b.x;
  result.y = a.y + b.y;
  result.z = a.z + b.z;

  return result;
}

/*
Summary: subtract two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector3f blaze_vector3f_subtract(BVector3f a, BVector3f b) {
  BVector3f result;

  result.x = a.x - b.x;
  result.y = a.y - b.y;
  result.z = a.z - b.z;

  return result;
}

/*
Summary: multiply two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector3f blaze_vector3f_multiply(BVector3f a, BVector3f b) {
  BVector3f result;

  result.x = a.x * b.x;
  result.y = a.y * b.y;
  result.z = a.z * b.z;

  return result;
}

/*
Summary: divide two vectors componentwise.
Errors: zero divisor components are programmer errors (asserts in developer mode).
*/
static NEXUS_MAYBE_UNUSED BVector3f blaze_vector3f_divide(BVector3f a, BVector3f b) {
  BVector3f result;

  NEXUS_PROGRAM_PRECONDITION(b.x != 0 && b.y != 0 && b.z != 0, "Vector division by zero");

  result.x = a.x / b.x;
  result.y = a.y / b.y;
  result.z = a.z / b.z;

  return result;
}

/*
Summary: add a scalar componentwise with a vector.
*/
static NEXUS_MAYBE_UNUSED BVector3f blaze_vector3f_add_scalar(BVector3f vector, f_real scalar) {
  BVector3f result;

  result.x = vector.x + scalar;
  result.y = vector.y + scalar;
  result.z = vector.z + scalar;

  return result;
}

/*
Summary: subtract a scalar from every vector component.
*/
static NEXUS_MAYBE_UNUSED BVector3f blaze_vector3f_subtract_scalar(BVector3f vector, f_real scalar) {
  BVector3f result;

  result.x = vector.x - scalar;
  result.y = vector.y - scalar;
  result.z = vector.z - scalar;

  return result;
}

/*
Summary: multiply a scalar componentwise with a vector.
*/
static NEXUS_MAYBE_UNUSED BVector3f blaze_vector3f_multiply_scalar(BVector3f vector, f_real scalar) {
  BVector3f result;

  result.x = vector.x * scalar;
  result.y = vector.y * scalar;
  result.z = vector.z * scalar;

  return result;
}

/*
Summary: divide every vector component by a scalar.
Errors: a zero scalar is a programmer error (asserts in developer mode).
*/
static NEXUS_MAYBE_UNUSED BVector3f blaze_vector3f_divide_scalar(BVector3f vector, f_real scalar) {
  BVector3f result;

  NEXUS_PROGRAM_PRECONDITION(scalar != 0, "Vector division by zero");

  result.x = vector.x / scalar;
  result.y = vector.y / scalar;
  result.z = vector.z / scalar;

  return result;
}

/*
Summary: compute the scalar dot product of two BVector3f values.
*/
static NEXUS_MAYBE_UNUSED f_real blaze_vector3f_dot(BVector3f a, BVector3f b) {
  return ((a.x * b.x) + (a.y * b.y)) + (a.z * b.z);
}

/*
Summary: compute the Euclidean length of a BVector3f.
*/
static NEXUS_MAYBE_UNUSED f_real blaze_vector3f_magnitude(BVector3f vector) {
  return blaze_numerics_hypot(blaze_numerics_hypot(vector.x, vector.y), vector.z);
}

/*
Summary: construct a BVector3f32 from its components.
*/
static NEXUS_MAYBE_UNUSED BVector3f32 blaze_vector3f32_make(real32 x_value, real32 y_value, real32 z_value) {
  BVector3f32 result;

  result.x = x_value;
  result.y = y_value;
  result.z = z_value;

  return result;
}

/*
Summary: add two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector3f32 blaze_vector3f32_add(BVector3f32 a, BVector3f32 b) {
  BVector3f32 result;

  result.x = a.x + b.x;
  result.y = a.y + b.y;
  result.z = a.z + b.z;

  return result;
}

/*
Summary: subtract two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector3f32 blaze_vector3f32_subtract(BVector3f32 a, BVector3f32 b) {
  BVector3f32 result;

  result.x = a.x - b.x;
  result.y = a.y - b.y;
  result.z = a.z - b.z;

  return result;
}

/*
Summary: multiply two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector3f32 blaze_vector3f32_multiply(BVector3f32 a, BVector3f32 b) {
  BVector3f32 result;

  result.x = a.x * b.x;
  result.y = a.y * b.y;
  result.z = a.z * b.z;

  return result;
}

/*
Summary: divide two vectors componentwise.
Errors: zero divisor components are programmer errors (asserts in developer mode).
*/
static NEXUS_MAYBE_UNUSED BVector3f32 blaze_vector3f32_divide(BVector3f32 a, BVector3f32 b) {
  BVector3f32 result;

  NEXUS_PROGRAM_PRECONDITION(b.x != 0 && b.y != 0 && b.z != 0, "Vector division by zero");

  result.x = a.x / b.x;
  result.y = a.y / b.y;
  result.z = a.z / b.z;

  return result;
}

/*
Summary: add a scalar componentwise with a vector.
*/
static NEXUS_MAYBE_UNUSED BVector3f32 blaze_vector3f32_add_scalar(BVector3f32 vector, real32 scalar) {
  BVector3f32 result;

  result.x = vector.x + scalar;
  result.y = vector.y + scalar;
  result.z = vector.z + scalar;

  return result;
}

/*
Summary: subtract a scalar from every vector component.
*/
static NEXUS_MAYBE_UNUSED BVector3f32 blaze_vector3f32_subtract_scalar(BVector3f32 vector, real32 scalar) {
  BVector3f32 result;

  result.x = vector.x - scalar;
  result.y = vector.y - scalar;
  result.z = vector.z - scalar;

  return result;
}

/*
Summary: multiply a scalar componentwise with a vector.
*/
static NEXUS_MAYBE_UNUSED BVector3f32 blaze_vector3f32_multiply_scalar(BVector3f32 vector, real32 scalar) {
  BVector3f32 result;

  result.x = vector.x * scalar;
  result.y = vector.y * scalar;
  result.z = vector.z * scalar;

  return result;
}

/*
Summary: divide every vector component by a scalar.
Errors: a zero scalar is a programmer error (asserts in developer mode).
*/
static NEXUS_MAYBE_UNUSED BVector3f32 blaze_vector3f32_divide_scalar(BVector3f32 vector, real32 scalar) {
  BVector3f32 result;

  NEXUS_PROGRAM_PRECONDITION(scalar != 0, "Vector division by zero");

  result.x = vector.x / scalar;
  result.y = vector.y / scalar;
  result.z = vector.z / scalar;

  return result;
}

/*
Summary: compute the scalar dot product of two BVector3f32 values.
*/
static NEXUS_MAYBE_UNUSED real32 blaze_vector3f32_dot(BVector3f32 a, BVector3f32 b) {
  return ((a.x * b.x) + (a.y * b.y)) + (a.z * b.z);
}

/*
Summary: compute the Euclidean length of a BVector3f32.
*/
static NEXUS_MAYBE_UNUSED real32 blaze_vector3f32_magnitude(BVector3f32 vector) {
  return blaze_numerics_hypotf32(blaze_numerics_hypotf32(vector.x, vector.y), vector.z);
}

/*
Summary: construct a BVector3f64 from its components.
*/
static NEXUS_MAYBE_UNUSED BVector3f64 blaze_vector3f64_make(real64 x_value, real64 y_value, real64 z_value) {
  BVector3f64 result;

  result.x = x_value;
  result.y = y_value;
  result.z = z_value;

  return result;
}

/*
Summary: add two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector3f64 blaze_vector3f64_add(BVector3f64 a, BVector3f64 b) {
  BVector3f64 result;

  result.x = a.x + b.x;
  result.y = a.y + b.y;
  result.z = a.z + b.z;

  return result;
}

/*
Summary: subtract two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector3f64 blaze_vector3f64_subtract(BVector3f64 a, BVector3f64 b) {
  BVector3f64 result;

  result.x = a.x - b.x;
  result.y = a.y - b.y;
  result.z = a.z - b.z;

  return result;
}

/*
Summary: multiply two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector3f64 blaze_vector3f64_multiply(BVector3f64 a, BVector3f64 b) {
  BVector3f64 result;

  result.x = a.x * b.x;
  result.y = a.y * b.y;
  result.z = a.z * b.z;

  return result;
}

/*
Summary: divide two vectors componentwise.
Errors: zero divisor components are programmer errors (asserts in developer mode).
*/
static NEXUS_MAYBE_UNUSED BVector3f64 blaze_vector3f64_divide(BVector3f64 a, BVector3f64 b) {
  BVector3f64 result;

  NEXUS_PROGRAM_PRECONDITION(b.x != 0 && b.y != 0 && b.z != 0, "Vector division by zero");

  result.x = a.x / b.x;
  result.y = a.y / b.y;
  result.z = a.z / b.z;

  return result;
}

/*
Summary: add a scalar componentwise with a vector.
*/
static NEXUS_MAYBE_UNUSED BVector3f64 blaze_vector3f64_add_scalar(BVector3f64 vector, real64 scalar) {
  BVector3f64 result;

  result.x = vector.x + scalar;
  result.y = vector.y + scalar;
  result.z = vector.z + scalar;

  return result;
}

/*
Summary: subtract a scalar from every vector component.
*/
static NEXUS_MAYBE_UNUSED BVector3f64 blaze_vector3f64_subtract_scalar(BVector3f64 vector, real64 scalar) {
  BVector3f64 result;

  result.x = vector.x - scalar;
  result.y = vector.y - scalar;
  result.z = vector.z - scalar;

  return result;
}

/*
Summary: multiply a scalar componentwise with a vector.
*/
static NEXUS_MAYBE_UNUSED BVector3f64 blaze_vector3f64_multiply_scalar(BVector3f64 vector, real64 scalar) {
  BVector3f64 result;

  result.x = vector.x * scalar;
  result.y = vector.y * scalar;
  result.z = vector.z * scalar;

  return result;
}

/*
Summary: divide every vector component by a scalar.
Errors: a zero scalar is a programmer error (asserts in developer mode).
*/
static NEXUS_MAYBE_UNUSED BVector3f64 blaze_vector3f64_divide_scalar(BVector3f64 vector, real64 scalar) {
  BVector3f64 result;

  NEXUS_PROGRAM_PRECONDITION(scalar != 0, "Vector division by zero");

  result.x = vector.x / scalar;
  result.y = vector.y / scalar;
  result.z = vector.z / scalar;

  return result;
}

/*
Summary: compute the scalar dot product of two BVector3f64 values.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_vector3f64_dot(BVector3f64 a, BVector3f64 b) {
  return ((a.x * b.x) + (a.y * b.y)) + (a.z * b.z);
}

/*
Summary: compute the Euclidean length of a BVector3f64.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_vector3f64_magnitude(BVector3f64 vector) {
  return blaze_numerics_hypotf64(blaze_numerics_hypotf64(vector.x, vector.y), vector.z);
}

/*
Summary: construct a BVector3i8 from its components.
*/
static NEXUS_MAYBE_UNUSED BVector3i8 blaze_vector3i8_make(int8 x_value, int8 y_value, int8 z_value) {
  BVector3i8 result;

  result.x = x_value;
  result.y = y_value;
  result.z = z_value;

  return result;
}

/*
Summary: add two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector3i8 blaze_vector3i8_add(BVector3i8 a, BVector3i8 b) {
  BVector3i8 result;

  result.x = (int8)((int32)a.x + (int32)b.x);
  result.y = (int8)((int32)a.y + (int32)b.y);
  result.z = (int8)((int32)a.z + (int32)b.z);

  return result;
}

/*
Summary: subtract two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector3i8 blaze_vector3i8_subtract(BVector3i8 a, BVector3i8 b) {
  BVector3i8 result;

  result.x = (int8)((int32)a.x - (int32)b.x);
  result.y = (int8)((int32)a.y - (int32)b.y);
  result.z = (int8)((int32)a.z - (int32)b.z);

  return result;
}

/*
Summary: multiply two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector3i8 blaze_vector3i8_multiply(BVector3i8 a, BVector3i8 b) {
  BVector3i8 result;

  result.x = (int8)((int32)a.x * (int32)b.x);
  result.y = (int8)((int32)a.y * (int32)b.y);
  result.z = (int8)((int32)a.z * (int32)b.z);

  return result;
}

/*
Summary: divide two vectors componentwise.
Errors: zero divisor components are programmer errors (asserts in developer mode).
  A minimum signed component divided by -1 also asserts in developer mode.
*/
static NEXUS_MAYBE_UNUSED BVector3i8 blaze_vector3i8_divide(BVector3i8 a, BVector3i8 b) {
  BVector3i8 result;

  NEXUS_PROGRAM_PRECONDITION(b.x != 0 && b.y != 0 && b.z != 0, "Vector division by zero");
  NEXUS_PROGRAM_PRECONDITION(!(a.x == INT8_MIN_VAL && b.x == -1) && !(a.y == INT8_MIN_VAL && b.y == -1) && !(a.z == INT8_MIN_VAL && b.z == -1),
                             "Signed vector division overflow");

  result.x = (int8)((int32)a.x / (int32)b.x);
  result.y = (int8)((int32)a.y / (int32)b.y);
  result.z = (int8)((int32)a.z / (int32)b.z);

  return result;
}

/*
Summary: add a scalar componentwise with a vector.
*/
static NEXUS_MAYBE_UNUSED BVector3i8 blaze_vector3i8_add_scalar(BVector3i8 vector, int8 scalar) {
  BVector3i8 result;

  result.x = (int8)((int32)vector.x + (int32)scalar);
  result.y = (int8)((int32)vector.y + (int32)scalar);
  result.z = (int8)((int32)vector.z + (int32)scalar);

  return result;
}

/*
Summary: subtract a scalar from every vector component.
*/
static NEXUS_MAYBE_UNUSED BVector3i8 blaze_vector3i8_subtract_scalar(BVector3i8 vector, int8 scalar) {
  BVector3i8 result;

  result.x = (int8)((int32)vector.x - (int32)scalar);
  result.y = (int8)((int32)vector.y - (int32)scalar);
  result.z = (int8)((int32)vector.z - (int32)scalar);

  return result;
}

/*
Summary: multiply a scalar componentwise with a vector.
*/
static NEXUS_MAYBE_UNUSED BVector3i8 blaze_vector3i8_multiply_scalar(BVector3i8 vector, int8 scalar) {
  BVector3i8 result;

  result.x = (int8)((int32)vector.x * (int32)scalar);
  result.y = (int8)((int32)vector.y * (int32)scalar);
  result.z = (int8)((int32)vector.z * (int32)scalar);

  return result;
}

/*
Summary: divide every vector component by a scalar.
Errors: a zero scalar is a programmer error (asserts in developer mode).
  A minimum signed component divided by -1 also asserts in developer mode.
*/
static NEXUS_MAYBE_UNUSED BVector3i8 blaze_vector3i8_divide_scalar(BVector3i8 vector, int8 scalar) {
  BVector3i8 result;

  NEXUS_PROGRAM_PRECONDITION(scalar != 0, "Vector division by zero");
  NEXUS_PROGRAM_PRECONDITION(!(vector.x == INT8_MIN_VAL && scalar == -1) && !(vector.y == INT8_MIN_VAL && scalar == -1) &&
                                 !(vector.z == INT8_MIN_VAL && scalar == -1),
                             "Signed vector division overflow");

  result.x = (int8)((int32)vector.x / (int32)scalar);
  result.y = (int8)((int32)vector.y / (int32)scalar);
  result.z = (int8)((int32)vector.z / (int32)scalar);

  return result;
}

/*
Summary: compute the scalar dot product of two BVector3i8 values.
*/
static NEXUS_MAYBE_UNUSED int8 blaze_vector3i8_dot(BVector3i8 a, BVector3i8 b) {
  return (int8)((((int32)a.x * (int32)b.x) + ((int32)a.y * (int32)b.y)) + ((int32)a.z * (int32)b.z));
}

/*
Summary: compute the Euclidean length of a BVector3i8.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_vector3i8_magnitude(BVector3i8 vector) {
  return blaze_numerics_hypotf64(blaze_numerics_hypotf64((real64)vector.x, (real64)vector.y), (real64)vector.z);
}

/*
Summary: construct a BVector3i16 from its components.
*/
static NEXUS_MAYBE_UNUSED BVector3i16 blaze_vector3i16_make(int16 x_value, int16 y_value, int16 z_value) {
  BVector3i16 result;

  result.x = x_value;
  result.y = y_value;
  result.z = z_value;

  return result;
}

/*
Summary: add two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector3i16 blaze_vector3i16_add(BVector3i16 a, BVector3i16 b) {
  BVector3i16 result;

  result.x = (int16)((int32)a.x + (int32)b.x);
  result.y = (int16)((int32)a.y + (int32)b.y);
  result.z = (int16)((int32)a.z + (int32)b.z);

  return result;
}

/*
Summary: subtract two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector3i16 blaze_vector3i16_subtract(BVector3i16 a, BVector3i16 b) {
  BVector3i16 result;

  result.x = (int16)((int32)a.x - (int32)b.x);
  result.y = (int16)((int32)a.y - (int32)b.y);
  result.z = (int16)((int32)a.z - (int32)b.z);

  return result;
}

/*
Summary: multiply two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector3i16 blaze_vector3i16_multiply(BVector3i16 a, BVector3i16 b) {
  BVector3i16 result;

  result.x = (int16)((int32)a.x * (int32)b.x);
  result.y = (int16)((int32)a.y * (int32)b.y);
  result.z = (int16)((int32)a.z * (int32)b.z);

  return result;
}

/*
Summary: divide two vectors componentwise.
Errors: zero divisor components are programmer errors (asserts in developer mode).
  A minimum signed component divided by -1 also asserts in developer mode.
*/
static NEXUS_MAYBE_UNUSED BVector3i16 blaze_vector3i16_divide(BVector3i16 a, BVector3i16 b) {
  BVector3i16 result;

  NEXUS_PROGRAM_PRECONDITION(b.x != 0 && b.y != 0 && b.z != 0, "Vector division by zero");
  NEXUS_PROGRAM_PRECONDITION(!(a.x == INT16_MIN_VAL && b.x == -1) && !(a.y == INT16_MIN_VAL && b.y == -1) && !(a.z == INT16_MIN_VAL && b.z == -1),
                             "Signed vector division overflow");

  result.x = (int16)((int32)a.x / (int32)b.x);
  result.y = (int16)((int32)a.y / (int32)b.y);
  result.z = (int16)((int32)a.z / (int32)b.z);

  return result;
}

/*
Summary: add a scalar componentwise with a vector.
*/
static NEXUS_MAYBE_UNUSED BVector3i16 blaze_vector3i16_add_scalar(BVector3i16 vector, int16 scalar) {
  BVector3i16 result;

  result.x = (int16)((int32)vector.x + (int32)scalar);
  result.y = (int16)((int32)vector.y + (int32)scalar);
  result.z = (int16)((int32)vector.z + (int32)scalar);

  return result;
}

/*
Summary: subtract a scalar from every vector component.
*/
static NEXUS_MAYBE_UNUSED BVector3i16 blaze_vector3i16_subtract_scalar(BVector3i16 vector, int16 scalar) {
  BVector3i16 result;

  result.x = (int16)((int32)vector.x - (int32)scalar);
  result.y = (int16)((int32)vector.y - (int32)scalar);
  result.z = (int16)((int32)vector.z - (int32)scalar);

  return result;
}

/*
Summary: multiply a scalar componentwise with a vector.
*/
static NEXUS_MAYBE_UNUSED BVector3i16 blaze_vector3i16_multiply_scalar(BVector3i16 vector, int16 scalar) {
  BVector3i16 result;

  result.x = (int16)((int32)vector.x * (int32)scalar);
  result.y = (int16)((int32)vector.y * (int32)scalar);
  result.z = (int16)((int32)vector.z * (int32)scalar);

  return result;
}

/*
Summary: divide every vector component by a scalar.
Errors: a zero scalar is a programmer error (asserts in developer mode).
  A minimum signed component divided by -1 also asserts in developer mode.
*/
static NEXUS_MAYBE_UNUSED BVector3i16 blaze_vector3i16_divide_scalar(BVector3i16 vector, int16 scalar) {
  BVector3i16 result;

  NEXUS_PROGRAM_PRECONDITION(scalar != 0, "Vector division by zero");
  NEXUS_PROGRAM_PRECONDITION(!(vector.x == INT16_MIN_VAL && scalar == -1) && !(vector.y == INT16_MIN_VAL && scalar == -1) &&
                                 !(vector.z == INT16_MIN_VAL && scalar == -1),
                             "Signed vector division overflow");

  result.x = (int16)((int32)vector.x / (int32)scalar);
  result.y = (int16)((int32)vector.y / (int32)scalar);
  result.z = (int16)((int32)vector.z / (int32)scalar);

  return result;
}

/*
Summary: compute the scalar dot product of two BVector3i16 values.
*/
static NEXUS_MAYBE_UNUSED int16 blaze_vector3i16_dot(BVector3i16 a, BVector3i16 b) {
  return (int16)((((int32)a.x * (int32)b.x) + ((int32)a.y * (int32)b.y)) + ((int32)a.z * (int32)b.z));
}

/*
Summary: compute the Euclidean length of a BVector3i16.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_vector3i16_magnitude(BVector3i16 vector) {
  return blaze_numerics_hypotf64(blaze_numerics_hypotf64((real64)vector.x, (real64)vector.y), (real64)vector.z);
}

/*
Summary: construct a BVector3i32 from its components.
*/
static NEXUS_MAYBE_UNUSED BVector3i32 blaze_vector3i32_make(int32 x_value, int32 y_value, int32 z_value) {
  BVector3i32 result;

  result.x = x_value;
  result.y = y_value;
  result.z = z_value;

  return result;
}

/*
Summary: add two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector3i32 blaze_vector3i32_add(BVector3i32 a, BVector3i32 b) {
  BVector3i32 result;

  result.x = a.x + b.x;
  result.y = a.y + b.y;
  result.z = a.z + b.z;

  return result;
}

/*
Summary: subtract two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector3i32 blaze_vector3i32_subtract(BVector3i32 a, BVector3i32 b) {
  BVector3i32 result;

  result.x = a.x - b.x;
  result.y = a.y - b.y;
  result.z = a.z - b.z;

  return result;
}

/*
Summary: multiply two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector3i32 blaze_vector3i32_multiply(BVector3i32 a, BVector3i32 b) {
  BVector3i32 result;

  result.x = a.x * b.x;
  result.y = a.y * b.y;
  result.z = a.z * b.z;

  return result;
}

/*
Summary: divide two vectors componentwise.
Errors: zero divisor components are programmer errors (asserts in developer mode).
  A minimum signed component divided by -1 also asserts in developer mode.
*/
static NEXUS_MAYBE_UNUSED BVector3i32 blaze_vector3i32_divide(BVector3i32 a, BVector3i32 b) {
  BVector3i32 result;

  NEXUS_PROGRAM_PRECONDITION(b.x != 0 && b.y != 0 && b.z != 0, "Vector division by zero");
  NEXUS_PROGRAM_PRECONDITION(!(a.x == INT32_MIN_VAL && b.x == -1) && !(a.y == INT32_MIN_VAL && b.y == -1) && !(a.z == INT32_MIN_VAL && b.z == -1),
                             "Signed vector division overflow");

  result.x = a.x / b.x;
  result.y = a.y / b.y;
  result.z = a.z / b.z;

  return result;
}

/*
Summary: add a scalar componentwise with a vector.
*/
static NEXUS_MAYBE_UNUSED BVector3i32 blaze_vector3i32_add_scalar(BVector3i32 vector, int32 scalar) {
  BVector3i32 result;

  result.x = vector.x + scalar;
  result.y = vector.y + scalar;
  result.z = vector.z + scalar;

  return result;
}

/*
Summary: subtract a scalar from every vector component.
*/
static NEXUS_MAYBE_UNUSED BVector3i32 blaze_vector3i32_subtract_scalar(BVector3i32 vector, int32 scalar) {
  BVector3i32 result;

  result.x = vector.x - scalar;
  result.y = vector.y - scalar;
  result.z = vector.z - scalar;

  return result;
}

/*
Summary: multiply a scalar componentwise with a vector.
*/
static NEXUS_MAYBE_UNUSED BVector3i32 blaze_vector3i32_multiply_scalar(BVector3i32 vector, int32 scalar) {
  BVector3i32 result;

  result.x = vector.x * scalar;
  result.y = vector.y * scalar;
  result.z = vector.z * scalar;

  return result;
}

/*
Summary: divide every vector component by a scalar.
Errors: a zero scalar is a programmer error (asserts in developer mode).
  A minimum signed component divided by -1 also asserts in developer mode.
*/
static NEXUS_MAYBE_UNUSED BVector3i32 blaze_vector3i32_divide_scalar(BVector3i32 vector, int32 scalar) {
  BVector3i32 result;

  NEXUS_PROGRAM_PRECONDITION(scalar != 0, "Vector division by zero");
  NEXUS_PROGRAM_PRECONDITION(!(vector.x == INT32_MIN_VAL && scalar == -1) && !(vector.y == INT32_MIN_VAL && scalar == -1) &&
                                 !(vector.z == INT32_MIN_VAL && scalar == -1),
                             "Signed vector division overflow");

  result.x = vector.x / scalar;
  result.y = vector.y / scalar;
  result.z = vector.z / scalar;

  return result;
}

/*
Summary: compute the scalar dot product of two BVector3i32 values.
*/
static NEXUS_MAYBE_UNUSED int32 blaze_vector3i32_dot(BVector3i32 a, BVector3i32 b) {
  return ((a.x * b.x) + (a.y * b.y)) + (a.z * b.z);
}

/*
Summary: compute the Euclidean length of a BVector3i32.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_vector3i32_magnitude(BVector3i32 vector) {
  return blaze_numerics_hypotf64(blaze_numerics_hypotf64((real64)vector.x, (real64)vector.y), (real64)vector.z);
}

/*
Summary: construct a BVector3i64 from its components.
*/
static NEXUS_MAYBE_UNUSED BVector3i64 blaze_vector3i64_make(int64 x_value, int64 y_value, int64 z_value) {
  BVector3i64 result;

  result.x = x_value;
  result.y = y_value;
  result.z = z_value;

  return result;
}

/*
Summary: add two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector3i64 blaze_vector3i64_add(BVector3i64 a, BVector3i64 b) {
  BVector3i64 result;

  result.x = a.x + b.x;
  result.y = a.y + b.y;
  result.z = a.z + b.z;

  return result;
}

/*
Summary: subtract two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector3i64 blaze_vector3i64_subtract(BVector3i64 a, BVector3i64 b) {
  BVector3i64 result;

  result.x = a.x - b.x;
  result.y = a.y - b.y;
  result.z = a.z - b.z;

  return result;
}

/*
Summary: multiply two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector3i64 blaze_vector3i64_multiply(BVector3i64 a, BVector3i64 b) {
  BVector3i64 result;

  result.x = a.x * b.x;
  result.y = a.y * b.y;
  result.z = a.z * b.z;

  return result;
}

/*
Summary: divide two vectors componentwise.
Errors: zero divisor components are programmer errors (asserts in developer mode).
  A minimum signed component divided by -1 also asserts in developer mode.
*/
static NEXUS_MAYBE_UNUSED BVector3i64 blaze_vector3i64_divide(BVector3i64 a, BVector3i64 b) {
  BVector3i64 result;

  NEXUS_PROGRAM_PRECONDITION(b.x != 0 && b.y != 0 && b.z != 0, "Vector division by zero");
  NEXUS_PROGRAM_PRECONDITION(!(a.x == INT64_MIN_VAL && b.x == -1) && !(a.y == INT64_MIN_VAL && b.y == -1) && !(a.z == INT64_MIN_VAL && b.z == -1),
                             "Signed vector division overflow");

  result.x = a.x / b.x;
  result.y = a.y / b.y;
  result.z = a.z / b.z;

  return result;
}

/*
Summary: add a scalar componentwise with a vector.
*/
static NEXUS_MAYBE_UNUSED BVector3i64 blaze_vector3i64_add_scalar(BVector3i64 vector, int64 scalar) {
  BVector3i64 result;

  result.x = vector.x + scalar;
  result.y = vector.y + scalar;
  result.z = vector.z + scalar;

  return result;
}

/*
Summary: subtract a scalar from every vector component.
*/
static NEXUS_MAYBE_UNUSED BVector3i64 blaze_vector3i64_subtract_scalar(BVector3i64 vector, int64 scalar) {
  BVector3i64 result;

  result.x = vector.x - scalar;
  result.y = vector.y - scalar;
  result.z = vector.z - scalar;

  return result;
}

/*
Summary: multiply a scalar componentwise with a vector.
*/
static NEXUS_MAYBE_UNUSED BVector3i64 blaze_vector3i64_multiply_scalar(BVector3i64 vector, int64 scalar) {
  BVector3i64 result;

  result.x = vector.x * scalar;
  result.y = vector.y * scalar;
  result.z = vector.z * scalar;

  return result;
}

/*
Summary: divide every vector component by a scalar.
Errors: a zero scalar is a programmer error (asserts in developer mode).
  A minimum signed component divided by -1 also asserts in developer mode.
*/
static NEXUS_MAYBE_UNUSED BVector3i64 blaze_vector3i64_divide_scalar(BVector3i64 vector, int64 scalar) {
  BVector3i64 result;

  NEXUS_PROGRAM_PRECONDITION(scalar != 0, "Vector division by zero");
  NEXUS_PROGRAM_PRECONDITION(!(vector.x == INT64_MIN_VAL && scalar == -1) && !(vector.y == INT64_MIN_VAL && scalar == -1) &&
                                 !(vector.z == INT64_MIN_VAL && scalar == -1),
                             "Signed vector division overflow");

  result.x = vector.x / scalar;
  result.y = vector.y / scalar;
  result.z = vector.z / scalar;

  return result;
}

/*
Summary: compute the scalar dot product of two BVector3i64 values.
*/
static NEXUS_MAYBE_UNUSED int64 blaze_vector3i64_dot(BVector3i64 a, BVector3i64 b) {
  return ((a.x * b.x) + (a.y * b.y)) + (a.z * b.z);
}

/*
Summary: compute the Euclidean length of a BVector3i64.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_vector3i64_magnitude(BVector3i64 vector) {
  return blaze_numerics_hypotf64(blaze_numerics_hypotf64((real64)vector.x, (real64)vector.y), (real64)vector.z);
}

/*
Summary: construct a BVector3u8 from its components.
*/
static NEXUS_MAYBE_UNUSED BVector3u8 blaze_vector3u8_make(uint8 x_value, uint8 y_value, uint8 z_value) {
  BVector3u8 result;

  result.x = x_value;
  result.y = y_value;
  result.z = z_value;

  return result;
}

/*
Summary: add two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector3u8 blaze_vector3u8_add(BVector3u8 a, BVector3u8 b) {
  BVector3u8 result;

  result.x = (uint8)((uint32)a.x + (uint32)b.x);
  result.y = (uint8)((uint32)a.y + (uint32)b.y);
  result.z = (uint8)((uint32)a.z + (uint32)b.z);

  return result;
}

/*
Summary: subtract two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector3u8 blaze_vector3u8_subtract(BVector3u8 a, BVector3u8 b) {
  BVector3u8 result;

  result.x = (uint8)((uint32)a.x - (uint32)b.x);
  result.y = (uint8)((uint32)a.y - (uint32)b.y);
  result.z = (uint8)((uint32)a.z - (uint32)b.z);

  return result;
}

/*
Summary: multiply two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector3u8 blaze_vector3u8_multiply(BVector3u8 a, BVector3u8 b) {
  BVector3u8 result;

  result.x = (uint8)((uint32)a.x * (uint32)b.x);
  result.y = (uint8)((uint32)a.y * (uint32)b.y);
  result.z = (uint8)((uint32)a.z * (uint32)b.z);

  return result;
}

/*
Summary: divide two vectors componentwise.
Errors: zero divisor components are programmer errors (asserts in developer mode).
*/
static NEXUS_MAYBE_UNUSED BVector3u8 blaze_vector3u8_divide(BVector3u8 a, BVector3u8 b) {
  BVector3u8 result;

  NEXUS_PROGRAM_PRECONDITION(b.x != 0 && b.y != 0 && b.z != 0, "Vector division by zero");

  result.x = (uint8)((uint32)a.x / (uint32)b.x);
  result.y = (uint8)((uint32)a.y / (uint32)b.y);
  result.z = (uint8)((uint32)a.z / (uint32)b.z);

  return result;
}

/*
Summary: add a scalar componentwise with a vector.
*/
static NEXUS_MAYBE_UNUSED BVector3u8 blaze_vector3u8_add_scalar(BVector3u8 vector, uint8 scalar) {
  BVector3u8 result;

  result.x = (uint8)((uint32)vector.x + (uint32)scalar);
  result.y = (uint8)((uint32)vector.y + (uint32)scalar);
  result.z = (uint8)((uint32)vector.z + (uint32)scalar);

  return result;
}

/*
Summary: subtract a scalar from every vector component.
*/
static NEXUS_MAYBE_UNUSED BVector3u8 blaze_vector3u8_subtract_scalar(BVector3u8 vector, uint8 scalar) {
  BVector3u8 result;

  result.x = (uint8)((uint32)vector.x - (uint32)scalar);
  result.y = (uint8)((uint32)vector.y - (uint32)scalar);
  result.z = (uint8)((uint32)vector.z - (uint32)scalar);

  return result;
}

/*
Summary: multiply a scalar componentwise with a vector.
*/
static NEXUS_MAYBE_UNUSED BVector3u8 blaze_vector3u8_multiply_scalar(BVector3u8 vector, uint8 scalar) {
  BVector3u8 result;

  result.x = (uint8)((uint32)vector.x * (uint32)scalar);
  result.y = (uint8)((uint32)vector.y * (uint32)scalar);
  result.z = (uint8)((uint32)vector.z * (uint32)scalar);

  return result;
}

/*
Summary: divide every vector component by a scalar.
Errors: a zero scalar is a programmer error (asserts in developer mode).
*/
static NEXUS_MAYBE_UNUSED BVector3u8 blaze_vector3u8_divide_scalar(BVector3u8 vector, uint8 scalar) {
  BVector3u8 result;

  NEXUS_PROGRAM_PRECONDITION(scalar != 0, "Vector division by zero");

  result.x = (uint8)((uint32)vector.x / (uint32)scalar);
  result.y = (uint8)((uint32)vector.y / (uint32)scalar);
  result.z = (uint8)((uint32)vector.z / (uint32)scalar);

  return result;
}

/*
Summary: compute the scalar dot product of two BVector3u8 values.
*/
static NEXUS_MAYBE_UNUSED uint8 blaze_vector3u8_dot(BVector3u8 a, BVector3u8 b) {
  return (uint8)((((uint32)a.x * (uint32)b.x) + ((uint32)a.y * (uint32)b.y)) + ((uint32)a.z * (uint32)b.z));
}

/*
Summary: compute the Euclidean length of a BVector3u8.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_vector3u8_magnitude(BVector3u8 vector) {
  return blaze_numerics_hypotf64(blaze_numerics_hypotf64((real64)vector.x, (real64)vector.y), (real64)vector.z);
}

/*
Summary: construct a BVector3u16 from its components.
*/
static NEXUS_MAYBE_UNUSED BVector3u16 blaze_vector3u16_make(uint16 x_value, uint16 y_value, uint16 z_value) {
  BVector3u16 result;

  result.x = x_value;
  result.y = y_value;
  result.z = z_value;

  return result;
}

/*
Summary: add two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector3u16 blaze_vector3u16_add(BVector3u16 a, BVector3u16 b) {
  BVector3u16 result;

  result.x = (uint16)((uint32)a.x + (uint32)b.x);
  result.y = (uint16)((uint32)a.y + (uint32)b.y);
  result.z = (uint16)((uint32)a.z + (uint32)b.z);

  return result;
}

/*
Summary: subtract two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector3u16 blaze_vector3u16_subtract(BVector3u16 a, BVector3u16 b) {
  BVector3u16 result;

  result.x = (uint16)((uint32)a.x - (uint32)b.x);
  result.y = (uint16)((uint32)a.y - (uint32)b.y);
  result.z = (uint16)((uint32)a.z - (uint32)b.z);

  return result;
}

/*
Summary: multiply two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector3u16 blaze_vector3u16_multiply(BVector3u16 a, BVector3u16 b) {
  BVector3u16 result;

  result.x = (uint16)((uint32)a.x * (uint32)b.x);
  result.y = (uint16)((uint32)a.y * (uint32)b.y);
  result.z = (uint16)((uint32)a.z * (uint32)b.z);

  return result;
}

/*
Summary: divide two vectors componentwise.
Errors: zero divisor components are programmer errors (asserts in developer mode).
*/
static NEXUS_MAYBE_UNUSED BVector3u16 blaze_vector3u16_divide(BVector3u16 a, BVector3u16 b) {
  BVector3u16 result;

  NEXUS_PROGRAM_PRECONDITION(b.x != 0 && b.y != 0 && b.z != 0, "Vector division by zero");

  result.x = (uint16)((uint32)a.x / (uint32)b.x);
  result.y = (uint16)((uint32)a.y / (uint32)b.y);
  result.z = (uint16)((uint32)a.z / (uint32)b.z);

  return result;
}

/*
Summary: add a scalar componentwise with a vector.
*/
static NEXUS_MAYBE_UNUSED BVector3u16 blaze_vector3u16_add_scalar(BVector3u16 vector, uint16 scalar) {
  BVector3u16 result;

  result.x = (uint16)((uint32)vector.x + (uint32)scalar);
  result.y = (uint16)((uint32)vector.y + (uint32)scalar);
  result.z = (uint16)((uint32)vector.z + (uint32)scalar);

  return result;
}

/*
Summary: subtract a scalar from every vector component.
*/
static NEXUS_MAYBE_UNUSED BVector3u16 blaze_vector3u16_subtract_scalar(BVector3u16 vector, uint16 scalar) {
  BVector3u16 result;

  result.x = (uint16)((uint32)vector.x - (uint32)scalar);
  result.y = (uint16)((uint32)vector.y - (uint32)scalar);
  result.z = (uint16)((uint32)vector.z - (uint32)scalar);

  return result;
}

/*
Summary: multiply a scalar componentwise with a vector.
*/
static NEXUS_MAYBE_UNUSED BVector3u16 blaze_vector3u16_multiply_scalar(BVector3u16 vector, uint16 scalar) {
  BVector3u16 result;

  result.x = (uint16)((uint32)vector.x * (uint32)scalar);
  result.y = (uint16)((uint32)vector.y * (uint32)scalar);
  result.z = (uint16)((uint32)vector.z * (uint32)scalar);

  return result;
}

/*
Summary: divide every vector component by a scalar.
Errors: a zero scalar is a programmer error (asserts in developer mode).
*/
static NEXUS_MAYBE_UNUSED BVector3u16 blaze_vector3u16_divide_scalar(BVector3u16 vector, uint16 scalar) {
  BVector3u16 result;

  NEXUS_PROGRAM_PRECONDITION(scalar != 0, "Vector division by zero");

  result.x = (uint16)((uint32)vector.x / (uint32)scalar);
  result.y = (uint16)((uint32)vector.y / (uint32)scalar);
  result.z = (uint16)((uint32)vector.z / (uint32)scalar);

  return result;
}

/*
Summary: compute the scalar dot product of two BVector3u16 values.
*/
static NEXUS_MAYBE_UNUSED uint16 blaze_vector3u16_dot(BVector3u16 a, BVector3u16 b) {
  return (uint16)((((uint32)a.x * (uint32)b.x) + ((uint32)a.y * (uint32)b.y)) + ((uint32)a.z * (uint32)b.z));
}

/*
Summary: compute the Euclidean length of a BVector3u16.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_vector3u16_magnitude(BVector3u16 vector) {
  return blaze_numerics_hypotf64(blaze_numerics_hypotf64((real64)vector.x, (real64)vector.y), (real64)vector.z);
}

/*
Summary: construct a BVector3u32 from its components.
*/
static NEXUS_MAYBE_UNUSED BVector3u32 blaze_vector3u32_make(uint32 x_value, uint32 y_value, uint32 z_value) {
  BVector3u32 result;

  result.x = x_value;
  result.y = y_value;
  result.z = z_value;

  return result;
}

/*
Summary: add two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector3u32 blaze_vector3u32_add(BVector3u32 a, BVector3u32 b) {
  BVector3u32 result;

  result.x = a.x + b.x;
  result.y = a.y + b.y;
  result.z = a.z + b.z;

  return result;
}

/*
Summary: subtract two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector3u32 blaze_vector3u32_subtract(BVector3u32 a, BVector3u32 b) {
  BVector3u32 result;

  result.x = a.x - b.x;
  result.y = a.y - b.y;
  result.z = a.z - b.z;

  return result;
}

/*
Summary: multiply two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector3u32 blaze_vector3u32_multiply(BVector3u32 a, BVector3u32 b) {
  BVector3u32 result;

  result.x = a.x * b.x;
  result.y = a.y * b.y;
  result.z = a.z * b.z;

  return result;
}

/*
Summary: divide two vectors componentwise.
Errors: zero divisor components are programmer errors (asserts in developer mode).
*/
static NEXUS_MAYBE_UNUSED BVector3u32 blaze_vector3u32_divide(BVector3u32 a, BVector3u32 b) {
  BVector3u32 result;

  NEXUS_PROGRAM_PRECONDITION(b.x != 0 && b.y != 0 && b.z != 0, "Vector division by zero");

  result.x = a.x / b.x;
  result.y = a.y / b.y;
  result.z = a.z / b.z;

  return result;
}

/*
Summary: add a scalar componentwise with a vector.
*/
static NEXUS_MAYBE_UNUSED BVector3u32 blaze_vector3u32_add_scalar(BVector3u32 vector, uint32 scalar) {
  BVector3u32 result;

  result.x = vector.x + scalar;
  result.y = vector.y + scalar;
  result.z = vector.z + scalar;

  return result;
}

/*
Summary: subtract a scalar from every vector component.
*/
static NEXUS_MAYBE_UNUSED BVector3u32 blaze_vector3u32_subtract_scalar(BVector3u32 vector, uint32 scalar) {
  BVector3u32 result;

  result.x = vector.x - scalar;
  result.y = vector.y - scalar;
  result.z = vector.z - scalar;

  return result;
}

/*
Summary: multiply a scalar componentwise with a vector.
*/
static NEXUS_MAYBE_UNUSED BVector3u32 blaze_vector3u32_multiply_scalar(BVector3u32 vector, uint32 scalar) {
  BVector3u32 result;

  result.x = vector.x * scalar;
  result.y = vector.y * scalar;
  result.z = vector.z * scalar;

  return result;
}

/*
Summary: divide every vector component by a scalar.
Errors: a zero scalar is a programmer error (asserts in developer mode).
*/
static NEXUS_MAYBE_UNUSED BVector3u32 blaze_vector3u32_divide_scalar(BVector3u32 vector, uint32 scalar) {
  BVector3u32 result;

  NEXUS_PROGRAM_PRECONDITION(scalar != 0, "Vector division by zero");

  result.x = vector.x / scalar;
  result.y = vector.y / scalar;
  result.z = vector.z / scalar;

  return result;
}

/*
Summary: compute the scalar dot product of two BVector3u32 values.
*/
static NEXUS_MAYBE_UNUSED uint32 blaze_vector3u32_dot(BVector3u32 a, BVector3u32 b) {
  return ((a.x * b.x) + (a.y * b.y)) + (a.z * b.z);
}

/*
Summary: compute the Euclidean length of a BVector3u32.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_vector3u32_magnitude(BVector3u32 vector) {
  return blaze_numerics_hypotf64(blaze_numerics_hypotf64((real64)vector.x, (real64)vector.y), (real64)vector.z);
}

/*
Summary: construct a BVector3u64 from its components.
*/
static NEXUS_MAYBE_UNUSED BVector3u64 blaze_vector3u64_make(uint64 x_value, uint64 y_value, uint64 z_value) {
  BVector3u64 result;

  result.x = x_value;
  result.y = y_value;
  result.z = z_value;

  return result;
}

/*
Summary: add two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector3u64 blaze_vector3u64_add(BVector3u64 a, BVector3u64 b) {
  BVector3u64 result;

  result.x = a.x + b.x;
  result.y = a.y + b.y;
  result.z = a.z + b.z;

  return result;
}

/*
Summary: subtract two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector3u64 blaze_vector3u64_subtract(BVector3u64 a, BVector3u64 b) {
  BVector3u64 result;

  result.x = a.x - b.x;
  result.y = a.y - b.y;
  result.z = a.z - b.z;

  return result;
}

/*
Summary: multiply two vectors componentwise.
*/
static NEXUS_MAYBE_UNUSED BVector3u64 blaze_vector3u64_multiply(BVector3u64 a, BVector3u64 b) {
  BVector3u64 result;

  result.x = a.x * b.x;
  result.y = a.y * b.y;
  result.z = a.z * b.z;

  return result;
}

/*
Summary: divide two vectors componentwise.
Errors: zero divisor components are programmer errors (asserts in developer mode).
*/
static NEXUS_MAYBE_UNUSED BVector3u64 blaze_vector3u64_divide(BVector3u64 a, BVector3u64 b) {
  BVector3u64 result;

  NEXUS_PROGRAM_PRECONDITION(b.x != 0 && b.y != 0 && b.z != 0, "Vector division by zero");

  result.x = a.x / b.x;
  result.y = a.y / b.y;
  result.z = a.z / b.z;

  return result;
}

/*
Summary: add a scalar componentwise with a vector.
*/
static NEXUS_MAYBE_UNUSED BVector3u64 blaze_vector3u64_add_scalar(BVector3u64 vector, uint64 scalar) {
  BVector3u64 result;

  result.x = vector.x + scalar;
  result.y = vector.y + scalar;
  result.z = vector.z + scalar;

  return result;
}

/*
Summary: subtract a scalar from every vector component.
*/
static NEXUS_MAYBE_UNUSED BVector3u64 blaze_vector3u64_subtract_scalar(BVector3u64 vector, uint64 scalar) {
  BVector3u64 result;

  result.x = vector.x - scalar;
  result.y = vector.y - scalar;
  result.z = vector.z - scalar;

  return result;
}

/*
Summary: multiply a scalar componentwise with a vector.
*/
static NEXUS_MAYBE_UNUSED BVector3u64 blaze_vector3u64_multiply_scalar(BVector3u64 vector, uint64 scalar) {
  BVector3u64 result;

  result.x = vector.x * scalar;
  result.y = vector.y * scalar;
  result.z = vector.z * scalar;

  return result;
}

/*
Summary: divide every vector component by a scalar.
Errors: a zero scalar is a programmer error (asserts in developer mode).
*/
static NEXUS_MAYBE_UNUSED BVector3u64 blaze_vector3u64_divide_scalar(BVector3u64 vector, uint64 scalar) {
  BVector3u64 result;

  NEXUS_PROGRAM_PRECONDITION(scalar != 0, "Vector division by zero");

  result.x = vector.x / scalar;
  result.y = vector.y / scalar;
  result.z = vector.z / scalar;

  return result;
}

/*
Summary: compute the scalar dot product of two BVector3u64 values.
*/
static NEXUS_MAYBE_UNUSED uint64 blaze_vector3u64_dot(BVector3u64 a, BVector3u64 b) {
  return ((a.x * b.x) + (a.y * b.y)) + (a.z * b.z);
}

/*
Summary: compute the Euclidean length of a BVector3u64.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_vector3u64_magnitude(BVector3u64 vector) {
  return blaze_numerics_hypotf64(blaze_numerics_hypotf64((real64)vector.x, (real64)vector.y), (real64)vector.z);
}

/* -------------------------------------------------------------------------- */
/* GEOMETRY                                                                   */
/* -------------------------------------------------------------------------- */

/*
Summary: an axis-aligned rectangle.
Fields:
  top_left  position of the rectangle's top-left corner
  size      nonnegative width (x) and height (y)
*/
#define B_RECT(coordinate_type, extent_type, label)                                                                                                  \
  typedef struct BRect##label {                                                                                                                      \
    coordinate_type top_left;                                                                                                                        \
    extent_type     size;                                                                                                                            \
  } BRect##label;

/* Floating-point rectangles. */
B_RECT(BVector2f, BVector2f, Vector2f)
B_RECT(BVector2f32, BVector2f32, Vector2f32)
B_RECT(BVector2f64, BVector2f64, Vector2f64)

/* Signed-coordinate rectangles. */
B_RECT(BVector2i8, BVector2u8, Vector2i8)
B_RECT(BVector2i16, BVector2u16, Vector2i16)
B_RECT(BVector2i32, BVector2u32, Vector2i32)
B_RECT(BVector2i64, BVector2u64, Vector2i64)

/* Unsigned-coordinate rectangles. */
B_RECT(BVector2u8, BVector2u8, Vector2u8)
B_RECT(BVector2u16, BVector2u16, Vector2u16)
B_RECT(BVector2u32, BVector2u32, Vector2u32)
B_RECT(BVector2u64, BVector2u64, Vector2u64)

#undef B_RECT

/*
2D affine transforms map (x, y) to (xx * x + xy * y + tx, yx * x + yy * y + ty):
(xx, yx) is where the x axis goes, (xy, yy) where the y axis goes and (tx, ty)
where the origin goes. They exist for the signed primitive types; unsigned ones
could express neither mirroring nor the inverse of a translation. Integer
arithmetic wraps, as it does for integer vectors.
*/
/*
Summary: a 2D affine transform with the selected component type.
*/
#define B_AFFINE2(component_type, label)                                                                                                             \
  typedef struct BAffine2##label {                                                                                                                   \
    component_type xx;                                                                                                                               \
    component_type yx;                                                                                                                               \
    component_type xy;                                                                                                                               \
    component_type yy;                                                                                                                               \
    component_type tx;                                                                                                                               \
    component_type ty;                                                                                                                               \
  } BAffine2##label;

/* Floating-point affine transforms. */
B_AFFINE2(f_real, f)
B_AFFINE2(real32, f32)
B_AFFINE2(real64, f64)

/* Signed integer affine transforms. */
B_AFFINE2(int8, i8)
B_AFFINE2(int16, i16)
B_AFFINE2(int32, i32)
B_AFFINE2(int64, i64)

#undef B_AFFINE2

/* Summary: a transform from its axes and origin. */
static NEXUS_MAYBE_UNUSED BAffine2f blaze_affine2f_make(f_real xx, f_real yx, f_real xy, f_real yy, f_real tx, f_real ty) {
  BAffine2f result;

  result.xx = xx;
  result.yx = yx;
  result.xy = xy;
  result.yy = yy;
  result.tx = tx;
  result.ty = ty;

  return result;
}

/* Summary: the transform that changes nothing. */
static NEXUS_MAYBE_UNUSED BAffine2f blaze_affine2f_identity_make(void) {
  return blaze_affine2f_make((f_real)1, (f_real)0, (f_real)0, (f_real)1, (f_real)0, (f_real)0);
}

/* Summary: moves points by (x, y). */
static NEXUS_MAYBE_UNUSED BAffine2f blaze_affine2f_translation_make(f_real x, f_real y) {
  return blaze_affine2f_make((f_real)1, (f_real)0, (f_real)0, (f_real)1, x, y);
}

/* Summary: scales about the origin by x and y. */
static NEXUS_MAYBE_UNUSED BAffine2f blaze_affine2f_scale_make(f_real x, f_real y) {
  return blaze_affine2f_make(x, (f_real)0, (f_real)0, y, (f_real)0, (f_real)0);
}

/* Summary: turns about the origin by radians, from the x axis towards the y axis. */
static NEXUS_MAYBE_UNUSED BAffine2f blaze_affine2f_rotation_make(f_real radians) {
  f_real cosine;
  f_real sine;

  cosine = blaze_numerics_cos(radians);
  sine   = blaze_numerics_sin(radians);

  return blaze_affine2f_make(cosine, sine, -sine, cosine, (f_real)0, (f_real)0);
}

/* Summary: the transform applying inner first and then outer. */
static NEXUS_MAYBE_UNUSED BAffine2f blaze_affine2f_multiply(BAffine2f outer, BAffine2f inner) {
  return blaze_affine2f_make((outer.xx * inner.xx) + (outer.xy * inner.yx), (outer.yx * inner.xx) + (outer.yy * inner.yx),
                             (outer.xx * inner.xy) + (outer.xy * inner.yy), (outer.yx * inner.xy) + (outer.yy * inner.yy),
                             (outer.xx * inner.tx) + (outer.xy * inner.ty) + outer.tx, (outer.yx * inner.tx) + (outer.yy * inner.ty) + outer.ty);
}

/* Summary: where a transform takes a point. */
static NEXUS_MAYBE_UNUSED BVector2f blaze_affine2f_point_apply(BAffine2f transform, BVector2f point) {
  BVector2f result;

  result.x = (transform.xx * point.x) + (transform.xy * point.y) + transform.tx;
  result.y = (transform.yx * point.x) + (transform.yy * point.y) + transform.ty;

  return result;
}

/* Summary: where a transform takes a direction, which translation does not move. */
static NEXUS_MAYBE_UNUSED BVector2f blaze_affine2f_vector_apply(BAffine2f transform, BVector2f vector) {
  BVector2f result;

  result.x = (transform.xx * vector.x) + (transform.xy * vector.y);
  result.y = (transform.yx * vector.x) + (transform.yy * vector.y);

  return result;
}

/* Summary: the signed factor by which a transform scales areas; negative when it mirrors. */
static NEXUS_MAYBE_UNUSED f_real blaze_affine2f_determinant_get(BAffine2f transform) {
  return (transform.xx * transform.yy) - (transform.xy * transform.yx);
}

/*
Summary: the transform undoing another.
Params: out  out; written only on success
Returns: FALSE when the transform flattens the plane or its determinant or its
  reciprocal is not finite.
Errors: a NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED boolean blaze_affine2f_invert(BAffine2f transform, BAffine2f *out) {
  f_real determinant;
  f_real inverse;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "affine inversion needs an output");

  determinant = blaze_affine2f_determinant_get(transform);

  /* A zero or undefined determinant fails both comparisons. */
  if (!(determinant > (f_real)0 || determinant < (f_real)0)) {
    return FALSE;
  }

  inverse = (f_real)1 / determinant;

  if (!(inverse > -F_REAL_MAX && inverse < F_REAL_MAX) || !(inverse > (f_real)0 || inverse < (f_real)0)) {
    return FALSE;
  }

  *out = blaze_affine2f_make(transform.yy * inverse, -transform.yx * inverse, -transform.xy * inverse, transform.xx * inverse,
                             ((transform.xy * transform.ty) - (transform.yy * transform.tx)) * inverse,
                             ((transform.yx * transform.tx) - (transform.xx * transform.ty)) * inverse);

  return TRUE;
}

/* Summary: a transform from its axes and origin. */
static NEXUS_MAYBE_UNUSED BAffine2f32 blaze_affine2f32_make(real32 xx, real32 yx, real32 xy, real32 yy, real32 tx, real32 ty) {
  BAffine2f32 result;

  result.xx = xx;
  result.yx = yx;
  result.xy = xy;
  result.yy = yy;
  result.tx = tx;
  result.ty = ty;

  return result;
}

/* Summary: the transform that changes nothing. */
static NEXUS_MAYBE_UNUSED BAffine2f32 blaze_affine2f32_identity_make(void) {
  return blaze_affine2f32_make(1.0F, 0.0F, 0.0F, 1.0F, 0.0F, 0.0F);
}

/* Summary: moves points by (x, y). */
static NEXUS_MAYBE_UNUSED BAffine2f32 blaze_affine2f32_translation_make(real32 x, real32 y) {
  return blaze_affine2f32_make(1.0F, 0.0F, 0.0F, 1.0F, x, y);
}

/* Summary: scales about the origin by x and y. */
static NEXUS_MAYBE_UNUSED BAffine2f32 blaze_affine2f32_scale_make(real32 x, real32 y) {
  return blaze_affine2f32_make(x, 0.0F, 0.0F, y, 0.0F, 0.0F);
}

/* Summary: turns about the origin by radians, from the x axis towards the y axis. */
static NEXUS_MAYBE_UNUSED BAffine2f32 blaze_affine2f32_rotation_make(real32 radians) {
  real32 cosine;
  real32 sine;

  cosine = blaze_numerics_cosf32(radians);
  sine   = blaze_numerics_sinf32(radians);

  return blaze_affine2f32_make(cosine, sine, -sine, cosine, 0.0F, 0.0F);
}

/* Summary: the transform applying inner first and then outer. */
static NEXUS_MAYBE_UNUSED BAffine2f32 blaze_affine2f32_multiply(BAffine2f32 outer, BAffine2f32 inner) {
  return blaze_affine2f32_make((outer.xx * inner.xx) + (outer.xy * inner.yx), (outer.yx * inner.xx) + (outer.yy * inner.yx),
                               (outer.xx * inner.xy) + (outer.xy * inner.yy), (outer.yx * inner.xy) + (outer.yy * inner.yy),
                               (outer.xx * inner.tx) + (outer.xy * inner.ty) + outer.tx, (outer.yx * inner.tx) + (outer.yy * inner.ty) + outer.ty);
}

/* Summary: where a transform takes a point. */
static NEXUS_MAYBE_UNUSED BVector2f32 blaze_affine2f32_point_apply(BAffine2f32 transform, BVector2f32 point) {
  BVector2f32 result;

  result.x = (transform.xx * point.x) + (transform.xy * point.y) + transform.tx;
  result.y = (transform.yx * point.x) + (transform.yy * point.y) + transform.ty;

  return result;
}

/* Summary: where a transform takes a direction, which translation does not move. */
static NEXUS_MAYBE_UNUSED BVector2f32 blaze_affine2f32_vector_apply(BAffine2f32 transform, BVector2f32 vector) {
  BVector2f32 result;

  result.x = (transform.xx * vector.x) + (transform.xy * vector.y);
  result.y = (transform.yx * vector.x) + (transform.yy * vector.y);

  return result;
}

/* Summary: the signed factor by which a transform scales areas; negative when it mirrors. */
static NEXUS_MAYBE_UNUSED real32 blaze_affine2f32_determinant_get(BAffine2f32 transform) {
  return (transform.xx * transform.yy) - (transform.xy * transform.yx);
}

/*
Summary: the transform undoing another.
Params: out  out; written only on success
Returns: FALSE when the transform flattens the plane or its determinant or its
  reciprocal is not finite.
Errors: a NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED boolean blaze_affine2f32_invert(BAffine2f32 transform, BAffine2f32 *out) {
  real32 determinant;
  real32 inverse;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "affine inversion needs an output");

  determinant = blaze_affine2f32_determinant_get(transform);

  /* A zero or undefined determinant fails both comparisons. */
  if (!(determinant > 0.0F || determinant < 0.0F)) {
    return FALSE;
  }

  inverse = 1.0F / determinant;

  if (!(inverse > -REAL32_MAX_VAL && inverse < REAL32_MAX_VAL) || !(inverse > 0.0F || inverse < 0.0F)) {
    return FALSE;
  }

  *out = blaze_affine2f32_make(transform.yy * inverse, -transform.yx * inverse, -transform.xy * inverse, transform.xx * inverse,
                               ((transform.xy * transform.ty) - (transform.yy * transform.tx)) * inverse,
                               ((transform.yx * transform.tx) - (transform.xx * transform.ty)) * inverse);

  return TRUE;
}

/* Summary: a transform from its axes and origin. */
static NEXUS_MAYBE_UNUSED BAffine2f64 blaze_affine2f64_make(real64 xx, real64 yx, real64 xy, real64 yy, real64 tx, real64 ty) {
  BAffine2f64 result;

  result.xx = xx;
  result.yx = yx;
  result.xy = xy;
  result.yy = yy;
  result.tx = tx;
  result.ty = ty;

  return result;
}

/* Summary: the transform that changes nothing. */
static NEXUS_MAYBE_UNUSED BAffine2f64 blaze_affine2f64_identity_make(void) {
  return blaze_affine2f64_make(1.0, 0.0, 0.0, 1.0, 0.0, 0.0);
}

/* Summary: moves points by (x, y). */
static NEXUS_MAYBE_UNUSED BAffine2f64 blaze_affine2f64_translation_make(real64 x, real64 y) {
  return blaze_affine2f64_make(1.0, 0.0, 0.0, 1.0, x, y);
}

/* Summary: scales about the origin by x and y. */
static NEXUS_MAYBE_UNUSED BAffine2f64 blaze_affine2f64_scale_make(real64 x, real64 y) {
  return blaze_affine2f64_make(x, 0.0, 0.0, y, 0.0, 0.0);
}

/* Summary: turns about the origin by radians, from the x axis towards the y axis. */
static NEXUS_MAYBE_UNUSED BAffine2f64 blaze_affine2f64_rotation_make(real64 radians) {
  real64 cosine;
  real64 sine;

  cosine = blaze_numerics_cosf64(radians);
  sine   = blaze_numerics_sinf64(radians);

  return blaze_affine2f64_make(cosine, sine, -sine, cosine, 0.0, 0.0);
}

/* Summary: the transform applying inner first and then outer. */
static NEXUS_MAYBE_UNUSED BAffine2f64 blaze_affine2f64_multiply(BAffine2f64 outer, BAffine2f64 inner) {
  return blaze_affine2f64_make((outer.xx * inner.xx) + (outer.xy * inner.yx), (outer.yx * inner.xx) + (outer.yy * inner.yx),
                               (outer.xx * inner.xy) + (outer.xy * inner.yy), (outer.yx * inner.xy) + (outer.yy * inner.yy),
                               (outer.xx * inner.tx) + (outer.xy * inner.ty) + outer.tx, (outer.yx * inner.tx) + (outer.yy * inner.ty) + outer.ty);
}

/* Summary: where a transform takes a point. */
static NEXUS_MAYBE_UNUSED BVector2f64 blaze_affine2f64_point_apply(BAffine2f64 transform, BVector2f64 point) {
  BVector2f64 result;

  result.x = (transform.xx * point.x) + (transform.xy * point.y) + transform.tx;
  result.y = (transform.yx * point.x) + (transform.yy * point.y) + transform.ty;

  return result;
}

/* Summary: where a transform takes a direction, which translation does not move. */
static NEXUS_MAYBE_UNUSED BVector2f64 blaze_affine2f64_vector_apply(BAffine2f64 transform, BVector2f64 vector) {
  BVector2f64 result;

  result.x = (transform.xx * vector.x) + (transform.xy * vector.y);
  result.y = (transform.yx * vector.x) + (transform.yy * vector.y);

  return result;
}

/* Summary: the signed factor by which a transform scales areas; negative when it mirrors. */
static NEXUS_MAYBE_UNUSED real64 blaze_affine2f64_determinant_get(BAffine2f64 transform) {
  return (transform.xx * transform.yy) - (transform.xy * transform.yx);
}

/*
Summary: the transform undoing another.
Params: out  out; written only on success
Returns: FALSE when the transform flattens the plane or its determinant or its
  reciprocal is not finite.
Errors: a NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED boolean blaze_affine2f64_invert(BAffine2f64 transform, BAffine2f64 *out) {
  real64 determinant;
  real64 inverse;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "affine inversion needs an output");

  determinant = blaze_affine2f64_determinant_get(transform);

  /* A zero or undefined determinant fails both comparisons. */
  if (!(determinant > 0.0 || determinant < 0.0)) {
    return FALSE;
  }

  inverse = 1.0 / determinant;

  if (!(inverse > -REAL64_MAX_VAL && inverse < REAL64_MAX_VAL) || !(inverse > 0.0 || inverse < 0.0)) {
    return FALSE;
  }

  *out = blaze_affine2f64_make(transform.yy * inverse, -transform.yx * inverse, -transform.xy * inverse, transform.xx * inverse,
                               ((transform.xy * transform.ty) - (transform.yy * transform.tx)) * inverse,
                               ((transform.yx * transform.tx) - (transform.xx * transform.ty)) * inverse);

  return TRUE;
}

/* Summary: a transform from its axes and origin. */
static NEXUS_MAYBE_UNUSED BAffine2i8 blaze_affine2i8_make(int8 xx, int8 yx, int8 xy, int8 yy, int8 tx, int8 ty) {
  BAffine2i8 result;

  result.xx = xx;
  result.yx = yx;
  result.xy = xy;
  result.yy = yy;
  result.tx = tx;
  result.ty = ty;

  return result;
}

/* Summary: the transform that changes nothing. */
static NEXUS_MAYBE_UNUSED BAffine2i8 blaze_affine2i8_identity_make(void) {
  return blaze_affine2i8_make(1, 0, 0, 1, 0, 0);
}

/* Summary: moves points by (x, y). */
static NEXUS_MAYBE_UNUSED BAffine2i8 blaze_affine2i8_translation_make(int8 x, int8 y) {
  return blaze_affine2i8_make(1, 0, 0, 1, x, y);
}

/* Summary: scales about the origin by x and y. */
static NEXUS_MAYBE_UNUSED BAffine2i8 blaze_affine2i8_scale_make(int8 x, int8 y) {
  return blaze_affine2i8_make(x, 0, 0, y, 0, 0);
}

/* Summary: the transform applying inner first and then outer. */
static NEXUS_MAYBE_UNUSED BAffine2i8 blaze_affine2i8_multiply(BAffine2i8 outer, BAffine2i8 inner) {
  return blaze_affine2i8_make((int8)(((int32)outer.xx * (int32)inner.xx) + ((int32)outer.xy * (int32)inner.yx)),
                              (int8)(((int32)outer.yx * (int32)inner.xx) + ((int32)outer.yy * (int32)inner.yx)),
                              (int8)(((int32)outer.xx * (int32)inner.xy) + ((int32)outer.xy * (int32)inner.yy)),
                              (int8)(((int32)outer.yx * (int32)inner.xy) + ((int32)outer.yy * (int32)inner.yy)),
                              (int8)(((int32)outer.xx * (int32)inner.tx) + ((int32)outer.xy * (int32)inner.ty) + (int32)outer.tx),
                              (int8)(((int32)outer.yx * (int32)inner.tx) + ((int32)outer.yy * (int32)inner.ty) + (int32)outer.ty));
}

/* Summary: where a transform takes a point. */
static NEXUS_MAYBE_UNUSED BVector2i8 blaze_affine2i8_point_apply(BAffine2i8 transform, BVector2i8 point) {
  BVector2i8 result;

  result.x = (int8)(((int32)transform.xx * (int32)point.x) + ((int32)transform.xy * (int32)point.y) + (int32)transform.tx);
  result.y = (int8)(((int32)transform.yx * (int32)point.x) + ((int32)transform.yy * (int32)point.y) + (int32)transform.ty);

  return result;
}

/* Summary: where a transform takes a direction, which translation does not move. */
static NEXUS_MAYBE_UNUSED BVector2i8 blaze_affine2i8_vector_apply(BAffine2i8 transform, BVector2i8 vector) {
  BVector2i8 result;

  result.x = (int8)(((int32)transform.xx * (int32)vector.x) + ((int32)transform.xy * (int32)vector.y));
  result.y = (int8)(((int32)transform.yx * (int32)vector.x) + ((int32)transform.yy * (int32)vector.y));

  return result;
}

/* Summary: the signed factor by which a transform scales areas; negative when it mirrors. */
static NEXUS_MAYBE_UNUSED int8 blaze_affine2i8_determinant_get(BAffine2i8 transform) {
  return (int8)(((int32)transform.xx * (int32)transform.yy) - ((int32)transform.xy * (int32)transform.yx));
}

/*
Summary: the transform undoing another, in integers.
Params: out  out; written only on success
Returns: FALSE unless the determinant is exactly 1 or -1, the only transforms
  integers can undo.
Errors: a NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED boolean blaze_affine2i8_invert(BAffine2i8 transform, BAffine2i8 *out) {
  int64 determinant;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "affine inversion needs an output");

  /* Exact: products of components this narrow fit in 64 bits. */
  determinant = ((int64)transform.xx * (int64)transform.yy) - ((int64)transform.xy * (int64)transform.yx);

  if (determinant != 1 && determinant != -1) {
    return FALSE;
  }

  *out = blaze_affine2i8_make((int8)((int64)transform.yy * determinant), (int8)(-(int64)transform.yx * determinant),
                              (int8)(-(int64)transform.xy * determinant), (int8)((int64)transform.xx * determinant),
                              (int8)((((int64)transform.xy * (int64)transform.ty) - ((int64)transform.yy * (int64)transform.tx)) * determinant),
                              (int8)((((int64)transform.yx * (int64)transform.tx) - ((int64)transform.xx * (int64)transform.ty)) * determinant));

  return TRUE;
}

/* Summary: a transform from its axes and origin. */
static NEXUS_MAYBE_UNUSED BAffine2i16 blaze_affine2i16_make(int16 xx, int16 yx, int16 xy, int16 yy, int16 tx, int16 ty) {
  BAffine2i16 result;

  result.xx = xx;
  result.yx = yx;
  result.xy = xy;
  result.yy = yy;
  result.tx = tx;
  result.ty = ty;

  return result;
}

/* Summary: the transform that changes nothing. */
static NEXUS_MAYBE_UNUSED BAffine2i16 blaze_affine2i16_identity_make(void) {
  return blaze_affine2i16_make(1, 0, 0, 1, 0, 0);
}

/* Summary: moves points by (x, y). */
static NEXUS_MAYBE_UNUSED BAffine2i16 blaze_affine2i16_translation_make(int16 x, int16 y) {
  return blaze_affine2i16_make(1, 0, 0, 1, x, y);
}

/* Summary: scales about the origin by x and y. */
static NEXUS_MAYBE_UNUSED BAffine2i16 blaze_affine2i16_scale_make(int16 x, int16 y) {
  return blaze_affine2i16_make(x, 0, 0, y, 0, 0);
}

/* Summary: the transform applying inner first and then outer. */
static NEXUS_MAYBE_UNUSED BAffine2i16 blaze_affine2i16_multiply(BAffine2i16 outer, BAffine2i16 inner) {
  return blaze_affine2i16_make((int16)(((int32)outer.xx * (int32)inner.xx) + ((int32)outer.xy * (int32)inner.yx)),
                               (int16)(((int32)outer.yx * (int32)inner.xx) + ((int32)outer.yy * (int32)inner.yx)),
                               (int16)(((int32)outer.xx * (int32)inner.xy) + ((int32)outer.xy * (int32)inner.yy)),
                               (int16)(((int32)outer.yx * (int32)inner.xy) + ((int32)outer.yy * (int32)inner.yy)),
                               (int16)(((int32)outer.xx * (int32)inner.tx) + ((int32)outer.xy * (int32)inner.ty) + (int32)outer.tx),
                               (int16)(((int32)outer.yx * (int32)inner.tx) + ((int32)outer.yy * (int32)inner.ty) + (int32)outer.ty));
}

/* Summary: where a transform takes a point. */
static NEXUS_MAYBE_UNUSED BVector2i16 blaze_affine2i16_point_apply(BAffine2i16 transform, BVector2i16 point) {
  BVector2i16 result;

  result.x = (int16)(((int32)transform.xx * (int32)point.x) + ((int32)transform.xy * (int32)point.y) + (int32)transform.tx);
  result.y = (int16)(((int32)transform.yx * (int32)point.x) + ((int32)transform.yy * (int32)point.y) + (int32)transform.ty);

  return result;
}

/* Summary: where a transform takes a direction, which translation does not move. */
static NEXUS_MAYBE_UNUSED BVector2i16 blaze_affine2i16_vector_apply(BAffine2i16 transform, BVector2i16 vector) {
  BVector2i16 result;

  result.x = (int16)(((int32)transform.xx * (int32)vector.x) + ((int32)transform.xy * (int32)vector.y));
  result.y = (int16)(((int32)transform.yx * (int32)vector.x) + ((int32)transform.yy * (int32)vector.y));

  return result;
}

/* Summary: the signed factor by which a transform scales areas; negative when it mirrors. */
static NEXUS_MAYBE_UNUSED int16 blaze_affine2i16_determinant_get(BAffine2i16 transform) {
  return (int16)(((int32)transform.xx * (int32)transform.yy) - ((int32)transform.xy * (int32)transform.yx));
}

/*
Summary: the transform undoing another, in integers.
Params: out  out; written only on success
Returns: FALSE unless the determinant is exactly 1 or -1, the only transforms
  integers can undo.
Errors: a NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED boolean blaze_affine2i16_invert(BAffine2i16 transform, BAffine2i16 *out) {
  int64 determinant;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "affine inversion needs an output");

  /* Exact: products of components this narrow fit in 64 bits. */
  determinant = ((int64)transform.xx * (int64)transform.yy) - ((int64)transform.xy * (int64)transform.yx);

  if (determinant != 1 && determinant != -1) {
    return FALSE;
  }

  *out = blaze_affine2i16_make((int16)((int64)transform.yy * determinant), (int16)(-(int64)transform.yx * determinant),
                               (int16)(-(int64)transform.xy * determinant), (int16)((int64)transform.xx * determinant),
                               (int16)((((int64)transform.xy * (int64)transform.ty) - ((int64)transform.yy * (int64)transform.tx)) * determinant),
                               (int16)((((int64)transform.yx * (int64)transform.tx) - ((int64)transform.xx * (int64)transform.ty)) * determinant));

  return TRUE;
}

/* Summary: a transform from its axes and origin. */
static NEXUS_MAYBE_UNUSED BAffine2i32 blaze_affine2i32_make(int32 xx, int32 yx, int32 xy, int32 yy, int32 tx, int32 ty) {
  BAffine2i32 result;

  result.xx = xx;
  result.yx = yx;
  result.xy = xy;
  result.yy = yy;
  result.tx = tx;
  result.ty = ty;

  return result;
}

/* Summary: the transform that changes nothing. */
static NEXUS_MAYBE_UNUSED BAffine2i32 blaze_affine2i32_identity_make(void) {
  return blaze_affine2i32_make(1, 0, 0, 1, 0, 0);
}

/* Summary: moves points by (x, y). */
static NEXUS_MAYBE_UNUSED BAffine2i32 blaze_affine2i32_translation_make(int32 x, int32 y) {
  return blaze_affine2i32_make(1, 0, 0, 1, x, y);
}

/* Summary: scales about the origin by x and y. */
static NEXUS_MAYBE_UNUSED BAffine2i32 blaze_affine2i32_scale_make(int32 x, int32 y) {
  return blaze_affine2i32_make(x, 0, 0, y, 0, 0);
}

/* Summary: the transform applying inner first and then outer. */
static NEXUS_MAYBE_UNUSED BAffine2i32 blaze_affine2i32_multiply(BAffine2i32 outer, BAffine2i32 inner) {
  return blaze_affine2i32_make((outer.xx * inner.xx) + (outer.xy * inner.yx), (outer.yx * inner.xx) + (outer.yy * inner.yx),
                               (outer.xx * inner.xy) + (outer.xy * inner.yy), (outer.yx * inner.xy) + (outer.yy * inner.yy),
                               (outer.xx * inner.tx) + (outer.xy * inner.ty) + outer.tx, (outer.yx * inner.tx) + (outer.yy * inner.ty) + outer.ty);
}

/* Summary: where a transform takes a point. */
static NEXUS_MAYBE_UNUSED BVector2i32 blaze_affine2i32_point_apply(BAffine2i32 transform, BVector2i32 point) {
  BVector2i32 result;

  result.x = (transform.xx * point.x) + (transform.xy * point.y) + transform.tx;
  result.y = (transform.yx * point.x) + (transform.yy * point.y) + transform.ty;

  return result;
}

/* Summary: where a transform takes a direction, which translation does not move. */
static NEXUS_MAYBE_UNUSED BVector2i32 blaze_affine2i32_vector_apply(BAffine2i32 transform, BVector2i32 vector) {
  BVector2i32 result;

  result.x = (transform.xx * vector.x) + (transform.xy * vector.y);
  result.y = (transform.yx * vector.x) + (transform.yy * vector.y);

  return result;
}

/* Summary: the signed factor by which a transform scales areas; negative when it mirrors. */
static NEXUS_MAYBE_UNUSED int32 blaze_affine2i32_determinant_get(BAffine2i32 transform) {
  return (transform.xx * transform.yy) - (transform.xy * transform.yx);
}

/*
Summary: the transform undoing another, in integers.
Params: out  out; written only on success
Returns: FALSE unless the determinant is exactly 1 or -1, the only transforms
  integers can undo.
Errors: a NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED boolean blaze_affine2i32_invert(BAffine2i32 transform, BAffine2i32 *out) {
  int64 determinant;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "affine inversion needs an output");

  /* Exact: products of components this narrow fit in 64 bits. */
  determinant = ((int64)transform.xx * (int64)transform.yy) - ((int64)transform.xy * (int64)transform.yx);

  if (determinant != 1 && determinant != -1) {
    return FALSE;
  }

  *out = blaze_affine2i32_make((int32)((int64)transform.yy * determinant), (int32)(-(int64)transform.yx * determinant),
                               (int32)(-(int64)transform.xy * determinant), (int32)((int64)transform.xx * determinant),
                               (int32)((((int64)transform.xy * (int64)transform.ty) - ((int64)transform.yy * (int64)transform.tx)) * determinant),
                               (int32)((((int64)transform.yx * (int64)transform.tx) - ((int64)transform.xx * (int64)transform.ty)) * determinant));

  return TRUE;
}

/* Summary: a transform from its axes and origin. */
static NEXUS_MAYBE_UNUSED BAffine2i64 blaze_affine2i64_make(int64 xx, int64 yx, int64 xy, int64 yy, int64 tx, int64 ty) {
  BAffine2i64 result;

  result.xx = xx;
  result.yx = yx;
  result.xy = xy;
  result.yy = yy;
  result.tx = tx;
  result.ty = ty;

  return result;
}

/* Summary: the transform that changes nothing. */
static NEXUS_MAYBE_UNUSED BAffine2i64 blaze_affine2i64_identity_make(void) {
  return blaze_affine2i64_make(1, 0, 0, 1, 0, 0);
}

/* Summary: moves points by (x, y). */
static NEXUS_MAYBE_UNUSED BAffine2i64 blaze_affine2i64_translation_make(int64 x, int64 y) {
  return blaze_affine2i64_make(1, 0, 0, 1, x, y);
}

/* Summary: scales about the origin by x and y. */
static NEXUS_MAYBE_UNUSED BAffine2i64 blaze_affine2i64_scale_make(int64 x, int64 y) {
  return blaze_affine2i64_make(x, 0, 0, y, 0, 0);
}

/* Summary: the transform applying inner first and then outer. */
static NEXUS_MAYBE_UNUSED BAffine2i64 blaze_affine2i64_multiply(BAffine2i64 outer, BAffine2i64 inner) {
  return blaze_affine2i64_make((outer.xx * inner.xx) + (outer.xy * inner.yx), (outer.yx * inner.xx) + (outer.yy * inner.yx),
                               (outer.xx * inner.xy) + (outer.xy * inner.yy), (outer.yx * inner.xy) + (outer.yy * inner.yy),
                               (outer.xx * inner.tx) + (outer.xy * inner.ty) + outer.tx, (outer.yx * inner.tx) + (outer.yy * inner.ty) + outer.ty);
}

/* Summary: where a transform takes a point. */
static NEXUS_MAYBE_UNUSED BVector2i64 blaze_affine2i64_point_apply(BAffine2i64 transform, BVector2i64 point) {
  BVector2i64 result;

  result.x = (transform.xx * point.x) + (transform.xy * point.y) + transform.tx;
  result.y = (transform.yx * point.x) + (transform.yy * point.y) + transform.ty;

  return result;
}

/* Summary: where a transform takes a direction, which translation does not move. */
static NEXUS_MAYBE_UNUSED BVector2i64 blaze_affine2i64_vector_apply(BAffine2i64 transform, BVector2i64 vector) {
  BVector2i64 result;

  result.x = (transform.xx * vector.x) + (transform.xy * vector.y);
  result.y = (transform.yx * vector.x) + (transform.yy * vector.y);

  return result;
}

/* Summary: the signed factor by which a transform scales areas; negative when it mirrors. */
static NEXUS_MAYBE_UNUSED int64 blaze_affine2i64_determinant_get(BAffine2i64 transform) {
  return (transform.xx * transform.yy) - (transform.xy * transform.yx);
}

/*
Summary: the transform undoing another, in integers.
Params: out  out; written only on success
Returns: FALSE unless the determinant is exactly 1 or -1, the only transforms
  integers can undo.
Errors: a NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED boolean blaze_affine2i64_invert(BAffine2i64 transform, BAffine2i64 *out) {
  int64   determinant;
  uint128 straight;
  uint128 crossed;
  uint128 next;
  boolean straight_negative;
  boolean crossed_negative;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "affine inversion needs an output");

  /* The determinant is checked exactly, from 128-bit magnitudes: a wrapped product could pass for 1. */
  straight          = nexus_uint128_mul(nexus_uint128_make(transform.xx < 0 ? (uint64)0 - (uint64)transform.xx : (uint64)transform.xx, 0U),
                                        nexus_uint128_make(transform.yy < 0 ? (uint64)0 - (uint64)transform.yy : (uint64)transform.yy, 0U));
  crossed           = nexus_uint128_mul(nexus_uint128_make(transform.xy < 0 ? (uint64)0 - (uint64)transform.xy : (uint64)transform.xy, 0U),
                                        nexus_uint128_make(transform.yx < 0 ? (uint64)0 - (uint64)transform.yx : (uint64)transform.yx, 0U));
  straight_negative = (transform.xx < 0) != (transform.yy < 0) ? TRUE : FALSE;
  crossed_negative  = (transform.xy < 0) != (transform.yx < 0) ? TRUE : FALSE;

  if (straight_negative != crossed_negative) {
    /* Opposite signs add their magnitudes. */
    next = nexus_uint128_add(straight, crossed);

    if (next.lo != 1U || next.hi != 0U) {
      return FALSE;
    }

    determinant = straight_negative ? -1 : 1;
  } else {
    next = nexus_uint128_add(crossed, nexus_uint128_make(1U, 0U));

    if (next.lo == straight.lo && next.hi == straight.hi) {
      determinant = straight_negative ? -1 : 1;
    } else {
      next = nexus_uint128_add(straight, nexus_uint128_make(1U, 0U));

      if (next.lo != crossed.lo || next.hi != crossed.hi) {
        return FALSE;
      }

      determinant = straight_negative ? 1 : -1;
    }
  }

  *out = blaze_affine2i64_make(transform.yy * determinant, -transform.yx * determinant, -transform.xy * determinant, transform.xx * determinant,
                               ((transform.xy * transform.ty) - (transform.yy * transform.tx)) * determinant,
                               ((transform.yx * transform.tx) - (transform.xx * transform.ty)) * determinant);

  return TRUE;
}

/* -------------------------------------------------------------------------- */
/* VECTOR OPERATIONS AND FOUR-COMPONENT VECTORS                                */
/* -------------------------------------------------------------------------- */

/*
Summary: fixed vector arithmetic across all component primitives.
Description:
  Integer arithmetic follows the existing vector representability contract.
  Unsigned operations wrap modulo the component width. Integer distances
  convert to real64 before subtraction; 64-bit values may lose low bits.
  Normalization is available for floating components and leaves output
  unchanged for zero or non-finite vectors. Distances and lengths can
  overflow when the mathematical result exceeds the return type.
*/
/*
Summary: BVector4 values with the selected component type.
*/
#define B_VECTOR4(component_type, label)                                                                                                             \
  typedef struct BVector4##label {                                                                                                                   \
    component_type x;                                                                                                                                \
    component_type y;                                                                                                                                \
    component_type z;                                                                                                                                \
    component_type w;                                                                                                                                \
  } BVector4##label;

B_VECTOR4(f_real, f)
B_VECTOR4(real32, f32)
B_VECTOR4(real64, f64)
B_VECTOR4(int8, i8)
B_VECTOR4(int16, i16)
B_VECTOR4(int32, i32)
B_VECTOR4(int64, i64)
B_VECTOR4(uint8, u8)
B_VECTOR4(uint16, u16)
B_VECTOR4(uint32, u32)
B_VECTOR4(uint64, u64)

#undef B_VECTOR4

/*
Summary: compute the squared length of BVector2f.
*/
static NEXUS_MAYBE_UNUSED f_real blaze_vector2f_magnitude_squared(BVector2f vector) {
  return blaze_vector2f_dot(vector, vector);
}

/*
Summary: compute the signed 2D cross product of BVector2f values.
*/
static NEXUS_MAYBE_UNUSED f_real blaze_vector2f_cross(BVector2f a, BVector2f b) {
  return ((a.x * b.y) - (a.y * b.x));
}

/*
Summary: compute the Euclidean distance between BVector2f values.
*/
static NEXUS_MAYBE_UNUSED f_real blaze_vector2f_distance(BVector2f a, BVector2f b) {
  return blaze_numerics_hypot((a.x - b.x), (a.y - b.y));
}

/*
Summary: interpolate BVector2f components.
Errors: non-finite components or weight assert as in scalar lerp.
*/
static NEXUS_MAYBE_UNUSED BVector2f blaze_vector2f_lerp(BVector2f a, BVector2f b, f_real weight) {
  return blaze_vector2f_make(blaze_numerics_lerp(a.x, b.x, weight), blaze_numerics_lerp(a.y, b.y, weight));
}

/*
Summary: normalize BVector2f without overflowing its length.
Returns: FALSE for zero or non-finite input, preserving out.
Ownership: out is borrowed for the call.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED boolean blaze_vector2f_normalize(BVector2f vector, BVector2f *out) {
  f_real    scale;
  f_real    length;
  BVector2f scaled;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Vector output must not be NULL");

  scale = 0;

  if (!(vector.x >= -F_REAL_MAX && vector.x <= F_REAL_MAX)) {
    return FALSE;
  }

  if (blaze_numerics_fabs(vector.x) > scale) {
    scale = blaze_numerics_fabs(vector.x);
  }

  if (!(vector.y >= -F_REAL_MAX && vector.y <= F_REAL_MAX)) {
    return FALSE;
  }

  if (blaze_numerics_fabs(vector.y) > scale) {
    scale = blaze_numerics_fabs(vector.y);
  }

  if (scale == 0) {
    return FALSE;
  }

  scaled = blaze_vector2f_make(vector.x / scale, vector.y / scale);
  length = blaze_numerics_sqrt((scaled.x * scaled.x) + (scaled.y * scaled.y));
  *out   = blaze_vector2f_make(scaled.x / length, scaled.y / length);

  return TRUE;
}

/*
Summary: compute the squared length of BVector2f32.
*/
static NEXUS_MAYBE_UNUSED real32 blaze_vector2f32_magnitude_squared(BVector2f32 vector) {
  return blaze_vector2f32_dot(vector, vector);
}

/*
Summary: compute the signed 2D cross product of BVector2f32 values.
*/
static NEXUS_MAYBE_UNUSED real32 blaze_vector2f32_cross(BVector2f32 a, BVector2f32 b) {
  return ((a.x * b.y) - (a.y * b.x));
}

/*
Summary: compute the Euclidean distance between BVector2f32 values.
*/
static NEXUS_MAYBE_UNUSED real32 blaze_vector2f32_distance(BVector2f32 a, BVector2f32 b) {
  return blaze_numerics_hypotf32((a.x - b.x), (a.y - b.y));
}

/*
Summary: interpolate BVector2f32 components.
Errors: non-finite components or weight assert as in scalar lerp.
*/
static NEXUS_MAYBE_UNUSED BVector2f32 blaze_vector2f32_lerp(BVector2f32 a, BVector2f32 b, real32 weight) {
  return blaze_vector2f32_make(blaze_numerics_lerpf32(a.x, b.x, weight), blaze_numerics_lerpf32(a.y, b.y, weight));
}

/*
Summary: normalize BVector2f32 without overflowing its length.
Returns: FALSE for zero or non-finite input, preserving out.
Ownership: out is borrowed for the call.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED boolean blaze_vector2f32_normalize(BVector2f32 vector, BVector2f32 *out) {
  real32      scale;
  real32      length;
  BVector2f32 scaled;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Vector output must not be NULL");

  scale = 0;

  if (!(vector.x >= -REAL32_MAX_VAL && vector.x <= REAL32_MAX_VAL)) {
    return FALSE;
  }

  if (blaze_numerics_fabsf32(vector.x) > scale) {
    scale = blaze_numerics_fabsf32(vector.x);
  }

  if (!(vector.y >= -REAL32_MAX_VAL && vector.y <= REAL32_MAX_VAL)) {
    return FALSE;
  }

  if (blaze_numerics_fabsf32(vector.y) > scale) {
    scale = blaze_numerics_fabsf32(vector.y);
  }

  if (scale == 0) {
    return FALSE;
  }

  scaled = blaze_vector2f32_make(vector.x / scale, vector.y / scale);
  length = blaze_numerics_sqrtf32((scaled.x * scaled.x) + (scaled.y * scaled.y));
  *out   = blaze_vector2f32_make(scaled.x / length, scaled.y / length);

  return TRUE;
}

/*
Summary: compute the squared length of BVector2f64.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_vector2f64_magnitude_squared(BVector2f64 vector) {
  return blaze_vector2f64_dot(vector, vector);
}

/*
Summary: compute the signed 2D cross product of BVector2f64 values.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_vector2f64_cross(BVector2f64 a, BVector2f64 b) {
  return ((a.x * b.y) - (a.y * b.x));
}

/*
Summary: compute the Euclidean distance between BVector2f64 values.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_vector2f64_distance(BVector2f64 a, BVector2f64 b) {
  return blaze_numerics_hypotf64((a.x - b.x), (a.y - b.y));
}

/*
Summary: interpolate BVector2f64 components.
Errors: non-finite components or weight assert as in scalar lerp.
*/
static NEXUS_MAYBE_UNUSED BVector2f64 blaze_vector2f64_lerp(BVector2f64 a, BVector2f64 b, real64 weight) {
  return blaze_vector2f64_make(blaze_numerics_lerpf64(a.x, b.x, weight), blaze_numerics_lerpf64(a.y, b.y, weight));
}

/*
Summary: normalize BVector2f64 without overflowing its length.
Returns: FALSE for zero or non-finite input, preserving out.
Ownership: out is borrowed for the call.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED boolean blaze_vector2f64_normalize(BVector2f64 vector, BVector2f64 *out) {
  real64      scale;
  real64      length;
  BVector2f64 scaled;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Vector output must not be NULL");

  scale = 0;

  if (!(vector.x >= -REAL64_MAX_VAL && vector.x <= REAL64_MAX_VAL)) {
    return FALSE;
  }

  if (blaze_numerics_fabsf64(vector.x) > scale) {
    scale = blaze_numerics_fabsf64(vector.x);
  }

  if (!(vector.y >= -REAL64_MAX_VAL && vector.y <= REAL64_MAX_VAL)) {
    return FALSE;
  }

  if (blaze_numerics_fabsf64(vector.y) > scale) {
    scale = blaze_numerics_fabsf64(vector.y);
  }

  if (scale == 0) {
    return FALSE;
  }

  scaled = blaze_vector2f64_make(vector.x / scale, vector.y / scale);
  length = blaze_numerics_sqrtf64((scaled.x * scaled.x) + (scaled.y * scaled.y));
  *out   = blaze_vector2f64_make(scaled.x / length, scaled.y / length);

  return TRUE;
}

/*
Summary: compute the squared length of BVector2i8.
*/
static NEXUS_MAYBE_UNUSED int8 blaze_vector2i8_magnitude_squared(BVector2i8 vector) {
  return blaze_vector2i8_dot(vector, vector);
}

/*
Summary: compute the signed 2D cross product of BVector2i8 values.
*/
static NEXUS_MAYBE_UNUSED int8 blaze_vector2i8_cross(BVector2i8 a, BVector2i8 b) {
  return (int8)(((int64)a.x * (int64)b.y) - ((int64)a.y * (int64)b.x));
}

/*
Summary: compute the Euclidean distance between BVector2i8 values.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_vector2i8_distance(BVector2i8 a, BVector2i8 b) {
  return blaze_numerics_hypotf64(((real64)a.x - (real64)b.x), ((real64)a.y - (real64)b.y));
}

/*
Summary: compute the squared length of BVector2i16.
*/
static NEXUS_MAYBE_UNUSED int16 blaze_vector2i16_magnitude_squared(BVector2i16 vector) {
  return blaze_vector2i16_dot(vector, vector);
}

/*
Summary: compute the signed 2D cross product of BVector2i16 values.
*/
static NEXUS_MAYBE_UNUSED int16 blaze_vector2i16_cross(BVector2i16 a, BVector2i16 b) {
  return (int16)(((int64)a.x * (int64)b.y) - ((int64)a.y * (int64)b.x));
}

/*
Summary: compute the Euclidean distance between BVector2i16 values.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_vector2i16_distance(BVector2i16 a, BVector2i16 b) {
  return blaze_numerics_hypotf64(((real64)a.x - (real64)b.x), ((real64)a.y - (real64)b.y));
}

/*
Summary: compute the squared length of BVector2i32.
*/
static NEXUS_MAYBE_UNUSED int32 blaze_vector2i32_magnitude_squared(BVector2i32 vector) {
  return blaze_vector2i32_dot(vector, vector);
}

/*
Summary: compute the signed 2D cross product of BVector2i32 values.
*/
static NEXUS_MAYBE_UNUSED int32 blaze_vector2i32_cross(BVector2i32 a, BVector2i32 b) {
  return (int32)(((int64)a.x * (int64)b.y) - ((int64)a.y * (int64)b.x));
}

/*
Summary: compute the Euclidean distance between BVector2i32 values.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_vector2i32_distance(BVector2i32 a, BVector2i32 b) {
  return blaze_numerics_hypotf64(((real64)a.x - (real64)b.x), ((real64)a.y - (real64)b.y));
}

/*
Summary: compute the squared length of BVector2i64.
*/
static NEXUS_MAYBE_UNUSED int64 blaze_vector2i64_magnitude_squared(BVector2i64 vector) {
  return blaze_vector2i64_dot(vector, vector);
}

/*
Summary: compute the signed 2D cross product of BVector2i64 values.
*/
static NEXUS_MAYBE_UNUSED int64 blaze_vector2i64_cross(BVector2i64 a, BVector2i64 b) {
  return ((a.x * b.y) - (a.y * b.x));
}

/*
Summary: compute the Euclidean distance between BVector2i64 values.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_vector2i64_distance(BVector2i64 a, BVector2i64 b) {
  return blaze_numerics_hypotf64(((real64)a.x - (real64)b.x), ((real64)a.y - (real64)b.y));
}

/*
Summary: compute the squared length of BVector2u8.
*/
static NEXUS_MAYBE_UNUSED uint8 blaze_vector2u8_magnitude_squared(BVector2u8 vector) {
  return blaze_vector2u8_dot(vector, vector);
}

/*
Summary: compute the Euclidean distance between BVector2u8 values.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_vector2u8_distance(BVector2u8 a, BVector2u8 b) {
  return blaze_numerics_hypotf64(((real64)a.x - (real64)b.x), ((real64)a.y - (real64)b.y));
}

/*
Summary: compute the squared length of BVector2u16.
*/
static NEXUS_MAYBE_UNUSED uint16 blaze_vector2u16_magnitude_squared(BVector2u16 vector) {
  return blaze_vector2u16_dot(vector, vector);
}

/*
Summary: compute the Euclidean distance between BVector2u16 values.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_vector2u16_distance(BVector2u16 a, BVector2u16 b) {
  return blaze_numerics_hypotf64(((real64)a.x - (real64)b.x), ((real64)a.y - (real64)b.y));
}

/*
Summary: compute the squared length of BVector2u32.
*/
static NEXUS_MAYBE_UNUSED uint32 blaze_vector2u32_magnitude_squared(BVector2u32 vector) {
  return blaze_vector2u32_dot(vector, vector);
}

/*
Summary: compute the Euclidean distance between BVector2u32 values.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_vector2u32_distance(BVector2u32 a, BVector2u32 b) {
  return blaze_numerics_hypotf64(((real64)a.x - (real64)b.x), ((real64)a.y - (real64)b.y));
}

/*
Summary: compute the squared length of BVector2u64.
*/
static NEXUS_MAYBE_UNUSED uint64 blaze_vector2u64_magnitude_squared(BVector2u64 vector) {
  return blaze_vector2u64_dot(vector, vector);
}

/*
Summary: compute the Euclidean distance between BVector2u64 values.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_vector2u64_distance(BVector2u64 a, BVector2u64 b) {
  return blaze_numerics_hypotf64(((real64)a.x - (real64)b.x), ((real64)a.y - (real64)b.y));
}

/*
Summary: compute the squared length of BVector3f.
*/
static NEXUS_MAYBE_UNUSED f_real blaze_vector3f_magnitude_squared(BVector3f vector) {
  return blaze_vector3f_dot(vector, vector);
}

/*
Summary: compute the 3D cross product of BVector3f values.
*/
static NEXUS_MAYBE_UNUSED BVector3f blaze_vector3f_cross(BVector3f a, BVector3f b) {
  return blaze_vector3f_make(((a.y * b.z) - (a.z * b.y)), ((a.z * b.x) - (a.x * b.z)), ((a.x * b.y) - (a.y * b.x)));
}

/*
Summary: compute the Euclidean distance between BVector3f values.
*/
static NEXUS_MAYBE_UNUSED f_real blaze_vector3f_distance(BVector3f a, BVector3f b) {
  return blaze_numerics_hypot(blaze_numerics_hypot((a.x - b.x), (a.y - b.y)), (a.z - b.z));
}

/*
Summary: interpolate BVector3f components.
Errors: non-finite components or weight assert as in scalar lerp.
*/
static NEXUS_MAYBE_UNUSED BVector3f blaze_vector3f_lerp(BVector3f a, BVector3f b, f_real weight) {
  return blaze_vector3f_make(blaze_numerics_lerp(a.x, b.x, weight), blaze_numerics_lerp(a.y, b.y, weight), blaze_numerics_lerp(a.z, b.z, weight));
}

/*
Summary: normalize BVector3f without overflowing its length.
Returns: FALSE for zero or non-finite input, preserving out.
Ownership: out is borrowed for the call.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED boolean blaze_vector3f_normalize(BVector3f vector, BVector3f *out) {
  f_real    scale;
  f_real    length;
  BVector3f scaled;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Vector output must not be NULL");

  scale = 0;

  if (!(vector.x >= -F_REAL_MAX && vector.x <= F_REAL_MAX)) {
    return FALSE;
  }

  if (blaze_numerics_fabs(vector.x) > scale) {
    scale = blaze_numerics_fabs(vector.x);
  }

  if (!(vector.y >= -F_REAL_MAX && vector.y <= F_REAL_MAX)) {
    return FALSE;
  }

  if (blaze_numerics_fabs(vector.y) > scale) {
    scale = blaze_numerics_fabs(vector.y);
  }

  if (!(vector.z >= -F_REAL_MAX && vector.z <= F_REAL_MAX)) {
    return FALSE;
  }

  if (blaze_numerics_fabs(vector.z) > scale) {
    scale = blaze_numerics_fabs(vector.z);
  }

  if (scale == 0) {
    return FALSE;
  }

  scaled = blaze_vector3f_make(vector.x / scale, vector.y / scale, vector.z / scale);
  length = blaze_numerics_sqrt((scaled.x * scaled.x) + (scaled.y * scaled.y) + (scaled.z * scaled.z));
  *out   = blaze_vector3f_make(scaled.x / length, scaled.y / length, scaled.z / length);

  return TRUE;
}

/*
Summary: compute the squared length of BVector3f32.
*/
static NEXUS_MAYBE_UNUSED real32 blaze_vector3f32_magnitude_squared(BVector3f32 vector) {
  return blaze_vector3f32_dot(vector, vector);
}

/*
Summary: compute the 3D cross product of BVector3f32 values.
*/
static NEXUS_MAYBE_UNUSED BVector3f32 blaze_vector3f32_cross(BVector3f32 a, BVector3f32 b) {
  return blaze_vector3f32_make(((a.y * b.z) - (a.z * b.y)), ((a.z * b.x) - (a.x * b.z)), ((a.x * b.y) - (a.y * b.x)));
}

/*
Summary: compute the Euclidean distance between BVector3f32 values.
*/
static NEXUS_MAYBE_UNUSED real32 blaze_vector3f32_distance(BVector3f32 a, BVector3f32 b) {
  return blaze_numerics_hypotf32(blaze_numerics_hypotf32((a.x - b.x), (a.y - b.y)), (a.z - b.z));
}

/*
Summary: interpolate BVector3f32 components.
Errors: non-finite components or weight assert as in scalar lerp.
*/
static NEXUS_MAYBE_UNUSED BVector3f32 blaze_vector3f32_lerp(BVector3f32 a, BVector3f32 b, real32 weight) {
  return blaze_vector3f32_make(blaze_numerics_lerpf32(a.x, b.x, weight), blaze_numerics_lerpf32(a.y, b.y, weight),
                               blaze_numerics_lerpf32(a.z, b.z, weight));
}

/*
Summary: normalize BVector3f32 without overflowing its length.
Returns: FALSE for zero or non-finite input, preserving out.
Ownership: out is borrowed for the call.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED boolean blaze_vector3f32_normalize(BVector3f32 vector, BVector3f32 *out) {
  real32      scale;
  real32      length;
  BVector3f32 scaled;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Vector output must not be NULL");

  scale = 0;

  if (!(vector.x >= -REAL32_MAX_VAL && vector.x <= REAL32_MAX_VAL)) {
    return FALSE;
  }

  if (blaze_numerics_fabsf32(vector.x) > scale) {
    scale = blaze_numerics_fabsf32(vector.x);
  }

  if (!(vector.y >= -REAL32_MAX_VAL && vector.y <= REAL32_MAX_VAL)) {
    return FALSE;
  }

  if (blaze_numerics_fabsf32(vector.y) > scale) {
    scale = blaze_numerics_fabsf32(vector.y);
  }

  if (!(vector.z >= -REAL32_MAX_VAL && vector.z <= REAL32_MAX_VAL)) {
    return FALSE;
  }

  if (blaze_numerics_fabsf32(vector.z) > scale) {
    scale = blaze_numerics_fabsf32(vector.z);
  }

  if (scale == 0) {
    return FALSE;
  }

  scaled = blaze_vector3f32_make(vector.x / scale, vector.y / scale, vector.z / scale);
  length = blaze_numerics_sqrtf32((scaled.x * scaled.x) + (scaled.y * scaled.y) + (scaled.z * scaled.z));
  *out   = blaze_vector3f32_make(scaled.x / length, scaled.y / length, scaled.z / length);

  return TRUE;
}

/*
Summary: compute the squared length of BVector3f64.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_vector3f64_magnitude_squared(BVector3f64 vector) {
  return blaze_vector3f64_dot(vector, vector);
}

/*
Summary: compute the 3D cross product of BVector3f64 values.
*/
static NEXUS_MAYBE_UNUSED BVector3f64 blaze_vector3f64_cross(BVector3f64 a, BVector3f64 b) {
  return blaze_vector3f64_make(((a.y * b.z) - (a.z * b.y)), ((a.z * b.x) - (a.x * b.z)), ((a.x * b.y) - (a.y * b.x)));
}

/*
Summary: compute the Euclidean distance between BVector3f64 values.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_vector3f64_distance(BVector3f64 a, BVector3f64 b) {
  return blaze_numerics_hypotf64(blaze_numerics_hypotf64((a.x - b.x), (a.y - b.y)), (a.z - b.z));
}

/*
Summary: interpolate BVector3f64 components.
Errors: non-finite components or weight assert as in scalar lerp.
*/
static NEXUS_MAYBE_UNUSED BVector3f64 blaze_vector3f64_lerp(BVector3f64 a, BVector3f64 b, real64 weight) {
  return blaze_vector3f64_make(blaze_numerics_lerpf64(a.x, b.x, weight), blaze_numerics_lerpf64(a.y, b.y, weight),
                               blaze_numerics_lerpf64(a.z, b.z, weight));
}

/*
Summary: normalize BVector3f64 without overflowing its length.
Returns: FALSE for zero or non-finite input, preserving out.
Ownership: out is borrowed for the call.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED boolean blaze_vector3f64_normalize(BVector3f64 vector, BVector3f64 *out) {
  real64      scale;
  real64      length;
  BVector3f64 scaled;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Vector output must not be NULL");

  scale = 0;

  if (!(vector.x >= -REAL64_MAX_VAL && vector.x <= REAL64_MAX_VAL)) {
    return FALSE;
  }

  if (blaze_numerics_fabsf64(vector.x) > scale) {
    scale = blaze_numerics_fabsf64(vector.x);
  }

  if (!(vector.y >= -REAL64_MAX_VAL && vector.y <= REAL64_MAX_VAL)) {
    return FALSE;
  }

  if (blaze_numerics_fabsf64(vector.y) > scale) {
    scale = blaze_numerics_fabsf64(vector.y);
  }

  if (!(vector.z >= -REAL64_MAX_VAL && vector.z <= REAL64_MAX_VAL)) {
    return FALSE;
  }

  if (blaze_numerics_fabsf64(vector.z) > scale) {
    scale = blaze_numerics_fabsf64(vector.z);
  }

  if (scale == 0) {
    return FALSE;
  }

  scaled = blaze_vector3f64_make(vector.x / scale, vector.y / scale, vector.z / scale);
  length = blaze_numerics_sqrtf64((scaled.x * scaled.x) + (scaled.y * scaled.y) + (scaled.z * scaled.z));
  *out   = blaze_vector3f64_make(scaled.x / length, scaled.y / length, scaled.z / length);

  return TRUE;
}

/*
Summary: compute the squared length of BVector3i8.
*/
static NEXUS_MAYBE_UNUSED int8 blaze_vector3i8_magnitude_squared(BVector3i8 vector) {
  return blaze_vector3i8_dot(vector, vector);
}

/*
Summary: compute the 3D cross product of BVector3i8 values.
*/
static NEXUS_MAYBE_UNUSED BVector3i8 blaze_vector3i8_cross(BVector3i8 a, BVector3i8 b) {
  return blaze_vector3i8_make((int8)(((int64)a.y * (int64)b.z) - ((int64)a.z * (int64)b.y)),
                              (int8)(((int64)a.z * (int64)b.x) - ((int64)a.x * (int64)b.z)),
                              (int8)(((int64)a.x * (int64)b.y) - ((int64)a.y * (int64)b.x)));
}

/*
Summary: compute the Euclidean distance between BVector3i8 values.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_vector3i8_distance(BVector3i8 a, BVector3i8 b) {
  return blaze_numerics_hypotf64(blaze_numerics_hypotf64(((real64)a.x - (real64)b.x), ((real64)a.y - (real64)b.y)), ((real64)a.z - (real64)b.z));
}

/*
Summary: compute the squared length of BVector3i16.
*/
static NEXUS_MAYBE_UNUSED int16 blaze_vector3i16_magnitude_squared(BVector3i16 vector) {
  return blaze_vector3i16_dot(vector, vector);
}

/*
Summary: compute the 3D cross product of BVector3i16 values.
*/
static NEXUS_MAYBE_UNUSED BVector3i16 blaze_vector3i16_cross(BVector3i16 a, BVector3i16 b) {
  return blaze_vector3i16_make((int16)(((int64)a.y * (int64)b.z) - ((int64)a.z * (int64)b.y)),
                               (int16)(((int64)a.z * (int64)b.x) - ((int64)a.x * (int64)b.z)),
                               (int16)(((int64)a.x * (int64)b.y) - ((int64)a.y * (int64)b.x)));
}

/*
Summary: compute the Euclidean distance between BVector3i16 values.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_vector3i16_distance(BVector3i16 a, BVector3i16 b) {
  return blaze_numerics_hypotf64(blaze_numerics_hypotf64(((real64)a.x - (real64)b.x), ((real64)a.y - (real64)b.y)), ((real64)a.z - (real64)b.z));
}

/*
Summary: compute the squared length of BVector3i32.
*/
static NEXUS_MAYBE_UNUSED int32 blaze_vector3i32_magnitude_squared(BVector3i32 vector) {
  return blaze_vector3i32_dot(vector, vector);
}

/*
Summary: compute the 3D cross product of BVector3i32 values.
*/
static NEXUS_MAYBE_UNUSED BVector3i32 blaze_vector3i32_cross(BVector3i32 a, BVector3i32 b) {
  return blaze_vector3i32_make((int32)(((int64)a.y * (int64)b.z) - ((int64)a.z * (int64)b.y)),
                               (int32)(((int64)a.z * (int64)b.x) - ((int64)a.x * (int64)b.z)),
                               (int32)(((int64)a.x * (int64)b.y) - ((int64)a.y * (int64)b.x)));
}

/*
Summary: compute the Euclidean distance between BVector3i32 values.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_vector3i32_distance(BVector3i32 a, BVector3i32 b) {
  return blaze_numerics_hypotf64(blaze_numerics_hypotf64(((real64)a.x - (real64)b.x), ((real64)a.y - (real64)b.y)), ((real64)a.z - (real64)b.z));
}

/*
Summary: compute the squared length of BVector3i64.
*/
static NEXUS_MAYBE_UNUSED int64 blaze_vector3i64_magnitude_squared(BVector3i64 vector) {
  return blaze_vector3i64_dot(vector, vector);
}

/*
Summary: compute the 3D cross product of BVector3i64 values.
*/
static NEXUS_MAYBE_UNUSED BVector3i64 blaze_vector3i64_cross(BVector3i64 a, BVector3i64 b) {
  return blaze_vector3i64_make(((a.y * b.z) - (a.z * b.y)), ((a.z * b.x) - (a.x * b.z)), ((a.x * b.y) - (a.y * b.x)));
}

/*
Summary: compute the Euclidean distance between BVector3i64 values.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_vector3i64_distance(BVector3i64 a, BVector3i64 b) {
  return blaze_numerics_hypotf64(blaze_numerics_hypotf64(((real64)a.x - (real64)b.x), ((real64)a.y - (real64)b.y)), ((real64)a.z - (real64)b.z));
}

/*
Summary: compute the squared length of BVector3u8.
*/
static NEXUS_MAYBE_UNUSED uint8 blaze_vector3u8_magnitude_squared(BVector3u8 vector) {
  return blaze_vector3u8_dot(vector, vector);
}

/*
Summary: compute the Euclidean distance between BVector3u8 values.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_vector3u8_distance(BVector3u8 a, BVector3u8 b) {
  return blaze_numerics_hypotf64(blaze_numerics_hypotf64(((real64)a.x - (real64)b.x), ((real64)a.y - (real64)b.y)), ((real64)a.z - (real64)b.z));
}

/*
Summary: compute the squared length of BVector3u16.
*/
static NEXUS_MAYBE_UNUSED uint16 blaze_vector3u16_magnitude_squared(BVector3u16 vector) {
  return blaze_vector3u16_dot(vector, vector);
}

/*
Summary: compute the Euclidean distance between BVector3u16 values.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_vector3u16_distance(BVector3u16 a, BVector3u16 b) {
  return blaze_numerics_hypotf64(blaze_numerics_hypotf64(((real64)a.x - (real64)b.x), ((real64)a.y - (real64)b.y)), ((real64)a.z - (real64)b.z));
}

/*
Summary: compute the squared length of BVector3u32.
*/
static NEXUS_MAYBE_UNUSED uint32 blaze_vector3u32_magnitude_squared(BVector3u32 vector) {
  return blaze_vector3u32_dot(vector, vector);
}

/*
Summary: compute the Euclidean distance between BVector3u32 values.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_vector3u32_distance(BVector3u32 a, BVector3u32 b) {
  return blaze_numerics_hypotf64(blaze_numerics_hypotf64(((real64)a.x - (real64)b.x), ((real64)a.y - (real64)b.y)), ((real64)a.z - (real64)b.z));
}

/*
Summary: compute the squared length of BVector3u64.
*/
static NEXUS_MAYBE_UNUSED uint64 blaze_vector3u64_magnitude_squared(BVector3u64 vector) {
  return blaze_vector3u64_dot(vector, vector);
}

/*
Summary: compute the Euclidean distance between BVector3u64 values.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_vector3u64_distance(BVector3u64 a, BVector3u64 b) {
  return blaze_numerics_hypotf64(blaze_numerics_hypotf64(((real64)a.x - (real64)b.x), ((real64)a.y - (real64)b.y)), ((real64)a.z - (real64)b.z));
}

/*
Summary: construct a BVector4f.
*/
static NEXUS_MAYBE_UNUSED BVector4f blaze_vector4f_make(f_real x, f_real y, f_real z, f_real w) {
  BVector4f result;

  result.x = x;
  result.y = y;
  result.z = z;
  result.w = w;

  return result;
}

/*
Summary: add BVector4f components.
*/
static NEXUS_MAYBE_UNUSED BVector4f blaze_vector4f_add(BVector4f a, BVector4f b) {
  return blaze_vector4f_make((a.x + b.x), (a.y + b.y), (a.z + b.z), (a.w + b.w));
}

/*
Summary: add BVector4f components by a scalar.
*/
static NEXUS_MAYBE_UNUSED BVector4f blaze_vector4f_add_scalar(BVector4f a, f_real b) {
  return blaze_vector4f_make((a.x + b), (a.y + b), (a.z + b), (a.w + b));
}

/*
Summary: subtract BVector4f components.
*/
static NEXUS_MAYBE_UNUSED BVector4f blaze_vector4f_subtract(BVector4f a, BVector4f b) {
  return blaze_vector4f_make((a.x - b.x), (a.y - b.y), (a.z - b.z), (a.w - b.w));
}

/*
Summary: subtract BVector4f components by a scalar.
*/
static NEXUS_MAYBE_UNUSED BVector4f blaze_vector4f_subtract_scalar(BVector4f a, f_real b) {
  return blaze_vector4f_make((a.x - b), (a.y - b), (a.z - b), (a.w - b));
}

/*
Summary: multiply BVector4f components.
*/
static NEXUS_MAYBE_UNUSED BVector4f blaze_vector4f_multiply(BVector4f a, BVector4f b) {
  return blaze_vector4f_make((a.x * b.x), (a.y * b.y), (a.z * b.z), (a.w * b.w));
}

/*
Summary: multiply BVector4f components by a scalar.
*/
static NEXUS_MAYBE_UNUSED BVector4f blaze_vector4f_multiply_scalar(BVector4f a, f_real b) {
  return blaze_vector4f_make((a.x * b), (a.y * b), (a.z * b), (a.w * b));
}

/*
Summary: divide BVector4f components.
Errors: zero divisors and signed MIN / -1 assert.
*/
static NEXUS_MAYBE_UNUSED BVector4f blaze_vector4f_divide(BVector4f a, BVector4f b) {
  NEXUS_PROGRAM_PRECONDITION(b.x != 0, "Vector division by zero");
  NEXUS_PROGRAM_PRECONDITION(b.y != 0, "Vector division by zero");
  NEXUS_PROGRAM_PRECONDITION(b.z != 0, "Vector division by zero");
  NEXUS_PROGRAM_PRECONDITION(b.w != 0, "Vector division by zero");

  return blaze_vector4f_make((a.x / b.x), (a.y / b.y), (a.z / b.z), (a.w / b.w));
}

/*
Summary: divide BVector4f components by a scalar.
Errors: zero divisors and signed MIN / -1 assert.
*/
static NEXUS_MAYBE_UNUSED BVector4f blaze_vector4f_divide_scalar(BVector4f a, f_real b) {
  NEXUS_PROGRAM_PRECONDITION(b != 0, "Vector division by zero");

  return blaze_vector4f_make((a.x / b), (a.y / b), (a.z / b), (a.w / b));
}

/*
Summary: compute the dot product of BVector4f values.
*/
static NEXUS_MAYBE_UNUSED f_real blaze_vector4f_dot(BVector4f a, BVector4f b) {
  return ((a.x * b.x) + (a.y * b.y) + (a.z * b.z) + (a.w * b.w));
}

/*
Summary: compute the Euclidean length of BVector4f.
*/
static NEXUS_MAYBE_UNUSED f_real blaze_vector4f_magnitude(BVector4f vector) {
  return blaze_numerics_hypot(blaze_numerics_hypot(blaze_numerics_hypot(vector.x, vector.y), vector.z), vector.w);
}

/*
Summary: compute the squared length of BVector4f.
*/
static NEXUS_MAYBE_UNUSED f_real blaze_vector4f_magnitude_squared(BVector4f vector) {
  return blaze_vector4f_dot(vector, vector);
}

/*
Summary: compute the Euclidean distance between BVector4f values.
*/
static NEXUS_MAYBE_UNUSED f_real blaze_vector4f_distance(BVector4f a, BVector4f b) {
  return blaze_numerics_hypot(blaze_numerics_hypot(blaze_numerics_hypot((a.x - b.x), (a.y - b.y)), (a.z - b.z)), (a.w - b.w));
}

/*
Summary: interpolate BVector4f components.
Errors: non-finite components or weight assert as in scalar lerp.
*/
static NEXUS_MAYBE_UNUSED BVector4f blaze_vector4f_lerp(BVector4f a, BVector4f b, f_real weight) {
  return blaze_vector4f_make(blaze_numerics_lerp(a.x, b.x, weight), blaze_numerics_lerp(a.y, b.y, weight), blaze_numerics_lerp(a.z, b.z, weight),
                             blaze_numerics_lerp(a.w, b.w, weight));
}

/*
Summary: normalize BVector4f without overflowing its length.
Returns: FALSE for zero or non-finite input, preserving out.
Ownership: out is borrowed for the call.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED boolean blaze_vector4f_normalize(BVector4f vector, BVector4f *out) {
  f_real    scale;
  f_real    length;
  BVector4f scaled;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Vector output must not be NULL");

  scale = 0;

  if (!(vector.x >= -F_REAL_MAX && vector.x <= F_REAL_MAX)) {
    return FALSE;
  }

  if (blaze_numerics_fabs(vector.x) > scale) {
    scale = blaze_numerics_fabs(vector.x);
  }

  if (!(vector.y >= -F_REAL_MAX && vector.y <= F_REAL_MAX)) {
    return FALSE;
  }

  if (blaze_numerics_fabs(vector.y) > scale) {
    scale = blaze_numerics_fabs(vector.y);
  }

  if (!(vector.z >= -F_REAL_MAX && vector.z <= F_REAL_MAX)) {
    return FALSE;
  }

  if (blaze_numerics_fabs(vector.z) > scale) {
    scale = blaze_numerics_fabs(vector.z);
  }

  if (!(vector.w >= -F_REAL_MAX && vector.w <= F_REAL_MAX)) {
    return FALSE;
  }

  if (blaze_numerics_fabs(vector.w) > scale) {
    scale = blaze_numerics_fabs(vector.w);
  }

  if (scale == 0) {
    return FALSE;
  }

  scaled = blaze_vector4f_make(vector.x / scale, vector.y / scale, vector.z / scale, vector.w / scale);
  length = blaze_numerics_sqrt((scaled.x * scaled.x) + (scaled.y * scaled.y) + (scaled.z * scaled.z) + (scaled.w * scaled.w));
  *out   = blaze_vector4f_make(scaled.x / length, scaled.y / length, scaled.z / length, scaled.w / length);

  return TRUE;
}

/*
Summary: construct a BVector4f32.
*/
static NEXUS_MAYBE_UNUSED BVector4f32 blaze_vector4f32_make(real32 x, real32 y, real32 z, real32 w) {
  BVector4f32 result;

  result.x = x;
  result.y = y;
  result.z = z;
  result.w = w;

  return result;
}

/*
Summary: add BVector4f32 components.
*/
static NEXUS_MAYBE_UNUSED BVector4f32 blaze_vector4f32_add(BVector4f32 a, BVector4f32 b) {
  return blaze_vector4f32_make((a.x + b.x), (a.y + b.y), (a.z + b.z), (a.w + b.w));
}

/*
Summary: add BVector4f32 components by a scalar.
*/
static NEXUS_MAYBE_UNUSED BVector4f32 blaze_vector4f32_add_scalar(BVector4f32 a, real32 b) {
  return blaze_vector4f32_make((a.x + b), (a.y + b), (a.z + b), (a.w + b));
}

/*
Summary: subtract BVector4f32 components.
*/
static NEXUS_MAYBE_UNUSED BVector4f32 blaze_vector4f32_subtract(BVector4f32 a, BVector4f32 b) {
  return blaze_vector4f32_make((a.x - b.x), (a.y - b.y), (a.z - b.z), (a.w - b.w));
}

/*
Summary: subtract BVector4f32 components by a scalar.
*/
static NEXUS_MAYBE_UNUSED BVector4f32 blaze_vector4f32_subtract_scalar(BVector4f32 a, real32 b) {
  return blaze_vector4f32_make((a.x - b), (a.y - b), (a.z - b), (a.w - b));
}

/*
Summary: multiply BVector4f32 components.
*/
static NEXUS_MAYBE_UNUSED BVector4f32 blaze_vector4f32_multiply(BVector4f32 a, BVector4f32 b) {
  return blaze_vector4f32_make((a.x * b.x), (a.y * b.y), (a.z * b.z), (a.w * b.w));
}

/*
Summary: multiply BVector4f32 components by a scalar.
*/
static NEXUS_MAYBE_UNUSED BVector4f32 blaze_vector4f32_multiply_scalar(BVector4f32 a, real32 b) {
  return blaze_vector4f32_make((a.x * b), (a.y * b), (a.z * b), (a.w * b));
}

/*
Summary: divide BVector4f32 components.
Errors: zero divisors and signed MIN / -1 assert.
*/
static NEXUS_MAYBE_UNUSED BVector4f32 blaze_vector4f32_divide(BVector4f32 a, BVector4f32 b) {
  NEXUS_PROGRAM_PRECONDITION(b.x != 0, "Vector division by zero");
  NEXUS_PROGRAM_PRECONDITION(b.y != 0, "Vector division by zero");
  NEXUS_PROGRAM_PRECONDITION(b.z != 0, "Vector division by zero");
  NEXUS_PROGRAM_PRECONDITION(b.w != 0, "Vector division by zero");

  return blaze_vector4f32_make((a.x / b.x), (a.y / b.y), (a.z / b.z), (a.w / b.w));
}

/*
Summary: divide BVector4f32 components by a scalar.
Errors: zero divisors and signed MIN / -1 assert.
*/
static NEXUS_MAYBE_UNUSED BVector4f32 blaze_vector4f32_divide_scalar(BVector4f32 a, real32 b) {
  NEXUS_PROGRAM_PRECONDITION(b != 0, "Vector division by zero");

  return blaze_vector4f32_make((a.x / b), (a.y / b), (a.z / b), (a.w / b));
}

/*
Summary: compute the dot product of BVector4f32 values.
*/
static NEXUS_MAYBE_UNUSED real32 blaze_vector4f32_dot(BVector4f32 a, BVector4f32 b) {
  return ((a.x * b.x) + (a.y * b.y) + (a.z * b.z) + (a.w * b.w));
}

/*
Summary: compute the Euclidean length of BVector4f32.
*/
static NEXUS_MAYBE_UNUSED real32 blaze_vector4f32_magnitude(BVector4f32 vector) {
  return blaze_numerics_hypotf32(blaze_numerics_hypotf32(blaze_numerics_hypotf32(vector.x, vector.y), vector.z), vector.w);
}

/*
Summary: compute the squared length of BVector4f32.
*/
static NEXUS_MAYBE_UNUSED real32 blaze_vector4f32_magnitude_squared(BVector4f32 vector) {
  return blaze_vector4f32_dot(vector, vector);
}

/*
Summary: compute the Euclidean distance between BVector4f32 values.
*/
static NEXUS_MAYBE_UNUSED real32 blaze_vector4f32_distance(BVector4f32 a, BVector4f32 b) {
  return blaze_numerics_hypotf32(blaze_numerics_hypotf32(blaze_numerics_hypotf32((a.x - b.x), (a.y - b.y)), (a.z - b.z)), (a.w - b.w));
}

/*
Summary: interpolate BVector4f32 components.
Errors: non-finite components or weight assert as in scalar lerp.
*/
static NEXUS_MAYBE_UNUSED BVector4f32 blaze_vector4f32_lerp(BVector4f32 a, BVector4f32 b, real32 weight) {
  return blaze_vector4f32_make(blaze_numerics_lerpf32(a.x, b.x, weight), blaze_numerics_lerpf32(a.y, b.y, weight),
                               blaze_numerics_lerpf32(a.z, b.z, weight), blaze_numerics_lerpf32(a.w, b.w, weight));
}

/*
Summary: normalize BVector4f32 without overflowing its length.
Returns: FALSE for zero or non-finite input, preserving out.
Ownership: out is borrowed for the call.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED boolean blaze_vector4f32_normalize(BVector4f32 vector, BVector4f32 *out) {
  real32      scale;
  real32      length;
  BVector4f32 scaled;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Vector output must not be NULL");

  scale = 0;

  if (!(vector.x >= -REAL32_MAX_VAL && vector.x <= REAL32_MAX_VAL)) {
    return FALSE;
  }

  if (blaze_numerics_fabsf32(vector.x) > scale) {
    scale = blaze_numerics_fabsf32(vector.x);
  }

  if (!(vector.y >= -REAL32_MAX_VAL && vector.y <= REAL32_MAX_VAL)) {
    return FALSE;
  }

  if (blaze_numerics_fabsf32(vector.y) > scale) {
    scale = blaze_numerics_fabsf32(vector.y);
  }

  if (!(vector.z >= -REAL32_MAX_VAL && vector.z <= REAL32_MAX_VAL)) {
    return FALSE;
  }

  if (blaze_numerics_fabsf32(vector.z) > scale) {
    scale = blaze_numerics_fabsf32(vector.z);
  }

  if (!(vector.w >= -REAL32_MAX_VAL && vector.w <= REAL32_MAX_VAL)) {
    return FALSE;
  }

  if (blaze_numerics_fabsf32(vector.w) > scale) {
    scale = blaze_numerics_fabsf32(vector.w);
  }

  if (scale == 0) {
    return FALSE;
  }

  scaled = blaze_vector4f32_make(vector.x / scale, vector.y / scale, vector.z / scale, vector.w / scale);
  length = blaze_numerics_sqrtf32((scaled.x * scaled.x) + (scaled.y * scaled.y) + (scaled.z * scaled.z) + (scaled.w * scaled.w));
  *out   = blaze_vector4f32_make(scaled.x / length, scaled.y / length, scaled.z / length, scaled.w / length);

  return TRUE;
}

/*
Summary: construct a BVector4f64.
*/
static NEXUS_MAYBE_UNUSED BVector4f64 blaze_vector4f64_make(real64 x, real64 y, real64 z, real64 w) {
  BVector4f64 result;

  result.x = x;
  result.y = y;
  result.z = z;
  result.w = w;

  return result;
}

/*
Summary: add BVector4f64 components.
*/
static NEXUS_MAYBE_UNUSED BVector4f64 blaze_vector4f64_add(BVector4f64 a, BVector4f64 b) {
  return blaze_vector4f64_make((a.x + b.x), (a.y + b.y), (a.z + b.z), (a.w + b.w));
}

/*
Summary: add BVector4f64 components by a scalar.
*/
static NEXUS_MAYBE_UNUSED BVector4f64 blaze_vector4f64_add_scalar(BVector4f64 a, real64 b) {
  return blaze_vector4f64_make((a.x + b), (a.y + b), (a.z + b), (a.w + b));
}

/*
Summary: subtract BVector4f64 components.
*/
static NEXUS_MAYBE_UNUSED BVector4f64 blaze_vector4f64_subtract(BVector4f64 a, BVector4f64 b) {
  return blaze_vector4f64_make((a.x - b.x), (a.y - b.y), (a.z - b.z), (a.w - b.w));
}

/*
Summary: subtract BVector4f64 components by a scalar.
*/
static NEXUS_MAYBE_UNUSED BVector4f64 blaze_vector4f64_subtract_scalar(BVector4f64 a, real64 b) {
  return blaze_vector4f64_make((a.x - b), (a.y - b), (a.z - b), (a.w - b));
}

/*
Summary: multiply BVector4f64 components.
*/
static NEXUS_MAYBE_UNUSED BVector4f64 blaze_vector4f64_multiply(BVector4f64 a, BVector4f64 b) {
  return blaze_vector4f64_make((a.x * b.x), (a.y * b.y), (a.z * b.z), (a.w * b.w));
}

/*
Summary: multiply BVector4f64 components by a scalar.
*/
static NEXUS_MAYBE_UNUSED BVector4f64 blaze_vector4f64_multiply_scalar(BVector4f64 a, real64 b) {
  return blaze_vector4f64_make((a.x * b), (a.y * b), (a.z * b), (a.w * b));
}

/*
Summary: divide BVector4f64 components.
Errors: zero divisors and signed MIN / -1 assert.
*/
static NEXUS_MAYBE_UNUSED BVector4f64 blaze_vector4f64_divide(BVector4f64 a, BVector4f64 b) {
  NEXUS_PROGRAM_PRECONDITION(b.x != 0, "Vector division by zero");
  NEXUS_PROGRAM_PRECONDITION(b.y != 0, "Vector division by zero");
  NEXUS_PROGRAM_PRECONDITION(b.z != 0, "Vector division by zero");
  NEXUS_PROGRAM_PRECONDITION(b.w != 0, "Vector division by zero");

  return blaze_vector4f64_make((a.x / b.x), (a.y / b.y), (a.z / b.z), (a.w / b.w));
}

/*
Summary: divide BVector4f64 components by a scalar.
Errors: zero divisors and signed MIN / -1 assert.
*/
static NEXUS_MAYBE_UNUSED BVector4f64 blaze_vector4f64_divide_scalar(BVector4f64 a, real64 b) {
  NEXUS_PROGRAM_PRECONDITION(b != 0, "Vector division by zero");

  return blaze_vector4f64_make((a.x / b), (a.y / b), (a.z / b), (a.w / b));
}

/*
Summary: compute the dot product of BVector4f64 values.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_vector4f64_dot(BVector4f64 a, BVector4f64 b) {
  return ((a.x * b.x) + (a.y * b.y) + (a.z * b.z) + (a.w * b.w));
}

/*
Summary: compute the Euclidean length of BVector4f64.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_vector4f64_magnitude(BVector4f64 vector) {
  return blaze_numerics_hypotf64(blaze_numerics_hypotf64(blaze_numerics_hypotf64(vector.x, vector.y), vector.z), vector.w);
}

/*
Summary: compute the squared length of BVector4f64.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_vector4f64_magnitude_squared(BVector4f64 vector) {
  return blaze_vector4f64_dot(vector, vector);
}

/*
Summary: compute the Euclidean distance between BVector4f64 values.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_vector4f64_distance(BVector4f64 a, BVector4f64 b) {
  return blaze_numerics_hypotf64(blaze_numerics_hypotf64(blaze_numerics_hypotf64((a.x - b.x), (a.y - b.y)), (a.z - b.z)), (a.w - b.w));
}

/*
Summary: interpolate BVector4f64 components.
Errors: non-finite components or weight assert as in scalar lerp.
*/
static NEXUS_MAYBE_UNUSED BVector4f64 blaze_vector4f64_lerp(BVector4f64 a, BVector4f64 b, real64 weight) {
  return blaze_vector4f64_make(blaze_numerics_lerpf64(a.x, b.x, weight), blaze_numerics_lerpf64(a.y, b.y, weight),
                               blaze_numerics_lerpf64(a.z, b.z, weight), blaze_numerics_lerpf64(a.w, b.w, weight));
}

/*
Summary: normalize BVector4f64 without overflowing its length.
Returns: FALSE for zero or non-finite input, preserving out.
Ownership: out is borrowed for the call.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED boolean blaze_vector4f64_normalize(BVector4f64 vector, BVector4f64 *out) {
  real64      scale;
  real64      length;
  BVector4f64 scaled;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Vector output must not be NULL");

  scale = 0;

  if (!(vector.x >= -REAL64_MAX_VAL && vector.x <= REAL64_MAX_VAL)) {
    return FALSE;
  }

  if (blaze_numerics_fabsf64(vector.x) > scale) {
    scale = blaze_numerics_fabsf64(vector.x);
  }

  if (!(vector.y >= -REAL64_MAX_VAL && vector.y <= REAL64_MAX_VAL)) {
    return FALSE;
  }

  if (blaze_numerics_fabsf64(vector.y) > scale) {
    scale = blaze_numerics_fabsf64(vector.y);
  }

  if (!(vector.z >= -REAL64_MAX_VAL && vector.z <= REAL64_MAX_VAL)) {
    return FALSE;
  }

  if (blaze_numerics_fabsf64(vector.z) > scale) {
    scale = blaze_numerics_fabsf64(vector.z);
  }

  if (!(vector.w >= -REAL64_MAX_VAL && vector.w <= REAL64_MAX_VAL)) {
    return FALSE;
  }

  if (blaze_numerics_fabsf64(vector.w) > scale) {
    scale = blaze_numerics_fabsf64(vector.w);
  }

  if (scale == 0) {
    return FALSE;
  }

  scaled = blaze_vector4f64_make(vector.x / scale, vector.y / scale, vector.z / scale, vector.w / scale);
  length = blaze_numerics_sqrtf64((scaled.x * scaled.x) + (scaled.y * scaled.y) + (scaled.z * scaled.z) + (scaled.w * scaled.w));
  *out   = blaze_vector4f64_make(scaled.x / length, scaled.y / length, scaled.z / length, scaled.w / length);

  return TRUE;
}

/*
Summary: construct a BVector4i8.
*/
static NEXUS_MAYBE_UNUSED BVector4i8 blaze_vector4i8_make(int8 x, int8 y, int8 z, int8 w) {
  BVector4i8 result;

  result.x = x;
  result.y = y;
  result.z = z;
  result.w = w;

  return result;
}

/*
Summary: add BVector4i8 components.
*/
static NEXUS_MAYBE_UNUSED BVector4i8 blaze_vector4i8_add(BVector4i8 a, BVector4i8 b) {
  return blaze_vector4i8_make((int8)((int64)a.x + (int64)b.x), (int8)((int64)a.y + (int64)b.y), (int8)((int64)a.z + (int64)b.z),
                              (int8)((int64)a.w + (int64)b.w));
}

/*
Summary: add BVector4i8 components by a scalar.
*/
static NEXUS_MAYBE_UNUSED BVector4i8 blaze_vector4i8_add_scalar(BVector4i8 a, int8 b) {
  return blaze_vector4i8_make((int8)((int64)a.x + (int64)b), (int8)((int64)a.y + (int64)b), (int8)((int64)a.z + (int64)b),
                              (int8)((int64)a.w + (int64)b));
}

/*
Summary: subtract BVector4i8 components.
*/
static NEXUS_MAYBE_UNUSED BVector4i8 blaze_vector4i8_subtract(BVector4i8 a, BVector4i8 b) {
  return blaze_vector4i8_make((int8)((int64)a.x - (int64)b.x), (int8)((int64)a.y - (int64)b.y), (int8)((int64)a.z - (int64)b.z),
                              (int8)((int64)a.w - (int64)b.w));
}

/*
Summary: subtract BVector4i8 components by a scalar.
*/
static NEXUS_MAYBE_UNUSED BVector4i8 blaze_vector4i8_subtract_scalar(BVector4i8 a, int8 b) {
  return blaze_vector4i8_make((int8)((int64)a.x - (int64)b), (int8)((int64)a.y - (int64)b), (int8)((int64)a.z - (int64)b),
                              (int8)((int64)a.w - (int64)b));
}

/*
Summary: multiply BVector4i8 components.
*/
static NEXUS_MAYBE_UNUSED BVector4i8 blaze_vector4i8_multiply(BVector4i8 a, BVector4i8 b) {
  return blaze_vector4i8_make((int8)((int64)a.x * (int64)b.x), (int8)((int64)a.y * (int64)b.y), (int8)((int64)a.z * (int64)b.z),
                              (int8)((int64)a.w * (int64)b.w));
}

/*
Summary: multiply BVector4i8 components by a scalar.
*/
static NEXUS_MAYBE_UNUSED BVector4i8 blaze_vector4i8_multiply_scalar(BVector4i8 a, int8 b) {
  return blaze_vector4i8_make((int8)((int64)a.x * (int64)b), (int8)((int64)a.y * (int64)b), (int8)((int64)a.z * (int64)b),
                              (int8)((int64)a.w * (int64)b));
}

/*
Summary: divide BVector4i8 components.
Errors: zero divisors and signed MIN / -1 assert.
*/
static NEXUS_MAYBE_UNUSED BVector4i8 blaze_vector4i8_divide(BVector4i8 a, BVector4i8 b) {
  NEXUS_PROGRAM_PRECONDITION(b.x != 0, "Vector division by zero");
  NEXUS_PROGRAM_PRECONDITION(!(a.x == INT8_MIN_VAL && b.x == (int8)-1), "Signed vector division overflow");
  NEXUS_PROGRAM_PRECONDITION(b.y != 0, "Vector division by zero");
  NEXUS_PROGRAM_PRECONDITION(!(a.y == INT8_MIN_VAL && b.y == (int8)-1), "Signed vector division overflow");
  NEXUS_PROGRAM_PRECONDITION(b.z != 0, "Vector division by zero");
  NEXUS_PROGRAM_PRECONDITION(!(a.z == INT8_MIN_VAL && b.z == (int8)-1), "Signed vector division overflow");
  NEXUS_PROGRAM_PRECONDITION(b.w != 0, "Vector division by zero");
  NEXUS_PROGRAM_PRECONDITION(!(a.w == INT8_MIN_VAL && b.w == (int8)-1), "Signed vector division overflow");

  return blaze_vector4i8_make((int8)((int64)a.x / (int64)b.x), (int8)((int64)a.y / (int64)b.y), (int8)((int64)a.z / (int64)b.z),
                              (int8)((int64)a.w / (int64)b.w));
}

/*
Summary: divide BVector4i8 components by a scalar.
Errors: zero divisors and signed MIN / -1 assert.
*/
static NEXUS_MAYBE_UNUSED BVector4i8 blaze_vector4i8_divide_scalar(BVector4i8 a, int8 b) {
  NEXUS_PROGRAM_PRECONDITION(b != 0, "Vector division by zero");
  NEXUS_PROGRAM_PRECONDITION(!(a.x == INT8_MIN_VAL && b == (int8)-1), "Signed vector division overflow");
  NEXUS_PROGRAM_PRECONDITION(!(a.y == INT8_MIN_VAL && b == (int8)-1), "Signed vector division overflow");
  NEXUS_PROGRAM_PRECONDITION(!(a.z == INT8_MIN_VAL && b == (int8)-1), "Signed vector division overflow");
  NEXUS_PROGRAM_PRECONDITION(!(a.w == INT8_MIN_VAL && b == (int8)-1), "Signed vector division overflow");

  return blaze_vector4i8_make((int8)((int64)a.x / (int64)b), (int8)((int64)a.y / (int64)b), (int8)((int64)a.z / (int64)b),
                              (int8)((int64)a.w / (int64)b));
}

/*
Summary: compute the dot product of BVector4i8 values.
*/
static NEXUS_MAYBE_UNUSED int8 blaze_vector4i8_dot(BVector4i8 a, BVector4i8 b) {
  return (int8)(((int64)a.x * (int64)b.x) + ((int64)a.y * (int64)b.y) + ((int64)a.z * (int64)b.z) + ((int64)a.w * (int64)b.w));
}

/*
Summary: compute the Euclidean length of BVector4i8.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_vector4i8_magnitude(BVector4i8 vector) {
  return blaze_numerics_hypotf64(blaze_numerics_hypotf64(blaze_numerics_hypotf64((real64)vector.x, (real64)vector.y), (real64)vector.z),
                                 (real64)vector.w);
}

/*
Summary: compute the squared length of BVector4i8.
*/
static NEXUS_MAYBE_UNUSED int8 blaze_vector4i8_magnitude_squared(BVector4i8 vector) {
  return blaze_vector4i8_dot(vector, vector);
}

/*
Summary: compute the Euclidean distance between BVector4i8 values.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_vector4i8_distance(BVector4i8 a, BVector4i8 b) {
  return blaze_numerics_hypotf64(
      blaze_numerics_hypotf64(blaze_numerics_hypotf64(((real64)a.x - (real64)b.x), ((real64)a.y - (real64)b.y)), ((real64)a.z - (real64)b.z)),
      ((real64)a.w - (real64)b.w));
}

/*
Summary: construct a BVector4i16.
*/
static NEXUS_MAYBE_UNUSED BVector4i16 blaze_vector4i16_make(int16 x, int16 y, int16 z, int16 w) {
  BVector4i16 result;

  result.x = x;
  result.y = y;
  result.z = z;
  result.w = w;

  return result;
}

/*
Summary: add BVector4i16 components.
*/
static NEXUS_MAYBE_UNUSED BVector4i16 blaze_vector4i16_add(BVector4i16 a, BVector4i16 b) {
  return blaze_vector4i16_make((int16)((int64)a.x + (int64)b.x), (int16)((int64)a.y + (int64)b.y), (int16)((int64)a.z + (int64)b.z),
                               (int16)((int64)a.w + (int64)b.w));
}

/*
Summary: add BVector4i16 components by a scalar.
*/
static NEXUS_MAYBE_UNUSED BVector4i16 blaze_vector4i16_add_scalar(BVector4i16 a, int16 b) {
  return blaze_vector4i16_make((int16)((int64)a.x + (int64)b), (int16)((int64)a.y + (int64)b), (int16)((int64)a.z + (int64)b),
                               (int16)((int64)a.w + (int64)b));
}

/*
Summary: subtract BVector4i16 components.
*/
static NEXUS_MAYBE_UNUSED BVector4i16 blaze_vector4i16_subtract(BVector4i16 a, BVector4i16 b) {
  return blaze_vector4i16_make((int16)((int64)a.x - (int64)b.x), (int16)((int64)a.y - (int64)b.y), (int16)((int64)a.z - (int64)b.z),
                               (int16)((int64)a.w - (int64)b.w));
}

/*
Summary: subtract BVector4i16 components by a scalar.
*/
static NEXUS_MAYBE_UNUSED BVector4i16 blaze_vector4i16_subtract_scalar(BVector4i16 a, int16 b) {
  return blaze_vector4i16_make((int16)((int64)a.x - (int64)b), (int16)((int64)a.y - (int64)b), (int16)((int64)a.z - (int64)b),
                               (int16)((int64)a.w - (int64)b));
}

/*
Summary: multiply BVector4i16 components.
*/
static NEXUS_MAYBE_UNUSED BVector4i16 blaze_vector4i16_multiply(BVector4i16 a, BVector4i16 b) {
  return blaze_vector4i16_make((int16)((int64)a.x * (int64)b.x), (int16)((int64)a.y * (int64)b.y), (int16)((int64)a.z * (int64)b.z),
                               (int16)((int64)a.w * (int64)b.w));
}

/*
Summary: multiply BVector4i16 components by a scalar.
*/
static NEXUS_MAYBE_UNUSED BVector4i16 blaze_vector4i16_multiply_scalar(BVector4i16 a, int16 b) {
  return blaze_vector4i16_make((int16)((int64)a.x * (int64)b), (int16)((int64)a.y * (int64)b), (int16)((int64)a.z * (int64)b),
                               (int16)((int64)a.w * (int64)b));
}

/*
Summary: divide BVector4i16 components.
Errors: zero divisors and signed MIN / -1 assert.
*/
static NEXUS_MAYBE_UNUSED BVector4i16 blaze_vector4i16_divide(BVector4i16 a, BVector4i16 b) {
  NEXUS_PROGRAM_PRECONDITION(b.x != 0, "Vector division by zero");
  NEXUS_PROGRAM_PRECONDITION(!(a.x == INT16_MIN_VAL && b.x == (int16)-1), "Signed vector division overflow");
  NEXUS_PROGRAM_PRECONDITION(b.y != 0, "Vector division by zero");
  NEXUS_PROGRAM_PRECONDITION(!(a.y == INT16_MIN_VAL && b.y == (int16)-1), "Signed vector division overflow");
  NEXUS_PROGRAM_PRECONDITION(b.z != 0, "Vector division by zero");
  NEXUS_PROGRAM_PRECONDITION(!(a.z == INT16_MIN_VAL && b.z == (int16)-1), "Signed vector division overflow");
  NEXUS_PROGRAM_PRECONDITION(b.w != 0, "Vector division by zero");
  NEXUS_PROGRAM_PRECONDITION(!(a.w == INT16_MIN_VAL && b.w == (int16)-1), "Signed vector division overflow");

  return blaze_vector4i16_make((int16)((int64)a.x / (int64)b.x), (int16)((int64)a.y / (int64)b.y), (int16)((int64)a.z / (int64)b.z),
                               (int16)((int64)a.w / (int64)b.w));
}

/*
Summary: divide BVector4i16 components by a scalar.
Errors: zero divisors and signed MIN / -1 assert.
*/
static NEXUS_MAYBE_UNUSED BVector4i16 blaze_vector4i16_divide_scalar(BVector4i16 a, int16 b) {
  NEXUS_PROGRAM_PRECONDITION(b != 0, "Vector division by zero");
  NEXUS_PROGRAM_PRECONDITION(!(a.x == INT16_MIN_VAL && b == (int16)-1), "Signed vector division overflow");
  NEXUS_PROGRAM_PRECONDITION(!(a.y == INT16_MIN_VAL && b == (int16)-1), "Signed vector division overflow");
  NEXUS_PROGRAM_PRECONDITION(!(a.z == INT16_MIN_VAL && b == (int16)-1), "Signed vector division overflow");
  NEXUS_PROGRAM_PRECONDITION(!(a.w == INT16_MIN_VAL && b == (int16)-1), "Signed vector division overflow");

  return blaze_vector4i16_make((int16)((int64)a.x / (int64)b), (int16)((int64)a.y / (int64)b), (int16)((int64)a.z / (int64)b),
                               (int16)((int64)a.w / (int64)b));
}

/*
Summary: compute the dot product of BVector4i16 values.
*/
static NEXUS_MAYBE_UNUSED int16 blaze_vector4i16_dot(BVector4i16 a, BVector4i16 b) {
  return (int16)(((int64)a.x * (int64)b.x) + ((int64)a.y * (int64)b.y) + ((int64)a.z * (int64)b.z) + ((int64)a.w * (int64)b.w));
}

/*
Summary: compute the Euclidean length of BVector4i16.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_vector4i16_magnitude(BVector4i16 vector) {
  return blaze_numerics_hypotf64(blaze_numerics_hypotf64(blaze_numerics_hypotf64((real64)vector.x, (real64)vector.y), (real64)vector.z),
                                 (real64)vector.w);
}

/*
Summary: compute the squared length of BVector4i16.
*/
static NEXUS_MAYBE_UNUSED int16 blaze_vector4i16_magnitude_squared(BVector4i16 vector) {
  return blaze_vector4i16_dot(vector, vector);
}

/*
Summary: compute the Euclidean distance between BVector4i16 values.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_vector4i16_distance(BVector4i16 a, BVector4i16 b) {
  return blaze_numerics_hypotf64(
      blaze_numerics_hypotf64(blaze_numerics_hypotf64(((real64)a.x - (real64)b.x), ((real64)a.y - (real64)b.y)), ((real64)a.z - (real64)b.z)),
      ((real64)a.w - (real64)b.w));
}

/*
Summary: construct a BVector4i32.
*/
static NEXUS_MAYBE_UNUSED BVector4i32 blaze_vector4i32_make(int32 x, int32 y, int32 z, int32 w) {
  BVector4i32 result;

  result.x = x;
  result.y = y;
  result.z = z;
  result.w = w;

  return result;
}

/*
Summary: add BVector4i32 components.
*/
static NEXUS_MAYBE_UNUSED BVector4i32 blaze_vector4i32_add(BVector4i32 a, BVector4i32 b) {
  return blaze_vector4i32_make((int32)((int64)a.x + (int64)b.x), (int32)((int64)a.y + (int64)b.y), (int32)((int64)a.z + (int64)b.z),
                               (int32)((int64)a.w + (int64)b.w));
}

/*
Summary: add BVector4i32 components by a scalar.
*/
static NEXUS_MAYBE_UNUSED BVector4i32 blaze_vector4i32_add_scalar(BVector4i32 a, int32 b) {
  return blaze_vector4i32_make((int32)((int64)a.x + (int64)b), (int32)((int64)a.y + (int64)b), (int32)((int64)a.z + (int64)b),
                               (int32)((int64)a.w + (int64)b));
}

/*
Summary: subtract BVector4i32 components.
*/
static NEXUS_MAYBE_UNUSED BVector4i32 blaze_vector4i32_subtract(BVector4i32 a, BVector4i32 b) {
  return blaze_vector4i32_make((int32)((int64)a.x - (int64)b.x), (int32)((int64)a.y - (int64)b.y), (int32)((int64)a.z - (int64)b.z),
                               (int32)((int64)a.w - (int64)b.w));
}

/*
Summary: subtract BVector4i32 components by a scalar.
*/
static NEXUS_MAYBE_UNUSED BVector4i32 blaze_vector4i32_subtract_scalar(BVector4i32 a, int32 b) {
  return blaze_vector4i32_make((int32)((int64)a.x - (int64)b), (int32)((int64)a.y - (int64)b), (int32)((int64)a.z - (int64)b),
                               (int32)((int64)a.w - (int64)b));
}

/*
Summary: multiply BVector4i32 components.
*/
static NEXUS_MAYBE_UNUSED BVector4i32 blaze_vector4i32_multiply(BVector4i32 a, BVector4i32 b) {
  return blaze_vector4i32_make((int32)((int64)a.x * (int64)b.x), (int32)((int64)a.y * (int64)b.y), (int32)((int64)a.z * (int64)b.z),
                               (int32)((int64)a.w * (int64)b.w));
}

/*
Summary: multiply BVector4i32 components by a scalar.
*/
static NEXUS_MAYBE_UNUSED BVector4i32 blaze_vector4i32_multiply_scalar(BVector4i32 a, int32 b) {
  return blaze_vector4i32_make((int32)((int64)a.x * (int64)b), (int32)((int64)a.y * (int64)b), (int32)((int64)a.z * (int64)b),
                               (int32)((int64)a.w * (int64)b));
}

/*
Summary: divide BVector4i32 components.
Errors: zero divisors and signed MIN / -1 assert.
*/
static NEXUS_MAYBE_UNUSED BVector4i32 blaze_vector4i32_divide(BVector4i32 a, BVector4i32 b) {
  NEXUS_PROGRAM_PRECONDITION(b.x != 0, "Vector division by zero");
  NEXUS_PROGRAM_PRECONDITION(!(a.x == INT32_MIN_VAL && b.x == (int32)-1), "Signed vector division overflow");
  NEXUS_PROGRAM_PRECONDITION(b.y != 0, "Vector division by zero");
  NEXUS_PROGRAM_PRECONDITION(!(a.y == INT32_MIN_VAL && b.y == (int32)-1), "Signed vector division overflow");
  NEXUS_PROGRAM_PRECONDITION(b.z != 0, "Vector division by zero");
  NEXUS_PROGRAM_PRECONDITION(!(a.z == INT32_MIN_VAL && b.z == (int32)-1), "Signed vector division overflow");
  NEXUS_PROGRAM_PRECONDITION(b.w != 0, "Vector division by zero");
  NEXUS_PROGRAM_PRECONDITION(!(a.w == INT32_MIN_VAL && b.w == (int32)-1), "Signed vector division overflow");

  return blaze_vector4i32_make((int32)((int64)a.x / (int64)b.x), (int32)((int64)a.y / (int64)b.y), (int32)((int64)a.z / (int64)b.z),
                               (int32)((int64)a.w / (int64)b.w));
}

/*
Summary: divide BVector4i32 components by a scalar.
Errors: zero divisors and signed MIN / -1 assert.
*/
static NEXUS_MAYBE_UNUSED BVector4i32 blaze_vector4i32_divide_scalar(BVector4i32 a, int32 b) {
  NEXUS_PROGRAM_PRECONDITION(b != 0, "Vector division by zero");
  NEXUS_PROGRAM_PRECONDITION(!(a.x == INT32_MIN_VAL && b == (int32)-1), "Signed vector division overflow");
  NEXUS_PROGRAM_PRECONDITION(!(a.y == INT32_MIN_VAL && b == (int32)-1), "Signed vector division overflow");
  NEXUS_PROGRAM_PRECONDITION(!(a.z == INT32_MIN_VAL && b == (int32)-1), "Signed vector division overflow");
  NEXUS_PROGRAM_PRECONDITION(!(a.w == INT32_MIN_VAL && b == (int32)-1), "Signed vector division overflow");

  return blaze_vector4i32_make((int32)((int64)a.x / (int64)b), (int32)((int64)a.y / (int64)b), (int32)((int64)a.z / (int64)b),
                               (int32)((int64)a.w / (int64)b));
}

/*
Summary: compute the dot product of BVector4i32 values.
*/
static NEXUS_MAYBE_UNUSED int32 blaze_vector4i32_dot(BVector4i32 a, BVector4i32 b) {
  return (int32)(((int64)a.x * (int64)b.x) + ((int64)a.y * (int64)b.y) + ((int64)a.z * (int64)b.z) + ((int64)a.w * (int64)b.w));
}

/*
Summary: compute the Euclidean length of BVector4i32.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_vector4i32_magnitude(BVector4i32 vector) {
  return blaze_numerics_hypotf64(blaze_numerics_hypotf64(blaze_numerics_hypotf64((real64)vector.x, (real64)vector.y), (real64)vector.z),
                                 (real64)vector.w);
}

/*
Summary: compute the squared length of BVector4i32.
*/
static NEXUS_MAYBE_UNUSED int32 blaze_vector4i32_magnitude_squared(BVector4i32 vector) {
  return blaze_vector4i32_dot(vector, vector);
}

/*
Summary: compute the Euclidean distance between BVector4i32 values.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_vector4i32_distance(BVector4i32 a, BVector4i32 b) {
  return blaze_numerics_hypotf64(
      blaze_numerics_hypotf64(blaze_numerics_hypotf64(((real64)a.x - (real64)b.x), ((real64)a.y - (real64)b.y)), ((real64)a.z - (real64)b.z)),
      ((real64)a.w - (real64)b.w));
}

/*
Summary: construct a BVector4i64.
*/
static NEXUS_MAYBE_UNUSED BVector4i64 blaze_vector4i64_make(int64 x, int64 y, int64 z, int64 w) {
  BVector4i64 result;

  result.x = x;
  result.y = y;
  result.z = z;
  result.w = w;

  return result;
}

/*
Summary: add BVector4i64 components.
*/
static NEXUS_MAYBE_UNUSED BVector4i64 blaze_vector4i64_add(BVector4i64 a, BVector4i64 b) {
  return blaze_vector4i64_make((a.x + b.x), (a.y + b.y), (a.z + b.z), (a.w + b.w));
}

/*
Summary: add BVector4i64 components by a scalar.
*/
static NEXUS_MAYBE_UNUSED BVector4i64 blaze_vector4i64_add_scalar(BVector4i64 a, int64 b) {
  return blaze_vector4i64_make((a.x + b), (a.y + b), (a.z + b), (a.w + b));
}

/*
Summary: subtract BVector4i64 components.
*/
static NEXUS_MAYBE_UNUSED BVector4i64 blaze_vector4i64_subtract(BVector4i64 a, BVector4i64 b) {
  return blaze_vector4i64_make((a.x - b.x), (a.y - b.y), (a.z - b.z), (a.w - b.w));
}

/*
Summary: subtract BVector4i64 components by a scalar.
*/
static NEXUS_MAYBE_UNUSED BVector4i64 blaze_vector4i64_subtract_scalar(BVector4i64 a, int64 b) {
  return blaze_vector4i64_make((a.x - b), (a.y - b), (a.z - b), (a.w - b));
}

/*
Summary: multiply BVector4i64 components.
*/
static NEXUS_MAYBE_UNUSED BVector4i64 blaze_vector4i64_multiply(BVector4i64 a, BVector4i64 b) {
  return blaze_vector4i64_make((a.x * b.x), (a.y * b.y), (a.z * b.z), (a.w * b.w));
}

/*
Summary: multiply BVector4i64 components by a scalar.
*/
static NEXUS_MAYBE_UNUSED BVector4i64 blaze_vector4i64_multiply_scalar(BVector4i64 a, int64 b) {
  return blaze_vector4i64_make((a.x * b), (a.y * b), (a.z * b), (a.w * b));
}

/*
Summary: divide BVector4i64 components.
Errors: zero divisors and signed MIN / -1 assert.
*/
static NEXUS_MAYBE_UNUSED BVector4i64 blaze_vector4i64_divide(BVector4i64 a, BVector4i64 b) {
  NEXUS_PROGRAM_PRECONDITION(b.x != 0, "Vector division by zero");
  NEXUS_PROGRAM_PRECONDITION(!(a.x == INT64_MIN_VAL && b.x == (int64)-1), "Signed vector division overflow");
  NEXUS_PROGRAM_PRECONDITION(b.y != 0, "Vector division by zero");
  NEXUS_PROGRAM_PRECONDITION(!(a.y == INT64_MIN_VAL && b.y == (int64)-1), "Signed vector division overflow");
  NEXUS_PROGRAM_PRECONDITION(b.z != 0, "Vector division by zero");
  NEXUS_PROGRAM_PRECONDITION(!(a.z == INT64_MIN_VAL && b.z == (int64)-1), "Signed vector division overflow");
  NEXUS_PROGRAM_PRECONDITION(b.w != 0, "Vector division by zero");
  NEXUS_PROGRAM_PRECONDITION(!(a.w == INT64_MIN_VAL && b.w == (int64)-1), "Signed vector division overflow");

  return blaze_vector4i64_make((a.x / b.x), (a.y / b.y), (a.z / b.z), (a.w / b.w));
}

/*
Summary: divide BVector4i64 components by a scalar.
Errors: zero divisors and signed MIN / -1 assert.
*/
static NEXUS_MAYBE_UNUSED BVector4i64 blaze_vector4i64_divide_scalar(BVector4i64 a, int64 b) {
  NEXUS_PROGRAM_PRECONDITION(b != 0, "Vector division by zero");
  NEXUS_PROGRAM_PRECONDITION(!(a.x == INT64_MIN_VAL && b == (int64)-1), "Signed vector division overflow");
  NEXUS_PROGRAM_PRECONDITION(!(a.y == INT64_MIN_VAL && b == (int64)-1), "Signed vector division overflow");
  NEXUS_PROGRAM_PRECONDITION(!(a.z == INT64_MIN_VAL && b == (int64)-1), "Signed vector division overflow");
  NEXUS_PROGRAM_PRECONDITION(!(a.w == INT64_MIN_VAL && b == (int64)-1), "Signed vector division overflow");

  return blaze_vector4i64_make((a.x / b), (a.y / b), (a.z / b), (a.w / b));
}

/*
Summary: compute the dot product of BVector4i64 values.
*/
static NEXUS_MAYBE_UNUSED int64 blaze_vector4i64_dot(BVector4i64 a, BVector4i64 b) {
  return ((a.x * b.x) + (a.y * b.y) + (a.z * b.z) + (a.w * b.w));
}

/*
Summary: compute the Euclidean length of BVector4i64.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_vector4i64_magnitude(BVector4i64 vector) {
  return blaze_numerics_hypotf64(blaze_numerics_hypotf64(blaze_numerics_hypotf64((real64)vector.x, (real64)vector.y), (real64)vector.z),
                                 (real64)vector.w);
}

/*
Summary: compute the squared length of BVector4i64.
*/
static NEXUS_MAYBE_UNUSED int64 blaze_vector4i64_magnitude_squared(BVector4i64 vector) {
  return blaze_vector4i64_dot(vector, vector);
}

/*
Summary: compute the Euclidean distance between BVector4i64 values.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_vector4i64_distance(BVector4i64 a, BVector4i64 b) {
  return blaze_numerics_hypotf64(
      blaze_numerics_hypotf64(blaze_numerics_hypotf64(((real64)a.x - (real64)b.x), ((real64)a.y - (real64)b.y)), ((real64)a.z - (real64)b.z)),
      ((real64)a.w - (real64)b.w));
}

/*
Summary: construct a BVector4u8.
*/
static NEXUS_MAYBE_UNUSED BVector4u8 blaze_vector4u8_make(uint8 x, uint8 y, uint8 z, uint8 w) {
  BVector4u8 result;

  result.x = x;
  result.y = y;
  result.z = z;
  result.w = w;

  return result;
}

/*
Summary: add BVector4u8 components.
*/
static NEXUS_MAYBE_UNUSED BVector4u8 blaze_vector4u8_add(BVector4u8 a, BVector4u8 b) {
  return blaze_vector4u8_make((uint8)((uint64)a.x + (uint64)b.x), (uint8)((uint64)a.y + (uint64)b.y), (uint8)((uint64)a.z + (uint64)b.z),
                              (uint8)((uint64)a.w + (uint64)b.w));
}

/*
Summary: add BVector4u8 components by a scalar.
*/
static NEXUS_MAYBE_UNUSED BVector4u8 blaze_vector4u8_add_scalar(BVector4u8 a, uint8 b) {
  return blaze_vector4u8_make((uint8)((uint64)a.x + (uint64)b), (uint8)((uint64)a.y + (uint64)b), (uint8)((uint64)a.z + (uint64)b),
                              (uint8)((uint64)a.w + (uint64)b));
}

/*
Summary: subtract BVector4u8 components.
*/
static NEXUS_MAYBE_UNUSED BVector4u8 blaze_vector4u8_subtract(BVector4u8 a, BVector4u8 b) {
  return blaze_vector4u8_make((uint8)((uint64)a.x - (uint64)b.x), (uint8)((uint64)a.y - (uint64)b.y), (uint8)((uint64)a.z - (uint64)b.z),
                              (uint8)((uint64)a.w - (uint64)b.w));
}

/*
Summary: subtract BVector4u8 components by a scalar.
*/
static NEXUS_MAYBE_UNUSED BVector4u8 blaze_vector4u8_subtract_scalar(BVector4u8 a, uint8 b) {
  return blaze_vector4u8_make((uint8)((uint64)a.x - (uint64)b), (uint8)((uint64)a.y - (uint64)b), (uint8)((uint64)a.z - (uint64)b),
                              (uint8)((uint64)a.w - (uint64)b));
}

/*
Summary: multiply BVector4u8 components.
*/
static NEXUS_MAYBE_UNUSED BVector4u8 blaze_vector4u8_multiply(BVector4u8 a, BVector4u8 b) {
  return blaze_vector4u8_make((uint8)((uint64)a.x * (uint64)b.x), (uint8)((uint64)a.y * (uint64)b.y), (uint8)((uint64)a.z * (uint64)b.z),
                              (uint8)((uint64)a.w * (uint64)b.w));
}

/*
Summary: multiply BVector4u8 components by a scalar.
*/
static NEXUS_MAYBE_UNUSED BVector4u8 blaze_vector4u8_multiply_scalar(BVector4u8 a, uint8 b) {
  return blaze_vector4u8_make((uint8)((uint64)a.x * (uint64)b), (uint8)((uint64)a.y * (uint64)b), (uint8)((uint64)a.z * (uint64)b),
                              (uint8)((uint64)a.w * (uint64)b));
}

/*
Summary: divide BVector4u8 components.
Errors: zero divisors and signed MIN / -1 assert.
*/
static NEXUS_MAYBE_UNUSED BVector4u8 blaze_vector4u8_divide(BVector4u8 a, BVector4u8 b) {
  NEXUS_PROGRAM_PRECONDITION(b.x != 0, "Vector division by zero");
  NEXUS_PROGRAM_PRECONDITION(b.y != 0, "Vector division by zero");
  NEXUS_PROGRAM_PRECONDITION(b.z != 0, "Vector division by zero");
  NEXUS_PROGRAM_PRECONDITION(b.w != 0, "Vector division by zero");

  return blaze_vector4u8_make((uint8)((uint64)a.x / (uint64)b.x), (uint8)((uint64)a.y / (uint64)b.y), (uint8)((uint64)a.z / (uint64)b.z),
                              (uint8)((uint64)a.w / (uint64)b.w));
}

/*
Summary: divide BVector4u8 components by a scalar.
Errors: zero divisors and signed MIN / -1 assert.
*/
static NEXUS_MAYBE_UNUSED BVector4u8 blaze_vector4u8_divide_scalar(BVector4u8 a, uint8 b) {
  NEXUS_PROGRAM_PRECONDITION(b != 0, "Vector division by zero");

  return blaze_vector4u8_make((uint8)((uint64)a.x / (uint64)b), (uint8)((uint64)a.y / (uint64)b), (uint8)((uint64)a.z / (uint64)b),
                              (uint8)((uint64)a.w / (uint64)b));
}

/*
Summary: compute the dot product of BVector4u8 values.
*/
static NEXUS_MAYBE_UNUSED uint8 blaze_vector4u8_dot(BVector4u8 a, BVector4u8 b) {
  return (uint8)(((uint64)a.x * (uint64)b.x) + ((uint64)a.y * (uint64)b.y) + ((uint64)a.z * (uint64)b.z) + ((uint64)a.w * (uint64)b.w));
}

/*
Summary: compute the Euclidean length of BVector4u8.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_vector4u8_magnitude(BVector4u8 vector) {
  return blaze_numerics_hypotf64(blaze_numerics_hypotf64(blaze_numerics_hypotf64((real64)vector.x, (real64)vector.y), (real64)vector.z),
                                 (real64)vector.w);
}

/*
Summary: compute the squared length of BVector4u8.
*/
static NEXUS_MAYBE_UNUSED uint8 blaze_vector4u8_magnitude_squared(BVector4u8 vector) {
  return blaze_vector4u8_dot(vector, vector);
}

/*
Summary: compute the Euclidean distance between BVector4u8 values.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_vector4u8_distance(BVector4u8 a, BVector4u8 b) {
  return blaze_numerics_hypotf64(
      blaze_numerics_hypotf64(blaze_numerics_hypotf64(((real64)a.x - (real64)b.x), ((real64)a.y - (real64)b.y)), ((real64)a.z - (real64)b.z)),
      ((real64)a.w - (real64)b.w));
}

/*
Summary: construct a BVector4u16.
*/
static NEXUS_MAYBE_UNUSED BVector4u16 blaze_vector4u16_make(uint16 x, uint16 y, uint16 z, uint16 w) {
  BVector4u16 result;

  result.x = x;
  result.y = y;
  result.z = z;
  result.w = w;

  return result;
}

/*
Summary: add BVector4u16 components.
*/
static NEXUS_MAYBE_UNUSED BVector4u16 blaze_vector4u16_add(BVector4u16 a, BVector4u16 b) {
  return blaze_vector4u16_make((uint16)((uint64)a.x + (uint64)b.x), (uint16)((uint64)a.y + (uint64)b.y), (uint16)((uint64)a.z + (uint64)b.z),
                               (uint16)((uint64)a.w + (uint64)b.w));
}

/*
Summary: add BVector4u16 components by a scalar.
*/
static NEXUS_MAYBE_UNUSED BVector4u16 blaze_vector4u16_add_scalar(BVector4u16 a, uint16 b) {
  return blaze_vector4u16_make((uint16)((uint64)a.x + (uint64)b), (uint16)((uint64)a.y + (uint64)b), (uint16)((uint64)a.z + (uint64)b),
                               (uint16)((uint64)a.w + (uint64)b));
}

/*
Summary: subtract BVector4u16 components.
*/
static NEXUS_MAYBE_UNUSED BVector4u16 blaze_vector4u16_subtract(BVector4u16 a, BVector4u16 b) {
  return blaze_vector4u16_make((uint16)((uint64)a.x - (uint64)b.x), (uint16)((uint64)a.y - (uint64)b.y), (uint16)((uint64)a.z - (uint64)b.z),
                               (uint16)((uint64)a.w - (uint64)b.w));
}

/*
Summary: subtract BVector4u16 components by a scalar.
*/
static NEXUS_MAYBE_UNUSED BVector4u16 blaze_vector4u16_subtract_scalar(BVector4u16 a, uint16 b) {
  return blaze_vector4u16_make((uint16)((uint64)a.x - (uint64)b), (uint16)((uint64)a.y - (uint64)b), (uint16)((uint64)a.z - (uint64)b),
                               (uint16)((uint64)a.w - (uint64)b));
}

/*
Summary: multiply BVector4u16 components.
*/
static NEXUS_MAYBE_UNUSED BVector4u16 blaze_vector4u16_multiply(BVector4u16 a, BVector4u16 b) {
  return blaze_vector4u16_make((uint16)((uint64)a.x * (uint64)b.x), (uint16)((uint64)a.y * (uint64)b.y), (uint16)((uint64)a.z * (uint64)b.z),
                               (uint16)((uint64)a.w * (uint64)b.w));
}

/*
Summary: multiply BVector4u16 components by a scalar.
*/
static NEXUS_MAYBE_UNUSED BVector4u16 blaze_vector4u16_multiply_scalar(BVector4u16 a, uint16 b) {
  return blaze_vector4u16_make((uint16)((uint64)a.x * (uint64)b), (uint16)((uint64)a.y * (uint64)b), (uint16)((uint64)a.z * (uint64)b),
                               (uint16)((uint64)a.w * (uint64)b));
}

/*
Summary: divide BVector4u16 components.
Errors: zero divisors and signed MIN / -1 assert.
*/
static NEXUS_MAYBE_UNUSED BVector4u16 blaze_vector4u16_divide(BVector4u16 a, BVector4u16 b) {
  NEXUS_PROGRAM_PRECONDITION(b.x != 0, "Vector division by zero");
  NEXUS_PROGRAM_PRECONDITION(b.y != 0, "Vector division by zero");
  NEXUS_PROGRAM_PRECONDITION(b.z != 0, "Vector division by zero");
  NEXUS_PROGRAM_PRECONDITION(b.w != 0, "Vector division by zero");

  return blaze_vector4u16_make((uint16)((uint64)a.x / (uint64)b.x), (uint16)((uint64)a.y / (uint64)b.y), (uint16)((uint64)a.z / (uint64)b.z),
                               (uint16)((uint64)a.w / (uint64)b.w));
}

/*
Summary: divide BVector4u16 components by a scalar.
Errors: zero divisors and signed MIN / -1 assert.
*/
static NEXUS_MAYBE_UNUSED BVector4u16 blaze_vector4u16_divide_scalar(BVector4u16 a, uint16 b) {
  NEXUS_PROGRAM_PRECONDITION(b != 0, "Vector division by zero");

  return blaze_vector4u16_make((uint16)((uint64)a.x / (uint64)b), (uint16)((uint64)a.y / (uint64)b), (uint16)((uint64)a.z / (uint64)b),
                               (uint16)((uint64)a.w / (uint64)b));
}

/*
Summary: compute the dot product of BVector4u16 values.
*/
static NEXUS_MAYBE_UNUSED uint16 blaze_vector4u16_dot(BVector4u16 a, BVector4u16 b) {
  return (uint16)(((uint64)a.x * (uint64)b.x) + ((uint64)a.y * (uint64)b.y) + ((uint64)a.z * (uint64)b.z) + ((uint64)a.w * (uint64)b.w));
}

/*
Summary: compute the Euclidean length of BVector4u16.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_vector4u16_magnitude(BVector4u16 vector) {
  return blaze_numerics_hypotf64(blaze_numerics_hypotf64(blaze_numerics_hypotf64((real64)vector.x, (real64)vector.y), (real64)vector.z),
                                 (real64)vector.w);
}

/*
Summary: compute the squared length of BVector4u16.
*/
static NEXUS_MAYBE_UNUSED uint16 blaze_vector4u16_magnitude_squared(BVector4u16 vector) {
  return blaze_vector4u16_dot(vector, vector);
}

/*
Summary: compute the Euclidean distance between BVector4u16 values.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_vector4u16_distance(BVector4u16 a, BVector4u16 b) {
  return blaze_numerics_hypotf64(
      blaze_numerics_hypotf64(blaze_numerics_hypotf64(((real64)a.x - (real64)b.x), ((real64)a.y - (real64)b.y)), ((real64)a.z - (real64)b.z)),
      ((real64)a.w - (real64)b.w));
}

/*
Summary: construct a BVector4u32.
*/
static NEXUS_MAYBE_UNUSED BVector4u32 blaze_vector4u32_make(uint32 x, uint32 y, uint32 z, uint32 w) {
  BVector4u32 result;

  result.x = x;
  result.y = y;
  result.z = z;
  result.w = w;

  return result;
}

/*
Summary: add BVector4u32 components.
*/
static NEXUS_MAYBE_UNUSED BVector4u32 blaze_vector4u32_add(BVector4u32 a, BVector4u32 b) {
  return blaze_vector4u32_make((uint32)((uint64)a.x + (uint64)b.x), (uint32)((uint64)a.y + (uint64)b.y), (uint32)((uint64)a.z + (uint64)b.z),
                               (uint32)((uint64)a.w + (uint64)b.w));
}

/*
Summary: add BVector4u32 components by a scalar.
*/
static NEXUS_MAYBE_UNUSED BVector4u32 blaze_vector4u32_add_scalar(BVector4u32 a, uint32 b) {
  return blaze_vector4u32_make((uint32)((uint64)a.x + (uint64)b), (uint32)((uint64)a.y + (uint64)b), (uint32)((uint64)a.z + (uint64)b),
                               (uint32)((uint64)a.w + (uint64)b));
}

/*
Summary: subtract BVector4u32 components.
*/
static NEXUS_MAYBE_UNUSED BVector4u32 blaze_vector4u32_subtract(BVector4u32 a, BVector4u32 b) {
  return blaze_vector4u32_make((uint32)((uint64)a.x - (uint64)b.x), (uint32)((uint64)a.y - (uint64)b.y), (uint32)((uint64)a.z - (uint64)b.z),
                               (uint32)((uint64)a.w - (uint64)b.w));
}

/*
Summary: subtract BVector4u32 components by a scalar.
*/
static NEXUS_MAYBE_UNUSED BVector4u32 blaze_vector4u32_subtract_scalar(BVector4u32 a, uint32 b) {
  return blaze_vector4u32_make((uint32)((uint64)a.x - (uint64)b), (uint32)((uint64)a.y - (uint64)b), (uint32)((uint64)a.z - (uint64)b),
                               (uint32)((uint64)a.w - (uint64)b));
}

/*
Summary: multiply BVector4u32 components.
*/
static NEXUS_MAYBE_UNUSED BVector4u32 blaze_vector4u32_multiply(BVector4u32 a, BVector4u32 b) {
  return blaze_vector4u32_make((uint32)((uint64)a.x * (uint64)b.x), (uint32)((uint64)a.y * (uint64)b.y), (uint32)((uint64)a.z * (uint64)b.z),
                               (uint32)((uint64)a.w * (uint64)b.w));
}

/*
Summary: multiply BVector4u32 components by a scalar.
*/
static NEXUS_MAYBE_UNUSED BVector4u32 blaze_vector4u32_multiply_scalar(BVector4u32 a, uint32 b) {
  return blaze_vector4u32_make((uint32)((uint64)a.x * (uint64)b), (uint32)((uint64)a.y * (uint64)b), (uint32)((uint64)a.z * (uint64)b),
                               (uint32)((uint64)a.w * (uint64)b));
}

/*
Summary: divide BVector4u32 components.
Errors: zero divisors and signed MIN / -1 assert.
*/
static NEXUS_MAYBE_UNUSED BVector4u32 blaze_vector4u32_divide(BVector4u32 a, BVector4u32 b) {
  NEXUS_PROGRAM_PRECONDITION(b.x != 0, "Vector division by zero");
  NEXUS_PROGRAM_PRECONDITION(b.y != 0, "Vector division by zero");
  NEXUS_PROGRAM_PRECONDITION(b.z != 0, "Vector division by zero");
  NEXUS_PROGRAM_PRECONDITION(b.w != 0, "Vector division by zero");

  return blaze_vector4u32_make((uint32)((uint64)a.x / (uint64)b.x), (uint32)((uint64)a.y / (uint64)b.y), (uint32)((uint64)a.z / (uint64)b.z),
                               (uint32)((uint64)a.w / (uint64)b.w));
}

/*
Summary: divide BVector4u32 components by a scalar.
Errors: zero divisors and signed MIN / -1 assert.
*/
static NEXUS_MAYBE_UNUSED BVector4u32 blaze_vector4u32_divide_scalar(BVector4u32 a, uint32 b) {
  NEXUS_PROGRAM_PRECONDITION(b != 0, "Vector division by zero");

  return blaze_vector4u32_make((uint32)((uint64)a.x / (uint64)b), (uint32)((uint64)a.y / (uint64)b), (uint32)((uint64)a.z / (uint64)b),
                               (uint32)((uint64)a.w / (uint64)b));
}

/*
Summary: compute the dot product of BVector4u32 values.
*/
static NEXUS_MAYBE_UNUSED uint32 blaze_vector4u32_dot(BVector4u32 a, BVector4u32 b) {
  return (uint32)(((uint64)a.x * (uint64)b.x) + ((uint64)a.y * (uint64)b.y) + ((uint64)a.z * (uint64)b.z) + ((uint64)a.w * (uint64)b.w));
}

/*
Summary: compute the Euclidean length of BVector4u32.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_vector4u32_magnitude(BVector4u32 vector) {
  return blaze_numerics_hypotf64(blaze_numerics_hypotf64(blaze_numerics_hypotf64((real64)vector.x, (real64)vector.y), (real64)vector.z),
                                 (real64)vector.w);
}

/*
Summary: compute the squared length of BVector4u32.
*/
static NEXUS_MAYBE_UNUSED uint32 blaze_vector4u32_magnitude_squared(BVector4u32 vector) {
  return blaze_vector4u32_dot(vector, vector);
}

/*
Summary: compute the Euclidean distance between BVector4u32 values.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_vector4u32_distance(BVector4u32 a, BVector4u32 b) {
  return blaze_numerics_hypotf64(
      blaze_numerics_hypotf64(blaze_numerics_hypotf64(((real64)a.x - (real64)b.x), ((real64)a.y - (real64)b.y)), ((real64)a.z - (real64)b.z)),
      ((real64)a.w - (real64)b.w));
}

/*
Summary: construct a BVector4u64.
*/
static NEXUS_MAYBE_UNUSED BVector4u64 blaze_vector4u64_make(uint64 x, uint64 y, uint64 z, uint64 w) {
  BVector4u64 result;

  result.x = x;
  result.y = y;
  result.z = z;
  result.w = w;

  return result;
}

/*
Summary: add BVector4u64 components.
*/
static NEXUS_MAYBE_UNUSED BVector4u64 blaze_vector4u64_add(BVector4u64 a, BVector4u64 b) {
  return blaze_vector4u64_make((a.x + b.x), (a.y + b.y), (a.z + b.z), (a.w + b.w));
}

/*
Summary: add BVector4u64 components by a scalar.
*/
static NEXUS_MAYBE_UNUSED BVector4u64 blaze_vector4u64_add_scalar(BVector4u64 a, uint64 b) {
  return blaze_vector4u64_make((a.x + b), (a.y + b), (a.z + b), (a.w + b));
}

/*
Summary: subtract BVector4u64 components.
*/
static NEXUS_MAYBE_UNUSED BVector4u64 blaze_vector4u64_subtract(BVector4u64 a, BVector4u64 b) {
  return blaze_vector4u64_make((a.x - b.x), (a.y - b.y), (a.z - b.z), (a.w - b.w));
}

/*
Summary: subtract BVector4u64 components by a scalar.
*/
static NEXUS_MAYBE_UNUSED BVector4u64 blaze_vector4u64_subtract_scalar(BVector4u64 a, uint64 b) {
  return blaze_vector4u64_make((a.x - b), (a.y - b), (a.z - b), (a.w - b));
}

/*
Summary: multiply BVector4u64 components.
*/
static NEXUS_MAYBE_UNUSED BVector4u64 blaze_vector4u64_multiply(BVector4u64 a, BVector4u64 b) {
  return blaze_vector4u64_make((a.x * b.x), (a.y * b.y), (a.z * b.z), (a.w * b.w));
}

/*
Summary: multiply BVector4u64 components by a scalar.
*/
static NEXUS_MAYBE_UNUSED BVector4u64 blaze_vector4u64_multiply_scalar(BVector4u64 a, uint64 b) {
  return blaze_vector4u64_make((a.x * b), (a.y * b), (a.z * b), (a.w * b));
}

/*
Summary: divide BVector4u64 components.
Errors: zero divisors and signed MIN / -1 assert.
*/
static NEXUS_MAYBE_UNUSED BVector4u64 blaze_vector4u64_divide(BVector4u64 a, BVector4u64 b) {
  NEXUS_PROGRAM_PRECONDITION(b.x != 0, "Vector division by zero");
  NEXUS_PROGRAM_PRECONDITION(b.y != 0, "Vector division by zero");
  NEXUS_PROGRAM_PRECONDITION(b.z != 0, "Vector division by zero");
  NEXUS_PROGRAM_PRECONDITION(b.w != 0, "Vector division by zero");

  return blaze_vector4u64_make((a.x / b.x), (a.y / b.y), (a.z / b.z), (a.w / b.w));
}

/*
Summary: divide BVector4u64 components by a scalar.
Errors: zero divisors and signed MIN / -1 assert.
*/
static NEXUS_MAYBE_UNUSED BVector4u64 blaze_vector4u64_divide_scalar(BVector4u64 a, uint64 b) {
  NEXUS_PROGRAM_PRECONDITION(b != 0, "Vector division by zero");

  return blaze_vector4u64_make((a.x / b), (a.y / b), (a.z / b), (a.w / b));
}

/*
Summary: compute the dot product of BVector4u64 values.
*/
static NEXUS_MAYBE_UNUSED uint64 blaze_vector4u64_dot(BVector4u64 a, BVector4u64 b) {
  return ((a.x * b.x) + (a.y * b.y) + (a.z * b.z) + (a.w * b.w));
}

/*
Summary: compute the Euclidean length of BVector4u64.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_vector4u64_magnitude(BVector4u64 vector) {
  return blaze_numerics_hypotf64(blaze_numerics_hypotf64(blaze_numerics_hypotf64((real64)vector.x, (real64)vector.y), (real64)vector.z),
                                 (real64)vector.w);
}

/*
Summary: compute the squared length of BVector4u64.
*/
static NEXUS_MAYBE_UNUSED uint64 blaze_vector4u64_magnitude_squared(BVector4u64 vector) {
  return blaze_vector4u64_dot(vector, vector);
}

/*
Summary: compute the Euclidean distance between BVector4u64 values.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_vector4u64_distance(BVector4u64 a, BVector4u64 b) {
  return blaze_numerics_hypotf64(
      blaze_numerics_hypotf64(blaze_numerics_hypotf64(((real64)a.x - (real64)b.x), ((real64)a.y - (real64)b.y)), ((real64)a.z - (real64)b.z)),
      ((real64)a.w - (real64)b.w));
}

/*
Summary: negate BVector2f components.
*/
static NEXUS_MAYBE_UNUSED BVector2f blaze_vector2f_negate(BVector2f vector) {
  return blaze_vector2f_make((-vector.x), (-vector.y));
}

/*
Summary: take the componentwise min of BVector2f values.
*/
static NEXUS_MAYBE_UNUSED BVector2f blaze_vector2f_min(BVector2f a, BVector2f b) {
  return blaze_vector2f_make(blaze_numerics_min(a.x, b.x), blaze_numerics_min(a.y, b.y));
}

/*
Summary: take the componentwise max of BVector2f values.
*/
static NEXUS_MAYBE_UNUSED BVector2f blaze_vector2f_max(BVector2f a, BVector2f b) {
  return blaze_vector2f_make(blaze_numerics_max(a.x, b.x), blaze_numerics_max(a.y, b.y));
}

/*
Summary: clamp BVector2f components to their bounds.
Errors: a reversed component bound asserts as in scalar clamp.
*/
static NEXUS_MAYBE_UNUSED BVector2f blaze_vector2f_clamp(BVector2f vector, BVector2f minimum, BVector2f maximum) {
  return blaze_vector2f_make(blaze_numerics_clamp(vector.x, minimum.x, maximum.x), blaze_numerics_clamp(vector.y, minimum.y, maximum.y));
}

/*
Summary: reflect BVector2f about a unit normal.
*/
static NEXUS_MAYBE_UNUSED BVector2f blaze_vector2f_reflect(BVector2f vector, BVector2f unit_normal) {
  return blaze_vector2f_subtract(vector, blaze_vector2f_multiply_scalar(unit_normal, (f_real)2 * blaze_vector2f_dot(vector, unit_normal)));
}

/*
Summary: negate BVector2f32 components.
*/
static NEXUS_MAYBE_UNUSED BVector2f32 blaze_vector2f32_negate(BVector2f32 vector) {
  return blaze_vector2f32_make((-vector.x), (-vector.y));
}

/*
Summary: take the componentwise min of BVector2f32 values.
*/
static NEXUS_MAYBE_UNUSED BVector2f32 blaze_vector2f32_min(BVector2f32 a, BVector2f32 b) {
  return blaze_vector2f32_make(blaze_numerics_minf32(a.x, b.x), blaze_numerics_minf32(a.y, b.y));
}

/*
Summary: take the componentwise max of BVector2f32 values.
*/
static NEXUS_MAYBE_UNUSED BVector2f32 blaze_vector2f32_max(BVector2f32 a, BVector2f32 b) {
  return blaze_vector2f32_make(blaze_numerics_maxf32(a.x, b.x), blaze_numerics_maxf32(a.y, b.y));
}

/*
Summary: clamp BVector2f32 components to their bounds.
Errors: a reversed component bound asserts as in scalar clamp.
*/
static NEXUS_MAYBE_UNUSED BVector2f32 blaze_vector2f32_clamp(BVector2f32 vector, BVector2f32 minimum, BVector2f32 maximum) {
  return blaze_vector2f32_make(blaze_numerics_clampf32(vector.x, minimum.x, maximum.x), blaze_numerics_clampf32(vector.y, minimum.y, maximum.y));
}

/*
Summary: reflect BVector2f32 about a unit normal.
*/
static NEXUS_MAYBE_UNUSED BVector2f32 blaze_vector2f32_reflect(BVector2f32 vector, BVector2f32 unit_normal) {
  return blaze_vector2f32_subtract(vector, blaze_vector2f32_multiply_scalar(unit_normal, (real32)2 * blaze_vector2f32_dot(vector, unit_normal)));
}

/*
Summary: negate BVector2f64 components.
*/
static NEXUS_MAYBE_UNUSED BVector2f64 blaze_vector2f64_negate(BVector2f64 vector) {
  return blaze_vector2f64_make((-vector.x), (-vector.y));
}

/*
Summary: take the componentwise min of BVector2f64 values.
*/
static NEXUS_MAYBE_UNUSED BVector2f64 blaze_vector2f64_min(BVector2f64 a, BVector2f64 b) {
  return blaze_vector2f64_make(blaze_numerics_minf64(a.x, b.x), blaze_numerics_minf64(a.y, b.y));
}

/*
Summary: take the componentwise max of BVector2f64 values.
*/
static NEXUS_MAYBE_UNUSED BVector2f64 blaze_vector2f64_max(BVector2f64 a, BVector2f64 b) {
  return blaze_vector2f64_make(blaze_numerics_maxf64(a.x, b.x), blaze_numerics_maxf64(a.y, b.y));
}

/*
Summary: clamp BVector2f64 components to their bounds.
Errors: a reversed component bound asserts as in scalar clamp.
*/
static NEXUS_MAYBE_UNUSED BVector2f64 blaze_vector2f64_clamp(BVector2f64 vector, BVector2f64 minimum, BVector2f64 maximum) {
  return blaze_vector2f64_make(blaze_numerics_clampf64(vector.x, minimum.x, maximum.x), blaze_numerics_clampf64(vector.y, minimum.y, maximum.y));
}

/*
Summary: reflect BVector2f64 about a unit normal.
*/
static NEXUS_MAYBE_UNUSED BVector2f64 blaze_vector2f64_reflect(BVector2f64 vector, BVector2f64 unit_normal) {
  return blaze_vector2f64_subtract(vector, blaze_vector2f64_multiply_scalar(unit_normal, (real64)2 * blaze_vector2f64_dot(vector, unit_normal)));
}

/*
Summary: negate BVector2i8 components.
Errors: a signed minimum component asserts.
*/
static NEXUS_MAYBE_UNUSED BVector2i8 blaze_vector2i8_negate(BVector2i8 vector) {
  NEXUS_PROGRAM_PRECONDITION(vector.x != INT8_MIN_VAL, "Vector negation must be representable");
  NEXUS_PROGRAM_PRECONDITION(vector.y != INT8_MIN_VAL, "Vector negation must be representable");

  return blaze_vector2i8_make((int8)(-vector.x), (int8)(-vector.y));
}

/*
Summary: take the componentwise min of BVector2i8 values.
*/
static NEXUS_MAYBE_UNUSED BVector2i8 blaze_vector2i8_min(BVector2i8 a, BVector2i8 b) {
  return blaze_vector2i8_make(blaze_numerics_mini8(a.x, b.x), blaze_numerics_mini8(a.y, b.y));
}

/*
Summary: take the componentwise max of BVector2i8 values.
*/
static NEXUS_MAYBE_UNUSED BVector2i8 blaze_vector2i8_max(BVector2i8 a, BVector2i8 b) {
  return blaze_vector2i8_make(blaze_numerics_maxi8(a.x, b.x), blaze_numerics_maxi8(a.y, b.y));
}

/*
Summary: clamp BVector2i8 components to their bounds.
Errors: a reversed component bound asserts as in scalar clamp.
*/
static NEXUS_MAYBE_UNUSED BVector2i8 blaze_vector2i8_clamp(BVector2i8 vector, BVector2i8 minimum, BVector2i8 maximum) {
  return blaze_vector2i8_make(blaze_numerics_clampi8(vector.x, minimum.x, maximum.x), blaze_numerics_clampi8(vector.y, minimum.y, maximum.y));
}

/*
Summary: interpolate integer BVector2i8 components into real64.
Description: 64-bit endpoints may round when converted to real64.
Errors: non-finite weight asserts as in scalar lerp.
*/
static NEXUS_MAYBE_UNUSED BVector2f64 blaze_vector2i8_lerp(BVector2i8 a, BVector2i8 b, real64 weight) {
  return blaze_vector2f64_make(blaze_numerics_lerpi8(a.x, b.x, weight), blaze_numerics_lerpi8(a.y, b.y, weight));
}

/*
Summary: negate BVector2i16 components.
Errors: a signed minimum component asserts.
*/
static NEXUS_MAYBE_UNUSED BVector2i16 blaze_vector2i16_negate(BVector2i16 vector) {
  NEXUS_PROGRAM_PRECONDITION(vector.x != INT16_MIN_VAL, "Vector negation must be representable");
  NEXUS_PROGRAM_PRECONDITION(vector.y != INT16_MIN_VAL, "Vector negation must be representable");

  return blaze_vector2i16_make((int16)(-vector.x), (int16)(-vector.y));
}

/*
Summary: take the componentwise min of BVector2i16 values.
*/
static NEXUS_MAYBE_UNUSED BVector2i16 blaze_vector2i16_min(BVector2i16 a, BVector2i16 b) {
  return blaze_vector2i16_make(blaze_numerics_mini16(a.x, b.x), blaze_numerics_mini16(a.y, b.y));
}

/*
Summary: take the componentwise max of BVector2i16 values.
*/
static NEXUS_MAYBE_UNUSED BVector2i16 blaze_vector2i16_max(BVector2i16 a, BVector2i16 b) {
  return blaze_vector2i16_make(blaze_numerics_maxi16(a.x, b.x), blaze_numerics_maxi16(a.y, b.y));
}

/*
Summary: clamp BVector2i16 components to their bounds.
Errors: a reversed component bound asserts as in scalar clamp.
*/
static NEXUS_MAYBE_UNUSED BVector2i16 blaze_vector2i16_clamp(BVector2i16 vector, BVector2i16 minimum, BVector2i16 maximum) {
  return blaze_vector2i16_make(blaze_numerics_clampi16(vector.x, minimum.x, maximum.x), blaze_numerics_clampi16(vector.y, minimum.y, maximum.y));
}

/*
Summary: interpolate integer BVector2i16 components into real64.
Description: 64-bit endpoints may round when converted to real64.
Errors: non-finite weight asserts as in scalar lerp.
*/
static NEXUS_MAYBE_UNUSED BVector2f64 blaze_vector2i16_lerp(BVector2i16 a, BVector2i16 b, real64 weight) {
  return blaze_vector2f64_make(blaze_numerics_lerpi16(a.x, b.x, weight), blaze_numerics_lerpi16(a.y, b.y, weight));
}

/*
Summary: negate BVector2i32 components.
Errors: a signed minimum component asserts.
*/
static NEXUS_MAYBE_UNUSED BVector2i32 blaze_vector2i32_negate(BVector2i32 vector) {
  NEXUS_PROGRAM_PRECONDITION(vector.x != INT32_MIN_VAL, "Vector negation must be representable");
  NEXUS_PROGRAM_PRECONDITION(vector.y != INT32_MIN_VAL, "Vector negation must be representable");

  return blaze_vector2i32_make((-vector.x), (-vector.y));
}

/*
Summary: take the componentwise min of BVector2i32 values.
*/
static NEXUS_MAYBE_UNUSED BVector2i32 blaze_vector2i32_min(BVector2i32 a, BVector2i32 b) {
  return blaze_vector2i32_make(blaze_numerics_mini32(a.x, b.x), blaze_numerics_mini32(a.y, b.y));
}

/*
Summary: take the componentwise max of BVector2i32 values.
*/
static NEXUS_MAYBE_UNUSED BVector2i32 blaze_vector2i32_max(BVector2i32 a, BVector2i32 b) {
  return blaze_vector2i32_make(blaze_numerics_maxi32(a.x, b.x), blaze_numerics_maxi32(a.y, b.y));
}

/*
Summary: clamp BVector2i32 components to their bounds.
Errors: a reversed component bound asserts as in scalar clamp.
*/
static NEXUS_MAYBE_UNUSED BVector2i32 blaze_vector2i32_clamp(BVector2i32 vector, BVector2i32 minimum, BVector2i32 maximum) {
  return blaze_vector2i32_make(blaze_numerics_clampi32(vector.x, minimum.x, maximum.x), blaze_numerics_clampi32(vector.y, minimum.y, maximum.y));
}

/*
Summary: interpolate integer BVector2i32 components into real64.
Description: 64-bit endpoints may round when converted to real64.
Errors: non-finite weight asserts as in scalar lerp.
*/
static NEXUS_MAYBE_UNUSED BVector2f64 blaze_vector2i32_lerp(BVector2i32 a, BVector2i32 b, real64 weight) {
  return blaze_vector2f64_make(blaze_numerics_lerpi32(a.x, b.x, weight), blaze_numerics_lerpi32(a.y, b.y, weight));
}

/*
Summary: negate BVector2i64 components.
Errors: a signed minimum component asserts.
*/
static NEXUS_MAYBE_UNUSED BVector2i64 blaze_vector2i64_negate(BVector2i64 vector) {
  NEXUS_PROGRAM_PRECONDITION(vector.x != INT64_MIN_VAL, "Vector negation must be representable");
  NEXUS_PROGRAM_PRECONDITION(vector.y != INT64_MIN_VAL, "Vector negation must be representable");

  return blaze_vector2i64_make((-vector.x), (-vector.y));
}

/*
Summary: take the componentwise min of BVector2i64 values.
*/
static NEXUS_MAYBE_UNUSED BVector2i64 blaze_vector2i64_min(BVector2i64 a, BVector2i64 b) {
  return blaze_vector2i64_make(blaze_numerics_mini64(a.x, b.x), blaze_numerics_mini64(a.y, b.y));
}

/*
Summary: take the componentwise max of BVector2i64 values.
*/
static NEXUS_MAYBE_UNUSED BVector2i64 blaze_vector2i64_max(BVector2i64 a, BVector2i64 b) {
  return blaze_vector2i64_make(blaze_numerics_maxi64(a.x, b.x), blaze_numerics_maxi64(a.y, b.y));
}

/*
Summary: clamp BVector2i64 components to their bounds.
Errors: a reversed component bound asserts as in scalar clamp.
*/
static NEXUS_MAYBE_UNUSED BVector2i64 blaze_vector2i64_clamp(BVector2i64 vector, BVector2i64 minimum, BVector2i64 maximum) {
  return blaze_vector2i64_make(blaze_numerics_clampi64(vector.x, minimum.x, maximum.x), blaze_numerics_clampi64(vector.y, minimum.y, maximum.y));
}

/*
Summary: interpolate integer BVector2i64 components into real64.
Description: 64-bit endpoints may round when converted to real64.
Errors: non-finite weight asserts as in scalar lerp.
*/
static NEXUS_MAYBE_UNUSED BVector2f64 blaze_vector2i64_lerp(BVector2i64 a, BVector2i64 b, real64 weight) {
  return blaze_vector2f64_make(blaze_numerics_lerpi64(a.x, b.x, weight), blaze_numerics_lerpi64(a.y, b.y, weight));
}

/*
Summary: take the componentwise min of BVector2u8 values.
*/
static NEXUS_MAYBE_UNUSED BVector2u8 blaze_vector2u8_min(BVector2u8 a, BVector2u8 b) {
  return blaze_vector2u8_make(blaze_numerics_minu8(a.x, b.x), blaze_numerics_minu8(a.y, b.y));
}

/*
Summary: take the componentwise max of BVector2u8 values.
*/
static NEXUS_MAYBE_UNUSED BVector2u8 blaze_vector2u8_max(BVector2u8 a, BVector2u8 b) {
  return blaze_vector2u8_make(blaze_numerics_maxu8(a.x, b.x), blaze_numerics_maxu8(a.y, b.y));
}

/*
Summary: clamp BVector2u8 components to their bounds.
Errors: a reversed component bound asserts as in scalar clamp.
*/
static NEXUS_MAYBE_UNUSED BVector2u8 blaze_vector2u8_clamp(BVector2u8 vector, BVector2u8 minimum, BVector2u8 maximum) {
  return blaze_vector2u8_make(blaze_numerics_clampu8(vector.x, minimum.x, maximum.x), blaze_numerics_clampu8(vector.y, minimum.y, maximum.y));
}

/*
Summary: interpolate integer BVector2u8 components into real64.
Description: 64-bit endpoints may round when converted to real64.
Errors: non-finite weight asserts as in scalar lerp.
*/
static NEXUS_MAYBE_UNUSED BVector2f64 blaze_vector2u8_lerp(BVector2u8 a, BVector2u8 b, real64 weight) {
  return blaze_vector2f64_make(blaze_numerics_lerpu8(a.x, b.x, weight), blaze_numerics_lerpu8(a.y, b.y, weight));
}

/*
Summary: take the componentwise min of BVector2u16 values.
*/
static NEXUS_MAYBE_UNUSED BVector2u16 blaze_vector2u16_min(BVector2u16 a, BVector2u16 b) {
  return blaze_vector2u16_make(blaze_numerics_minu16(a.x, b.x), blaze_numerics_minu16(a.y, b.y));
}

/*
Summary: take the componentwise max of BVector2u16 values.
*/
static NEXUS_MAYBE_UNUSED BVector2u16 blaze_vector2u16_max(BVector2u16 a, BVector2u16 b) {
  return blaze_vector2u16_make(blaze_numerics_maxu16(a.x, b.x), blaze_numerics_maxu16(a.y, b.y));
}

/*
Summary: clamp BVector2u16 components to their bounds.
Errors: a reversed component bound asserts as in scalar clamp.
*/
static NEXUS_MAYBE_UNUSED BVector2u16 blaze_vector2u16_clamp(BVector2u16 vector, BVector2u16 minimum, BVector2u16 maximum) {
  return blaze_vector2u16_make(blaze_numerics_clampu16(vector.x, minimum.x, maximum.x), blaze_numerics_clampu16(vector.y, minimum.y, maximum.y));
}

/*
Summary: interpolate integer BVector2u16 components into real64.
Description: 64-bit endpoints may round when converted to real64.
Errors: non-finite weight asserts as in scalar lerp.
*/
static NEXUS_MAYBE_UNUSED BVector2f64 blaze_vector2u16_lerp(BVector2u16 a, BVector2u16 b, real64 weight) {
  return blaze_vector2f64_make(blaze_numerics_lerpu16(a.x, b.x, weight), blaze_numerics_lerpu16(a.y, b.y, weight));
}

/*
Summary: take the componentwise min of BVector2u32 values.
*/
static NEXUS_MAYBE_UNUSED BVector2u32 blaze_vector2u32_min(BVector2u32 a, BVector2u32 b) {
  return blaze_vector2u32_make(blaze_numerics_minu32(a.x, b.x), blaze_numerics_minu32(a.y, b.y));
}

/*
Summary: take the componentwise max of BVector2u32 values.
*/
static NEXUS_MAYBE_UNUSED BVector2u32 blaze_vector2u32_max(BVector2u32 a, BVector2u32 b) {
  return blaze_vector2u32_make(blaze_numerics_maxu32(a.x, b.x), blaze_numerics_maxu32(a.y, b.y));
}

/*
Summary: clamp BVector2u32 components to their bounds.
Errors: a reversed component bound asserts as in scalar clamp.
*/
static NEXUS_MAYBE_UNUSED BVector2u32 blaze_vector2u32_clamp(BVector2u32 vector, BVector2u32 minimum, BVector2u32 maximum) {
  return blaze_vector2u32_make(blaze_numerics_clampu32(vector.x, minimum.x, maximum.x), blaze_numerics_clampu32(vector.y, minimum.y, maximum.y));
}

/*
Summary: interpolate integer BVector2u32 components into real64.
Description: 64-bit endpoints may round when converted to real64.
Errors: non-finite weight asserts as in scalar lerp.
*/
static NEXUS_MAYBE_UNUSED BVector2f64 blaze_vector2u32_lerp(BVector2u32 a, BVector2u32 b, real64 weight) {
  return blaze_vector2f64_make(blaze_numerics_lerpu32(a.x, b.x, weight), blaze_numerics_lerpu32(a.y, b.y, weight));
}

/*
Summary: take the componentwise min of BVector2u64 values.
*/
static NEXUS_MAYBE_UNUSED BVector2u64 blaze_vector2u64_min(BVector2u64 a, BVector2u64 b) {
  return blaze_vector2u64_make(blaze_numerics_minu64(a.x, b.x), blaze_numerics_minu64(a.y, b.y));
}

/*
Summary: take the componentwise max of BVector2u64 values.
*/
static NEXUS_MAYBE_UNUSED BVector2u64 blaze_vector2u64_max(BVector2u64 a, BVector2u64 b) {
  return blaze_vector2u64_make(blaze_numerics_maxu64(a.x, b.x), blaze_numerics_maxu64(a.y, b.y));
}

/*
Summary: clamp BVector2u64 components to their bounds.
Errors: a reversed component bound asserts as in scalar clamp.
*/
static NEXUS_MAYBE_UNUSED BVector2u64 blaze_vector2u64_clamp(BVector2u64 vector, BVector2u64 minimum, BVector2u64 maximum) {
  return blaze_vector2u64_make(blaze_numerics_clampu64(vector.x, minimum.x, maximum.x), blaze_numerics_clampu64(vector.y, minimum.y, maximum.y));
}

/*
Summary: interpolate integer BVector2u64 components into real64.
Description: 64-bit endpoints may round when converted to real64.
Errors: non-finite weight asserts as in scalar lerp.
*/
static NEXUS_MAYBE_UNUSED BVector2f64 blaze_vector2u64_lerp(BVector2u64 a, BVector2u64 b, real64 weight) {
  return blaze_vector2f64_make(blaze_numerics_lerpu64(a.x, b.x, weight), blaze_numerics_lerpu64(a.y, b.y, weight));
}

/*
Summary: negate BVector3f components.
*/
static NEXUS_MAYBE_UNUSED BVector3f blaze_vector3f_negate(BVector3f vector) {
  return blaze_vector3f_make((-vector.x), (-vector.y), (-vector.z));
}

/*
Summary: take the componentwise min of BVector3f values.
*/
static NEXUS_MAYBE_UNUSED BVector3f blaze_vector3f_min(BVector3f a, BVector3f b) {
  return blaze_vector3f_make(blaze_numerics_min(a.x, b.x), blaze_numerics_min(a.y, b.y), blaze_numerics_min(a.z, b.z));
}

/*
Summary: take the componentwise max of BVector3f values.
*/
static NEXUS_MAYBE_UNUSED BVector3f blaze_vector3f_max(BVector3f a, BVector3f b) {
  return blaze_vector3f_make(blaze_numerics_max(a.x, b.x), blaze_numerics_max(a.y, b.y), blaze_numerics_max(a.z, b.z));
}

/*
Summary: clamp BVector3f components to their bounds.
Errors: a reversed component bound asserts as in scalar clamp.
*/
static NEXUS_MAYBE_UNUSED BVector3f blaze_vector3f_clamp(BVector3f vector, BVector3f minimum, BVector3f maximum) {
  return blaze_vector3f_make(blaze_numerics_clamp(vector.x, minimum.x, maximum.x), blaze_numerics_clamp(vector.y, minimum.y, maximum.y),
                             blaze_numerics_clamp(vector.z, minimum.z, maximum.z));
}

/*
Summary: reflect BVector3f about a unit normal.
*/
static NEXUS_MAYBE_UNUSED BVector3f blaze_vector3f_reflect(BVector3f vector, BVector3f unit_normal) {
  return blaze_vector3f_subtract(vector, blaze_vector3f_multiply_scalar(unit_normal, (f_real)2 * blaze_vector3f_dot(vector, unit_normal)));
}

/*
Summary: negate BVector3f32 components.
*/
static NEXUS_MAYBE_UNUSED BVector3f32 blaze_vector3f32_negate(BVector3f32 vector) {
  return blaze_vector3f32_make((-vector.x), (-vector.y), (-vector.z));
}

/*
Summary: take the componentwise min of BVector3f32 values.
*/
static NEXUS_MAYBE_UNUSED BVector3f32 blaze_vector3f32_min(BVector3f32 a, BVector3f32 b) {
  return blaze_vector3f32_make(blaze_numerics_minf32(a.x, b.x), blaze_numerics_minf32(a.y, b.y), blaze_numerics_minf32(a.z, b.z));
}

/*
Summary: take the componentwise max of BVector3f32 values.
*/
static NEXUS_MAYBE_UNUSED BVector3f32 blaze_vector3f32_max(BVector3f32 a, BVector3f32 b) {
  return blaze_vector3f32_make(blaze_numerics_maxf32(a.x, b.x), blaze_numerics_maxf32(a.y, b.y), blaze_numerics_maxf32(a.z, b.z));
}

/*
Summary: clamp BVector3f32 components to their bounds.
Errors: a reversed component bound asserts as in scalar clamp.
*/
static NEXUS_MAYBE_UNUSED BVector3f32 blaze_vector3f32_clamp(BVector3f32 vector, BVector3f32 minimum, BVector3f32 maximum) {
  return blaze_vector3f32_make(blaze_numerics_clampf32(vector.x, minimum.x, maximum.x), blaze_numerics_clampf32(vector.y, minimum.y, maximum.y),
                               blaze_numerics_clampf32(vector.z, minimum.z, maximum.z));
}

/*
Summary: reflect BVector3f32 about a unit normal.
*/
static NEXUS_MAYBE_UNUSED BVector3f32 blaze_vector3f32_reflect(BVector3f32 vector, BVector3f32 unit_normal) {
  return blaze_vector3f32_subtract(vector, blaze_vector3f32_multiply_scalar(unit_normal, (real32)2 * blaze_vector3f32_dot(vector, unit_normal)));
}

/*
Summary: negate BVector3f64 components.
*/
static NEXUS_MAYBE_UNUSED BVector3f64 blaze_vector3f64_negate(BVector3f64 vector) {
  return blaze_vector3f64_make((-vector.x), (-vector.y), (-vector.z));
}

/*
Summary: take the componentwise min of BVector3f64 values.
*/
static NEXUS_MAYBE_UNUSED BVector3f64 blaze_vector3f64_min(BVector3f64 a, BVector3f64 b) {
  return blaze_vector3f64_make(blaze_numerics_minf64(a.x, b.x), blaze_numerics_minf64(a.y, b.y), blaze_numerics_minf64(a.z, b.z));
}

/*
Summary: take the componentwise max of BVector3f64 values.
*/
static NEXUS_MAYBE_UNUSED BVector3f64 blaze_vector3f64_max(BVector3f64 a, BVector3f64 b) {
  return blaze_vector3f64_make(blaze_numerics_maxf64(a.x, b.x), blaze_numerics_maxf64(a.y, b.y), blaze_numerics_maxf64(a.z, b.z));
}

/*
Summary: clamp BVector3f64 components to their bounds.
Errors: a reversed component bound asserts as in scalar clamp.
*/
static NEXUS_MAYBE_UNUSED BVector3f64 blaze_vector3f64_clamp(BVector3f64 vector, BVector3f64 minimum, BVector3f64 maximum) {
  return blaze_vector3f64_make(blaze_numerics_clampf64(vector.x, minimum.x, maximum.x), blaze_numerics_clampf64(vector.y, minimum.y, maximum.y),
                               blaze_numerics_clampf64(vector.z, minimum.z, maximum.z));
}

/*
Summary: reflect BVector3f64 about a unit normal.
*/
static NEXUS_MAYBE_UNUSED BVector3f64 blaze_vector3f64_reflect(BVector3f64 vector, BVector3f64 unit_normal) {
  return blaze_vector3f64_subtract(vector, blaze_vector3f64_multiply_scalar(unit_normal, (real64)2 * blaze_vector3f64_dot(vector, unit_normal)));
}

/*
Summary: negate BVector3i8 components.
Errors: a signed minimum component asserts.
*/
static NEXUS_MAYBE_UNUSED BVector3i8 blaze_vector3i8_negate(BVector3i8 vector) {
  NEXUS_PROGRAM_PRECONDITION(vector.x != INT8_MIN_VAL, "Vector negation must be representable");
  NEXUS_PROGRAM_PRECONDITION(vector.y != INT8_MIN_VAL, "Vector negation must be representable");
  NEXUS_PROGRAM_PRECONDITION(vector.z != INT8_MIN_VAL, "Vector negation must be representable");

  return blaze_vector3i8_make((int8)(-vector.x), (int8)(-vector.y), (int8)(-vector.z));
}

/*
Summary: take the componentwise min of BVector3i8 values.
*/
static NEXUS_MAYBE_UNUSED BVector3i8 blaze_vector3i8_min(BVector3i8 a, BVector3i8 b) {
  return blaze_vector3i8_make(blaze_numerics_mini8(a.x, b.x), blaze_numerics_mini8(a.y, b.y), blaze_numerics_mini8(a.z, b.z));
}

/*
Summary: take the componentwise max of BVector3i8 values.
*/
static NEXUS_MAYBE_UNUSED BVector3i8 blaze_vector3i8_max(BVector3i8 a, BVector3i8 b) {
  return blaze_vector3i8_make(blaze_numerics_maxi8(a.x, b.x), blaze_numerics_maxi8(a.y, b.y), blaze_numerics_maxi8(a.z, b.z));
}

/*
Summary: clamp BVector3i8 components to their bounds.
Errors: a reversed component bound asserts as in scalar clamp.
*/
static NEXUS_MAYBE_UNUSED BVector3i8 blaze_vector3i8_clamp(BVector3i8 vector, BVector3i8 minimum, BVector3i8 maximum) {
  return blaze_vector3i8_make(blaze_numerics_clampi8(vector.x, minimum.x, maximum.x), blaze_numerics_clampi8(vector.y, minimum.y, maximum.y),
                              blaze_numerics_clampi8(vector.z, minimum.z, maximum.z));
}

/*
Summary: interpolate integer BVector3i8 components into real64.
Description: 64-bit endpoints may round when converted to real64.
Errors: non-finite weight asserts as in scalar lerp.
*/
static NEXUS_MAYBE_UNUSED BVector3f64 blaze_vector3i8_lerp(BVector3i8 a, BVector3i8 b, real64 weight) {
  return blaze_vector3f64_make(blaze_numerics_lerpi8(a.x, b.x, weight), blaze_numerics_lerpi8(a.y, b.y, weight),
                               blaze_numerics_lerpi8(a.z, b.z, weight));
}

/*
Summary: negate BVector3i16 components.
Errors: a signed minimum component asserts.
*/
static NEXUS_MAYBE_UNUSED BVector3i16 blaze_vector3i16_negate(BVector3i16 vector) {
  NEXUS_PROGRAM_PRECONDITION(vector.x != INT16_MIN_VAL, "Vector negation must be representable");
  NEXUS_PROGRAM_PRECONDITION(vector.y != INT16_MIN_VAL, "Vector negation must be representable");
  NEXUS_PROGRAM_PRECONDITION(vector.z != INT16_MIN_VAL, "Vector negation must be representable");

  return blaze_vector3i16_make((int16)(-vector.x), (int16)(-vector.y), (int16)(-vector.z));
}

/*
Summary: take the componentwise min of BVector3i16 values.
*/
static NEXUS_MAYBE_UNUSED BVector3i16 blaze_vector3i16_min(BVector3i16 a, BVector3i16 b) {
  return blaze_vector3i16_make(blaze_numerics_mini16(a.x, b.x), blaze_numerics_mini16(a.y, b.y), blaze_numerics_mini16(a.z, b.z));
}

/*
Summary: take the componentwise max of BVector3i16 values.
*/
static NEXUS_MAYBE_UNUSED BVector3i16 blaze_vector3i16_max(BVector3i16 a, BVector3i16 b) {
  return blaze_vector3i16_make(blaze_numerics_maxi16(a.x, b.x), blaze_numerics_maxi16(a.y, b.y), blaze_numerics_maxi16(a.z, b.z));
}

/*
Summary: clamp BVector3i16 components to their bounds.
Errors: a reversed component bound asserts as in scalar clamp.
*/
static NEXUS_MAYBE_UNUSED BVector3i16 blaze_vector3i16_clamp(BVector3i16 vector, BVector3i16 minimum, BVector3i16 maximum) {
  return blaze_vector3i16_make(blaze_numerics_clampi16(vector.x, minimum.x, maximum.x), blaze_numerics_clampi16(vector.y, minimum.y, maximum.y),
                               blaze_numerics_clampi16(vector.z, minimum.z, maximum.z));
}

/*
Summary: interpolate integer BVector3i16 components into real64.
Description: 64-bit endpoints may round when converted to real64.
Errors: non-finite weight asserts as in scalar lerp.
*/
static NEXUS_MAYBE_UNUSED BVector3f64 blaze_vector3i16_lerp(BVector3i16 a, BVector3i16 b, real64 weight) {
  return blaze_vector3f64_make(blaze_numerics_lerpi16(a.x, b.x, weight), blaze_numerics_lerpi16(a.y, b.y, weight),
                               blaze_numerics_lerpi16(a.z, b.z, weight));
}

/*
Summary: negate BVector3i32 components.
Errors: a signed minimum component asserts.
*/
static NEXUS_MAYBE_UNUSED BVector3i32 blaze_vector3i32_negate(BVector3i32 vector) {
  NEXUS_PROGRAM_PRECONDITION(vector.x != INT32_MIN_VAL, "Vector negation must be representable");
  NEXUS_PROGRAM_PRECONDITION(vector.y != INT32_MIN_VAL, "Vector negation must be representable");
  NEXUS_PROGRAM_PRECONDITION(vector.z != INT32_MIN_VAL, "Vector negation must be representable");

  return blaze_vector3i32_make((-vector.x), (-vector.y), (-vector.z));
}

/*
Summary: take the componentwise min of BVector3i32 values.
*/
static NEXUS_MAYBE_UNUSED BVector3i32 blaze_vector3i32_min(BVector3i32 a, BVector3i32 b) {
  return blaze_vector3i32_make(blaze_numerics_mini32(a.x, b.x), blaze_numerics_mini32(a.y, b.y), blaze_numerics_mini32(a.z, b.z));
}

/*
Summary: take the componentwise max of BVector3i32 values.
*/
static NEXUS_MAYBE_UNUSED BVector3i32 blaze_vector3i32_max(BVector3i32 a, BVector3i32 b) {
  return blaze_vector3i32_make(blaze_numerics_maxi32(a.x, b.x), blaze_numerics_maxi32(a.y, b.y), blaze_numerics_maxi32(a.z, b.z));
}

/*
Summary: clamp BVector3i32 components to their bounds.
Errors: a reversed component bound asserts as in scalar clamp.
*/
static NEXUS_MAYBE_UNUSED BVector3i32 blaze_vector3i32_clamp(BVector3i32 vector, BVector3i32 minimum, BVector3i32 maximum) {
  return blaze_vector3i32_make(blaze_numerics_clampi32(vector.x, minimum.x, maximum.x), blaze_numerics_clampi32(vector.y, minimum.y, maximum.y),
                               blaze_numerics_clampi32(vector.z, minimum.z, maximum.z));
}

/*
Summary: interpolate integer BVector3i32 components into real64.
Description: 64-bit endpoints may round when converted to real64.
Errors: non-finite weight asserts as in scalar lerp.
*/
static NEXUS_MAYBE_UNUSED BVector3f64 blaze_vector3i32_lerp(BVector3i32 a, BVector3i32 b, real64 weight) {
  return blaze_vector3f64_make(blaze_numerics_lerpi32(a.x, b.x, weight), blaze_numerics_lerpi32(a.y, b.y, weight),
                               blaze_numerics_lerpi32(a.z, b.z, weight));
}

/*
Summary: negate BVector3i64 components.
Errors: a signed minimum component asserts.
*/
static NEXUS_MAYBE_UNUSED BVector3i64 blaze_vector3i64_negate(BVector3i64 vector) {
  NEXUS_PROGRAM_PRECONDITION(vector.x != INT64_MIN_VAL, "Vector negation must be representable");
  NEXUS_PROGRAM_PRECONDITION(vector.y != INT64_MIN_VAL, "Vector negation must be representable");
  NEXUS_PROGRAM_PRECONDITION(vector.z != INT64_MIN_VAL, "Vector negation must be representable");

  return blaze_vector3i64_make((-vector.x), (-vector.y), (-vector.z));
}

/*
Summary: take the componentwise min of BVector3i64 values.
*/
static NEXUS_MAYBE_UNUSED BVector3i64 blaze_vector3i64_min(BVector3i64 a, BVector3i64 b) {
  return blaze_vector3i64_make(blaze_numerics_mini64(a.x, b.x), blaze_numerics_mini64(a.y, b.y), blaze_numerics_mini64(a.z, b.z));
}

/*
Summary: take the componentwise max of BVector3i64 values.
*/
static NEXUS_MAYBE_UNUSED BVector3i64 blaze_vector3i64_max(BVector3i64 a, BVector3i64 b) {
  return blaze_vector3i64_make(blaze_numerics_maxi64(a.x, b.x), blaze_numerics_maxi64(a.y, b.y), blaze_numerics_maxi64(a.z, b.z));
}

/*
Summary: clamp BVector3i64 components to their bounds.
Errors: a reversed component bound asserts as in scalar clamp.
*/
static NEXUS_MAYBE_UNUSED BVector3i64 blaze_vector3i64_clamp(BVector3i64 vector, BVector3i64 minimum, BVector3i64 maximum) {
  return blaze_vector3i64_make(blaze_numerics_clampi64(vector.x, minimum.x, maximum.x), blaze_numerics_clampi64(vector.y, minimum.y, maximum.y),
                               blaze_numerics_clampi64(vector.z, minimum.z, maximum.z));
}

/*
Summary: interpolate integer BVector3i64 components into real64.
Description: 64-bit endpoints may round when converted to real64.
Errors: non-finite weight asserts as in scalar lerp.
*/
static NEXUS_MAYBE_UNUSED BVector3f64 blaze_vector3i64_lerp(BVector3i64 a, BVector3i64 b, real64 weight) {
  return blaze_vector3f64_make(blaze_numerics_lerpi64(a.x, b.x, weight), blaze_numerics_lerpi64(a.y, b.y, weight),
                               blaze_numerics_lerpi64(a.z, b.z, weight));
}

/*
Summary: take the componentwise min of BVector3u8 values.
*/
static NEXUS_MAYBE_UNUSED BVector3u8 blaze_vector3u8_min(BVector3u8 a, BVector3u8 b) {
  return blaze_vector3u8_make(blaze_numerics_minu8(a.x, b.x), blaze_numerics_minu8(a.y, b.y), blaze_numerics_minu8(a.z, b.z));
}

/*
Summary: take the componentwise max of BVector3u8 values.
*/
static NEXUS_MAYBE_UNUSED BVector3u8 blaze_vector3u8_max(BVector3u8 a, BVector3u8 b) {
  return blaze_vector3u8_make(blaze_numerics_maxu8(a.x, b.x), blaze_numerics_maxu8(a.y, b.y), blaze_numerics_maxu8(a.z, b.z));
}

/*
Summary: clamp BVector3u8 components to their bounds.
Errors: a reversed component bound asserts as in scalar clamp.
*/
static NEXUS_MAYBE_UNUSED BVector3u8 blaze_vector3u8_clamp(BVector3u8 vector, BVector3u8 minimum, BVector3u8 maximum) {
  return blaze_vector3u8_make(blaze_numerics_clampu8(vector.x, minimum.x, maximum.x), blaze_numerics_clampu8(vector.y, minimum.y, maximum.y),
                              blaze_numerics_clampu8(vector.z, minimum.z, maximum.z));
}

/*
Summary: interpolate integer BVector3u8 components into real64.
Description: 64-bit endpoints may round when converted to real64.
Errors: non-finite weight asserts as in scalar lerp.
*/
static NEXUS_MAYBE_UNUSED BVector3f64 blaze_vector3u8_lerp(BVector3u8 a, BVector3u8 b, real64 weight) {
  return blaze_vector3f64_make(blaze_numerics_lerpu8(a.x, b.x, weight), blaze_numerics_lerpu8(a.y, b.y, weight),
                               blaze_numerics_lerpu8(a.z, b.z, weight));
}

/*
Summary: take the componentwise min of BVector3u16 values.
*/
static NEXUS_MAYBE_UNUSED BVector3u16 blaze_vector3u16_min(BVector3u16 a, BVector3u16 b) {
  return blaze_vector3u16_make(blaze_numerics_minu16(a.x, b.x), blaze_numerics_minu16(a.y, b.y), blaze_numerics_minu16(a.z, b.z));
}

/*
Summary: take the componentwise max of BVector3u16 values.
*/
static NEXUS_MAYBE_UNUSED BVector3u16 blaze_vector3u16_max(BVector3u16 a, BVector3u16 b) {
  return blaze_vector3u16_make(blaze_numerics_maxu16(a.x, b.x), blaze_numerics_maxu16(a.y, b.y), blaze_numerics_maxu16(a.z, b.z));
}

/*
Summary: clamp BVector3u16 components to their bounds.
Errors: a reversed component bound asserts as in scalar clamp.
*/
static NEXUS_MAYBE_UNUSED BVector3u16 blaze_vector3u16_clamp(BVector3u16 vector, BVector3u16 minimum, BVector3u16 maximum) {
  return blaze_vector3u16_make(blaze_numerics_clampu16(vector.x, minimum.x, maximum.x), blaze_numerics_clampu16(vector.y, minimum.y, maximum.y),
                               blaze_numerics_clampu16(vector.z, minimum.z, maximum.z));
}

/*
Summary: interpolate integer BVector3u16 components into real64.
Description: 64-bit endpoints may round when converted to real64.
Errors: non-finite weight asserts as in scalar lerp.
*/
static NEXUS_MAYBE_UNUSED BVector3f64 blaze_vector3u16_lerp(BVector3u16 a, BVector3u16 b, real64 weight) {
  return blaze_vector3f64_make(blaze_numerics_lerpu16(a.x, b.x, weight), blaze_numerics_lerpu16(a.y, b.y, weight),
                               blaze_numerics_lerpu16(a.z, b.z, weight));
}

/*
Summary: take the componentwise min of BVector3u32 values.
*/
static NEXUS_MAYBE_UNUSED BVector3u32 blaze_vector3u32_min(BVector3u32 a, BVector3u32 b) {
  return blaze_vector3u32_make(blaze_numerics_minu32(a.x, b.x), blaze_numerics_minu32(a.y, b.y), blaze_numerics_minu32(a.z, b.z));
}

/*
Summary: take the componentwise max of BVector3u32 values.
*/
static NEXUS_MAYBE_UNUSED BVector3u32 blaze_vector3u32_max(BVector3u32 a, BVector3u32 b) {
  return blaze_vector3u32_make(blaze_numerics_maxu32(a.x, b.x), blaze_numerics_maxu32(a.y, b.y), blaze_numerics_maxu32(a.z, b.z));
}

/*
Summary: clamp BVector3u32 components to their bounds.
Errors: a reversed component bound asserts as in scalar clamp.
*/
static NEXUS_MAYBE_UNUSED BVector3u32 blaze_vector3u32_clamp(BVector3u32 vector, BVector3u32 minimum, BVector3u32 maximum) {
  return blaze_vector3u32_make(blaze_numerics_clampu32(vector.x, minimum.x, maximum.x), blaze_numerics_clampu32(vector.y, minimum.y, maximum.y),
                               blaze_numerics_clampu32(vector.z, minimum.z, maximum.z));
}

/*
Summary: interpolate integer BVector3u32 components into real64.
Description: 64-bit endpoints may round when converted to real64.
Errors: non-finite weight asserts as in scalar lerp.
*/
static NEXUS_MAYBE_UNUSED BVector3f64 blaze_vector3u32_lerp(BVector3u32 a, BVector3u32 b, real64 weight) {
  return blaze_vector3f64_make(blaze_numerics_lerpu32(a.x, b.x, weight), blaze_numerics_lerpu32(a.y, b.y, weight),
                               blaze_numerics_lerpu32(a.z, b.z, weight));
}

/*
Summary: take the componentwise min of BVector3u64 values.
*/
static NEXUS_MAYBE_UNUSED BVector3u64 blaze_vector3u64_min(BVector3u64 a, BVector3u64 b) {
  return blaze_vector3u64_make(blaze_numerics_minu64(a.x, b.x), blaze_numerics_minu64(a.y, b.y), blaze_numerics_minu64(a.z, b.z));
}

/*
Summary: take the componentwise max of BVector3u64 values.
*/
static NEXUS_MAYBE_UNUSED BVector3u64 blaze_vector3u64_max(BVector3u64 a, BVector3u64 b) {
  return blaze_vector3u64_make(blaze_numerics_maxu64(a.x, b.x), blaze_numerics_maxu64(a.y, b.y), blaze_numerics_maxu64(a.z, b.z));
}

/*
Summary: clamp BVector3u64 components to their bounds.
Errors: a reversed component bound asserts as in scalar clamp.
*/
static NEXUS_MAYBE_UNUSED BVector3u64 blaze_vector3u64_clamp(BVector3u64 vector, BVector3u64 minimum, BVector3u64 maximum) {
  return blaze_vector3u64_make(blaze_numerics_clampu64(vector.x, minimum.x, maximum.x), blaze_numerics_clampu64(vector.y, minimum.y, maximum.y),
                               blaze_numerics_clampu64(vector.z, minimum.z, maximum.z));
}

/*
Summary: interpolate integer BVector3u64 components into real64.
Description: 64-bit endpoints may round when converted to real64.
Errors: non-finite weight asserts as in scalar lerp.
*/
static NEXUS_MAYBE_UNUSED BVector3f64 blaze_vector3u64_lerp(BVector3u64 a, BVector3u64 b, real64 weight) {
  return blaze_vector3f64_make(blaze_numerics_lerpu64(a.x, b.x, weight), blaze_numerics_lerpu64(a.y, b.y, weight),
                               blaze_numerics_lerpu64(a.z, b.z, weight));
}

/*
Summary: negate BVector4f components.
*/
static NEXUS_MAYBE_UNUSED BVector4f blaze_vector4f_negate(BVector4f vector) {
  return blaze_vector4f_make((-vector.x), (-vector.y), (-vector.z), (-vector.w));
}

/*
Summary: take the componentwise min of BVector4f values.
*/
static NEXUS_MAYBE_UNUSED BVector4f blaze_vector4f_min(BVector4f a, BVector4f b) {
  return blaze_vector4f_make(blaze_numerics_min(a.x, b.x), blaze_numerics_min(a.y, b.y), blaze_numerics_min(a.z, b.z), blaze_numerics_min(a.w, b.w));
}

/*
Summary: take the componentwise max of BVector4f values.
*/
static NEXUS_MAYBE_UNUSED BVector4f blaze_vector4f_max(BVector4f a, BVector4f b) {
  return blaze_vector4f_make(blaze_numerics_max(a.x, b.x), blaze_numerics_max(a.y, b.y), blaze_numerics_max(a.z, b.z), blaze_numerics_max(a.w, b.w));
}

/*
Summary: clamp BVector4f components to their bounds.
Errors: a reversed component bound asserts as in scalar clamp.
*/
static NEXUS_MAYBE_UNUSED BVector4f blaze_vector4f_clamp(BVector4f vector, BVector4f minimum, BVector4f maximum) {
  return blaze_vector4f_make(blaze_numerics_clamp(vector.x, minimum.x, maximum.x), blaze_numerics_clamp(vector.y, minimum.y, maximum.y),
                             blaze_numerics_clamp(vector.z, minimum.z, maximum.z), blaze_numerics_clamp(vector.w, minimum.w, maximum.w));
}

/*
Summary: reflect BVector4f about a unit normal.
*/
static NEXUS_MAYBE_UNUSED BVector4f blaze_vector4f_reflect(BVector4f vector, BVector4f unit_normal) {
  return blaze_vector4f_subtract(vector, blaze_vector4f_multiply_scalar(unit_normal, (f_real)2 * blaze_vector4f_dot(vector, unit_normal)));
}

/*
Summary: negate BVector4f32 components.
*/
static NEXUS_MAYBE_UNUSED BVector4f32 blaze_vector4f32_negate(BVector4f32 vector) {
  return blaze_vector4f32_make((-vector.x), (-vector.y), (-vector.z), (-vector.w));
}

/*
Summary: take the componentwise min of BVector4f32 values.
*/
static NEXUS_MAYBE_UNUSED BVector4f32 blaze_vector4f32_min(BVector4f32 a, BVector4f32 b) {
  return blaze_vector4f32_make(blaze_numerics_minf32(a.x, b.x), blaze_numerics_minf32(a.y, b.y), blaze_numerics_minf32(a.z, b.z),
                               blaze_numerics_minf32(a.w, b.w));
}

/*
Summary: take the componentwise max of BVector4f32 values.
*/
static NEXUS_MAYBE_UNUSED BVector4f32 blaze_vector4f32_max(BVector4f32 a, BVector4f32 b) {
  return blaze_vector4f32_make(blaze_numerics_maxf32(a.x, b.x), blaze_numerics_maxf32(a.y, b.y), blaze_numerics_maxf32(a.z, b.z),
                               blaze_numerics_maxf32(a.w, b.w));
}

/*
Summary: clamp BVector4f32 components to their bounds.
Errors: a reversed component bound asserts as in scalar clamp.
*/
static NEXUS_MAYBE_UNUSED BVector4f32 blaze_vector4f32_clamp(BVector4f32 vector, BVector4f32 minimum, BVector4f32 maximum) {
  return blaze_vector4f32_make(blaze_numerics_clampf32(vector.x, minimum.x, maximum.x), blaze_numerics_clampf32(vector.y, minimum.y, maximum.y),
                               blaze_numerics_clampf32(vector.z, minimum.z, maximum.z), blaze_numerics_clampf32(vector.w, minimum.w, maximum.w));
}

/*
Summary: reflect BVector4f32 about a unit normal.
*/
static NEXUS_MAYBE_UNUSED BVector4f32 blaze_vector4f32_reflect(BVector4f32 vector, BVector4f32 unit_normal) {
  return blaze_vector4f32_subtract(vector, blaze_vector4f32_multiply_scalar(unit_normal, (real32)2 * blaze_vector4f32_dot(vector, unit_normal)));
}

/*
Summary: negate BVector4f64 components.
*/
static NEXUS_MAYBE_UNUSED BVector4f64 blaze_vector4f64_negate(BVector4f64 vector) {
  return blaze_vector4f64_make((-vector.x), (-vector.y), (-vector.z), (-vector.w));
}

/*
Summary: take the componentwise min of BVector4f64 values.
*/
static NEXUS_MAYBE_UNUSED BVector4f64 blaze_vector4f64_min(BVector4f64 a, BVector4f64 b) {
  return blaze_vector4f64_make(blaze_numerics_minf64(a.x, b.x), blaze_numerics_minf64(a.y, b.y), blaze_numerics_minf64(a.z, b.z),
                               blaze_numerics_minf64(a.w, b.w));
}

/*
Summary: take the componentwise max of BVector4f64 values.
*/
static NEXUS_MAYBE_UNUSED BVector4f64 blaze_vector4f64_max(BVector4f64 a, BVector4f64 b) {
  return blaze_vector4f64_make(blaze_numerics_maxf64(a.x, b.x), blaze_numerics_maxf64(a.y, b.y), blaze_numerics_maxf64(a.z, b.z),
                               blaze_numerics_maxf64(a.w, b.w));
}

/*
Summary: clamp BVector4f64 components to their bounds.
Errors: a reversed component bound asserts as in scalar clamp.
*/
static NEXUS_MAYBE_UNUSED BVector4f64 blaze_vector4f64_clamp(BVector4f64 vector, BVector4f64 minimum, BVector4f64 maximum) {
  return blaze_vector4f64_make(blaze_numerics_clampf64(vector.x, minimum.x, maximum.x), blaze_numerics_clampf64(vector.y, minimum.y, maximum.y),
                               blaze_numerics_clampf64(vector.z, minimum.z, maximum.z), blaze_numerics_clampf64(vector.w, minimum.w, maximum.w));
}

/*
Summary: reflect BVector4f64 about a unit normal.
*/
static NEXUS_MAYBE_UNUSED BVector4f64 blaze_vector4f64_reflect(BVector4f64 vector, BVector4f64 unit_normal) {
  return blaze_vector4f64_subtract(vector, blaze_vector4f64_multiply_scalar(unit_normal, (real64)2 * blaze_vector4f64_dot(vector, unit_normal)));
}

/*
Summary: negate BVector4i8 components.
Errors: a signed minimum component asserts.
*/
static NEXUS_MAYBE_UNUSED BVector4i8 blaze_vector4i8_negate(BVector4i8 vector) {
  NEXUS_PROGRAM_PRECONDITION(vector.x != INT8_MIN_VAL, "Vector negation must be representable");
  NEXUS_PROGRAM_PRECONDITION(vector.y != INT8_MIN_VAL, "Vector negation must be representable");
  NEXUS_PROGRAM_PRECONDITION(vector.z != INT8_MIN_VAL, "Vector negation must be representable");
  NEXUS_PROGRAM_PRECONDITION(vector.w != INT8_MIN_VAL, "Vector negation must be representable");

  return blaze_vector4i8_make((int8)(-vector.x), (int8)(-vector.y), (int8)(-vector.z), (int8)(-vector.w));
}

/*
Summary: take the componentwise min of BVector4i8 values.
*/
static NEXUS_MAYBE_UNUSED BVector4i8 blaze_vector4i8_min(BVector4i8 a, BVector4i8 b) {
  return blaze_vector4i8_make(blaze_numerics_mini8(a.x, b.x), blaze_numerics_mini8(a.y, b.y), blaze_numerics_mini8(a.z, b.z),
                              blaze_numerics_mini8(a.w, b.w));
}

/*
Summary: take the componentwise max of BVector4i8 values.
*/
static NEXUS_MAYBE_UNUSED BVector4i8 blaze_vector4i8_max(BVector4i8 a, BVector4i8 b) {
  return blaze_vector4i8_make(blaze_numerics_maxi8(a.x, b.x), blaze_numerics_maxi8(a.y, b.y), blaze_numerics_maxi8(a.z, b.z),
                              blaze_numerics_maxi8(a.w, b.w));
}

/*
Summary: clamp BVector4i8 components to their bounds.
Errors: a reversed component bound asserts as in scalar clamp.
*/
static NEXUS_MAYBE_UNUSED BVector4i8 blaze_vector4i8_clamp(BVector4i8 vector, BVector4i8 minimum, BVector4i8 maximum) {
  return blaze_vector4i8_make(blaze_numerics_clampi8(vector.x, minimum.x, maximum.x), blaze_numerics_clampi8(vector.y, minimum.y, maximum.y),
                              blaze_numerics_clampi8(vector.z, minimum.z, maximum.z), blaze_numerics_clampi8(vector.w, minimum.w, maximum.w));
}

/*
Summary: interpolate integer BVector4i8 components into real64.
Description: 64-bit endpoints may round when converted to real64.
Errors: non-finite weight asserts as in scalar lerp.
*/
static NEXUS_MAYBE_UNUSED BVector4f64 blaze_vector4i8_lerp(BVector4i8 a, BVector4i8 b, real64 weight) {
  return blaze_vector4f64_make(blaze_numerics_lerpi8(a.x, b.x, weight), blaze_numerics_lerpi8(a.y, b.y, weight),
                               blaze_numerics_lerpi8(a.z, b.z, weight), blaze_numerics_lerpi8(a.w, b.w, weight));
}

/*
Summary: negate BVector4i16 components.
Errors: a signed minimum component asserts.
*/
static NEXUS_MAYBE_UNUSED BVector4i16 blaze_vector4i16_negate(BVector4i16 vector) {
  NEXUS_PROGRAM_PRECONDITION(vector.x != INT16_MIN_VAL, "Vector negation must be representable");
  NEXUS_PROGRAM_PRECONDITION(vector.y != INT16_MIN_VAL, "Vector negation must be representable");
  NEXUS_PROGRAM_PRECONDITION(vector.z != INT16_MIN_VAL, "Vector negation must be representable");
  NEXUS_PROGRAM_PRECONDITION(vector.w != INT16_MIN_VAL, "Vector negation must be representable");

  return blaze_vector4i16_make((int16)(-vector.x), (int16)(-vector.y), (int16)(-vector.z), (int16)(-vector.w));
}

/*
Summary: take the componentwise min of BVector4i16 values.
*/
static NEXUS_MAYBE_UNUSED BVector4i16 blaze_vector4i16_min(BVector4i16 a, BVector4i16 b) {
  return blaze_vector4i16_make(blaze_numerics_mini16(a.x, b.x), blaze_numerics_mini16(a.y, b.y), blaze_numerics_mini16(a.z, b.z),
                               blaze_numerics_mini16(a.w, b.w));
}

/*
Summary: take the componentwise max of BVector4i16 values.
*/
static NEXUS_MAYBE_UNUSED BVector4i16 blaze_vector4i16_max(BVector4i16 a, BVector4i16 b) {
  return blaze_vector4i16_make(blaze_numerics_maxi16(a.x, b.x), blaze_numerics_maxi16(a.y, b.y), blaze_numerics_maxi16(a.z, b.z),
                               blaze_numerics_maxi16(a.w, b.w));
}

/*
Summary: clamp BVector4i16 components to their bounds.
Errors: a reversed component bound asserts as in scalar clamp.
*/
static NEXUS_MAYBE_UNUSED BVector4i16 blaze_vector4i16_clamp(BVector4i16 vector, BVector4i16 minimum, BVector4i16 maximum) {
  return blaze_vector4i16_make(blaze_numerics_clampi16(vector.x, minimum.x, maximum.x), blaze_numerics_clampi16(vector.y, minimum.y, maximum.y),
                               blaze_numerics_clampi16(vector.z, minimum.z, maximum.z), blaze_numerics_clampi16(vector.w, minimum.w, maximum.w));
}

/*
Summary: interpolate integer BVector4i16 components into real64.
Description: 64-bit endpoints may round when converted to real64.
Errors: non-finite weight asserts as in scalar lerp.
*/
static NEXUS_MAYBE_UNUSED BVector4f64 blaze_vector4i16_lerp(BVector4i16 a, BVector4i16 b, real64 weight) {
  return blaze_vector4f64_make(blaze_numerics_lerpi16(a.x, b.x, weight), blaze_numerics_lerpi16(a.y, b.y, weight),
                               blaze_numerics_lerpi16(a.z, b.z, weight), blaze_numerics_lerpi16(a.w, b.w, weight));
}

/*
Summary: negate BVector4i32 components.
Errors: a signed minimum component asserts.
*/
static NEXUS_MAYBE_UNUSED BVector4i32 blaze_vector4i32_negate(BVector4i32 vector) {
  NEXUS_PROGRAM_PRECONDITION(vector.x != INT32_MIN_VAL, "Vector negation must be representable");
  NEXUS_PROGRAM_PRECONDITION(vector.y != INT32_MIN_VAL, "Vector negation must be representable");
  NEXUS_PROGRAM_PRECONDITION(vector.z != INT32_MIN_VAL, "Vector negation must be representable");
  NEXUS_PROGRAM_PRECONDITION(vector.w != INT32_MIN_VAL, "Vector negation must be representable");

  return blaze_vector4i32_make((-vector.x), (-vector.y), (-vector.z), (-vector.w));
}

/*
Summary: take the componentwise min of BVector4i32 values.
*/
static NEXUS_MAYBE_UNUSED BVector4i32 blaze_vector4i32_min(BVector4i32 a, BVector4i32 b) {
  return blaze_vector4i32_make(blaze_numerics_mini32(a.x, b.x), blaze_numerics_mini32(a.y, b.y), blaze_numerics_mini32(a.z, b.z),
                               blaze_numerics_mini32(a.w, b.w));
}

/*
Summary: take the componentwise max of BVector4i32 values.
*/
static NEXUS_MAYBE_UNUSED BVector4i32 blaze_vector4i32_max(BVector4i32 a, BVector4i32 b) {
  return blaze_vector4i32_make(blaze_numerics_maxi32(a.x, b.x), blaze_numerics_maxi32(a.y, b.y), blaze_numerics_maxi32(a.z, b.z),
                               blaze_numerics_maxi32(a.w, b.w));
}

/*
Summary: clamp BVector4i32 components to their bounds.
Errors: a reversed component bound asserts as in scalar clamp.
*/
static NEXUS_MAYBE_UNUSED BVector4i32 blaze_vector4i32_clamp(BVector4i32 vector, BVector4i32 minimum, BVector4i32 maximum) {
  return blaze_vector4i32_make(blaze_numerics_clampi32(vector.x, minimum.x, maximum.x), blaze_numerics_clampi32(vector.y, minimum.y, maximum.y),
                               blaze_numerics_clampi32(vector.z, minimum.z, maximum.z), blaze_numerics_clampi32(vector.w, minimum.w, maximum.w));
}

/*
Summary: interpolate integer BVector4i32 components into real64.
Description: 64-bit endpoints may round when converted to real64.
Errors: non-finite weight asserts as in scalar lerp.
*/
static NEXUS_MAYBE_UNUSED BVector4f64 blaze_vector4i32_lerp(BVector4i32 a, BVector4i32 b, real64 weight) {
  return blaze_vector4f64_make(blaze_numerics_lerpi32(a.x, b.x, weight), blaze_numerics_lerpi32(a.y, b.y, weight),
                               blaze_numerics_lerpi32(a.z, b.z, weight), blaze_numerics_lerpi32(a.w, b.w, weight));
}

/*
Summary: negate BVector4i64 components.
Errors: a signed minimum component asserts.
*/
static NEXUS_MAYBE_UNUSED BVector4i64 blaze_vector4i64_negate(BVector4i64 vector) {
  NEXUS_PROGRAM_PRECONDITION(vector.x != INT64_MIN_VAL, "Vector negation must be representable");
  NEXUS_PROGRAM_PRECONDITION(vector.y != INT64_MIN_VAL, "Vector negation must be representable");
  NEXUS_PROGRAM_PRECONDITION(vector.z != INT64_MIN_VAL, "Vector negation must be representable");
  NEXUS_PROGRAM_PRECONDITION(vector.w != INT64_MIN_VAL, "Vector negation must be representable");

  return blaze_vector4i64_make((-vector.x), (-vector.y), (-vector.z), (-vector.w));
}

/*
Summary: take the componentwise min of BVector4i64 values.
*/
static NEXUS_MAYBE_UNUSED BVector4i64 blaze_vector4i64_min(BVector4i64 a, BVector4i64 b) {
  return blaze_vector4i64_make(blaze_numerics_mini64(a.x, b.x), blaze_numerics_mini64(a.y, b.y), blaze_numerics_mini64(a.z, b.z),
                               blaze_numerics_mini64(a.w, b.w));
}

/*
Summary: take the componentwise max of BVector4i64 values.
*/
static NEXUS_MAYBE_UNUSED BVector4i64 blaze_vector4i64_max(BVector4i64 a, BVector4i64 b) {
  return blaze_vector4i64_make(blaze_numerics_maxi64(a.x, b.x), blaze_numerics_maxi64(a.y, b.y), blaze_numerics_maxi64(a.z, b.z),
                               blaze_numerics_maxi64(a.w, b.w));
}

/*
Summary: clamp BVector4i64 components to their bounds.
Errors: a reversed component bound asserts as in scalar clamp.
*/
static NEXUS_MAYBE_UNUSED BVector4i64 blaze_vector4i64_clamp(BVector4i64 vector, BVector4i64 minimum, BVector4i64 maximum) {
  return blaze_vector4i64_make(blaze_numerics_clampi64(vector.x, minimum.x, maximum.x), blaze_numerics_clampi64(vector.y, minimum.y, maximum.y),
                               blaze_numerics_clampi64(vector.z, minimum.z, maximum.z), blaze_numerics_clampi64(vector.w, minimum.w, maximum.w));
}

/*
Summary: interpolate integer BVector4i64 components into real64.
Description: 64-bit endpoints may round when converted to real64.
Errors: non-finite weight asserts as in scalar lerp.
*/
static NEXUS_MAYBE_UNUSED BVector4f64 blaze_vector4i64_lerp(BVector4i64 a, BVector4i64 b, real64 weight) {
  return blaze_vector4f64_make(blaze_numerics_lerpi64(a.x, b.x, weight), blaze_numerics_lerpi64(a.y, b.y, weight),
                               blaze_numerics_lerpi64(a.z, b.z, weight), blaze_numerics_lerpi64(a.w, b.w, weight));
}

/*
Summary: take the componentwise min of BVector4u8 values.
*/
static NEXUS_MAYBE_UNUSED BVector4u8 blaze_vector4u8_min(BVector4u8 a, BVector4u8 b) {
  return blaze_vector4u8_make(blaze_numerics_minu8(a.x, b.x), blaze_numerics_minu8(a.y, b.y), blaze_numerics_minu8(a.z, b.z),
                              blaze_numerics_minu8(a.w, b.w));
}

/*
Summary: take the componentwise max of BVector4u8 values.
*/
static NEXUS_MAYBE_UNUSED BVector4u8 blaze_vector4u8_max(BVector4u8 a, BVector4u8 b) {
  return blaze_vector4u8_make(blaze_numerics_maxu8(a.x, b.x), blaze_numerics_maxu8(a.y, b.y), blaze_numerics_maxu8(a.z, b.z),
                              blaze_numerics_maxu8(a.w, b.w));
}

/*
Summary: clamp BVector4u8 components to their bounds.
Errors: a reversed component bound asserts as in scalar clamp.
*/
static NEXUS_MAYBE_UNUSED BVector4u8 blaze_vector4u8_clamp(BVector4u8 vector, BVector4u8 minimum, BVector4u8 maximum) {
  return blaze_vector4u8_make(blaze_numerics_clampu8(vector.x, minimum.x, maximum.x), blaze_numerics_clampu8(vector.y, minimum.y, maximum.y),
                              blaze_numerics_clampu8(vector.z, minimum.z, maximum.z), blaze_numerics_clampu8(vector.w, minimum.w, maximum.w));
}

/*
Summary: interpolate integer BVector4u8 components into real64.
Description: 64-bit endpoints may round when converted to real64.
Errors: non-finite weight asserts as in scalar lerp.
*/
static NEXUS_MAYBE_UNUSED BVector4f64 blaze_vector4u8_lerp(BVector4u8 a, BVector4u8 b, real64 weight) {
  return blaze_vector4f64_make(blaze_numerics_lerpu8(a.x, b.x, weight), blaze_numerics_lerpu8(a.y, b.y, weight),
                               blaze_numerics_lerpu8(a.z, b.z, weight), blaze_numerics_lerpu8(a.w, b.w, weight));
}

/*
Summary: take the componentwise min of BVector4u16 values.
*/
static NEXUS_MAYBE_UNUSED BVector4u16 blaze_vector4u16_min(BVector4u16 a, BVector4u16 b) {
  return blaze_vector4u16_make(blaze_numerics_minu16(a.x, b.x), blaze_numerics_minu16(a.y, b.y), blaze_numerics_minu16(a.z, b.z),
                               blaze_numerics_minu16(a.w, b.w));
}

/*
Summary: take the componentwise max of BVector4u16 values.
*/
static NEXUS_MAYBE_UNUSED BVector4u16 blaze_vector4u16_max(BVector4u16 a, BVector4u16 b) {
  return blaze_vector4u16_make(blaze_numerics_maxu16(a.x, b.x), blaze_numerics_maxu16(a.y, b.y), blaze_numerics_maxu16(a.z, b.z),
                               blaze_numerics_maxu16(a.w, b.w));
}

/*
Summary: clamp BVector4u16 components to their bounds.
Errors: a reversed component bound asserts as in scalar clamp.
*/
static NEXUS_MAYBE_UNUSED BVector4u16 blaze_vector4u16_clamp(BVector4u16 vector, BVector4u16 minimum, BVector4u16 maximum) {
  return blaze_vector4u16_make(blaze_numerics_clampu16(vector.x, minimum.x, maximum.x), blaze_numerics_clampu16(vector.y, minimum.y, maximum.y),
                               blaze_numerics_clampu16(vector.z, minimum.z, maximum.z), blaze_numerics_clampu16(vector.w, minimum.w, maximum.w));
}

/*
Summary: interpolate integer BVector4u16 components into real64.
Description: 64-bit endpoints may round when converted to real64.
Errors: non-finite weight asserts as in scalar lerp.
*/
static NEXUS_MAYBE_UNUSED BVector4f64 blaze_vector4u16_lerp(BVector4u16 a, BVector4u16 b, real64 weight) {
  return blaze_vector4f64_make(blaze_numerics_lerpu16(a.x, b.x, weight), blaze_numerics_lerpu16(a.y, b.y, weight),
                               blaze_numerics_lerpu16(a.z, b.z, weight), blaze_numerics_lerpu16(a.w, b.w, weight));
}

/*
Summary: take the componentwise min of BVector4u32 values.
*/
static NEXUS_MAYBE_UNUSED BVector4u32 blaze_vector4u32_min(BVector4u32 a, BVector4u32 b) {
  return blaze_vector4u32_make(blaze_numerics_minu32(a.x, b.x), blaze_numerics_minu32(a.y, b.y), blaze_numerics_minu32(a.z, b.z),
                               blaze_numerics_minu32(a.w, b.w));
}

/*
Summary: take the componentwise max of BVector4u32 values.
*/
static NEXUS_MAYBE_UNUSED BVector4u32 blaze_vector4u32_max(BVector4u32 a, BVector4u32 b) {
  return blaze_vector4u32_make(blaze_numerics_maxu32(a.x, b.x), blaze_numerics_maxu32(a.y, b.y), blaze_numerics_maxu32(a.z, b.z),
                               blaze_numerics_maxu32(a.w, b.w));
}

/*
Summary: clamp BVector4u32 components to their bounds.
Errors: a reversed component bound asserts as in scalar clamp.
*/
static NEXUS_MAYBE_UNUSED BVector4u32 blaze_vector4u32_clamp(BVector4u32 vector, BVector4u32 minimum, BVector4u32 maximum) {
  return blaze_vector4u32_make(blaze_numerics_clampu32(vector.x, minimum.x, maximum.x), blaze_numerics_clampu32(vector.y, minimum.y, maximum.y),
                               blaze_numerics_clampu32(vector.z, minimum.z, maximum.z), blaze_numerics_clampu32(vector.w, minimum.w, maximum.w));
}

/*
Summary: interpolate integer BVector4u32 components into real64.
Description: 64-bit endpoints may round when converted to real64.
Errors: non-finite weight asserts as in scalar lerp.
*/
static NEXUS_MAYBE_UNUSED BVector4f64 blaze_vector4u32_lerp(BVector4u32 a, BVector4u32 b, real64 weight) {
  return blaze_vector4f64_make(blaze_numerics_lerpu32(a.x, b.x, weight), blaze_numerics_lerpu32(a.y, b.y, weight),
                               blaze_numerics_lerpu32(a.z, b.z, weight), blaze_numerics_lerpu32(a.w, b.w, weight));
}

/*
Summary: take the componentwise min of BVector4u64 values.
*/
static NEXUS_MAYBE_UNUSED BVector4u64 blaze_vector4u64_min(BVector4u64 a, BVector4u64 b) {
  return blaze_vector4u64_make(blaze_numerics_minu64(a.x, b.x), blaze_numerics_minu64(a.y, b.y), blaze_numerics_minu64(a.z, b.z),
                               blaze_numerics_minu64(a.w, b.w));
}

/*
Summary: take the componentwise max of BVector4u64 values.
*/
static NEXUS_MAYBE_UNUSED BVector4u64 blaze_vector4u64_max(BVector4u64 a, BVector4u64 b) {
  return blaze_vector4u64_make(blaze_numerics_maxu64(a.x, b.x), blaze_numerics_maxu64(a.y, b.y), blaze_numerics_maxu64(a.z, b.z),
                               blaze_numerics_maxu64(a.w, b.w));
}

/*
Summary: clamp BVector4u64 components to their bounds.
Errors: a reversed component bound asserts as in scalar clamp.
*/
static NEXUS_MAYBE_UNUSED BVector4u64 blaze_vector4u64_clamp(BVector4u64 vector, BVector4u64 minimum, BVector4u64 maximum) {
  return blaze_vector4u64_make(blaze_numerics_clampu64(vector.x, minimum.x, maximum.x), blaze_numerics_clampu64(vector.y, minimum.y, maximum.y),
                               blaze_numerics_clampu64(vector.z, minimum.z, maximum.z), blaze_numerics_clampu64(vector.w, minimum.w, maximum.w));
}

/*
Summary: interpolate integer BVector4u64 components into real64.
Description: 64-bit endpoints may round when converted to real64.
Errors: non-finite weight asserts as in scalar lerp.
*/
static NEXUS_MAYBE_UNUSED BVector4f64 blaze_vector4u64_lerp(BVector4u64 a, BVector4u64 b, real64 weight) {
  return blaze_vector4f64_make(blaze_numerics_lerpu64(a.x, b.x, weight), blaze_numerics_lerpu64(a.y, b.y, weight),
                               blaze_numerics_lerpu64(a.z, b.z, weight), blaze_numerics_lerpu64(a.w, b.w, weight));
}

/* -------------------------------------------------------------------------- */
/* FIXED SQUARE MATRICES                                                       */
/* -------------------------------------------------------------------------- */

/*
Summary: row-major square matrices acting on column vectors.
Description:
  elements[row][column] stores one scalar. multiply(a,b) applies b first.
  Every pointer is borrowed for the call; outputs may alias inputs.
  Arithmetic and determinant intermediates must be representable for
  signed components; unsigned arithmetic is modulo the component width.
  Floating formulas follow component precision and can overflow or lose
  accuracy through cancellation. Solves use partial pivoting separately.
  All operations use bounded stack storage and perform no allocation.
Errors: NULL input or output pointers assert.
*/
/*
Summary: BMatrix2 values with the selected component type.
*/
#define B_MATRIX2(component_type, label)                                                                                                             \
  typedef struct BMatrix2##label {                                                                                                                   \
    component_type elements[2][2];                                                                                                                   \
  } BMatrix2##label;

B_MATRIX2(real32, f32)
B_MATRIX2(real64, f64)
B_MATRIX2(int8, i8)
B_MATRIX2(int16, i16)
B_MATRIX2(int32, i32)
B_MATRIX2(int64, i64)
B_MATRIX2(uint8, u8)
B_MATRIX2(uint16, u16)
B_MATRIX2(uint32, u32)
B_MATRIX2(uint64, u64)

#undef B_MATRIX2

#if NEXUS_FLOAT_DOUBLE_PRECISION
typedef BMatrix2f64 BMatrix2f;
#else
typedef BMatrix2f32 BMatrix2f;
#endif

/*
Summary: construct the zero BMatrix2f.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2f_zero_make(BMatrix2f *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 0;
  out->elements[0][1] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 0;
}

/*
Summary: construct the identity BMatrix2f.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2f_identity_make(BMatrix2f *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 1;
  out->elements[0][1] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 1;
}

/*
Summary: add BMatrix2f values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2f_add(const BMatrix2f *a, const BMatrix2f *b, BMatrix2f *out) {
  BMatrix2f result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = ((f_real)a->elements[0][0] + (f_real)b->elements[0][0]);
  result.elements[0][1] = ((f_real)a->elements[0][1] + (f_real)b->elements[0][1]);
  result.elements[1][0] = ((f_real)a->elements[1][0] + (f_real)b->elements[1][0]);
  result.elements[1][1] = ((f_real)a->elements[1][1] + (f_real)b->elements[1][1]);

  *out = result;
}

/*
Summary: subtract BMatrix2f values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2f_subtract(const BMatrix2f *a, const BMatrix2f *b, BMatrix2f *out) {
  BMatrix2f result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = ((f_real)a->elements[0][0] - (f_real)b->elements[0][0]);
  result.elements[0][1] = ((f_real)a->elements[0][1] - (f_real)b->elements[0][1]);
  result.elements[1][0] = ((f_real)a->elements[1][0] - (f_real)b->elements[1][0]);
  result.elements[1][1] = ((f_real)a->elements[1][1] - (f_real)b->elements[1][1]);

  *out = result;
}

/*
Summary: multiply scalar BMatrix2f values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2f_multiply_scalar(const BMatrix2f *a, f_real scalar, BMatrix2f *out) {
  BMatrix2f result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = ((f_real)a->elements[0][0] * scalar);
  result.elements[0][1] = ((f_real)a->elements[0][1] * scalar);
  result.elements[1][0] = ((f_real)a->elements[1][0] * scalar);
  result.elements[1][1] = ((f_real)a->elements[1][1] * scalar);

  *out = result;
}

/*
Summary: multiply BMatrix2f values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2f_multiply(const BMatrix2f *a, const BMatrix2f *b, BMatrix2f *out) {
  BMatrix2f result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (((f_real)a->elements[0][0] * (f_real)b->elements[0][0]) + ((f_real)a->elements[0][1] * (f_real)b->elements[1][0]));
  result.elements[0][1] = (((f_real)a->elements[0][0] * (f_real)b->elements[0][1]) + ((f_real)a->elements[0][1] * (f_real)b->elements[1][1]));
  result.elements[1][0] = (((f_real)a->elements[1][0] * (f_real)b->elements[0][0]) + ((f_real)a->elements[1][1] * (f_real)b->elements[1][0]));
  result.elements[1][1] = (((f_real)a->elements[1][0] * (f_real)b->elements[0][1]) + ((f_real)a->elements[1][1] * (f_real)b->elements[1][1]));

  *out = result;
}

/*
Summary: transpose BMatrix2f values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2f_transpose(const BMatrix2f *a, BMatrix2f *out) {
  BMatrix2f result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = (f_real)(a->elements[0][0]);
  result.elements[0][1] = (f_real)(a->elements[1][0]);
  result.elements[1][0] = (f_real)(a->elements[0][1]);
  result.elements[1][1] = (f_real)(a->elements[1][1]);

  *out = result;
}

/*
Summary: get the trace of BMatrix2f.
Returns: sum of the diagonal.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED f_real blaze_matrix2f_trace_get(const BMatrix2f *matrix) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  return ((f_real)matrix->elements[0][0] + (f_real)matrix->elements[1][1]);
}

/*
Summary: get the algebraic determinant of BMatrix2f.
Returns: determinant in the component arithmetic.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED f_real blaze_matrix2f_determinant_get(const BMatrix2f *matrix) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  return (((f_real)matrix->elements[0][0] * (f_real)matrix->elements[1][1]) - ((f_real)matrix->elements[0][1] * (f_real)matrix->elements[1][0]));
}

/*
Summary: apply BMatrix2f to a column vector.
Ownership: pointers are borrowed; out may alias vector.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2f_vector_apply(const BMatrix2f *matrix, const BVector2f *vector, BVector2f *out) {
  BVector2f result;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && vector != NULL && out != NULL, "Matrix/vector pointers must not be NULL");

  result.x = (((f_real)matrix->elements[0][0] * (f_real)vector->x) + ((f_real)matrix->elements[0][1] * (f_real)vector->y));
  result.y = (((f_real)matrix->elements[1][0] * (f_real)vector->x) + ((f_real)matrix->elements[1][1] * (f_real)vector->y));

  *out = result;
}

/*
Summary: construct the zero BMatrix2f32.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2f32_zero_make(BMatrix2f32 *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 0;
  out->elements[0][1] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 0;
}

/*
Summary: construct the identity BMatrix2f32.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2f32_identity_make(BMatrix2f32 *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 1;
  out->elements[0][1] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 1;
}

/*
Summary: add BMatrix2f32 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2f32_add(const BMatrix2f32 *a, const BMatrix2f32 *b, BMatrix2f32 *out) {
  BMatrix2f32 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = ((real32)a->elements[0][0] + (real32)b->elements[0][0]);
  result.elements[0][1] = ((real32)a->elements[0][1] + (real32)b->elements[0][1]);
  result.elements[1][0] = ((real32)a->elements[1][0] + (real32)b->elements[1][0]);
  result.elements[1][1] = ((real32)a->elements[1][1] + (real32)b->elements[1][1]);

  *out = result;
}

/*
Summary: subtract BMatrix2f32 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2f32_subtract(const BMatrix2f32 *a, const BMatrix2f32 *b, BMatrix2f32 *out) {
  BMatrix2f32 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = ((real32)a->elements[0][0] - (real32)b->elements[0][0]);
  result.elements[0][1] = ((real32)a->elements[0][1] - (real32)b->elements[0][1]);
  result.elements[1][0] = ((real32)a->elements[1][0] - (real32)b->elements[1][0]);
  result.elements[1][1] = ((real32)a->elements[1][1] - (real32)b->elements[1][1]);

  *out = result;
}

/*
Summary: multiply scalar BMatrix2f32 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2f32_multiply_scalar(const BMatrix2f32 *a, real32 scalar, BMatrix2f32 *out) {
  BMatrix2f32 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = ((real32)a->elements[0][0] * scalar);
  result.elements[0][1] = ((real32)a->elements[0][1] * scalar);
  result.elements[1][0] = ((real32)a->elements[1][0] * scalar);
  result.elements[1][1] = ((real32)a->elements[1][1] * scalar);

  *out = result;
}

/*
Summary: multiply BMatrix2f32 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2f32_multiply(const BMatrix2f32 *a, const BMatrix2f32 *b, BMatrix2f32 *out) {
  BMatrix2f32 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (((real32)a->elements[0][0] * (real32)b->elements[0][0]) + ((real32)a->elements[0][1] * (real32)b->elements[1][0]));
  result.elements[0][1] = (((real32)a->elements[0][0] * (real32)b->elements[0][1]) + ((real32)a->elements[0][1] * (real32)b->elements[1][1]));
  result.elements[1][0] = (((real32)a->elements[1][0] * (real32)b->elements[0][0]) + ((real32)a->elements[1][1] * (real32)b->elements[1][0]));
  result.elements[1][1] = (((real32)a->elements[1][0] * (real32)b->elements[0][1]) + ((real32)a->elements[1][1] * (real32)b->elements[1][1]));

  *out = result;
}

/*
Summary: transpose BMatrix2f32 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2f32_transpose(const BMatrix2f32 *a, BMatrix2f32 *out) {
  BMatrix2f32 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = (real32)(a->elements[0][0]);
  result.elements[0][1] = (real32)(a->elements[1][0]);
  result.elements[1][0] = (real32)(a->elements[0][1]);
  result.elements[1][1] = (real32)(a->elements[1][1]);

  *out = result;
}

/*
Summary: get the trace of BMatrix2f32.
Returns: sum of the diagonal.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED real32 blaze_matrix2f32_trace_get(const BMatrix2f32 *matrix) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  return ((real32)matrix->elements[0][0] + (real32)matrix->elements[1][1]);
}

/*
Summary: get the algebraic determinant of BMatrix2f32.
Returns: determinant in the component arithmetic.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED real32 blaze_matrix2f32_determinant_get(const BMatrix2f32 *matrix) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  return (((real32)matrix->elements[0][0] * (real32)matrix->elements[1][1]) - ((real32)matrix->elements[0][1] * (real32)matrix->elements[1][0]));
}

/*
Summary: apply BMatrix2f32 to a column vector.
Ownership: pointers are borrowed; out may alias vector.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2f32_vector_apply(const BMatrix2f32 *matrix, const BVector2f32 *vector, BVector2f32 *out) {
  BVector2f32 result;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && vector != NULL && out != NULL, "Matrix/vector pointers must not be NULL");

  result.x = (((real32)matrix->elements[0][0] * (real32)vector->x) + ((real32)matrix->elements[0][1] * (real32)vector->y));
  result.y = (((real32)matrix->elements[1][0] * (real32)vector->x) + ((real32)matrix->elements[1][1] * (real32)vector->y));

  *out = result;
}

/*
Summary: solve a BMatrix2f32 using partial pivoting.
Description: finite inputs only; output is committed only on success.
Returns: FALSE for singular, non-finite, or overflowing arithmetic.
Ownership: pointers are borrowed; output may alias input.
Errors: NULL pointers assert.
*/
extern boolean blaze_matrix2f32_solve(const BMatrix2f32 *matrix, const BVector2f32 *right, BVector2f32 *out);

/*
Summary: invert a BMatrix2f32 using partial pivoting.
Description: finite inputs only; output is committed only on success.
Returns: FALSE for singular, non-finite, or overflowing arithmetic.
Ownership: pointers are borrowed; output may alias input.
Errors: NULL pointers assert.
*/
extern boolean blaze_matrix2f32_invert(const BMatrix2f32 *matrix, BMatrix2f32 *out);

/*
Summary: construct the zero BMatrix2f64.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2f64_zero_make(BMatrix2f64 *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 0;
  out->elements[0][1] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 0;
}

/*
Summary: construct the identity BMatrix2f64.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2f64_identity_make(BMatrix2f64 *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 1;
  out->elements[0][1] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 1;
}

/*
Summary: add BMatrix2f64 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2f64_add(const BMatrix2f64 *a, const BMatrix2f64 *b, BMatrix2f64 *out) {
  BMatrix2f64 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = ((real64)a->elements[0][0] + (real64)b->elements[0][0]);
  result.elements[0][1] = ((real64)a->elements[0][1] + (real64)b->elements[0][1]);
  result.elements[1][0] = ((real64)a->elements[1][0] + (real64)b->elements[1][0]);
  result.elements[1][1] = ((real64)a->elements[1][1] + (real64)b->elements[1][1]);

  *out = result;
}

/*
Summary: subtract BMatrix2f64 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2f64_subtract(const BMatrix2f64 *a, const BMatrix2f64 *b, BMatrix2f64 *out) {
  BMatrix2f64 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = ((real64)a->elements[0][0] - (real64)b->elements[0][0]);
  result.elements[0][1] = ((real64)a->elements[0][1] - (real64)b->elements[0][1]);
  result.elements[1][0] = ((real64)a->elements[1][0] - (real64)b->elements[1][0]);
  result.elements[1][1] = ((real64)a->elements[1][1] - (real64)b->elements[1][1]);

  *out = result;
}

/*
Summary: multiply scalar BMatrix2f64 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2f64_multiply_scalar(const BMatrix2f64 *a, real64 scalar, BMatrix2f64 *out) {
  BMatrix2f64 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = ((real64)a->elements[0][0] * scalar);
  result.elements[0][1] = ((real64)a->elements[0][1] * scalar);
  result.elements[1][0] = ((real64)a->elements[1][0] * scalar);
  result.elements[1][1] = ((real64)a->elements[1][1] * scalar);

  *out = result;
}

/*
Summary: multiply BMatrix2f64 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2f64_multiply(const BMatrix2f64 *a, const BMatrix2f64 *b, BMatrix2f64 *out) {
  BMatrix2f64 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (((real64)a->elements[0][0] * (real64)b->elements[0][0]) + ((real64)a->elements[0][1] * (real64)b->elements[1][0]));
  result.elements[0][1] = (((real64)a->elements[0][0] * (real64)b->elements[0][1]) + ((real64)a->elements[0][1] * (real64)b->elements[1][1]));
  result.elements[1][0] = (((real64)a->elements[1][0] * (real64)b->elements[0][0]) + ((real64)a->elements[1][1] * (real64)b->elements[1][0]));
  result.elements[1][1] = (((real64)a->elements[1][0] * (real64)b->elements[0][1]) + ((real64)a->elements[1][1] * (real64)b->elements[1][1]));

  *out = result;
}

/*
Summary: transpose BMatrix2f64 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2f64_transpose(const BMatrix2f64 *a, BMatrix2f64 *out) {
  BMatrix2f64 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = (real64)(a->elements[0][0]);
  result.elements[0][1] = (real64)(a->elements[1][0]);
  result.elements[1][0] = (real64)(a->elements[0][1]);
  result.elements[1][1] = (real64)(a->elements[1][1]);

  *out = result;
}

/*
Summary: get the trace of BMatrix2f64.
Returns: sum of the diagonal.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_matrix2f64_trace_get(const BMatrix2f64 *matrix) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  return ((real64)matrix->elements[0][0] + (real64)matrix->elements[1][1]);
}

/*
Summary: get the algebraic determinant of BMatrix2f64.
Returns: determinant in the component arithmetic.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_matrix2f64_determinant_get(const BMatrix2f64 *matrix) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  return (((real64)matrix->elements[0][0] * (real64)matrix->elements[1][1]) - ((real64)matrix->elements[0][1] * (real64)matrix->elements[1][0]));
}

/*
Summary: apply BMatrix2f64 to a column vector.
Ownership: pointers are borrowed; out may alias vector.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2f64_vector_apply(const BMatrix2f64 *matrix, const BVector2f64 *vector, BVector2f64 *out) {
  BVector2f64 result;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && vector != NULL && out != NULL, "Matrix/vector pointers must not be NULL");

  result.x = (((real64)matrix->elements[0][0] * (real64)vector->x) + ((real64)matrix->elements[0][1] * (real64)vector->y));
  result.y = (((real64)matrix->elements[1][0] * (real64)vector->x) + ((real64)matrix->elements[1][1] * (real64)vector->y));

  *out = result;
}

/*
Summary: solve a BMatrix2f64 using partial pivoting.
Description: finite inputs only; output is committed only on success.
Returns: FALSE for singular, non-finite, or overflowing arithmetic.
Ownership: pointers are borrowed; output may alias input.
Errors: NULL pointers assert.
*/
extern boolean blaze_matrix2f64_solve(const BMatrix2f64 *matrix, const BVector2f64 *right, BVector2f64 *out);

/*
Summary: invert a BMatrix2f64 using partial pivoting.
Description: finite inputs only; output is committed only on success.
Returns: FALSE for singular, non-finite, or overflowing arithmetic.
Ownership: pointers are borrowed; output may alias input.
Errors: NULL pointers assert.
*/
extern boolean blaze_matrix2f64_invert(const BMatrix2f64 *matrix, BMatrix2f64 *out);

/*
Summary: construct the zero BMatrix2i8.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2i8_zero_make(BMatrix2i8 *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 0;
  out->elements[0][1] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 0;
}

/*
Summary: construct the identity BMatrix2i8.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2i8_identity_make(BMatrix2i8 *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 1;
  out->elements[0][1] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 1;
}

/*
Summary: add BMatrix2i8 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2i8_add(const BMatrix2i8 *a, const BMatrix2i8 *b, BMatrix2i8 *out) {
  BMatrix2i8 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (int8)((int64)a->elements[0][0] + (int64)b->elements[0][0]);
  result.elements[0][1] = (int8)((int64)a->elements[0][1] + (int64)b->elements[0][1]);
  result.elements[1][0] = (int8)((int64)a->elements[1][0] + (int64)b->elements[1][0]);
  result.elements[1][1] = (int8)((int64)a->elements[1][1] + (int64)b->elements[1][1]);

  *out = result;
}

/*
Summary: subtract BMatrix2i8 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2i8_subtract(const BMatrix2i8 *a, const BMatrix2i8 *b, BMatrix2i8 *out) {
  BMatrix2i8 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (int8)((int64)a->elements[0][0] - (int64)b->elements[0][0]);
  result.elements[0][1] = (int8)((int64)a->elements[0][1] - (int64)b->elements[0][1]);
  result.elements[1][0] = (int8)((int64)a->elements[1][0] - (int64)b->elements[1][0]);
  result.elements[1][1] = (int8)((int64)a->elements[1][1] - (int64)b->elements[1][1]);

  *out = result;
}

/*
Summary: multiply scalar BMatrix2i8 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2i8_multiply_scalar(const BMatrix2i8 *a, int8 scalar, BMatrix2i8 *out) {
  BMatrix2i8 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = (int8)((int64)a->elements[0][0] * (int64)scalar);
  result.elements[0][1] = (int8)((int64)a->elements[0][1] * (int64)scalar);
  result.elements[1][0] = (int8)((int64)a->elements[1][0] * (int64)scalar);
  result.elements[1][1] = (int8)((int64)a->elements[1][1] * (int64)scalar);

  *out = result;
}

/*
Summary: multiply BMatrix2i8 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2i8_multiply(const BMatrix2i8 *a, const BMatrix2i8 *b, BMatrix2i8 *out) {
  BMatrix2i8 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (int8)(((int64)a->elements[0][0] * (int64)b->elements[0][0]) + ((int64)a->elements[0][1] * (int64)b->elements[1][0]));
  result.elements[0][1] = (int8)(((int64)a->elements[0][0] * (int64)b->elements[0][1]) + ((int64)a->elements[0][1] * (int64)b->elements[1][1]));
  result.elements[1][0] = (int8)(((int64)a->elements[1][0] * (int64)b->elements[0][0]) + ((int64)a->elements[1][1] * (int64)b->elements[1][0]));
  result.elements[1][1] = (int8)(((int64)a->elements[1][0] * (int64)b->elements[0][1]) + ((int64)a->elements[1][1] * (int64)b->elements[1][1]));

  *out = result;
}

/*
Summary: transpose BMatrix2i8 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2i8_transpose(const BMatrix2i8 *a, BMatrix2i8 *out) {
  BMatrix2i8 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = (int8)(a->elements[0][0]);
  result.elements[0][1] = (int8)(a->elements[1][0]);
  result.elements[1][0] = (int8)(a->elements[0][1]);
  result.elements[1][1] = (int8)(a->elements[1][1]);

  *out = result;
}

/*
Summary: get the trace of BMatrix2i8.
Returns: sum of the diagonal.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED int8 blaze_matrix2i8_trace_get(const BMatrix2i8 *matrix) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  return (int8)((int64)matrix->elements[0][0] + (int64)matrix->elements[1][1]);
}

/*
Summary: get the algebraic determinant of BMatrix2i8.
Returns: determinant in the component arithmetic.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED int8 blaze_matrix2i8_determinant_get(const BMatrix2i8 *matrix) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  return (int8)(((int64)matrix->elements[0][0] * (int64)matrix->elements[1][1]) - ((int64)matrix->elements[0][1] * (int64)matrix->elements[1][0]));
}

/*
Summary: apply BMatrix2i8 to a column vector.
Ownership: pointers are borrowed; out may alias vector.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2i8_vector_apply(const BMatrix2i8 *matrix, const BVector2i8 *vector, BVector2i8 *out) {
  BVector2i8 result;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && vector != NULL && out != NULL, "Matrix/vector pointers must not be NULL");

  result.x = (int8)(((int64)matrix->elements[0][0] * (int64)vector->x) + ((int64)matrix->elements[0][1] * (int64)vector->y));
  result.y = (int8)(((int64)matrix->elements[1][0] * (int64)vector->x) + ((int64)matrix->elements[1][1] * (int64)vector->y));

  *out = result;
}

/*
Summary: construct the zero BMatrix2i16.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2i16_zero_make(BMatrix2i16 *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 0;
  out->elements[0][1] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 0;
}

/*
Summary: construct the identity BMatrix2i16.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2i16_identity_make(BMatrix2i16 *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 1;
  out->elements[0][1] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 1;
}

/*
Summary: add BMatrix2i16 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2i16_add(const BMatrix2i16 *a, const BMatrix2i16 *b, BMatrix2i16 *out) {
  BMatrix2i16 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (int16)((int64)a->elements[0][0] + (int64)b->elements[0][0]);
  result.elements[0][1] = (int16)((int64)a->elements[0][1] + (int64)b->elements[0][1]);
  result.elements[1][0] = (int16)((int64)a->elements[1][0] + (int64)b->elements[1][0]);
  result.elements[1][1] = (int16)((int64)a->elements[1][1] + (int64)b->elements[1][1]);

  *out = result;
}

/*
Summary: subtract BMatrix2i16 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2i16_subtract(const BMatrix2i16 *a, const BMatrix2i16 *b, BMatrix2i16 *out) {
  BMatrix2i16 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (int16)((int64)a->elements[0][0] - (int64)b->elements[0][0]);
  result.elements[0][1] = (int16)((int64)a->elements[0][1] - (int64)b->elements[0][1]);
  result.elements[1][0] = (int16)((int64)a->elements[1][0] - (int64)b->elements[1][0]);
  result.elements[1][1] = (int16)((int64)a->elements[1][1] - (int64)b->elements[1][1]);

  *out = result;
}

/*
Summary: multiply scalar BMatrix2i16 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2i16_multiply_scalar(const BMatrix2i16 *a, int16 scalar, BMatrix2i16 *out) {
  BMatrix2i16 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = (int16)((int64)a->elements[0][0] * (int64)scalar);
  result.elements[0][1] = (int16)((int64)a->elements[0][1] * (int64)scalar);
  result.elements[1][0] = (int16)((int64)a->elements[1][0] * (int64)scalar);
  result.elements[1][1] = (int16)((int64)a->elements[1][1] * (int64)scalar);

  *out = result;
}

/*
Summary: multiply BMatrix2i16 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2i16_multiply(const BMatrix2i16 *a, const BMatrix2i16 *b, BMatrix2i16 *out) {
  BMatrix2i16 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (int16)(((int64)a->elements[0][0] * (int64)b->elements[0][0]) + ((int64)a->elements[0][1] * (int64)b->elements[1][0]));
  result.elements[0][1] = (int16)(((int64)a->elements[0][0] * (int64)b->elements[0][1]) + ((int64)a->elements[0][1] * (int64)b->elements[1][1]));
  result.elements[1][0] = (int16)(((int64)a->elements[1][0] * (int64)b->elements[0][0]) + ((int64)a->elements[1][1] * (int64)b->elements[1][0]));
  result.elements[1][1] = (int16)(((int64)a->elements[1][0] * (int64)b->elements[0][1]) + ((int64)a->elements[1][1] * (int64)b->elements[1][1]));

  *out = result;
}

/*
Summary: transpose BMatrix2i16 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2i16_transpose(const BMatrix2i16 *a, BMatrix2i16 *out) {
  BMatrix2i16 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = (int16)(a->elements[0][0]);
  result.elements[0][1] = (int16)(a->elements[1][0]);
  result.elements[1][0] = (int16)(a->elements[0][1]);
  result.elements[1][1] = (int16)(a->elements[1][1]);

  *out = result;
}

/*
Summary: get the trace of BMatrix2i16.
Returns: sum of the diagonal.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED int16 blaze_matrix2i16_trace_get(const BMatrix2i16 *matrix) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  return (int16)((int64)matrix->elements[0][0] + (int64)matrix->elements[1][1]);
}

/*
Summary: get the algebraic determinant of BMatrix2i16.
Returns: determinant in the component arithmetic.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED int16 blaze_matrix2i16_determinant_get(const BMatrix2i16 *matrix) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  return (int16)(((int64)matrix->elements[0][0] * (int64)matrix->elements[1][1]) - ((int64)matrix->elements[0][1] * (int64)matrix->elements[1][0]));
}

/*
Summary: apply BMatrix2i16 to a column vector.
Ownership: pointers are borrowed; out may alias vector.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2i16_vector_apply(const BMatrix2i16 *matrix, const BVector2i16 *vector, BVector2i16 *out) {
  BVector2i16 result;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && vector != NULL && out != NULL, "Matrix/vector pointers must not be NULL");

  result.x = (int16)(((int64)matrix->elements[0][0] * (int64)vector->x) + ((int64)matrix->elements[0][1] * (int64)vector->y));
  result.y = (int16)(((int64)matrix->elements[1][0] * (int64)vector->x) + ((int64)matrix->elements[1][1] * (int64)vector->y));

  *out = result;
}

/*
Summary: construct the zero BMatrix2i32.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2i32_zero_make(BMatrix2i32 *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 0;
  out->elements[0][1] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 0;
}

/*
Summary: construct the identity BMatrix2i32.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2i32_identity_make(BMatrix2i32 *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 1;
  out->elements[0][1] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 1;
}

/*
Summary: add BMatrix2i32 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2i32_add(const BMatrix2i32 *a, const BMatrix2i32 *b, BMatrix2i32 *out) {
  BMatrix2i32 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (int32)((int64)a->elements[0][0] + (int64)b->elements[0][0]);
  result.elements[0][1] = (int32)((int64)a->elements[0][1] + (int64)b->elements[0][1]);
  result.elements[1][0] = (int32)((int64)a->elements[1][0] + (int64)b->elements[1][0]);
  result.elements[1][1] = (int32)((int64)a->elements[1][1] + (int64)b->elements[1][1]);

  *out = result;
}

/*
Summary: subtract BMatrix2i32 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2i32_subtract(const BMatrix2i32 *a, const BMatrix2i32 *b, BMatrix2i32 *out) {
  BMatrix2i32 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (int32)((int64)a->elements[0][0] - (int64)b->elements[0][0]);
  result.elements[0][1] = (int32)((int64)a->elements[0][1] - (int64)b->elements[0][1]);
  result.elements[1][0] = (int32)((int64)a->elements[1][0] - (int64)b->elements[1][0]);
  result.elements[1][1] = (int32)((int64)a->elements[1][1] - (int64)b->elements[1][1]);

  *out = result;
}

/*
Summary: multiply scalar BMatrix2i32 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2i32_multiply_scalar(const BMatrix2i32 *a, int32 scalar, BMatrix2i32 *out) {
  BMatrix2i32 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = (int32)((int64)a->elements[0][0] * (int64)scalar);
  result.elements[0][1] = (int32)((int64)a->elements[0][1] * (int64)scalar);
  result.elements[1][0] = (int32)((int64)a->elements[1][0] * (int64)scalar);
  result.elements[1][1] = (int32)((int64)a->elements[1][1] * (int64)scalar);

  *out = result;
}

/*
Summary: multiply BMatrix2i32 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2i32_multiply(const BMatrix2i32 *a, const BMatrix2i32 *b, BMatrix2i32 *out) {
  BMatrix2i32 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (int32)(((int64)a->elements[0][0] * (int64)b->elements[0][0]) + ((int64)a->elements[0][1] * (int64)b->elements[1][0]));
  result.elements[0][1] = (int32)(((int64)a->elements[0][0] * (int64)b->elements[0][1]) + ((int64)a->elements[0][1] * (int64)b->elements[1][1]));
  result.elements[1][0] = (int32)(((int64)a->elements[1][0] * (int64)b->elements[0][0]) + ((int64)a->elements[1][1] * (int64)b->elements[1][0]));
  result.elements[1][1] = (int32)(((int64)a->elements[1][0] * (int64)b->elements[0][1]) + ((int64)a->elements[1][1] * (int64)b->elements[1][1]));

  *out = result;
}

/*
Summary: transpose BMatrix2i32 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2i32_transpose(const BMatrix2i32 *a, BMatrix2i32 *out) {
  BMatrix2i32 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = (int32)(a->elements[0][0]);
  result.elements[0][1] = (int32)(a->elements[1][0]);
  result.elements[1][0] = (int32)(a->elements[0][1]);
  result.elements[1][1] = (int32)(a->elements[1][1]);

  *out = result;
}

/*
Summary: get the trace of BMatrix2i32.
Returns: sum of the diagonal.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED int32 blaze_matrix2i32_trace_get(const BMatrix2i32 *matrix) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  return (int32)((int64)matrix->elements[0][0] + (int64)matrix->elements[1][1]);
}

/*
Summary: get the algebraic determinant of BMatrix2i32.
Returns: determinant in the component arithmetic.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED int32 blaze_matrix2i32_determinant_get(const BMatrix2i32 *matrix) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  return (int32)(((int64)matrix->elements[0][0] * (int64)matrix->elements[1][1]) - ((int64)matrix->elements[0][1] * (int64)matrix->elements[1][0]));
}

/*
Summary: apply BMatrix2i32 to a column vector.
Ownership: pointers are borrowed; out may alias vector.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2i32_vector_apply(const BMatrix2i32 *matrix, const BVector2i32 *vector, BVector2i32 *out) {
  BVector2i32 result;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && vector != NULL && out != NULL, "Matrix/vector pointers must not be NULL");

  result.x = (int32)(((int64)matrix->elements[0][0] * (int64)vector->x) + ((int64)matrix->elements[0][1] * (int64)vector->y));
  result.y = (int32)(((int64)matrix->elements[1][0] * (int64)vector->x) + ((int64)matrix->elements[1][1] * (int64)vector->y));

  *out = result;
}

/*
Summary: construct the zero BMatrix2i64.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2i64_zero_make(BMatrix2i64 *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 0;
  out->elements[0][1] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 0;
}

/*
Summary: construct the identity BMatrix2i64.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2i64_identity_make(BMatrix2i64 *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 1;
  out->elements[0][1] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 1;
}

/*
Summary: add BMatrix2i64 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2i64_add(const BMatrix2i64 *a, const BMatrix2i64 *b, BMatrix2i64 *out) {
  BMatrix2i64 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = ((int64)a->elements[0][0] + (int64)b->elements[0][0]);
  result.elements[0][1] = ((int64)a->elements[0][1] + (int64)b->elements[0][1]);
  result.elements[1][0] = ((int64)a->elements[1][0] + (int64)b->elements[1][0]);
  result.elements[1][1] = ((int64)a->elements[1][1] + (int64)b->elements[1][1]);

  *out = result;
}

/*
Summary: subtract BMatrix2i64 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2i64_subtract(const BMatrix2i64 *a, const BMatrix2i64 *b, BMatrix2i64 *out) {
  BMatrix2i64 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = ((int64)a->elements[0][0] - (int64)b->elements[0][0]);
  result.elements[0][1] = ((int64)a->elements[0][1] - (int64)b->elements[0][1]);
  result.elements[1][0] = ((int64)a->elements[1][0] - (int64)b->elements[1][0]);
  result.elements[1][1] = ((int64)a->elements[1][1] - (int64)b->elements[1][1]);

  *out = result;
}

/*
Summary: multiply scalar BMatrix2i64 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2i64_multiply_scalar(const BMatrix2i64 *a, int64 scalar, BMatrix2i64 *out) {
  BMatrix2i64 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = ((int64)a->elements[0][0] * scalar);
  result.elements[0][1] = ((int64)a->elements[0][1] * scalar);
  result.elements[1][0] = ((int64)a->elements[1][0] * scalar);
  result.elements[1][1] = ((int64)a->elements[1][1] * scalar);

  *out = result;
}

/*
Summary: multiply BMatrix2i64 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2i64_multiply(const BMatrix2i64 *a, const BMatrix2i64 *b, BMatrix2i64 *out) {
  BMatrix2i64 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (((int64)a->elements[0][0] * (int64)b->elements[0][0]) + ((int64)a->elements[0][1] * (int64)b->elements[1][0]));
  result.elements[0][1] = (((int64)a->elements[0][0] * (int64)b->elements[0][1]) + ((int64)a->elements[0][1] * (int64)b->elements[1][1]));
  result.elements[1][0] = (((int64)a->elements[1][0] * (int64)b->elements[0][0]) + ((int64)a->elements[1][1] * (int64)b->elements[1][0]));
  result.elements[1][1] = (((int64)a->elements[1][0] * (int64)b->elements[0][1]) + ((int64)a->elements[1][1] * (int64)b->elements[1][1]));

  *out = result;
}

/*
Summary: transpose BMatrix2i64 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2i64_transpose(const BMatrix2i64 *a, BMatrix2i64 *out) {
  BMatrix2i64 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = (int64)(a->elements[0][0]);
  result.elements[0][1] = (int64)(a->elements[1][0]);
  result.elements[1][0] = (int64)(a->elements[0][1]);
  result.elements[1][1] = (int64)(a->elements[1][1]);

  *out = result;
}

/*
Summary: get the trace of BMatrix2i64.
Returns: sum of the diagonal.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED int64 blaze_matrix2i64_trace_get(const BMatrix2i64 *matrix) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  return ((int64)matrix->elements[0][0] + (int64)matrix->elements[1][1]);
}

/*
Summary: get the algebraic determinant of BMatrix2i64.
Returns: determinant in the component arithmetic.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED int64 blaze_matrix2i64_determinant_get(const BMatrix2i64 *matrix) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  return (((int64)matrix->elements[0][0] * (int64)matrix->elements[1][1]) - ((int64)matrix->elements[0][1] * (int64)matrix->elements[1][0]));
}

/*
Summary: apply BMatrix2i64 to a column vector.
Ownership: pointers are borrowed; out may alias vector.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2i64_vector_apply(const BMatrix2i64 *matrix, const BVector2i64 *vector, BVector2i64 *out) {
  BVector2i64 result;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && vector != NULL && out != NULL, "Matrix/vector pointers must not be NULL");

  result.x = (((int64)matrix->elements[0][0] * (int64)vector->x) + ((int64)matrix->elements[0][1] * (int64)vector->y));
  result.y = (((int64)matrix->elements[1][0] * (int64)vector->x) + ((int64)matrix->elements[1][1] * (int64)vector->y));

  *out = result;
}

/*
Summary: construct the zero BMatrix2u8.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2u8_zero_make(BMatrix2u8 *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 0;
  out->elements[0][1] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 0;
}

/*
Summary: construct the identity BMatrix2u8.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2u8_identity_make(BMatrix2u8 *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 1;
  out->elements[0][1] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 1;
}

/*
Summary: add BMatrix2u8 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2u8_add(const BMatrix2u8 *a, const BMatrix2u8 *b, BMatrix2u8 *out) {
  BMatrix2u8 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (uint8)((uint64)a->elements[0][0] + (uint64)b->elements[0][0]);
  result.elements[0][1] = (uint8)((uint64)a->elements[0][1] + (uint64)b->elements[0][1]);
  result.elements[1][0] = (uint8)((uint64)a->elements[1][0] + (uint64)b->elements[1][0]);
  result.elements[1][1] = (uint8)((uint64)a->elements[1][1] + (uint64)b->elements[1][1]);

  *out = result;
}

/*
Summary: subtract BMatrix2u8 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2u8_subtract(const BMatrix2u8 *a, const BMatrix2u8 *b, BMatrix2u8 *out) {
  BMatrix2u8 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (uint8)((uint64)a->elements[0][0] - (uint64)b->elements[0][0]);
  result.elements[0][1] = (uint8)((uint64)a->elements[0][1] - (uint64)b->elements[0][1]);
  result.elements[1][0] = (uint8)((uint64)a->elements[1][0] - (uint64)b->elements[1][0]);
  result.elements[1][1] = (uint8)((uint64)a->elements[1][1] - (uint64)b->elements[1][1]);

  *out = result;
}

/*
Summary: multiply scalar BMatrix2u8 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2u8_multiply_scalar(const BMatrix2u8 *a, uint8 scalar, BMatrix2u8 *out) {
  BMatrix2u8 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = (uint8)((uint64)a->elements[0][0] * (uint64)scalar);
  result.elements[0][1] = (uint8)((uint64)a->elements[0][1] * (uint64)scalar);
  result.elements[1][0] = (uint8)((uint64)a->elements[1][0] * (uint64)scalar);
  result.elements[1][1] = (uint8)((uint64)a->elements[1][1] * (uint64)scalar);

  *out = result;
}

/*
Summary: multiply BMatrix2u8 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2u8_multiply(const BMatrix2u8 *a, const BMatrix2u8 *b, BMatrix2u8 *out) {
  BMatrix2u8 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (uint8)(((uint64)a->elements[0][0] * (uint64)b->elements[0][0]) + ((uint64)a->elements[0][1] * (uint64)b->elements[1][0]));
  result.elements[0][1] = (uint8)(((uint64)a->elements[0][0] * (uint64)b->elements[0][1]) + ((uint64)a->elements[0][1] * (uint64)b->elements[1][1]));
  result.elements[1][0] = (uint8)(((uint64)a->elements[1][0] * (uint64)b->elements[0][0]) + ((uint64)a->elements[1][1] * (uint64)b->elements[1][0]));
  result.elements[1][1] = (uint8)(((uint64)a->elements[1][0] * (uint64)b->elements[0][1]) + ((uint64)a->elements[1][1] * (uint64)b->elements[1][1]));

  *out = result;
}

/*
Summary: transpose BMatrix2u8 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2u8_transpose(const BMatrix2u8 *a, BMatrix2u8 *out) {
  BMatrix2u8 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = (uint8)(a->elements[0][0]);
  result.elements[0][1] = (uint8)(a->elements[1][0]);
  result.elements[1][0] = (uint8)(a->elements[0][1]);
  result.elements[1][1] = (uint8)(a->elements[1][1]);

  *out = result;
}

/*
Summary: get the trace of BMatrix2u8.
Returns: sum of the diagonal.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED uint8 blaze_matrix2u8_trace_get(const BMatrix2u8 *matrix) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  return (uint8)((uint64)matrix->elements[0][0] + (uint64)matrix->elements[1][1]);
}

/*
Summary: get the algebraic determinant of BMatrix2u8.
Returns: determinant in the component arithmetic.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED uint8 blaze_matrix2u8_determinant_get(const BMatrix2u8 *matrix) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  return (uint8)(((uint64)matrix->elements[0][0] * (uint64)matrix->elements[1][1]) -
                 ((uint64)matrix->elements[0][1] * (uint64)matrix->elements[1][0]));
}

/*
Summary: apply BMatrix2u8 to a column vector.
Ownership: pointers are borrowed; out may alias vector.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2u8_vector_apply(const BMatrix2u8 *matrix, const BVector2u8 *vector, BVector2u8 *out) {
  BVector2u8 result;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && vector != NULL && out != NULL, "Matrix/vector pointers must not be NULL");

  result.x = (uint8)(((uint64)matrix->elements[0][0] * (uint64)vector->x) + ((uint64)matrix->elements[0][1] * (uint64)vector->y));
  result.y = (uint8)(((uint64)matrix->elements[1][0] * (uint64)vector->x) + ((uint64)matrix->elements[1][1] * (uint64)vector->y));

  *out = result;
}

/*
Summary: construct the zero BMatrix2u16.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2u16_zero_make(BMatrix2u16 *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 0;
  out->elements[0][1] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 0;
}

/*
Summary: construct the identity BMatrix2u16.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2u16_identity_make(BMatrix2u16 *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 1;
  out->elements[0][1] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 1;
}

/*
Summary: add BMatrix2u16 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2u16_add(const BMatrix2u16 *a, const BMatrix2u16 *b, BMatrix2u16 *out) {
  BMatrix2u16 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (uint16)((uint64)a->elements[0][0] + (uint64)b->elements[0][0]);
  result.elements[0][1] = (uint16)((uint64)a->elements[0][1] + (uint64)b->elements[0][1]);
  result.elements[1][0] = (uint16)((uint64)a->elements[1][0] + (uint64)b->elements[1][0]);
  result.elements[1][1] = (uint16)((uint64)a->elements[1][1] + (uint64)b->elements[1][1]);

  *out = result;
}

/*
Summary: subtract BMatrix2u16 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2u16_subtract(const BMatrix2u16 *a, const BMatrix2u16 *b, BMatrix2u16 *out) {
  BMatrix2u16 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (uint16)((uint64)a->elements[0][0] - (uint64)b->elements[0][0]);
  result.elements[0][1] = (uint16)((uint64)a->elements[0][1] - (uint64)b->elements[0][1]);
  result.elements[1][0] = (uint16)((uint64)a->elements[1][0] - (uint64)b->elements[1][0]);
  result.elements[1][1] = (uint16)((uint64)a->elements[1][1] - (uint64)b->elements[1][1]);

  *out = result;
}

/*
Summary: multiply scalar BMatrix2u16 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2u16_multiply_scalar(const BMatrix2u16 *a, uint16 scalar, BMatrix2u16 *out) {
  BMatrix2u16 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = (uint16)((uint64)a->elements[0][0] * (uint64)scalar);
  result.elements[0][1] = (uint16)((uint64)a->elements[0][1] * (uint64)scalar);
  result.elements[1][0] = (uint16)((uint64)a->elements[1][0] * (uint64)scalar);
  result.elements[1][1] = (uint16)((uint64)a->elements[1][1] * (uint64)scalar);

  *out = result;
}

/*
Summary: multiply BMatrix2u16 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2u16_multiply(const BMatrix2u16 *a, const BMatrix2u16 *b, BMatrix2u16 *out) {
  BMatrix2u16 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (uint16)(((uint64)a->elements[0][0] * (uint64)b->elements[0][0]) + ((uint64)a->elements[0][1] * (uint64)b->elements[1][0]));
  result.elements[0][1] = (uint16)(((uint64)a->elements[0][0] * (uint64)b->elements[0][1]) + ((uint64)a->elements[0][1] * (uint64)b->elements[1][1]));
  result.elements[1][0] = (uint16)(((uint64)a->elements[1][0] * (uint64)b->elements[0][0]) + ((uint64)a->elements[1][1] * (uint64)b->elements[1][0]));
  result.elements[1][1] = (uint16)(((uint64)a->elements[1][0] * (uint64)b->elements[0][1]) + ((uint64)a->elements[1][1] * (uint64)b->elements[1][1]));

  *out = result;
}

/*
Summary: transpose BMatrix2u16 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2u16_transpose(const BMatrix2u16 *a, BMatrix2u16 *out) {
  BMatrix2u16 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = (uint16)(a->elements[0][0]);
  result.elements[0][1] = (uint16)(a->elements[1][0]);
  result.elements[1][0] = (uint16)(a->elements[0][1]);
  result.elements[1][1] = (uint16)(a->elements[1][1]);

  *out = result;
}

/*
Summary: get the trace of BMatrix2u16.
Returns: sum of the diagonal.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED uint16 blaze_matrix2u16_trace_get(const BMatrix2u16 *matrix) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  return (uint16)((uint64)matrix->elements[0][0] + (uint64)matrix->elements[1][1]);
}

/*
Summary: get the algebraic determinant of BMatrix2u16.
Returns: determinant in the component arithmetic.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED uint16 blaze_matrix2u16_determinant_get(const BMatrix2u16 *matrix) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  return (uint16)(((uint64)matrix->elements[0][0] * (uint64)matrix->elements[1][1]) -
                  ((uint64)matrix->elements[0][1] * (uint64)matrix->elements[1][0]));
}

/*
Summary: apply BMatrix2u16 to a column vector.
Ownership: pointers are borrowed; out may alias vector.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2u16_vector_apply(const BMatrix2u16 *matrix, const BVector2u16 *vector, BVector2u16 *out) {
  BVector2u16 result;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && vector != NULL && out != NULL, "Matrix/vector pointers must not be NULL");

  result.x = (uint16)(((uint64)matrix->elements[0][0] * (uint64)vector->x) + ((uint64)matrix->elements[0][1] * (uint64)vector->y));
  result.y = (uint16)(((uint64)matrix->elements[1][0] * (uint64)vector->x) + ((uint64)matrix->elements[1][1] * (uint64)vector->y));

  *out = result;
}

/*
Summary: construct the zero BMatrix2u32.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2u32_zero_make(BMatrix2u32 *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 0;
  out->elements[0][1] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 0;
}

/*
Summary: construct the identity BMatrix2u32.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2u32_identity_make(BMatrix2u32 *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 1;
  out->elements[0][1] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 1;
}

/*
Summary: add BMatrix2u32 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2u32_add(const BMatrix2u32 *a, const BMatrix2u32 *b, BMatrix2u32 *out) {
  BMatrix2u32 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (uint32)((uint64)a->elements[0][0] + (uint64)b->elements[0][0]);
  result.elements[0][1] = (uint32)((uint64)a->elements[0][1] + (uint64)b->elements[0][1]);
  result.elements[1][0] = (uint32)((uint64)a->elements[1][0] + (uint64)b->elements[1][0]);
  result.elements[1][1] = (uint32)((uint64)a->elements[1][1] + (uint64)b->elements[1][1]);

  *out = result;
}

/*
Summary: subtract BMatrix2u32 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2u32_subtract(const BMatrix2u32 *a, const BMatrix2u32 *b, BMatrix2u32 *out) {
  BMatrix2u32 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (uint32)((uint64)a->elements[0][0] - (uint64)b->elements[0][0]);
  result.elements[0][1] = (uint32)((uint64)a->elements[0][1] - (uint64)b->elements[0][1]);
  result.elements[1][0] = (uint32)((uint64)a->elements[1][0] - (uint64)b->elements[1][0]);
  result.elements[1][1] = (uint32)((uint64)a->elements[1][1] - (uint64)b->elements[1][1]);

  *out = result;
}

/*
Summary: multiply scalar BMatrix2u32 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2u32_multiply_scalar(const BMatrix2u32 *a, uint32 scalar, BMatrix2u32 *out) {
  BMatrix2u32 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = (uint32)((uint64)a->elements[0][0] * (uint64)scalar);
  result.elements[0][1] = (uint32)((uint64)a->elements[0][1] * (uint64)scalar);
  result.elements[1][0] = (uint32)((uint64)a->elements[1][0] * (uint64)scalar);
  result.elements[1][1] = (uint32)((uint64)a->elements[1][1] * (uint64)scalar);

  *out = result;
}

/*
Summary: multiply BMatrix2u32 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2u32_multiply(const BMatrix2u32 *a, const BMatrix2u32 *b, BMatrix2u32 *out) {
  BMatrix2u32 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (uint32)(((uint64)a->elements[0][0] * (uint64)b->elements[0][0]) + ((uint64)a->elements[0][1] * (uint64)b->elements[1][0]));
  result.elements[0][1] = (uint32)(((uint64)a->elements[0][0] * (uint64)b->elements[0][1]) + ((uint64)a->elements[0][1] * (uint64)b->elements[1][1]));
  result.elements[1][0] = (uint32)(((uint64)a->elements[1][0] * (uint64)b->elements[0][0]) + ((uint64)a->elements[1][1] * (uint64)b->elements[1][0]));
  result.elements[1][1] = (uint32)(((uint64)a->elements[1][0] * (uint64)b->elements[0][1]) + ((uint64)a->elements[1][1] * (uint64)b->elements[1][1]));

  *out = result;
}

/*
Summary: transpose BMatrix2u32 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2u32_transpose(const BMatrix2u32 *a, BMatrix2u32 *out) {
  BMatrix2u32 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = (uint32)(a->elements[0][0]);
  result.elements[0][1] = (uint32)(a->elements[1][0]);
  result.elements[1][0] = (uint32)(a->elements[0][1]);
  result.elements[1][1] = (uint32)(a->elements[1][1]);

  *out = result;
}

/*
Summary: get the trace of BMatrix2u32.
Returns: sum of the diagonal.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED uint32 blaze_matrix2u32_trace_get(const BMatrix2u32 *matrix) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  return (uint32)((uint64)matrix->elements[0][0] + (uint64)matrix->elements[1][1]);
}

/*
Summary: get the algebraic determinant of BMatrix2u32.
Returns: determinant in the component arithmetic.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED uint32 blaze_matrix2u32_determinant_get(const BMatrix2u32 *matrix) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  return (uint32)(((uint64)matrix->elements[0][0] * (uint64)matrix->elements[1][1]) -
                  ((uint64)matrix->elements[0][1] * (uint64)matrix->elements[1][0]));
}

/*
Summary: apply BMatrix2u32 to a column vector.
Ownership: pointers are borrowed; out may alias vector.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2u32_vector_apply(const BMatrix2u32 *matrix, const BVector2u32 *vector, BVector2u32 *out) {
  BVector2u32 result;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && vector != NULL && out != NULL, "Matrix/vector pointers must not be NULL");

  result.x = (uint32)(((uint64)matrix->elements[0][0] * (uint64)vector->x) + ((uint64)matrix->elements[0][1] * (uint64)vector->y));
  result.y = (uint32)(((uint64)matrix->elements[1][0] * (uint64)vector->x) + ((uint64)matrix->elements[1][1] * (uint64)vector->y));

  *out = result;
}

/*
Summary: construct the zero BMatrix2u64.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2u64_zero_make(BMatrix2u64 *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 0;
  out->elements[0][1] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 0;
}

/*
Summary: construct the identity BMatrix2u64.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2u64_identity_make(BMatrix2u64 *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 1;
  out->elements[0][1] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 1;
}

/*
Summary: add BMatrix2u64 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2u64_add(const BMatrix2u64 *a, const BMatrix2u64 *b, BMatrix2u64 *out) {
  BMatrix2u64 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = ((uint64)a->elements[0][0] + (uint64)b->elements[0][0]);
  result.elements[0][1] = ((uint64)a->elements[0][1] + (uint64)b->elements[0][1]);
  result.elements[1][0] = ((uint64)a->elements[1][0] + (uint64)b->elements[1][0]);
  result.elements[1][1] = ((uint64)a->elements[1][1] + (uint64)b->elements[1][1]);

  *out = result;
}

/*
Summary: subtract BMatrix2u64 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2u64_subtract(const BMatrix2u64 *a, const BMatrix2u64 *b, BMatrix2u64 *out) {
  BMatrix2u64 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = ((uint64)a->elements[0][0] - (uint64)b->elements[0][0]);
  result.elements[0][1] = ((uint64)a->elements[0][1] - (uint64)b->elements[0][1]);
  result.elements[1][0] = ((uint64)a->elements[1][0] - (uint64)b->elements[1][0]);
  result.elements[1][1] = ((uint64)a->elements[1][1] - (uint64)b->elements[1][1]);

  *out = result;
}

/*
Summary: multiply scalar BMatrix2u64 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2u64_multiply_scalar(const BMatrix2u64 *a, uint64 scalar, BMatrix2u64 *out) {
  BMatrix2u64 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = ((uint64)a->elements[0][0] * scalar);
  result.elements[0][1] = ((uint64)a->elements[0][1] * scalar);
  result.elements[1][0] = ((uint64)a->elements[1][0] * scalar);
  result.elements[1][1] = ((uint64)a->elements[1][1] * scalar);

  *out = result;
}

/*
Summary: multiply BMatrix2u64 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2u64_multiply(const BMatrix2u64 *a, const BMatrix2u64 *b, BMatrix2u64 *out) {
  BMatrix2u64 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (((uint64)a->elements[0][0] * (uint64)b->elements[0][0]) + ((uint64)a->elements[0][1] * (uint64)b->elements[1][0]));
  result.elements[0][1] = (((uint64)a->elements[0][0] * (uint64)b->elements[0][1]) + ((uint64)a->elements[0][1] * (uint64)b->elements[1][1]));
  result.elements[1][0] = (((uint64)a->elements[1][0] * (uint64)b->elements[0][0]) + ((uint64)a->elements[1][1] * (uint64)b->elements[1][0]));
  result.elements[1][1] = (((uint64)a->elements[1][0] * (uint64)b->elements[0][1]) + ((uint64)a->elements[1][1] * (uint64)b->elements[1][1]));

  *out = result;
}

/*
Summary: transpose BMatrix2u64 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2u64_transpose(const BMatrix2u64 *a, BMatrix2u64 *out) {
  BMatrix2u64 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = (uint64)(a->elements[0][0]);
  result.elements[0][1] = (uint64)(a->elements[1][0]);
  result.elements[1][0] = (uint64)(a->elements[0][1]);
  result.elements[1][1] = (uint64)(a->elements[1][1]);

  *out = result;
}

/*
Summary: get the trace of BMatrix2u64.
Returns: sum of the diagonal.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED uint64 blaze_matrix2u64_trace_get(const BMatrix2u64 *matrix) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  return ((uint64)matrix->elements[0][0] + (uint64)matrix->elements[1][1]);
}

/*
Summary: get the algebraic determinant of BMatrix2u64.
Returns: determinant in the component arithmetic.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED uint64 blaze_matrix2u64_determinant_get(const BMatrix2u64 *matrix) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  return (((uint64)matrix->elements[0][0] * (uint64)matrix->elements[1][1]) - ((uint64)matrix->elements[0][1] * (uint64)matrix->elements[1][0]));
}

/*
Summary: apply BMatrix2u64 to a column vector.
Ownership: pointers are borrowed; out may alias vector.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix2u64_vector_apply(const BMatrix2u64 *matrix, const BVector2u64 *vector, BVector2u64 *out) {
  BVector2u64 result;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && vector != NULL && out != NULL, "Matrix/vector pointers must not be NULL");

  result.x = (((uint64)matrix->elements[0][0] * (uint64)vector->x) + ((uint64)matrix->elements[0][1] * (uint64)vector->y));
  result.y = (((uint64)matrix->elements[1][0] * (uint64)vector->x) + ((uint64)matrix->elements[1][1] * (uint64)vector->y));

  *out = result;
}

/*
Summary: BMatrix3 values with the selected component type.
*/
#define B_MATRIX3(component_type, label)                                                                                                             \
  typedef struct BMatrix3##label {                                                                                                                   \
    component_type elements[3][3];                                                                                                                   \
  } BMatrix3##label;

B_MATRIX3(real32, f32)
B_MATRIX3(real64, f64)
B_MATRIX3(int8, i8)
B_MATRIX3(int16, i16)
B_MATRIX3(int32, i32)
B_MATRIX3(int64, i64)
B_MATRIX3(uint8, u8)
B_MATRIX3(uint16, u16)
B_MATRIX3(uint32, u32)
B_MATRIX3(uint64, u64)

#undef B_MATRIX3

#if NEXUS_FLOAT_DOUBLE_PRECISION
typedef BMatrix3f64 BMatrix3f;
#else
typedef BMatrix3f32 BMatrix3f;
#endif

/*
Summary: construct the zero BMatrix3f.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3f_zero_make(BMatrix3f *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 0;
  out->elements[0][1] = 0;
  out->elements[0][2] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 0;
  out->elements[1][2] = 0;
  out->elements[2][0] = 0;
  out->elements[2][1] = 0;
  out->elements[2][2] = 0;
}

/*
Summary: construct the identity BMatrix3f.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3f_identity_make(BMatrix3f *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 1;
  out->elements[0][1] = 0;
  out->elements[0][2] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 1;
  out->elements[1][2] = 0;
  out->elements[2][0] = 0;
  out->elements[2][1] = 0;
  out->elements[2][2] = 1;
}

/*
Summary: add BMatrix3f values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3f_add(const BMatrix3f *a, const BMatrix3f *b, BMatrix3f *out) {
  BMatrix3f result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = ((f_real)a->elements[0][0] + (f_real)b->elements[0][0]);
  result.elements[0][1] = ((f_real)a->elements[0][1] + (f_real)b->elements[0][1]);
  result.elements[0][2] = ((f_real)a->elements[0][2] + (f_real)b->elements[0][2]);
  result.elements[1][0] = ((f_real)a->elements[1][0] + (f_real)b->elements[1][0]);
  result.elements[1][1] = ((f_real)a->elements[1][1] + (f_real)b->elements[1][1]);
  result.elements[1][2] = ((f_real)a->elements[1][2] + (f_real)b->elements[1][2]);
  result.elements[2][0] = ((f_real)a->elements[2][0] + (f_real)b->elements[2][0]);
  result.elements[2][1] = ((f_real)a->elements[2][1] + (f_real)b->elements[2][1]);
  result.elements[2][2] = ((f_real)a->elements[2][2] + (f_real)b->elements[2][2]);

  *out = result;
}

/*
Summary: subtract BMatrix3f values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3f_subtract(const BMatrix3f *a, const BMatrix3f *b, BMatrix3f *out) {
  BMatrix3f result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = ((f_real)a->elements[0][0] - (f_real)b->elements[0][0]);
  result.elements[0][1] = ((f_real)a->elements[0][1] - (f_real)b->elements[0][1]);
  result.elements[0][2] = ((f_real)a->elements[0][2] - (f_real)b->elements[0][2]);
  result.elements[1][0] = ((f_real)a->elements[1][0] - (f_real)b->elements[1][0]);
  result.elements[1][1] = ((f_real)a->elements[1][1] - (f_real)b->elements[1][1]);
  result.elements[1][2] = ((f_real)a->elements[1][2] - (f_real)b->elements[1][2]);
  result.elements[2][0] = ((f_real)a->elements[2][0] - (f_real)b->elements[2][0]);
  result.elements[2][1] = ((f_real)a->elements[2][1] - (f_real)b->elements[2][1]);
  result.elements[2][2] = ((f_real)a->elements[2][2] - (f_real)b->elements[2][2]);

  *out = result;
}

/*
Summary: multiply scalar BMatrix3f values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3f_multiply_scalar(const BMatrix3f *a, f_real scalar, BMatrix3f *out) {
  BMatrix3f result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = ((f_real)a->elements[0][0] * scalar);
  result.elements[0][1] = ((f_real)a->elements[0][1] * scalar);
  result.elements[0][2] = ((f_real)a->elements[0][2] * scalar);
  result.elements[1][0] = ((f_real)a->elements[1][0] * scalar);
  result.elements[1][1] = ((f_real)a->elements[1][1] * scalar);
  result.elements[1][2] = ((f_real)a->elements[1][2] * scalar);
  result.elements[2][0] = ((f_real)a->elements[2][0] * scalar);
  result.elements[2][1] = ((f_real)a->elements[2][1] * scalar);
  result.elements[2][2] = ((f_real)a->elements[2][2] * scalar);

  *out = result;
}

/*
Summary: multiply BMatrix3f values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3f_multiply(const BMatrix3f *a, const BMatrix3f *b, BMatrix3f *out) {
  BMatrix3f result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (((f_real)a->elements[0][0] * (f_real)b->elements[0][0]) + ((f_real)a->elements[0][1] * (f_real)b->elements[1][0]) +
                           ((f_real)a->elements[0][2] * (f_real)b->elements[2][0]));
  result.elements[0][1] = (((f_real)a->elements[0][0] * (f_real)b->elements[0][1]) + ((f_real)a->elements[0][1] * (f_real)b->elements[1][1]) +
                           ((f_real)a->elements[0][2] * (f_real)b->elements[2][1]));
  result.elements[0][2] = (((f_real)a->elements[0][0] * (f_real)b->elements[0][2]) + ((f_real)a->elements[0][1] * (f_real)b->elements[1][2]) +
                           ((f_real)a->elements[0][2] * (f_real)b->elements[2][2]));
  result.elements[1][0] = (((f_real)a->elements[1][0] * (f_real)b->elements[0][0]) + ((f_real)a->elements[1][1] * (f_real)b->elements[1][0]) +
                           ((f_real)a->elements[1][2] * (f_real)b->elements[2][0]));
  result.elements[1][1] = (((f_real)a->elements[1][0] * (f_real)b->elements[0][1]) + ((f_real)a->elements[1][1] * (f_real)b->elements[1][1]) +
                           ((f_real)a->elements[1][2] * (f_real)b->elements[2][1]));
  result.elements[1][2] = (((f_real)a->elements[1][0] * (f_real)b->elements[0][2]) + ((f_real)a->elements[1][1] * (f_real)b->elements[1][2]) +
                           ((f_real)a->elements[1][2] * (f_real)b->elements[2][2]));
  result.elements[2][0] = (((f_real)a->elements[2][0] * (f_real)b->elements[0][0]) + ((f_real)a->elements[2][1] * (f_real)b->elements[1][0]) +
                           ((f_real)a->elements[2][2] * (f_real)b->elements[2][0]));
  result.elements[2][1] = (((f_real)a->elements[2][0] * (f_real)b->elements[0][1]) + ((f_real)a->elements[2][1] * (f_real)b->elements[1][1]) +
                           ((f_real)a->elements[2][2] * (f_real)b->elements[2][1]));
  result.elements[2][2] = (((f_real)a->elements[2][0] * (f_real)b->elements[0][2]) + ((f_real)a->elements[2][1] * (f_real)b->elements[1][2]) +
                           ((f_real)a->elements[2][2] * (f_real)b->elements[2][2]));

  *out = result;
}

/*
Summary: transpose BMatrix3f values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3f_transpose(const BMatrix3f *a, BMatrix3f *out) {
  BMatrix3f result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = (f_real)(a->elements[0][0]);
  result.elements[0][1] = (f_real)(a->elements[1][0]);
  result.elements[0][2] = (f_real)(a->elements[2][0]);
  result.elements[1][0] = (f_real)(a->elements[0][1]);
  result.elements[1][1] = (f_real)(a->elements[1][1]);
  result.elements[1][2] = (f_real)(a->elements[2][1]);
  result.elements[2][0] = (f_real)(a->elements[0][2]);
  result.elements[2][1] = (f_real)(a->elements[1][2]);
  result.elements[2][2] = (f_real)(a->elements[2][2]);

  *out = result;
}

/*
Summary: get the trace of BMatrix3f.
Returns: sum of the diagonal.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED f_real blaze_matrix3f_trace_get(const BMatrix3f *matrix) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  return ((f_real)matrix->elements[0][0] + (f_real)matrix->elements[1][1] + (f_real)matrix->elements[2][2]);
}

/*
Summary: get the algebraic determinant of BMatrix3f.
Returns: determinant in the component arithmetic.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED f_real blaze_matrix3f_determinant_get(const BMatrix3f *matrix) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  return ((matrix->elements[0][0] * ((matrix->elements[1][1] * matrix->elements[2][2]) - (matrix->elements[1][2] * matrix->elements[2][1]))) -
          (matrix->elements[0][1] * ((matrix->elements[1][0] * matrix->elements[2][2]) - (matrix->elements[1][2] * matrix->elements[2][0]))) +
          (matrix->elements[0][2] * ((matrix->elements[1][0] * matrix->elements[2][1]) - (matrix->elements[1][1] * matrix->elements[2][0]))));
}

/*
Summary: apply BMatrix3f to a column vector.
Ownership: pointers are borrowed; out may alias vector.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3f_vector_apply(const BMatrix3f *matrix, const BVector3f *vector, BVector3f *out) {
  BVector3f result;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && vector != NULL && out != NULL, "Matrix/vector pointers must not be NULL");

  result.x = (((f_real)matrix->elements[0][0] * (f_real)vector->x) + ((f_real)matrix->elements[0][1] * (f_real)vector->y) +
              ((f_real)matrix->elements[0][2] * (f_real)vector->z));
  result.y = (((f_real)matrix->elements[1][0] * (f_real)vector->x) + ((f_real)matrix->elements[1][1] * (f_real)vector->y) +
              ((f_real)matrix->elements[1][2] * (f_real)vector->z));
  result.z = (((f_real)matrix->elements[2][0] * (f_real)vector->x) + ((f_real)matrix->elements[2][1] * (f_real)vector->y) +
              ((f_real)matrix->elements[2][2] * (f_real)vector->z));

  *out = result;
}

/*
Summary: construct the zero BMatrix3f32.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3f32_zero_make(BMatrix3f32 *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 0;
  out->elements[0][1] = 0;
  out->elements[0][2] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 0;
  out->elements[1][2] = 0;
  out->elements[2][0] = 0;
  out->elements[2][1] = 0;
  out->elements[2][2] = 0;
}

/*
Summary: construct the identity BMatrix3f32.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3f32_identity_make(BMatrix3f32 *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 1;
  out->elements[0][1] = 0;
  out->elements[0][2] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 1;
  out->elements[1][2] = 0;
  out->elements[2][0] = 0;
  out->elements[2][1] = 0;
  out->elements[2][2] = 1;
}

/*
Summary: add BMatrix3f32 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3f32_add(const BMatrix3f32 *a, const BMatrix3f32 *b, BMatrix3f32 *out) {
  BMatrix3f32 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = ((real32)a->elements[0][0] + (real32)b->elements[0][0]);
  result.elements[0][1] = ((real32)a->elements[0][1] + (real32)b->elements[0][1]);
  result.elements[0][2] = ((real32)a->elements[0][2] + (real32)b->elements[0][2]);
  result.elements[1][0] = ((real32)a->elements[1][0] + (real32)b->elements[1][0]);
  result.elements[1][1] = ((real32)a->elements[1][1] + (real32)b->elements[1][1]);
  result.elements[1][2] = ((real32)a->elements[1][2] + (real32)b->elements[1][2]);
  result.elements[2][0] = ((real32)a->elements[2][0] + (real32)b->elements[2][0]);
  result.elements[2][1] = ((real32)a->elements[2][1] + (real32)b->elements[2][1]);
  result.elements[2][2] = ((real32)a->elements[2][2] + (real32)b->elements[2][2]);

  *out = result;
}

/*
Summary: subtract BMatrix3f32 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3f32_subtract(const BMatrix3f32 *a, const BMatrix3f32 *b, BMatrix3f32 *out) {
  BMatrix3f32 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = ((real32)a->elements[0][0] - (real32)b->elements[0][0]);
  result.elements[0][1] = ((real32)a->elements[0][1] - (real32)b->elements[0][1]);
  result.elements[0][2] = ((real32)a->elements[0][2] - (real32)b->elements[0][2]);
  result.elements[1][0] = ((real32)a->elements[1][0] - (real32)b->elements[1][0]);
  result.elements[1][1] = ((real32)a->elements[1][1] - (real32)b->elements[1][1]);
  result.elements[1][2] = ((real32)a->elements[1][2] - (real32)b->elements[1][2]);
  result.elements[2][0] = ((real32)a->elements[2][0] - (real32)b->elements[2][0]);
  result.elements[2][1] = ((real32)a->elements[2][1] - (real32)b->elements[2][1]);
  result.elements[2][2] = ((real32)a->elements[2][2] - (real32)b->elements[2][2]);

  *out = result;
}

/*
Summary: multiply scalar BMatrix3f32 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3f32_multiply_scalar(const BMatrix3f32 *a, real32 scalar, BMatrix3f32 *out) {
  BMatrix3f32 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = ((real32)a->elements[0][0] * scalar);
  result.elements[0][1] = ((real32)a->elements[0][1] * scalar);
  result.elements[0][2] = ((real32)a->elements[0][2] * scalar);
  result.elements[1][0] = ((real32)a->elements[1][0] * scalar);
  result.elements[1][1] = ((real32)a->elements[1][1] * scalar);
  result.elements[1][2] = ((real32)a->elements[1][2] * scalar);
  result.elements[2][0] = ((real32)a->elements[2][0] * scalar);
  result.elements[2][1] = ((real32)a->elements[2][1] * scalar);
  result.elements[2][2] = ((real32)a->elements[2][2] * scalar);

  *out = result;
}

/*
Summary: multiply BMatrix3f32 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3f32_multiply(const BMatrix3f32 *a, const BMatrix3f32 *b, BMatrix3f32 *out) {
  BMatrix3f32 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (((real32)a->elements[0][0] * (real32)b->elements[0][0]) + ((real32)a->elements[0][1] * (real32)b->elements[1][0]) +
                           ((real32)a->elements[0][2] * (real32)b->elements[2][0]));
  result.elements[0][1] = (((real32)a->elements[0][0] * (real32)b->elements[0][1]) + ((real32)a->elements[0][1] * (real32)b->elements[1][1]) +
                           ((real32)a->elements[0][2] * (real32)b->elements[2][1]));
  result.elements[0][2] = (((real32)a->elements[0][0] * (real32)b->elements[0][2]) + ((real32)a->elements[0][1] * (real32)b->elements[1][2]) +
                           ((real32)a->elements[0][2] * (real32)b->elements[2][2]));
  result.elements[1][0] = (((real32)a->elements[1][0] * (real32)b->elements[0][0]) + ((real32)a->elements[1][1] * (real32)b->elements[1][0]) +
                           ((real32)a->elements[1][2] * (real32)b->elements[2][0]));
  result.elements[1][1] = (((real32)a->elements[1][0] * (real32)b->elements[0][1]) + ((real32)a->elements[1][1] * (real32)b->elements[1][1]) +
                           ((real32)a->elements[1][2] * (real32)b->elements[2][1]));
  result.elements[1][2] = (((real32)a->elements[1][0] * (real32)b->elements[0][2]) + ((real32)a->elements[1][1] * (real32)b->elements[1][2]) +
                           ((real32)a->elements[1][2] * (real32)b->elements[2][2]));
  result.elements[2][0] = (((real32)a->elements[2][0] * (real32)b->elements[0][0]) + ((real32)a->elements[2][1] * (real32)b->elements[1][0]) +
                           ((real32)a->elements[2][2] * (real32)b->elements[2][0]));
  result.elements[2][1] = (((real32)a->elements[2][0] * (real32)b->elements[0][1]) + ((real32)a->elements[2][1] * (real32)b->elements[1][1]) +
                           ((real32)a->elements[2][2] * (real32)b->elements[2][1]));
  result.elements[2][2] = (((real32)a->elements[2][0] * (real32)b->elements[0][2]) + ((real32)a->elements[2][1] * (real32)b->elements[1][2]) +
                           ((real32)a->elements[2][2] * (real32)b->elements[2][2]));

  *out = result;
}

/*
Summary: transpose BMatrix3f32 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3f32_transpose(const BMatrix3f32 *a, BMatrix3f32 *out) {
  BMatrix3f32 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = (real32)(a->elements[0][0]);
  result.elements[0][1] = (real32)(a->elements[1][0]);
  result.elements[0][2] = (real32)(a->elements[2][0]);
  result.elements[1][0] = (real32)(a->elements[0][1]);
  result.elements[1][1] = (real32)(a->elements[1][1]);
  result.elements[1][2] = (real32)(a->elements[2][1]);
  result.elements[2][0] = (real32)(a->elements[0][2]);
  result.elements[2][1] = (real32)(a->elements[1][2]);
  result.elements[2][2] = (real32)(a->elements[2][2]);

  *out = result;
}

/*
Summary: get the trace of BMatrix3f32.
Returns: sum of the diagonal.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED real32 blaze_matrix3f32_trace_get(const BMatrix3f32 *matrix) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  return ((real32)matrix->elements[0][0] + (real32)matrix->elements[1][1] + (real32)matrix->elements[2][2]);
}

/*
Summary: get the algebraic determinant of BMatrix3f32.
Returns: determinant in the component arithmetic.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED real32 blaze_matrix3f32_determinant_get(const BMatrix3f32 *matrix) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  return ((matrix->elements[0][0] * ((matrix->elements[1][1] * matrix->elements[2][2]) - (matrix->elements[1][2] * matrix->elements[2][1]))) -
          (matrix->elements[0][1] * ((matrix->elements[1][0] * matrix->elements[2][2]) - (matrix->elements[1][2] * matrix->elements[2][0]))) +
          (matrix->elements[0][2] * ((matrix->elements[1][0] * matrix->elements[2][1]) - (matrix->elements[1][1] * matrix->elements[2][0]))));
}

/*
Summary: apply BMatrix3f32 to a column vector.
Ownership: pointers are borrowed; out may alias vector.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3f32_vector_apply(const BMatrix3f32 *matrix, const BVector3f32 *vector, BVector3f32 *out) {
  BVector3f32 result;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && vector != NULL && out != NULL, "Matrix/vector pointers must not be NULL");

  result.x = (((real32)matrix->elements[0][0] * (real32)vector->x) + ((real32)matrix->elements[0][1] * (real32)vector->y) +
              ((real32)matrix->elements[0][2] * (real32)vector->z));
  result.y = (((real32)matrix->elements[1][0] * (real32)vector->x) + ((real32)matrix->elements[1][1] * (real32)vector->y) +
              ((real32)matrix->elements[1][2] * (real32)vector->z));
  result.z = (((real32)matrix->elements[2][0] * (real32)vector->x) + ((real32)matrix->elements[2][1] * (real32)vector->y) +
              ((real32)matrix->elements[2][2] * (real32)vector->z));

  *out = result;
}

/*
Summary: solve a BMatrix3f32 using partial pivoting.
Description: finite inputs only; output is committed only on success.
Returns: FALSE for singular, non-finite, or overflowing arithmetic.
Ownership: pointers are borrowed; output may alias input.
Errors: NULL pointers assert.
*/
extern boolean blaze_matrix3f32_solve(const BMatrix3f32 *matrix, const BVector3f32 *right, BVector3f32 *out);

/*
Summary: invert a BMatrix3f32 using partial pivoting.
Description: finite inputs only; output is committed only on success.
Returns: FALSE for singular, non-finite, or overflowing arithmetic.
Ownership: pointers are borrowed; output may alias input.
Errors: NULL pointers assert.
*/
extern boolean blaze_matrix3f32_invert(const BMatrix3f32 *matrix, BMatrix3f32 *out);

/*
Summary: construct the zero BMatrix3f64.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3f64_zero_make(BMatrix3f64 *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 0;
  out->elements[0][1] = 0;
  out->elements[0][2] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 0;
  out->elements[1][2] = 0;
  out->elements[2][0] = 0;
  out->elements[2][1] = 0;
  out->elements[2][2] = 0;
}

/*
Summary: construct the identity BMatrix3f64.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3f64_identity_make(BMatrix3f64 *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 1;
  out->elements[0][1] = 0;
  out->elements[0][2] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 1;
  out->elements[1][2] = 0;
  out->elements[2][0] = 0;
  out->elements[2][1] = 0;
  out->elements[2][2] = 1;
}

/*
Summary: add BMatrix3f64 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3f64_add(const BMatrix3f64 *a, const BMatrix3f64 *b, BMatrix3f64 *out) {
  BMatrix3f64 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = ((real64)a->elements[0][0] + (real64)b->elements[0][0]);
  result.elements[0][1] = ((real64)a->elements[0][1] + (real64)b->elements[0][1]);
  result.elements[0][2] = ((real64)a->elements[0][2] + (real64)b->elements[0][2]);
  result.elements[1][0] = ((real64)a->elements[1][0] + (real64)b->elements[1][0]);
  result.elements[1][1] = ((real64)a->elements[1][1] + (real64)b->elements[1][1]);
  result.elements[1][2] = ((real64)a->elements[1][2] + (real64)b->elements[1][2]);
  result.elements[2][0] = ((real64)a->elements[2][0] + (real64)b->elements[2][0]);
  result.elements[2][1] = ((real64)a->elements[2][1] + (real64)b->elements[2][1]);
  result.elements[2][2] = ((real64)a->elements[2][2] + (real64)b->elements[2][2]);

  *out = result;
}

/*
Summary: subtract BMatrix3f64 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3f64_subtract(const BMatrix3f64 *a, const BMatrix3f64 *b, BMatrix3f64 *out) {
  BMatrix3f64 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = ((real64)a->elements[0][0] - (real64)b->elements[0][0]);
  result.elements[0][1] = ((real64)a->elements[0][1] - (real64)b->elements[0][1]);
  result.elements[0][2] = ((real64)a->elements[0][2] - (real64)b->elements[0][2]);
  result.elements[1][0] = ((real64)a->elements[1][0] - (real64)b->elements[1][0]);
  result.elements[1][1] = ((real64)a->elements[1][1] - (real64)b->elements[1][1]);
  result.elements[1][2] = ((real64)a->elements[1][2] - (real64)b->elements[1][2]);
  result.elements[2][0] = ((real64)a->elements[2][0] - (real64)b->elements[2][0]);
  result.elements[2][1] = ((real64)a->elements[2][1] - (real64)b->elements[2][1]);
  result.elements[2][2] = ((real64)a->elements[2][2] - (real64)b->elements[2][2]);

  *out = result;
}

/*
Summary: multiply scalar BMatrix3f64 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3f64_multiply_scalar(const BMatrix3f64 *a, real64 scalar, BMatrix3f64 *out) {
  BMatrix3f64 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = ((real64)a->elements[0][0] * scalar);
  result.elements[0][1] = ((real64)a->elements[0][1] * scalar);
  result.elements[0][2] = ((real64)a->elements[0][2] * scalar);
  result.elements[1][0] = ((real64)a->elements[1][0] * scalar);
  result.elements[1][1] = ((real64)a->elements[1][1] * scalar);
  result.elements[1][2] = ((real64)a->elements[1][2] * scalar);
  result.elements[2][0] = ((real64)a->elements[2][0] * scalar);
  result.elements[2][1] = ((real64)a->elements[2][1] * scalar);
  result.elements[2][2] = ((real64)a->elements[2][2] * scalar);

  *out = result;
}

/*
Summary: multiply BMatrix3f64 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3f64_multiply(const BMatrix3f64 *a, const BMatrix3f64 *b, BMatrix3f64 *out) {
  BMatrix3f64 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (((real64)a->elements[0][0] * (real64)b->elements[0][0]) + ((real64)a->elements[0][1] * (real64)b->elements[1][0]) +
                           ((real64)a->elements[0][2] * (real64)b->elements[2][0]));
  result.elements[0][1] = (((real64)a->elements[0][0] * (real64)b->elements[0][1]) + ((real64)a->elements[0][1] * (real64)b->elements[1][1]) +
                           ((real64)a->elements[0][2] * (real64)b->elements[2][1]));
  result.elements[0][2] = (((real64)a->elements[0][0] * (real64)b->elements[0][2]) + ((real64)a->elements[0][1] * (real64)b->elements[1][2]) +
                           ((real64)a->elements[0][2] * (real64)b->elements[2][2]));
  result.elements[1][0] = (((real64)a->elements[1][0] * (real64)b->elements[0][0]) + ((real64)a->elements[1][1] * (real64)b->elements[1][0]) +
                           ((real64)a->elements[1][2] * (real64)b->elements[2][0]));
  result.elements[1][1] = (((real64)a->elements[1][0] * (real64)b->elements[0][1]) + ((real64)a->elements[1][1] * (real64)b->elements[1][1]) +
                           ((real64)a->elements[1][2] * (real64)b->elements[2][1]));
  result.elements[1][2] = (((real64)a->elements[1][0] * (real64)b->elements[0][2]) + ((real64)a->elements[1][1] * (real64)b->elements[1][2]) +
                           ((real64)a->elements[1][2] * (real64)b->elements[2][2]));
  result.elements[2][0] = (((real64)a->elements[2][0] * (real64)b->elements[0][0]) + ((real64)a->elements[2][1] * (real64)b->elements[1][0]) +
                           ((real64)a->elements[2][2] * (real64)b->elements[2][0]));
  result.elements[2][1] = (((real64)a->elements[2][0] * (real64)b->elements[0][1]) + ((real64)a->elements[2][1] * (real64)b->elements[1][1]) +
                           ((real64)a->elements[2][2] * (real64)b->elements[2][1]));
  result.elements[2][2] = (((real64)a->elements[2][0] * (real64)b->elements[0][2]) + ((real64)a->elements[2][1] * (real64)b->elements[1][2]) +
                           ((real64)a->elements[2][2] * (real64)b->elements[2][2]));

  *out = result;
}

/*
Summary: transpose BMatrix3f64 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3f64_transpose(const BMatrix3f64 *a, BMatrix3f64 *out) {
  BMatrix3f64 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = (real64)(a->elements[0][0]);
  result.elements[0][1] = (real64)(a->elements[1][0]);
  result.elements[0][2] = (real64)(a->elements[2][0]);
  result.elements[1][0] = (real64)(a->elements[0][1]);
  result.elements[1][1] = (real64)(a->elements[1][1]);
  result.elements[1][2] = (real64)(a->elements[2][1]);
  result.elements[2][0] = (real64)(a->elements[0][2]);
  result.elements[2][1] = (real64)(a->elements[1][2]);
  result.elements[2][2] = (real64)(a->elements[2][2]);

  *out = result;
}

/*
Summary: get the trace of BMatrix3f64.
Returns: sum of the diagonal.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_matrix3f64_trace_get(const BMatrix3f64 *matrix) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  return ((real64)matrix->elements[0][0] + (real64)matrix->elements[1][1] + (real64)matrix->elements[2][2]);
}

/*
Summary: get the algebraic determinant of BMatrix3f64.
Returns: determinant in the component arithmetic.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_matrix3f64_determinant_get(const BMatrix3f64 *matrix) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  return ((matrix->elements[0][0] * ((matrix->elements[1][1] * matrix->elements[2][2]) - (matrix->elements[1][2] * matrix->elements[2][1]))) -
          (matrix->elements[0][1] * ((matrix->elements[1][0] * matrix->elements[2][2]) - (matrix->elements[1][2] * matrix->elements[2][0]))) +
          (matrix->elements[0][2] * ((matrix->elements[1][0] * matrix->elements[2][1]) - (matrix->elements[1][1] * matrix->elements[2][0]))));
}

/*
Summary: apply BMatrix3f64 to a column vector.
Ownership: pointers are borrowed; out may alias vector.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3f64_vector_apply(const BMatrix3f64 *matrix, const BVector3f64 *vector, BVector3f64 *out) {
  BVector3f64 result;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && vector != NULL && out != NULL, "Matrix/vector pointers must not be NULL");

  result.x = (((real64)matrix->elements[0][0] * (real64)vector->x) + ((real64)matrix->elements[0][1] * (real64)vector->y) +
              ((real64)matrix->elements[0][2] * (real64)vector->z));
  result.y = (((real64)matrix->elements[1][0] * (real64)vector->x) + ((real64)matrix->elements[1][1] * (real64)vector->y) +
              ((real64)matrix->elements[1][2] * (real64)vector->z));
  result.z = (((real64)matrix->elements[2][0] * (real64)vector->x) + ((real64)matrix->elements[2][1] * (real64)vector->y) +
              ((real64)matrix->elements[2][2] * (real64)vector->z));

  *out = result;
}

/*
Summary: solve a BMatrix3f64 using partial pivoting.
Description: finite inputs only; output is committed only on success.
Returns: FALSE for singular, non-finite, or overflowing arithmetic.
Ownership: pointers are borrowed; output may alias input.
Errors: NULL pointers assert.
*/
extern boolean blaze_matrix3f64_solve(const BMatrix3f64 *matrix, const BVector3f64 *right, BVector3f64 *out);

/*
Summary: invert a BMatrix3f64 using partial pivoting.
Description: finite inputs only; output is committed only on success.
Returns: FALSE for singular, non-finite, or overflowing arithmetic.
Ownership: pointers are borrowed; output may alias input.
Errors: NULL pointers assert.
*/
extern boolean blaze_matrix3f64_invert(const BMatrix3f64 *matrix, BMatrix3f64 *out);

/*
Summary: construct the zero BMatrix3i8.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3i8_zero_make(BMatrix3i8 *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 0;
  out->elements[0][1] = 0;
  out->elements[0][2] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 0;
  out->elements[1][2] = 0;
  out->elements[2][0] = 0;
  out->elements[2][1] = 0;
  out->elements[2][2] = 0;
}

/*
Summary: construct the identity BMatrix3i8.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3i8_identity_make(BMatrix3i8 *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 1;
  out->elements[0][1] = 0;
  out->elements[0][2] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 1;
  out->elements[1][2] = 0;
  out->elements[2][0] = 0;
  out->elements[2][1] = 0;
  out->elements[2][2] = 1;
}

/*
Summary: add BMatrix3i8 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3i8_add(const BMatrix3i8 *a, const BMatrix3i8 *b, BMatrix3i8 *out) {
  BMatrix3i8 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (int8)((int64)a->elements[0][0] + (int64)b->elements[0][0]);
  result.elements[0][1] = (int8)((int64)a->elements[0][1] + (int64)b->elements[0][1]);
  result.elements[0][2] = (int8)((int64)a->elements[0][2] + (int64)b->elements[0][2]);
  result.elements[1][0] = (int8)((int64)a->elements[1][0] + (int64)b->elements[1][0]);
  result.elements[1][1] = (int8)((int64)a->elements[1][1] + (int64)b->elements[1][1]);
  result.elements[1][2] = (int8)((int64)a->elements[1][2] + (int64)b->elements[1][2]);
  result.elements[2][0] = (int8)((int64)a->elements[2][0] + (int64)b->elements[2][0]);
  result.elements[2][1] = (int8)((int64)a->elements[2][1] + (int64)b->elements[2][1]);
  result.elements[2][2] = (int8)((int64)a->elements[2][2] + (int64)b->elements[2][2]);

  *out = result;
}

/*
Summary: subtract BMatrix3i8 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3i8_subtract(const BMatrix3i8 *a, const BMatrix3i8 *b, BMatrix3i8 *out) {
  BMatrix3i8 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (int8)((int64)a->elements[0][0] - (int64)b->elements[0][0]);
  result.elements[0][1] = (int8)((int64)a->elements[0][1] - (int64)b->elements[0][1]);
  result.elements[0][2] = (int8)((int64)a->elements[0][2] - (int64)b->elements[0][2]);
  result.elements[1][0] = (int8)((int64)a->elements[1][0] - (int64)b->elements[1][0]);
  result.elements[1][1] = (int8)((int64)a->elements[1][1] - (int64)b->elements[1][1]);
  result.elements[1][2] = (int8)((int64)a->elements[1][2] - (int64)b->elements[1][2]);
  result.elements[2][0] = (int8)((int64)a->elements[2][0] - (int64)b->elements[2][0]);
  result.elements[2][1] = (int8)((int64)a->elements[2][1] - (int64)b->elements[2][1]);
  result.elements[2][2] = (int8)((int64)a->elements[2][2] - (int64)b->elements[2][2]);

  *out = result;
}

/*
Summary: multiply scalar BMatrix3i8 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3i8_multiply_scalar(const BMatrix3i8 *a, int8 scalar, BMatrix3i8 *out) {
  BMatrix3i8 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = (int8)((int64)a->elements[0][0] * (int64)scalar);
  result.elements[0][1] = (int8)((int64)a->elements[0][1] * (int64)scalar);
  result.elements[0][2] = (int8)((int64)a->elements[0][2] * (int64)scalar);
  result.elements[1][0] = (int8)((int64)a->elements[1][0] * (int64)scalar);
  result.elements[1][1] = (int8)((int64)a->elements[1][1] * (int64)scalar);
  result.elements[1][2] = (int8)((int64)a->elements[1][2] * (int64)scalar);
  result.elements[2][0] = (int8)((int64)a->elements[2][0] * (int64)scalar);
  result.elements[2][1] = (int8)((int64)a->elements[2][1] * (int64)scalar);
  result.elements[2][2] = (int8)((int64)a->elements[2][2] * (int64)scalar);

  *out = result;
}

/*
Summary: multiply BMatrix3i8 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3i8_multiply(const BMatrix3i8 *a, const BMatrix3i8 *b, BMatrix3i8 *out) {
  BMatrix3i8 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (int8)(((int64)a->elements[0][0] * (int64)b->elements[0][0]) + ((int64)a->elements[0][1] * (int64)b->elements[1][0]) +
                                 ((int64)a->elements[0][2] * (int64)b->elements[2][0]));
  result.elements[0][1] = (int8)(((int64)a->elements[0][0] * (int64)b->elements[0][1]) + ((int64)a->elements[0][1] * (int64)b->elements[1][1]) +
                                 ((int64)a->elements[0][2] * (int64)b->elements[2][1]));
  result.elements[0][2] = (int8)(((int64)a->elements[0][0] * (int64)b->elements[0][2]) + ((int64)a->elements[0][1] * (int64)b->elements[1][2]) +
                                 ((int64)a->elements[0][2] * (int64)b->elements[2][2]));
  result.elements[1][0] = (int8)(((int64)a->elements[1][0] * (int64)b->elements[0][0]) + ((int64)a->elements[1][1] * (int64)b->elements[1][0]) +
                                 ((int64)a->elements[1][2] * (int64)b->elements[2][0]));
  result.elements[1][1] = (int8)(((int64)a->elements[1][0] * (int64)b->elements[0][1]) + ((int64)a->elements[1][1] * (int64)b->elements[1][1]) +
                                 ((int64)a->elements[1][2] * (int64)b->elements[2][1]));
  result.elements[1][2] = (int8)(((int64)a->elements[1][0] * (int64)b->elements[0][2]) + ((int64)a->elements[1][1] * (int64)b->elements[1][2]) +
                                 ((int64)a->elements[1][2] * (int64)b->elements[2][2]));
  result.elements[2][0] = (int8)(((int64)a->elements[2][0] * (int64)b->elements[0][0]) + ((int64)a->elements[2][1] * (int64)b->elements[1][0]) +
                                 ((int64)a->elements[2][2] * (int64)b->elements[2][0]));
  result.elements[2][1] = (int8)(((int64)a->elements[2][0] * (int64)b->elements[0][1]) + ((int64)a->elements[2][1] * (int64)b->elements[1][1]) +
                                 ((int64)a->elements[2][2] * (int64)b->elements[2][1]));
  result.elements[2][2] = (int8)(((int64)a->elements[2][0] * (int64)b->elements[0][2]) + ((int64)a->elements[2][1] * (int64)b->elements[1][2]) +
                                 ((int64)a->elements[2][2] * (int64)b->elements[2][2]));

  *out = result;
}

/*
Summary: transpose BMatrix3i8 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3i8_transpose(const BMatrix3i8 *a, BMatrix3i8 *out) {
  BMatrix3i8 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = (int8)(a->elements[0][0]);
  result.elements[0][1] = (int8)(a->elements[1][0]);
  result.elements[0][2] = (int8)(a->elements[2][0]);
  result.elements[1][0] = (int8)(a->elements[0][1]);
  result.elements[1][1] = (int8)(a->elements[1][1]);
  result.elements[1][2] = (int8)(a->elements[2][1]);
  result.elements[2][0] = (int8)(a->elements[0][2]);
  result.elements[2][1] = (int8)(a->elements[1][2]);
  result.elements[2][2] = (int8)(a->elements[2][2]);

  *out = result;
}

/*
Summary: get the trace of BMatrix3i8.
Returns: sum of the diagonal.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED int8 blaze_matrix3i8_trace_get(const BMatrix3i8 *matrix) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  return (int8)((int64)matrix->elements[0][0] + (int64)matrix->elements[1][1] + (int64)matrix->elements[2][2]);
}

/*
Summary: get the algebraic determinant of BMatrix3i8.
Returns: determinant in the component arithmetic.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED int8 blaze_matrix3i8_determinant_get(const BMatrix3i8 *matrix) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  return (int8)(((int64)matrix->elements[0][0] * (((int64)matrix->elements[1][1] * (int64)matrix->elements[2][2]) -
                                                  ((int64)matrix->elements[1][2] * (int64)matrix->elements[2][1]))) -
                ((int64)matrix->elements[0][1] * (((int64)matrix->elements[1][0] * (int64)matrix->elements[2][2]) -
                                                  ((int64)matrix->elements[1][2] * (int64)matrix->elements[2][0]))) +
                ((int64)matrix->elements[0][2] * (((int64)matrix->elements[1][0] * (int64)matrix->elements[2][1]) -
                                                  ((int64)matrix->elements[1][1] * (int64)matrix->elements[2][0]))));
}

/*
Summary: apply BMatrix3i8 to a column vector.
Ownership: pointers are borrowed; out may alias vector.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3i8_vector_apply(const BMatrix3i8 *matrix, const BVector3i8 *vector, BVector3i8 *out) {
  BVector3i8 result;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && vector != NULL && out != NULL, "Matrix/vector pointers must not be NULL");

  result.x = (int8)(((int64)matrix->elements[0][0] * (int64)vector->x) + ((int64)matrix->elements[0][1] * (int64)vector->y) +
                    ((int64)matrix->elements[0][2] * (int64)vector->z));
  result.y = (int8)(((int64)matrix->elements[1][0] * (int64)vector->x) + ((int64)matrix->elements[1][1] * (int64)vector->y) +
                    ((int64)matrix->elements[1][2] * (int64)vector->z));
  result.z = (int8)(((int64)matrix->elements[2][0] * (int64)vector->x) + ((int64)matrix->elements[2][1] * (int64)vector->y) +
                    ((int64)matrix->elements[2][2] * (int64)vector->z));

  *out = result;
}

/*
Summary: construct the zero BMatrix3i16.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3i16_zero_make(BMatrix3i16 *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 0;
  out->elements[0][1] = 0;
  out->elements[0][2] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 0;
  out->elements[1][2] = 0;
  out->elements[2][0] = 0;
  out->elements[2][1] = 0;
  out->elements[2][2] = 0;
}

/*
Summary: construct the identity BMatrix3i16.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3i16_identity_make(BMatrix3i16 *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 1;
  out->elements[0][1] = 0;
  out->elements[0][2] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 1;
  out->elements[1][2] = 0;
  out->elements[2][0] = 0;
  out->elements[2][1] = 0;
  out->elements[2][2] = 1;
}

/*
Summary: add BMatrix3i16 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3i16_add(const BMatrix3i16 *a, const BMatrix3i16 *b, BMatrix3i16 *out) {
  BMatrix3i16 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (int16)((int64)a->elements[0][0] + (int64)b->elements[0][0]);
  result.elements[0][1] = (int16)((int64)a->elements[0][1] + (int64)b->elements[0][1]);
  result.elements[0][2] = (int16)((int64)a->elements[0][2] + (int64)b->elements[0][2]);
  result.elements[1][0] = (int16)((int64)a->elements[1][0] + (int64)b->elements[1][0]);
  result.elements[1][1] = (int16)((int64)a->elements[1][1] + (int64)b->elements[1][1]);
  result.elements[1][2] = (int16)((int64)a->elements[1][2] + (int64)b->elements[1][2]);
  result.elements[2][0] = (int16)((int64)a->elements[2][0] + (int64)b->elements[2][0]);
  result.elements[2][1] = (int16)((int64)a->elements[2][1] + (int64)b->elements[2][1]);
  result.elements[2][2] = (int16)((int64)a->elements[2][2] + (int64)b->elements[2][2]);

  *out = result;
}

/*
Summary: subtract BMatrix3i16 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3i16_subtract(const BMatrix3i16 *a, const BMatrix3i16 *b, BMatrix3i16 *out) {
  BMatrix3i16 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (int16)((int64)a->elements[0][0] - (int64)b->elements[0][0]);
  result.elements[0][1] = (int16)((int64)a->elements[0][1] - (int64)b->elements[0][1]);
  result.elements[0][2] = (int16)((int64)a->elements[0][2] - (int64)b->elements[0][2]);
  result.elements[1][0] = (int16)((int64)a->elements[1][0] - (int64)b->elements[1][0]);
  result.elements[1][1] = (int16)((int64)a->elements[1][1] - (int64)b->elements[1][1]);
  result.elements[1][2] = (int16)((int64)a->elements[1][2] - (int64)b->elements[1][2]);
  result.elements[2][0] = (int16)((int64)a->elements[2][0] - (int64)b->elements[2][0]);
  result.elements[2][1] = (int16)((int64)a->elements[2][1] - (int64)b->elements[2][1]);
  result.elements[2][2] = (int16)((int64)a->elements[2][2] - (int64)b->elements[2][2]);

  *out = result;
}

/*
Summary: multiply scalar BMatrix3i16 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3i16_multiply_scalar(const BMatrix3i16 *a, int16 scalar, BMatrix3i16 *out) {
  BMatrix3i16 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = (int16)((int64)a->elements[0][0] * (int64)scalar);
  result.elements[0][1] = (int16)((int64)a->elements[0][1] * (int64)scalar);
  result.elements[0][2] = (int16)((int64)a->elements[0][2] * (int64)scalar);
  result.elements[1][0] = (int16)((int64)a->elements[1][0] * (int64)scalar);
  result.elements[1][1] = (int16)((int64)a->elements[1][1] * (int64)scalar);
  result.elements[1][2] = (int16)((int64)a->elements[1][2] * (int64)scalar);
  result.elements[2][0] = (int16)((int64)a->elements[2][0] * (int64)scalar);
  result.elements[2][1] = (int16)((int64)a->elements[2][1] * (int64)scalar);
  result.elements[2][2] = (int16)((int64)a->elements[2][2] * (int64)scalar);

  *out = result;
}

/*
Summary: multiply BMatrix3i16 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3i16_multiply(const BMatrix3i16 *a, const BMatrix3i16 *b, BMatrix3i16 *out) {
  BMatrix3i16 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (int16)(((int64)a->elements[0][0] * (int64)b->elements[0][0]) + ((int64)a->elements[0][1] * (int64)b->elements[1][0]) +
                                  ((int64)a->elements[0][2] * (int64)b->elements[2][0]));
  result.elements[0][1] = (int16)(((int64)a->elements[0][0] * (int64)b->elements[0][1]) + ((int64)a->elements[0][1] * (int64)b->elements[1][1]) +
                                  ((int64)a->elements[0][2] * (int64)b->elements[2][1]));
  result.elements[0][2] = (int16)(((int64)a->elements[0][0] * (int64)b->elements[0][2]) + ((int64)a->elements[0][1] * (int64)b->elements[1][2]) +
                                  ((int64)a->elements[0][2] * (int64)b->elements[2][2]));
  result.elements[1][0] = (int16)(((int64)a->elements[1][0] * (int64)b->elements[0][0]) + ((int64)a->elements[1][1] * (int64)b->elements[1][0]) +
                                  ((int64)a->elements[1][2] * (int64)b->elements[2][0]));
  result.elements[1][1] = (int16)(((int64)a->elements[1][0] * (int64)b->elements[0][1]) + ((int64)a->elements[1][1] * (int64)b->elements[1][1]) +
                                  ((int64)a->elements[1][2] * (int64)b->elements[2][1]));
  result.elements[1][2] = (int16)(((int64)a->elements[1][0] * (int64)b->elements[0][2]) + ((int64)a->elements[1][1] * (int64)b->elements[1][2]) +
                                  ((int64)a->elements[1][2] * (int64)b->elements[2][2]));
  result.elements[2][0] = (int16)(((int64)a->elements[2][0] * (int64)b->elements[0][0]) + ((int64)a->elements[2][1] * (int64)b->elements[1][0]) +
                                  ((int64)a->elements[2][2] * (int64)b->elements[2][0]));
  result.elements[2][1] = (int16)(((int64)a->elements[2][0] * (int64)b->elements[0][1]) + ((int64)a->elements[2][1] * (int64)b->elements[1][1]) +
                                  ((int64)a->elements[2][2] * (int64)b->elements[2][1]));
  result.elements[2][2] = (int16)(((int64)a->elements[2][0] * (int64)b->elements[0][2]) + ((int64)a->elements[2][1] * (int64)b->elements[1][2]) +
                                  ((int64)a->elements[2][2] * (int64)b->elements[2][2]));

  *out = result;
}

/*
Summary: transpose BMatrix3i16 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3i16_transpose(const BMatrix3i16 *a, BMatrix3i16 *out) {
  BMatrix3i16 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = (int16)(a->elements[0][0]);
  result.elements[0][1] = (int16)(a->elements[1][0]);
  result.elements[0][2] = (int16)(a->elements[2][0]);
  result.elements[1][0] = (int16)(a->elements[0][1]);
  result.elements[1][1] = (int16)(a->elements[1][1]);
  result.elements[1][2] = (int16)(a->elements[2][1]);
  result.elements[2][0] = (int16)(a->elements[0][2]);
  result.elements[2][1] = (int16)(a->elements[1][2]);
  result.elements[2][2] = (int16)(a->elements[2][2]);

  *out = result;
}

/*
Summary: get the trace of BMatrix3i16.
Returns: sum of the diagonal.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED int16 blaze_matrix3i16_trace_get(const BMatrix3i16 *matrix) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  return (int16)((int64)matrix->elements[0][0] + (int64)matrix->elements[1][1] + (int64)matrix->elements[2][2]);
}

/*
Summary: get the algebraic determinant of BMatrix3i16.
Returns: determinant in the component arithmetic.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED int16 blaze_matrix3i16_determinant_get(const BMatrix3i16 *matrix) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  return (int16)(((int64)matrix->elements[0][0] * (((int64)matrix->elements[1][1] * (int64)matrix->elements[2][2]) -
                                                   ((int64)matrix->elements[1][2] * (int64)matrix->elements[2][1]))) -
                 ((int64)matrix->elements[0][1] * (((int64)matrix->elements[1][0] * (int64)matrix->elements[2][2]) -
                                                   ((int64)matrix->elements[1][2] * (int64)matrix->elements[2][0]))) +
                 ((int64)matrix->elements[0][2] * (((int64)matrix->elements[1][0] * (int64)matrix->elements[2][1]) -
                                                   ((int64)matrix->elements[1][1] * (int64)matrix->elements[2][0]))));
}

/*
Summary: apply BMatrix3i16 to a column vector.
Ownership: pointers are borrowed; out may alias vector.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3i16_vector_apply(const BMatrix3i16 *matrix, const BVector3i16 *vector, BVector3i16 *out) {
  BVector3i16 result;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && vector != NULL && out != NULL, "Matrix/vector pointers must not be NULL");

  result.x = (int16)(((int64)matrix->elements[0][0] * (int64)vector->x) + ((int64)matrix->elements[0][1] * (int64)vector->y) +
                     ((int64)matrix->elements[0][2] * (int64)vector->z));
  result.y = (int16)(((int64)matrix->elements[1][0] * (int64)vector->x) + ((int64)matrix->elements[1][1] * (int64)vector->y) +
                     ((int64)matrix->elements[1][2] * (int64)vector->z));
  result.z = (int16)(((int64)matrix->elements[2][0] * (int64)vector->x) + ((int64)matrix->elements[2][1] * (int64)vector->y) +
                     ((int64)matrix->elements[2][2] * (int64)vector->z));

  *out = result;
}

/*
Summary: construct the zero BMatrix3i32.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3i32_zero_make(BMatrix3i32 *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 0;
  out->elements[0][1] = 0;
  out->elements[0][2] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 0;
  out->elements[1][2] = 0;
  out->elements[2][0] = 0;
  out->elements[2][1] = 0;
  out->elements[2][2] = 0;
}

/*
Summary: construct the identity BMatrix3i32.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3i32_identity_make(BMatrix3i32 *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 1;
  out->elements[0][1] = 0;
  out->elements[0][2] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 1;
  out->elements[1][2] = 0;
  out->elements[2][0] = 0;
  out->elements[2][1] = 0;
  out->elements[2][2] = 1;
}

/*
Summary: add BMatrix3i32 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3i32_add(const BMatrix3i32 *a, const BMatrix3i32 *b, BMatrix3i32 *out) {
  BMatrix3i32 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (int32)((int64)a->elements[0][0] + (int64)b->elements[0][0]);
  result.elements[0][1] = (int32)((int64)a->elements[0][1] + (int64)b->elements[0][1]);
  result.elements[0][2] = (int32)((int64)a->elements[0][2] + (int64)b->elements[0][2]);
  result.elements[1][0] = (int32)((int64)a->elements[1][0] + (int64)b->elements[1][0]);
  result.elements[1][1] = (int32)((int64)a->elements[1][1] + (int64)b->elements[1][1]);
  result.elements[1][2] = (int32)((int64)a->elements[1][2] + (int64)b->elements[1][2]);
  result.elements[2][0] = (int32)((int64)a->elements[2][0] + (int64)b->elements[2][0]);
  result.elements[2][1] = (int32)((int64)a->elements[2][1] + (int64)b->elements[2][1]);
  result.elements[2][2] = (int32)((int64)a->elements[2][2] + (int64)b->elements[2][2]);

  *out = result;
}

/*
Summary: subtract BMatrix3i32 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3i32_subtract(const BMatrix3i32 *a, const BMatrix3i32 *b, BMatrix3i32 *out) {
  BMatrix3i32 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (int32)((int64)a->elements[0][0] - (int64)b->elements[0][0]);
  result.elements[0][1] = (int32)((int64)a->elements[0][1] - (int64)b->elements[0][1]);
  result.elements[0][2] = (int32)((int64)a->elements[0][2] - (int64)b->elements[0][2]);
  result.elements[1][0] = (int32)((int64)a->elements[1][0] - (int64)b->elements[1][0]);
  result.elements[1][1] = (int32)((int64)a->elements[1][1] - (int64)b->elements[1][1]);
  result.elements[1][2] = (int32)((int64)a->elements[1][2] - (int64)b->elements[1][2]);
  result.elements[2][0] = (int32)((int64)a->elements[2][0] - (int64)b->elements[2][0]);
  result.elements[2][1] = (int32)((int64)a->elements[2][1] - (int64)b->elements[2][1]);
  result.elements[2][2] = (int32)((int64)a->elements[2][2] - (int64)b->elements[2][2]);

  *out = result;
}

/*
Summary: multiply scalar BMatrix3i32 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3i32_multiply_scalar(const BMatrix3i32 *a, int32 scalar, BMatrix3i32 *out) {
  BMatrix3i32 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = (int32)((int64)a->elements[0][0] * (int64)scalar);
  result.elements[0][1] = (int32)((int64)a->elements[0][1] * (int64)scalar);
  result.elements[0][2] = (int32)((int64)a->elements[0][2] * (int64)scalar);
  result.elements[1][0] = (int32)((int64)a->elements[1][0] * (int64)scalar);
  result.elements[1][1] = (int32)((int64)a->elements[1][1] * (int64)scalar);
  result.elements[1][2] = (int32)((int64)a->elements[1][2] * (int64)scalar);
  result.elements[2][0] = (int32)((int64)a->elements[2][0] * (int64)scalar);
  result.elements[2][1] = (int32)((int64)a->elements[2][1] * (int64)scalar);
  result.elements[2][2] = (int32)((int64)a->elements[2][2] * (int64)scalar);

  *out = result;
}

/*
Summary: multiply BMatrix3i32 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3i32_multiply(const BMatrix3i32 *a, const BMatrix3i32 *b, BMatrix3i32 *out) {
  BMatrix3i32 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (int32)(((int64)a->elements[0][0] * (int64)b->elements[0][0]) + ((int64)a->elements[0][1] * (int64)b->elements[1][0]) +
                                  ((int64)a->elements[0][2] * (int64)b->elements[2][0]));
  result.elements[0][1] = (int32)(((int64)a->elements[0][0] * (int64)b->elements[0][1]) + ((int64)a->elements[0][1] * (int64)b->elements[1][1]) +
                                  ((int64)a->elements[0][2] * (int64)b->elements[2][1]));
  result.elements[0][2] = (int32)(((int64)a->elements[0][0] * (int64)b->elements[0][2]) + ((int64)a->elements[0][1] * (int64)b->elements[1][2]) +
                                  ((int64)a->elements[0][2] * (int64)b->elements[2][2]));
  result.elements[1][0] = (int32)(((int64)a->elements[1][0] * (int64)b->elements[0][0]) + ((int64)a->elements[1][1] * (int64)b->elements[1][0]) +
                                  ((int64)a->elements[1][2] * (int64)b->elements[2][0]));
  result.elements[1][1] = (int32)(((int64)a->elements[1][0] * (int64)b->elements[0][1]) + ((int64)a->elements[1][1] * (int64)b->elements[1][1]) +
                                  ((int64)a->elements[1][2] * (int64)b->elements[2][1]));
  result.elements[1][2] = (int32)(((int64)a->elements[1][0] * (int64)b->elements[0][2]) + ((int64)a->elements[1][1] * (int64)b->elements[1][2]) +
                                  ((int64)a->elements[1][2] * (int64)b->elements[2][2]));
  result.elements[2][0] = (int32)(((int64)a->elements[2][0] * (int64)b->elements[0][0]) + ((int64)a->elements[2][1] * (int64)b->elements[1][0]) +
                                  ((int64)a->elements[2][2] * (int64)b->elements[2][0]));
  result.elements[2][1] = (int32)(((int64)a->elements[2][0] * (int64)b->elements[0][1]) + ((int64)a->elements[2][1] * (int64)b->elements[1][1]) +
                                  ((int64)a->elements[2][2] * (int64)b->elements[2][1]));
  result.elements[2][2] = (int32)(((int64)a->elements[2][0] * (int64)b->elements[0][2]) + ((int64)a->elements[2][1] * (int64)b->elements[1][2]) +
                                  ((int64)a->elements[2][2] * (int64)b->elements[2][2]));

  *out = result;
}

/*
Summary: transpose BMatrix3i32 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3i32_transpose(const BMatrix3i32 *a, BMatrix3i32 *out) {
  BMatrix3i32 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = (int32)(a->elements[0][0]);
  result.elements[0][1] = (int32)(a->elements[1][0]);
  result.elements[0][2] = (int32)(a->elements[2][0]);
  result.elements[1][0] = (int32)(a->elements[0][1]);
  result.elements[1][1] = (int32)(a->elements[1][1]);
  result.elements[1][2] = (int32)(a->elements[2][1]);
  result.elements[2][0] = (int32)(a->elements[0][2]);
  result.elements[2][1] = (int32)(a->elements[1][2]);
  result.elements[2][2] = (int32)(a->elements[2][2]);

  *out = result;
}

/*
Summary: get the trace of BMatrix3i32.
Returns: sum of the diagonal.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED int32 blaze_matrix3i32_trace_get(const BMatrix3i32 *matrix) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  return (int32)((int64)matrix->elements[0][0] + (int64)matrix->elements[1][1] + (int64)matrix->elements[2][2]);
}

/*
Summary: get the algebraic determinant of BMatrix3i32.
Returns: determinant in the component arithmetic.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED int32 blaze_matrix3i32_determinant_get(const BMatrix3i32 *matrix) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  return (int32)(((int64)matrix->elements[0][0] * (((int64)matrix->elements[1][1] * (int64)matrix->elements[2][2]) -
                                                   ((int64)matrix->elements[1][2] * (int64)matrix->elements[2][1]))) -
                 ((int64)matrix->elements[0][1] * (((int64)matrix->elements[1][0] * (int64)matrix->elements[2][2]) -
                                                   ((int64)matrix->elements[1][2] * (int64)matrix->elements[2][0]))) +
                 ((int64)matrix->elements[0][2] * (((int64)matrix->elements[1][0] * (int64)matrix->elements[2][1]) -
                                                   ((int64)matrix->elements[1][1] * (int64)matrix->elements[2][0]))));
}

/*
Summary: apply BMatrix3i32 to a column vector.
Ownership: pointers are borrowed; out may alias vector.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3i32_vector_apply(const BMatrix3i32 *matrix, const BVector3i32 *vector, BVector3i32 *out) {
  BVector3i32 result;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && vector != NULL && out != NULL, "Matrix/vector pointers must not be NULL");

  result.x = (int32)(((int64)matrix->elements[0][0] * (int64)vector->x) + ((int64)matrix->elements[0][1] * (int64)vector->y) +
                     ((int64)matrix->elements[0][2] * (int64)vector->z));
  result.y = (int32)(((int64)matrix->elements[1][0] * (int64)vector->x) + ((int64)matrix->elements[1][1] * (int64)vector->y) +
                     ((int64)matrix->elements[1][2] * (int64)vector->z));
  result.z = (int32)(((int64)matrix->elements[2][0] * (int64)vector->x) + ((int64)matrix->elements[2][1] * (int64)vector->y) +
                     ((int64)matrix->elements[2][2] * (int64)vector->z));

  *out = result;
}

/*
Summary: construct the zero BMatrix3i64.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3i64_zero_make(BMatrix3i64 *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 0;
  out->elements[0][1] = 0;
  out->elements[0][2] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 0;
  out->elements[1][2] = 0;
  out->elements[2][0] = 0;
  out->elements[2][1] = 0;
  out->elements[2][2] = 0;
}

/*
Summary: construct the identity BMatrix3i64.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3i64_identity_make(BMatrix3i64 *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 1;
  out->elements[0][1] = 0;
  out->elements[0][2] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 1;
  out->elements[1][2] = 0;
  out->elements[2][0] = 0;
  out->elements[2][1] = 0;
  out->elements[2][2] = 1;
}

/*
Summary: add BMatrix3i64 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3i64_add(const BMatrix3i64 *a, const BMatrix3i64 *b, BMatrix3i64 *out) {
  BMatrix3i64 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = ((int64)a->elements[0][0] + (int64)b->elements[0][0]);
  result.elements[0][1] = ((int64)a->elements[0][1] + (int64)b->elements[0][1]);
  result.elements[0][2] = ((int64)a->elements[0][2] + (int64)b->elements[0][2]);
  result.elements[1][0] = ((int64)a->elements[1][0] + (int64)b->elements[1][0]);
  result.elements[1][1] = ((int64)a->elements[1][1] + (int64)b->elements[1][1]);
  result.elements[1][2] = ((int64)a->elements[1][2] + (int64)b->elements[1][2]);
  result.elements[2][0] = ((int64)a->elements[2][0] + (int64)b->elements[2][0]);
  result.elements[2][1] = ((int64)a->elements[2][1] + (int64)b->elements[2][1]);
  result.elements[2][2] = ((int64)a->elements[2][2] + (int64)b->elements[2][2]);

  *out = result;
}

/*
Summary: subtract BMatrix3i64 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3i64_subtract(const BMatrix3i64 *a, const BMatrix3i64 *b, BMatrix3i64 *out) {
  BMatrix3i64 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = ((int64)a->elements[0][0] - (int64)b->elements[0][0]);
  result.elements[0][1] = ((int64)a->elements[0][1] - (int64)b->elements[0][1]);
  result.elements[0][2] = ((int64)a->elements[0][2] - (int64)b->elements[0][2]);
  result.elements[1][0] = ((int64)a->elements[1][0] - (int64)b->elements[1][0]);
  result.elements[1][1] = ((int64)a->elements[1][1] - (int64)b->elements[1][1]);
  result.elements[1][2] = ((int64)a->elements[1][2] - (int64)b->elements[1][2]);
  result.elements[2][0] = ((int64)a->elements[2][0] - (int64)b->elements[2][0]);
  result.elements[2][1] = ((int64)a->elements[2][1] - (int64)b->elements[2][1]);
  result.elements[2][2] = ((int64)a->elements[2][2] - (int64)b->elements[2][2]);

  *out = result;
}

/*
Summary: multiply scalar BMatrix3i64 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3i64_multiply_scalar(const BMatrix3i64 *a, int64 scalar, BMatrix3i64 *out) {
  BMatrix3i64 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = ((int64)a->elements[0][0] * scalar);
  result.elements[0][1] = ((int64)a->elements[0][1] * scalar);
  result.elements[0][2] = ((int64)a->elements[0][2] * scalar);
  result.elements[1][0] = ((int64)a->elements[1][0] * scalar);
  result.elements[1][1] = ((int64)a->elements[1][1] * scalar);
  result.elements[1][2] = ((int64)a->elements[1][2] * scalar);
  result.elements[2][0] = ((int64)a->elements[2][0] * scalar);
  result.elements[2][1] = ((int64)a->elements[2][1] * scalar);
  result.elements[2][2] = ((int64)a->elements[2][2] * scalar);

  *out = result;
}

/*
Summary: multiply BMatrix3i64 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3i64_multiply(const BMatrix3i64 *a, const BMatrix3i64 *b, BMatrix3i64 *out) {
  BMatrix3i64 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (((int64)a->elements[0][0] * (int64)b->elements[0][0]) + ((int64)a->elements[0][1] * (int64)b->elements[1][0]) +
                           ((int64)a->elements[0][2] * (int64)b->elements[2][0]));
  result.elements[0][1] = (((int64)a->elements[0][0] * (int64)b->elements[0][1]) + ((int64)a->elements[0][1] * (int64)b->elements[1][1]) +
                           ((int64)a->elements[0][2] * (int64)b->elements[2][1]));
  result.elements[0][2] = (((int64)a->elements[0][0] * (int64)b->elements[0][2]) + ((int64)a->elements[0][1] * (int64)b->elements[1][2]) +
                           ((int64)a->elements[0][2] * (int64)b->elements[2][2]));
  result.elements[1][0] = (((int64)a->elements[1][0] * (int64)b->elements[0][0]) + ((int64)a->elements[1][1] * (int64)b->elements[1][0]) +
                           ((int64)a->elements[1][2] * (int64)b->elements[2][0]));
  result.elements[1][1] = (((int64)a->elements[1][0] * (int64)b->elements[0][1]) + ((int64)a->elements[1][1] * (int64)b->elements[1][1]) +
                           ((int64)a->elements[1][2] * (int64)b->elements[2][1]));
  result.elements[1][2] = (((int64)a->elements[1][0] * (int64)b->elements[0][2]) + ((int64)a->elements[1][1] * (int64)b->elements[1][2]) +
                           ((int64)a->elements[1][2] * (int64)b->elements[2][2]));
  result.elements[2][0] = (((int64)a->elements[2][0] * (int64)b->elements[0][0]) + ((int64)a->elements[2][1] * (int64)b->elements[1][0]) +
                           ((int64)a->elements[2][2] * (int64)b->elements[2][0]));
  result.elements[2][1] = (((int64)a->elements[2][0] * (int64)b->elements[0][1]) + ((int64)a->elements[2][1] * (int64)b->elements[1][1]) +
                           ((int64)a->elements[2][2] * (int64)b->elements[2][1]));
  result.elements[2][2] = (((int64)a->elements[2][0] * (int64)b->elements[0][2]) + ((int64)a->elements[2][1] * (int64)b->elements[1][2]) +
                           ((int64)a->elements[2][2] * (int64)b->elements[2][2]));

  *out = result;
}

/*
Summary: transpose BMatrix3i64 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3i64_transpose(const BMatrix3i64 *a, BMatrix3i64 *out) {
  BMatrix3i64 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = (int64)(a->elements[0][0]);
  result.elements[0][1] = (int64)(a->elements[1][0]);
  result.elements[0][2] = (int64)(a->elements[2][0]);
  result.elements[1][0] = (int64)(a->elements[0][1]);
  result.elements[1][1] = (int64)(a->elements[1][1]);
  result.elements[1][2] = (int64)(a->elements[2][1]);
  result.elements[2][0] = (int64)(a->elements[0][2]);
  result.elements[2][1] = (int64)(a->elements[1][2]);
  result.elements[2][2] = (int64)(a->elements[2][2]);

  *out = result;
}

/*
Summary: get the trace of BMatrix3i64.
Returns: sum of the diagonal.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED int64 blaze_matrix3i64_trace_get(const BMatrix3i64 *matrix) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  return ((int64)matrix->elements[0][0] + (int64)matrix->elements[1][1] + (int64)matrix->elements[2][2]);
}

/*
Summary: get the algebraic determinant of BMatrix3i64.
Returns: determinant in the component arithmetic.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED int64 blaze_matrix3i64_determinant_get(const BMatrix3i64 *matrix) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  return ((matrix->elements[0][0] * ((matrix->elements[1][1] * matrix->elements[2][2]) - (matrix->elements[1][2] * matrix->elements[2][1]))) -
          (matrix->elements[0][1] * ((matrix->elements[1][0] * matrix->elements[2][2]) - (matrix->elements[1][2] * matrix->elements[2][0]))) +
          (matrix->elements[0][2] * ((matrix->elements[1][0] * matrix->elements[2][1]) - (matrix->elements[1][1] * matrix->elements[2][0]))));
}

/*
Summary: apply BMatrix3i64 to a column vector.
Ownership: pointers are borrowed; out may alias vector.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3i64_vector_apply(const BMatrix3i64 *matrix, const BVector3i64 *vector, BVector3i64 *out) {
  BVector3i64 result;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && vector != NULL && out != NULL, "Matrix/vector pointers must not be NULL");

  result.x = (((int64)matrix->elements[0][0] * (int64)vector->x) + ((int64)matrix->elements[0][1] * (int64)vector->y) +
              ((int64)matrix->elements[0][2] * (int64)vector->z));
  result.y = (((int64)matrix->elements[1][0] * (int64)vector->x) + ((int64)matrix->elements[1][1] * (int64)vector->y) +
              ((int64)matrix->elements[1][2] * (int64)vector->z));
  result.z = (((int64)matrix->elements[2][0] * (int64)vector->x) + ((int64)matrix->elements[2][1] * (int64)vector->y) +
              ((int64)matrix->elements[2][2] * (int64)vector->z));

  *out = result;
}

/*
Summary: construct the zero BMatrix3u8.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3u8_zero_make(BMatrix3u8 *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 0;
  out->elements[0][1] = 0;
  out->elements[0][2] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 0;
  out->elements[1][2] = 0;
  out->elements[2][0] = 0;
  out->elements[2][1] = 0;
  out->elements[2][2] = 0;
}

/*
Summary: construct the identity BMatrix3u8.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3u8_identity_make(BMatrix3u8 *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 1;
  out->elements[0][1] = 0;
  out->elements[0][2] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 1;
  out->elements[1][2] = 0;
  out->elements[2][0] = 0;
  out->elements[2][1] = 0;
  out->elements[2][2] = 1;
}

/*
Summary: add BMatrix3u8 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3u8_add(const BMatrix3u8 *a, const BMatrix3u8 *b, BMatrix3u8 *out) {
  BMatrix3u8 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (uint8)((uint64)a->elements[0][0] + (uint64)b->elements[0][0]);
  result.elements[0][1] = (uint8)((uint64)a->elements[0][1] + (uint64)b->elements[0][1]);
  result.elements[0][2] = (uint8)((uint64)a->elements[0][2] + (uint64)b->elements[0][2]);
  result.elements[1][0] = (uint8)((uint64)a->elements[1][0] + (uint64)b->elements[1][0]);
  result.elements[1][1] = (uint8)((uint64)a->elements[1][1] + (uint64)b->elements[1][1]);
  result.elements[1][2] = (uint8)((uint64)a->elements[1][2] + (uint64)b->elements[1][2]);
  result.elements[2][0] = (uint8)((uint64)a->elements[2][0] + (uint64)b->elements[2][0]);
  result.elements[2][1] = (uint8)((uint64)a->elements[2][1] + (uint64)b->elements[2][1]);
  result.elements[2][2] = (uint8)((uint64)a->elements[2][2] + (uint64)b->elements[2][2]);

  *out = result;
}

/*
Summary: subtract BMatrix3u8 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3u8_subtract(const BMatrix3u8 *a, const BMatrix3u8 *b, BMatrix3u8 *out) {
  BMatrix3u8 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (uint8)((uint64)a->elements[0][0] - (uint64)b->elements[0][0]);
  result.elements[0][1] = (uint8)((uint64)a->elements[0][1] - (uint64)b->elements[0][1]);
  result.elements[0][2] = (uint8)((uint64)a->elements[0][2] - (uint64)b->elements[0][2]);
  result.elements[1][0] = (uint8)((uint64)a->elements[1][0] - (uint64)b->elements[1][0]);
  result.elements[1][1] = (uint8)((uint64)a->elements[1][1] - (uint64)b->elements[1][1]);
  result.elements[1][2] = (uint8)((uint64)a->elements[1][2] - (uint64)b->elements[1][2]);
  result.elements[2][0] = (uint8)((uint64)a->elements[2][0] - (uint64)b->elements[2][0]);
  result.elements[2][1] = (uint8)((uint64)a->elements[2][1] - (uint64)b->elements[2][1]);
  result.elements[2][2] = (uint8)((uint64)a->elements[2][2] - (uint64)b->elements[2][2]);

  *out = result;
}

/*
Summary: multiply scalar BMatrix3u8 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3u8_multiply_scalar(const BMatrix3u8 *a, uint8 scalar, BMatrix3u8 *out) {
  BMatrix3u8 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = (uint8)((uint64)a->elements[0][0] * (uint64)scalar);
  result.elements[0][1] = (uint8)((uint64)a->elements[0][1] * (uint64)scalar);
  result.elements[0][2] = (uint8)((uint64)a->elements[0][2] * (uint64)scalar);
  result.elements[1][0] = (uint8)((uint64)a->elements[1][0] * (uint64)scalar);
  result.elements[1][1] = (uint8)((uint64)a->elements[1][1] * (uint64)scalar);
  result.elements[1][2] = (uint8)((uint64)a->elements[1][2] * (uint64)scalar);
  result.elements[2][0] = (uint8)((uint64)a->elements[2][0] * (uint64)scalar);
  result.elements[2][1] = (uint8)((uint64)a->elements[2][1] * (uint64)scalar);
  result.elements[2][2] = (uint8)((uint64)a->elements[2][2] * (uint64)scalar);

  *out = result;
}

/*
Summary: multiply BMatrix3u8 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3u8_multiply(const BMatrix3u8 *a, const BMatrix3u8 *b, BMatrix3u8 *out) {
  BMatrix3u8 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (uint8)(((uint64)a->elements[0][0] * (uint64)b->elements[0][0]) + ((uint64)a->elements[0][1] * (uint64)b->elements[1][0]) +
                                  ((uint64)a->elements[0][2] * (uint64)b->elements[2][0]));
  result.elements[0][1] = (uint8)(((uint64)a->elements[0][0] * (uint64)b->elements[0][1]) + ((uint64)a->elements[0][1] * (uint64)b->elements[1][1]) +
                                  ((uint64)a->elements[0][2] * (uint64)b->elements[2][1]));
  result.elements[0][2] = (uint8)(((uint64)a->elements[0][0] * (uint64)b->elements[0][2]) + ((uint64)a->elements[0][1] * (uint64)b->elements[1][2]) +
                                  ((uint64)a->elements[0][2] * (uint64)b->elements[2][2]));
  result.elements[1][0] = (uint8)(((uint64)a->elements[1][0] * (uint64)b->elements[0][0]) + ((uint64)a->elements[1][1] * (uint64)b->elements[1][0]) +
                                  ((uint64)a->elements[1][2] * (uint64)b->elements[2][0]));
  result.elements[1][1] = (uint8)(((uint64)a->elements[1][0] * (uint64)b->elements[0][1]) + ((uint64)a->elements[1][1] * (uint64)b->elements[1][1]) +
                                  ((uint64)a->elements[1][2] * (uint64)b->elements[2][1]));
  result.elements[1][2] = (uint8)(((uint64)a->elements[1][0] * (uint64)b->elements[0][2]) + ((uint64)a->elements[1][1] * (uint64)b->elements[1][2]) +
                                  ((uint64)a->elements[1][2] * (uint64)b->elements[2][2]));
  result.elements[2][0] = (uint8)(((uint64)a->elements[2][0] * (uint64)b->elements[0][0]) + ((uint64)a->elements[2][1] * (uint64)b->elements[1][0]) +
                                  ((uint64)a->elements[2][2] * (uint64)b->elements[2][0]));
  result.elements[2][1] = (uint8)(((uint64)a->elements[2][0] * (uint64)b->elements[0][1]) + ((uint64)a->elements[2][1] * (uint64)b->elements[1][1]) +
                                  ((uint64)a->elements[2][2] * (uint64)b->elements[2][1]));
  result.elements[2][2] = (uint8)(((uint64)a->elements[2][0] * (uint64)b->elements[0][2]) + ((uint64)a->elements[2][1] * (uint64)b->elements[1][2]) +
                                  ((uint64)a->elements[2][2] * (uint64)b->elements[2][2]));

  *out = result;
}

/*
Summary: transpose BMatrix3u8 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3u8_transpose(const BMatrix3u8 *a, BMatrix3u8 *out) {
  BMatrix3u8 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = (uint8)(a->elements[0][0]);
  result.elements[0][1] = (uint8)(a->elements[1][0]);
  result.elements[0][2] = (uint8)(a->elements[2][0]);
  result.elements[1][0] = (uint8)(a->elements[0][1]);
  result.elements[1][1] = (uint8)(a->elements[1][1]);
  result.elements[1][2] = (uint8)(a->elements[2][1]);
  result.elements[2][0] = (uint8)(a->elements[0][2]);
  result.elements[2][1] = (uint8)(a->elements[1][2]);
  result.elements[2][2] = (uint8)(a->elements[2][2]);

  *out = result;
}

/*
Summary: get the trace of BMatrix3u8.
Returns: sum of the diagonal.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED uint8 blaze_matrix3u8_trace_get(const BMatrix3u8 *matrix) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  return (uint8)((uint64)matrix->elements[0][0] + (uint64)matrix->elements[1][1] + (uint64)matrix->elements[2][2]);
}

/*
Summary: get the algebraic determinant of BMatrix3u8.
Returns: determinant in the component arithmetic.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED uint8 blaze_matrix3u8_determinant_get(const BMatrix3u8 *matrix) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  return (uint8)(((uint64)matrix->elements[0][0] * (((uint64)matrix->elements[1][1] * (uint64)matrix->elements[2][2]) -
                                                    ((uint64)matrix->elements[1][2] * (uint64)matrix->elements[2][1]))) -
                 ((uint64)matrix->elements[0][1] * (((uint64)matrix->elements[1][0] * (uint64)matrix->elements[2][2]) -
                                                    ((uint64)matrix->elements[1][2] * (uint64)matrix->elements[2][0]))) +
                 ((uint64)matrix->elements[0][2] * (((uint64)matrix->elements[1][0] * (uint64)matrix->elements[2][1]) -
                                                    ((uint64)matrix->elements[1][1] * (uint64)matrix->elements[2][0]))));
}

/*
Summary: apply BMatrix3u8 to a column vector.
Ownership: pointers are borrowed; out may alias vector.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3u8_vector_apply(const BMatrix3u8 *matrix, const BVector3u8 *vector, BVector3u8 *out) {
  BVector3u8 result;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && vector != NULL && out != NULL, "Matrix/vector pointers must not be NULL");

  result.x = (uint8)(((uint64)matrix->elements[0][0] * (uint64)vector->x) + ((uint64)matrix->elements[0][1] * (uint64)vector->y) +
                     ((uint64)matrix->elements[0][2] * (uint64)vector->z));
  result.y = (uint8)(((uint64)matrix->elements[1][0] * (uint64)vector->x) + ((uint64)matrix->elements[1][1] * (uint64)vector->y) +
                     ((uint64)matrix->elements[1][2] * (uint64)vector->z));
  result.z = (uint8)(((uint64)matrix->elements[2][0] * (uint64)vector->x) + ((uint64)matrix->elements[2][1] * (uint64)vector->y) +
                     ((uint64)matrix->elements[2][2] * (uint64)vector->z));

  *out = result;
}

/*
Summary: construct the zero BMatrix3u16.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3u16_zero_make(BMatrix3u16 *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 0;
  out->elements[0][1] = 0;
  out->elements[0][2] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 0;
  out->elements[1][2] = 0;
  out->elements[2][0] = 0;
  out->elements[2][1] = 0;
  out->elements[2][2] = 0;
}

/*
Summary: construct the identity BMatrix3u16.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3u16_identity_make(BMatrix3u16 *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 1;
  out->elements[0][1] = 0;
  out->elements[0][2] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 1;
  out->elements[1][2] = 0;
  out->elements[2][0] = 0;
  out->elements[2][1] = 0;
  out->elements[2][2] = 1;
}

/*
Summary: add BMatrix3u16 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3u16_add(const BMatrix3u16 *a, const BMatrix3u16 *b, BMatrix3u16 *out) {
  BMatrix3u16 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (uint16)((uint64)a->elements[0][0] + (uint64)b->elements[0][0]);
  result.elements[0][1] = (uint16)((uint64)a->elements[0][1] + (uint64)b->elements[0][1]);
  result.elements[0][2] = (uint16)((uint64)a->elements[0][2] + (uint64)b->elements[0][2]);
  result.elements[1][0] = (uint16)((uint64)a->elements[1][0] + (uint64)b->elements[1][0]);
  result.elements[1][1] = (uint16)((uint64)a->elements[1][1] + (uint64)b->elements[1][1]);
  result.elements[1][2] = (uint16)((uint64)a->elements[1][2] + (uint64)b->elements[1][2]);
  result.elements[2][0] = (uint16)((uint64)a->elements[2][0] + (uint64)b->elements[2][0]);
  result.elements[2][1] = (uint16)((uint64)a->elements[2][1] + (uint64)b->elements[2][1]);
  result.elements[2][2] = (uint16)((uint64)a->elements[2][2] + (uint64)b->elements[2][2]);

  *out = result;
}

/*
Summary: subtract BMatrix3u16 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3u16_subtract(const BMatrix3u16 *a, const BMatrix3u16 *b, BMatrix3u16 *out) {
  BMatrix3u16 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (uint16)((uint64)a->elements[0][0] - (uint64)b->elements[0][0]);
  result.elements[0][1] = (uint16)((uint64)a->elements[0][1] - (uint64)b->elements[0][1]);
  result.elements[0][2] = (uint16)((uint64)a->elements[0][2] - (uint64)b->elements[0][2]);
  result.elements[1][0] = (uint16)((uint64)a->elements[1][0] - (uint64)b->elements[1][0]);
  result.elements[1][1] = (uint16)((uint64)a->elements[1][1] - (uint64)b->elements[1][1]);
  result.elements[1][2] = (uint16)((uint64)a->elements[1][2] - (uint64)b->elements[1][2]);
  result.elements[2][0] = (uint16)((uint64)a->elements[2][0] - (uint64)b->elements[2][0]);
  result.elements[2][1] = (uint16)((uint64)a->elements[2][1] - (uint64)b->elements[2][1]);
  result.elements[2][2] = (uint16)((uint64)a->elements[2][2] - (uint64)b->elements[2][2]);

  *out = result;
}

/*
Summary: multiply scalar BMatrix3u16 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3u16_multiply_scalar(const BMatrix3u16 *a, uint16 scalar, BMatrix3u16 *out) {
  BMatrix3u16 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = (uint16)((uint64)a->elements[0][0] * (uint64)scalar);
  result.elements[0][1] = (uint16)((uint64)a->elements[0][1] * (uint64)scalar);
  result.elements[0][2] = (uint16)((uint64)a->elements[0][2] * (uint64)scalar);
  result.elements[1][0] = (uint16)((uint64)a->elements[1][0] * (uint64)scalar);
  result.elements[1][1] = (uint16)((uint64)a->elements[1][1] * (uint64)scalar);
  result.elements[1][2] = (uint16)((uint64)a->elements[1][2] * (uint64)scalar);
  result.elements[2][0] = (uint16)((uint64)a->elements[2][0] * (uint64)scalar);
  result.elements[2][1] = (uint16)((uint64)a->elements[2][1] * (uint64)scalar);
  result.elements[2][2] = (uint16)((uint64)a->elements[2][2] * (uint64)scalar);

  *out = result;
}

/*
Summary: multiply BMatrix3u16 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3u16_multiply(const BMatrix3u16 *a, const BMatrix3u16 *b, BMatrix3u16 *out) {
  BMatrix3u16 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (uint16)(((uint64)a->elements[0][0] * (uint64)b->elements[0][0]) + ((uint64)a->elements[0][1] * (uint64)b->elements[1][0]) +
                                   ((uint64)a->elements[0][2] * (uint64)b->elements[2][0]));
  result.elements[0][1] = (uint16)(((uint64)a->elements[0][0] * (uint64)b->elements[0][1]) + ((uint64)a->elements[0][1] * (uint64)b->elements[1][1]) +
                                   ((uint64)a->elements[0][2] * (uint64)b->elements[2][1]));
  result.elements[0][2] = (uint16)(((uint64)a->elements[0][0] * (uint64)b->elements[0][2]) + ((uint64)a->elements[0][1] * (uint64)b->elements[1][2]) +
                                   ((uint64)a->elements[0][2] * (uint64)b->elements[2][2]));
  result.elements[1][0] = (uint16)(((uint64)a->elements[1][0] * (uint64)b->elements[0][0]) + ((uint64)a->elements[1][1] * (uint64)b->elements[1][0]) +
                                   ((uint64)a->elements[1][2] * (uint64)b->elements[2][0]));
  result.elements[1][1] = (uint16)(((uint64)a->elements[1][0] * (uint64)b->elements[0][1]) + ((uint64)a->elements[1][1] * (uint64)b->elements[1][1]) +
                                   ((uint64)a->elements[1][2] * (uint64)b->elements[2][1]));
  result.elements[1][2] = (uint16)(((uint64)a->elements[1][0] * (uint64)b->elements[0][2]) + ((uint64)a->elements[1][1] * (uint64)b->elements[1][2]) +
                                   ((uint64)a->elements[1][2] * (uint64)b->elements[2][2]));
  result.elements[2][0] = (uint16)(((uint64)a->elements[2][0] * (uint64)b->elements[0][0]) + ((uint64)a->elements[2][1] * (uint64)b->elements[1][0]) +
                                   ((uint64)a->elements[2][2] * (uint64)b->elements[2][0]));
  result.elements[2][1] = (uint16)(((uint64)a->elements[2][0] * (uint64)b->elements[0][1]) + ((uint64)a->elements[2][1] * (uint64)b->elements[1][1]) +
                                   ((uint64)a->elements[2][2] * (uint64)b->elements[2][1]));
  result.elements[2][2] = (uint16)(((uint64)a->elements[2][0] * (uint64)b->elements[0][2]) + ((uint64)a->elements[2][1] * (uint64)b->elements[1][2]) +
                                   ((uint64)a->elements[2][2] * (uint64)b->elements[2][2]));

  *out = result;
}

/*
Summary: transpose BMatrix3u16 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3u16_transpose(const BMatrix3u16 *a, BMatrix3u16 *out) {
  BMatrix3u16 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = (uint16)(a->elements[0][0]);
  result.elements[0][1] = (uint16)(a->elements[1][0]);
  result.elements[0][2] = (uint16)(a->elements[2][0]);
  result.elements[1][0] = (uint16)(a->elements[0][1]);
  result.elements[1][1] = (uint16)(a->elements[1][1]);
  result.elements[1][2] = (uint16)(a->elements[2][1]);
  result.elements[2][0] = (uint16)(a->elements[0][2]);
  result.elements[2][1] = (uint16)(a->elements[1][2]);
  result.elements[2][2] = (uint16)(a->elements[2][2]);

  *out = result;
}

/*
Summary: get the trace of BMatrix3u16.
Returns: sum of the diagonal.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED uint16 blaze_matrix3u16_trace_get(const BMatrix3u16 *matrix) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  return (uint16)((uint64)matrix->elements[0][0] + (uint64)matrix->elements[1][1] + (uint64)matrix->elements[2][2]);
}

/*
Summary: get the algebraic determinant of BMatrix3u16.
Returns: determinant in the component arithmetic.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED uint16 blaze_matrix3u16_determinant_get(const BMatrix3u16 *matrix) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  return (uint16)(((uint64)matrix->elements[0][0] * (((uint64)matrix->elements[1][1] * (uint64)matrix->elements[2][2]) -
                                                     ((uint64)matrix->elements[1][2] * (uint64)matrix->elements[2][1]))) -
                  ((uint64)matrix->elements[0][1] * (((uint64)matrix->elements[1][0] * (uint64)matrix->elements[2][2]) -
                                                     ((uint64)matrix->elements[1][2] * (uint64)matrix->elements[2][0]))) +
                  ((uint64)matrix->elements[0][2] * (((uint64)matrix->elements[1][0] * (uint64)matrix->elements[2][1]) -
                                                     ((uint64)matrix->elements[1][1] * (uint64)matrix->elements[2][0]))));
}

/*
Summary: apply BMatrix3u16 to a column vector.
Ownership: pointers are borrowed; out may alias vector.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3u16_vector_apply(const BMatrix3u16 *matrix, const BVector3u16 *vector, BVector3u16 *out) {
  BVector3u16 result;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && vector != NULL && out != NULL, "Matrix/vector pointers must not be NULL");

  result.x = (uint16)(((uint64)matrix->elements[0][0] * (uint64)vector->x) + ((uint64)matrix->elements[0][1] * (uint64)vector->y) +
                      ((uint64)matrix->elements[0][2] * (uint64)vector->z));
  result.y = (uint16)(((uint64)matrix->elements[1][0] * (uint64)vector->x) + ((uint64)matrix->elements[1][1] * (uint64)vector->y) +
                      ((uint64)matrix->elements[1][2] * (uint64)vector->z));
  result.z = (uint16)(((uint64)matrix->elements[2][0] * (uint64)vector->x) + ((uint64)matrix->elements[2][1] * (uint64)vector->y) +
                      ((uint64)matrix->elements[2][2] * (uint64)vector->z));

  *out = result;
}

/*
Summary: construct the zero BMatrix3u32.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3u32_zero_make(BMatrix3u32 *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 0;
  out->elements[0][1] = 0;
  out->elements[0][2] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 0;
  out->elements[1][2] = 0;
  out->elements[2][0] = 0;
  out->elements[2][1] = 0;
  out->elements[2][2] = 0;
}

/*
Summary: construct the identity BMatrix3u32.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3u32_identity_make(BMatrix3u32 *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 1;
  out->elements[0][1] = 0;
  out->elements[0][2] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 1;
  out->elements[1][2] = 0;
  out->elements[2][0] = 0;
  out->elements[2][1] = 0;
  out->elements[2][2] = 1;
}

/*
Summary: add BMatrix3u32 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3u32_add(const BMatrix3u32 *a, const BMatrix3u32 *b, BMatrix3u32 *out) {
  BMatrix3u32 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (uint32)((uint64)a->elements[0][0] + (uint64)b->elements[0][0]);
  result.elements[0][1] = (uint32)((uint64)a->elements[0][1] + (uint64)b->elements[0][1]);
  result.elements[0][2] = (uint32)((uint64)a->elements[0][2] + (uint64)b->elements[0][2]);
  result.elements[1][0] = (uint32)((uint64)a->elements[1][0] + (uint64)b->elements[1][0]);
  result.elements[1][1] = (uint32)((uint64)a->elements[1][1] + (uint64)b->elements[1][1]);
  result.elements[1][2] = (uint32)((uint64)a->elements[1][2] + (uint64)b->elements[1][2]);
  result.elements[2][0] = (uint32)((uint64)a->elements[2][0] + (uint64)b->elements[2][0]);
  result.elements[2][1] = (uint32)((uint64)a->elements[2][1] + (uint64)b->elements[2][1]);
  result.elements[2][2] = (uint32)((uint64)a->elements[2][2] + (uint64)b->elements[2][2]);

  *out = result;
}

/*
Summary: subtract BMatrix3u32 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3u32_subtract(const BMatrix3u32 *a, const BMatrix3u32 *b, BMatrix3u32 *out) {
  BMatrix3u32 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (uint32)((uint64)a->elements[0][0] - (uint64)b->elements[0][0]);
  result.elements[0][1] = (uint32)((uint64)a->elements[0][1] - (uint64)b->elements[0][1]);
  result.elements[0][2] = (uint32)((uint64)a->elements[0][2] - (uint64)b->elements[0][2]);
  result.elements[1][0] = (uint32)((uint64)a->elements[1][0] - (uint64)b->elements[1][0]);
  result.elements[1][1] = (uint32)((uint64)a->elements[1][1] - (uint64)b->elements[1][1]);
  result.elements[1][2] = (uint32)((uint64)a->elements[1][2] - (uint64)b->elements[1][2]);
  result.elements[2][0] = (uint32)((uint64)a->elements[2][0] - (uint64)b->elements[2][0]);
  result.elements[2][1] = (uint32)((uint64)a->elements[2][1] - (uint64)b->elements[2][1]);
  result.elements[2][2] = (uint32)((uint64)a->elements[2][2] - (uint64)b->elements[2][2]);

  *out = result;
}

/*
Summary: multiply scalar BMatrix3u32 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3u32_multiply_scalar(const BMatrix3u32 *a, uint32 scalar, BMatrix3u32 *out) {
  BMatrix3u32 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = (uint32)((uint64)a->elements[0][0] * (uint64)scalar);
  result.elements[0][1] = (uint32)((uint64)a->elements[0][1] * (uint64)scalar);
  result.elements[0][2] = (uint32)((uint64)a->elements[0][2] * (uint64)scalar);
  result.elements[1][0] = (uint32)((uint64)a->elements[1][0] * (uint64)scalar);
  result.elements[1][1] = (uint32)((uint64)a->elements[1][1] * (uint64)scalar);
  result.elements[1][2] = (uint32)((uint64)a->elements[1][2] * (uint64)scalar);
  result.elements[2][0] = (uint32)((uint64)a->elements[2][0] * (uint64)scalar);
  result.elements[2][1] = (uint32)((uint64)a->elements[2][1] * (uint64)scalar);
  result.elements[2][2] = (uint32)((uint64)a->elements[2][2] * (uint64)scalar);

  *out = result;
}

/*
Summary: multiply BMatrix3u32 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3u32_multiply(const BMatrix3u32 *a, const BMatrix3u32 *b, BMatrix3u32 *out) {
  BMatrix3u32 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (uint32)(((uint64)a->elements[0][0] * (uint64)b->elements[0][0]) + ((uint64)a->elements[0][1] * (uint64)b->elements[1][0]) +
                                   ((uint64)a->elements[0][2] * (uint64)b->elements[2][0]));
  result.elements[0][1] = (uint32)(((uint64)a->elements[0][0] * (uint64)b->elements[0][1]) + ((uint64)a->elements[0][1] * (uint64)b->elements[1][1]) +
                                   ((uint64)a->elements[0][2] * (uint64)b->elements[2][1]));
  result.elements[0][2] = (uint32)(((uint64)a->elements[0][0] * (uint64)b->elements[0][2]) + ((uint64)a->elements[0][1] * (uint64)b->elements[1][2]) +
                                   ((uint64)a->elements[0][2] * (uint64)b->elements[2][2]));
  result.elements[1][0] = (uint32)(((uint64)a->elements[1][0] * (uint64)b->elements[0][0]) + ((uint64)a->elements[1][1] * (uint64)b->elements[1][0]) +
                                   ((uint64)a->elements[1][2] * (uint64)b->elements[2][0]));
  result.elements[1][1] = (uint32)(((uint64)a->elements[1][0] * (uint64)b->elements[0][1]) + ((uint64)a->elements[1][1] * (uint64)b->elements[1][1]) +
                                   ((uint64)a->elements[1][2] * (uint64)b->elements[2][1]));
  result.elements[1][2] = (uint32)(((uint64)a->elements[1][0] * (uint64)b->elements[0][2]) + ((uint64)a->elements[1][1] * (uint64)b->elements[1][2]) +
                                   ((uint64)a->elements[1][2] * (uint64)b->elements[2][2]));
  result.elements[2][0] = (uint32)(((uint64)a->elements[2][0] * (uint64)b->elements[0][0]) + ((uint64)a->elements[2][1] * (uint64)b->elements[1][0]) +
                                   ((uint64)a->elements[2][2] * (uint64)b->elements[2][0]));
  result.elements[2][1] = (uint32)(((uint64)a->elements[2][0] * (uint64)b->elements[0][1]) + ((uint64)a->elements[2][1] * (uint64)b->elements[1][1]) +
                                   ((uint64)a->elements[2][2] * (uint64)b->elements[2][1]));
  result.elements[2][2] = (uint32)(((uint64)a->elements[2][0] * (uint64)b->elements[0][2]) + ((uint64)a->elements[2][1] * (uint64)b->elements[1][2]) +
                                   ((uint64)a->elements[2][2] * (uint64)b->elements[2][2]));

  *out = result;
}

/*
Summary: transpose BMatrix3u32 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3u32_transpose(const BMatrix3u32 *a, BMatrix3u32 *out) {
  BMatrix3u32 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = (uint32)(a->elements[0][0]);
  result.elements[0][1] = (uint32)(a->elements[1][0]);
  result.elements[0][2] = (uint32)(a->elements[2][0]);
  result.elements[1][0] = (uint32)(a->elements[0][1]);
  result.elements[1][1] = (uint32)(a->elements[1][1]);
  result.elements[1][2] = (uint32)(a->elements[2][1]);
  result.elements[2][0] = (uint32)(a->elements[0][2]);
  result.elements[2][1] = (uint32)(a->elements[1][2]);
  result.elements[2][2] = (uint32)(a->elements[2][2]);

  *out = result;
}

/*
Summary: get the trace of BMatrix3u32.
Returns: sum of the diagonal.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED uint32 blaze_matrix3u32_trace_get(const BMatrix3u32 *matrix) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  return (uint32)((uint64)matrix->elements[0][0] + (uint64)matrix->elements[1][1] + (uint64)matrix->elements[2][2]);
}

/*
Summary: get the algebraic determinant of BMatrix3u32.
Returns: determinant in the component arithmetic.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED uint32 blaze_matrix3u32_determinant_get(const BMatrix3u32 *matrix) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  return (uint32)(((uint64)matrix->elements[0][0] * (((uint64)matrix->elements[1][1] * (uint64)matrix->elements[2][2]) -
                                                     ((uint64)matrix->elements[1][2] * (uint64)matrix->elements[2][1]))) -
                  ((uint64)matrix->elements[0][1] * (((uint64)matrix->elements[1][0] * (uint64)matrix->elements[2][2]) -
                                                     ((uint64)matrix->elements[1][2] * (uint64)matrix->elements[2][0]))) +
                  ((uint64)matrix->elements[0][2] * (((uint64)matrix->elements[1][0] * (uint64)matrix->elements[2][1]) -
                                                     ((uint64)matrix->elements[1][1] * (uint64)matrix->elements[2][0]))));
}

/*
Summary: apply BMatrix3u32 to a column vector.
Ownership: pointers are borrowed; out may alias vector.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3u32_vector_apply(const BMatrix3u32 *matrix, const BVector3u32 *vector, BVector3u32 *out) {
  BVector3u32 result;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && vector != NULL && out != NULL, "Matrix/vector pointers must not be NULL");

  result.x = (uint32)(((uint64)matrix->elements[0][0] * (uint64)vector->x) + ((uint64)matrix->elements[0][1] * (uint64)vector->y) +
                      ((uint64)matrix->elements[0][2] * (uint64)vector->z));
  result.y = (uint32)(((uint64)matrix->elements[1][0] * (uint64)vector->x) + ((uint64)matrix->elements[1][1] * (uint64)vector->y) +
                      ((uint64)matrix->elements[1][2] * (uint64)vector->z));
  result.z = (uint32)(((uint64)matrix->elements[2][0] * (uint64)vector->x) + ((uint64)matrix->elements[2][1] * (uint64)vector->y) +
                      ((uint64)matrix->elements[2][2] * (uint64)vector->z));

  *out = result;
}

/*
Summary: construct the zero BMatrix3u64.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3u64_zero_make(BMatrix3u64 *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 0;
  out->elements[0][1] = 0;
  out->elements[0][2] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 0;
  out->elements[1][2] = 0;
  out->elements[2][0] = 0;
  out->elements[2][1] = 0;
  out->elements[2][2] = 0;
}

/*
Summary: construct the identity BMatrix3u64.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3u64_identity_make(BMatrix3u64 *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 1;
  out->elements[0][1] = 0;
  out->elements[0][2] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 1;
  out->elements[1][2] = 0;
  out->elements[2][0] = 0;
  out->elements[2][1] = 0;
  out->elements[2][2] = 1;
}

/*
Summary: add BMatrix3u64 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3u64_add(const BMatrix3u64 *a, const BMatrix3u64 *b, BMatrix3u64 *out) {
  BMatrix3u64 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = ((uint64)a->elements[0][0] + (uint64)b->elements[0][0]);
  result.elements[0][1] = ((uint64)a->elements[0][1] + (uint64)b->elements[0][1]);
  result.elements[0][2] = ((uint64)a->elements[0][2] + (uint64)b->elements[0][2]);
  result.elements[1][0] = ((uint64)a->elements[1][0] + (uint64)b->elements[1][0]);
  result.elements[1][1] = ((uint64)a->elements[1][1] + (uint64)b->elements[1][1]);
  result.elements[1][2] = ((uint64)a->elements[1][2] + (uint64)b->elements[1][2]);
  result.elements[2][0] = ((uint64)a->elements[2][0] + (uint64)b->elements[2][0]);
  result.elements[2][1] = ((uint64)a->elements[2][1] + (uint64)b->elements[2][1]);
  result.elements[2][2] = ((uint64)a->elements[2][2] + (uint64)b->elements[2][2]);

  *out = result;
}

/*
Summary: subtract BMatrix3u64 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3u64_subtract(const BMatrix3u64 *a, const BMatrix3u64 *b, BMatrix3u64 *out) {
  BMatrix3u64 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = ((uint64)a->elements[0][0] - (uint64)b->elements[0][0]);
  result.elements[0][1] = ((uint64)a->elements[0][1] - (uint64)b->elements[0][1]);
  result.elements[0][2] = ((uint64)a->elements[0][2] - (uint64)b->elements[0][2]);
  result.elements[1][0] = ((uint64)a->elements[1][0] - (uint64)b->elements[1][0]);
  result.elements[1][1] = ((uint64)a->elements[1][1] - (uint64)b->elements[1][1]);
  result.elements[1][2] = ((uint64)a->elements[1][2] - (uint64)b->elements[1][2]);
  result.elements[2][0] = ((uint64)a->elements[2][0] - (uint64)b->elements[2][0]);
  result.elements[2][1] = ((uint64)a->elements[2][1] - (uint64)b->elements[2][1]);
  result.elements[2][2] = ((uint64)a->elements[2][2] - (uint64)b->elements[2][2]);

  *out = result;
}

/*
Summary: multiply scalar BMatrix3u64 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3u64_multiply_scalar(const BMatrix3u64 *a, uint64 scalar, BMatrix3u64 *out) {
  BMatrix3u64 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = ((uint64)a->elements[0][0] * scalar);
  result.elements[0][1] = ((uint64)a->elements[0][1] * scalar);
  result.elements[0][2] = ((uint64)a->elements[0][2] * scalar);
  result.elements[1][0] = ((uint64)a->elements[1][0] * scalar);
  result.elements[1][1] = ((uint64)a->elements[1][1] * scalar);
  result.elements[1][2] = ((uint64)a->elements[1][2] * scalar);
  result.elements[2][0] = ((uint64)a->elements[2][0] * scalar);
  result.elements[2][1] = ((uint64)a->elements[2][1] * scalar);
  result.elements[2][2] = ((uint64)a->elements[2][2] * scalar);

  *out = result;
}

/*
Summary: multiply BMatrix3u64 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3u64_multiply(const BMatrix3u64 *a, const BMatrix3u64 *b, BMatrix3u64 *out) {
  BMatrix3u64 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (((uint64)a->elements[0][0] * (uint64)b->elements[0][0]) + ((uint64)a->elements[0][1] * (uint64)b->elements[1][0]) +
                           ((uint64)a->elements[0][2] * (uint64)b->elements[2][0]));
  result.elements[0][1] = (((uint64)a->elements[0][0] * (uint64)b->elements[0][1]) + ((uint64)a->elements[0][1] * (uint64)b->elements[1][1]) +
                           ((uint64)a->elements[0][2] * (uint64)b->elements[2][1]));
  result.elements[0][2] = (((uint64)a->elements[0][0] * (uint64)b->elements[0][2]) + ((uint64)a->elements[0][1] * (uint64)b->elements[1][2]) +
                           ((uint64)a->elements[0][2] * (uint64)b->elements[2][2]));
  result.elements[1][0] = (((uint64)a->elements[1][0] * (uint64)b->elements[0][0]) + ((uint64)a->elements[1][1] * (uint64)b->elements[1][0]) +
                           ((uint64)a->elements[1][2] * (uint64)b->elements[2][0]));
  result.elements[1][1] = (((uint64)a->elements[1][0] * (uint64)b->elements[0][1]) + ((uint64)a->elements[1][1] * (uint64)b->elements[1][1]) +
                           ((uint64)a->elements[1][2] * (uint64)b->elements[2][1]));
  result.elements[1][2] = (((uint64)a->elements[1][0] * (uint64)b->elements[0][2]) + ((uint64)a->elements[1][1] * (uint64)b->elements[1][2]) +
                           ((uint64)a->elements[1][2] * (uint64)b->elements[2][2]));
  result.elements[2][0] = (((uint64)a->elements[2][0] * (uint64)b->elements[0][0]) + ((uint64)a->elements[2][1] * (uint64)b->elements[1][0]) +
                           ((uint64)a->elements[2][2] * (uint64)b->elements[2][0]));
  result.elements[2][1] = (((uint64)a->elements[2][0] * (uint64)b->elements[0][1]) + ((uint64)a->elements[2][1] * (uint64)b->elements[1][1]) +
                           ((uint64)a->elements[2][2] * (uint64)b->elements[2][1]));
  result.elements[2][2] = (((uint64)a->elements[2][0] * (uint64)b->elements[0][2]) + ((uint64)a->elements[2][1] * (uint64)b->elements[1][2]) +
                           ((uint64)a->elements[2][2] * (uint64)b->elements[2][2]));

  *out = result;
}

/*
Summary: transpose BMatrix3u64 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3u64_transpose(const BMatrix3u64 *a, BMatrix3u64 *out) {
  BMatrix3u64 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = (uint64)(a->elements[0][0]);
  result.elements[0][1] = (uint64)(a->elements[1][0]);
  result.elements[0][2] = (uint64)(a->elements[2][0]);
  result.elements[1][0] = (uint64)(a->elements[0][1]);
  result.elements[1][1] = (uint64)(a->elements[1][1]);
  result.elements[1][2] = (uint64)(a->elements[2][1]);
  result.elements[2][0] = (uint64)(a->elements[0][2]);
  result.elements[2][1] = (uint64)(a->elements[1][2]);
  result.elements[2][2] = (uint64)(a->elements[2][2]);

  *out = result;
}

/*
Summary: get the trace of BMatrix3u64.
Returns: sum of the diagonal.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED uint64 blaze_matrix3u64_trace_get(const BMatrix3u64 *matrix) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  return ((uint64)matrix->elements[0][0] + (uint64)matrix->elements[1][1] + (uint64)matrix->elements[2][2]);
}

/*
Summary: get the algebraic determinant of BMatrix3u64.
Returns: determinant in the component arithmetic.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED uint64 blaze_matrix3u64_determinant_get(const BMatrix3u64 *matrix) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  return ((matrix->elements[0][0] * ((matrix->elements[1][1] * matrix->elements[2][2]) - (matrix->elements[1][2] * matrix->elements[2][1]))) -
          (matrix->elements[0][1] * ((matrix->elements[1][0] * matrix->elements[2][2]) - (matrix->elements[1][2] * matrix->elements[2][0]))) +
          (matrix->elements[0][2] * ((matrix->elements[1][0] * matrix->elements[2][1]) - (matrix->elements[1][1] * matrix->elements[2][0]))));
}

/*
Summary: apply BMatrix3u64 to a column vector.
Ownership: pointers are borrowed; out may alias vector.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix3u64_vector_apply(const BMatrix3u64 *matrix, const BVector3u64 *vector, BVector3u64 *out) {
  BVector3u64 result;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && vector != NULL && out != NULL, "Matrix/vector pointers must not be NULL");

  result.x = (((uint64)matrix->elements[0][0] * (uint64)vector->x) + ((uint64)matrix->elements[0][1] * (uint64)vector->y) +
              ((uint64)matrix->elements[0][2] * (uint64)vector->z));
  result.y = (((uint64)matrix->elements[1][0] * (uint64)vector->x) + ((uint64)matrix->elements[1][1] * (uint64)vector->y) +
              ((uint64)matrix->elements[1][2] * (uint64)vector->z));
  result.z = (((uint64)matrix->elements[2][0] * (uint64)vector->x) + ((uint64)matrix->elements[2][1] * (uint64)vector->y) +
              ((uint64)matrix->elements[2][2] * (uint64)vector->z));

  *out = result;
}

/*
Summary: BMatrix4 values with the selected component type.
*/
#define B_MATRIX4(component_type, label)                                                                                                             \
  typedef struct BMatrix4##label {                                                                                                                   \
    component_type elements[4][4];                                                                                                                   \
  } BMatrix4##label;

B_MATRIX4(real32, f32)
B_MATRIX4(real64, f64)
B_MATRIX4(int8, i8)
B_MATRIX4(int16, i16)
B_MATRIX4(int32, i32)
B_MATRIX4(int64, i64)
B_MATRIX4(uint8, u8)
B_MATRIX4(uint16, u16)
B_MATRIX4(uint32, u32)
B_MATRIX4(uint64, u64)

#undef B_MATRIX4

#if NEXUS_FLOAT_DOUBLE_PRECISION
typedef BMatrix4f64 BMatrix4f;
#else
typedef BMatrix4f32 BMatrix4f;
#endif

/*
Summary: construct the zero BMatrix4f.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4f_zero_make(BMatrix4f *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 0;
  out->elements[0][1] = 0;
  out->elements[0][2] = 0;
  out->elements[0][3] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 0;
  out->elements[1][2] = 0;
  out->elements[1][3] = 0;
  out->elements[2][0] = 0;
  out->elements[2][1] = 0;
  out->elements[2][2] = 0;
  out->elements[2][3] = 0;
  out->elements[3][0] = 0;
  out->elements[3][1] = 0;
  out->elements[3][2] = 0;
  out->elements[3][3] = 0;
}

/*
Summary: construct the identity BMatrix4f.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4f_identity_make(BMatrix4f *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 1;
  out->elements[0][1] = 0;
  out->elements[0][2] = 0;
  out->elements[0][3] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 1;
  out->elements[1][2] = 0;
  out->elements[1][3] = 0;
  out->elements[2][0] = 0;
  out->elements[2][1] = 0;
  out->elements[2][2] = 1;
  out->elements[2][3] = 0;
  out->elements[3][0] = 0;
  out->elements[3][1] = 0;
  out->elements[3][2] = 0;
  out->elements[3][3] = 1;
}

/*
Summary: add BMatrix4f values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4f_add(const BMatrix4f *a, const BMatrix4f *b, BMatrix4f *out) {
  BMatrix4f result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = ((f_real)a->elements[0][0] + (f_real)b->elements[0][0]);
  result.elements[0][1] = ((f_real)a->elements[0][1] + (f_real)b->elements[0][1]);
  result.elements[0][2] = ((f_real)a->elements[0][2] + (f_real)b->elements[0][2]);
  result.elements[0][3] = ((f_real)a->elements[0][3] + (f_real)b->elements[0][3]);
  result.elements[1][0] = ((f_real)a->elements[1][0] + (f_real)b->elements[1][0]);
  result.elements[1][1] = ((f_real)a->elements[1][1] + (f_real)b->elements[1][1]);
  result.elements[1][2] = ((f_real)a->elements[1][2] + (f_real)b->elements[1][2]);
  result.elements[1][3] = ((f_real)a->elements[1][3] + (f_real)b->elements[1][3]);
  result.elements[2][0] = ((f_real)a->elements[2][0] + (f_real)b->elements[2][0]);
  result.elements[2][1] = ((f_real)a->elements[2][1] + (f_real)b->elements[2][1]);
  result.elements[2][2] = ((f_real)a->elements[2][2] + (f_real)b->elements[2][2]);
  result.elements[2][3] = ((f_real)a->elements[2][3] + (f_real)b->elements[2][3]);
  result.elements[3][0] = ((f_real)a->elements[3][0] + (f_real)b->elements[3][0]);
  result.elements[3][1] = ((f_real)a->elements[3][1] + (f_real)b->elements[3][1]);
  result.elements[3][2] = ((f_real)a->elements[3][2] + (f_real)b->elements[3][2]);
  result.elements[3][3] = ((f_real)a->elements[3][3] + (f_real)b->elements[3][3]);

  *out = result;
}

/*
Summary: subtract BMatrix4f values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4f_subtract(const BMatrix4f *a, const BMatrix4f *b, BMatrix4f *out) {
  BMatrix4f result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = ((f_real)a->elements[0][0] - (f_real)b->elements[0][0]);
  result.elements[0][1] = ((f_real)a->elements[0][1] - (f_real)b->elements[0][1]);
  result.elements[0][2] = ((f_real)a->elements[0][2] - (f_real)b->elements[0][2]);
  result.elements[0][3] = ((f_real)a->elements[0][3] - (f_real)b->elements[0][3]);
  result.elements[1][0] = ((f_real)a->elements[1][0] - (f_real)b->elements[1][0]);
  result.elements[1][1] = ((f_real)a->elements[1][1] - (f_real)b->elements[1][1]);
  result.elements[1][2] = ((f_real)a->elements[1][2] - (f_real)b->elements[1][2]);
  result.elements[1][3] = ((f_real)a->elements[1][3] - (f_real)b->elements[1][3]);
  result.elements[2][0] = ((f_real)a->elements[2][0] - (f_real)b->elements[2][0]);
  result.elements[2][1] = ((f_real)a->elements[2][1] - (f_real)b->elements[2][1]);
  result.elements[2][2] = ((f_real)a->elements[2][2] - (f_real)b->elements[2][2]);
  result.elements[2][3] = ((f_real)a->elements[2][3] - (f_real)b->elements[2][3]);
  result.elements[3][0] = ((f_real)a->elements[3][0] - (f_real)b->elements[3][0]);
  result.elements[3][1] = ((f_real)a->elements[3][1] - (f_real)b->elements[3][1]);
  result.elements[3][2] = ((f_real)a->elements[3][2] - (f_real)b->elements[3][2]);
  result.elements[3][3] = ((f_real)a->elements[3][3] - (f_real)b->elements[3][3]);

  *out = result;
}

/*
Summary: multiply scalar BMatrix4f values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4f_multiply_scalar(const BMatrix4f *a, f_real scalar, BMatrix4f *out) {
  BMatrix4f result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = ((f_real)a->elements[0][0] * scalar);
  result.elements[0][1] = ((f_real)a->elements[0][1] * scalar);
  result.elements[0][2] = ((f_real)a->elements[0][2] * scalar);
  result.elements[0][3] = ((f_real)a->elements[0][3] * scalar);
  result.elements[1][0] = ((f_real)a->elements[1][0] * scalar);
  result.elements[1][1] = ((f_real)a->elements[1][1] * scalar);
  result.elements[1][2] = ((f_real)a->elements[1][2] * scalar);
  result.elements[1][3] = ((f_real)a->elements[1][3] * scalar);
  result.elements[2][0] = ((f_real)a->elements[2][0] * scalar);
  result.elements[2][1] = ((f_real)a->elements[2][1] * scalar);
  result.elements[2][2] = ((f_real)a->elements[2][2] * scalar);
  result.elements[2][3] = ((f_real)a->elements[2][3] * scalar);
  result.elements[3][0] = ((f_real)a->elements[3][0] * scalar);
  result.elements[3][1] = ((f_real)a->elements[3][1] * scalar);
  result.elements[3][2] = ((f_real)a->elements[3][2] * scalar);
  result.elements[3][3] = ((f_real)a->elements[3][3] * scalar);

  *out = result;
}

/*
Summary: multiply BMatrix4f values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4f_multiply(const BMatrix4f *a, const BMatrix4f *b, BMatrix4f *out) {
  BMatrix4f result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (((f_real)a->elements[0][0] * (f_real)b->elements[0][0]) + ((f_real)a->elements[0][1] * (f_real)b->elements[1][0]) +
                           ((f_real)a->elements[0][2] * (f_real)b->elements[2][0]) + ((f_real)a->elements[0][3] * (f_real)b->elements[3][0]));
  result.elements[0][1] = (((f_real)a->elements[0][0] * (f_real)b->elements[0][1]) + ((f_real)a->elements[0][1] * (f_real)b->elements[1][1]) +
                           ((f_real)a->elements[0][2] * (f_real)b->elements[2][1]) + ((f_real)a->elements[0][3] * (f_real)b->elements[3][1]));
  result.elements[0][2] = (((f_real)a->elements[0][0] * (f_real)b->elements[0][2]) + ((f_real)a->elements[0][1] * (f_real)b->elements[1][2]) +
                           ((f_real)a->elements[0][2] * (f_real)b->elements[2][2]) + ((f_real)a->elements[0][3] * (f_real)b->elements[3][2]));
  result.elements[0][3] = (((f_real)a->elements[0][0] * (f_real)b->elements[0][3]) + ((f_real)a->elements[0][1] * (f_real)b->elements[1][3]) +
                           ((f_real)a->elements[0][2] * (f_real)b->elements[2][3]) + ((f_real)a->elements[0][3] * (f_real)b->elements[3][3]));
  result.elements[1][0] = (((f_real)a->elements[1][0] * (f_real)b->elements[0][0]) + ((f_real)a->elements[1][1] * (f_real)b->elements[1][0]) +
                           ((f_real)a->elements[1][2] * (f_real)b->elements[2][0]) + ((f_real)a->elements[1][3] * (f_real)b->elements[3][0]));
  result.elements[1][1] = (((f_real)a->elements[1][0] * (f_real)b->elements[0][1]) + ((f_real)a->elements[1][1] * (f_real)b->elements[1][1]) +
                           ((f_real)a->elements[1][2] * (f_real)b->elements[2][1]) + ((f_real)a->elements[1][3] * (f_real)b->elements[3][1]));
  result.elements[1][2] = (((f_real)a->elements[1][0] * (f_real)b->elements[0][2]) + ((f_real)a->elements[1][1] * (f_real)b->elements[1][2]) +
                           ((f_real)a->elements[1][2] * (f_real)b->elements[2][2]) + ((f_real)a->elements[1][3] * (f_real)b->elements[3][2]));
  result.elements[1][3] = (((f_real)a->elements[1][0] * (f_real)b->elements[0][3]) + ((f_real)a->elements[1][1] * (f_real)b->elements[1][3]) +
                           ((f_real)a->elements[1][2] * (f_real)b->elements[2][3]) + ((f_real)a->elements[1][3] * (f_real)b->elements[3][3]));
  result.elements[2][0] = (((f_real)a->elements[2][0] * (f_real)b->elements[0][0]) + ((f_real)a->elements[2][1] * (f_real)b->elements[1][0]) +
                           ((f_real)a->elements[2][2] * (f_real)b->elements[2][0]) + ((f_real)a->elements[2][3] * (f_real)b->elements[3][0]));
  result.elements[2][1] = (((f_real)a->elements[2][0] * (f_real)b->elements[0][1]) + ((f_real)a->elements[2][1] * (f_real)b->elements[1][1]) +
                           ((f_real)a->elements[2][2] * (f_real)b->elements[2][1]) + ((f_real)a->elements[2][3] * (f_real)b->elements[3][1]));
  result.elements[2][2] = (((f_real)a->elements[2][0] * (f_real)b->elements[0][2]) + ((f_real)a->elements[2][1] * (f_real)b->elements[1][2]) +
                           ((f_real)a->elements[2][2] * (f_real)b->elements[2][2]) + ((f_real)a->elements[2][3] * (f_real)b->elements[3][2]));
  result.elements[2][3] = (((f_real)a->elements[2][0] * (f_real)b->elements[0][3]) + ((f_real)a->elements[2][1] * (f_real)b->elements[1][3]) +
                           ((f_real)a->elements[2][2] * (f_real)b->elements[2][3]) + ((f_real)a->elements[2][3] * (f_real)b->elements[3][3]));
  result.elements[3][0] = (((f_real)a->elements[3][0] * (f_real)b->elements[0][0]) + ((f_real)a->elements[3][1] * (f_real)b->elements[1][0]) +
                           ((f_real)a->elements[3][2] * (f_real)b->elements[2][0]) + ((f_real)a->elements[3][3] * (f_real)b->elements[3][0]));
  result.elements[3][1] = (((f_real)a->elements[3][0] * (f_real)b->elements[0][1]) + ((f_real)a->elements[3][1] * (f_real)b->elements[1][1]) +
                           ((f_real)a->elements[3][2] * (f_real)b->elements[2][1]) + ((f_real)a->elements[3][3] * (f_real)b->elements[3][1]));
  result.elements[3][2] = (((f_real)a->elements[3][0] * (f_real)b->elements[0][2]) + ((f_real)a->elements[3][1] * (f_real)b->elements[1][2]) +
                           ((f_real)a->elements[3][2] * (f_real)b->elements[2][2]) + ((f_real)a->elements[3][3] * (f_real)b->elements[3][2]));
  result.elements[3][3] = (((f_real)a->elements[3][0] * (f_real)b->elements[0][3]) + ((f_real)a->elements[3][1] * (f_real)b->elements[1][3]) +
                           ((f_real)a->elements[3][2] * (f_real)b->elements[2][3]) + ((f_real)a->elements[3][3] * (f_real)b->elements[3][3]));

  *out = result;
}

/*
Summary: transpose BMatrix4f values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4f_transpose(const BMatrix4f *a, BMatrix4f *out) {
  BMatrix4f result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = (f_real)(a->elements[0][0]);
  result.elements[0][1] = (f_real)(a->elements[1][0]);
  result.elements[0][2] = (f_real)(a->elements[2][0]);
  result.elements[0][3] = (f_real)(a->elements[3][0]);
  result.elements[1][0] = (f_real)(a->elements[0][1]);
  result.elements[1][1] = (f_real)(a->elements[1][1]);
  result.elements[1][2] = (f_real)(a->elements[2][1]);
  result.elements[1][3] = (f_real)(a->elements[3][1]);
  result.elements[2][0] = (f_real)(a->elements[0][2]);
  result.elements[2][1] = (f_real)(a->elements[1][2]);
  result.elements[2][2] = (f_real)(a->elements[2][2]);
  result.elements[2][3] = (f_real)(a->elements[3][2]);
  result.elements[3][0] = (f_real)(a->elements[0][3]);
  result.elements[3][1] = (f_real)(a->elements[1][3]);
  result.elements[3][2] = (f_real)(a->elements[2][3]);
  result.elements[3][3] = (f_real)(a->elements[3][3]);

  *out = result;
}

/*
Summary: get the trace of BMatrix4f.
Returns: sum of the diagonal.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED f_real blaze_matrix4f_trace_get(const BMatrix4f *matrix) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  return ((f_real)matrix->elements[0][0] + (f_real)matrix->elements[1][1] + (f_real)matrix->elements[2][2] + (f_real)matrix->elements[3][3]);
}

/*
Summary: get the algebraic determinant of BMatrix4f.
Returns: determinant in the component arithmetic.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED f_real blaze_matrix4f_determinant_get(const BMatrix4f *matrix) {
  f_real top_01;
  f_real top_02;
  f_real top_03;
  f_real top_12;
  f_real top_13;
  f_real top_23;
  f_real bottom_01;
  f_real bottom_02;
  f_real bottom_03;
  f_real bottom_12;
  f_real bottom_13;
  f_real bottom_23;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  top_01 = ((matrix->elements[0][0] * matrix->elements[1][1]) - (matrix->elements[0][1] * matrix->elements[1][0]));
  top_02 = ((matrix->elements[0][0] * matrix->elements[1][2]) - (matrix->elements[0][2] * matrix->elements[1][0]));
  top_03 = ((matrix->elements[0][0] * matrix->elements[1][3]) - (matrix->elements[0][3] * matrix->elements[1][0]));
  top_12 = ((matrix->elements[0][1] * matrix->elements[1][2]) - (matrix->elements[0][2] * matrix->elements[1][1]));
  top_13 = ((matrix->elements[0][1] * matrix->elements[1][3]) - (matrix->elements[0][3] * matrix->elements[1][1]));
  top_23 = ((matrix->elements[0][2] * matrix->elements[1][3]) - (matrix->elements[0][3] * matrix->elements[1][2]));

  bottom_01 = ((matrix->elements[2][0] * matrix->elements[3][1]) - (matrix->elements[2][1] * matrix->elements[3][0]));
  bottom_02 = ((matrix->elements[2][0] * matrix->elements[3][2]) - (matrix->elements[2][2] * matrix->elements[3][0]));
  bottom_03 = ((matrix->elements[2][0] * matrix->elements[3][3]) - (matrix->elements[2][3] * matrix->elements[3][0]));
  bottom_12 = ((matrix->elements[2][1] * matrix->elements[3][2]) - (matrix->elements[2][2] * matrix->elements[3][1]));
  bottom_13 = ((matrix->elements[2][1] * matrix->elements[3][3]) - (matrix->elements[2][3] * matrix->elements[3][1]));
  bottom_23 = ((matrix->elements[2][2] * matrix->elements[3][3]) - (matrix->elements[2][3] * matrix->elements[3][2]));

  return ((top_01 * bottom_23) - (top_02 * bottom_13) + (top_03 * bottom_12) + (top_12 * bottom_03) - (top_13 * bottom_02) + (top_23 * bottom_01));
}

/*
Summary: apply BMatrix4f to a column vector.
Ownership: pointers are borrowed; out may alias vector.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4f_vector_apply(const BMatrix4f *matrix, const BVector4f *vector, BVector4f *out) {
  BVector4f result;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && vector != NULL && out != NULL, "Matrix/vector pointers must not be NULL");

  result.x = (((f_real)matrix->elements[0][0] * (f_real)vector->x) + ((f_real)matrix->elements[0][1] * (f_real)vector->y) +
              ((f_real)matrix->elements[0][2] * (f_real)vector->z) + ((f_real)matrix->elements[0][3] * (f_real)vector->w));
  result.y = (((f_real)matrix->elements[1][0] * (f_real)vector->x) + ((f_real)matrix->elements[1][1] * (f_real)vector->y) +
              ((f_real)matrix->elements[1][2] * (f_real)vector->z) + ((f_real)matrix->elements[1][3] * (f_real)vector->w));
  result.z = (((f_real)matrix->elements[2][0] * (f_real)vector->x) + ((f_real)matrix->elements[2][1] * (f_real)vector->y) +
              ((f_real)matrix->elements[2][2] * (f_real)vector->z) + ((f_real)matrix->elements[2][3] * (f_real)vector->w));
  result.w = (((f_real)matrix->elements[3][0] * (f_real)vector->x) + ((f_real)matrix->elements[3][1] * (f_real)vector->y) +
              ((f_real)matrix->elements[3][2] * (f_real)vector->z) + ((f_real)matrix->elements[3][3] * (f_real)vector->w));

  *out = result;
}

/*
Summary: construct the zero BMatrix4f32.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4f32_zero_make(BMatrix4f32 *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 0;
  out->elements[0][1] = 0;
  out->elements[0][2] = 0;
  out->elements[0][3] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 0;
  out->elements[1][2] = 0;
  out->elements[1][3] = 0;
  out->elements[2][0] = 0;
  out->elements[2][1] = 0;
  out->elements[2][2] = 0;
  out->elements[2][3] = 0;
  out->elements[3][0] = 0;
  out->elements[3][1] = 0;
  out->elements[3][2] = 0;
  out->elements[3][3] = 0;
}

/*
Summary: construct the identity BMatrix4f32.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4f32_identity_make(BMatrix4f32 *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 1;
  out->elements[0][1] = 0;
  out->elements[0][2] = 0;
  out->elements[0][3] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 1;
  out->elements[1][2] = 0;
  out->elements[1][3] = 0;
  out->elements[2][0] = 0;
  out->elements[2][1] = 0;
  out->elements[2][2] = 1;
  out->elements[2][3] = 0;
  out->elements[3][0] = 0;
  out->elements[3][1] = 0;
  out->elements[3][2] = 0;
  out->elements[3][3] = 1;
}

/*
Summary: add BMatrix4f32 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4f32_add(const BMatrix4f32 *a, const BMatrix4f32 *b, BMatrix4f32 *out) {
  BMatrix4f32 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = ((real32)a->elements[0][0] + (real32)b->elements[0][0]);
  result.elements[0][1] = ((real32)a->elements[0][1] + (real32)b->elements[0][1]);
  result.elements[0][2] = ((real32)a->elements[0][2] + (real32)b->elements[0][2]);
  result.elements[0][3] = ((real32)a->elements[0][3] + (real32)b->elements[0][3]);
  result.elements[1][0] = ((real32)a->elements[1][0] + (real32)b->elements[1][0]);
  result.elements[1][1] = ((real32)a->elements[1][1] + (real32)b->elements[1][1]);
  result.elements[1][2] = ((real32)a->elements[1][2] + (real32)b->elements[1][2]);
  result.elements[1][3] = ((real32)a->elements[1][3] + (real32)b->elements[1][3]);
  result.elements[2][0] = ((real32)a->elements[2][0] + (real32)b->elements[2][0]);
  result.elements[2][1] = ((real32)a->elements[2][1] + (real32)b->elements[2][1]);
  result.elements[2][2] = ((real32)a->elements[2][2] + (real32)b->elements[2][2]);
  result.elements[2][3] = ((real32)a->elements[2][3] + (real32)b->elements[2][3]);
  result.elements[3][0] = ((real32)a->elements[3][0] + (real32)b->elements[3][0]);
  result.elements[3][1] = ((real32)a->elements[3][1] + (real32)b->elements[3][1]);
  result.elements[3][2] = ((real32)a->elements[3][2] + (real32)b->elements[3][2]);
  result.elements[3][3] = ((real32)a->elements[3][3] + (real32)b->elements[3][3]);

  *out = result;
}

/*
Summary: subtract BMatrix4f32 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4f32_subtract(const BMatrix4f32 *a, const BMatrix4f32 *b, BMatrix4f32 *out) {
  BMatrix4f32 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = ((real32)a->elements[0][0] - (real32)b->elements[0][0]);
  result.elements[0][1] = ((real32)a->elements[0][1] - (real32)b->elements[0][1]);
  result.elements[0][2] = ((real32)a->elements[0][2] - (real32)b->elements[0][2]);
  result.elements[0][3] = ((real32)a->elements[0][3] - (real32)b->elements[0][3]);
  result.elements[1][0] = ((real32)a->elements[1][0] - (real32)b->elements[1][0]);
  result.elements[1][1] = ((real32)a->elements[1][1] - (real32)b->elements[1][1]);
  result.elements[1][2] = ((real32)a->elements[1][2] - (real32)b->elements[1][2]);
  result.elements[1][3] = ((real32)a->elements[1][3] - (real32)b->elements[1][3]);
  result.elements[2][0] = ((real32)a->elements[2][0] - (real32)b->elements[2][0]);
  result.elements[2][1] = ((real32)a->elements[2][1] - (real32)b->elements[2][1]);
  result.elements[2][2] = ((real32)a->elements[2][2] - (real32)b->elements[2][2]);
  result.elements[2][3] = ((real32)a->elements[2][3] - (real32)b->elements[2][3]);
  result.elements[3][0] = ((real32)a->elements[3][0] - (real32)b->elements[3][0]);
  result.elements[3][1] = ((real32)a->elements[3][1] - (real32)b->elements[3][1]);
  result.elements[3][2] = ((real32)a->elements[3][2] - (real32)b->elements[3][2]);
  result.elements[3][3] = ((real32)a->elements[3][3] - (real32)b->elements[3][3]);

  *out = result;
}

/*
Summary: multiply scalar BMatrix4f32 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4f32_multiply_scalar(const BMatrix4f32 *a, real32 scalar, BMatrix4f32 *out) {
  BMatrix4f32 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = ((real32)a->elements[0][0] * scalar);
  result.elements[0][1] = ((real32)a->elements[0][1] * scalar);
  result.elements[0][2] = ((real32)a->elements[0][2] * scalar);
  result.elements[0][3] = ((real32)a->elements[0][3] * scalar);
  result.elements[1][0] = ((real32)a->elements[1][0] * scalar);
  result.elements[1][1] = ((real32)a->elements[1][1] * scalar);
  result.elements[1][2] = ((real32)a->elements[1][2] * scalar);
  result.elements[1][3] = ((real32)a->elements[1][3] * scalar);
  result.elements[2][0] = ((real32)a->elements[2][0] * scalar);
  result.elements[2][1] = ((real32)a->elements[2][1] * scalar);
  result.elements[2][2] = ((real32)a->elements[2][2] * scalar);
  result.elements[2][3] = ((real32)a->elements[2][3] * scalar);
  result.elements[3][0] = ((real32)a->elements[3][0] * scalar);
  result.elements[3][1] = ((real32)a->elements[3][1] * scalar);
  result.elements[3][2] = ((real32)a->elements[3][2] * scalar);
  result.elements[3][3] = ((real32)a->elements[3][3] * scalar);

  *out = result;
}

/*
Summary: multiply BMatrix4f32 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4f32_multiply(const BMatrix4f32 *a, const BMatrix4f32 *b, BMatrix4f32 *out) {
  BMatrix4f32 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (((real32)a->elements[0][0] * (real32)b->elements[0][0]) + ((real32)a->elements[0][1] * (real32)b->elements[1][0]) +
                           ((real32)a->elements[0][2] * (real32)b->elements[2][0]) + ((real32)a->elements[0][3] * (real32)b->elements[3][0]));
  result.elements[0][1] = (((real32)a->elements[0][0] * (real32)b->elements[0][1]) + ((real32)a->elements[0][1] * (real32)b->elements[1][1]) +
                           ((real32)a->elements[0][2] * (real32)b->elements[2][1]) + ((real32)a->elements[0][3] * (real32)b->elements[3][1]));
  result.elements[0][2] = (((real32)a->elements[0][0] * (real32)b->elements[0][2]) + ((real32)a->elements[0][1] * (real32)b->elements[1][2]) +
                           ((real32)a->elements[0][2] * (real32)b->elements[2][2]) + ((real32)a->elements[0][3] * (real32)b->elements[3][2]));
  result.elements[0][3] = (((real32)a->elements[0][0] * (real32)b->elements[0][3]) + ((real32)a->elements[0][1] * (real32)b->elements[1][3]) +
                           ((real32)a->elements[0][2] * (real32)b->elements[2][3]) + ((real32)a->elements[0][3] * (real32)b->elements[3][3]));
  result.elements[1][0] = (((real32)a->elements[1][0] * (real32)b->elements[0][0]) + ((real32)a->elements[1][1] * (real32)b->elements[1][0]) +
                           ((real32)a->elements[1][2] * (real32)b->elements[2][0]) + ((real32)a->elements[1][3] * (real32)b->elements[3][0]));
  result.elements[1][1] = (((real32)a->elements[1][0] * (real32)b->elements[0][1]) + ((real32)a->elements[1][1] * (real32)b->elements[1][1]) +
                           ((real32)a->elements[1][2] * (real32)b->elements[2][1]) + ((real32)a->elements[1][3] * (real32)b->elements[3][1]));
  result.elements[1][2] = (((real32)a->elements[1][0] * (real32)b->elements[0][2]) + ((real32)a->elements[1][1] * (real32)b->elements[1][2]) +
                           ((real32)a->elements[1][2] * (real32)b->elements[2][2]) + ((real32)a->elements[1][3] * (real32)b->elements[3][2]));
  result.elements[1][3] = (((real32)a->elements[1][0] * (real32)b->elements[0][3]) + ((real32)a->elements[1][1] * (real32)b->elements[1][3]) +
                           ((real32)a->elements[1][2] * (real32)b->elements[2][3]) + ((real32)a->elements[1][3] * (real32)b->elements[3][3]));
  result.elements[2][0] = (((real32)a->elements[2][0] * (real32)b->elements[0][0]) + ((real32)a->elements[2][1] * (real32)b->elements[1][0]) +
                           ((real32)a->elements[2][2] * (real32)b->elements[2][0]) + ((real32)a->elements[2][3] * (real32)b->elements[3][0]));
  result.elements[2][1] = (((real32)a->elements[2][0] * (real32)b->elements[0][1]) + ((real32)a->elements[2][1] * (real32)b->elements[1][1]) +
                           ((real32)a->elements[2][2] * (real32)b->elements[2][1]) + ((real32)a->elements[2][3] * (real32)b->elements[3][1]));
  result.elements[2][2] = (((real32)a->elements[2][0] * (real32)b->elements[0][2]) + ((real32)a->elements[2][1] * (real32)b->elements[1][2]) +
                           ((real32)a->elements[2][2] * (real32)b->elements[2][2]) + ((real32)a->elements[2][3] * (real32)b->elements[3][2]));
  result.elements[2][3] = (((real32)a->elements[2][0] * (real32)b->elements[0][3]) + ((real32)a->elements[2][1] * (real32)b->elements[1][3]) +
                           ((real32)a->elements[2][2] * (real32)b->elements[2][3]) + ((real32)a->elements[2][3] * (real32)b->elements[3][3]));
  result.elements[3][0] = (((real32)a->elements[3][0] * (real32)b->elements[0][0]) + ((real32)a->elements[3][1] * (real32)b->elements[1][0]) +
                           ((real32)a->elements[3][2] * (real32)b->elements[2][0]) + ((real32)a->elements[3][3] * (real32)b->elements[3][0]));
  result.elements[3][1] = (((real32)a->elements[3][0] * (real32)b->elements[0][1]) + ((real32)a->elements[3][1] * (real32)b->elements[1][1]) +
                           ((real32)a->elements[3][2] * (real32)b->elements[2][1]) + ((real32)a->elements[3][3] * (real32)b->elements[3][1]));
  result.elements[3][2] = (((real32)a->elements[3][0] * (real32)b->elements[0][2]) + ((real32)a->elements[3][1] * (real32)b->elements[1][2]) +
                           ((real32)a->elements[3][2] * (real32)b->elements[2][2]) + ((real32)a->elements[3][3] * (real32)b->elements[3][2]));
  result.elements[3][3] = (((real32)a->elements[3][0] * (real32)b->elements[0][3]) + ((real32)a->elements[3][1] * (real32)b->elements[1][3]) +
                           ((real32)a->elements[3][2] * (real32)b->elements[2][3]) + ((real32)a->elements[3][3] * (real32)b->elements[3][3]));

  *out = result;
}

/*
Summary: transpose BMatrix4f32 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4f32_transpose(const BMatrix4f32 *a, BMatrix4f32 *out) {
  BMatrix4f32 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = (real32)(a->elements[0][0]);
  result.elements[0][1] = (real32)(a->elements[1][0]);
  result.elements[0][2] = (real32)(a->elements[2][0]);
  result.elements[0][3] = (real32)(a->elements[3][0]);
  result.elements[1][0] = (real32)(a->elements[0][1]);
  result.elements[1][1] = (real32)(a->elements[1][1]);
  result.elements[1][2] = (real32)(a->elements[2][1]);
  result.elements[1][3] = (real32)(a->elements[3][1]);
  result.elements[2][0] = (real32)(a->elements[0][2]);
  result.elements[2][1] = (real32)(a->elements[1][2]);
  result.elements[2][2] = (real32)(a->elements[2][2]);
  result.elements[2][3] = (real32)(a->elements[3][2]);
  result.elements[3][0] = (real32)(a->elements[0][3]);
  result.elements[3][1] = (real32)(a->elements[1][3]);
  result.elements[3][2] = (real32)(a->elements[2][3]);
  result.elements[3][3] = (real32)(a->elements[3][3]);

  *out = result;
}

/*
Summary: get the trace of BMatrix4f32.
Returns: sum of the diagonal.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED real32 blaze_matrix4f32_trace_get(const BMatrix4f32 *matrix) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  return ((real32)matrix->elements[0][0] + (real32)matrix->elements[1][1] + (real32)matrix->elements[2][2] + (real32)matrix->elements[3][3]);
}

/*
Summary: get the algebraic determinant of BMatrix4f32.
Returns: determinant in the component arithmetic.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED real32 blaze_matrix4f32_determinant_get(const BMatrix4f32 *matrix) {
  real32 top_01;
  real32 top_02;
  real32 top_03;
  real32 top_12;
  real32 top_13;
  real32 top_23;
  real32 bottom_01;
  real32 bottom_02;
  real32 bottom_03;
  real32 bottom_12;
  real32 bottom_13;
  real32 bottom_23;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  top_01 = ((matrix->elements[0][0] * matrix->elements[1][1]) - (matrix->elements[0][1] * matrix->elements[1][0]));
  top_02 = ((matrix->elements[0][0] * matrix->elements[1][2]) - (matrix->elements[0][2] * matrix->elements[1][0]));
  top_03 = ((matrix->elements[0][0] * matrix->elements[1][3]) - (matrix->elements[0][3] * matrix->elements[1][0]));
  top_12 = ((matrix->elements[0][1] * matrix->elements[1][2]) - (matrix->elements[0][2] * matrix->elements[1][1]));
  top_13 = ((matrix->elements[0][1] * matrix->elements[1][3]) - (matrix->elements[0][3] * matrix->elements[1][1]));
  top_23 = ((matrix->elements[0][2] * matrix->elements[1][3]) - (matrix->elements[0][3] * matrix->elements[1][2]));

  bottom_01 = ((matrix->elements[2][0] * matrix->elements[3][1]) - (matrix->elements[2][1] * matrix->elements[3][0]));
  bottom_02 = ((matrix->elements[2][0] * matrix->elements[3][2]) - (matrix->elements[2][2] * matrix->elements[3][0]));
  bottom_03 = ((matrix->elements[2][0] * matrix->elements[3][3]) - (matrix->elements[2][3] * matrix->elements[3][0]));
  bottom_12 = ((matrix->elements[2][1] * matrix->elements[3][2]) - (matrix->elements[2][2] * matrix->elements[3][1]));
  bottom_13 = ((matrix->elements[2][1] * matrix->elements[3][3]) - (matrix->elements[2][3] * matrix->elements[3][1]));
  bottom_23 = ((matrix->elements[2][2] * matrix->elements[3][3]) - (matrix->elements[2][3] * matrix->elements[3][2]));

  return ((top_01 * bottom_23) - (top_02 * bottom_13) + (top_03 * bottom_12) + (top_12 * bottom_03) - (top_13 * bottom_02) + (top_23 * bottom_01));
}

/*
Summary: apply BMatrix4f32 to a column vector.
Ownership: pointers are borrowed; out may alias vector.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4f32_vector_apply(const BMatrix4f32 *matrix, const BVector4f32 *vector, BVector4f32 *out) {
  BVector4f32 result;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && vector != NULL && out != NULL, "Matrix/vector pointers must not be NULL");

  result.x = (((real32)matrix->elements[0][0] * (real32)vector->x) + ((real32)matrix->elements[0][1] * (real32)vector->y) +
              ((real32)matrix->elements[0][2] * (real32)vector->z) + ((real32)matrix->elements[0][3] * (real32)vector->w));
  result.y = (((real32)matrix->elements[1][0] * (real32)vector->x) + ((real32)matrix->elements[1][1] * (real32)vector->y) +
              ((real32)matrix->elements[1][2] * (real32)vector->z) + ((real32)matrix->elements[1][3] * (real32)vector->w));
  result.z = (((real32)matrix->elements[2][0] * (real32)vector->x) + ((real32)matrix->elements[2][1] * (real32)vector->y) +
              ((real32)matrix->elements[2][2] * (real32)vector->z) + ((real32)matrix->elements[2][3] * (real32)vector->w));
  result.w = (((real32)matrix->elements[3][0] * (real32)vector->x) + ((real32)matrix->elements[3][1] * (real32)vector->y) +
              ((real32)matrix->elements[3][2] * (real32)vector->z) + ((real32)matrix->elements[3][3] * (real32)vector->w));

  *out = result;
}

/*
Summary: solve a BMatrix4f32 using partial pivoting.
Description: finite inputs only; output is committed only on success.
Returns: FALSE for singular, non-finite, or overflowing arithmetic.
Ownership: pointers are borrowed; output may alias input.
Errors: NULL pointers assert.
*/
extern boolean blaze_matrix4f32_solve(const BMatrix4f32 *matrix, const BVector4f32 *right, BVector4f32 *out);

/*
Summary: invert a BMatrix4f32 using partial pivoting.
Description: finite inputs only; output is committed only on success.
Returns: FALSE for singular, non-finite, or overflowing arithmetic.
Ownership: pointers are borrowed; output may alias input.
Errors: NULL pointers assert.
*/
extern boolean blaze_matrix4f32_invert(const BMatrix4f32 *matrix, BMatrix4f32 *out);

/*
Summary: construct the zero BMatrix4f64.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4f64_zero_make(BMatrix4f64 *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 0;
  out->elements[0][1] = 0;
  out->elements[0][2] = 0;
  out->elements[0][3] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 0;
  out->elements[1][2] = 0;
  out->elements[1][3] = 0;
  out->elements[2][0] = 0;
  out->elements[2][1] = 0;
  out->elements[2][2] = 0;
  out->elements[2][3] = 0;
  out->elements[3][0] = 0;
  out->elements[3][1] = 0;
  out->elements[3][2] = 0;
  out->elements[3][3] = 0;
}

/*
Summary: construct the identity BMatrix4f64.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4f64_identity_make(BMatrix4f64 *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 1;
  out->elements[0][1] = 0;
  out->elements[0][2] = 0;
  out->elements[0][3] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 1;
  out->elements[1][2] = 0;
  out->elements[1][3] = 0;
  out->elements[2][0] = 0;
  out->elements[2][1] = 0;
  out->elements[2][2] = 1;
  out->elements[2][3] = 0;
  out->elements[3][0] = 0;
  out->elements[3][1] = 0;
  out->elements[3][2] = 0;
  out->elements[3][3] = 1;
}

/*
Summary: add BMatrix4f64 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4f64_add(const BMatrix4f64 *a, const BMatrix4f64 *b, BMatrix4f64 *out) {
  BMatrix4f64 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = ((real64)a->elements[0][0] + (real64)b->elements[0][0]);
  result.elements[0][1] = ((real64)a->elements[0][1] + (real64)b->elements[0][1]);
  result.elements[0][2] = ((real64)a->elements[0][2] + (real64)b->elements[0][2]);
  result.elements[0][3] = ((real64)a->elements[0][3] + (real64)b->elements[0][3]);
  result.elements[1][0] = ((real64)a->elements[1][0] + (real64)b->elements[1][0]);
  result.elements[1][1] = ((real64)a->elements[1][1] + (real64)b->elements[1][1]);
  result.elements[1][2] = ((real64)a->elements[1][2] + (real64)b->elements[1][2]);
  result.elements[1][3] = ((real64)a->elements[1][3] + (real64)b->elements[1][3]);
  result.elements[2][0] = ((real64)a->elements[2][0] + (real64)b->elements[2][0]);
  result.elements[2][1] = ((real64)a->elements[2][1] + (real64)b->elements[2][1]);
  result.elements[2][2] = ((real64)a->elements[2][2] + (real64)b->elements[2][2]);
  result.elements[2][3] = ((real64)a->elements[2][3] + (real64)b->elements[2][3]);
  result.elements[3][0] = ((real64)a->elements[3][0] + (real64)b->elements[3][0]);
  result.elements[3][1] = ((real64)a->elements[3][1] + (real64)b->elements[3][1]);
  result.elements[3][2] = ((real64)a->elements[3][2] + (real64)b->elements[3][2]);
  result.elements[3][3] = ((real64)a->elements[3][3] + (real64)b->elements[3][3]);

  *out = result;
}

/*
Summary: subtract BMatrix4f64 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4f64_subtract(const BMatrix4f64 *a, const BMatrix4f64 *b, BMatrix4f64 *out) {
  BMatrix4f64 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = ((real64)a->elements[0][0] - (real64)b->elements[0][0]);
  result.elements[0][1] = ((real64)a->elements[0][1] - (real64)b->elements[0][1]);
  result.elements[0][2] = ((real64)a->elements[0][2] - (real64)b->elements[0][2]);
  result.elements[0][3] = ((real64)a->elements[0][3] - (real64)b->elements[0][3]);
  result.elements[1][0] = ((real64)a->elements[1][0] - (real64)b->elements[1][0]);
  result.elements[1][1] = ((real64)a->elements[1][1] - (real64)b->elements[1][1]);
  result.elements[1][2] = ((real64)a->elements[1][2] - (real64)b->elements[1][2]);
  result.elements[1][3] = ((real64)a->elements[1][3] - (real64)b->elements[1][3]);
  result.elements[2][0] = ((real64)a->elements[2][0] - (real64)b->elements[2][0]);
  result.elements[2][1] = ((real64)a->elements[2][1] - (real64)b->elements[2][1]);
  result.elements[2][2] = ((real64)a->elements[2][2] - (real64)b->elements[2][2]);
  result.elements[2][3] = ((real64)a->elements[2][3] - (real64)b->elements[2][3]);
  result.elements[3][0] = ((real64)a->elements[3][0] - (real64)b->elements[3][0]);
  result.elements[3][1] = ((real64)a->elements[3][1] - (real64)b->elements[3][1]);
  result.elements[3][2] = ((real64)a->elements[3][2] - (real64)b->elements[3][2]);
  result.elements[3][3] = ((real64)a->elements[3][3] - (real64)b->elements[3][3]);

  *out = result;
}

/*
Summary: multiply scalar BMatrix4f64 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4f64_multiply_scalar(const BMatrix4f64 *a, real64 scalar, BMatrix4f64 *out) {
  BMatrix4f64 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = ((real64)a->elements[0][0] * scalar);
  result.elements[0][1] = ((real64)a->elements[0][1] * scalar);
  result.elements[0][2] = ((real64)a->elements[0][2] * scalar);
  result.elements[0][3] = ((real64)a->elements[0][3] * scalar);
  result.elements[1][0] = ((real64)a->elements[1][0] * scalar);
  result.elements[1][1] = ((real64)a->elements[1][1] * scalar);
  result.elements[1][2] = ((real64)a->elements[1][2] * scalar);
  result.elements[1][3] = ((real64)a->elements[1][3] * scalar);
  result.elements[2][0] = ((real64)a->elements[2][0] * scalar);
  result.elements[2][1] = ((real64)a->elements[2][1] * scalar);
  result.elements[2][2] = ((real64)a->elements[2][2] * scalar);
  result.elements[2][3] = ((real64)a->elements[2][3] * scalar);
  result.elements[3][0] = ((real64)a->elements[3][0] * scalar);
  result.elements[3][1] = ((real64)a->elements[3][1] * scalar);
  result.elements[3][2] = ((real64)a->elements[3][2] * scalar);
  result.elements[3][3] = ((real64)a->elements[3][3] * scalar);

  *out = result;
}

/*
Summary: multiply BMatrix4f64 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4f64_multiply(const BMatrix4f64 *a, const BMatrix4f64 *b, BMatrix4f64 *out) {
  BMatrix4f64 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (((real64)a->elements[0][0] * (real64)b->elements[0][0]) + ((real64)a->elements[0][1] * (real64)b->elements[1][0]) +
                           ((real64)a->elements[0][2] * (real64)b->elements[2][0]) + ((real64)a->elements[0][3] * (real64)b->elements[3][0]));
  result.elements[0][1] = (((real64)a->elements[0][0] * (real64)b->elements[0][1]) + ((real64)a->elements[0][1] * (real64)b->elements[1][1]) +
                           ((real64)a->elements[0][2] * (real64)b->elements[2][1]) + ((real64)a->elements[0][3] * (real64)b->elements[3][1]));
  result.elements[0][2] = (((real64)a->elements[0][0] * (real64)b->elements[0][2]) + ((real64)a->elements[0][1] * (real64)b->elements[1][2]) +
                           ((real64)a->elements[0][2] * (real64)b->elements[2][2]) + ((real64)a->elements[0][3] * (real64)b->elements[3][2]));
  result.elements[0][3] = (((real64)a->elements[0][0] * (real64)b->elements[0][3]) + ((real64)a->elements[0][1] * (real64)b->elements[1][3]) +
                           ((real64)a->elements[0][2] * (real64)b->elements[2][3]) + ((real64)a->elements[0][3] * (real64)b->elements[3][3]));
  result.elements[1][0] = (((real64)a->elements[1][0] * (real64)b->elements[0][0]) + ((real64)a->elements[1][1] * (real64)b->elements[1][0]) +
                           ((real64)a->elements[1][2] * (real64)b->elements[2][0]) + ((real64)a->elements[1][3] * (real64)b->elements[3][0]));
  result.elements[1][1] = (((real64)a->elements[1][0] * (real64)b->elements[0][1]) + ((real64)a->elements[1][1] * (real64)b->elements[1][1]) +
                           ((real64)a->elements[1][2] * (real64)b->elements[2][1]) + ((real64)a->elements[1][3] * (real64)b->elements[3][1]));
  result.elements[1][2] = (((real64)a->elements[1][0] * (real64)b->elements[0][2]) + ((real64)a->elements[1][1] * (real64)b->elements[1][2]) +
                           ((real64)a->elements[1][2] * (real64)b->elements[2][2]) + ((real64)a->elements[1][3] * (real64)b->elements[3][2]));
  result.elements[1][3] = (((real64)a->elements[1][0] * (real64)b->elements[0][3]) + ((real64)a->elements[1][1] * (real64)b->elements[1][3]) +
                           ((real64)a->elements[1][2] * (real64)b->elements[2][3]) + ((real64)a->elements[1][3] * (real64)b->elements[3][3]));
  result.elements[2][0] = (((real64)a->elements[2][0] * (real64)b->elements[0][0]) + ((real64)a->elements[2][1] * (real64)b->elements[1][0]) +
                           ((real64)a->elements[2][2] * (real64)b->elements[2][0]) + ((real64)a->elements[2][3] * (real64)b->elements[3][0]));
  result.elements[2][1] = (((real64)a->elements[2][0] * (real64)b->elements[0][1]) + ((real64)a->elements[2][1] * (real64)b->elements[1][1]) +
                           ((real64)a->elements[2][2] * (real64)b->elements[2][1]) + ((real64)a->elements[2][3] * (real64)b->elements[3][1]));
  result.elements[2][2] = (((real64)a->elements[2][0] * (real64)b->elements[0][2]) + ((real64)a->elements[2][1] * (real64)b->elements[1][2]) +
                           ((real64)a->elements[2][2] * (real64)b->elements[2][2]) + ((real64)a->elements[2][3] * (real64)b->elements[3][2]));
  result.elements[2][3] = (((real64)a->elements[2][0] * (real64)b->elements[0][3]) + ((real64)a->elements[2][1] * (real64)b->elements[1][3]) +
                           ((real64)a->elements[2][2] * (real64)b->elements[2][3]) + ((real64)a->elements[2][3] * (real64)b->elements[3][3]));
  result.elements[3][0] = (((real64)a->elements[3][0] * (real64)b->elements[0][0]) + ((real64)a->elements[3][1] * (real64)b->elements[1][0]) +
                           ((real64)a->elements[3][2] * (real64)b->elements[2][0]) + ((real64)a->elements[3][3] * (real64)b->elements[3][0]));
  result.elements[3][1] = (((real64)a->elements[3][0] * (real64)b->elements[0][1]) + ((real64)a->elements[3][1] * (real64)b->elements[1][1]) +
                           ((real64)a->elements[3][2] * (real64)b->elements[2][1]) + ((real64)a->elements[3][3] * (real64)b->elements[3][1]));
  result.elements[3][2] = (((real64)a->elements[3][0] * (real64)b->elements[0][2]) + ((real64)a->elements[3][1] * (real64)b->elements[1][2]) +
                           ((real64)a->elements[3][2] * (real64)b->elements[2][2]) + ((real64)a->elements[3][3] * (real64)b->elements[3][2]));
  result.elements[3][3] = (((real64)a->elements[3][0] * (real64)b->elements[0][3]) + ((real64)a->elements[3][1] * (real64)b->elements[1][3]) +
                           ((real64)a->elements[3][2] * (real64)b->elements[2][3]) + ((real64)a->elements[3][3] * (real64)b->elements[3][3]));

  *out = result;
}

/*
Summary: transpose BMatrix4f64 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4f64_transpose(const BMatrix4f64 *a, BMatrix4f64 *out) {
  BMatrix4f64 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = (real64)(a->elements[0][0]);
  result.elements[0][1] = (real64)(a->elements[1][0]);
  result.elements[0][2] = (real64)(a->elements[2][0]);
  result.elements[0][3] = (real64)(a->elements[3][0]);
  result.elements[1][0] = (real64)(a->elements[0][1]);
  result.elements[1][1] = (real64)(a->elements[1][1]);
  result.elements[1][2] = (real64)(a->elements[2][1]);
  result.elements[1][3] = (real64)(a->elements[3][1]);
  result.elements[2][0] = (real64)(a->elements[0][2]);
  result.elements[2][1] = (real64)(a->elements[1][2]);
  result.elements[2][2] = (real64)(a->elements[2][2]);
  result.elements[2][3] = (real64)(a->elements[3][2]);
  result.elements[3][0] = (real64)(a->elements[0][3]);
  result.elements[3][1] = (real64)(a->elements[1][3]);
  result.elements[3][2] = (real64)(a->elements[2][3]);
  result.elements[3][3] = (real64)(a->elements[3][3]);

  *out = result;
}

/*
Summary: get the trace of BMatrix4f64.
Returns: sum of the diagonal.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_matrix4f64_trace_get(const BMatrix4f64 *matrix) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  return ((real64)matrix->elements[0][0] + (real64)matrix->elements[1][1] + (real64)matrix->elements[2][2] + (real64)matrix->elements[3][3]);
}

/*
Summary: get the algebraic determinant of BMatrix4f64.
Returns: determinant in the component arithmetic.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_matrix4f64_determinant_get(const BMatrix4f64 *matrix) {
  real64 top_01;
  real64 top_02;
  real64 top_03;
  real64 top_12;
  real64 top_13;
  real64 top_23;
  real64 bottom_01;
  real64 bottom_02;
  real64 bottom_03;
  real64 bottom_12;
  real64 bottom_13;
  real64 bottom_23;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  top_01 = ((matrix->elements[0][0] * matrix->elements[1][1]) - (matrix->elements[0][1] * matrix->elements[1][0]));
  top_02 = ((matrix->elements[0][0] * matrix->elements[1][2]) - (matrix->elements[0][2] * matrix->elements[1][0]));
  top_03 = ((matrix->elements[0][0] * matrix->elements[1][3]) - (matrix->elements[0][3] * matrix->elements[1][0]));
  top_12 = ((matrix->elements[0][1] * matrix->elements[1][2]) - (matrix->elements[0][2] * matrix->elements[1][1]));
  top_13 = ((matrix->elements[0][1] * matrix->elements[1][3]) - (matrix->elements[0][3] * matrix->elements[1][1]));
  top_23 = ((matrix->elements[0][2] * matrix->elements[1][3]) - (matrix->elements[0][3] * matrix->elements[1][2]));

  bottom_01 = ((matrix->elements[2][0] * matrix->elements[3][1]) - (matrix->elements[2][1] * matrix->elements[3][0]));
  bottom_02 = ((matrix->elements[2][0] * matrix->elements[3][2]) - (matrix->elements[2][2] * matrix->elements[3][0]));
  bottom_03 = ((matrix->elements[2][0] * matrix->elements[3][3]) - (matrix->elements[2][3] * matrix->elements[3][0]));
  bottom_12 = ((matrix->elements[2][1] * matrix->elements[3][2]) - (matrix->elements[2][2] * matrix->elements[3][1]));
  bottom_13 = ((matrix->elements[2][1] * matrix->elements[3][3]) - (matrix->elements[2][3] * matrix->elements[3][1]));
  bottom_23 = ((matrix->elements[2][2] * matrix->elements[3][3]) - (matrix->elements[2][3] * matrix->elements[3][2]));

  return ((top_01 * bottom_23) - (top_02 * bottom_13) + (top_03 * bottom_12) + (top_12 * bottom_03) - (top_13 * bottom_02) + (top_23 * bottom_01));
}

/*
Summary: apply BMatrix4f64 to a column vector.
Ownership: pointers are borrowed; out may alias vector.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4f64_vector_apply(const BMatrix4f64 *matrix, const BVector4f64 *vector, BVector4f64 *out) {
  BVector4f64 result;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && vector != NULL && out != NULL, "Matrix/vector pointers must not be NULL");

  result.x = (((real64)matrix->elements[0][0] * (real64)vector->x) + ((real64)matrix->elements[0][1] * (real64)vector->y) +
              ((real64)matrix->elements[0][2] * (real64)vector->z) + ((real64)matrix->elements[0][3] * (real64)vector->w));
  result.y = (((real64)matrix->elements[1][0] * (real64)vector->x) + ((real64)matrix->elements[1][1] * (real64)vector->y) +
              ((real64)matrix->elements[1][2] * (real64)vector->z) + ((real64)matrix->elements[1][3] * (real64)vector->w));
  result.z = (((real64)matrix->elements[2][0] * (real64)vector->x) + ((real64)matrix->elements[2][1] * (real64)vector->y) +
              ((real64)matrix->elements[2][2] * (real64)vector->z) + ((real64)matrix->elements[2][3] * (real64)vector->w));
  result.w = (((real64)matrix->elements[3][0] * (real64)vector->x) + ((real64)matrix->elements[3][1] * (real64)vector->y) +
              ((real64)matrix->elements[3][2] * (real64)vector->z) + ((real64)matrix->elements[3][3] * (real64)vector->w));

  *out = result;
}

/*
Summary: solve a BMatrix4f64 using partial pivoting.
Description: finite inputs only; output is committed only on success.
Returns: FALSE for singular, non-finite, or overflowing arithmetic.
Ownership: pointers are borrowed; output may alias input.
Errors: NULL pointers assert.
*/
extern boolean blaze_matrix4f64_solve(const BMatrix4f64 *matrix, const BVector4f64 *right, BVector4f64 *out);

/*
Summary: invert a BMatrix4f64 using partial pivoting.
Description: finite inputs only; output is committed only on success.
Returns: FALSE for singular, non-finite, or overflowing arithmetic.
Ownership: pointers are borrowed; output may alias input.
Errors: NULL pointers assert.
*/
extern boolean blaze_matrix4f64_invert(const BMatrix4f64 *matrix, BMatrix4f64 *out);

/*
Summary: construct the zero BMatrix4i8.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4i8_zero_make(BMatrix4i8 *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 0;
  out->elements[0][1] = 0;
  out->elements[0][2] = 0;
  out->elements[0][3] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 0;
  out->elements[1][2] = 0;
  out->elements[1][3] = 0;
  out->elements[2][0] = 0;
  out->elements[2][1] = 0;
  out->elements[2][2] = 0;
  out->elements[2][3] = 0;
  out->elements[3][0] = 0;
  out->elements[3][1] = 0;
  out->elements[3][2] = 0;
  out->elements[3][3] = 0;
}

/*
Summary: construct the identity BMatrix4i8.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4i8_identity_make(BMatrix4i8 *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 1;
  out->elements[0][1] = 0;
  out->elements[0][2] = 0;
  out->elements[0][3] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 1;
  out->elements[1][2] = 0;
  out->elements[1][3] = 0;
  out->elements[2][0] = 0;
  out->elements[2][1] = 0;
  out->elements[2][2] = 1;
  out->elements[2][3] = 0;
  out->elements[3][0] = 0;
  out->elements[3][1] = 0;
  out->elements[3][2] = 0;
  out->elements[3][3] = 1;
}

/*
Summary: add BMatrix4i8 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4i8_add(const BMatrix4i8 *a, const BMatrix4i8 *b, BMatrix4i8 *out) {
  BMatrix4i8 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (int8)((int64)a->elements[0][0] + (int64)b->elements[0][0]);
  result.elements[0][1] = (int8)((int64)a->elements[0][1] + (int64)b->elements[0][1]);
  result.elements[0][2] = (int8)((int64)a->elements[0][2] + (int64)b->elements[0][2]);
  result.elements[0][3] = (int8)((int64)a->elements[0][3] + (int64)b->elements[0][3]);
  result.elements[1][0] = (int8)((int64)a->elements[1][0] + (int64)b->elements[1][0]);
  result.elements[1][1] = (int8)((int64)a->elements[1][1] + (int64)b->elements[1][1]);
  result.elements[1][2] = (int8)((int64)a->elements[1][2] + (int64)b->elements[1][2]);
  result.elements[1][3] = (int8)((int64)a->elements[1][3] + (int64)b->elements[1][3]);
  result.elements[2][0] = (int8)((int64)a->elements[2][0] + (int64)b->elements[2][0]);
  result.elements[2][1] = (int8)((int64)a->elements[2][1] + (int64)b->elements[2][1]);
  result.elements[2][2] = (int8)((int64)a->elements[2][2] + (int64)b->elements[2][2]);
  result.elements[2][3] = (int8)((int64)a->elements[2][3] + (int64)b->elements[2][3]);
  result.elements[3][0] = (int8)((int64)a->elements[3][0] + (int64)b->elements[3][0]);
  result.elements[3][1] = (int8)((int64)a->elements[3][1] + (int64)b->elements[3][1]);
  result.elements[3][2] = (int8)((int64)a->elements[3][2] + (int64)b->elements[3][2]);
  result.elements[3][3] = (int8)((int64)a->elements[3][3] + (int64)b->elements[3][3]);

  *out = result;
}

/*
Summary: subtract BMatrix4i8 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4i8_subtract(const BMatrix4i8 *a, const BMatrix4i8 *b, BMatrix4i8 *out) {
  BMatrix4i8 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (int8)((int64)a->elements[0][0] - (int64)b->elements[0][0]);
  result.elements[0][1] = (int8)((int64)a->elements[0][1] - (int64)b->elements[0][1]);
  result.elements[0][2] = (int8)((int64)a->elements[0][2] - (int64)b->elements[0][2]);
  result.elements[0][3] = (int8)((int64)a->elements[0][3] - (int64)b->elements[0][3]);
  result.elements[1][0] = (int8)((int64)a->elements[1][0] - (int64)b->elements[1][0]);
  result.elements[1][1] = (int8)((int64)a->elements[1][1] - (int64)b->elements[1][1]);
  result.elements[1][2] = (int8)((int64)a->elements[1][2] - (int64)b->elements[1][2]);
  result.elements[1][3] = (int8)((int64)a->elements[1][3] - (int64)b->elements[1][3]);
  result.elements[2][0] = (int8)((int64)a->elements[2][0] - (int64)b->elements[2][0]);
  result.elements[2][1] = (int8)((int64)a->elements[2][1] - (int64)b->elements[2][1]);
  result.elements[2][2] = (int8)((int64)a->elements[2][2] - (int64)b->elements[2][2]);
  result.elements[2][3] = (int8)((int64)a->elements[2][3] - (int64)b->elements[2][3]);
  result.elements[3][0] = (int8)((int64)a->elements[3][0] - (int64)b->elements[3][0]);
  result.elements[3][1] = (int8)((int64)a->elements[3][1] - (int64)b->elements[3][1]);
  result.elements[3][2] = (int8)((int64)a->elements[3][2] - (int64)b->elements[3][2]);
  result.elements[3][3] = (int8)((int64)a->elements[3][3] - (int64)b->elements[3][3]);

  *out = result;
}

/*
Summary: multiply scalar BMatrix4i8 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4i8_multiply_scalar(const BMatrix4i8 *a, int8 scalar, BMatrix4i8 *out) {
  BMatrix4i8 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = (int8)((int64)a->elements[0][0] * (int64)scalar);
  result.elements[0][1] = (int8)((int64)a->elements[0][1] * (int64)scalar);
  result.elements[0][2] = (int8)((int64)a->elements[0][2] * (int64)scalar);
  result.elements[0][3] = (int8)((int64)a->elements[0][3] * (int64)scalar);
  result.elements[1][0] = (int8)((int64)a->elements[1][0] * (int64)scalar);
  result.elements[1][1] = (int8)((int64)a->elements[1][1] * (int64)scalar);
  result.elements[1][2] = (int8)((int64)a->elements[1][2] * (int64)scalar);
  result.elements[1][3] = (int8)((int64)a->elements[1][3] * (int64)scalar);
  result.elements[2][0] = (int8)((int64)a->elements[2][0] * (int64)scalar);
  result.elements[2][1] = (int8)((int64)a->elements[2][1] * (int64)scalar);
  result.elements[2][2] = (int8)((int64)a->elements[2][2] * (int64)scalar);
  result.elements[2][3] = (int8)((int64)a->elements[2][3] * (int64)scalar);
  result.elements[3][0] = (int8)((int64)a->elements[3][0] * (int64)scalar);
  result.elements[3][1] = (int8)((int64)a->elements[3][1] * (int64)scalar);
  result.elements[3][2] = (int8)((int64)a->elements[3][2] * (int64)scalar);
  result.elements[3][3] = (int8)((int64)a->elements[3][3] * (int64)scalar);

  *out = result;
}

/*
Summary: multiply BMatrix4i8 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4i8_multiply(const BMatrix4i8 *a, const BMatrix4i8 *b, BMatrix4i8 *out) {
  BMatrix4i8 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (int8)(((int64)a->elements[0][0] * (int64)b->elements[0][0]) + ((int64)a->elements[0][1] * (int64)b->elements[1][0]) +
                                 ((int64)a->elements[0][2] * (int64)b->elements[2][0]) + ((int64)a->elements[0][3] * (int64)b->elements[3][0]));
  result.elements[0][1] = (int8)(((int64)a->elements[0][0] * (int64)b->elements[0][1]) + ((int64)a->elements[0][1] * (int64)b->elements[1][1]) +
                                 ((int64)a->elements[0][2] * (int64)b->elements[2][1]) + ((int64)a->elements[0][3] * (int64)b->elements[3][1]));
  result.elements[0][2] = (int8)(((int64)a->elements[0][0] * (int64)b->elements[0][2]) + ((int64)a->elements[0][1] * (int64)b->elements[1][2]) +
                                 ((int64)a->elements[0][2] * (int64)b->elements[2][2]) + ((int64)a->elements[0][3] * (int64)b->elements[3][2]));
  result.elements[0][3] = (int8)(((int64)a->elements[0][0] * (int64)b->elements[0][3]) + ((int64)a->elements[0][1] * (int64)b->elements[1][3]) +
                                 ((int64)a->elements[0][2] * (int64)b->elements[2][3]) + ((int64)a->elements[0][3] * (int64)b->elements[3][3]));
  result.elements[1][0] = (int8)(((int64)a->elements[1][0] * (int64)b->elements[0][0]) + ((int64)a->elements[1][1] * (int64)b->elements[1][0]) +
                                 ((int64)a->elements[1][2] * (int64)b->elements[2][0]) + ((int64)a->elements[1][3] * (int64)b->elements[3][0]));
  result.elements[1][1] = (int8)(((int64)a->elements[1][0] * (int64)b->elements[0][1]) + ((int64)a->elements[1][1] * (int64)b->elements[1][1]) +
                                 ((int64)a->elements[1][2] * (int64)b->elements[2][1]) + ((int64)a->elements[1][3] * (int64)b->elements[3][1]));
  result.elements[1][2] = (int8)(((int64)a->elements[1][0] * (int64)b->elements[0][2]) + ((int64)a->elements[1][1] * (int64)b->elements[1][2]) +
                                 ((int64)a->elements[1][2] * (int64)b->elements[2][2]) + ((int64)a->elements[1][3] * (int64)b->elements[3][2]));
  result.elements[1][3] = (int8)(((int64)a->elements[1][0] * (int64)b->elements[0][3]) + ((int64)a->elements[1][1] * (int64)b->elements[1][3]) +
                                 ((int64)a->elements[1][2] * (int64)b->elements[2][3]) + ((int64)a->elements[1][3] * (int64)b->elements[3][3]));
  result.elements[2][0] = (int8)(((int64)a->elements[2][0] * (int64)b->elements[0][0]) + ((int64)a->elements[2][1] * (int64)b->elements[1][0]) +
                                 ((int64)a->elements[2][2] * (int64)b->elements[2][0]) + ((int64)a->elements[2][3] * (int64)b->elements[3][0]));
  result.elements[2][1] = (int8)(((int64)a->elements[2][0] * (int64)b->elements[0][1]) + ((int64)a->elements[2][1] * (int64)b->elements[1][1]) +
                                 ((int64)a->elements[2][2] * (int64)b->elements[2][1]) + ((int64)a->elements[2][3] * (int64)b->elements[3][1]));
  result.elements[2][2] = (int8)(((int64)a->elements[2][0] * (int64)b->elements[0][2]) + ((int64)a->elements[2][1] * (int64)b->elements[1][2]) +
                                 ((int64)a->elements[2][2] * (int64)b->elements[2][2]) + ((int64)a->elements[2][3] * (int64)b->elements[3][2]));
  result.elements[2][3] = (int8)(((int64)a->elements[2][0] * (int64)b->elements[0][3]) + ((int64)a->elements[2][1] * (int64)b->elements[1][3]) +
                                 ((int64)a->elements[2][2] * (int64)b->elements[2][3]) + ((int64)a->elements[2][3] * (int64)b->elements[3][3]));
  result.elements[3][0] = (int8)(((int64)a->elements[3][0] * (int64)b->elements[0][0]) + ((int64)a->elements[3][1] * (int64)b->elements[1][0]) +
                                 ((int64)a->elements[3][2] * (int64)b->elements[2][0]) + ((int64)a->elements[3][3] * (int64)b->elements[3][0]));
  result.elements[3][1] = (int8)(((int64)a->elements[3][0] * (int64)b->elements[0][1]) + ((int64)a->elements[3][1] * (int64)b->elements[1][1]) +
                                 ((int64)a->elements[3][2] * (int64)b->elements[2][1]) + ((int64)a->elements[3][3] * (int64)b->elements[3][1]));
  result.elements[3][2] = (int8)(((int64)a->elements[3][0] * (int64)b->elements[0][2]) + ((int64)a->elements[3][1] * (int64)b->elements[1][2]) +
                                 ((int64)a->elements[3][2] * (int64)b->elements[2][2]) + ((int64)a->elements[3][3] * (int64)b->elements[3][2]));
  result.elements[3][3] = (int8)(((int64)a->elements[3][0] * (int64)b->elements[0][3]) + ((int64)a->elements[3][1] * (int64)b->elements[1][3]) +
                                 ((int64)a->elements[3][2] * (int64)b->elements[2][3]) + ((int64)a->elements[3][3] * (int64)b->elements[3][3]));

  *out = result;
}

/*
Summary: transpose BMatrix4i8 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4i8_transpose(const BMatrix4i8 *a, BMatrix4i8 *out) {
  BMatrix4i8 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = (int8)(a->elements[0][0]);
  result.elements[0][1] = (int8)(a->elements[1][0]);
  result.elements[0][2] = (int8)(a->elements[2][0]);
  result.elements[0][3] = (int8)(a->elements[3][0]);
  result.elements[1][0] = (int8)(a->elements[0][1]);
  result.elements[1][1] = (int8)(a->elements[1][1]);
  result.elements[1][2] = (int8)(a->elements[2][1]);
  result.elements[1][3] = (int8)(a->elements[3][1]);
  result.elements[2][0] = (int8)(a->elements[0][2]);
  result.elements[2][1] = (int8)(a->elements[1][2]);
  result.elements[2][2] = (int8)(a->elements[2][2]);
  result.elements[2][3] = (int8)(a->elements[3][2]);
  result.elements[3][0] = (int8)(a->elements[0][3]);
  result.elements[3][1] = (int8)(a->elements[1][3]);
  result.elements[3][2] = (int8)(a->elements[2][3]);
  result.elements[3][3] = (int8)(a->elements[3][3]);

  *out = result;
}

/*
Summary: get the trace of BMatrix4i8.
Returns: sum of the diagonal.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED int8 blaze_matrix4i8_trace_get(const BMatrix4i8 *matrix) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  return (int8)((int64)matrix->elements[0][0] + (int64)matrix->elements[1][1] + (int64)matrix->elements[2][2] + (int64)matrix->elements[3][3]);
}

/*
Summary: get the algebraic determinant of BMatrix4i8.
Returns: determinant in the component arithmetic.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED int8 blaze_matrix4i8_determinant_get(const BMatrix4i8 *matrix) {
  int64 top_01;
  int64 top_02;
  int64 top_03;
  int64 top_12;
  int64 top_13;
  int64 top_23;
  int64 bottom_01;
  int64 bottom_02;
  int64 bottom_03;
  int64 bottom_12;
  int64 bottom_13;
  int64 bottom_23;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  top_01 = (((int64)matrix->elements[0][0] * (int64)matrix->elements[1][1]) - ((int64)matrix->elements[0][1] * (int64)matrix->elements[1][0]));
  top_02 = (((int64)matrix->elements[0][0] * (int64)matrix->elements[1][2]) - ((int64)matrix->elements[0][2] * (int64)matrix->elements[1][0]));
  top_03 = (((int64)matrix->elements[0][0] * (int64)matrix->elements[1][3]) - ((int64)matrix->elements[0][3] * (int64)matrix->elements[1][0]));
  top_12 = (((int64)matrix->elements[0][1] * (int64)matrix->elements[1][2]) - ((int64)matrix->elements[0][2] * (int64)matrix->elements[1][1]));
  top_13 = (((int64)matrix->elements[0][1] * (int64)matrix->elements[1][3]) - ((int64)matrix->elements[0][3] * (int64)matrix->elements[1][1]));
  top_23 = (((int64)matrix->elements[0][2] * (int64)matrix->elements[1][3]) - ((int64)matrix->elements[0][3] * (int64)matrix->elements[1][2]));

  bottom_01 = (((int64)matrix->elements[2][0] * (int64)matrix->elements[3][1]) - ((int64)matrix->elements[2][1] * (int64)matrix->elements[3][0]));
  bottom_02 = (((int64)matrix->elements[2][0] * (int64)matrix->elements[3][2]) - ((int64)matrix->elements[2][2] * (int64)matrix->elements[3][0]));
  bottom_03 = (((int64)matrix->elements[2][0] * (int64)matrix->elements[3][3]) - ((int64)matrix->elements[2][3] * (int64)matrix->elements[3][0]));
  bottom_12 = (((int64)matrix->elements[2][1] * (int64)matrix->elements[3][2]) - ((int64)matrix->elements[2][2] * (int64)matrix->elements[3][1]));
  bottom_13 = (((int64)matrix->elements[2][1] * (int64)matrix->elements[3][3]) - ((int64)matrix->elements[2][3] * (int64)matrix->elements[3][1]));
  bottom_23 = (((int64)matrix->elements[2][2] * (int64)matrix->elements[3][3]) - ((int64)matrix->elements[2][3] * (int64)matrix->elements[3][2]));

  return (int8)((top_01 * bottom_23) - (top_02 * bottom_13) + (top_03 * bottom_12) + (top_12 * bottom_03) - (top_13 * bottom_02) +
                (top_23 * bottom_01));
}

/*
Summary: apply BMatrix4i8 to a column vector.
Ownership: pointers are borrowed; out may alias vector.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4i8_vector_apply(const BMatrix4i8 *matrix, const BVector4i8 *vector, BVector4i8 *out) {
  BVector4i8 result;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && vector != NULL && out != NULL, "Matrix/vector pointers must not be NULL");

  result.x = (int8)(((int64)matrix->elements[0][0] * (int64)vector->x) + ((int64)matrix->elements[0][1] * (int64)vector->y) +
                    ((int64)matrix->elements[0][2] * (int64)vector->z) + ((int64)matrix->elements[0][3] * (int64)vector->w));
  result.y = (int8)(((int64)matrix->elements[1][0] * (int64)vector->x) + ((int64)matrix->elements[1][1] * (int64)vector->y) +
                    ((int64)matrix->elements[1][2] * (int64)vector->z) + ((int64)matrix->elements[1][3] * (int64)vector->w));
  result.z = (int8)(((int64)matrix->elements[2][0] * (int64)vector->x) + ((int64)matrix->elements[2][1] * (int64)vector->y) +
                    ((int64)matrix->elements[2][2] * (int64)vector->z) + ((int64)matrix->elements[2][3] * (int64)vector->w));
  result.w = (int8)(((int64)matrix->elements[3][0] * (int64)vector->x) + ((int64)matrix->elements[3][1] * (int64)vector->y) +
                    ((int64)matrix->elements[3][2] * (int64)vector->z) + ((int64)matrix->elements[3][3] * (int64)vector->w));

  *out = result;
}

/*
Summary: construct the zero BMatrix4i16.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4i16_zero_make(BMatrix4i16 *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 0;
  out->elements[0][1] = 0;
  out->elements[0][2] = 0;
  out->elements[0][3] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 0;
  out->elements[1][2] = 0;
  out->elements[1][3] = 0;
  out->elements[2][0] = 0;
  out->elements[2][1] = 0;
  out->elements[2][2] = 0;
  out->elements[2][3] = 0;
  out->elements[3][0] = 0;
  out->elements[3][1] = 0;
  out->elements[3][2] = 0;
  out->elements[3][3] = 0;
}

/*
Summary: construct the identity BMatrix4i16.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4i16_identity_make(BMatrix4i16 *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 1;
  out->elements[0][1] = 0;
  out->elements[0][2] = 0;
  out->elements[0][3] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 1;
  out->elements[1][2] = 0;
  out->elements[1][3] = 0;
  out->elements[2][0] = 0;
  out->elements[2][1] = 0;
  out->elements[2][2] = 1;
  out->elements[2][3] = 0;
  out->elements[3][0] = 0;
  out->elements[3][1] = 0;
  out->elements[3][2] = 0;
  out->elements[3][3] = 1;
}

/*
Summary: add BMatrix4i16 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4i16_add(const BMatrix4i16 *a, const BMatrix4i16 *b, BMatrix4i16 *out) {
  BMatrix4i16 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (int16)((int64)a->elements[0][0] + (int64)b->elements[0][0]);
  result.elements[0][1] = (int16)((int64)a->elements[0][1] + (int64)b->elements[0][1]);
  result.elements[0][2] = (int16)((int64)a->elements[0][2] + (int64)b->elements[0][2]);
  result.elements[0][3] = (int16)((int64)a->elements[0][3] + (int64)b->elements[0][3]);
  result.elements[1][0] = (int16)((int64)a->elements[1][0] + (int64)b->elements[1][0]);
  result.elements[1][1] = (int16)((int64)a->elements[1][1] + (int64)b->elements[1][1]);
  result.elements[1][2] = (int16)((int64)a->elements[1][2] + (int64)b->elements[1][2]);
  result.elements[1][3] = (int16)((int64)a->elements[1][3] + (int64)b->elements[1][3]);
  result.elements[2][0] = (int16)((int64)a->elements[2][0] + (int64)b->elements[2][0]);
  result.elements[2][1] = (int16)((int64)a->elements[2][1] + (int64)b->elements[2][1]);
  result.elements[2][2] = (int16)((int64)a->elements[2][2] + (int64)b->elements[2][2]);
  result.elements[2][3] = (int16)((int64)a->elements[2][3] + (int64)b->elements[2][3]);
  result.elements[3][0] = (int16)((int64)a->elements[3][0] + (int64)b->elements[3][0]);
  result.elements[3][1] = (int16)((int64)a->elements[3][1] + (int64)b->elements[3][1]);
  result.elements[3][2] = (int16)((int64)a->elements[3][2] + (int64)b->elements[3][2]);
  result.elements[3][3] = (int16)((int64)a->elements[3][3] + (int64)b->elements[3][3]);

  *out = result;
}

/*
Summary: subtract BMatrix4i16 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4i16_subtract(const BMatrix4i16 *a, const BMatrix4i16 *b, BMatrix4i16 *out) {
  BMatrix4i16 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (int16)((int64)a->elements[0][0] - (int64)b->elements[0][0]);
  result.elements[0][1] = (int16)((int64)a->elements[0][1] - (int64)b->elements[0][1]);
  result.elements[0][2] = (int16)((int64)a->elements[0][2] - (int64)b->elements[0][2]);
  result.elements[0][3] = (int16)((int64)a->elements[0][3] - (int64)b->elements[0][3]);
  result.elements[1][0] = (int16)((int64)a->elements[1][0] - (int64)b->elements[1][0]);
  result.elements[1][1] = (int16)((int64)a->elements[1][1] - (int64)b->elements[1][1]);
  result.elements[1][2] = (int16)((int64)a->elements[1][2] - (int64)b->elements[1][2]);
  result.elements[1][3] = (int16)((int64)a->elements[1][3] - (int64)b->elements[1][3]);
  result.elements[2][0] = (int16)((int64)a->elements[2][0] - (int64)b->elements[2][0]);
  result.elements[2][1] = (int16)((int64)a->elements[2][1] - (int64)b->elements[2][1]);
  result.elements[2][2] = (int16)((int64)a->elements[2][2] - (int64)b->elements[2][2]);
  result.elements[2][3] = (int16)((int64)a->elements[2][3] - (int64)b->elements[2][3]);
  result.elements[3][0] = (int16)((int64)a->elements[3][0] - (int64)b->elements[3][0]);
  result.elements[3][1] = (int16)((int64)a->elements[3][1] - (int64)b->elements[3][1]);
  result.elements[3][2] = (int16)((int64)a->elements[3][2] - (int64)b->elements[3][2]);
  result.elements[3][3] = (int16)((int64)a->elements[3][3] - (int64)b->elements[3][3]);

  *out = result;
}

/*
Summary: multiply scalar BMatrix4i16 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4i16_multiply_scalar(const BMatrix4i16 *a, int16 scalar, BMatrix4i16 *out) {
  BMatrix4i16 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = (int16)((int64)a->elements[0][0] * (int64)scalar);
  result.elements[0][1] = (int16)((int64)a->elements[0][1] * (int64)scalar);
  result.elements[0][2] = (int16)((int64)a->elements[0][2] * (int64)scalar);
  result.elements[0][3] = (int16)((int64)a->elements[0][3] * (int64)scalar);
  result.elements[1][0] = (int16)((int64)a->elements[1][0] * (int64)scalar);
  result.elements[1][1] = (int16)((int64)a->elements[1][1] * (int64)scalar);
  result.elements[1][2] = (int16)((int64)a->elements[1][2] * (int64)scalar);
  result.elements[1][3] = (int16)((int64)a->elements[1][3] * (int64)scalar);
  result.elements[2][0] = (int16)((int64)a->elements[2][0] * (int64)scalar);
  result.elements[2][1] = (int16)((int64)a->elements[2][1] * (int64)scalar);
  result.elements[2][2] = (int16)((int64)a->elements[2][2] * (int64)scalar);
  result.elements[2][3] = (int16)((int64)a->elements[2][3] * (int64)scalar);
  result.elements[3][0] = (int16)((int64)a->elements[3][0] * (int64)scalar);
  result.elements[3][1] = (int16)((int64)a->elements[3][1] * (int64)scalar);
  result.elements[3][2] = (int16)((int64)a->elements[3][2] * (int64)scalar);
  result.elements[3][3] = (int16)((int64)a->elements[3][3] * (int64)scalar);

  *out = result;
}

/*
Summary: multiply BMatrix4i16 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4i16_multiply(const BMatrix4i16 *a, const BMatrix4i16 *b, BMatrix4i16 *out) {
  BMatrix4i16 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (int16)(((int64)a->elements[0][0] * (int64)b->elements[0][0]) + ((int64)a->elements[0][1] * (int64)b->elements[1][0]) +
                                  ((int64)a->elements[0][2] * (int64)b->elements[2][0]) + ((int64)a->elements[0][3] * (int64)b->elements[3][0]));
  result.elements[0][1] = (int16)(((int64)a->elements[0][0] * (int64)b->elements[0][1]) + ((int64)a->elements[0][1] * (int64)b->elements[1][1]) +
                                  ((int64)a->elements[0][2] * (int64)b->elements[2][1]) + ((int64)a->elements[0][3] * (int64)b->elements[3][1]));
  result.elements[0][2] = (int16)(((int64)a->elements[0][0] * (int64)b->elements[0][2]) + ((int64)a->elements[0][1] * (int64)b->elements[1][2]) +
                                  ((int64)a->elements[0][2] * (int64)b->elements[2][2]) + ((int64)a->elements[0][3] * (int64)b->elements[3][2]));
  result.elements[0][3] = (int16)(((int64)a->elements[0][0] * (int64)b->elements[0][3]) + ((int64)a->elements[0][1] * (int64)b->elements[1][3]) +
                                  ((int64)a->elements[0][2] * (int64)b->elements[2][3]) + ((int64)a->elements[0][3] * (int64)b->elements[3][3]));
  result.elements[1][0] = (int16)(((int64)a->elements[1][0] * (int64)b->elements[0][0]) + ((int64)a->elements[1][1] * (int64)b->elements[1][0]) +
                                  ((int64)a->elements[1][2] * (int64)b->elements[2][0]) + ((int64)a->elements[1][3] * (int64)b->elements[3][0]));
  result.elements[1][1] = (int16)(((int64)a->elements[1][0] * (int64)b->elements[0][1]) + ((int64)a->elements[1][1] * (int64)b->elements[1][1]) +
                                  ((int64)a->elements[1][2] * (int64)b->elements[2][1]) + ((int64)a->elements[1][3] * (int64)b->elements[3][1]));
  result.elements[1][2] = (int16)(((int64)a->elements[1][0] * (int64)b->elements[0][2]) + ((int64)a->elements[1][1] * (int64)b->elements[1][2]) +
                                  ((int64)a->elements[1][2] * (int64)b->elements[2][2]) + ((int64)a->elements[1][3] * (int64)b->elements[3][2]));
  result.elements[1][3] = (int16)(((int64)a->elements[1][0] * (int64)b->elements[0][3]) + ((int64)a->elements[1][1] * (int64)b->elements[1][3]) +
                                  ((int64)a->elements[1][2] * (int64)b->elements[2][3]) + ((int64)a->elements[1][3] * (int64)b->elements[3][3]));
  result.elements[2][0] = (int16)(((int64)a->elements[2][0] * (int64)b->elements[0][0]) + ((int64)a->elements[2][1] * (int64)b->elements[1][0]) +
                                  ((int64)a->elements[2][2] * (int64)b->elements[2][0]) + ((int64)a->elements[2][3] * (int64)b->elements[3][0]));
  result.elements[2][1] = (int16)(((int64)a->elements[2][0] * (int64)b->elements[0][1]) + ((int64)a->elements[2][1] * (int64)b->elements[1][1]) +
                                  ((int64)a->elements[2][2] * (int64)b->elements[2][1]) + ((int64)a->elements[2][3] * (int64)b->elements[3][1]));
  result.elements[2][2] = (int16)(((int64)a->elements[2][0] * (int64)b->elements[0][2]) + ((int64)a->elements[2][1] * (int64)b->elements[1][2]) +
                                  ((int64)a->elements[2][2] * (int64)b->elements[2][2]) + ((int64)a->elements[2][3] * (int64)b->elements[3][2]));
  result.elements[2][3] = (int16)(((int64)a->elements[2][0] * (int64)b->elements[0][3]) + ((int64)a->elements[2][1] * (int64)b->elements[1][3]) +
                                  ((int64)a->elements[2][2] * (int64)b->elements[2][3]) + ((int64)a->elements[2][3] * (int64)b->elements[3][3]));
  result.elements[3][0] = (int16)(((int64)a->elements[3][0] * (int64)b->elements[0][0]) + ((int64)a->elements[3][1] * (int64)b->elements[1][0]) +
                                  ((int64)a->elements[3][2] * (int64)b->elements[2][0]) + ((int64)a->elements[3][3] * (int64)b->elements[3][0]));
  result.elements[3][1] = (int16)(((int64)a->elements[3][0] * (int64)b->elements[0][1]) + ((int64)a->elements[3][1] * (int64)b->elements[1][1]) +
                                  ((int64)a->elements[3][2] * (int64)b->elements[2][1]) + ((int64)a->elements[3][3] * (int64)b->elements[3][1]));
  result.elements[3][2] = (int16)(((int64)a->elements[3][0] * (int64)b->elements[0][2]) + ((int64)a->elements[3][1] * (int64)b->elements[1][2]) +
                                  ((int64)a->elements[3][2] * (int64)b->elements[2][2]) + ((int64)a->elements[3][3] * (int64)b->elements[3][2]));
  result.elements[3][3] = (int16)(((int64)a->elements[3][0] * (int64)b->elements[0][3]) + ((int64)a->elements[3][1] * (int64)b->elements[1][3]) +
                                  ((int64)a->elements[3][2] * (int64)b->elements[2][3]) + ((int64)a->elements[3][3] * (int64)b->elements[3][3]));

  *out = result;
}

/*
Summary: transpose BMatrix4i16 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4i16_transpose(const BMatrix4i16 *a, BMatrix4i16 *out) {
  BMatrix4i16 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = (int16)(a->elements[0][0]);
  result.elements[0][1] = (int16)(a->elements[1][0]);
  result.elements[0][2] = (int16)(a->elements[2][0]);
  result.elements[0][3] = (int16)(a->elements[3][0]);
  result.elements[1][0] = (int16)(a->elements[0][1]);
  result.elements[1][1] = (int16)(a->elements[1][1]);
  result.elements[1][2] = (int16)(a->elements[2][1]);
  result.elements[1][3] = (int16)(a->elements[3][1]);
  result.elements[2][0] = (int16)(a->elements[0][2]);
  result.elements[2][1] = (int16)(a->elements[1][2]);
  result.elements[2][2] = (int16)(a->elements[2][2]);
  result.elements[2][3] = (int16)(a->elements[3][2]);
  result.elements[3][0] = (int16)(a->elements[0][3]);
  result.elements[3][1] = (int16)(a->elements[1][3]);
  result.elements[3][2] = (int16)(a->elements[2][3]);
  result.elements[3][3] = (int16)(a->elements[3][3]);

  *out = result;
}

/*
Summary: get the trace of BMatrix4i16.
Returns: sum of the diagonal.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED int16 blaze_matrix4i16_trace_get(const BMatrix4i16 *matrix) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  return (int16)((int64)matrix->elements[0][0] + (int64)matrix->elements[1][1] + (int64)matrix->elements[2][2] + (int64)matrix->elements[3][3]);
}

/*
Summary: get the algebraic determinant of BMatrix4i16.
Returns: determinant in the component arithmetic.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED int16 blaze_matrix4i16_determinant_get(const BMatrix4i16 *matrix) {
  int64 top_01;
  int64 top_02;
  int64 top_03;
  int64 top_12;
  int64 top_13;
  int64 top_23;
  int64 bottom_01;
  int64 bottom_02;
  int64 bottom_03;
  int64 bottom_12;
  int64 bottom_13;
  int64 bottom_23;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  top_01 = (((int64)matrix->elements[0][0] * (int64)matrix->elements[1][1]) - ((int64)matrix->elements[0][1] * (int64)matrix->elements[1][0]));
  top_02 = (((int64)matrix->elements[0][0] * (int64)matrix->elements[1][2]) - ((int64)matrix->elements[0][2] * (int64)matrix->elements[1][0]));
  top_03 = (((int64)matrix->elements[0][0] * (int64)matrix->elements[1][3]) - ((int64)matrix->elements[0][3] * (int64)matrix->elements[1][0]));
  top_12 = (((int64)matrix->elements[0][1] * (int64)matrix->elements[1][2]) - ((int64)matrix->elements[0][2] * (int64)matrix->elements[1][1]));
  top_13 = (((int64)matrix->elements[0][1] * (int64)matrix->elements[1][3]) - ((int64)matrix->elements[0][3] * (int64)matrix->elements[1][1]));
  top_23 = (((int64)matrix->elements[0][2] * (int64)matrix->elements[1][3]) - ((int64)matrix->elements[0][3] * (int64)matrix->elements[1][2]));

  bottom_01 = (((int64)matrix->elements[2][0] * (int64)matrix->elements[3][1]) - ((int64)matrix->elements[2][1] * (int64)matrix->elements[3][0]));
  bottom_02 = (((int64)matrix->elements[2][0] * (int64)matrix->elements[3][2]) - ((int64)matrix->elements[2][2] * (int64)matrix->elements[3][0]));
  bottom_03 = (((int64)matrix->elements[2][0] * (int64)matrix->elements[3][3]) - ((int64)matrix->elements[2][3] * (int64)matrix->elements[3][0]));
  bottom_12 = (((int64)matrix->elements[2][1] * (int64)matrix->elements[3][2]) - ((int64)matrix->elements[2][2] * (int64)matrix->elements[3][1]));
  bottom_13 = (((int64)matrix->elements[2][1] * (int64)matrix->elements[3][3]) - ((int64)matrix->elements[2][3] * (int64)matrix->elements[3][1]));
  bottom_23 = (((int64)matrix->elements[2][2] * (int64)matrix->elements[3][3]) - ((int64)matrix->elements[2][3] * (int64)matrix->elements[3][2]));

  return (int16)((top_01 * bottom_23) - (top_02 * bottom_13) + (top_03 * bottom_12) + (top_12 * bottom_03) - (top_13 * bottom_02) +
                 (top_23 * bottom_01));
}

/*
Summary: apply BMatrix4i16 to a column vector.
Ownership: pointers are borrowed; out may alias vector.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4i16_vector_apply(const BMatrix4i16 *matrix, const BVector4i16 *vector, BVector4i16 *out) {
  BVector4i16 result;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && vector != NULL && out != NULL, "Matrix/vector pointers must not be NULL");

  result.x = (int16)(((int64)matrix->elements[0][0] * (int64)vector->x) + ((int64)matrix->elements[0][1] * (int64)vector->y) +
                     ((int64)matrix->elements[0][2] * (int64)vector->z) + ((int64)matrix->elements[0][3] * (int64)vector->w));
  result.y = (int16)(((int64)matrix->elements[1][0] * (int64)vector->x) + ((int64)matrix->elements[1][1] * (int64)vector->y) +
                     ((int64)matrix->elements[1][2] * (int64)vector->z) + ((int64)matrix->elements[1][3] * (int64)vector->w));
  result.z = (int16)(((int64)matrix->elements[2][0] * (int64)vector->x) + ((int64)matrix->elements[2][1] * (int64)vector->y) +
                     ((int64)matrix->elements[2][2] * (int64)vector->z) + ((int64)matrix->elements[2][3] * (int64)vector->w));
  result.w = (int16)(((int64)matrix->elements[3][0] * (int64)vector->x) + ((int64)matrix->elements[3][1] * (int64)vector->y) +
                     ((int64)matrix->elements[3][2] * (int64)vector->z) + ((int64)matrix->elements[3][3] * (int64)vector->w));

  *out = result;
}

/*
Summary: construct the zero BMatrix4i32.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4i32_zero_make(BMatrix4i32 *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 0;
  out->elements[0][1] = 0;
  out->elements[0][2] = 0;
  out->elements[0][3] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 0;
  out->elements[1][2] = 0;
  out->elements[1][3] = 0;
  out->elements[2][0] = 0;
  out->elements[2][1] = 0;
  out->elements[2][2] = 0;
  out->elements[2][3] = 0;
  out->elements[3][0] = 0;
  out->elements[3][1] = 0;
  out->elements[3][2] = 0;
  out->elements[3][3] = 0;
}

/*
Summary: construct the identity BMatrix4i32.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4i32_identity_make(BMatrix4i32 *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 1;
  out->elements[0][1] = 0;
  out->elements[0][2] = 0;
  out->elements[0][3] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 1;
  out->elements[1][2] = 0;
  out->elements[1][3] = 0;
  out->elements[2][0] = 0;
  out->elements[2][1] = 0;
  out->elements[2][2] = 1;
  out->elements[2][3] = 0;
  out->elements[3][0] = 0;
  out->elements[3][1] = 0;
  out->elements[3][2] = 0;
  out->elements[3][3] = 1;
}

/*
Summary: add BMatrix4i32 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4i32_add(const BMatrix4i32 *a, const BMatrix4i32 *b, BMatrix4i32 *out) {
  BMatrix4i32 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (int32)((int64)a->elements[0][0] + (int64)b->elements[0][0]);
  result.elements[0][1] = (int32)((int64)a->elements[0][1] + (int64)b->elements[0][1]);
  result.elements[0][2] = (int32)((int64)a->elements[0][2] + (int64)b->elements[0][2]);
  result.elements[0][3] = (int32)((int64)a->elements[0][3] + (int64)b->elements[0][3]);
  result.elements[1][0] = (int32)((int64)a->elements[1][0] + (int64)b->elements[1][0]);
  result.elements[1][1] = (int32)((int64)a->elements[1][1] + (int64)b->elements[1][1]);
  result.elements[1][2] = (int32)((int64)a->elements[1][2] + (int64)b->elements[1][2]);
  result.elements[1][3] = (int32)((int64)a->elements[1][3] + (int64)b->elements[1][3]);
  result.elements[2][0] = (int32)((int64)a->elements[2][0] + (int64)b->elements[2][0]);
  result.elements[2][1] = (int32)((int64)a->elements[2][1] + (int64)b->elements[2][1]);
  result.elements[2][2] = (int32)((int64)a->elements[2][2] + (int64)b->elements[2][2]);
  result.elements[2][3] = (int32)((int64)a->elements[2][3] + (int64)b->elements[2][3]);
  result.elements[3][0] = (int32)((int64)a->elements[3][0] + (int64)b->elements[3][0]);
  result.elements[3][1] = (int32)((int64)a->elements[3][1] + (int64)b->elements[3][1]);
  result.elements[3][2] = (int32)((int64)a->elements[3][2] + (int64)b->elements[3][2]);
  result.elements[3][3] = (int32)((int64)a->elements[3][3] + (int64)b->elements[3][3]);

  *out = result;
}

/*
Summary: subtract BMatrix4i32 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4i32_subtract(const BMatrix4i32 *a, const BMatrix4i32 *b, BMatrix4i32 *out) {
  BMatrix4i32 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (int32)((int64)a->elements[0][0] - (int64)b->elements[0][0]);
  result.elements[0][1] = (int32)((int64)a->elements[0][1] - (int64)b->elements[0][1]);
  result.elements[0][2] = (int32)((int64)a->elements[0][2] - (int64)b->elements[0][2]);
  result.elements[0][3] = (int32)((int64)a->elements[0][3] - (int64)b->elements[0][3]);
  result.elements[1][0] = (int32)((int64)a->elements[1][0] - (int64)b->elements[1][0]);
  result.elements[1][1] = (int32)((int64)a->elements[1][1] - (int64)b->elements[1][1]);
  result.elements[1][2] = (int32)((int64)a->elements[1][2] - (int64)b->elements[1][2]);
  result.elements[1][3] = (int32)((int64)a->elements[1][3] - (int64)b->elements[1][3]);
  result.elements[2][0] = (int32)((int64)a->elements[2][0] - (int64)b->elements[2][0]);
  result.elements[2][1] = (int32)((int64)a->elements[2][1] - (int64)b->elements[2][1]);
  result.elements[2][2] = (int32)((int64)a->elements[2][2] - (int64)b->elements[2][2]);
  result.elements[2][3] = (int32)((int64)a->elements[2][3] - (int64)b->elements[2][3]);
  result.elements[3][0] = (int32)((int64)a->elements[3][0] - (int64)b->elements[3][0]);
  result.elements[3][1] = (int32)((int64)a->elements[3][1] - (int64)b->elements[3][1]);
  result.elements[3][2] = (int32)((int64)a->elements[3][2] - (int64)b->elements[3][2]);
  result.elements[3][3] = (int32)((int64)a->elements[3][3] - (int64)b->elements[3][3]);

  *out = result;
}

/*
Summary: multiply scalar BMatrix4i32 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4i32_multiply_scalar(const BMatrix4i32 *a, int32 scalar, BMatrix4i32 *out) {
  BMatrix4i32 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = (int32)((int64)a->elements[0][0] * (int64)scalar);
  result.elements[0][1] = (int32)((int64)a->elements[0][1] * (int64)scalar);
  result.elements[0][2] = (int32)((int64)a->elements[0][2] * (int64)scalar);
  result.elements[0][3] = (int32)((int64)a->elements[0][3] * (int64)scalar);
  result.elements[1][0] = (int32)((int64)a->elements[1][0] * (int64)scalar);
  result.elements[1][1] = (int32)((int64)a->elements[1][1] * (int64)scalar);
  result.elements[1][2] = (int32)((int64)a->elements[1][2] * (int64)scalar);
  result.elements[1][3] = (int32)((int64)a->elements[1][3] * (int64)scalar);
  result.elements[2][0] = (int32)((int64)a->elements[2][0] * (int64)scalar);
  result.elements[2][1] = (int32)((int64)a->elements[2][1] * (int64)scalar);
  result.elements[2][2] = (int32)((int64)a->elements[2][2] * (int64)scalar);
  result.elements[2][3] = (int32)((int64)a->elements[2][3] * (int64)scalar);
  result.elements[3][0] = (int32)((int64)a->elements[3][0] * (int64)scalar);
  result.elements[3][1] = (int32)((int64)a->elements[3][1] * (int64)scalar);
  result.elements[3][2] = (int32)((int64)a->elements[3][2] * (int64)scalar);
  result.elements[3][3] = (int32)((int64)a->elements[3][3] * (int64)scalar);

  *out = result;
}

/*
Summary: multiply BMatrix4i32 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4i32_multiply(const BMatrix4i32 *a, const BMatrix4i32 *b, BMatrix4i32 *out) {
  BMatrix4i32 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (int32)(((int64)a->elements[0][0] * (int64)b->elements[0][0]) + ((int64)a->elements[0][1] * (int64)b->elements[1][0]) +
                                  ((int64)a->elements[0][2] * (int64)b->elements[2][0]) + ((int64)a->elements[0][3] * (int64)b->elements[3][0]));
  result.elements[0][1] = (int32)(((int64)a->elements[0][0] * (int64)b->elements[0][1]) + ((int64)a->elements[0][1] * (int64)b->elements[1][1]) +
                                  ((int64)a->elements[0][2] * (int64)b->elements[2][1]) + ((int64)a->elements[0][3] * (int64)b->elements[3][1]));
  result.elements[0][2] = (int32)(((int64)a->elements[0][0] * (int64)b->elements[0][2]) + ((int64)a->elements[0][1] * (int64)b->elements[1][2]) +
                                  ((int64)a->elements[0][2] * (int64)b->elements[2][2]) + ((int64)a->elements[0][3] * (int64)b->elements[3][2]));
  result.elements[0][3] = (int32)(((int64)a->elements[0][0] * (int64)b->elements[0][3]) + ((int64)a->elements[0][1] * (int64)b->elements[1][3]) +
                                  ((int64)a->elements[0][2] * (int64)b->elements[2][3]) + ((int64)a->elements[0][3] * (int64)b->elements[3][3]));
  result.elements[1][0] = (int32)(((int64)a->elements[1][0] * (int64)b->elements[0][0]) + ((int64)a->elements[1][1] * (int64)b->elements[1][0]) +
                                  ((int64)a->elements[1][2] * (int64)b->elements[2][0]) + ((int64)a->elements[1][3] * (int64)b->elements[3][0]));
  result.elements[1][1] = (int32)(((int64)a->elements[1][0] * (int64)b->elements[0][1]) + ((int64)a->elements[1][1] * (int64)b->elements[1][1]) +
                                  ((int64)a->elements[1][2] * (int64)b->elements[2][1]) + ((int64)a->elements[1][3] * (int64)b->elements[3][1]));
  result.elements[1][2] = (int32)(((int64)a->elements[1][0] * (int64)b->elements[0][2]) + ((int64)a->elements[1][1] * (int64)b->elements[1][2]) +
                                  ((int64)a->elements[1][2] * (int64)b->elements[2][2]) + ((int64)a->elements[1][3] * (int64)b->elements[3][2]));
  result.elements[1][3] = (int32)(((int64)a->elements[1][0] * (int64)b->elements[0][3]) + ((int64)a->elements[1][1] * (int64)b->elements[1][3]) +
                                  ((int64)a->elements[1][2] * (int64)b->elements[2][3]) + ((int64)a->elements[1][3] * (int64)b->elements[3][3]));
  result.elements[2][0] = (int32)(((int64)a->elements[2][0] * (int64)b->elements[0][0]) + ((int64)a->elements[2][1] * (int64)b->elements[1][0]) +
                                  ((int64)a->elements[2][2] * (int64)b->elements[2][0]) + ((int64)a->elements[2][3] * (int64)b->elements[3][0]));
  result.elements[2][1] = (int32)(((int64)a->elements[2][0] * (int64)b->elements[0][1]) + ((int64)a->elements[2][1] * (int64)b->elements[1][1]) +
                                  ((int64)a->elements[2][2] * (int64)b->elements[2][1]) + ((int64)a->elements[2][3] * (int64)b->elements[3][1]));
  result.elements[2][2] = (int32)(((int64)a->elements[2][0] * (int64)b->elements[0][2]) + ((int64)a->elements[2][1] * (int64)b->elements[1][2]) +
                                  ((int64)a->elements[2][2] * (int64)b->elements[2][2]) + ((int64)a->elements[2][3] * (int64)b->elements[3][2]));
  result.elements[2][3] = (int32)(((int64)a->elements[2][0] * (int64)b->elements[0][3]) + ((int64)a->elements[2][1] * (int64)b->elements[1][3]) +
                                  ((int64)a->elements[2][2] * (int64)b->elements[2][3]) + ((int64)a->elements[2][3] * (int64)b->elements[3][3]));
  result.elements[3][0] = (int32)(((int64)a->elements[3][0] * (int64)b->elements[0][0]) + ((int64)a->elements[3][1] * (int64)b->elements[1][0]) +
                                  ((int64)a->elements[3][2] * (int64)b->elements[2][0]) + ((int64)a->elements[3][3] * (int64)b->elements[3][0]));
  result.elements[3][1] = (int32)(((int64)a->elements[3][0] * (int64)b->elements[0][1]) + ((int64)a->elements[3][1] * (int64)b->elements[1][1]) +
                                  ((int64)a->elements[3][2] * (int64)b->elements[2][1]) + ((int64)a->elements[3][3] * (int64)b->elements[3][1]));
  result.elements[3][2] = (int32)(((int64)a->elements[3][0] * (int64)b->elements[0][2]) + ((int64)a->elements[3][1] * (int64)b->elements[1][2]) +
                                  ((int64)a->elements[3][2] * (int64)b->elements[2][2]) + ((int64)a->elements[3][3] * (int64)b->elements[3][2]));
  result.elements[3][3] = (int32)(((int64)a->elements[3][0] * (int64)b->elements[0][3]) + ((int64)a->elements[3][1] * (int64)b->elements[1][3]) +
                                  ((int64)a->elements[3][2] * (int64)b->elements[2][3]) + ((int64)a->elements[3][3] * (int64)b->elements[3][3]));

  *out = result;
}

/*
Summary: transpose BMatrix4i32 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4i32_transpose(const BMatrix4i32 *a, BMatrix4i32 *out) {
  BMatrix4i32 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = (int32)(a->elements[0][0]);
  result.elements[0][1] = (int32)(a->elements[1][0]);
  result.elements[0][2] = (int32)(a->elements[2][0]);
  result.elements[0][3] = (int32)(a->elements[3][0]);
  result.elements[1][0] = (int32)(a->elements[0][1]);
  result.elements[1][1] = (int32)(a->elements[1][1]);
  result.elements[1][2] = (int32)(a->elements[2][1]);
  result.elements[1][3] = (int32)(a->elements[3][1]);
  result.elements[2][0] = (int32)(a->elements[0][2]);
  result.elements[2][1] = (int32)(a->elements[1][2]);
  result.elements[2][2] = (int32)(a->elements[2][2]);
  result.elements[2][3] = (int32)(a->elements[3][2]);
  result.elements[3][0] = (int32)(a->elements[0][3]);
  result.elements[3][1] = (int32)(a->elements[1][3]);
  result.elements[3][2] = (int32)(a->elements[2][3]);
  result.elements[3][3] = (int32)(a->elements[3][3]);

  *out = result;
}

/*
Summary: get the trace of BMatrix4i32.
Returns: sum of the diagonal.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED int32 blaze_matrix4i32_trace_get(const BMatrix4i32 *matrix) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  return (int32)((int64)matrix->elements[0][0] + (int64)matrix->elements[1][1] + (int64)matrix->elements[2][2] + (int64)matrix->elements[3][3]);
}

/*
Summary: get the algebraic determinant of BMatrix4i32.
Returns: determinant in the component arithmetic.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED int32 blaze_matrix4i32_determinant_get(const BMatrix4i32 *matrix) {
  int64 top_01;
  int64 top_02;
  int64 top_03;
  int64 top_12;
  int64 top_13;
  int64 top_23;
  int64 bottom_01;
  int64 bottom_02;
  int64 bottom_03;
  int64 bottom_12;
  int64 bottom_13;
  int64 bottom_23;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  top_01 = (((int64)matrix->elements[0][0] * (int64)matrix->elements[1][1]) - ((int64)matrix->elements[0][1] * (int64)matrix->elements[1][0]));
  top_02 = (((int64)matrix->elements[0][0] * (int64)matrix->elements[1][2]) - ((int64)matrix->elements[0][2] * (int64)matrix->elements[1][0]));
  top_03 = (((int64)matrix->elements[0][0] * (int64)matrix->elements[1][3]) - ((int64)matrix->elements[0][3] * (int64)matrix->elements[1][0]));
  top_12 = (((int64)matrix->elements[0][1] * (int64)matrix->elements[1][2]) - ((int64)matrix->elements[0][2] * (int64)matrix->elements[1][1]));
  top_13 = (((int64)matrix->elements[0][1] * (int64)matrix->elements[1][3]) - ((int64)matrix->elements[0][3] * (int64)matrix->elements[1][1]));
  top_23 = (((int64)matrix->elements[0][2] * (int64)matrix->elements[1][3]) - ((int64)matrix->elements[0][3] * (int64)matrix->elements[1][2]));

  bottom_01 = (((int64)matrix->elements[2][0] * (int64)matrix->elements[3][1]) - ((int64)matrix->elements[2][1] * (int64)matrix->elements[3][0]));
  bottom_02 = (((int64)matrix->elements[2][0] * (int64)matrix->elements[3][2]) - ((int64)matrix->elements[2][2] * (int64)matrix->elements[3][0]));
  bottom_03 = (((int64)matrix->elements[2][0] * (int64)matrix->elements[3][3]) - ((int64)matrix->elements[2][3] * (int64)matrix->elements[3][0]));
  bottom_12 = (((int64)matrix->elements[2][1] * (int64)matrix->elements[3][2]) - ((int64)matrix->elements[2][2] * (int64)matrix->elements[3][1]));
  bottom_13 = (((int64)matrix->elements[2][1] * (int64)matrix->elements[3][3]) - ((int64)matrix->elements[2][3] * (int64)matrix->elements[3][1]));
  bottom_23 = (((int64)matrix->elements[2][2] * (int64)matrix->elements[3][3]) - ((int64)matrix->elements[2][3] * (int64)matrix->elements[3][2]));

  return (int32)((top_01 * bottom_23) - (top_02 * bottom_13) + (top_03 * bottom_12) + (top_12 * bottom_03) - (top_13 * bottom_02) +
                 (top_23 * bottom_01));
}

/*
Summary: apply BMatrix4i32 to a column vector.
Ownership: pointers are borrowed; out may alias vector.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4i32_vector_apply(const BMatrix4i32 *matrix, const BVector4i32 *vector, BVector4i32 *out) {
  BVector4i32 result;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && vector != NULL && out != NULL, "Matrix/vector pointers must not be NULL");

  result.x = (int32)(((int64)matrix->elements[0][0] * (int64)vector->x) + ((int64)matrix->elements[0][1] * (int64)vector->y) +
                     ((int64)matrix->elements[0][2] * (int64)vector->z) + ((int64)matrix->elements[0][3] * (int64)vector->w));
  result.y = (int32)(((int64)matrix->elements[1][0] * (int64)vector->x) + ((int64)matrix->elements[1][1] * (int64)vector->y) +
                     ((int64)matrix->elements[1][2] * (int64)vector->z) + ((int64)matrix->elements[1][3] * (int64)vector->w));
  result.z = (int32)(((int64)matrix->elements[2][0] * (int64)vector->x) + ((int64)matrix->elements[2][1] * (int64)vector->y) +
                     ((int64)matrix->elements[2][2] * (int64)vector->z) + ((int64)matrix->elements[2][3] * (int64)vector->w));
  result.w = (int32)(((int64)matrix->elements[3][0] * (int64)vector->x) + ((int64)matrix->elements[3][1] * (int64)vector->y) +
                     ((int64)matrix->elements[3][2] * (int64)vector->z) + ((int64)matrix->elements[3][3] * (int64)vector->w));

  *out = result;
}

/*
Summary: construct the zero BMatrix4i64.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4i64_zero_make(BMatrix4i64 *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 0;
  out->elements[0][1] = 0;
  out->elements[0][2] = 0;
  out->elements[0][3] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 0;
  out->elements[1][2] = 0;
  out->elements[1][3] = 0;
  out->elements[2][0] = 0;
  out->elements[2][1] = 0;
  out->elements[2][2] = 0;
  out->elements[2][3] = 0;
  out->elements[3][0] = 0;
  out->elements[3][1] = 0;
  out->elements[3][2] = 0;
  out->elements[3][3] = 0;
}

/*
Summary: construct the identity BMatrix4i64.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4i64_identity_make(BMatrix4i64 *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 1;
  out->elements[0][1] = 0;
  out->elements[0][2] = 0;
  out->elements[0][3] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 1;
  out->elements[1][2] = 0;
  out->elements[1][3] = 0;
  out->elements[2][0] = 0;
  out->elements[2][1] = 0;
  out->elements[2][2] = 1;
  out->elements[2][3] = 0;
  out->elements[3][0] = 0;
  out->elements[3][1] = 0;
  out->elements[3][2] = 0;
  out->elements[3][3] = 1;
}

/*
Summary: add BMatrix4i64 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4i64_add(const BMatrix4i64 *a, const BMatrix4i64 *b, BMatrix4i64 *out) {
  BMatrix4i64 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = ((int64)a->elements[0][0] + (int64)b->elements[0][0]);
  result.elements[0][1] = ((int64)a->elements[0][1] + (int64)b->elements[0][1]);
  result.elements[0][2] = ((int64)a->elements[0][2] + (int64)b->elements[0][2]);
  result.elements[0][3] = ((int64)a->elements[0][3] + (int64)b->elements[0][3]);
  result.elements[1][0] = ((int64)a->elements[1][0] + (int64)b->elements[1][0]);
  result.elements[1][1] = ((int64)a->elements[1][1] + (int64)b->elements[1][1]);
  result.elements[1][2] = ((int64)a->elements[1][2] + (int64)b->elements[1][2]);
  result.elements[1][3] = ((int64)a->elements[1][3] + (int64)b->elements[1][3]);
  result.elements[2][0] = ((int64)a->elements[2][0] + (int64)b->elements[2][0]);
  result.elements[2][1] = ((int64)a->elements[2][1] + (int64)b->elements[2][1]);
  result.elements[2][2] = ((int64)a->elements[2][2] + (int64)b->elements[2][2]);
  result.elements[2][3] = ((int64)a->elements[2][3] + (int64)b->elements[2][3]);
  result.elements[3][0] = ((int64)a->elements[3][0] + (int64)b->elements[3][0]);
  result.elements[3][1] = ((int64)a->elements[3][1] + (int64)b->elements[3][1]);
  result.elements[3][2] = ((int64)a->elements[3][2] + (int64)b->elements[3][2]);
  result.elements[3][3] = ((int64)a->elements[3][3] + (int64)b->elements[3][3]);

  *out = result;
}

/*
Summary: subtract BMatrix4i64 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4i64_subtract(const BMatrix4i64 *a, const BMatrix4i64 *b, BMatrix4i64 *out) {
  BMatrix4i64 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = ((int64)a->elements[0][0] - (int64)b->elements[0][0]);
  result.elements[0][1] = ((int64)a->elements[0][1] - (int64)b->elements[0][1]);
  result.elements[0][2] = ((int64)a->elements[0][2] - (int64)b->elements[0][2]);
  result.elements[0][3] = ((int64)a->elements[0][3] - (int64)b->elements[0][3]);
  result.elements[1][0] = ((int64)a->elements[1][0] - (int64)b->elements[1][0]);
  result.elements[1][1] = ((int64)a->elements[1][1] - (int64)b->elements[1][1]);
  result.elements[1][2] = ((int64)a->elements[1][2] - (int64)b->elements[1][2]);
  result.elements[1][3] = ((int64)a->elements[1][3] - (int64)b->elements[1][3]);
  result.elements[2][0] = ((int64)a->elements[2][0] - (int64)b->elements[2][0]);
  result.elements[2][1] = ((int64)a->elements[2][1] - (int64)b->elements[2][1]);
  result.elements[2][2] = ((int64)a->elements[2][2] - (int64)b->elements[2][2]);
  result.elements[2][3] = ((int64)a->elements[2][3] - (int64)b->elements[2][3]);
  result.elements[3][0] = ((int64)a->elements[3][0] - (int64)b->elements[3][0]);
  result.elements[3][1] = ((int64)a->elements[3][1] - (int64)b->elements[3][1]);
  result.elements[3][2] = ((int64)a->elements[3][2] - (int64)b->elements[3][2]);
  result.elements[3][3] = ((int64)a->elements[3][3] - (int64)b->elements[3][3]);

  *out = result;
}

/*
Summary: multiply scalar BMatrix4i64 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4i64_multiply_scalar(const BMatrix4i64 *a, int64 scalar, BMatrix4i64 *out) {
  BMatrix4i64 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = ((int64)a->elements[0][0] * scalar);
  result.elements[0][1] = ((int64)a->elements[0][1] * scalar);
  result.elements[0][2] = ((int64)a->elements[0][2] * scalar);
  result.elements[0][3] = ((int64)a->elements[0][3] * scalar);
  result.elements[1][0] = ((int64)a->elements[1][0] * scalar);
  result.elements[1][1] = ((int64)a->elements[1][1] * scalar);
  result.elements[1][2] = ((int64)a->elements[1][2] * scalar);
  result.elements[1][3] = ((int64)a->elements[1][3] * scalar);
  result.elements[2][0] = ((int64)a->elements[2][0] * scalar);
  result.elements[2][1] = ((int64)a->elements[2][1] * scalar);
  result.elements[2][2] = ((int64)a->elements[2][2] * scalar);
  result.elements[2][3] = ((int64)a->elements[2][3] * scalar);
  result.elements[3][0] = ((int64)a->elements[3][0] * scalar);
  result.elements[3][1] = ((int64)a->elements[3][1] * scalar);
  result.elements[3][2] = ((int64)a->elements[3][2] * scalar);
  result.elements[3][3] = ((int64)a->elements[3][3] * scalar);

  *out = result;
}

/*
Summary: multiply BMatrix4i64 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4i64_multiply(const BMatrix4i64 *a, const BMatrix4i64 *b, BMatrix4i64 *out) {
  BMatrix4i64 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (((int64)a->elements[0][0] * (int64)b->elements[0][0]) + ((int64)a->elements[0][1] * (int64)b->elements[1][0]) +
                           ((int64)a->elements[0][2] * (int64)b->elements[2][0]) + ((int64)a->elements[0][3] * (int64)b->elements[3][0]));
  result.elements[0][1] = (((int64)a->elements[0][0] * (int64)b->elements[0][1]) + ((int64)a->elements[0][1] * (int64)b->elements[1][1]) +
                           ((int64)a->elements[0][2] * (int64)b->elements[2][1]) + ((int64)a->elements[0][3] * (int64)b->elements[3][1]));
  result.elements[0][2] = (((int64)a->elements[0][0] * (int64)b->elements[0][2]) + ((int64)a->elements[0][1] * (int64)b->elements[1][2]) +
                           ((int64)a->elements[0][2] * (int64)b->elements[2][2]) + ((int64)a->elements[0][3] * (int64)b->elements[3][2]));
  result.elements[0][3] = (((int64)a->elements[0][0] * (int64)b->elements[0][3]) + ((int64)a->elements[0][1] * (int64)b->elements[1][3]) +
                           ((int64)a->elements[0][2] * (int64)b->elements[2][3]) + ((int64)a->elements[0][3] * (int64)b->elements[3][3]));
  result.elements[1][0] = (((int64)a->elements[1][0] * (int64)b->elements[0][0]) + ((int64)a->elements[1][1] * (int64)b->elements[1][0]) +
                           ((int64)a->elements[1][2] * (int64)b->elements[2][0]) + ((int64)a->elements[1][3] * (int64)b->elements[3][0]));
  result.elements[1][1] = (((int64)a->elements[1][0] * (int64)b->elements[0][1]) + ((int64)a->elements[1][1] * (int64)b->elements[1][1]) +
                           ((int64)a->elements[1][2] * (int64)b->elements[2][1]) + ((int64)a->elements[1][3] * (int64)b->elements[3][1]));
  result.elements[1][2] = (((int64)a->elements[1][0] * (int64)b->elements[0][2]) + ((int64)a->elements[1][1] * (int64)b->elements[1][2]) +
                           ((int64)a->elements[1][2] * (int64)b->elements[2][2]) + ((int64)a->elements[1][3] * (int64)b->elements[3][2]));
  result.elements[1][3] = (((int64)a->elements[1][0] * (int64)b->elements[0][3]) + ((int64)a->elements[1][1] * (int64)b->elements[1][3]) +
                           ((int64)a->elements[1][2] * (int64)b->elements[2][3]) + ((int64)a->elements[1][3] * (int64)b->elements[3][3]));
  result.elements[2][0] = (((int64)a->elements[2][0] * (int64)b->elements[0][0]) + ((int64)a->elements[2][1] * (int64)b->elements[1][0]) +
                           ((int64)a->elements[2][2] * (int64)b->elements[2][0]) + ((int64)a->elements[2][3] * (int64)b->elements[3][0]));
  result.elements[2][1] = (((int64)a->elements[2][0] * (int64)b->elements[0][1]) + ((int64)a->elements[2][1] * (int64)b->elements[1][1]) +
                           ((int64)a->elements[2][2] * (int64)b->elements[2][1]) + ((int64)a->elements[2][3] * (int64)b->elements[3][1]));
  result.elements[2][2] = (((int64)a->elements[2][0] * (int64)b->elements[0][2]) + ((int64)a->elements[2][1] * (int64)b->elements[1][2]) +
                           ((int64)a->elements[2][2] * (int64)b->elements[2][2]) + ((int64)a->elements[2][3] * (int64)b->elements[3][2]));
  result.elements[2][3] = (((int64)a->elements[2][0] * (int64)b->elements[0][3]) + ((int64)a->elements[2][1] * (int64)b->elements[1][3]) +
                           ((int64)a->elements[2][2] * (int64)b->elements[2][3]) + ((int64)a->elements[2][3] * (int64)b->elements[3][3]));
  result.elements[3][0] = (((int64)a->elements[3][0] * (int64)b->elements[0][0]) + ((int64)a->elements[3][1] * (int64)b->elements[1][0]) +
                           ((int64)a->elements[3][2] * (int64)b->elements[2][0]) + ((int64)a->elements[3][3] * (int64)b->elements[3][0]));
  result.elements[3][1] = (((int64)a->elements[3][0] * (int64)b->elements[0][1]) + ((int64)a->elements[3][1] * (int64)b->elements[1][1]) +
                           ((int64)a->elements[3][2] * (int64)b->elements[2][1]) + ((int64)a->elements[3][3] * (int64)b->elements[3][1]));
  result.elements[3][2] = (((int64)a->elements[3][0] * (int64)b->elements[0][2]) + ((int64)a->elements[3][1] * (int64)b->elements[1][2]) +
                           ((int64)a->elements[3][2] * (int64)b->elements[2][2]) + ((int64)a->elements[3][3] * (int64)b->elements[3][2]));
  result.elements[3][3] = (((int64)a->elements[3][0] * (int64)b->elements[0][3]) + ((int64)a->elements[3][1] * (int64)b->elements[1][3]) +
                           ((int64)a->elements[3][2] * (int64)b->elements[2][3]) + ((int64)a->elements[3][3] * (int64)b->elements[3][3]));

  *out = result;
}

/*
Summary: transpose BMatrix4i64 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4i64_transpose(const BMatrix4i64 *a, BMatrix4i64 *out) {
  BMatrix4i64 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = (int64)(a->elements[0][0]);
  result.elements[0][1] = (int64)(a->elements[1][0]);
  result.elements[0][2] = (int64)(a->elements[2][0]);
  result.elements[0][3] = (int64)(a->elements[3][0]);
  result.elements[1][0] = (int64)(a->elements[0][1]);
  result.elements[1][1] = (int64)(a->elements[1][1]);
  result.elements[1][2] = (int64)(a->elements[2][1]);
  result.elements[1][3] = (int64)(a->elements[3][1]);
  result.elements[2][0] = (int64)(a->elements[0][2]);
  result.elements[2][1] = (int64)(a->elements[1][2]);
  result.elements[2][2] = (int64)(a->elements[2][2]);
  result.elements[2][3] = (int64)(a->elements[3][2]);
  result.elements[3][0] = (int64)(a->elements[0][3]);
  result.elements[3][1] = (int64)(a->elements[1][3]);
  result.elements[3][2] = (int64)(a->elements[2][3]);
  result.elements[3][3] = (int64)(a->elements[3][3]);

  *out = result;
}

/*
Summary: get the trace of BMatrix4i64.
Returns: sum of the diagonal.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED int64 blaze_matrix4i64_trace_get(const BMatrix4i64 *matrix) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  return ((int64)matrix->elements[0][0] + (int64)matrix->elements[1][1] + (int64)matrix->elements[2][2] + (int64)matrix->elements[3][3]);
}

/*
Summary: get the algebraic determinant of BMatrix4i64.
Returns: determinant in the component arithmetic.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED int64 blaze_matrix4i64_determinant_get(const BMatrix4i64 *matrix) {
  int64 top_01;
  int64 top_02;
  int64 top_03;
  int64 top_12;
  int64 top_13;
  int64 top_23;
  int64 bottom_01;
  int64 bottom_02;
  int64 bottom_03;
  int64 bottom_12;
  int64 bottom_13;
  int64 bottom_23;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  top_01 = ((matrix->elements[0][0] * matrix->elements[1][1]) - (matrix->elements[0][1] * matrix->elements[1][0]));
  top_02 = ((matrix->elements[0][0] * matrix->elements[1][2]) - (matrix->elements[0][2] * matrix->elements[1][0]));
  top_03 = ((matrix->elements[0][0] * matrix->elements[1][3]) - (matrix->elements[0][3] * matrix->elements[1][0]));
  top_12 = ((matrix->elements[0][1] * matrix->elements[1][2]) - (matrix->elements[0][2] * matrix->elements[1][1]));
  top_13 = ((matrix->elements[0][1] * matrix->elements[1][3]) - (matrix->elements[0][3] * matrix->elements[1][1]));
  top_23 = ((matrix->elements[0][2] * matrix->elements[1][3]) - (matrix->elements[0][3] * matrix->elements[1][2]));

  bottom_01 = ((matrix->elements[2][0] * matrix->elements[3][1]) - (matrix->elements[2][1] * matrix->elements[3][0]));
  bottom_02 = ((matrix->elements[2][0] * matrix->elements[3][2]) - (matrix->elements[2][2] * matrix->elements[3][0]));
  bottom_03 = ((matrix->elements[2][0] * matrix->elements[3][3]) - (matrix->elements[2][3] * matrix->elements[3][0]));
  bottom_12 = ((matrix->elements[2][1] * matrix->elements[3][2]) - (matrix->elements[2][2] * matrix->elements[3][1]));
  bottom_13 = ((matrix->elements[2][1] * matrix->elements[3][3]) - (matrix->elements[2][3] * matrix->elements[3][1]));
  bottom_23 = ((matrix->elements[2][2] * matrix->elements[3][3]) - (matrix->elements[2][3] * matrix->elements[3][2]));

  return ((top_01 * bottom_23) - (top_02 * bottom_13) + (top_03 * bottom_12) + (top_12 * bottom_03) - (top_13 * bottom_02) + (top_23 * bottom_01));
}

/*
Summary: apply BMatrix4i64 to a column vector.
Ownership: pointers are borrowed; out may alias vector.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4i64_vector_apply(const BMatrix4i64 *matrix, const BVector4i64 *vector, BVector4i64 *out) {
  BVector4i64 result;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && vector != NULL && out != NULL, "Matrix/vector pointers must not be NULL");

  result.x = (((int64)matrix->elements[0][0] * (int64)vector->x) + ((int64)matrix->elements[0][1] * (int64)vector->y) +
              ((int64)matrix->elements[0][2] * (int64)vector->z) + ((int64)matrix->elements[0][3] * (int64)vector->w));
  result.y = (((int64)matrix->elements[1][0] * (int64)vector->x) + ((int64)matrix->elements[1][1] * (int64)vector->y) +
              ((int64)matrix->elements[1][2] * (int64)vector->z) + ((int64)matrix->elements[1][3] * (int64)vector->w));
  result.z = (((int64)matrix->elements[2][0] * (int64)vector->x) + ((int64)matrix->elements[2][1] * (int64)vector->y) +
              ((int64)matrix->elements[2][2] * (int64)vector->z) + ((int64)matrix->elements[2][3] * (int64)vector->w));
  result.w = (((int64)matrix->elements[3][0] * (int64)vector->x) + ((int64)matrix->elements[3][1] * (int64)vector->y) +
              ((int64)matrix->elements[3][2] * (int64)vector->z) + ((int64)matrix->elements[3][3] * (int64)vector->w));

  *out = result;
}

/*
Summary: construct the zero BMatrix4u8.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4u8_zero_make(BMatrix4u8 *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 0;
  out->elements[0][1] = 0;
  out->elements[0][2] = 0;
  out->elements[0][3] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 0;
  out->elements[1][2] = 0;
  out->elements[1][3] = 0;
  out->elements[2][0] = 0;
  out->elements[2][1] = 0;
  out->elements[2][2] = 0;
  out->elements[2][3] = 0;
  out->elements[3][0] = 0;
  out->elements[3][1] = 0;
  out->elements[3][2] = 0;
  out->elements[3][3] = 0;
}

/*
Summary: construct the identity BMatrix4u8.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4u8_identity_make(BMatrix4u8 *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 1;
  out->elements[0][1] = 0;
  out->elements[0][2] = 0;
  out->elements[0][3] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 1;
  out->elements[1][2] = 0;
  out->elements[1][3] = 0;
  out->elements[2][0] = 0;
  out->elements[2][1] = 0;
  out->elements[2][2] = 1;
  out->elements[2][3] = 0;
  out->elements[3][0] = 0;
  out->elements[3][1] = 0;
  out->elements[3][2] = 0;
  out->elements[3][3] = 1;
}

/*
Summary: add BMatrix4u8 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4u8_add(const BMatrix4u8 *a, const BMatrix4u8 *b, BMatrix4u8 *out) {
  BMatrix4u8 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (uint8)((uint64)a->elements[0][0] + (uint64)b->elements[0][0]);
  result.elements[0][1] = (uint8)((uint64)a->elements[0][1] + (uint64)b->elements[0][1]);
  result.elements[0][2] = (uint8)((uint64)a->elements[0][2] + (uint64)b->elements[0][2]);
  result.elements[0][3] = (uint8)((uint64)a->elements[0][3] + (uint64)b->elements[0][3]);
  result.elements[1][0] = (uint8)((uint64)a->elements[1][0] + (uint64)b->elements[1][0]);
  result.elements[1][1] = (uint8)((uint64)a->elements[1][1] + (uint64)b->elements[1][1]);
  result.elements[1][2] = (uint8)((uint64)a->elements[1][2] + (uint64)b->elements[1][2]);
  result.elements[1][3] = (uint8)((uint64)a->elements[1][3] + (uint64)b->elements[1][3]);
  result.elements[2][0] = (uint8)((uint64)a->elements[2][0] + (uint64)b->elements[2][0]);
  result.elements[2][1] = (uint8)((uint64)a->elements[2][1] + (uint64)b->elements[2][1]);
  result.elements[2][2] = (uint8)((uint64)a->elements[2][2] + (uint64)b->elements[2][2]);
  result.elements[2][3] = (uint8)((uint64)a->elements[2][3] + (uint64)b->elements[2][3]);
  result.elements[3][0] = (uint8)((uint64)a->elements[3][0] + (uint64)b->elements[3][0]);
  result.elements[3][1] = (uint8)((uint64)a->elements[3][1] + (uint64)b->elements[3][1]);
  result.elements[3][2] = (uint8)((uint64)a->elements[3][2] + (uint64)b->elements[3][2]);
  result.elements[3][3] = (uint8)((uint64)a->elements[3][3] + (uint64)b->elements[3][3]);

  *out = result;
}

/*
Summary: subtract BMatrix4u8 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4u8_subtract(const BMatrix4u8 *a, const BMatrix4u8 *b, BMatrix4u8 *out) {
  BMatrix4u8 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (uint8)((uint64)a->elements[0][0] - (uint64)b->elements[0][0]);
  result.elements[0][1] = (uint8)((uint64)a->elements[0][1] - (uint64)b->elements[0][1]);
  result.elements[0][2] = (uint8)((uint64)a->elements[0][2] - (uint64)b->elements[0][2]);
  result.elements[0][3] = (uint8)((uint64)a->elements[0][3] - (uint64)b->elements[0][3]);
  result.elements[1][0] = (uint8)((uint64)a->elements[1][0] - (uint64)b->elements[1][0]);
  result.elements[1][1] = (uint8)((uint64)a->elements[1][1] - (uint64)b->elements[1][1]);
  result.elements[1][2] = (uint8)((uint64)a->elements[1][2] - (uint64)b->elements[1][2]);
  result.elements[1][3] = (uint8)((uint64)a->elements[1][3] - (uint64)b->elements[1][3]);
  result.elements[2][0] = (uint8)((uint64)a->elements[2][0] - (uint64)b->elements[2][0]);
  result.elements[2][1] = (uint8)((uint64)a->elements[2][1] - (uint64)b->elements[2][1]);
  result.elements[2][2] = (uint8)((uint64)a->elements[2][2] - (uint64)b->elements[2][2]);
  result.elements[2][3] = (uint8)((uint64)a->elements[2][3] - (uint64)b->elements[2][3]);
  result.elements[3][0] = (uint8)((uint64)a->elements[3][0] - (uint64)b->elements[3][0]);
  result.elements[3][1] = (uint8)((uint64)a->elements[3][1] - (uint64)b->elements[3][1]);
  result.elements[3][2] = (uint8)((uint64)a->elements[3][2] - (uint64)b->elements[3][2]);
  result.elements[3][3] = (uint8)((uint64)a->elements[3][3] - (uint64)b->elements[3][3]);

  *out = result;
}

/*
Summary: multiply scalar BMatrix4u8 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4u8_multiply_scalar(const BMatrix4u8 *a, uint8 scalar, BMatrix4u8 *out) {
  BMatrix4u8 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = (uint8)((uint64)a->elements[0][0] * (uint64)scalar);
  result.elements[0][1] = (uint8)((uint64)a->elements[0][1] * (uint64)scalar);
  result.elements[0][2] = (uint8)((uint64)a->elements[0][2] * (uint64)scalar);
  result.elements[0][3] = (uint8)((uint64)a->elements[0][3] * (uint64)scalar);
  result.elements[1][0] = (uint8)((uint64)a->elements[1][0] * (uint64)scalar);
  result.elements[1][1] = (uint8)((uint64)a->elements[1][1] * (uint64)scalar);
  result.elements[1][2] = (uint8)((uint64)a->elements[1][2] * (uint64)scalar);
  result.elements[1][3] = (uint8)((uint64)a->elements[1][3] * (uint64)scalar);
  result.elements[2][0] = (uint8)((uint64)a->elements[2][0] * (uint64)scalar);
  result.elements[2][1] = (uint8)((uint64)a->elements[2][1] * (uint64)scalar);
  result.elements[2][2] = (uint8)((uint64)a->elements[2][2] * (uint64)scalar);
  result.elements[2][3] = (uint8)((uint64)a->elements[2][3] * (uint64)scalar);
  result.elements[3][0] = (uint8)((uint64)a->elements[3][0] * (uint64)scalar);
  result.elements[3][1] = (uint8)((uint64)a->elements[3][1] * (uint64)scalar);
  result.elements[3][2] = (uint8)((uint64)a->elements[3][2] * (uint64)scalar);
  result.elements[3][3] = (uint8)((uint64)a->elements[3][3] * (uint64)scalar);

  *out = result;
}

/*
Summary: multiply BMatrix4u8 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4u8_multiply(const BMatrix4u8 *a, const BMatrix4u8 *b, BMatrix4u8 *out) {
  BMatrix4u8 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (uint8)(((uint64)a->elements[0][0] * (uint64)b->elements[0][0]) + ((uint64)a->elements[0][1] * (uint64)b->elements[1][0]) +
                                  ((uint64)a->elements[0][2] * (uint64)b->elements[2][0]) + ((uint64)a->elements[0][3] * (uint64)b->elements[3][0]));
  result.elements[0][1] = (uint8)(((uint64)a->elements[0][0] * (uint64)b->elements[0][1]) + ((uint64)a->elements[0][1] * (uint64)b->elements[1][1]) +
                                  ((uint64)a->elements[0][2] * (uint64)b->elements[2][1]) + ((uint64)a->elements[0][3] * (uint64)b->elements[3][1]));
  result.elements[0][2] = (uint8)(((uint64)a->elements[0][0] * (uint64)b->elements[0][2]) + ((uint64)a->elements[0][1] * (uint64)b->elements[1][2]) +
                                  ((uint64)a->elements[0][2] * (uint64)b->elements[2][2]) + ((uint64)a->elements[0][3] * (uint64)b->elements[3][2]));
  result.elements[0][3] = (uint8)(((uint64)a->elements[0][0] * (uint64)b->elements[0][3]) + ((uint64)a->elements[0][1] * (uint64)b->elements[1][3]) +
                                  ((uint64)a->elements[0][2] * (uint64)b->elements[2][3]) + ((uint64)a->elements[0][3] * (uint64)b->elements[3][3]));
  result.elements[1][0] = (uint8)(((uint64)a->elements[1][0] * (uint64)b->elements[0][0]) + ((uint64)a->elements[1][1] * (uint64)b->elements[1][0]) +
                                  ((uint64)a->elements[1][2] * (uint64)b->elements[2][0]) + ((uint64)a->elements[1][3] * (uint64)b->elements[3][0]));
  result.elements[1][1] = (uint8)(((uint64)a->elements[1][0] * (uint64)b->elements[0][1]) + ((uint64)a->elements[1][1] * (uint64)b->elements[1][1]) +
                                  ((uint64)a->elements[1][2] * (uint64)b->elements[2][1]) + ((uint64)a->elements[1][3] * (uint64)b->elements[3][1]));
  result.elements[1][2] = (uint8)(((uint64)a->elements[1][0] * (uint64)b->elements[0][2]) + ((uint64)a->elements[1][1] * (uint64)b->elements[1][2]) +
                                  ((uint64)a->elements[1][2] * (uint64)b->elements[2][2]) + ((uint64)a->elements[1][3] * (uint64)b->elements[3][2]));
  result.elements[1][3] = (uint8)(((uint64)a->elements[1][0] * (uint64)b->elements[0][3]) + ((uint64)a->elements[1][1] * (uint64)b->elements[1][3]) +
                                  ((uint64)a->elements[1][2] * (uint64)b->elements[2][3]) + ((uint64)a->elements[1][3] * (uint64)b->elements[3][3]));
  result.elements[2][0] = (uint8)(((uint64)a->elements[2][0] * (uint64)b->elements[0][0]) + ((uint64)a->elements[2][1] * (uint64)b->elements[1][0]) +
                                  ((uint64)a->elements[2][2] * (uint64)b->elements[2][0]) + ((uint64)a->elements[2][3] * (uint64)b->elements[3][0]));
  result.elements[2][1] = (uint8)(((uint64)a->elements[2][0] * (uint64)b->elements[0][1]) + ((uint64)a->elements[2][1] * (uint64)b->elements[1][1]) +
                                  ((uint64)a->elements[2][2] * (uint64)b->elements[2][1]) + ((uint64)a->elements[2][3] * (uint64)b->elements[3][1]));
  result.elements[2][2] = (uint8)(((uint64)a->elements[2][0] * (uint64)b->elements[0][2]) + ((uint64)a->elements[2][1] * (uint64)b->elements[1][2]) +
                                  ((uint64)a->elements[2][2] * (uint64)b->elements[2][2]) + ((uint64)a->elements[2][3] * (uint64)b->elements[3][2]));
  result.elements[2][3] = (uint8)(((uint64)a->elements[2][0] * (uint64)b->elements[0][3]) + ((uint64)a->elements[2][1] * (uint64)b->elements[1][3]) +
                                  ((uint64)a->elements[2][2] * (uint64)b->elements[2][3]) + ((uint64)a->elements[2][3] * (uint64)b->elements[3][3]));
  result.elements[3][0] = (uint8)(((uint64)a->elements[3][0] * (uint64)b->elements[0][0]) + ((uint64)a->elements[3][1] * (uint64)b->elements[1][0]) +
                                  ((uint64)a->elements[3][2] * (uint64)b->elements[2][0]) + ((uint64)a->elements[3][3] * (uint64)b->elements[3][0]));
  result.elements[3][1] = (uint8)(((uint64)a->elements[3][0] * (uint64)b->elements[0][1]) + ((uint64)a->elements[3][1] * (uint64)b->elements[1][1]) +
                                  ((uint64)a->elements[3][2] * (uint64)b->elements[2][1]) + ((uint64)a->elements[3][3] * (uint64)b->elements[3][1]));
  result.elements[3][2] = (uint8)(((uint64)a->elements[3][0] * (uint64)b->elements[0][2]) + ((uint64)a->elements[3][1] * (uint64)b->elements[1][2]) +
                                  ((uint64)a->elements[3][2] * (uint64)b->elements[2][2]) + ((uint64)a->elements[3][3] * (uint64)b->elements[3][2]));
  result.elements[3][3] = (uint8)(((uint64)a->elements[3][0] * (uint64)b->elements[0][3]) + ((uint64)a->elements[3][1] * (uint64)b->elements[1][3]) +
                                  ((uint64)a->elements[3][2] * (uint64)b->elements[2][3]) + ((uint64)a->elements[3][3] * (uint64)b->elements[3][3]));

  *out = result;
}

/*
Summary: transpose BMatrix4u8 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4u8_transpose(const BMatrix4u8 *a, BMatrix4u8 *out) {
  BMatrix4u8 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = (uint8)(a->elements[0][0]);
  result.elements[0][1] = (uint8)(a->elements[1][0]);
  result.elements[0][2] = (uint8)(a->elements[2][0]);
  result.elements[0][3] = (uint8)(a->elements[3][0]);
  result.elements[1][0] = (uint8)(a->elements[0][1]);
  result.elements[1][1] = (uint8)(a->elements[1][1]);
  result.elements[1][2] = (uint8)(a->elements[2][1]);
  result.elements[1][3] = (uint8)(a->elements[3][1]);
  result.elements[2][0] = (uint8)(a->elements[0][2]);
  result.elements[2][1] = (uint8)(a->elements[1][2]);
  result.elements[2][2] = (uint8)(a->elements[2][2]);
  result.elements[2][3] = (uint8)(a->elements[3][2]);
  result.elements[3][0] = (uint8)(a->elements[0][3]);
  result.elements[3][1] = (uint8)(a->elements[1][3]);
  result.elements[3][2] = (uint8)(a->elements[2][3]);
  result.elements[3][3] = (uint8)(a->elements[3][3]);

  *out = result;
}

/*
Summary: get the trace of BMatrix4u8.
Returns: sum of the diagonal.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED uint8 blaze_matrix4u8_trace_get(const BMatrix4u8 *matrix) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  return (uint8)((uint64)matrix->elements[0][0] + (uint64)matrix->elements[1][1] + (uint64)matrix->elements[2][2] + (uint64)matrix->elements[3][3]);
}

/*
Summary: get the algebraic determinant of BMatrix4u8.
Returns: determinant in the component arithmetic.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED uint8 blaze_matrix4u8_determinant_get(const BMatrix4u8 *matrix) {
  uint64 top_01;
  uint64 top_02;
  uint64 top_03;
  uint64 top_12;
  uint64 top_13;
  uint64 top_23;
  uint64 bottom_01;
  uint64 bottom_02;
  uint64 bottom_03;
  uint64 bottom_12;
  uint64 bottom_13;
  uint64 bottom_23;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  top_01 = (((uint64)matrix->elements[0][0] * (uint64)matrix->elements[1][1]) - ((uint64)matrix->elements[0][1] * (uint64)matrix->elements[1][0]));
  top_02 = (((uint64)matrix->elements[0][0] * (uint64)matrix->elements[1][2]) - ((uint64)matrix->elements[0][2] * (uint64)matrix->elements[1][0]));
  top_03 = (((uint64)matrix->elements[0][0] * (uint64)matrix->elements[1][3]) - ((uint64)matrix->elements[0][3] * (uint64)matrix->elements[1][0]));
  top_12 = (((uint64)matrix->elements[0][1] * (uint64)matrix->elements[1][2]) - ((uint64)matrix->elements[0][2] * (uint64)matrix->elements[1][1]));
  top_13 = (((uint64)matrix->elements[0][1] * (uint64)matrix->elements[1][3]) - ((uint64)matrix->elements[0][3] * (uint64)matrix->elements[1][1]));
  top_23 = (((uint64)matrix->elements[0][2] * (uint64)matrix->elements[1][3]) - ((uint64)matrix->elements[0][3] * (uint64)matrix->elements[1][2]));

  bottom_01 = (((uint64)matrix->elements[2][0] * (uint64)matrix->elements[3][1]) - ((uint64)matrix->elements[2][1] * (uint64)matrix->elements[3][0]));
  bottom_02 = (((uint64)matrix->elements[2][0] * (uint64)matrix->elements[3][2]) - ((uint64)matrix->elements[2][2] * (uint64)matrix->elements[3][0]));
  bottom_03 = (((uint64)matrix->elements[2][0] * (uint64)matrix->elements[3][3]) - ((uint64)matrix->elements[2][3] * (uint64)matrix->elements[3][0]));
  bottom_12 = (((uint64)matrix->elements[2][1] * (uint64)matrix->elements[3][2]) - ((uint64)matrix->elements[2][2] * (uint64)matrix->elements[3][1]));
  bottom_13 = (((uint64)matrix->elements[2][1] * (uint64)matrix->elements[3][3]) - ((uint64)matrix->elements[2][3] * (uint64)matrix->elements[3][1]));
  bottom_23 = (((uint64)matrix->elements[2][2] * (uint64)matrix->elements[3][3]) - ((uint64)matrix->elements[2][3] * (uint64)matrix->elements[3][2]));

  return (uint8)((top_01 * bottom_23) - (top_02 * bottom_13) + (top_03 * bottom_12) + (top_12 * bottom_03) - (top_13 * bottom_02) +
                 (top_23 * bottom_01));
}

/*
Summary: apply BMatrix4u8 to a column vector.
Ownership: pointers are borrowed; out may alias vector.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4u8_vector_apply(const BMatrix4u8 *matrix, const BVector4u8 *vector, BVector4u8 *out) {
  BVector4u8 result;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && vector != NULL && out != NULL, "Matrix/vector pointers must not be NULL");

  result.x = (uint8)(((uint64)matrix->elements[0][0] * (uint64)vector->x) + ((uint64)matrix->elements[0][1] * (uint64)vector->y) +
                     ((uint64)matrix->elements[0][2] * (uint64)vector->z) + ((uint64)matrix->elements[0][3] * (uint64)vector->w));
  result.y = (uint8)(((uint64)matrix->elements[1][0] * (uint64)vector->x) + ((uint64)matrix->elements[1][1] * (uint64)vector->y) +
                     ((uint64)matrix->elements[1][2] * (uint64)vector->z) + ((uint64)matrix->elements[1][3] * (uint64)vector->w));
  result.z = (uint8)(((uint64)matrix->elements[2][0] * (uint64)vector->x) + ((uint64)matrix->elements[2][1] * (uint64)vector->y) +
                     ((uint64)matrix->elements[2][2] * (uint64)vector->z) + ((uint64)matrix->elements[2][3] * (uint64)vector->w));
  result.w = (uint8)(((uint64)matrix->elements[3][0] * (uint64)vector->x) + ((uint64)matrix->elements[3][1] * (uint64)vector->y) +
                     ((uint64)matrix->elements[3][2] * (uint64)vector->z) + ((uint64)matrix->elements[3][3] * (uint64)vector->w));

  *out = result;
}

/*
Summary: construct the zero BMatrix4u16.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4u16_zero_make(BMatrix4u16 *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 0;
  out->elements[0][1] = 0;
  out->elements[0][2] = 0;
  out->elements[0][3] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 0;
  out->elements[1][2] = 0;
  out->elements[1][3] = 0;
  out->elements[2][0] = 0;
  out->elements[2][1] = 0;
  out->elements[2][2] = 0;
  out->elements[2][3] = 0;
  out->elements[3][0] = 0;
  out->elements[3][1] = 0;
  out->elements[3][2] = 0;
  out->elements[3][3] = 0;
}

/*
Summary: construct the identity BMatrix4u16.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4u16_identity_make(BMatrix4u16 *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 1;
  out->elements[0][1] = 0;
  out->elements[0][2] = 0;
  out->elements[0][3] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 1;
  out->elements[1][2] = 0;
  out->elements[1][3] = 0;
  out->elements[2][0] = 0;
  out->elements[2][1] = 0;
  out->elements[2][2] = 1;
  out->elements[2][3] = 0;
  out->elements[3][0] = 0;
  out->elements[3][1] = 0;
  out->elements[3][2] = 0;
  out->elements[3][3] = 1;
}

/*
Summary: add BMatrix4u16 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4u16_add(const BMatrix4u16 *a, const BMatrix4u16 *b, BMatrix4u16 *out) {
  BMatrix4u16 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (uint16)((uint64)a->elements[0][0] + (uint64)b->elements[0][0]);
  result.elements[0][1] = (uint16)((uint64)a->elements[0][1] + (uint64)b->elements[0][1]);
  result.elements[0][2] = (uint16)((uint64)a->elements[0][2] + (uint64)b->elements[0][2]);
  result.elements[0][3] = (uint16)((uint64)a->elements[0][3] + (uint64)b->elements[0][3]);
  result.elements[1][0] = (uint16)((uint64)a->elements[1][0] + (uint64)b->elements[1][0]);
  result.elements[1][1] = (uint16)((uint64)a->elements[1][1] + (uint64)b->elements[1][1]);
  result.elements[1][2] = (uint16)((uint64)a->elements[1][2] + (uint64)b->elements[1][2]);
  result.elements[1][3] = (uint16)((uint64)a->elements[1][3] + (uint64)b->elements[1][3]);
  result.elements[2][0] = (uint16)((uint64)a->elements[2][0] + (uint64)b->elements[2][0]);
  result.elements[2][1] = (uint16)((uint64)a->elements[2][1] + (uint64)b->elements[2][1]);
  result.elements[2][2] = (uint16)((uint64)a->elements[2][2] + (uint64)b->elements[2][2]);
  result.elements[2][3] = (uint16)((uint64)a->elements[2][3] + (uint64)b->elements[2][3]);
  result.elements[3][0] = (uint16)((uint64)a->elements[3][0] + (uint64)b->elements[3][0]);
  result.elements[3][1] = (uint16)((uint64)a->elements[3][1] + (uint64)b->elements[3][1]);
  result.elements[3][2] = (uint16)((uint64)a->elements[3][2] + (uint64)b->elements[3][2]);
  result.elements[3][3] = (uint16)((uint64)a->elements[3][3] + (uint64)b->elements[3][3]);

  *out = result;
}

/*
Summary: subtract BMatrix4u16 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4u16_subtract(const BMatrix4u16 *a, const BMatrix4u16 *b, BMatrix4u16 *out) {
  BMatrix4u16 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (uint16)((uint64)a->elements[0][0] - (uint64)b->elements[0][0]);
  result.elements[0][1] = (uint16)((uint64)a->elements[0][1] - (uint64)b->elements[0][1]);
  result.elements[0][2] = (uint16)((uint64)a->elements[0][2] - (uint64)b->elements[0][2]);
  result.elements[0][3] = (uint16)((uint64)a->elements[0][3] - (uint64)b->elements[0][3]);
  result.elements[1][0] = (uint16)((uint64)a->elements[1][0] - (uint64)b->elements[1][0]);
  result.elements[1][1] = (uint16)((uint64)a->elements[1][1] - (uint64)b->elements[1][1]);
  result.elements[1][2] = (uint16)((uint64)a->elements[1][2] - (uint64)b->elements[1][2]);
  result.elements[1][3] = (uint16)((uint64)a->elements[1][3] - (uint64)b->elements[1][3]);
  result.elements[2][0] = (uint16)((uint64)a->elements[2][0] - (uint64)b->elements[2][0]);
  result.elements[2][1] = (uint16)((uint64)a->elements[2][1] - (uint64)b->elements[2][1]);
  result.elements[2][2] = (uint16)((uint64)a->elements[2][2] - (uint64)b->elements[2][2]);
  result.elements[2][3] = (uint16)((uint64)a->elements[2][3] - (uint64)b->elements[2][3]);
  result.elements[3][0] = (uint16)((uint64)a->elements[3][0] - (uint64)b->elements[3][0]);
  result.elements[3][1] = (uint16)((uint64)a->elements[3][1] - (uint64)b->elements[3][1]);
  result.elements[3][2] = (uint16)((uint64)a->elements[3][2] - (uint64)b->elements[3][2]);
  result.elements[3][3] = (uint16)((uint64)a->elements[3][3] - (uint64)b->elements[3][3]);

  *out = result;
}

/*
Summary: multiply scalar BMatrix4u16 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4u16_multiply_scalar(const BMatrix4u16 *a, uint16 scalar, BMatrix4u16 *out) {
  BMatrix4u16 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = (uint16)((uint64)a->elements[0][0] * (uint64)scalar);
  result.elements[0][1] = (uint16)((uint64)a->elements[0][1] * (uint64)scalar);
  result.elements[0][2] = (uint16)((uint64)a->elements[0][2] * (uint64)scalar);
  result.elements[0][3] = (uint16)((uint64)a->elements[0][3] * (uint64)scalar);
  result.elements[1][0] = (uint16)((uint64)a->elements[1][0] * (uint64)scalar);
  result.elements[1][1] = (uint16)((uint64)a->elements[1][1] * (uint64)scalar);
  result.elements[1][2] = (uint16)((uint64)a->elements[1][2] * (uint64)scalar);
  result.elements[1][3] = (uint16)((uint64)a->elements[1][3] * (uint64)scalar);
  result.elements[2][0] = (uint16)((uint64)a->elements[2][0] * (uint64)scalar);
  result.elements[2][1] = (uint16)((uint64)a->elements[2][1] * (uint64)scalar);
  result.elements[2][2] = (uint16)((uint64)a->elements[2][2] * (uint64)scalar);
  result.elements[2][3] = (uint16)((uint64)a->elements[2][3] * (uint64)scalar);
  result.elements[3][0] = (uint16)((uint64)a->elements[3][0] * (uint64)scalar);
  result.elements[3][1] = (uint16)((uint64)a->elements[3][1] * (uint64)scalar);
  result.elements[3][2] = (uint16)((uint64)a->elements[3][2] * (uint64)scalar);
  result.elements[3][3] = (uint16)((uint64)a->elements[3][3] * (uint64)scalar);

  *out = result;
}

/*
Summary: multiply BMatrix4u16 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4u16_multiply(const BMatrix4u16 *a, const BMatrix4u16 *b, BMatrix4u16 *out) {
  BMatrix4u16 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (uint16)(((uint64)a->elements[0][0] * (uint64)b->elements[0][0]) + ((uint64)a->elements[0][1] * (uint64)b->elements[1][0]) +
                                   ((uint64)a->elements[0][2] * (uint64)b->elements[2][0]) + ((uint64)a->elements[0][3] * (uint64)b->elements[3][0]));
  result.elements[0][1] = (uint16)(((uint64)a->elements[0][0] * (uint64)b->elements[0][1]) + ((uint64)a->elements[0][1] * (uint64)b->elements[1][1]) +
                                   ((uint64)a->elements[0][2] * (uint64)b->elements[2][1]) + ((uint64)a->elements[0][3] * (uint64)b->elements[3][1]));
  result.elements[0][2] = (uint16)(((uint64)a->elements[0][0] * (uint64)b->elements[0][2]) + ((uint64)a->elements[0][1] * (uint64)b->elements[1][2]) +
                                   ((uint64)a->elements[0][2] * (uint64)b->elements[2][2]) + ((uint64)a->elements[0][3] * (uint64)b->elements[3][2]));
  result.elements[0][3] = (uint16)(((uint64)a->elements[0][0] * (uint64)b->elements[0][3]) + ((uint64)a->elements[0][1] * (uint64)b->elements[1][3]) +
                                   ((uint64)a->elements[0][2] * (uint64)b->elements[2][3]) + ((uint64)a->elements[0][3] * (uint64)b->elements[3][3]));
  result.elements[1][0] = (uint16)(((uint64)a->elements[1][0] * (uint64)b->elements[0][0]) + ((uint64)a->elements[1][1] * (uint64)b->elements[1][0]) +
                                   ((uint64)a->elements[1][2] * (uint64)b->elements[2][0]) + ((uint64)a->elements[1][3] * (uint64)b->elements[3][0]));
  result.elements[1][1] = (uint16)(((uint64)a->elements[1][0] * (uint64)b->elements[0][1]) + ((uint64)a->elements[1][1] * (uint64)b->elements[1][1]) +
                                   ((uint64)a->elements[1][2] * (uint64)b->elements[2][1]) + ((uint64)a->elements[1][3] * (uint64)b->elements[3][1]));
  result.elements[1][2] = (uint16)(((uint64)a->elements[1][0] * (uint64)b->elements[0][2]) + ((uint64)a->elements[1][1] * (uint64)b->elements[1][2]) +
                                   ((uint64)a->elements[1][2] * (uint64)b->elements[2][2]) + ((uint64)a->elements[1][3] * (uint64)b->elements[3][2]));
  result.elements[1][3] = (uint16)(((uint64)a->elements[1][0] * (uint64)b->elements[0][3]) + ((uint64)a->elements[1][1] * (uint64)b->elements[1][3]) +
                                   ((uint64)a->elements[1][2] * (uint64)b->elements[2][3]) + ((uint64)a->elements[1][3] * (uint64)b->elements[3][3]));
  result.elements[2][0] = (uint16)(((uint64)a->elements[2][0] * (uint64)b->elements[0][0]) + ((uint64)a->elements[2][1] * (uint64)b->elements[1][0]) +
                                   ((uint64)a->elements[2][2] * (uint64)b->elements[2][0]) + ((uint64)a->elements[2][3] * (uint64)b->elements[3][0]));
  result.elements[2][1] = (uint16)(((uint64)a->elements[2][0] * (uint64)b->elements[0][1]) + ((uint64)a->elements[2][1] * (uint64)b->elements[1][1]) +
                                   ((uint64)a->elements[2][2] * (uint64)b->elements[2][1]) + ((uint64)a->elements[2][3] * (uint64)b->elements[3][1]));
  result.elements[2][2] = (uint16)(((uint64)a->elements[2][0] * (uint64)b->elements[0][2]) + ((uint64)a->elements[2][1] * (uint64)b->elements[1][2]) +
                                   ((uint64)a->elements[2][2] * (uint64)b->elements[2][2]) + ((uint64)a->elements[2][3] * (uint64)b->elements[3][2]));
  result.elements[2][3] = (uint16)(((uint64)a->elements[2][0] * (uint64)b->elements[0][3]) + ((uint64)a->elements[2][1] * (uint64)b->elements[1][3]) +
                                   ((uint64)a->elements[2][2] * (uint64)b->elements[2][3]) + ((uint64)a->elements[2][3] * (uint64)b->elements[3][3]));
  result.elements[3][0] = (uint16)(((uint64)a->elements[3][0] * (uint64)b->elements[0][0]) + ((uint64)a->elements[3][1] * (uint64)b->elements[1][0]) +
                                   ((uint64)a->elements[3][2] * (uint64)b->elements[2][0]) + ((uint64)a->elements[3][3] * (uint64)b->elements[3][0]));
  result.elements[3][1] = (uint16)(((uint64)a->elements[3][0] * (uint64)b->elements[0][1]) + ((uint64)a->elements[3][1] * (uint64)b->elements[1][1]) +
                                   ((uint64)a->elements[3][2] * (uint64)b->elements[2][1]) + ((uint64)a->elements[3][3] * (uint64)b->elements[3][1]));
  result.elements[3][2] = (uint16)(((uint64)a->elements[3][0] * (uint64)b->elements[0][2]) + ((uint64)a->elements[3][1] * (uint64)b->elements[1][2]) +
                                   ((uint64)a->elements[3][2] * (uint64)b->elements[2][2]) + ((uint64)a->elements[3][3] * (uint64)b->elements[3][2]));
  result.elements[3][3] = (uint16)(((uint64)a->elements[3][0] * (uint64)b->elements[0][3]) + ((uint64)a->elements[3][1] * (uint64)b->elements[1][3]) +
                                   ((uint64)a->elements[3][2] * (uint64)b->elements[2][3]) + ((uint64)a->elements[3][3] * (uint64)b->elements[3][3]));

  *out = result;
}

/*
Summary: transpose BMatrix4u16 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4u16_transpose(const BMatrix4u16 *a, BMatrix4u16 *out) {
  BMatrix4u16 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = (uint16)(a->elements[0][0]);
  result.elements[0][1] = (uint16)(a->elements[1][0]);
  result.elements[0][2] = (uint16)(a->elements[2][0]);
  result.elements[0][3] = (uint16)(a->elements[3][0]);
  result.elements[1][0] = (uint16)(a->elements[0][1]);
  result.elements[1][1] = (uint16)(a->elements[1][1]);
  result.elements[1][2] = (uint16)(a->elements[2][1]);
  result.elements[1][3] = (uint16)(a->elements[3][1]);
  result.elements[2][0] = (uint16)(a->elements[0][2]);
  result.elements[2][1] = (uint16)(a->elements[1][2]);
  result.elements[2][2] = (uint16)(a->elements[2][2]);
  result.elements[2][3] = (uint16)(a->elements[3][2]);
  result.elements[3][0] = (uint16)(a->elements[0][3]);
  result.elements[3][1] = (uint16)(a->elements[1][3]);
  result.elements[3][2] = (uint16)(a->elements[2][3]);
  result.elements[3][3] = (uint16)(a->elements[3][3]);

  *out = result;
}

/*
Summary: get the trace of BMatrix4u16.
Returns: sum of the diagonal.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED uint16 blaze_matrix4u16_trace_get(const BMatrix4u16 *matrix) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  return (uint16)((uint64)matrix->elements[0][0] + (uint64)matrix->elements[1][1] + (uint64)matrix->elements[2][2] + (uint64)matrix->elements[3][3]);
}

/*
Summary: get the algebraic determinant of BMatrix4u16.
Returns: determinant in the component arithmetic.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED uint16 blaze_matrix4u16_determinant_get(const BMatrix4u16 *matrix) {
  uint64 top_01;
  uint64 top_02;
  uint64 top_03;
  uint64 top_12;
  uint64 top_13;
  uint64 top_23;
  uint64 bottom_01;
  uint64 bottom_02;
  uint64 bottom_03;
  uint64 bottom_12;
  uint64 bottom_13;
  uint64 bottom_23;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  top_01 = (((uint64)matrix->elements[0][0] * (uint64)matrix->elements[1][1]) - ((uint64)matrix->elements[0][1] * (uint64)matrix->elements[1][0]));
  top_02 = (((uint64)matrix->elements[0][0] * (uint64)matrix->elements[1][2]) - ((uint64)matrix->elements[0][2] * (uint64)matrix->elements[1][0]));
  top_03 = (((uint64)matrix->elements[0][0] * (uint64)matrix->elements[1][3]) - ((uint64)matrix->elements[0][3] * (uint64)matrix->elements[1][0]));
  top_12 = (((uint64)matrix->elements[0][1] * (uint64)matrix->elements[1][2]) - ((uint64)matrix->elements[0][2] * (uint64)matrix->elements[1][1]));
  top_13 = (((uint64)matrix->elements[0][1] * (uint64)matrix->elements[1][3]) - ((uint64)matrix->elements[0][3] * (uint64)matrix->elements[1][1]));
  top_23 = (((uint64)matrix->elements[0][2] * (uint64)matrix->elements[1][3]) - ((uint64)matrix->elements[0][3] * (uint64)matrix->elements[1][2]));

  bottom_01 = (((uint64)matrix->elements[2][0] * (uint64)matrix->elements[3][1]) - ((uint64)matrix->elements[2][1] * (uint64)matrix->elements[3][0]));
  bottom_02 = (((uint64)matrix->elements[2][0] * (uint64)matrix->elements[3][2]) - ((uint64)matrix->elements[2][2] * (uint64)matrix->elements[3][0]));
  bottom_03 = (((uint64)matrix->elements[2][0] * (uint64)matrix->elements[3][3]) - ((uint64)matrix->elements[2][3] * (uint64)matrix->elements[3][0]));
  bottom_12 = (((uint64)matrix->elements[2][1] * (uint64)matrix->elements[3][2]) - ((uint64)matrix->elements[2][2] * (uint64)matrix->elements[3][1]));
  bottom_13 = (((uint64)matrix->elements[2][1] * (uint64)matrix->elements[3][3]) - ((uint64)matrix->elements[2][3] * (uint64)matrix->elements[3][1]));
  bottom_23 = (((uint64)matrix->elements[2][2] * (uint64)matrix->elements[3][3]) - ((uint64)matrix->elements[2][3] * (uint64)matrix->elements[3][2]));

  return (uint16)((top_01 * bottom_23) - (top_02 * bottom_13) + (top_03 * bottom_12) + (top_12 * bottom_03) - (top_13 * bottom_02) +
                  (top_23 * bottom_01));
}

/*
Summary: apply BMatrix4u16 to a column vector.
Ownership: pointers are borrowed; out may alias vector.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4u16_vector_apply(const BMatrix4u16 *matrix, const BVector4u16 *vector, BVector4u16 *out) {
  BVector4u16 result;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && vector != NULL && out != NULL, "Matrix/vector pointers must not be NULL");

  result.x = (uint16)(((uint64)matrix->elements[0][0] * (uint64)vector->x) + ((uint64)matrix->elements[0][1] * (uint64)vector->y) +
                      ((uint64)matrix->elements[0][2] * (uint64)vector->z) + ((uint64)matrix->elements[0][3] * (uint64)vector->w));
  result.y = (uint16)(((uint64)matrix->elements[1][0] * (uint64)vector->x) + ((uint64)matrix->elements[1][1] * (uint64)vector->y) +
                      ((uint64)matrix->elements[1][2] * (uint64)vector->z) + ((uint64)matrix->elements[1][3] * (uint64)vector->w));
  result.z = (uint16)(((uint64)matrix->elements[2][0] * (uint64)vector->x) + ((uint64)matrix->elements[2][1] * (uint64)vector->y) +
                      ((uint64)matrix->elements[2][2] * (uint64)vector->z) + ((uint64)matrix->elements[2][3] * (uint64)vector->w));
  result.w = (uint16)(((uint64)matrix->elements[3][0] * (uint64)vector->x) + ((uint64)matrix->elements[3][1] * (uint64)vector->y) +
                      ((uint64)matrix->elements[3][2] * (uint64)vector->z) + ((uint64)matrix->elements[3][3] * (uint64)vector->w));

  *out = result;
}

/*
Summary: construct the zero BMatrix4u32.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4u32_zero_make(BMatrix4u32 *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 0;
  out->elements[0][1] = 0;
  out->elements[0][2] = 0;
  out->elements[0][3] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 0;
  out->elements[1][2] = 0;
  out->elements[1][3] = 0;
  out->elements[2][0] = 0;
  out->elements[2][1] = 0;
  out->elements[2][2] = 0;
  out->elements[2][3] = 0;
  out->elements[3][0] = 0;
  out->elements[3][1] = 0;
  out->elements[3][2] = 0;
  out->elements[3][3] = 0;
}

/*
Summary: construct the identity BMatrix4u32.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4u32_identity_make(BMatrix4u32 *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 1;
  out->elements[0][1] = 0;
  out->elements[0][2] = 0;
  out->elements[0][3] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 1;
  out->elements[1][2] = 0;
  out->elements[1][3] = 0;
  out->elements[2][0] = 0;
  out->elements[2][1] = 0;
  out->elements[2][2] = 1;
  out->elements[2][3] = 0;
  out->elements[3][0] = 0;
  out->elements[3][1] = 0;
  out->elements[3][2] = 0;
  out->elements[3][3] = 1;
}

/*
Summary: add BMatrix4u32 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4u32_add(const BMatrix4u32 *a, const BMatrix4u32 *b, BMatrix4u32 *out) {
  BMatrix4u32 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (uint32)((uint64)a->elements[0][0] + (uint64)b->elements[0][0]);
  result.elements[0][1] = (uint32)((uint64)a->elements[0][1] + (uint64)b->elements[0][1]);
  result.elements[0][2] = (uint32)((uint64)a->elements[0][2] + (uint64)b->elements[0][2]);
  result.elements[0][3] = (uint32)((uint64)a->elements[0][3] + (uint64)b->elements[0][3]);
  result.elements[1][0] = (uint32)((uint64)a->elements[1][0] + (uint64)b->elements[1][0]);
  result.elements[1][1] = (uint32)((uint64)a->elements[1][1] + (uint64)b->elements[1][1]);
  result.elements[1][2] = (uint32)((uint64)a->elements[1][2] + (uint64)b->elements[1][2]);
  result.elements[1][3] = (uint32)((uint64)a->elements[1][3] + (uint64)b->elements[1][3]);
  result.elements[2][0] = (uint32)((uint64)a->elements[2][0] + (uint64)b->elements[2][0]);
  result.elements[2][1] = (uint32)((uint64)a->elements[2][1] + (uint64)b->elements[2][1]);
  result.elements[2][2] = (uint32)((uint64)a->elements[2][2] + (uint64)b->elements[2][2]);
  result.elements[2][3] = (uint32)((uint64)a->elements[2][3] + (uint64)b->elements[2][3]);
  result.elements[3][0] = (uint32)((uint64)a->elements[3][0] + (uint64)b->elements[3][0]);
  result.elements[3][1] = (uint32)((uint64)a->elements[3][1] + (uint64)b->elements[3][1]);
  result.elements[3][2] = (uint32)((uint64)a->elements[3][2] + (uint64)b->elements[3][2]);
  result.elements[3][3] = (uint32)((uint64)a->elements[3][3] + (uint64)b->elements[3][3]);

  *out = result;
}

/*
Summary: subtract BMatrix4u32 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4u32_subtract(const BMatrix4u32 *a, const BMatrix4u32 *b, BMatrix4u32 *out) {
  BMatrix4u32 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (uint32)((uint64)a->elements[0][0] - (uint64)b->elements[0][0]);
  result.elements[0][1] = (uint32)((uint64)a->elements[0][1] - (uint64)b->elements[0][1]);
  result.elements[0][2] = (uint32)((uint64)a->elements[0][2] - (uint64)b->elements[0][2]);
  result.elements[0][3] = (uint32)((uint64)a->elements[0][3] - (uint64)b->elements[0][3]);
  result.elements[1][0] = (uint32)((uint64)a->elements[1][0] - (uint64)b->elements[1][0]);
  result.elements[1][1] = (uint32)((uint64)a->elements[1][1] - (uint64)b->elements[1][1]);
  result.elements[1][2] = (uint32)((uint64)a->elements[1][2] - (uint64)b->elements[1][2]);
  result.elements[1][3] = (uint32)((uint64)a->elements[1][3] - (uint64)b->elements[1][3]);
  result.elements[2][0] = (uint32)((uint64)a->elements[2][0] - (uint64)b->elements[2][0]);
  result.elements[2][1] = (uint32)((uint64)a->elements[2][1] - (uint64)b->elements[2][1]);
  result.elements[2][2] = (uint32)((uint64)a->elements[2][2] - (uint64)b->elements[2][2]);
  result.elements[2][3] = (uint32)((uint64)a->elements[2][3] - (uint64)b->elements[2][3]);
  result.elements[3][0] = (uint32)((uint64)a->elements[3][0] - (uint64)b->elements[3][0]);
  result.elements[3][1] = (uint32)((uint64)a->elements[3][1] - (uint64)b->elements[3][1]);
  result.elements[3][2] = (uint32)((uint64)a->elements[3][2] - (uint64)b->elements[3][2]);
  result.elements[3][3] = (uint32)((uint64)a->elements[3][3] - (uint64)b->elements[3][3]);

  *out = result;
}

/*
Summary: multiply scalar BMatrix4u32 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4u32_multiply_scalar(const BMatrix4u32 *a, uint32 scalar, BMatrix4u32 *out) {
  BMatrix4u32 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = (uint32)((uint64)a->elements[0][0] * (uint64)scalar);
  result.elements[0][1] = (uint32)((uint64)a->elements[0][1] * (uint64)scalar);
  result.elements[0][2] = (uint32)((uint64)a->elements[0][2] * (uint64)scalar);
  result.elements[0][3] = (uint32)((uint64)a->elements[0][3] * (uint64)scalar);
  result.elements[1][0] = (uint32)((uint64)a->elements[1][0] * (uint64)scalar);
  result.elements[1][1] = (uint32)((uint64)a->elements[1][1] * (uint64)scalar);
  result.elements[1][2] = (uint32)((uint64)a->elements[1][2] * (uint64)scalar);
  result.elements[1][3] = (uint32)((uint64)a->elements[1][3] * (uint64)scalar);
  result.elements[2][0] = (uint32)((uint64)a->elements[2][0] * (uint64)scalar);
  result.elements[2][1] = (uint32)((uint64)a->elements[2][1] * (uint64)scalar);
  result.elements[2][2] = (uint32)((uint64)a->elements[2][2] * (uint64)scalar);
  result.elements[2][3] = (uint32)((uint64)a->elements[2][3] * (uint64)scalar);
  result.elements[3][0] = (uint32)((uint64)a->elements[3][0] * (uint64)scalar);
  result.elements[3][1] = (uint32)((uint64)a->elements[3][1] * (uint64)scalar);
  result.elements[3][2] = (uint32)((uint64)a->elements[3][2] * (uint64)scalar);
  result.elements[3][3] = (uint32)((uint64)a->elements[3][3] * (uint64)scalar);

  *out = result;
}

/*
Summary: multiply BMatrix4u32 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4u32_multiply(const BMatrix4u32 *a, const BMatrix4u32 *b, BMatrix4u32 *out) {
  BMatrix4u32 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (uint32)(((uint64)a->elements[0][0] * (uint64)b->elements[0][0]) + ((uint64)a->elements[0][1] * (uint64)b->elements[1][0]) +
                                   ((uint64)a->elements[0][2] * (uint64)b->elements[2][0]) + ((uint64)a->elements[0][3] * (uint64)b->elements[3][0]));
  result.elements[0][1] = (uint32)(((uint64)a->elements[0][0] * (uint64)b->elements[0][1]) + ((uint64)a->elements[0][1] * (uint64)b->elements[1][1]) +
                                   ((uint64)a->elements[0][2] * (uint64)b->elements[2][1]) + ((uint64)a->elements[0][3] * (uint64)b->elements[3][1]));
  result.elements[0][2] = (uint32)(((uint64)a->elements[0][0] * (uint64)b->elements[0][2]) + ((uint64)a->elements[0][1] * (uint64)b->elements[1][2]) +
                                   ((uint64)a->elements[0][2] * (uint64)b->elements[2][2]) + ((uint64)a->elements[0][3] * (uint64)b->elements[3][2]));
  result.elements[0][3] = (uint32)(((uint64)a->elements[0][0] * (uint64)b->elements[0][3]) + ((uint64)a->elements[0][1] * (uint64)b->elements[1][3]) +
                                   ((uint64)a->elements[0][2] * (uint64)b->elements[2][3]) + ((uint64)a->elements[0][3] * (uint64)b->elements[3][3]));
  result.elements[1][0] = (uint32)(((uint64)a->elements[1][0] * (uint64)b->elements[0][0]) + ((uint64)a->elements[1][1] * (uint64)b->elements[1][0]) +
                                   ((uint64)a->elements[1][2] * (uint64)b->elements[2][0]) + ((uint64)a->elements[1][3] * (uint64)b->elements[3][0]));
  result.elements[1][1] = (uint32)(((uint64)a->elements[1][0] * (uint64)b->elements[0][1]) + ((uint64)a->elements[1][1] * (uint64)b->elements[1][1]) +
                                   ((uint64)a->elements[1][2] * (uint64)b->elements[2][1]) + ((uint64)a->elements[1][3] * (uint64)b->elements[3][1]));
  result.elements[1][2] = (uint32)(((uint64)a->elements[1][0] * (uint64)b->elements[0][2]) + ((uint64)a->elements[1][1] * (uint64)b->elements[1][2]) +
                                   ((uint64)a->elements[1][2] * (uint64)b->elements[2][2]) + ((uint64)a->elements[1][3] * (uint64)b->elements[3][2]));
  result.elements[1][3] = (uint32)(((uint64)a->elements[1][0] * (uint64)b->elements[0][3]) + ((uint64)a->elements[1][1] * (uint64)b->elements[1][3]) +
                                   ((uint64)a->elements[1][2] * (uint64)b->elements[2][3]) + ((uint64)a->elements[1][3] * (uint64)b->elements[3][3]));
  result.elements[2][0] = (uint32)(((uint64)a->elements[2][0] * (uint64)b->elements[0][0]) + ((uint64)a->elements[2][1] * (uint64)b->elements[1][0]) +
                                   ((uint64)a->elements[2][2] * (uint64)b->elements[2][0]) + ((uint64)a->elements[2][3] * (uint64)b->elements[3][0]));
  result.elements[2][1] = (uint32)(((uint64)a->elements[2][0] * (uint64)b->elements[0][1]) + ((uint64)a->elements[2][1] * (uint64)b->elements[1][1]) +
                                   ((uint64)a->elements[2][2] * (uint64)b->elements[2][1]) + ((uint64)a->elements[2][3] * (uint64)b->elements[3][1]));
  result.elements[2][2] = (uint32)(((uint64)a->elements[2][0] * (uint64)b->elements[0][2]) + ((uint64)a->elements[2][1] * (uint64)b->elements[1][2]) +
                                   ((uint64)a->elements[2][2] * (uint64)b->elements[2][2]) + ((uint64)a->elements[2][3] * (uint64)b->elements[3][2]));
  result.elements[2][3] = (uint32)(((uint64)a->elements[2][0] * (uint64)b->elements[0][3]) + ((uint64)a->elements[2][1] * (uint64)b->elements[1][3]) +
                                   ((uint64)a->elements[2][2] * (uint64)b->elements[2][3]) + ((uint64)a->elements[2][3] * (uint64)b->elements[3][3]));
  result.elements[3][0] = (uint32)(((uint64)a->elements[3][0] * (uint64)b->elements[0][0]) + ((uint64)a->elements[3][1] * (uint64)b->elements[1][0]) +
                                   ((uint64)a->elements[3][2] * (uint64)b->elements[2][0]) + ((uint64)a->elements[3][3] * (uint64)b->elements[3][0]));
  result.elements[3][1] = (uint32)(((uint64)a->elements[3][0] * (uint64)b->elements[0][1]) + ((uint64)a->elements[3][1] * (uint64)b->elements[1][1]) +
                                   ((uint64)a->elements[3][2] * (uint64)b->elements[2][1]) + ((uint64)a->elements[3][3] * (uint64)b->elements[3][1]));
  result.elements[3][2] = (uint32)(((uint64)a->elements[3][0] * (uint64)b->elements[0][2]) + ((uint64)a->elements[3][1] * (uint64)b->elements[1][2]) +
                                   ((uint64)a->elements[3][2] * (uint64)b->elements[2][2]) + ((uint64)a->elements[3][3] * (uint64)b->elements[3][2]));
  result.elements[3][3] = (uint32)(((uint64)a->elements[3][0] * (uint64)b->elements[0][3]) + ((uint64)a->elements[3][1] * (uint64)b->elements[1][3]) +
                                   ((uint64)a->elements[3][2] * (uint64)b->elements[2][3]) + ((uint64)a->elements[3][3] * (uint64)b->elements[3][3]));

  *out = result;
}

/*
Summary: transpose BMatrix4u32 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4u32_transpose(const BMatrix4u32 *a, BMatrix4u32 *out) {
  BMatrix4u32 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = (uint32)(a->elements[0][0]);
  result.elements[0][1] = (uint32)(a->elements[1][0]);
  result.elements[0][2] = (uint32)(a->elements[2][0]);
  result.elements[0][3] = (uint32)(a->elements[3][0]);
  result.elements[1][0] = (uint32)(a->elements[0][1]);
  result.elements[1][1] = (uint32)(a->elements[1][1]);
  result.elements[1][2] = (uint32)(a->elements[2][1]);
  result.elements[1][3] = (uint32)(a->elements[3][1]);
  result.elements[2][0] = (uint32)(a->elements[0][2]);
  result.elements[2][1] = (uint32)(a->elements[1][2]);
  result.elements[2][2] = (uint32)(a->elements[2][2]);
  result.elements[2][3] = (uint32)(a->elements[3][2]);
  result.elements[3][0] = (uint32)(a->elements[0][3]);
  result.elements[3][1] = (uint32)(a->elements[1][3]);
  result.elements[3][2] = (uint32)(a->elements[2][3]);
  result.elements[3][3] = (uint32)(a->elements[3][3]);

  *out = result;
}

/*
Summary: get the trace of BMatrix4u32.
Returns: sum of the diagonal.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED uint32 blaze_matrix4u32_trace_get(const BMatrix4u32 *matrix) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  return (uint32)((uint64)matrix->elements[0][0] + (uint64)matrix->elements[1][1] + (uint64)matrix->elements[2][2] + (uint64)matrix->elements[3][3]);
}

/*
Summary: get the algebraic determinant of BMatrix4u32.
Returns: determinant in the component arithmetic.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED uint32 blaze_matrix4u32_determinant_get(const BMatrix4u32 *matrix) {
  uint64 top_01;
  uint64 top_02;
  uint64 top_03;
  uint64 top_12;
  uint64 top_13;
  uint64 top_23;
  uint64 bottom_01;
  uint64 bottom_02;
  uint64 bottom_03;
  uint64 bottom_12;
  uint64 bottom_13;
  uint64 bottom_23;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  top_01 = (((uint64)matrix->elements[0][0] * (uint64)matrix->elements[1][1]) - ((uint64)matrix->elements[0][1] * (uint64)matrix->elements[1][0]));
  top_02 = (((uint64)matrix->elements[0][0] * (uint64)matrix->elements[1][2]) - ((uint64)matrix->elements[0][2] * (uint64)matrix->elements[1][0]));
  top_03 = (((uint64)matrix->elements[0][0] * (uint64)matrix->elements[1][3]) - ((uint64)matrix->elements[0][3] * (uint64)matrix->elements[1][0]));
  top_12 = (((uint64)matrix->elements[0][1] * (uint64)matrix->elements[1][2]) - ((uint64)matrix->elements[0][2] * (uint64)matrix->elements[1][1]));
  top_13 = (((uint64)matrix->elements[0][1] * (uint64)matrix->elements[1][3]) - ((uint64)matrix->elements[0][3] * (uint64)matrix->elements[1][1]));
  top_23 = (((uint64)matrix->elements[0][2] * (uint64)matrix->elements[1][3]) - ((uint64)matrix->elements[0][3] * (uint64)matrix->elements[1][2]));

  bottom_01 = (((uint64)matrix->elements[2][0] * (uint64)matrix->elements[3][1]) - ((uint64)matrix->elements[2][1] * (uint64)matrix->elements[3][0]));
  bottom_02 = (((uint64)matrix->elements[2][0] * (uint64)matrix->elements[3][2]) - ((uint64)matrix->elements[2][2] * (uint64)matrix->elements[3][0]));
  bottom_03 = (((uint64)matrix->elements[2][0] * (uint64)matrix->elements[3][3]) - ((uint64)matrix->elements[2][3] * (uint64)matrix->elements[3][0]));
  bottom_12 = (((uint64)matrix->elements[2][1] * (uint64)matrix->elements[3][2]) - ((uint64)matrix->elements[2][2] * (uint64)matrix->elements[3][1]));
  bottom_13 = (((uint64)matrix->elements[2][1] * (uint64)matrix->elements[3][3]) - ((uint64)matrix->elements[2][3] * (uint64)matrix->elements[3][1]));
  bottom_23 = (((uint64)matrix->elements[2][2] * (uint64)matrix->elements[3][3]) - ((uint64)matrix->elements[2][3] * (uint64)matrix->elements[3][2]));

  return (uint32)((top_01 * bottom_23) - (top_02 * bottom_13) + (top_03 * bottom_12) + (top_12 * bottom_03) - (top_13 * bottom_02) +
                  (top_23 * bottom_01));
}

/*
Summary: apply BMatrix4u32 to a column vector.
Ownership: pointers are borrowed; out may alias vector.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4u32_vector_apply(const BMatrix4u32 *matrix, const BVector4u32 *vector, BVector4u32 *out) {
  BVector4u32 result;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && vector != NULL && out != NULL, "Matrix/vector pointers must not be NULL");

  result.x = (uint32)(((uint64)matrix->elements[0][0] * (uint64)vector->x) + ((uint64)matrix->elements[0][1] * (uint64)vector->y) +
                      ((uint64)matrix->elements[0][2] * (uint64)vector->z) + ((uint64)matrix->elements[0][3] * (uint64)vector->w));
  result.y = (uint32)(((uint64)matrix->elements[1][0] * (uint64)vector->x) + ((uint64)matrix->elements[1][1] * (uint64)vector->y) +
                      ((uint64)matrix->elements[1][2] * (uint64)vector->z) + ((uint64)matrix->elements[1][3] * (uint64)vector->w));
  result.z = (uint32)(((uint64)matrix->elements[2][0] * (uint64)vector->x) + ((uint64)matrix->elements[2][1] * (uint64)vector->y) +
                      ((uint64)matrix->elements[2][2] * (uint64)vector->z) + ((uint64)matrix->elements[2][3] * (uint64)vector->w));
  result.w = (uint32)(((uint64)matrix->elements[3][0] * (uint64)vector->x) + ((uint64)matrix->elements[3][1] * (uint64)vector->y) +
                      ((uint64)matrix->elements[3][2] * (uint64)vector->z) + ((uint64)matrix->elements[3][3] * (uint64)vector->w));

  *out = result;
}

/*
Summary: construct the zero BMatrix4u64.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4u64_zero_make(BMatrix4u64 *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 0;
  out->elements[0][1] = 0;
  out->elements[0][2] = 0;
  out->elements[0][3] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 0;
  out->elements[1][2] = 0;
  out->elements[1][3] = 0;
  out->elements[2][0] = 0;
  out->elements[2][1] = 0;
  out->elements[2][2] = 0;
  out->elements[2][3] = 0;
  out->elements[3][0] = 0;
  out->elements[3][1] = 0;
  out->elements[3][2] = 0;
  out->elements[3][3] = 0;
}

/*
Summary: construct the identity BMatrix4u64.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4u64_identity_make(BMatrix4u64 *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix output must not be NULL");

  out->elements[0][0] = 1;
  out->elements[0][1] = 0;
  out->elements[0][2] = 0;
  out->elements[0][3] = 0;
  out->elements[1][0] = 0;
  out->elements[1][1] = 1;
  out->elements[1][2] = 0;
  out->elements[1][3] = 0;
  out->elements[2][0] = 0;
  out->elements[2][1] = 0;
  out->elements[2][2] = 1;
  out->elements[2][3] = 0;
  out->elements[3][0] = 0;
  out->elements[3][1] = 0;
  out->elements[3][2] = 0;
  out->elements[3][3] = 1;
}

/*
Summary: add BMatrix4u64 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4u64_add(const BMatrix4u64 *a, const BMatrix4u64 *b, BMatrix4u64 *out) {
  BMatrix4u64 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = ((uint64)a->elements[0][0] + (uint64)b->elements[0][0]);
  result.elements[0][1] = ((uint64)a->elements[0][1] + (uint64)b->elements[0][1]);
  result.elements[0][2] = ((uint64)a->elements[0][2] + (uint64)b->elements[0][2]);
  result.elements[0][3] = ((uint64)a->elements[0][3] + (uint64)b->elements[0][3]);
  result.elements[1][0] = ((uint64)a->elements[1][0] + (uint64)b->elements[1][0]);
  result.elements[1][1] = ((uint64)a->elements[1][1] + (uint64)b->elements[1][1]);
  result.elements[1][2] = ((uint64)a->elements[1][2] + (uint64)b->elements[1][2]);
  result.elements[1][3] = ((uint64)a->elements[1][3] + (uint64)b->elements[1][3]);
  result.elements[2][0] = ((uint64)a->elements[2][0] + (uint64)b->elements[2][0]);
  result.elements[2][1] = ((uint64)a->elements[2][1] + (uint64)b->elements[2][1]);
  result.elements[2][2] = ((uint64)a->elements[2][2] + (uint64)b->elements[2][2]);
  result.elements[2][3] = ((uint64)a->elements[2][3] + (uint64)b->elements[2][3]);
  result.elements[3][0] = ((uint64)a->elements[3][0] + (uint64)b->elements[3][0]);
  result.elements[3][1] = ((uint64)a->elements[3][1] + (uint64)b->elements[3][1]);
  result.elements[3][2] = ((uint64)a->elements[3][2] + (uint64)b->elements[3][2]);
  result.elements[3][3] = ((uint64)a->elements[3][3] + (uint64)b->elements[3][3]);

  *out = result;
}

/*
Summary: subtract BMatrix4u64 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4u64_subtract(const BMatrix4u64 *a, const BMatrix4u64 *b, BMatrix4u64 *out) {
  BMatrix4u64 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = ((uint64)a->elements[0][0] - (uint64)b->elements[0][0]);
  result.elements[0][1] = ((uint64)a->elements[0][1] - (uint64)b->elements[0][1]);
  result.elements[0][2] = ((uint64)a->elements[0][2] - (uint64)b->elements[0][2]);
  result.elements[0][3] = ((uint64)a->elements[0][3] - (uint64)b->elements[0][3]);
  result.elements[1][0] = ((uint64)a->elements[1][0] - (uint64)b->elements[1][0]);
  result.elements[1][1] = ((uint64)a->elements[1][1] - (uint64)b->elements[1][1]);
  result.elements[1][2] = ((uint64)a->elements[1][2] - (uint64)b->elements[1][2]);
  result.elements[1][3] = ((uint64)a->elements[1][3] - (uint64)b->elements[1][3]);
  result.elements[2][0] = ((uint64)a->elements[2][0] - (uint64)b->elements[2][0]);
  result.elements[2][1] = ((uint64)a->elements[2][1] - (uint64)b->elements[2][1]);
  result.elements[2][2] = ((uint64)a->elements[2][2] - (uint64)b->elements[2][2]);
  result.elements[2][3] = ((uint64)a->elements[2][3] - (uint64)b->elements[2][3]);
  result.elements[3][0] = ((uint64)a->elements[3][0] - (uint64)b->elements[3][0]);
  result.elements[3][1] = ((uint64)a->elements[3][1] - (uint64)b->elements[3][1]);
  result.elements[3][2] = ((uint64)a->elements[3][2] - (uint64)b->elements[3][2]);
  result.elements[3][3] = ((uint64)a->elements[3][3] - (uint64)b->elements[3][3]);

  *out = result;
}

/*
Summary: multiply scalar BMatrix4u64 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4u64_multiply_scalar(const BMatrix4u64 *a, uint64 scalar, BMatrix4u64 *out) {
  BMatrix4u64 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = ((uint64)a->elements[0][0] * scalar);
  result.elements[0][1] = ((uint64)a->elements[0][1] * scalar);
  result.elements[0][2] = ((uint64)a->elements[0][2] * scalar);
  result.elements[0][3] = ((uint64)a->elements[0][3] * scalar);
  result.elements[1][0] = ((uint64)a->elements[1][0] * scalar);
  result.elements[1][1] = ((uint64)a->elements[1][1] * scalar);
  result.elements[1][2] = ((uint64)a->elements[1][2] * scalar);
  result.elements[1][3] = ((uint64)a->elements[1][3] * scalar);
  result.elements[2][0] = ((uint64)a->elements[2][0] * scalar);
  result.elements[2][1] = ((uint64)a->elements[2][1] * scalar);
  result.elements[2][2] = ((uint64)a->elements[2][2] * scalar);
  result.elements[2][3] = ((uint64)a->elements[2][3] * scalar);
  result.elements[3][0] = ((uint64)a->elements[3][0] * scalar);
  result.elements[3][1] = ((uint64)a->elements[3][1] * scalar);
  result.elements[3][2] = ((uint64)a->elements[3][2] * scalar);
  result.elements[3][3] = ((uint64)a->elements[3][3] * scalar);

  *out = result;
}

/*
Summary: multiply BMatrix4u64 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4u64_multiply(const BMatrix4u64 *a, const BMatrix4u64 *b, BMatrix4u64 *out) {
  BMatrix4u64 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(b != NULL, "Matrix operand must not be NULL");

  result.elements[0][0] = (((uint64)a->elements[0][0] * (uint64)b->elements[0][0]) + ((uint64)a->elements[0][1] * (uint64)b->elements[1][0]) +
                           ((uint64)a->elements[0][2] * (uint64)b->elements[2][0]) + ((uint64)a->elements[0][3] * (uint64)b->elements[3][0]));
  result.elements[0][1] = (((uint64)a->elements[0][0] * (uint64)b->elements[0][1]) + ((uint64)a->elements[0][1] * (uint64)b->elements[1][1]) +
                           ((uint64)a->elements[0][2] * (uint64)b->elements[2][1]) + ((uint64)a->elements[0][3] * (uint64)b->elements[3][1]));
  result.elements[0][2] = (((uint64)a->elements[0][0] * (uint64)b->elements[0][2]) + ((uint64)a->elements[0][1] * (uint64)b->elements[1][2]) +
                           ((uint64)a->elements[0][2] * (uint64)b->elements[2][2]) + ((uint64)a->elements[0][3] * (uint64)b->elements[3][2]));
  result.elements[0][3] = (((uint64)a->elements[0][0] * (uint64)b->elements[0][3]) + ((uint64)a->elements[0][1] * (uint64)b->elements[1][3]) +
                           ((uint64)a->elements[0][2] * (uint64)b->elements[2][3]) + ((uint64)a->elements[0][3] * (uint64)b->elements[3][3]));
  result.elements[1][0] = (((uint64)a->elements[1][0] * (uint64)b->elements[0][0]) + ((uint64)a->elements[1][1] * (uint64)b->elements[1][0]) +
                           ((uint64)a->elements[1][2] * (uint64)b->elements[2][0]) + ((uint64)a->elements[1][3] * (uint64)b->elements[3][0]));
  result.elements[1][1] = (((uint64)a->elements[1][0] * (uint64)b->elements[0][1]) + ((uint64)a->elements[1][1] * (uint64)b->elements[1][1]) +
                           ((uint64)a->elements[1][2] * (uint64)b->elements[2][1]) + ((uint64)a->elements[1][3] * (uint64)b->elements[3][1]));
  result.elements[1][2] = (((uint64)a->elements[1][0] * (uint64)b->elements[0][2]) + ((uint64)a->elements[1][1] * (uint64)b->elements[1][2]) +
                           ((uint64)a->elements[1][2] * (uint64)b->elements[2][2]) + ((uint64)a->elements[1][3] * (uint64)b->elements[3][2]));
  result.elements[1][3] = (((uint64)a->elements[1][0] * (uint64)b->elements[0][3]) + ((uint64)a->elements[1][1] * (uint64)b->elements[1][3]) +
                           ((uint64)a->elements[1][2] * (uint64)b->elements[2][3]) + ((uint64)a->elements[1][3] * (uint64)b->elements[3][3]));
  result.elements[2][0] = (((uint64)a->elements[2][0] * (uint64)b->elements[0][0]) + ((uint64)a->elements[2][1] * (uint64)b->elements[1][0]) +
                           ((uint64)a->elements[2][2] * (uint64)b->elements[2][0]) + ((uint64)a->elements[2][3] * (uint64)b->elements[3][0]));
  result.elements[2][1] = (((uint64)a->elements[2][0] * (uint64)b->elements[0][1]) + ((uint64)a->elements[2][1] * (uint64)b->elements[1][1]) +
                           ((uint64)a->elements[2][2] * (uint64)b->elements[2][1]) + ((uint64)a->elements[2][3] * (uint64)b->elements[3][1]));
  result.elements[2][2] = (((uint64)a->elements[2][0] * (uint64)b->elements[0][2]) + ((uint64)a->elements[2][1] * (uint64)b->elements[1][2]) +
                           ((uint64)a->elements[2][2] * (uint64)b->elements[2][2]) + ((uint64)a->elements[2][3] * (uint64)b->elements[3][2]));
  result.elements[2][3] = (((uint64)a->elements[2][0] * (uint64)b->elements[0][3]) + ((uint64)a->elements[2][1] * (uint64)b->elements[1][3]) +
                           ((uint64)a->elements[2][2] * (uint64)b->elements[2][3]) + ((uint64)a->elements[2][3] * (uint64)b->elements[3][3]));
  result.elements[3][0] = (((uint64)a->elements[3][0] * (uint64)b->elements[0][0]) + ((uint64)a->elements[3][1] * (uint64)b->elements[1][0]) +
                           ((uint64)a->elements[3][2] * (uint64)b->elements[2][0]) + ((uint64)a->elements[3][3] * (uint64)b->elements[3][0]));
  result.elements[3][1] = (((uint64)a->elements[3][0] * (uint64)b->elements[0][1]) + ((uint64)a->elements[3][1] * (uint64)b->elements[1][1]) +
                           ((uint64)a->elements[3][2] * (uint64)b->elements[2][1]) + ((uint64)a->elements[3][3] * (uint64)b->elements[3][1]));
  result.elements[3][2] = (((uint64)a->elements[3][0] * (uint64)b->elements[0][2]) + ((uint64)a->elements[3][1] * (uint64)b->elements[1][2]) +
                           ((uint64)a->elements[3][2] * (uint64)b->elements[2][2]) + ((uint64)a->elements[3][3] * (uint64)b->elements[3][2]));
  result.elements[3][3] = (((uint64)a->elements[3][0] * (uint64)b->elements[0][3]) + ((uint64)a->elements[3][1] * (uint64)b->elements[1][3]) +
                           ((uint64)a->elements[3][2] * (uint64)b->elements[2][3]) + ((uint64)a->elements[3][3] * (uint64)b->elements[3][3]));

  *out = result;
}

/*
Summary: transpose BMatrix4u64 values.
Ownership: pointers are borrowed; out may alias either input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4u64_transpose(const BMatrix4u64 *a, BMatrix4u64 *out) {
  BMatrix4u64 result;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix pointers must not be NULL");

  result.elements[0][0] = (uint64)(a->elements[0][0]);
  result.elements[0][1] = (uint64)(a->elements[1][0]);
  result.elements[0][2] = (uint64)(a->elements[2][0]);
  result.elements[0][3] = (uint64)(a->elements[3][0]);
  result.elements[1][0] = (uint64)(a->elements[0][1]);
  result.elements[1][1] = (uint64)(a->elements[1][1]);
  result.elements[1][2] = (uint64)(a->elements[2][1]);
  result.elements[1][3] = (uint64)(a->elements[3][1]);
  result.elements[2][0] = (uint64)(a->elements[0][2]);
  result.elements[2][1] = (uint64)(a->elements[1][2]);
  result.elements[2][2] = (uint64)(a->elements[2][2]);
  result.elements[2][3] = (uint64)(a->elements[3][2]);
  result.elements[3][0] = (uint64)(a->elements[0][3]);
  result.elements[3][1] = (uint64)(a->elements[1][3]);
  result.elements[3][2] = (uint64)(a->elements[2][3]);
  result.elements[3][3] = (uint64)(a->elements[3][3]);

  *out = result;
}

/*
Summary: get the trace of BMatrix4u64.
Returns: sum of the diagonal.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED uint64 blaze_matrix4u64_trace_get(const BMatrix4u64 *matrix) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  return ((uint64)matrix->elements[0][0] + (uint64)matrix->elements[1][1] + (uint64)matrix->elements[2][2] + (uint64)matrix->elements[3][3]);
}

/*
Summary: get the algebraic determinant of BMatrix4u64.
Returns: determinant in the component arithmetic.
Ownership: matrix is borrowed.
Errors: NULL matrix asserts.
*/
static NEXUS_MAYBE_UNUSED uint64 blaze_matrix4u64_determinant_get(const BMatrix4u64 *matrix) {
  uint64 top_01;
  uint64 top_02;
  uint64 top_03;
  uint64 top_12;
  uint64 top_13;
  uint64 top_23;
  uint64 bottom_01;
  uint64 bottom_02;
  uint64 bottom_03;
  uint64 bottom_12;
  uint64 bottom_13;
  uint64 bottom_23;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL, "Matrix must not be NULL");

  top_01 = ((matrix->elements[0][0] * matrix->elements[1][1]) - (matrix->elements[0][1] * matrix->elements[1][0]));
  top_02 = ((matrix->elements[0][0] * matrix->elements[1][2]) - (matrix->elements[0][2] * matrix->elements[1][0]));
  top_03 = ((matrix->elements[0][0] * matrix->elements[1][3]) - (matrix->elements[0][3] * matrix->elements[1][0]));
  top_12 = ((matrix->elements[0][1] * matrix->elements[1][2]) - (matrix->elements[0][2] * matrix->elements[1][1]));
  top_13 = ((matrix->elements[0][1] * matrix->elements[1][3]) - (matrix->elements[0][3] * matrix->elements[1][1]));
  top_23 = ((matrix->elements[0][2] * matrix->elements[1][3]) - (matrix->elements[0][3] * matrix->elements[1][2]));

  bottom_01 = ((matrix->elements[2][0] * matrix->elements[3][1]) - (matrix->elements[2][1] * matrix->elements[3][0]));
  bottom_02 = ((matrix->elements[2][0] * matrix->elements[3][2]) - (matrix->elements[2][2] * matrix->elements[3][0]));
  bottom_03 = ((matrix->elements[2][0] * matrix->elements[3][3]) - (matrix->elements[2][3] * matrix->elements[3][0]));
  bottom_12 = ((matrix->elements[2][1] * matrix->elements[3][2]) - (matrix->elements[2][2] * matrix->elements[3][1]));
  bottom_13 = ((matrix->elements[2][1] * matrix->elements[3][3]) - (matrix->elements[2][3] * matrix->elements[3][1]));
  bottom_23 = ((matrix->elements[2][2] * matrix->elements[3][3]) - (matrix->elements[2][3] * matrix->elements[3][2]));

  return ((top_01 * bottom_23) - (top_02 * bottom_13) + (top_03 * bottom_12) + (top_12 * bottom_03) - (top_13 * bottom_02) + (top_23 * bottom_01));
}

/*
Summary: apply BMatrix4u64 to a column vector.
Ownership: pointers are borrowed; out may alias vector.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrix4u64_vector_apply(const BMatrix4u64 *matrix, const BVector4u64 *vector, BVector4u64 *out) {
  BVector4u64 result;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && vector != NULL && out != NULL, "Matrix/vector pointers must not be NULL");

  result.x = (((uint64)matrix->elements[0][0] * (uint64)vector->x) + ((uint64)matrix->elements[0][1] * (uint64)vector->y) +
              ((uint64)matrix->elements[0][2] * (uint64)vector->z) + ((uint64)matrix->elements[0][3] * (uint64)vector->w));
  result.y = (((uint64)matrix->elements[1][0] * (uint64)vector->x) + ((uint64)matrix->elements[1][1] * (uint64)vector->y) +
              ((uint64)matrix->elements[1][2] * (uint64)vector->z) + ((uint64)matrix->elements[1][3] * (uint64)vector->w));
  result.z = (((uint64)matrix->elements[2][0] * (uint64)vector->x) + ((uint64)matrix->elements[2][1] * (uint64)vector->y) +
              ((uint64)matrix->elements[2][2] * (uint64)vector->z) + ((uint64)matrix->elements[2][3] * (uint64)vector->w));
  result.w = (((uint64)matrix->elements[3][0] * (uint64)vector->x) + ((uint64)matrix->elements[3][1] * (uint64)vector->y) +
              ((uint64)matrix->elements[3][2] * (uint64)vector->z) + ((uint64)matrix->elements[3][3] * (uint64)vector->w));

  *out = result;
}

/*
Summary: solve a BMatrix2f using partial pivoting.
Description: finite inputs only; output is committed only on success.
Returns: FALSE for singular, non-finite, or overflowing arithmetic.
Ownership: pointers are borrowed; output may alias input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED boolean blaze_matrix2f_solve(const BMatrix2f *matrix, const BVector2f *right, BVector2f *out) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  BVector2f64 fixed_right;
  BVector2f64 result;
#else
  BVector2f32 fixed_right;
  BVector2f32 result;
#endif

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && right != NULL && out != NULL, "Matrix solve pointers must not be NULL");

  fixed_right.x = right->x;
  fixed_right.y = right->y;
#if NEXUS_FLOAT_DOUBLE_PRECISION
  if (!blaze_matrix2f64_solve(matrix, &fixed_right, &result)) {
#else
  if (!blaze_matrix2f32_solve(matrix, &fixed_right, &result)) {
#endif
    return FALSE;
  }

  out->x = result.x;
  out->y = result.y;

  return TRUE;
}

/*
Summary: invert a BMatrix2f using partial pivoting.
Description: finite inputs only; output is committed only on success.
Returns: FALSE for singular, non-finite, or overflowing arithmetic.
Ownership: pointers are borrowed; output may alias input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED boolean blaze_matrix2f_invert(const BMatrix2f *matrix, BMatrix2f *out) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return blaze_matrix2f64_invert(matrix, out);
#else
  return blaze_matrix2f32_invert(matrix, out);
#endif
}

/*
Summary: solve a BMatrix3f using partial pivoting.
Description: finite inputs only; output is committed only on success.
Returns: FALSE for singular, non-finite, or overflowing arithmetic.
Ownership: pointers are borrowed; output may alias input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED boolean blaze_matrix3f_solve(const BMatrix3f *matrix, const BVector3f *right, BVector3f *out) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  BVector3f64 fixed_right;
  BVector3f64 result;
#else
  BVector3f32 fixed_right;
  BVector3f32 result;
#endif

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && right != NULL && out != NULL, "Matrix solve pointers must not be NULL");

  fixed_right.x = right->x;
  fixed_right.y = right->y;
  fixed_right.z = right->z;
#if NEXUS_FLOAT_DOUBLE_PRECISION
  if (!blaze_matrix3f64_solve(matrix, &fixed_right, &result)) {
#else
  if (!blaze_matrix3f32_solve(matrix, &fixed_right, &result)) {
#endif
    return FALSE;
  }

  out->x = result.x;
  out->y = result.y;
  out->z = result.z;

  return TRUE;
}

/*
Summary: invert a BMatrix3f using partial pivoting.
Description: finite inputs only; output is committed only on success.
Returns: FALSE for singular, non-finite, or overflowing arithmetic.
Ownership: pointers are borrowed; output may alias input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED boolean blaze_matrix3f_invert(const BMatrix3f *matrix, BMatrix3f *out) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return blaze_matrix3f64_invert(matrix, out);
#else
  return blaze_matrix3f32_invert(matrix, out);
#endif
}

/*
Summary: solve a BMatrix4f using partial pivoting.
Description: finite inputs only; output is committed only on success.
Returns: FALSE for singular, non-finite, or overflowing arithmetic.
Ownership: pointers are borrowed; output may alias input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED boolean blaze_matrix4f_solve(const BMatrix4f *matrix, const BVector4f *right, BVector4f *out) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  BVector4f64 fixed_right;
  BVector4f64 result;
#else
  BVector4f32 fixed_right;
  BVector4f32 result;
#endif

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && right != NULL && out != NULL, "Matrix solve pointers must not be NULL");

  fixed_right.x = right->x;
  fixed_right.y = right->y;
  fixed_right.z = right->z;
  fixed_right.w = right->w;
#if NEXUS_FLOAT_DOUBLE_PRECISION
  if (!blaze_matrix4f64_solve(matrix, &fixed_right, &result)) {
#else
  if (!blaze_matrix4f32_solve(matrix, &fixed_right, &result)) {
#endif
    return FALSE;
  }

  out->x = result.x;
  out->y = result.y;
  out->z = result.z;
  out->w = result.w;

  return TRUE;
}

/*
Summary: invert a BMatrix4f using partial pivoting.
Description: finite inputs only; output is committed only on success.
Returns: FALSE for singular, non-finite, or overflowing arithmetic.
Ownership: pointers are borrowed; output may alias input.
Errors: NULL pointers assert.
*/
static NEXUS_MAYBE_UNUSED boolean blaze_matrix4f_invert(const BMatrix4f *matrix, BMatrix4f *out) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return blaze_matrix4f64_invert(matrix, out);
#else
  return blaze_matrix4f32_invert(matrix, out);
#endif
}

/* -------------------------------------------------------------------------- */
/* QUATERNIONS                                                                */
/* -------------------------------------------------------------------------- */

/*
Summary: BQuaternion values with the selected component type.
*/
#define B_QUATERNION(component_type, label)                                                                                                          \
  typedef struct BQuaternion##label {                                                                                                                \
    component_type x;                                                                                                                                \
    component_type y;                                                                                                                                \
    component_type z;                                                                                                                                \
    component_type w;                                                                                                                                \
  } BQuaternion##label;

B_QUATERNION(f_real, f)
B_QUATERNION(real32, f32)
B_QUATERNION(real64, f64)

#undef B_QUATERNION

/*
Summary: Hamilton quaternions representing right-handed rotations.
Description:
  x/y/z are the imaginary components and w is real. multiply(a,b)
  applies b first. Rotation requires a unit quaternion; normalize first.
  Values own no resources. Axis-angle construction normalizes the axis
  and rejects zero/non-finite axes or angles without modifying output.
*/
/*
Summary: construct a BQuaternionf.
*/
static NEXUS_MAYBE_UNUSED BQuaternionf blaze_quaternionf_make(f_real x, f_real y, f_real z, f_real w) {
  BQuaternionf result;

  result.x = x;
  result.y = y;
  result.z = z;
  result.w = w;

  return result;
}

/*
Summary: construct the identity BQuaternionf.
*/
static NEXUS_MAYBE_UNUSED BQuaternionf blaze_quaternionf_identity_make(void) {
  return blaze_quaternionf_make(0, 0, 0, 1);
}

/*
Summary: conjugate BQuaternionf.
*/
static NEXUS_MAYBE_UNUSED BQuaternionf blaze_quaternionf_conjugate(BQuaternionf quaternion) {
  return blaze_quaternionf_make(-quaternion.x, -quaternion.y, -quaternion.z, quaternion.w);
}

/*
Summary: compute the dot product of BQuaternionf values.
*/
static NEXUS_MAYBE_UNUSED f_real blaze_quaternionf_dot(BQuaternionf a, BQuaternionf b) {
  return (a.x * b.x) + (a.y * b.y) + (a.z * b.z) + (a.w * b.w);
}

/*
Summary: compute the Hamilton product of BQuaternionf values.
*/
static NEXUS_MAYBE_UNUSED BQuaternionf blaze_quaternionf_multiply(BQuaternionf a, BQuaternionf b) {
  return blaze_quaternionf_make((a.w * b.x) + (a.x * b.w) + (a.y * b.z) - (a.z * b.y), (a.w * b.y) - (a.x * b.z) + (a.y * b.w) + (a.z * b.x),
                                (a.w * b.z) + (a.x * b.y) - (a.y * b.x) + (a.z * b.w), (a.w * b.w) - (a.x * b.x) - (a.y * b.y) - (a.z * b.z));
}

/*
Summary: normalize BQuaternionf without overflowing its length.
Returns: FALSE for zero/non-finite input, preserving out.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED boolean blaze_quaternionf_normalize(BQuaternionf quaternion, BQuaternionf *out) {
  BVector4f normalized;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Quaternion output must not be NULL");

  if (!blaze_vector4f_normalize(blaze_vector4f_make(quaternion.x, quaternion.y, quaternion.z, quaternion.w), &normalized)) {
    return FALSE;
  }

  *out = blaze_quaternionf_make(normalized.x, normalized.y, normalized.z, normalized.w);

  return TRUE;
}

/*
Summary: construct a BQuaternionf rotation from an axis and radians.
Returns: FALSE for invalid axis/angle, preserving out.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED boolean blaze_quaternionf_axis_angle_make(BVector3f axis, f_real angle, BQuaternionf *out) {
  BVector3f unit_axis;
  f_real    sine;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Quaternion output must not be NULL");

  if (!(angle >= -F_REAL_MAX && angle <= F_REAL_MAX) || !blaze_vector3f_normalize(axis, &unit_axis)) {
    return FALSE;
  }

  sine = blaze_numerics_sin(angle * 0.5F);
  *out = blaze_quaternionf_make(unit_axis.x * sine, unit_axis.y * sine, unit_axis.z * sine, blaze_numerics_cos(angle * 0.5F));

  return TRUE;
}

/*
Summary: rotate a vector by a unit BQuaternionf.
*/
static NEXUS_MAYBE_UNUSED BVector3f blaze_quaternionf_vector_apply(BQuaternionf quaternion, BVector3f vector) {
  BVector3f imaginary;
  BVector3f twice_cross;

  imaginary   = blaze_vector3f_make(quaternion.x, quaternion.y, quaternion.z);
  twice_cross = blaze_vector3f_multiply_scalar(blaze_vector3f_cross(imaginary, vector), (f_real)2);

  return blaze_vector3f_add(
      vector, blaze_vector3f_add(blaze_vector3f_multiply_scalar(twice_cross, quaternion.w), blaze_vector3f_cross(imaginary, twice_cross)));
}

/*
Summary: construct a BQuaternionf32.
*/
static NEXUS_MAYBE_UNUSED BQuaternionf32 blaze_quaternionf32_make(real32 x, real32 y, real32 z, real32 w) {
  BQuaternionf32 result;

  result.x = x;
  result.y = y;
  result.z = z;
  result.w = w;

  return result;
}

/*
Summary: construct the identity BQuaternionf32.
*/
static NEXUS_MAYBE_UNUSED BQuaternionf32 blaze_quaternionf32_identity_make(void) {
  return blaze_quaternionf32_make(0, 0, 0, 1);
}

/*
Summary: conjugate BQuaternionf32.
*/
static NEXUS_MAYBE_UNUSED BQuaternionf32 blaze_quaternionf32_conjugate(BQuaternionf32 quaternion) {
  return blaze_quaternionf32_make(-quaternion.x, -quaternion.y, -quaternion.z, quaternion.w);
}

/*
Summary: compute the dot product of BQuaternionf32 values.
*/
static NEXUS_MAYBE_UNUSED real32 blaze_quaternionf32_dot(BQuaternionf32 a, BQuaternionf32 b) {
  return (a.x * b.x) + (a.y * b.y) + (a.z * b.z) + (a.w * b.w);
}

/*
Summary: compute the Hamilton product of BQuaternionf32 values.
*/
static NEXUS_MAYBE_UNUSED BQuaternionf32 blaze_quaternionf32_multiply(BQuaternionf32 a, BQuaternionf32 b) {
  return blaze_quaternionf32_make((a.w * b.x) + (a.x * b.w) + (a.y * b.z) - (a.z * b.y), (a.w * b.y) - (a.x * b.z) + (a.y * b.w) + (a.z * b.x),
                                  (a.w * b.z) + (a.x * b.y) - (a.y * b.x) + (a.z * b.w), (a.w * b.w) - (a.x * b.x) - (a.y * b.y) - (a.z * b.z));
}

/*
Summary: normalize BQuaternionf32 without overflowing its length.
Returns: FALSE for zero/non-finite input, preserving out.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED boolean blaze_quaternionf32_normalize(BQuaternionf32 quaternion, BQuaternionf32 *out) {
  BVector4f32 normalized;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Quaternion output must not be NULL");

  if (!blaze_vector4f32_normalize(blaze_vector4f32_make(quaternion.x, quaternion.y, quaternion.z, quaternion.w), &normalized)) {
    return FALSE;
  }

  *out = blaze_quaternionf32_make(normalized.x, normalized.y, normalized.z, normalized.w);

  return TRUE;
}

/*
Summary: construct a BQuaternionf32 rotation from an axis and radians.
Returns: FALSE for invalid axis/angle, preserving out.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED boolean blaze_quaternionf32_axis_angle_make(BVector3f32 axis, real32 angle, BQuaternionf32 *out) {
  BVector3f32 unit_axis;
  real32      sine;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Quaternion output must not be NULL");

  if (!(angle >= -REAL32_MAX_VAL && angle <= REAL32_MAX_VAL) || !blaze_vector3f32_normalize(axis, &unit_axis)) {
    return FALSE;
  }

  sine = blaze_numerics_sinf32(angle * (real32)0.5);
  *out = blaze_quaternionf32_make(unit_axis.x * sine, unit_axis.y * sine, unit_axis.z * sine, blaze_numerics_cosf32(angle * (real32)0.5));

  return TRUE;
}

/*
Summary: rotate a vector by a unit BQuaternionf32.
*/
static NEXUS_MAYBE_UNUSED BVector3f32 blaze_quaternionf32_vector_apply(BQuaternionf32 quaternion, BVector3f32 vector) {
  BVector3f32 imaginary;
  BVector3f32 twice_cross;

  imaginary   = blaze_vector3f32_make(quaternion.x, quaternion.y, quaternion.z);
  twice_cross = blaze_vector3f32_multiply_scalar(blaze_vector3f32_cross(imaginary, vector), (real32)2);

  return blaze_vector3f32_add(
      vector, blaze_vector3f32_add(blaze_vector3f32_multiply_scalar(twice_cross, quaternion.w), blaze_vector3f32_cross(imaginary, twice_cross)));
}

/*
Summary: construct a BQuaternionf64.
*/
static NEXUS_MAYBE_UNUSED BQuaternionf64 blaze_quaternionf64_make(real64 x, real64 y, real64 z, real64 w) {
  BQuaternionf64 result;

  result.x = x;
  result.y = y;
  result.z = z;
  result.w = w;

  return result;
}

/*
Summary: construct the identity BQuaternionf64.
*/
static NEXUS_MAYBE_UNUSED BQuaternionf64 blaze_quaternionf64_identity_make(void) {
  return blaze_quaternionf64_make(0, 0, 0, 1);
}

/*
Summary: conjugate BQuaternionf64.
*/
static NEXUS_MAYBE_UNUSED BQuaternionf64 blaze_quaternionf64_conjugate(BQuaternionf64 quaternion) {
  return blaze_quaternionf64_make(-quaternion.x, -quaternion.y, -quaternion.z, quaternion.w);
}

/*
Summary: compute the dot product of BQuaternionf64 values.
*/
static NEXUS_MAYBE_UNUSED real64 blaze_quaternionf64_dot(BQuaternionf64 a, BQuaternionf64 b) {
  return (a.x * b.x) + (a.y * b.y) + (a.z * b.z) + (a.w * b.w);
}

/*
Summary: compute the Hamilton product of BQuaternionf64 values.
*/
static NEXUS_MAYBE_UNUSED BQuaternionf64 blaze_quaternionf64_multiply(BQuaternionf64 a, BQuaternionf64 b) {
  return blaze_quaternionf64_make((a.w * b.x) + (a.x * b.w) + (a.y * b.z) - (a.z * b.y), (a.w * b.y) - (a.x * b.z) + (a.y * b.w) + (a.z * b.x),
                                  (a.w * b.z) + (a.x * b.y) - (a.y * b.x) + (a.z * b.w), (a.w * b.w) - (a.x * b.x) - (a.y * b.y) - (a.z * b.z));
}

/*
Summary: normalize BQuaternionf64 without overflowing its length.
Returns: FALSE for zero/non-finite input, preserving out.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED boolean blaze_quaternionf64_normalize(BQuaternionf64 quaternion, BQuaternionf64 *out) {
  BVector4f64 normalized;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Quaternion output must not be NULL");

  if (!blaze_vector4f64_normalize(blaze_vector4f64_make(quaternion.x, quaternion.y, quaternion.z, quaternion.w), &normalized)) {
    return FALSE;
  }

  *out = blaze_quaternionf64_make(normalized.x, normalized.y, normalized.z, normalized.w);

  return TRUE;
}

/*
Summary: construct a BQuaternionf64 rotation from an axis and radians.
Returns: FALSE for invalid axis/angle, preserving out.
Ownership: out is borrowed.
Errors: NULL out asserts.
*/
static NEXUS_MAYBE_UNUSED boolean blaze_quaternionf64_axis_angle_make(BVector3f64 axis, real64 angle, BQuaternionf64 *out) {
  BVector3f64 unit_axis;
  real64      sine;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Quaternion output must not be NULL");

  if (!(angle >= -REAL64_MAX_VAL && angle <= REAL64_MAX_VAL) || !blaze_vector3f64_normalize(axis, &unit_axis)) {
    return FALSE;
  }

  sine = blaze_numerics_sinf64(angle * (real64)0.5);
  *out = blaze_quaternionf64_make(unit_axis.x * sine, unit_axis.y * sine, unit_axis.z * sine, blaze_numerics_cosf64(angle * (real64)0.5));

  return TRUE;
}

/*
Summary: rotate a vector by a unit BQuaternionf64.
*/
static NEXUS_MAYBE_UNUSED BVector3f64 blaze_quaternionf64_vector_apply(BQuaternionf64 quaternion, BVector3f64 vector) {
  BVector3f64 imaginary;
  BVector3f64 twice_cross;

  imaginary   = blaze_vector3f64_make(quaternion.x, quaternion.y, quaternion.z);
  twice_cross = blaze_vector3f64_multiply_scalar(blaze_vector3f64_cross(imaginary, vector), (real64)2);

  return blaze_vector3f64_add(
      vector, blaze_vector3f64_add(blaze_vector3f64_multiply_scalar(twice_cross, quaternion.w), blaze_vector3f64_cross(imaginary, twice_cross)));
}

/* -------------------------------------------------------------------------- */
/* POLYNOMIALS                                                                */
/* -------------------------------------------------------------------------- */

/*
Summary: dense polynomials with coefficients in ascending power order.
Description:
  coefficients[i] multiplies x^i. count is positive; constants have one
  coefficient. evaluate and derivative_evaluate use Horner recurrence.
  derivative_get writes max(count-1,1) coefficients; antiderivative_get
  writes count+1, with the supplied integration constant at index zero.
  Both permit exact in-place operation when output has sufficient capacity.
  Integral evaluation uses an allocation-free Horner antiderivative.
  All arithmetic uses the selected floating precision.
Ownership: every pointer is borrowed; no storage is retained or allocated.
Errors: NULL pointers or count == 0 assert.
Thread-safety: safe for independent outputs.
*/

/*
Summary: evaluate a polynomial with Horner recurrence.
Returns: the computed scalar.
Ownership: pointers are borrowed; coefficient transforms permit in-place use.
Errors: NULL pointers or zero count assert.
Complexity: O(count) time and O(1) additional storage.
*/
extern real32 blaze_polynomial_evaluatef32(const real32 *coefficients, uint32 count, real32 x);

/*
Summary: evaluate the first derivative without a coefficient buffer.
Returns: the computed scalar.
Ownership: pointers are borrowed; coefficient transforms permit in-place use.
Errors: NULL pointers or zero count assert.
Complexity: O(count) time and O(1) additional storage.
*/
extern real32 blaze_polynomial_derivative_evaluatef32(const real32 *coefficients, uint32 count, real32 x);

/*
Summary: differentiate polynomial coefficients.
Ownership: pointers are borrowed; coefficient transforms permit in-place use.
Errors: NULL pointers or zero count assert.
Complexity: O(count) time and O(1) additional storage.
*/
extern void blaze_polynomial_derivative_getf32(const real32 *coefficients, uint32 count, real32 *out);

/*
Summary: integrate polynomial coefficients.
Ownership: pointers are borrowed; coefficient transforms permit in-place use.
Errors: NULL pointers or zero count assert.
Complexity: O(count) time and O(1) additional storage.
*/
extern void blaze_polynomial_antiderivative_getf32(const real32 *coefficients, uint32 count, real32 constant, real32 *out);

/*
Summary: evaluate a polynomial definite integral.
Returns: the computed scalar.
Ownership: pointers are borrowed; coefficient transforms permit in-place use.
Errors: NULL pointers or zero count assert.
Complexity: O(count) time and O(1) additional storage.
*/
extern real32 blaze_polynomial_integral_betweenf32(const real32 *coefficients, uint32 count, real32 left, real32 right);

/*
Summary: evaluate a polynomial with Horner recurrence.
Returns: the computed scalar.
Ownership: pointers are borrowed; coefficient transforms permit in-place use.
Errors: NULL pointers or zero count assert.
Complexity: O(count) time and O(1) additional storage.
*/
extern real64 blaze_polynomial_evaluatef64(const real64 *coefficients, uint32 count, real64 x);

/*
Summary: evaluate the first derivative without a coefficient buffer.
Returns: the computed scalar.
Ownership: pointers are borrowed; coefficient transforms permit in-place use.
Errors: NULL pointers or zero count assert.
Complexity: O(count) time and O(1) additional storage.
*/
extern real64 blaze_polynomial_derivative_evaluatef64(const real64 *coefficients, uint32 count, real64 x);

/*
Summary: differentiate polynomial coefficients.
Ownership: pointers are borrowed; coefficient transforms permit in-place use.
Errors: NULL pointers or zero count assert.
Complexity: O(count) time and O(1) additional storage.
*/
extern void blaze_polynomial_derivative_getf64(const real64 *coefficients, uint32 count, real64 *out);

/*
Summary: integrate polynomial coefficients.
Ownership: pointers are borrowed; coefficient transforms permit in-place use.
Errors: NULL pointers or zero count assert.
Complexity: O(count) time and O(1) additional storage.
*/
extern void blaze_polynomial_antiderivative_getf64(const real64 *coefficients, uint32 count, real64 constant, real64 *out);

/*
Summary: evaluate a polynomial definite integral.
Returns: the computed scalar.
Ownership: pointers are borrowed; coefficient transforms permit in-place use.
Errors: NULL pointers or zero count assert.
Complexity: O(count) time and O(1) additional storage.
*/
extern real64 blaze_polynomial_integral_betweenf64(const real64 *coefficients, uint32 count, real64 left, real64 right);

/*
Summary: evaluate a polynomial with Horner recurrence.
Returns: the computed scalar.
Ownership: pointers are borrowed; coefficient transforms permit in-place use.
Errors: NULL pointers or zero count assert.
Complexity: O(count) time and O(1) additional storage.
*/
static NEXUS_MAYBE_UNUSED f_real blaze_polynomial_evaluate(const f_real *coefficients, uint32 count, f_real x) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return blaze_polynomial_evaluatef64(coefficients, count, x);
#else
  return blaze_polynomial_evaluatef32(coefficients, count, x);
#endif
}

/*
Summary: evaluate the first derivative without a coefficient buffer.
Returns: the computed scalar.
Ownership: pointers are borrowed; coefficient transforms permit in-place use.
Errors: NULL pointers or zero count assert.
Complexity: O(count) time and O(1) additional storage.
*/
static NEXUS_MAYBE_UNUSED f_real blaze_polynomial_derivative_evaluate(const f_real *coefficients, uint32 count, f_real x) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return blaze_polynomial_derivative_evaluatef64(coefficients, count, x);
#else
  return blaze_polynomial_derivative_evaluatef32(coefficients, count, x);
#endif
}

/*
Summary: differentiate polynomial coefficients.
Ownership: pointers are borrowed; coefficient transforms permit in-place use.
Errors: NULL pointers or zero count assert.
Complexity: O(count) time and O(1) additional storage.
*/
static NEXUS_MAYBE_UNUSED void blaze_polynomial_derivative_get(const f_real *coefficients, uint32 count, f_real *out) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  blaze_polynomial_derivative_getf64(coefficients, count, out);
#else
  blaze_polynomial_derivative_getf32(coefficients, count, out);
#endif
}

/*
Summary: integrate polynomial coefficients.
Ownership: pointers are borrowed; coefficient transforms permit in-place use.
Errors: NULL pointers or zero count assert.
Complexity: O(count) time and O(1) additional storage.
*/
static NEXUS_MAYBE_UNUSED void blaze_polynomial_antiderivative_get(const f_real *coefficients, uint32 count, f_real constant, f_real *out) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  blaze_polynomial_antiderivative_getf64(coefficients, count, constant, out);
#else
  blaze_polynomial_antiderivative_getf32(coefficients, count, constant, out);
#endif
}

/*
Summary: evaluate a polynomial definite integral.
Returns: the computed scalar.
Ownership: pointers are borrowed; coefficient transforms permit in-place use.
Errors: NULL pointers or zero count assert.
Complexity: O(count) time and O(1) additional storage.
*/
static NEXUS_MAYBE_UNUSED f_real blaze_polynomial_integral_between(const f_real *coefficients, uint32 count, f_real left, f_real right) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return blaze_polynomial_integral_betweenf64(coefficients, count, left, right);
#else
  return blaze_polynomial_integral_betweenf32(coefficients, count, left, right);
#endif
}

/* -------------------------------------------------------------------------- */
/* NUMERICAL CALCULUS                                                         */
/* -------------------------------------------------------------------------- */

/*
Summary: termination states for numerical algorithms and runtime matrix operations.
Values:
  BMS_SUCCESS  requested tolerance was met using an estimated error
  BMS_INVALID_ARGUMENT  invalid finite bounds, order, step, or tolerance
  BMS_NONFINITE  callback or arithmetic produced a non-finite value
  BMS_LIMIT  the evaluation or workspace budget was exhausted
  BMS_ROUNDOFF  floating spacing or roundoff prevented refinement
  BMS_NOT_BRACKETED  root endpoints have the same nonzero sign
  BMS_SHAPE_MISMATCH  matrix dimensions do not match the operation
  BMS_WORKSPACE_TOO_SMALL  supplied scratch capacity is insufficient
  BMS_OVERLAP  storage spans overlap where disjoint storage is required
  BMS_SINGULAR  a square solve or inverse has a zero pivot
*/
typedef enum BMathStatus {
  BMS_SUCCESS,
  BMS_INVALID_ARGUMENT,
  BMS_NONFINITE,
  BMS_LIMIT,
  BMS_ROUNDOFF,
  BMS_NOT_BRACKETED,
  BMS_SHAPE_MISMATCH,
  BMS_WORKSPACE_TOO_SMALL,
  BMS_OVERLAP,
  BMS_SINGULAR
} BMathStatus;

/*
Summary: callback-driven, allocation-free numerical differentiation and integration.
Description:
  All callbacks are borrowed for the synchronous call and must return
  deterministic values for a fixed x/context; NaN or infinity stops the call.
  absolute_tolerance and relative_tolerance are finite and nonnegative,
  relative_tolerance is at most one, and at least one tolerance is positive.
  maximum_evaluations bounds callback invocations, including failed samples.
  Error estimates are numerical heuristics, not certified mathematical bounds.
  Hidden narrow peaks, discontinuities, and ill-conditioning can defeat them.
  Outputs are initialized on entry; value/error describe the best completed
  estimate, if any, and evaluations includes every callback invocation.
  Invalid or unsampled results have value zero and maximal finite error.
  Every pointer is borrowed. Context may be NULL and is never dereferenced
  by Blaze. All other pointers are required and assert when NULL.
  Calls are reentrant with distinct output/workspace and a safe callback.
*/
/*
Summary: scalar callback for real32 numerical calculus.
Ownership: context is borrowed for the synchronous call.
*/
typedef real32 BFunctionf32(real32 x, const void *context);

/*
Summary: best completed real32 numerical estimate and work counters.
Fields:
  value  best completed estimate, or zero before an estimate exists
  absolute_error  estimated absolute error; maximal before an estimate
  evaluations  number of callback invocations
  iterations  completed refinements
*/
typedef struct BCalculusResultf32 {
  real32 value;
  real32 absolute_error;
  uint32 evaluations;
  uint32 iterations;
} BCalculusResultf32;

/*
Summary: caller-owned real32 integration heap entry.
Description: scratch storage; callers allocate an array, Blaze fills it.
*/
typedef struct BCalculusIntervalf32 {
  real32 left;
  real32 right;
  real32 value;
  real32 error;
} BCalculusIntervalf32;

/*
Summary: estimate a first or second derivative with Richardson refinement.
Description:
  order is 1 or 2; step is finite and positive. Uses at most 12
  central-difference levels, two samples each, plus one for order 2.
  Refinement stops at the requested tolerance, evaluation budget, or roundoff.
Returns: a BMathStatus; see the shared numerical-calculus contract.
Ownership: pointers are borrowed; workspace and out must be disjoint.
Errors: NULL function/out (or integration workspace) asserts.
*/
extern BMathStatus blaze_calculus_differentiatef32(BFunctionf32 *function, const void *context, real32 x, real32 step, uint32 order,
                                                   real32 absolute_tolerance, real32 relative_tolerance, uint32 maximum_evaluations,
                                                   BCalculusResultf32 *out);

/*
Summary: integrate over finite bounds with adaptive Gauss-Kronrod 7/15.
Description:
  Reversed bounds negate the answer; equal bounds require no samples.
  Each initial interval costs 15 evaluations and a split costs 30.
  workspace_count must be positive. A max-error heap selects refinements
  in O(log workspace_count). Nodes are interior in exact arithmetic;
  floating rounding can place a sample on an endpoint.
  This is a finite-interval quadrature, not a singularity certification.
Returns: a BMathStatus; see the shared numerical-calculus contract.
Ownership: pointers are borrowed; workspace and out must be disjoint.
Errors: NULL function/out (or integration workspace) asserts.
*/
extern BMathStatus blaze_calculus_integratef32(BFunctionf32 *function, const void *context, real32 left, real32 right, real32 absolute_tolerance,
                                               real32 relative_tolerance, uint32 maximum_evaluations, BCalculusResultf32 *out,
                                               BCalculusIntervalf32 *workspace, uint32 workspace_count);

/*
Summary: find a bracketed real root with safeguarded secant and bisection.
Description:
  Requires a continuous function with opposite endpoint signs or an
  endpoint root. Each refinement costs one sample. On success the root
  lies within absolute_error of value, subject to the continuity premise.
  Absolute tolerance has x units and relative tolerance scales with x.
Returns: a BMathStatus; see the shared numerical-calculus contract.
Ownership: pointers are borrowed; workspace and out must be disjoint.
Errors: NULL function/out (or integration workspace) asserts.
*/
extern BMathStatus blaze_calculus_root_findf32(BFunctionf32 *function, const void *context, real32 left, real32 right, real32 absolute_tolerance,
                                               real32 relative_tolerance, uint32 maximum_evaluations, BCalculusResultf32 *out);

/*
Summary: scalar callback for real64 numerical calculus.
Ownership: context is borrowed for the synchronous call.
*/
typedef real64 BFunctionf64(real64 x, const void *context);

/*
Summary: best completed real64 numerical estimate and work counters.
Fields:
  value  best completed estimate, or zero before an estimate exists
  absolute_error  estimated absolute error; maximal before an estimate
  evaluations  number of callback invocations
  iterations  completed refinements
*/
typedef struct BCalculusResultf64 {
  real64 value;
  real64 absolute_error;
  uint32 evaluations;
  uint32 iterations;
} BCalculusResultf64;

/*
Summary: caller-owned real64 integration heap entry.
Description: scratch storage; callers allocate an array, Blaze fills it.
*/
typedef struct BCalculusIntervalf64 {
  real64 left;
  real64 right;
  real64 value;
  real64 error;
} BCalculusIntervalf64;

/*
Summary: estimate a first or second derivative with Richardson refinement.
Description:
  order is 1 or 2; step is finite and positive. Uses at most 12
  central-difference levels, two samples each, plus one for order 2.
  Refinement stops at the requested tolerance, evaluation budget, or roundoff.
Returns: a BMathStatus; see the shared numerical-calculus contract.
Ownership: pointers are borrowed; workspace and out must be disjoint.
Errors: NULL function/out (or integration workspace) asserts.
*/
extern BMathStatus blaze_calculus_differentiatef64(BFunctionf64 *function, const void *context, real64 x, real64 step, uint32 order,
                                                   real64 absolute_tolerance, real64 relative_tolerance, uint32 maximum_evaluations,
                                                   BCalculusResultf64 *out);

/*
Summary: integrate over finite bounds with adaptive Gauss-Kronrod 7/15.
Description:
  Reversed bounds negate the answer; equal bounds require no samples.
  Each initial interval costs 15 evaluations and a split costs 30.
  workspace_count must be positive. A max-error heap selects refinements
  in O(log workspace_count). Nodes are interior in exact arithmetic;
  floating rounding can place a sample on an endpoint.
  This is a finite-interval quadrature, not a singularity certification.
Returns: a BMathStatus; see the shared numerical-calculus contract.
Ownership: pointers are borrowed; workspace and out must be disjoint.
Errors: NULL function/out (or integration workspace) asserts.
*/
extern BMathStatus blaze_calculus_integratef64(BFunctionf64 *function, const void *context, real64 left, real64 right, real64 absolute_tolerance,
                                               real64 relative_tolerance, uint32 maximum_evaluations, BCalculusResultf64 *out,
                                               BCalculusIntervalf64 *workspace, uint32 workspace_count);

/*
Summary: find a bracketed real root with safeguarded secant and bisection.
Description:
  Requires a continuous function with opposite endpoint signs or an
  endpoint root. Each refinement costs one sample. On success the root
  lies within absolute_error of value, subject to the continuity premise.
  Absolute tolerance has x units and relative tolerance scales with x.
Returns: a BMathStatus; see the shared numerical-calculus contract.
Ownership: pointers are borrowed; workspace and out must be disjoint.
Errors: NULL function/out (or integration workspace) asserts.
*/
extern BMathStatus blaze_calculus_root_findf64(BFunctionf64 *function, const void *context, real64 left, real64 right, real64 absolute_tolerance,
                                               real64 relative_tolerance, uint32 maximum_evaluations, BCalculusResultf64 *out);

/* -------------------------------------------------------------------------- */
/* RUNTIME-SIZED MATRICES                                                      */
/* -------------------------------------------------------------------------- */

/*
Summary: borrowed, strided, runtime-sized rectangular matrix views.
Description:
  Factories validate span/address arithmetic and commit output only on
  success. Operations revalidate descriptors before accessing storage.
  Padding is preserved. No view owns or allocates its underlying storage.
  Read views carry const scalar pointers; mutable views carry mutable ones.
  Range overlap conservatively includes row padding. Elementwise output
  can exactly alias an input; partial overlap is rejected. Multiplication
  requires output disjoint from both inputs. Square transposes can run
  exactly in place; other overlapping transposes are rejected.
  Integer products and partial sums must fit the signed component type;
  unsigned arithmetic wraps. Ordinary floating arithmetic propagates IEEE
  values; solve/inverse/determinant enforce finite input and arithmetic.
Fields:
  elements  non-NULL scalar array, with at least capacity elements
  rows  positive logical row count
  columns  positive logical column count
  row_stride  elements between rows; at least columns
  capacity  accessible elements starting at elements, including padding
Ownership: all pointers/storage are borrowed; views never retain resources.
Thread-safety: synchronize writes to storage shared by any views.
*/
#define B_MATRIX_ND(mutable_pointer_type, const_pointer_type, label)                                                                                 \
  typedef struct BMatrixNd##label {                                                                                                                  \
    mutable_pointer_type elements;                                                                                                                   \
    uint32               rows;                                                                                                                       \
    uint32               columns;                                                                                                                    \
    size_t               row_stride;                                                                                                                 \
    size_t               capacity;                                                                                                                   \
  } BMatrixNd##label;                                                                                                                                \
  typedef struct BMatrixNdConst##label {                                                                                                             \
    const_pointer_type elements;                                                                                                                     \
    uint32             rows;                                                                                                                         \
    uint32             columns;                                                                                                                      \
    size_t             row_stride;                                                                                                                   \
    size_t             capacity;                                                                                                                     \
  } BMatrixNdConst##label;

B_MATRIX_ND(real32 *, const real32 *, f32)
B_MATRIX_ND(real64 *, const real64 *, f64)
B_MATRIX_ND(int8 *, const int8 *, i8)
B_MATRIX_ND(int16 *, const int16 *, i16)
B_MATRIX_ND(int32 *, const int32 *, i32)
B_MATRIX_ND(int64 *, const int64 *, i64)
B_MATRIX_ND(uint8 *, const uint8 *, u8)
B_MATRIX_ND(uint16 *, const uint16 *, u16)
B_MATRIX_ND(uint32 *, const uint32 *, u32)
B_MATRIX_ND(uint64 *, const uint64 *, u64)

#undef B_MATRIX_ND

#if NEXUS_FLOAT_DOUBLE_PRECISION
typedef BMatrixNdf64      BMatrixNdf;
typedef BMatrixNdConstf64 BMatrixNdConstf;
#else
typedef BMatrixNdf32      BMatrixNdf;
typedef BMatrixNdConstf32 BMatrixNdConstf;
#endif

/*
Summary: construct a checked BMatrixNdf32 without allocating.
Returns: BMS_INVALID_ARGUMENT for invalid spans; otherwise BMS_SUCCESS.
Ownership: storage and out are borrowed; output is committed on success.
Errors: NULL out asserts.
*/
extern BMathStatus blaze_matrixndf32_view_make(real32 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity, BMatrixNdf32 *out);

/*
Summary: construct a checked BMatrixNdConstf32 without allocating.
Returns: BMS_INVALID_ARGUMENT for invalid spans; otherwise BMS_SUCCESS.
Ownership: storage and out are borrowed; output is committed on success.
Errors: NULL out asserts.
*/
extern BMathStatus blaze_matrixndf32_const_view_make(const real32 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity,
                                                     BMatrixNdConstf32 *out);

/*
Summary: borrow a read-only descriptor from a BMatrixNdf32.
Ownership: descriptors and underlying storage are borrowed.
Errors: NULL matrix/out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrixndf32_read_view_get(const BMatrixNdf32 *matrix, BMatrixNdConstf32 *out) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && out != NULL, "Matrix descriptors must not be NULL");

  out->elements   = matrix->elements;
  out->rows       = matrix->rows;
  out->columns    = matrix->columns;
  out->row_stride = matrix->row_stride;
  out->capacity   = matrix->capacity;
}

/*
Summary: fill runtime-sized real32 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndf32_fill(BMatrixNdf32 *out, real32 value);

/*
Summary: identity set runtime-sized real32 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndf32_identity_set(BMatrixNdf32 *out);

/*
Summary: add runtime-sized real32 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndf32_add(const BMatrixNdConstf32 *a, const BMatrixNdConstf32 *b, BMatrixNdf32 *out);

/*
Summary: subtract runtime-sized real32 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndf32_subtract(const BMatrixNdConstf32 *a, const BMatrixNdConstf32 *b, BMatrixNdf32 *out);

/*
Summary: multiply scalar runtime-sized real32 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndf32_multiply_scalar(const BMatrixNdConstf32 *a, real32 scalar, BMatrixNdf32 *out);

/*
Summary: multiply runtime-sized real32 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndf32_multiply(const BMatrixNdConstf32 *a, const BMatrixNdConstf32 *b, BMatrixNdf32 *out);

/*
Summary: transpose runtime-sized real32 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndf32_transpose(const BMatrixNdConstf32 *a, BMatrixNdf32 *out);

/*
Summary: trace get runtime-sized real32 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndf32_trace_get(const BMatrixNdConstf32 *a, real32 *out);

/*
Summary: construct a checked BMatrixNdf64 without allocating.
Returns: BMS_INVALID_ARGUMENT for invalid spans; otherwise BMS_SUCCESS.
Ownership: storage and out are borrowed; output is committed on success.
Errors: NULL out asserts.
*/
extern BMathStatus blaze_matrixndf64_view_make(real64 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity, BMatrixNdf64 *out);

/*
Summary: construct a checked BMatrixNdConstf64 without allocating.
Returns: BMS_INVALID_ARGUMENT for invalid spans; otherwise BMS_SUCCESS.
Ownership: storage and out are borrowed; output is committed on success.
Errors: NULL out asserts.
*/
extern BMathStatus blaze_matrixndf64_const_view_make(const real64 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity,
                                                     BMatrixNdConstf64 *out);

/*
Summary: borrow a read-only descriptor from a BMatrixNdf64.
Ownership: descriptors and underlying storage are borrowed.
Errors: NULL matrix/out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrixndf64_read_view_get(const BMatrixNdf64 *matrix, BMatrixNdConstf64 *out) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && out != NULL, "Matrix descriptors must not be NULL");

  out->elements   = matrix->elements;
  out->rows       = matrix->rows;
  out->columns    = matrix->columns;
  out->row_stride = matrix->row_stride;
  out->capacity   = matrix->capacity;
}

/*
Summary: fill runtime-sized real64 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndf64_fill(BMatrixNdf64 *out, real64 value);

/*
Summary: identity set runtime-sized real64 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndf64_identity_set(BMatrixNdf64 *out);

/*
Summary: add runtime-sized real64 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndf64_add(const BMatrixNdConstf64 *a, const BMatrixNdConstf64 *b, BMatrixNdf64 *out);

/*
Summary: subtract runtime-sized real64 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndf64_subtract(const BMatrixNdConstf64 *a, const BMatrixNdConstf64 *b, BMatrixNdf64 *out);

/*
Summary: multiply scalar runtime-sized real64 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndf64_multiply_scalar(const BMatrixNdConstf64 *a, real64 scalar, BMatrixNdf64 *out);

/*
Summary: multiply runtime-sized real64 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndf64_multiply(const BMatrixNdConstf64 *a, const BMatrixNdConstf64 *b, BMatrixNdf64 *out);

/*
Summary: transpose runtime-sized real64 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndf64_transpose(const BMatrixNdConstf64 *a, BMatrixNdf64 *out);

/*
Summary: trace get runtime-sized real64 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndf64_trace_get(const BMatrixNdConstf64 *a, real64 *out);

/*
Summary: construct a checked BMatrixNdi8 without allocating.
Returns: BMS_INVALID_ARGUMENT for invalid spans; otherwise BMS_SUCCESS.
Ownership: storage and out are borrowed; output is committed on success.
Errors: NULL out asserts.
*/
extern BMathStatus blaze_matrixndi8_view_make(int8 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity, BMatrixNdi8 *out);

/*
Summary: construct a checked BMatrixNdConsti8 without allocating.
Returns: BMS_INVALID_ARGUMENT for invalid spans; otherwise BMS_SUCCESS.
Ownership: storage and out are borrowed; output is committed on success.
Errors: NULL out asserts.
*/
extern BMathStatus blaze_matrixndi8_const_view_make(const int8 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity,
                                                    BMatrixNdConsti8 *out);

/*
Summary: borrow a read-only descriptor from a BMatrixNdi8.
Ownership: descriptors and underlying storage are borrowed.
Errors: NULL matrix/out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrixndi8_read_view_get(const BMatrixNdi8 *matrix, BMatrixNdConsti8 *out) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && out != NULL, "Matrix descriptors must not be NULL");

  out->elements   = matrix->elements;
  out->rows       = matrix->rows;
  out->columns    = matrix->columns;
  out->row_stride = matrix->row_stride;
  out->capacity   = matrix->capacity;
}

/*
Summary: fill runtime-sized int8 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndi8_fill(BMatrixNdi8 *out, int8 value);

/*
Summary: identity set runtime-sized int8 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndi8_identity_set(BMatrixNdi8 *out);

/*
Summary: add runtime-sized int8 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndi8_add(const BMatrixNdConsti8 *a, const BMatrixNdConsti8 *b, BMatrixNdi8 *out);

/*
Summary: subtract runtime-sized int8 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndi8_subtract(const BMatrixNdConsti8 *a, const BMatrixNdConsti8 *b, BMatrixNdi8 *out);

/*
Summary: multiply scalar runtime-sized int8 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndi8_multiply_scalar(const BMatrixNdConsti8 *a, int8 scalar, BMatrixNdi8 *out);

/*
Summary: multiply runtime-sized int8 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndi8_multiply(const BMatrixNdConsti8 *a, const BMatrixNdConsti8 *b, BMatrixNdi8 *out);

/*
Summary: transpose runtime-sized int8 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndi8_transpose(const BMatrixNdConsti8 *a, BMatrixNdi8 *out);

/*
Summary: trace get runtime-sized int8 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndi8_trace_get(const BMatrixNdConsti8 *a, int8 *out);

/*
Summary: construct a checked BMatrixNdi16 without allocating.
Returns: BMS_INVALID_ARGUMENT for invalid spans; otherwise BMS_SUCCESS.
Ownership: storage and out are borrowed; output is committed on success.
Errors: NULL out asserts.
*/
extern BMathStatus blaze_matrixndi16_view_make(int16 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity, BMatrixNdi16 *out);

/*
Summary: construct a checked BMatrixNdConsti16 without allocating.
Returns: BMS_INVALID_ARGUMENT for invalid spans; otherwise BMS_SUCCESS.
Ownership: storage and out are borrowed; output is committed on success.
Errors: NULL out asserts.
*/
extern BMathStatus blaze_matrixndi16_const_view_make(const int16 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity,
                                                     BMatrixNdConsti16 *out);

/*
Summary: borrow a read-only descriptor from a BMatrixNdi16.
Ownership: descriptors and underlying storage are borrowed.
Errors: NULL matrix/out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrixndi16_read_view_get(const BMatrixNdi16 *matrix, BMatrixNdConsti16 *out) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && out != NULL, "Matrix descriptors must not be NULL");

  out->elements   = matrix->elements;
  out->rows       = matrix->rows;
  out->columns    = matrix->columns;
  out->row_stride = matrix->row_stride;
  out->capacity   = matrix->capacity;
}

/*
Summary: fill runtime-sized int16 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndi16_fill(BMatrixNdi16 *out, int16 value);

/*
Summary: identity set runtime-sized int16 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndi16_identity_set(BMatrixNdi16 *out);

/*
Summary: add runtime-sized int16 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndi16_add(const BMatrixNdConsti16 *a, const BMatrixNdConsti16 *b, BMatrixNdi16 *out);

/*
Summary: subtract runtime-sized int16 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndi16_subtract(const BMatrixNdConsti16 *a, const BMatrixNdConsti16 *b, BMatrixNdi16 *out);

/*
Summary: multiply scalar runtime-sized int16 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndi16_multiply_scalar(const BMatrixNdConsti16 *a, int16 scalar, BMatrixNdi16 *out);

/*
Summary: multiply runtime-sized int16 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndi16_multiply(const BMatrixNdConsti16 *a, const BMatrixNdConsti16 *b, BMatrixNdi16 *out);

/*
Summary: transpose runtime-sized int16 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndi16_transpose(const BMatrixNdConsti16 *a, BMatrixNdi16 *out);

/*
Summary: trace get runtime-sized int16 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndi16_trace_get(const BMatrixNdConsti16 *a, int16 *out);

/*
Summary: construct a checked BMatrixNdi32 without allocating.
Returns: BMS_INVALID_ARGUMENT for invalid spans; otherwise BMS_SUCCESS.
Ownership: storage and out are borrowed; output is committed on success.
Errors: NULL out asserts.
*/
extern BMathStatus blaze_matrixndi32_view_make(int32 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity, BMatrixNdi32 *out);

/*
Summary: construct a checked BMatrixNdConsti32 without allocating.
Returns: BMS_INVALID_ARGUMENT for invalid spans; otherwise BMS_SUCCESS.
Ownership: storage and out are borrowed; output is committed on success.
Errors: NULL out asserts.
*/
extern BMathStatus blaze_matrixndi32_const_view_make(const int32 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity,
                                                     BMatrixNdConsti32 *out);

/*
Summary: borrow a read-only descriptor from a BMatrixNdi32.
Ownership: descriptors and underlying storage are borrowed.
Errors: NULL matrix/out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrixndi32_read_view_get(const BMatrixNdi32 *matrix, BMatrixNdConsti32 *out) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && out != NULL, "Matrix descriptors must not be NULL");

  out->elements   = matrix->elements;
  out->rows       = matrix->rows;
  out->columns    = matrix->columns;
  out->row_stride = matrix->row_stride;
  out->capacity   = matrix->capacity;
}

/*
Summary: fill runtime-sized int32 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndi32_fill(BMatrixNdi32 *out, int32 value);

/*
Summary: identity set runtime-sized int32 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndi32_identity_set(BMatrixNdi32 *out);

/*
Summary: add runtime-sized int32 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndi32_add(const BMatrixNdConsti32 *a, const BMatrixNdConsti32 *b, BMatrixNdi32 *out);

/*
Summary: subtract runtime-sized int32 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndi32_subtract(const BMatrixNdConsti32 *a, const BMatrixNdConsti32 *b, BMatrixNdi32 *out);

/*
Summary: multiply scalar runtime-sized int32 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndi32_multiply_scalar(const BMatrixNdConsti32 *a, int32 scalar, BMatrixNdi32 *out);

/*
Summary: multiply runtime-sized int32 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndi32_multiply(const BMatrixNdConsti32 *a, const BMatrixNdConsti32 *b, BMatrixNdi32 *out);

/*
Summary: transpose runtime-sized int32 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndi32_transpose(const BMatrixNdConsti32 *a, BMatrixNdi32 *out);

/*
Summary: trace get runtime-sized int32 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndi32_trace_get(const BMatrixNdConsti32 *a, int32 *out);

/*
Summary: construct a checked BMatrixNdi64 without allocating.
Returns: BMS_INVALID_ARGUMENT for invalid spans; otherwise BMS_SUCCESS.
Ownership: storage and out are borrowed; output is committed on success.
Errors: NULL out asserts.
*/
extern BMathStatus blaze_matrixndi64_view_make(int64 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity, BMatrixNdi64 *out);

/*
Summary: construct a checked BMatrixNdConsti64 without allocating.
Returns: BMS_INVALID_ARGUMENT for invalid spans; otherwise BMS_SUCCESS.
Ownership: storage and out are borrowed; output is committed on success.
Errors: NULL out asserts.
*/
extern BMathStatus blaze_matrixndi64_const_view_make(const int64 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity,
                                                     BMatrixNdConsti64 *out);

/*
Summary: borrow a read-only descriptor from a BMatrixNdi64.
Ownership: descriptors and underlying storage are borrowed.
Errors: NULL matrix/out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrixndi64_read_view_get(const BMatrixNdi64 *matrix, BMatrixNdConsti64 *out) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && out != NULL, "Matrix descriptors must not be NULL");

  out->elements   = matrix->elements;
  out->rows       = matrix->rows;
  out->columns    = matrix->columns;
  out->row_stride = matrix->row_stride;
  out->capacity   = matrix->capacity;
}

/*
Summary: fill runtime-sized int64 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndi64_fill(BMatrixNdi64 *out, int64 value);

/*
Summary: identity set runtime-sized int64 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndi64_identity_set(BMatrixNdi64 *out);

/*
Summary: add runtime-sized int64 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndi64_add(const BMatrixNdConsti64 *a, const BMatrixNdConsti64 *b, BMatrixNdi64 *out);

/*
Summary: subtract runtime-sized int64 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndi64_subtract(const BMatrixNdConsti64 *a, const BMatrixNdConsti64 *b, BMatrixNdi64 *out);

/*
Summary: multiply scalar runtime-sized int64 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndi64_multiply_scalar(const BMatrixNdConsti64 *a, int64 scalar, BMatrixNdi64 *out);

/*
Summary: multiply runtime-sized int64 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndi64_multiply(const BMatrixNdConsti64 *a, const BMatrixNdConsti64 *b, BMatrixNdi64 *out);

/*
Summary: transpose runtime-sized int64 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndi64_transpose(const BMatrixNdConsti64 *a, BMatrixNdi64 *out);

/*
Summary: trace get runtime-sized int64 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndi64_trace_get(const BMatrixNdConsti64 *a, int64 *out);

/*
Summary: construct a checked BMatrixNdu8 without allocating.
Returns: BMS_INVALID_ARGUMENT for invalid spans; otherwise BMS_SUCCESS.
Ownership: storage and out are borrowed; output is committed on success.
Errors: NULL out asserts.
*/
extern BMathStatus blaze_matrixndu8_view_make(uint8 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity, BMatrixNdu8 *out);

/*
Summary: construct a checked BMatrixNdConstu8 without allocating.
Returns: BMS_INVALID_ARGUMENT for invalid spans; otherwise BMS_SUCCESS.
Ownership: storage and out are borrowed; output is committed on success.
Errors: NULL out asserts.
*/
extern BMathStatus blaze_matrixndu8_const_view_make(const uint8 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity,
                                                    BMatrixNdConstu8 *out);

/*
Summary: borrow a read-only descriptor from a BMatrixNdu8.
Ownership: descriptors and underlying storage are borrowed.
Errors: NULL matrix/out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrixndu8_read_view_get(const BMatrixNdu8 *matrix, BMatrixNdConstu8 *out) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && out != NULL, "Matrix descriptors must not be NULL");

  out->elements   = matrix->elements;
  out->rows       = matrix->rows;
  out->columns    = matrix->columns;
  out->row_stride = matrix->row_stride;
  out->capacity   = matrix->capacity;
}

/*
Summary: fill runtime-sized uint8 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndu8_fill(BMatrixNdu8 *out, uint8 value);

/*
Summary: identity set runtime-sized uint8 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndu8_identity_set(BMatrixNdu8 *out);

/*
Summary: add runtime-sized uint8 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndu8_add(const BMatrixNdConstu8 *a, const BMatrixNdConstu8 *b, BMatrixNdu8 *out);

/*
Summary: subtract runtime-sized uint8 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndu8_subtract(const BMatrixNdConstu8 *a, const BMatrixNdConstu8 *b, BMatrixNdu8 *out);

/*
Summary: multiply scalar runtime-sized uint8 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndu8_multiply_scalar(const BMatrixNdConstu8 *a, uint8 scalar, BMatrixNdu8 *out);

/*
Summary: multiply runtime-sized uint8 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndu8_multiply(const BMatrixNdConstu8 *a, const BMatrixNdConstu8 *b, BMatrixNdu8 *out);

/*
Summary: transpose runtime-sized uint8 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndu8_transpose(const BMatrixNdConstu8 *a, BMatrixNdu8 *out);

/*
Summary: trace get runtime-sized uint8 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndu8_trace_get(const BMatrixNdConstu8 *a, uint8 *out);

/*
Summary: construct a checked BMatrixNdu16 without allocating.
Returns: BMS_INVALID_ARGUMENT for invalid spans; otherwise BMS_SUCCESS.
Ownership: storage and out are borrowed; output is committed on success.
Errors: NULL out asserts.
*/
extern BMathStatus blaze_matrixndu16_view_make(uint16 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity, BMatrixNdu16 *out);

/*
Summary: construct a checked BMatrixNdConstu16 without allocating.
Returns: BMS_INVALID_ARGUMENT for invalid spans; otherwise BMS_SUCCESS.
Ownership: storage and out are borrowed; output is committed on success.
Errors: NULL out asserts.
*/
extern BMathStatus blaze_matrixndu16_const_view_make(const uint16 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity,
                                                     BMatrixNdConstu16 *out);

/*
Summary: borrow a read-only descriptor from a BMatrixNdu16.
Ownership: descriptors and underlying storage are borrowed.
Errors: NULL matrix/out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrixndu16_read_view_get(const BMatrixNdu16 *matrix, BMatrixNdConstu16 *out) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && out != NULL, "Matrix descriptors must not be NULL");

  out->elements   = matrix->elements;
  out->rows       = matrix->rows;
  out->columns    = matrix->columns;
  out->row_stride = matrix->row_stride;
  out->capacity   = matrix->capacity;
}

/*
Summary: fill runtime-sized uint16 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndu16_fill(BMatrixNdu16 *out, uint16 value);

/*
Summary: identity set runtime-sized uint16 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndu16_identity_set(BMatrixNdu16 *out);

/*
Summary: add runtime-sized uint16 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndu16_add(const BMatrixNdConstu16 *a, const BMatrixNdConstu16 *b, BMatrixNdu16 *out);

/*
Summary: subtract runtime-sized uint16 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndu16_subtract(const BMatrixNdConstu16 *a, const BMatrixNdConstu16 *b, BMatrixNdu16 *out);

/*
Summary: multiply scalar runtime-sized uint16 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndu16_multiply_scalar(const BMatrixNdConstu16 *a, uint16 scalar, BMatrixNdu16 *out);

/*
Summary: multiply runtime-sized uint16 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndu16_multiply(const BMatrixNdConstu16 *a, const BMatrixNdConstu16 *b, BMatrixNdu16 *out);

/*
Summary: transpose runtime-sized uint16 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndu16_transpose(const BMatrixNdConstu16 *a, BMatrixNdu16 *out);

/*
Summary: trace get runtime-sized uint16 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndu16_trace_get(const BMatrixNdConstu16 *a, uint16 *out);

/*
Summary: construct a checked BMatrixNdu32 without allocating.
Returns: BMS_INVALID_ARGUMENT for invalid spans; otherwise BMS_SUCCESS.
Ownership: storage and out are borrowed; output is committed on success.
Errors: NULL out asserts.
*/
extern BMathStatus blaze_matrixndu32_view_make(uint32 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity, BMatrixNdu32 *out);

/*
Summary: construct a checked BMatrixNdConstu32 without allocating.
Returns: BMS_INVALID_ARGUMENT for invalid spans; otherwise BMS_SUCCESS.
Ownership: storage and out are borrowed; output is committed on success.
Errors: NULL out asserts.
*/
extern BMathStatus blaze_matrixndu32_const_view_make(const uint32 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity,
                                                     BMatrixNdConstu32 *out);

/*
Summary: borrow a read-only descriptor from a BMatrixNdu32.
Ownership: descriptors and underlying storage are borrowed.
Errors: NULL matrix/out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrixndu32_read_view_get(const BMatrixNdu32 *matrix, BMatrixNdConstu32 *out) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && out != NULL, "Matrix descriptors must not be NULL");

  out->elements   = matrix->elements;
  out->rows       = matrix->rows;
  out->columns    = matrix->columns;
  out->row_stride = matrix->row_stride;
  out->capacity   = matrix->capacity;
}

/*
Summary: fill runtime-sized uint32 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndu32_fill(BMatrixNdu32 *out, uint32 value);

/*
Summary: identity set runtime-sized uint32 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndu32_identity_set(BMatrixNdu32 *out);

/*
Summary: add runtime-sized uint32 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndu32_add(const BMatrixNdConstu32 *a, const BMatrixNdConstu32 *b, BMatrixNdu32 *out);

/*
Summary: subtract runtime-sized uint32 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndu32_subtract(const BMatrixNdConstu32 *a, const BMatrixNdConstu32 *b, BMatrixNdu32 *out);

/*
Summary: multiply scalar runtime-sized uint32 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndu32_multiply_scalar(const BMatrixNdConstu32 *a, uint32 scalar, BMatrixNdu32 *out);

/*
Summary: multiply runtime-sized uint32 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndu32_multiply(const BMatrixNdConstu32 *a, const BMatrixNdConstu32 *b, BMatrixNdu32 *out);

/*
Summary: transpose runtime-sized uint32 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndu32_transpose(const BMatrixNdConstu32 *a, BMatrixNdu32 *out);

/*
Summary: trace get runtime-sized uint32 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndu32_trace_get(const BMatrixNdConstu32 *a, uint32 *out);

/*
Summary: construct a checked BMatrixNdu64 without allocating.
Returns: BMS_INVALID_ARGUMENT for invalid spans; otherwise BMS_SUCCESS.
Ownership: storage and out are borrowed; output is committed on success.
Errors: NULL out asserts.
*/
extern BMathStatus blaze_matrixndu64_view_make(uint64 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity, BMatrixNdu64 *out);

/*
Summary: construct a checked BMatrixNdConstu64 without allocating.
Returns: BMS_INVALID_ARGUMENT for invalid spans; otherwise BMS_SUCCESS.
Ownership: storage and out are borrowed; output is committed on success.
Errors: NULL out asserts.
*/
extern BMathStatus blaze_matrixndu64_const_view_make(const uint64 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity,
                                                     BMatrixNdConstu64 *out);

/*
Summary: borrow a read-only descriptor from a BMatrixNdu64.
Ownership: descriptors and underlying storage are borrowed.
Errors: NULL matrix/out asserts.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrixndu64_read_view_get(const BMatrixNdu64 *matrix, BMatrixNdConstu64 *out) {
  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && out != NULL, "Matrix descriptors must not be NULL");

  out->elements   = matrix->elements;
  out->rows       = matrix->rows;
  out->columns    = matrix->columns;
  out->row_stride = matrix->row_stride;
  out->capacity   = matrix->capacity;
}

/*
Summary: fill runtime-sized uint64 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndu64_fill(BMatrixNdu64 *out, uint64 value);

/*
Summary: identity set runtime-sized uint64 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndu64_identity_set(BMatrixNdu64 *out);

/*
Summary: add runtime-sized uint64 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndu64_add(const BMatrixNdConstu64 *a, const BMatrixNdConstu64 *b, BMatrixNdu64 *out);

/*
Summary: subtract runtime-sized uint64 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndu64_subtract(const BMatrixNdConstu64 *a, const BMatrixNdConstu64 *b, BMatrixNdu64 *out);

/*
Summary: multiply scalar runtime-sized uint64 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndu64_multiply_scalar(const BMatrixNdConstu64 *a, uint64 scalar, BMatrixNdu64 *out);

/*
Summary: multiply runtime-sized uint64 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndu64_multiply(const BMatrixNdConstu64 *a, const BMatrixNdConstu64 *b, BMatrixNdu64 *out);

/*
Summary: transpose runtime-sized uint64 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndu64_transpose(const BMatrixNdConstu64 *a, BMatrixNdu64 *out);

/*
Summary: trace get runtime-sized uint64 matrices.
Returns: BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.
Ownership: pointers are borrowed; overlap rules are in the view contract.
Errors: NULL descriptor/output pointers assert.
Complexity: multiplication O(rows * inner * columns); other operations
  O(logical elements) or O(diagonal length), constant additional storage.
*/
extern BMathStatus blaze_matrixndu64_trace_get(const BMatrixNdConstu64 *a, uint64 *out);

/*
Summary: get packed elimination workspace capacity for real32.
Description: dimension squared plus dimension * right_columns elements;
  use right_columns == dimension for inverse, zero for determinant.
Returns: BMS_SUCCESS or BMS_INVALID_ARGUMENT on zero/overflowing dimension.
Ownership: out_count is borrowed and committed only on success.
Errors: NULL out_count asserts.
*/
extern BMathStatus blaze_matrixndf32_workspace_count_get(uint32 dimension, uint32 right_columns, size_t *out_count);

/*
Summary: solve a runtime-sized square real32 matrix.
Description:
  Partial pivoting; solve supports multiple RHS columns. Workspace holds
  packed copies and must be disjoint from input/output spans. Outputs
  may overlap inputs and are committed only on success; scratch may
  change on failure. Determinants use a scaled mantissa/exponent product
  to avoid intermediate product overflow; singular determinants are zero.
Returns: BMS_SUCCESS or a shape, workspace, overlap, singular, invalid,
  or non-finite status. A finite determinant may underflow to zero.
Ownership: all descriptors, scalar arrays and scratch are borrowed.
Errors: NULL descriptors/output/workspace assert.
Complexity: O(n^3 + n^2 * right_columns) time for elimination; workspace
  capacity is supplied by workspace_count_get; no allocation or recursion.
*/
extern BMathStatus blaze_matrixndf32_solve(const BMatrixNdConstf32 *matrix, const BMatrixNdConstf32 *right, BMatrixNdf32 *out, real32 *workspace,
                                           size_t workspace_count);

/*
Summary: invert a runtime-sized square real32 matrix.
Description:
  Partial pivoting; solve supports multiple RHS columns. Workspace holds
  packed copies and must be disjoint from input/output spans. Outputs
  may overlap inputs and are committed only on success; scratch may
  change on failure. Determinants use a scaled mantissa/exponent product
  to avoid intermediate product overflow; singular determinants are zero.
Returns: BMS_SUCCESS or a shape, workspace, overlap, singular, invalid,
  or non-finite status. A finite determinant may underflow to zero.
Ownership: all descriptors, scalar arrays and scratch are borrowed.
Errors: NULL descriptors/output/workspace assert.
Complexity: O(n^3 + n^2 * right_columns) time for elimination; workspace
  capacity is supplied by workspace_count_get; no allocation or recursion.
*/
extern BMathStatus blaze_matrixndf32_invert(const BMatrixNdConstf32 *matrix, BMatrixNdf32 *out, real32 *workspace, size_t workspace_count);

/*
Summary: determinant get a runtime-sized square real32 matrix.
Description:
  Partial pivoting; solve supports multiple RHS columns. Workspace holds
  packed copies and must be disjoint from input/output spans. Outputs
  may overlap inputs and are committed only on success; scratch may
  change on failure. Determinants use a scaled mantissa/exponent product
  to avoid intermediate product overflow; singular determinants are zero.
Returns: BMS_SUCCESS or a shape, workspace, overlap, singular, invalid,
  or non-finite status. A finite determinant may underflow to zero.
Ownership: all descriptors, scalar arrays and scratch are borrowed.
Errors: NULL descriptors/output/workspace assert.
Complexity: O(n^3 + n^2 * right_columns) time for elimination; workspace
  capacity is supplied by workspace_count_get; no allocation or recursion.
*/
extern BMathStatus blaze_matrixndf32_determinant_get(const BMatrixNdConstf32 *matrix, real32 *out, real32 *workspace, size_t workspace_count);

/*
Summary: get packed elimination workspace capacity for real64.
Description: dimension squared plus dimension * right_columns elements;
  use right_columns == dimension for inverse, zero for determinant.
Returns: BMS_SUCCESS or BMS_INVALID_ARGUMENT on zero/overflowing dimension.
Ownership: out_count is borrowed and committed only on success.
Errors: NULL out_count asserts.
*/
extern BMathStatus blaze_matrixndf64_workspace_count_get(uint32 dimension, uint32 right_columns, size_t *out_count);

/*
Summary: solve a runtime-sized square real64 matrix.
Description:
  Partial pivoting; solve supports multiple RHS columns. Workspace holds
  packed copies and must be disjoint from input/output spans. Outputs
  may overlap inputs and are committed only on success; scratch may
  change on failure. Determinants use a scaled mantissa/exponent product
  to avoid intermediate product overflow; singular determinants are zero.
Returns: BMS_SUCCESS or a shape, workspace, overlap, singular, invalid,
  or non-finite status. A finite determinant may underflow to zero.
Ownership: all descriptors, scalar arrays and scratch are borrowed.
Errors: NULL descriptors/output/workspace assert.
Complexity: O(n^3 + n^2 * right_columns) time for elimination; workspace
  capacity is supplied by workspace_count_get; no allocation or recursion.
*/
extern BMathStatus blaze_matrixndf64_solve(const BMatrixNdConstf64 *matrix, const BMatrixNdConstf64 *right, BMatrixNdf64 *out, real64 *workspace,
                                           size_t workspace_count);

/*
Summary: invert a runtime-sized square real64 matrix.
Description:
  Partial pivoting; solve supports multiple RHS columns. Workspace holds
  packed copies and must be disjoint from input/output spans. Outputs
  may overlap inputs and are committed only on success; scratch may
  change on failure. Determinants use a scaled mantissa/exponent product
  to avoid intermediate product overflow; singular determinants are zero.
Returns: BMS_SUCCESS or a shape, workspace, overlap, singular, invalid,
  or non-finite status. A finite determinant may underflow to zero.
Ownership: all descriptors, scalar arrays and scratch are borrowed.
Errors: NULL descriptors/output/workspace assert.
Complexity: O(n^3 + n^2 * right_columns) time for elimination; workspace
  capacity is supplied by workspace_count_get; no allocation or recursion.
*/
extern BMathStatus blaze_matrixndf64_invert(const BMatrixNdConstf64 *matrix, BMatrixNdf64 *out, real64 *workspace, size_t workspace_count);

/*
Summary: determinant get a runtime-sized square real64 matrix.
Description:
  Partial pivoting; solve supports multiple RHS columns. Workspace holds
  packed copies and must be disjoint from input/output spans. Outputs
  may overlap inputs and are committed only on success; scratch may
  change on failure. Determinants use a scaled mantissa/exponent product
  to avoid intermediate product overflow; singular determinants are zero.
Returns: BMS_SUCCESS or a shape, workspace, overlap, singular, invalid,
  or non-finite status. A finite determinant may underflow to zero.
Ownership: all descriptors, scalar arrays and scratch are borrowed.
Errors: NULL descriptors/output/workspace assert.
Complexity: O(n^3 + n^2 * right_columns) time for elimination; workspace
  capacity is supplied by workspace_count_get; no allocation or recursion.
*/
extern BMathStatus blaze_matrixndf64_determinant_get(const BMatrixNdConstf64 *matrix, real64 *out, real64 *workspace, size_t workspace_count);

/*
Summary: dispatch blaze_matrixndf_view_make in the configured floating precision.
Returns: the fixed-width operation status; see the nD view contract.
Ownership: pointers are borrowed.
Errors: NULL descriptors/output/workspace assert as in the target operation.
*/
static NEXUS_MAYBE_UNUSED BMathStatus blaze_matrixndf_view_make(f_real *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity,
                                                                BMatrixNdf *out) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return blaze_matrixndf64_view_make(elements, rows, columns, row_stride, capacity, out);
#else
  return blaze_matrixndf32_view_make(elements, rows, columns, row_stride, capacity, out);
#endif
}

/*
Summary: dispatch blaze_matrixndf_const_view_make in the configured floating precision.
Returns: the fixed-width operation status; see the nD view contract.
Ownership: pointers are borrowed.
Errors: NULL descriptors/output/workspace assert as in the target operation.
*/
static NEXUS_MAYBE_UNUSED BMathStatus blaze_matrixndf_const_view_make(const f_real *elements, uint32 rows, uint32 columns, size_t row_stride,
                                                                      size_t capacity, BMatrixNdConstf *out) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return blaze_matrixndf64_const_view_make(elements, rows, columns, row_stride, capacity, out);
#else
  return blaze_matrixndf32_const_view_make(elements, rows, columns, row_stride, capacity, out);
#endif
}

/*
Summary: dispatch blaze_matrixndf_fill in the configured floating precision.
Returns: the fixed-width operation status; see the nD view contract.
Ownership: pointers are borrowed.
Errors: NULL descriptors/output/workspace assert as in the target operation.
*/
static NEXUS_MAYBE_UNUSED BMathStatus blaze_matrixndf_fill(BMatrixNdf *out, f_real value) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return blaze_matrixndf64_fill(out, value);
#else
  return blaze_matrixndf32_fill(out, value);
#endif
}

/*
Summary: dispatch blaze_matrixndf_identity_set in the configured floating precision.
Returns: the fixed-width operation status; see the nD view contract.
Ownership: pointers are borrowed.
Errors: NULL descriptors/output/workspace assert as in the target operation.
*/
static NEXUS_MAYBE_UNUSED BMathStatus blaze_matrixndf_identity_set(BMatrixNdf *out) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return blaze_matrixndf64_identity_set(out);
#else
  return blaze_matrixndf32_identity_set(out);
#endif
}

/*
Summary: dispatch blaze_matrixndf_add in the configured floating precision.
Returns: the fixed-width operation status; see the nD view contract.
Ownership: pointers are borrowed.
Errors: NULL descriptors/output/workspace assert as in the target operation.
*/
static NEXUS_MAYBE_UNUSED BMathStatus blaze_matrixndf_add(const BMatrixNdConstf *a, const BMatrixNdConstf *b, BMatrixNdf *out) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return blaze_matrixndf64_add(a, b, out);
#else
  return blaze_matrixndf32_add(a, b, out);
#endif
}

/*
Summary: dispatch blaze_matrixndf_subtract in the configured floating precision.
Returns: the fixed-width operation status; see the nD view contract.
Ownership: pointers are borrowed.
Errors: NULL descriptors/output/workspace assert as in the target operation.
*/
static NEXUS_MAYBE_UNUSED BMathStatus blaze_matrixndf_subtract(const BMatrixNdConstf *a, const BMatrixNdConstf *b, BMatrixNdf *out) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return blaze_matrixndf64_subtract(a, b, out);
#else
  return blaze_matrixndf32_subtract(a, b, out);
#endif
}

/*
Summary: dispatch blaze_matrixndf_multiply_scalar in the configured floating precision.
Returns: the fixed-width operation status; see the nD view contract.
Ownership: pointers are borrowed.
Errors: NULL descriptors/output/workspace assert as in the target operation.
*/
static NEXUS_MAYBE_UNUSED BMathStatus blaze_matrixndf_multiply_scalar(const BMatrixNdConstf *a, f_real scalar, BMatrixNdf *out) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return blaze_matrixndf64_multiply_scalar(a, scalar, out);
#else
  return blaze_matrixndf32_multiply_scalar(a, scalar, out);
#endif
}

/*
Summary: dispatch blaze_matrixndf_multiply in the configured floating precision.
Returns: the fixed-width operation status; see the nD view contract.
Ownership: pointers are borrowed.
Errors: NULL descriptors/output/workspace assert as in the target operation.
*/
static NEXUS_MAYBE_UNUSED BMathStatus blaze_matrixndf_multiply(const BMatrixNdConstf *a, const BMatrixNdConstf *b, BMatrixNdf *out) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return blaze_matrixndf64_multiply(a, b, out);
#else
  return blaze_matrixndf32_multiply(a, b, out);
#endif
}

/*
Summary: dispatch blaze_matrixndf_transpose in the configured floating precision.
Returns: the fixed-width operation status; see the nD view contract.
Ownership: pointers are borrowed.
Errors: NULL descriptors/output/workspace assert as in the target operation.
*/
static NEXUS_MAYBE_UNUSED BMathStatus blaze_matrixndf_transpose(const BMatrixNdConstf *a, BMatrixNdf *out) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return blaze_matrixndf64_transpose(a, out);
#else
  return blaze_matrixndf32_transpose(a, out);
#endif
}

/*
Summary: dispatch blaze_matrixndf_trace_get in the configured floating precision.
Returns: the fixed-width operation status; see the nD view contract.
Ownership: pointers are borrowed.
Errors: NULL descriptors/output/workspace assert as in the target operation.
*/
static NEXUS_MAYBE_UNUSED BMathStatus blaze_matrixndf_trace_get(const BMatrixNdConstf *a, f_real *out) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return blaze_matrixndf64_trace_get(a, out);
#else
  return blaze_matrixndf32_trace_get(a, out);
#endif
}

/*
Summary: dispatch blaze_matrixndf_workspace_count_get in the configured floating precision.
Returns: the fixed-width operation status; see the nD view contract.
Ownership: pointers are borrowed.
Errors: NULL descriptors/output/workspace assert as in the target operation.
*/
static NEXUS_MAYBE_UNUSED BMathStatus blaze_matrixndf_workspace_count_get(uint32 dimension, uint32 right_columns, size_t *out_count) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return blaze_matrixndf64_workspace_count_get(dimension, right_columns, out_count);
#else
  return blaze_matrixndf32_workspace_count_get(dimension, right_columns, out_count);
#endif
}

/*
Summary: dispatch blaze_matrixndf_solve in the configured floating precision.
Returns: the fixed-width operation status; see the nD view contract.
Ownership: pointers are borrowed.
Errors: NULL descriptors/output/workspace assert as in the target operation.
*/
static NEXUS_MAYBE_UNUSED BMathStatus blaze_matrixndf_solve(const BMatrixNdConstf *matrix, const BMatrixNdConstf *right, BMatrixNdf *out,
                                                            f_real *workspace, size_t workspace_count) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return blaze_matrixndf64_solve(matrix, right, out, workspace, workspace_count);
#else
  return blaze_matrixndf32_solve(matrix, right, out, workspace, workspace_count);
#endif
}

/*
Summary: dispatch blaze_matrixndf_invert in the configured floating precision.
Returns: the fixed-width operation status; see the nD view contract.
Ownership: pointers are borrowed.
Errors: NULL descriptors/output/workspace assert as in the target operation.
*/
static NEXUS_MAYBE_UNUSED BMathStatus blaze_matrixndf_invert(const BMatrixNdConstf *matrix, BMatrixNdf *out, f_real *workspace,
                                                             size_t workspace_count) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return blaze_matrixndf64_invert(matrix, out, workspace, workspace_count);
#else
  return blaze_matrixndf32_invert(matrix, out, workspace, workspace_count);
#endif
}

/*
Summary: dispatch blaze_matrixndf_determinant_get in the configured floating precision.
Returns: the fixed-width operation status; see the nD view contract.
Ownership: pointers are borrowed.
Errors: NULL descriptors/output/workspace assert as in the target operation.
*/
static NEXUS_MAYBE_UNUSED BMathStatus blaze_matrixndf_determinant_get(const BMatrixNdConstf *matrix, f_real *out, f_real *workspace,
                                                                      size_t workspace_count) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return blaze_matrixndf64_determinant_get(matrix, out, workspace, workspace_count);
#else
  return blaze_matrixndf32_determinant_get(matrix, out, workspace, workspace_count);
#endif
}

/*
Summary: borrow a read-only descriptor in the configured precision.
Ownership: descriptors/storage are borrowed.
Errors: NULL descriptors assert.
*/
static NEXUS_MAYBE_UNUSED void blaze_matrixndf_read_view_get(const BMatrixNdf *matrix, BMatrixNdConstf *out) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  blaze_matrixndf64_read_view_get(matrix, out);
#else
  blaze_matrixndf32_read_view_get(matrix, out);
#endif
}

/* Configurable precision routes through the fixed-width implementation. */
#if NEXUS_FLOAT_DOUBLE_PRECISION
typedef BFunctionf64         BFunctionf;
typedef BCalculusResultf64   BCalculusResultf;
typedef BCalculusIntervalf64 BCalculusIntervalf;
#else
typedef BFunctionf32         BFunctionf;
typedef BCalculusResultf32   BCalculusResultf;
typedef BCalculusIntervalf32 BCalculusIntervalf;
#endif

/*
Summary: estimate a first or second derivative with Richardson refinement.
Description:
  order is 1 or 2; step is finite and positive. Uses at most 12
  central-difference levels, two samples each, plus one for order 2.
  Refinement stops at the requested tolerance, evaluation budget, or roundoff.
Returns: a BMathStatus; see the shared numerical-calculus contract.
Ownership: pointers are borrowed; workspace and out must be disjoint.
Errors: NULL function/out (or integration workspace) asserts.
*/
static NEXUS_MAYBE_UNUSED BMathStatus blaze_calculus_differentiate(BFunctionf *function, const void *context, f_real x, f_real step, uint32 order,
                                                                   f_real absolute_tolerance, f_real relative_tolerance, uint32 maximum_evaluations,
                                                                   BCalculusResultf *out) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return blaze_calculus_differentiatef64(function, context, x, step, order, absolute_tolerance, relative_tolerance, maximum_evaluations, out);
#else
  return blaze_calculus_differentiatef32(function, context, x, step, order, absolute_tolerance, relative_tolerance, maximum_evaluations, out);
#endif
}

/*
Summary: integrate over finite bounds with adaptive Gauss-Kronrod 7/15.
Description:
  Reversed bounds negate the answer; equal bounds require no samples.
  Each initial interval costs 15 evaluations and a split costs 30.
  workspace_count must be positive. A max-error heap selects refinements
  in O(log workspace_count). Nodes are interior in exact arithmetic;
  floating rounding can place a sample on an endpoint.
  This is a finite-interval quadrature, not a singularity certification.
Returns: a BMathStatus; see the shared numerical-calculus contract.
Ownership: pointers are borrowed; workspace and out must be disjoint.
Errors: NULL function/out (or integration workspace) asserts.
*/
static NEXUS_MAYBE_UNUSED BMathStatus blaze_calculus_integrate(BFunctionf *function, const void *context, f_real left, f_real right,
                                                               f_real absolute_tolerance, f_real relative_tolerance, uint32 maximum_evaluations,
                                                               BCalculusResultf *out, BCalculusIntervalf *workspace, uint32 workspace_count) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return blaze_calculus_integratef64(function, context, left, right, absolute_tolerance, relative_tolerance, maximum_evaluations, out, workspace,
                                     workspace_count);
#else
  return blaze_calculus_integratef32(function, context, left, right, absolute_tolerance, relative_tolerance, maximum_evaluations, out, workspace,
                                     workspace_count);
#endif
}

/*
Summary: find a bracketed real root with safeguarded secant and bisection.
Description:
  Requires a continuous function with opposite endpoint signs or an
  endpoint root. Each refinement costs one sample. On success the root
  lies within absolute_error of value, subject to the continuity premise.
  Absolute tolerance has x units and relative tolerance scales with x.
Returns: a BMathStatus; see the shared numerical-calculus contract.
Ownership: pointers are borrowed; workspace and out must be disjoint.
Errors: NULL function/out (or integration workspace) asserts.
*/
static NEXUS_MAYBE_UNUSED BMathStatus blaze_calculus_root_find(BFunctionf *function, const void *context, f_real left, f_real right,
                                                               f_real absolute_tolerance, f_real relative_tolerance, uint32 maximum_evaluations,
                                                               BCalculusResultf *out) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return blaze_calculus_root_findf64(function, context, left, right, absolute_tolerance, relative_tolerance, maximum_evaluations, out);
#else
  return blaze_calculus_root_findf32(function, context, left, right, absolute_tolerance, relative_tolerance, maximum_evaluations, out);
#endif
}

/* -------------------------------------------------------------------------- */
/* COLOR                                                                      */
/* -------------------------------------------------------------------------- */

/*
Summary: a colour value independent of its input or output representation.
Description:
  Stores unquantized extended sRGB and straight (unassociated) alpha in
  fixed real64 precision, independent of f_real. Construct through
  blaze_color_from_* and convert through blaze_color_to_*; callers must
  not modify the underscored storage. No allocation or lifetime management.
  Alpha is 0..1. Out-of-gamut RGB components are retained until packing.
  Hue angles use radians. Array converters write three named components
  followed by alpha into four caller-owned real64 elements.
Ownership: a copyable value owned by the caller.
See: adr/0001-unified-color-value
*/
typedef struct BColor {
  real64 _red;
  real64 _green;
  real64 _blue;

  real64 _alpha;
} BColor;

/*
Summary: the reference white at a Lab or LCH representation boundary.
Values:
  BCW_D65  daylight, used by sRGB and the packed colour metrics
  BCW_D50  the reference white used by CSS lab() and lch()
*/
typedef enum BColorWhite {
  BCW_D65,
  BCW_D50,

  BCW_COUNT
} BColorWhite;

/* Summary: initializes a BColor from finite extended sRGB and alpha in 0..1. */
static NEXUS_MAYBE_UNUSED void blaze_color_from_srgb(real64 red, real64 green, real64 blue, real64 alpha, BColor *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Output must be non-NULL");
  NEXUS_PROGRAM_PRECONDITION(red >= -REAL64_MAX_VAL && red <= REAL64_MAX_VAL && green >= -REAL64_MAX_VAL && green <= REAL64_MAX_VAL &&
                                 blue >= -REAL64_MAX_VAL && blue <= REAL64_MAX_VAL && alpha >= 0.0 && alpha <= 1.0,
                             "Components must be finite and alpha in 0..1");

  out->_red   = red;
  out->_green = green;
  out->_blue  = blue;
  out->_alpha = alpha;
}

/* Summary: initializes a BColor from packed 0xRRGGBBAA, including alpha. */
static NEXUS_MAYBE_UNUSED void blaze_color_from_rgba8(uint32 rgba, BColor *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Output must be non-NULL");

  out->_red   = (real64)(rgba >> 24U) / 255.0;
  out->_green = (real64)((rgba >> 16U) & 255U) / 255.0;
  out->_blue  = (real64)((rgba >> 8U) & 255U) / 255.0;
  out->_alpha = (real64)(rgba & 255U) / 255.0;
}

/* Summary: writes extended sRGB red, green, blue and alpha; pointers must be non-NULL. */
static NEXUS_MAYBE_UNUSED void blaze_color_to_srgb(const BColor *color, real64 out[4]) {
  NEXUS_PROGRAM_PRECONDITION(color != NULL && out != NULL, "Arguments must be non-NULL");

  out[0] = color->_red;
  out[1] = color->_green;
  out[2] = color->_blue;
  out[3] = color->_alpha;
}

/*
Summary: initializes a BColor from linear-light sRGB.
Description: linear-light sRGB; finite RGB may lie outside 0..1.
Params: out  receives the colour, with alpha in 0..1
Ownership: out is borrowed for the call; no pointers are retained.
Errors: NULL out, non-finite or out-of-range inputs assert.
*/
extern void blaze_color_from_linear_rgb(real64 red, real64 green, real64 blue, real64 alpha, BColor *out);

/*
Summary: initializes a BColor from HSL.
Description: HSL; finite hue in radians, saturation/lightness in 0..1.
Params: out  receives the colour, with alpha in 0..1
Ownership: out is borrowed for the call; no pointers are retained.
Errors: NULL out, non-finite or out-of-range inputs assert.
*/
extern void blaze_color_from_hsl(real64 hue, real64 saturation, real64 lightness, real64 alpha, BColor *out);

/*
Summary: initializes a BColor from HSV.
Description: HSV; finite hue in radians, saturation/value in 0..1.
Params: out  receives the colour, with alpha in 0..1
Ownership: out is borrowed for the call; no pointers are retained.
Errors: NULL out, non-finite or out-of-range inputs assert.
*/
extern void blaze_color_from_hsv(real64 hue, real64 saturation, real64 value, real64 alpha, BColor *out);

/*
Summary: initializes a BColor from HWB.
Description: HWB; finite hue in radians, whiteness/blackness in 0..1.
  If whiteness plus blackness is at least one, normalizes to grey.
Params: out  receives the colour, with alpha in 0..1
Ownership: out is borrowed for the call; no pointers are retained.
Errors: NULL out, non-finite or out-of-range inputs assert.
*/
extern void blaze_color_from_hwb(real64 hue, real64 whiteness, real64 blackness, real64 alpha, BColor *out);

/*
Summary: initializes a BColor from Lab.
Description: Lab; finite L/a/b and explicit reference white. Nominal L is 0..100.
  D50 is adapted to D65 with Bradford; RGB is not gamut-clipped.
Params: out  receives the colour, with alpha in 0..1
Ownership: out is borrowed for the call; no pointers are retained.
Errors:
  NULL out, non-finite inputs, unrepresentable RGB, alpha outside 0..1 or
  an unknown white assert.
*/
extern void blaze_color_from_lab(real64 lightness, real64 a, real64 b, BColorWhite white, real64 alpha, BColor *out);

/*
Summary: initializes a BColor from LCH.
Description: LCH; finite L and radian hue, finite nonnegative chroma.
  D50 is adapted to D65 with Bradford; RGB is not gamut-clipped.
Params: out  receives the colour, with alpha in 0..1
Ownership: out is borrowed for the call; no pointers are retained.
Errors:
  NULL out, non-finite inputs, unrepresentable RGB or alpha outside 0..1 assert;
  negative chroma or an unknown white asserts.
*/
extern void blaze_color_from_lch(real64 lightness, real64 chroma, real64 hue, BColorWhite white, real64 alpha, BColor *out);

/*
Summary: initializes a BColor from Oklab.
Description: Oklab; finite L/a/b. Nominal L is 0..1.
Params: out  receives the colour, with alpha in 0..1
Ownership: out is borrowed for the call; no pointers are retained.
Errors:
  NULL out, non-finite inputs, unrepresentable RGB or alpha outside 0..1 assert.
*/
extern void blaze_color_from_oklab(real64 lightness, real64 a, real64 b, real64 alpha, BColor *out);

/*
Summary: initializes a BColor from Oklch.
Description: Oklch; finite L and radian hue, finite nonnegative chroma.
Params: out  receives the colour, with alpha in 0..1
Ownership: out is borrowed for the call; no pointers are retained.
Errors:
  NULL out, non-finite inputs, unrepresentable RGB or alpha outside 0..1 assert;
  negative chroma asserts.
*/
extern void blaze_color_from_oklch(real64 lightness, real64 chroma, real64 hue, real64 alpha, BColor *out);

/*
Summary: converts a BColor to linear-light sRGB.
Description: writes linear-light sRGB red, green, blue, then alpha.
Params: out  writes four elements; must not overlap color
Ownership: color and out are borrowed for the call.
Errors: NULL pointers assert.
*/
extern void blaze_color_to_linear_rgb(const BColor *color, real64 out[4]);

/*
Summary: converts a BColor to HSL.
Description: writes hue, saturation, lightness, then alpha.
  Requires in-gamut sRGB; hue is 0..tau (exclusive), zero for grey.
Params: out  writes four elements; must not overlap color
Ownership: color and out are borrowed for the call.
Errors: NULL pointers, out-of-gamut RGB assert.
*/
extern void blaze_color_to_hsl(const BColor *color, real64 out[4]);

/*
Summary: converts a BColor to HSV.
Description: writes hue, saturation, value, then alpha.
  Requires in-gamut sRGB; hue is 0..tau (exclusive), zero for grey.
Params: out  writes four elements; must not overlap color
Ownership: color and out are borrowed for the call.
Errors: NULL pointers, out-of-gamut RGB assert.
*/
extern void blaze_color_to_hsv(const BColor *color, real64 out[4]);

/*
Summary: converts a BColor to HWB.
Description: writes hue, whiteness, blackness, then alpha.
  Requires in-gamut sRGB; hue is 0..tau (exclusive), zero for grey.
Params: out  writes four elements; must not overlap color
Ownership: color and out are borrowed for the call.
Errors: NULL pointers, out-of-gamut RGB assert.
*/
extern void blaze_color_to_hwb(const BColor *color, real64 out[4]);

/*
Summary: converts a BColor to Lab.
Description: writes Lab L, a, b, then alpha.
  Adapts D65 to the requested reference white with Bradford.
Params: out  writes four elements; must not overlap color
Ownership: color and out are borrowed for the call.
Errors: NULL pointers or unknown white assert.
*/
extern void blaze_color_to_lab(const BColor *color, BColorWhite white, real64 out[4]);

/*
Summary: converts a BColor to LCH.
Description: writes LCH lightness, chroma, hue, then alpha.
  Hue is 0..tau (exclusive), zero when chroma is below 1e-12.
  Adapts D65 to the requested reference white with Bradford.
Params: out  writes four elements; must not overlap color
Ownership: color and out are borrowed for the call.
Errors: NULL pointers or unknown white assert.
*/
extern void blaze_color_to_lch(const BColor *color, BColorWhite white, real64 out[4]);

/*
Summary: converts a BColor to Oklab.
Description: writes Oklab L, a, b, then alpha.
Params: out  writes four elements; must not overlap color
Ownership: color and out are borrowed for the call.
Errors: NULL pointers assert.
*/
extern void blaze_color_to_oklab(const BColor *color, real64 out[4]);

/*
Summary: converts a BColor to Oklch.
Description: writes Oklch lightness, chroma, hue, then alpha.
  Hue is 0..tau (exclusive), zero when chroma is below 1e-12.
Params: out  writes four elements; must not overlap color
Ownership: color and out are borrowed for the call.
Errors: NULL pointers assert.
*/
extern void blaze_color_to_oklch(const BColor *color, real64 out[4]);

/* Summary: packs a BColor as 0xRRGGBBAA, clamping RGB and rounding to bytes. */
static NEXUS_MAYBE_UNUSED uint32 blaze_color_to_rgba8(const BColor *color) {
  uint32 red;
  uint32 green;
  uint32 blue;
  uint32 opacity;

  NEXUS_PROGRAM_PRECONDITION(color != NULL, "Colour must be non-NULL");

  red     = (uint32)((blaze_numerics_clampf64(color->_red, 0.0, 1.0) * 255.0) + 0.5);
  green   = (uint32)((blaze_numerics_clampf64(color->_green, 0.0, 1.0) * 255.0) + 0.5);
  blue    = (uint32)((blaze_numerics_clampf64(color->_blue, 0.0, 1.0) * 255.0) + 0.5);
  opacity = (uint32)((color->_alpha * 255.0) + 0.5);

  return (red << 24U) | (green << 16U) | (blue << 8U) | opacity;
}

/*
Summary: converts one finite linear-light sRGB channel to encoded sRGB.
Description: odd extension preserves the sign of negative channels.
Returns: the encoded component, without gamut clipping.
*/
extern real64 blaze_color_srgb_encode_get(real64 linear);

/*
Summary: converts one encoded sRGB channel to linear light.
Description: odd extension preserves the sign of negative channels.
Returns: the linear-light component, without gamut clipping.
*/
extern real64 blaze_color_srgb_decode_get(real64 encoded);

/*
Summary: composites a BColor foreground over a BColor background.
Description:
  Source-over in encoded sRGB with straight alpha, consistent with the
  packed sRGB operation. Supports translucent backgrounds. A fully
  transparent result has zero RGB. Output may alias either input.
Ownership: all pointers are borrowed for the call.
Errors: NULL pointers assert.
*/
extern void blaze_color_composite(const BColor *foreground, const BColor *background, BColor *out);

/*
Summary: gets WCAG relative luminance from an opaque in-gamut BColor.
Returns: luminance in 0..1, without byte quantization.
Ownership: color is borrowed for the call.
Errors: NULL, translucent or out-of-gamut color asserts.
*/
extern real64 blaze_color_luminance_get(const BColor *color);

/*
Summary: gets the WCAG contrast ratio of two opaque in-gamut BColor values.
Returns: contrast in 1..21, independent of order.
Ownership: inputs are borrowed for the call.
Errors: NULL, translucent or out-of-gamut inputs assert.
*/
extern real64 blaze_color_wcag_contrast_get(const BColor *first, const BColor *second);

/*
Summary: gets signed APCA 0.0.98G-4g contrast of opaque in-gamut BColor values.
Returns: signed Lc; positive for dark text on a light background.
Ownership: inputs are borrowed for the call.
Errors: NULL, translucent or out-of-gamut inputs assert.
*/
extern real64 blaze_color_apca_contrast_get(const BColor *text, const BColor *background);

/*
Summary: gets the CIEDE2000 difference of two opaque BColor values under D65.
Returns: nonnegative difference without byte quantization.
Ownership: inputs are borrowed for the call.
Errors:
  NULL or translucent inputs assert. Converted Lab must have L in 0..100
  and a/b in -200..200, as required by blaze_color_lab_delta_e_2000_get.
*/
extern real64 blaze_color_delta_e_2000_get(const BColor *first, const BColor *second);

/* ---------------------------------------------------------------------------- */
/* PACKED sRGB AND RAW Lab BOUNDARIES                                            */
/* ---------------------------------------------------------------------------- */

/*
Summary: composites a packed 0xRRGGBBAA sRGB foreground over an opaque background.
Description: source-over in encoded sRGB, rounded to the nearest channel byte; the result is opaque.
Returns: the packed opaque result.
Errors: a non-opaque background asserts.
*/
extern uint32 blaze_color_srgb_composite(uint32 foreground, uint32 background);

/*
Summary: the WCAG relative luminance of packed opaque 0xRRGGBBAA sRGB, in 0..1.
Returns: relative luminance, with the WCAG 2.2 0.04045 transfer breakpoint.
Errors: a non-opaque colour asserts; composite it onto the intended backdrop first.
*/
extern real64 blaze_color_srgb_luminance_get(uint32 color);

/*
Summary: the WCAG contrast ratio of two packed opaque sRGB colours, in 1..21.
Returns: the luminance contrast ratio, independent of argument order.
Errors: a non-opaque colour asserts; composite it onto the intended backdrop first.
*/
extern real64 blaze_color_srgb_wcag_contrast_get(uint32 first, uint32 second);

/*
Summary: APCA 0.0.98G-4g contrast of opaque packed sRGB text over background.
Description: follows the Myndex soft-black clamp, polarity exponents, low clip and offsets. This is a contrast metric, not a font-size conformance test.
Returns: signed Lc, positive for dark text on light, negative for light text on dark.
Errors: a non-opaque colour asserts; composite it onto the intended backdrop first.
*/
extern real64 blaze_color_srgb_apca_contrast_get(uint32 text, uint32 background);

/*
Summary: CIEDE2000 difference of two CIELAB colours under the same reference white, kL=kC=kH=1.
Description: colour separation, not a measure of text legibility. Implements the zero-chroma and hue-wrap cases from Sharma, Wu and Dalal (2005).
Params: first, second  borrowed arrays of L, a, b under the same white
Returns: the nonnegative colour difference.
Ownership: inputs are borrowed for the call.
Errors: NULL inputs or non-finite or out-of-range components assert; L must be 0..100 and a/b -200..200.
*/
extern real64 blaze_color_lab_delta_e_2000_get(const real64 first[3], const real64 second[3]);

/*
Summary: CIEDE2000 difference of two opaque packed sRGB colours, using D65 and unit weighting factors.
Returns: nonnegative colour difference.
Errors: a non-opaque colour asserts.
*/
extern real64 blaze_color_srgb_delta_e_2000_get(uint32 first, uint32 second);

/* -------------------------------------------------------------------------- */
/* NOISE                                                                      */
/* -------------------------------------------------------------------------- */

/*
Summary: identifies the algorithm family stored in BNoiseGenerator.
Description: initialization selects the kind and any required union member.
Values:
  BNGK_PERLIN   original and improved Perlin sampling
  BNGK_SIMPLEX  Simplex sampling using only the shared permutation
  BNGK_VALUE    value sampling using a randomized scalar table
  BNGK_VORONOI  one feature point per integer cell
  BNGK_VORONOI_ORIGINAL  Poisson counts clamped to 1..9 per cell
  BNGK_COUNT    kind count sentinel; not an initialized generator kind
*/
typedef enum BNoiseGeneratorKind {
  BNGK_PERLIN,
  BNGK_SIMPLEX,
  BNGK_VALUE,
  BNGK_VORONOI,
  BNGK_VORONOI_ORIGINAL,

  BNGK_COUNT
} BNoiseGeneratorKind;

/*
Summary: selects how value noise blends the eight lattice values of a cell.
Values:
  BNI_LINEAR   weight t; continuous values, derivatives jump at cell faces
  BNI_CUBIC    weight t*t*(3-2t); continuous first derivatives
  BNI_QUINTIC  weight t*t*t*(t*(6t-15)+10); continuous second derivatives
  BNI_COUNT    sentinel; not an interpolation
*/
typedef enum BNoiseInterpolation {
  BNI_LINEAR,
  BNI_CUBIC,
  BNI_QUINTIC,

  BNI_COUNT
} BNoiseInterpolation;

/*
Summary: caller-owned tagged state for a noise generator.
Description:
  Initialize through the intended algorithm's API before sampling. The
  permutation table is shared state; algorithm-specific data occupies the
  member of _noise_generator_data selected by kind. Underscored fields are
  private working storage exposed only for inline or stack allocation.
  Perlin initialization selects BNGK_PERLIN and fills the _perlin_original
  union member with 256 normalized real64 gradients. Both Perlin samplers
  use that kind; improved sampling reads only the shared permutation.
  Simplex initialization selects BNGK_SIMPLEX and uses no union data.
  Value initialization selects BNGK_VALUE and fills the _value union member
  with 256 random real64 scalars in [-1, 1) and quintic interpolation.
  Both Voronoi variants use _voronoi seed state; the simple variant also
  stores its feature jitter, and the original variant eight cumulative count
  probabilities. Neither uses permutations.
  Perlin and value initialization set a repeat period of 256 on every axis;
  _period is meaningful for those two kinds only.
  The Perlin gradient table still occupies 6 KiB of the union's storage.
  The private _seed supplies dimension-dependent gradient streams without
  a retained 256-by-dimensions gradient table. Existing 3D sampling is unchanged.
Fields: kind  selected by initialization; callers may inspect but must not edit
Ownership: owns no heap resources and retains no borrowed pointers; no destroy
  operation is required. Caller keeps the storage alive while sampling.
Thread-safety: initialization, reinitialization and the *_set functions require
  exclusive access. A configured generator supports concurrent read-only
  sampling.
*/
typedef struct BNoiseGenerator {
  uint8  _permutation_table[256];
  uint64 _seed; /* Dimension-dependent gradient stream; initialized by every initializer. */

  BNoiseGeneratorKind kind;
  union {
    struct {
      BVector3f64 _gradient_table[256];
    } _perlin_original;
    struct {
      real64              _value_table[256];
      BNoiseInterpolation _interpolation;
    } _value;
    struct {
      uint64 _seed;
      real64 _jitter;
      real64 _count_cdf[8];
    } _voronoi;
  } _noise_generator_data;

  uint16  _period[3];
  boolean _initialized;
} BNoiseGenerator;

/*
Summary: initializes a BNoiseGenerator for both Perlin sampling algorithms.
Description:
  Sets kind to BNGK_PERLIN and activates _noise_generator_data._perlin_original.
  Builds and shuffles all 256 permutation entries using local SplitMix64
  state, discarded after initialization. Rejection sampling draws nonzero
  points within the unit ball and normalizes them into gradients.
  All table entries are assigned before the initialized flag is set.
  The same seed produces the same tables within the same floating-point
  environment; no system entropy is acquired.
Params: generator  borrowed output storage; need not be zero-initialized
Ownership: completed state remains inside generator; no resources to release.
Errors:
  NULL generator is a programmer error (asserts). SplitMix64 does not exhaust;
  any RNG/shuffle failure violates the initialization invariant and panics
  with its full error chain, including in release builds.
Thread-safety: caller excludes all other access during initialization.
Complexity: expected O(256) work; rejection has no fixed retry limit.
  No workspace allocation.
*/
extern void blaze_noise_perlin_initialize(BNoiseGenerator *generator, uint64 seed);

/*
Summary: samples original 3D Perlin noise using normalized stored gradients.
Description:
  Evaluates all eight lattice corners with cubic t*t*(3-2*t) fading and
  trilinear interpolation. Values and first derivatives are continuous
  across lattice boundaries; second derivatives can jump. Integer lattice
  coordinates sample to zero. The field repeats every 256 lattice units
  along each axis unless blaze_noise_period_set shortens an axis. Returns
  raw noise, without remapping into [0, 1] or normalizing amplitude to
  [-1, 1].
  Floors remain floating-point until offsets are computed, then reduce
  modulo the axis period before integer conversion. Negative and large finite
  inputs are supported. Input precision can erase fractional detail or make
  x+period round unexpectedly at large magnitudes; lost coordinate bits are
  not restored.
Params: generator  borrowed initialized BNGK_PERLIN state; never advanced
Returns: a finite deterministic real64 noise value for finite coordinates.
Ownership: generator remains caller-owned; nothing is retained.
Errors: NULL/uninitialized generator, a kind other than BNGK_PERLIN,
  or non-finite x, y, or z asserts.
Thread-safety: safe for concurrent sampling of an initialized generator;
  initialization or external mutation must not overlap sampling.
Complexity: O(1) time and storage; no allocation or I/O.
See: blaze_noise_perlin_initialize, blaze_noise_perlin_improved_generate
*/
extern real64 blaze_noise_perlin_generate(const BNoiseGenerator *generator, real64 x, real64 y, real64 z);

/*
Summary: samples improved 3D Perlin noise using fixed edge gradients.
Description:
  Uses the permutation to select signed edge directions, quintic
  t*t*t*(t*(6*t-15)+10) fading, and trilinear interpolation of all eight
  corners. Values and first and second derivatives are continuous across
  lattice boundaries. The random-gradient table is not read.
  Integer lattice points yield zero; each axis repeats every 256 units, or
  after the shorter period set by blaze_noise_period_set.
  Finite coordinate handling, precision limits, and raw amplitude semantics
  are the same as blaze_noise_perlin_generate. Cubing uses multiplication.
Params: generator  borrowed initialized BNGK_PERLIN state; never advanced
Returns: a finite deterministic real64 noise value for finite coordinates.
Ownership: generator remains caller-owned; nothing is retained.
Errors: NULL/uninitialized generator, a kind other than BNGK_PERLIN,
  or non-finite x, y, or z asserts.
Thread-safety: safe for concurrent sampling of an initialized generator;
  initialization or external mutation must not overlap sampling.
Complexity: O(1) time and storage; no allocation or I/O.
See: blaze_noise_perlin_initialize, blaze_noise_perlin_generate
*/
extern real64 blaze_noise_perlin_improved_generate(const BNoiseGenerator *generator, real64 x, real64 y, real64 z);

/*
Summary: initializes a BNoiseGenerator for 3D Simplex sampling.
Description:
  Selects BNGK_SIMPLEX and shuffles all 256 permutation entries with local
  SplitMix64 state. No union member is accessed; gradients are fixed in the
  sampler. The initialized flag is set only after the permutation is ready.
  Repeated seeds reproduce the same permutation; no system entropy is used.
Params: generator  borrowed output storage; need not be zero-initialized
Ownership: completed state remains inside generator; no resources to release.
Errors: NULL generator asserts. Any shuffle failure violates the internal
  non-exhausting SplitMix64 invariant and panics with its full error chain
  in every build.
Thread-safety: caller excludes all other access during initialization.
Complexity: O(256) work; no workspace allocation.
*/
extern void blaze_noise_simplex_initialize(BNoiseGenerator *generator, uint64 seed);

/*
Summary: samples 3D Simplex noise at four tetrahedron corners.
Description:
  Skews by 1/3, unskews by 1/6, and ranks origin offsets to select the
  tetrahedron. The shared x-then-y-then-z permutation hash selects one of
  12 signed edge gradients. Each contribution uses the fourth power of
  max(0, 0.6 - squared distance); the sum is scaled by 32, without clamping
  or remapping to [0, 1]. Ordinary Cartesian integer points need not be zero.
  The permutation period is 256 in skewed lattice coordinates. A Cartesian
  axis shift of 768 maps to lattice shifts (1024, 256, 256), up to axis
  order, so each input is reduced modulo 768 before skewing if necessary.
  This avoids overflow and out-of-range casts for all finite inputs.
  Floating-point roundoff remains; lost input precision is not restored.
Params: generator  borrowed initialized BNGK_SIMPLEX state; never advanced
Returns: a finite deterministic real64 noise value for finite coordinates.
Ownership: generator remains caller-owned; nothing is retained.
Errors: NULL/uninitialized generator, a kind other than BNGK_SIMPLEX,
  or non-finite x, y, or z asserts.
Thread-safety: safe for concurrent read-only sampling; initialization or
  external mutation must not overlap sampling.
Complexity: O(1) time and storage; no allocation or I/O.
See: blaze_noise_simplex_initialize
*/
extern real64 blaze_noise_simplex_generate(const BNoiseGenerator *generator, real64 x, real64 y, real64 z);

/*
Summary: initializes a BNoiseGenerator for 3D value noise.
Description:
  Selects BNGK_VALUE and activates _noise_generator_data._value. A local
  SplitMix64 stream shuffles all 256 permutation entries, then draws 256
  real64 lattice values in [-1, 1). No gradient vectors are generated.
  Interpolation starts as BNI_QUINTIC and every axis period as 256.
  All entries are assigned before the initialized flag is set. The same
  seed reproduces tables within the same floating-point environment;
  no system entropy is used.
Params: generator  borrowed output storage; need not be zero-initialized
Ownership: completed state remains inside generator; no resources to release.
Errors: NULL generator asserts. Unexpected shuffle/RNG failure violates the
  non-exhausting SplitMix64 invariant and panics with its full error chain
  in every build.
Thread-safety: caller excludes all other access during initialization.
Complexity: O(256) work; no workspace allocation.
*/
extern void blaze_noise_value_initialize(BNoiseGenerator *generator, uint64 seed);

/*
Summary: samples 3D value noise with the generator's interpolation weights.
Description:
  Hashes all eight Cartesian lattice corners with the same permutation
  scheme as Perlin, reads their stored scalars, and interpolates along X,
  Y, then Z. The default quintic weight t*t*t*(t*(6*t-15)+10) gives
  continuous values and first and second derivatives across cell boundaries;
  blaze_noise_value_interpolation_set selects cheaper, less smooth weights.
  Integer lattice points yield their hashed stored value. Each axis repeats
  every 256 units, or after the shorter period set by blaze_noise_period_set.
  Output stays within the stored corner range, subject to floating-point
  roundoff; it is not remapped into [0, 1]. Negative and large finite inputs
  use the same safe floor/modulo scheme and precision limits as
  blaze_noise_perlin_generate. No gradient union member is read.
Params: generator  borrowed initialized BNGK_VALUE state; never advanced
Returns: a finite deterministic real64 noise value for finite coordinates.
Ownership: generator remains caller-owned; nothing is retained.
Errors: NULL/uninitialized generator, a kind other than BNGK_VALUE,
  or non-finite x, y, or z asserts.
Thread-safety: safe for concurrent read-only sampling; initialization or
  external mutation must not overlap sampling.
Complexity: O(1) time and storage; no allocation or I/O.
See: blaze_noise_value_initialize
*/
extern real64 blaze_noise_value_generate(const BNoiseGenerator *generator, real64 x, real64 y, real64 z);

/*
Summary: selects a built-in distance for Voronoi sampling.
Values:
  BNDM_EUCLIDEAN          square root of the sum of squared displacements
  BNDM_SQUARED_EUCLIDEAN  sum of squared displacements; outputs stay squared
  BNDM_MANHATTAN          sum of absolute displacements
  BNDM_CHEBYSHEV          maximum absolute displacement
  BNDM_MINKOWSKI          Lp norm with a finite exponent p >= 1
  BNDM_COUNT              sentinel; not a distance method
*/
typedef enum BNoiseDistanceMethod {
  BNDM_EUCLIDEAN,
  BNDM_SQUARED_EUCLIDEAN,
  BNDM_MANHATTAN,
  BNDM_CHEBYSHEV,
  BNDM_MINKOWSKI,

  BNDM_COUNT
} BNoiseDistanceMethod;

/*
Summary: evaluates a custom distance from sample to feature point.
Description:
  Displacements are signed, in cell units. Return a deterministic finite,
  nonnegative distance, in the same units as the lower-bound callback.
Params: user_data  borrowed context; may be NULL; never retained
Returns: distance used directly for ordering and returned without rescaling.
Ownership: no ownership transfer; callback and context live through sampling.
Thread-safety: concurrent sampling requires a thread-safe callback/context.
*/
typedef real64 BNoiseDistanceFunction(real64 displacement_x, real64 displacement_y, real64 displacement_z, void *user_data);

/*
Summary: bounds a custom distance over an unbounded set of displacements.
Description:
  Inputs are finite, nonnegative minimum absolute displacements. Return a
  finite, nonnegative lower bound valid for EVERY signed displacement with
  abs(dx) >= minimum_x, abs(dy) >= minimum_y, abs(dz) >= minimum_z.
  This covers all sign combinations, not just the positive octant. For a
  norm monotone in absolute components, evaluating that norm on the three
  minima is a valid bound. Rotated/other metrics must provide their own
  conservative bound. Incorrect bounds can omit nearer points and cannot
  be detected generally. A bound of zero is valid but may prevent completion.
Params: user_data  the same borrowed context passed to the distance callback
Returns: a lower bound in the custom distance's units.
Ownership: nothing is retained or transferred.
Thread-safety: concurrent sampling requires a thread-safe callback/context.
*/
typedef real64 BNoiseDistanceLowerBoundFunction(real64 minimum_x, real64 minimum_y, real64 minimum_z, void *user_data);

/*
Summary: the largest number of nearest features one Voronoi search returns.
*/
#define BLAZE_NOISE_VORONOI_RANK_MAX 8U

/*
Summary: one feature point found by a Voronoi search.
Description:
  A search returns features ordered nearest first, so element n-1 is F_n and
  distances satisfy F1 <= F2 <= ... in the selected distance's units. F2-F1
  gives the cell-boundary pattern; it is not the geometric distance to a
  boundary. displacement points from the sample to the feature, in cell units.
  identifier is a pseudorandom 64-bit value drawn with the feature: constant
  across that feature's region, stable for a seed, and not collision-free.
  Equal distances rank in a fixed order: cell shells outward from the
  containing cell, cell offsets lexicographically (x, y, z) within a shell,
  then the feature's index within its cell.
Ownership: plain caller-owned values; no pointers or resources.
*/
typedef struct BNoiseVoronoiFeature {
  real64      distance;
  uint64      identifier;
  BVector3f64 displacement;
} BNoiseVoronoiFeature;

/*
Summary: the NOIS facility for noise input, callback, and search failures.
*/
#define BLAZE_ERROR_NOISE_FACILITY NEXUS_PROGRAM_ERROR_FACILITY_IDENTIFIER_CREATE((uint32)'N', (uint32)'O', (uint32)'I', (uint32)'S')

/*
Summary: categories of recoverable noise-generation failures.
*/
typedef enum BNoiseErrorCategory {
  BNEC_INPUT,
  BNEC_CALLBACK,
  BNEC_SEARCH,
  BNEC_VALUE,

  BNEC_COUNT
} BNoiseErrorCategory;

/*
Summary: typed input, callback, search, and composed-value errors for noise APIs.
*/
#define BLAZE_NOISE_ERROR_LIST(X, library, facility)                                                                                                 \
  X(BLAZE_ERROR_NOISE_INVALID_DISTANCE, (uint32)BNEC_INPUT, 1u, library, facility)                                                                   \
  X(BLAZE_ERROR_NOISE_INVALID_DENSITY, (uint32)BNEC_INPUT, 2u, library, facility)                                                                    \
  X(BLAZE_ERROR_NOISE_COORDINATE_RANGE, (uint32)BNEC_INPUT, 3u, library, facility)                                                                   \
  X(BLAZE_ERROR_NOISE_INVALID_SEARCH_LIMIT, (uint32)BNEC_INPUT, 4u, library, facility)                                                               \
  X(BLAZE_ERROR_NOISE_INVALID_DISTANCE_RESULT, (uint32)BNEC_CALLBACK, 5u, library, facility)                                                         \
  X(BLAZE_ERROR_NOISE_SEARCH_LIMIT, (uint32)BNEC_SEARCH, 6u, library, facility)                                                                      \
  X(BLAZE_ERROR_NOISE_INVALID_FEATURE_COUNT, (uint32)BNEC_INPUT, 7u, library, facility)                                                              \
  X(BLAZE_ERROR_NOISE_INVALID_JITTER, (uint32)BNEC_INPUT, 8u, library, facility)                                                                     \
  X(BLAZE_ERROR_NOISE_INVALID_INTERPOLATION, (uint32)BNEC_INPUT, 9u, library, facility)                                                              \
  X(BLAZE_ERROR_NOISE_INVALID_PERIOD, (uint32)BNEC_INPUT, 10u, library, facility)                                                                    \
  X(BLAZE_ERROR_NOISE_INVALID_COMPOSITION, (uint32)BNEC_INPUT, 11u, library, facility)                                                               \
  X(BLAZE_ERROR_NOISE_VALUE_RANGE, (uint32)BNEC_VALUE, 12u, library, facility)                                                                       \
  X(BLAZE_ERROR_NOISE_INVALID_GRID, (uint32)BNEC_INPUT, 13u, library, facility)                                                                      \
  X(BLAZE_ERROR_NOISE_OUTPUT_CAPACITY, (uint32)BNEC_INPUT, 14u, library, facility)                                                                   \
  X(BLAZE_ERROR_NOISE_INVALID_SITES, (uint32)BNEC_INPUT, 15u, library, facility)                                                                     \
  X(BLAZE_ERROR_NOISE_INVALID_DIMENSION, (uint32)BNEC_INPUT, 16u, library, facility)                                                                 \
  X(BLAZE_ERROR_NOISE_WORKSPACE_CAPACITY, (uint32)BNEC_INPUT, 17u, library, facility)

NEXUS_ERROR_FACILITY_DEFINE(BNoiseError, BLAZE_ERROR_LIBRARY_IDENTIFIER, BLAZE_ERROR_NOISE_FACILITY, BLAZE_NOISE_ERROR_LIST)

/*
Summary: rasterizes a 2D Euclidean Voronoi diagram from explicit pixel sites.
Description:
  Writes the nearest site's zero-based input index at y*width + x. Squared
  distances use exact 64-bit integer arithmetic. Equal distances choose the
  lowest input index, including duplicate sites. A rectangle whose corners
  choose the same site is filled without querying its interior: Euclidean
  nearest-site regions are convex. Other rectangles subdivide, including
  one-pixel-wide strips. Output doubles as a corner cache; no heap allocation
  or caller workspace is needed. The explicit-site field is distinct from
  the seeded, unbounded 3D noise generators.
  Nonempty dimensions are at most INT32_MAX_VAL; sites lie inside the image.
  A zero width or height succeeds without reading sites or writing output.
Params: sites  site_count borrowed integer pixel positions
  site_count  positive for a nonempty image; duplicates are permitted
  out_site_indices  output_capacity uint32 elements; NULL only if empty
  output_capacity  available elements, not bytes
Ownership: retains nothing. Output must not alias sites.
Errors:
  NULL nonempty arrays assert. Oversized dimensions, product or output byte
  size return GLOBAL_BLAZE_ERROR_NOISE_INVALID_GRID. Empty/oversized site
  arrays or out-of-image sites return GLOBAL_BLAZE_ERROR_NOISE_INVALID_SITES.
  Insufficient capacity returns GLOBAL_BLAZE_ERROR_NOISE_OUTPUT_CAPACITY.
  Output remains untouched on every failure.
Thread-safety: safe with immutable sites and caller-exclusive output.
Complexity: O(width*height*site_count) worst-case, with fewer site searches in
  coherent regions; O(width*height + site_count) best-case. Fixed 1504-byte
  rectangle stack; no allocation or I/O.
See: blaze_noise_voronoi_generate, adr/0002-adaptive-voronoi-diagrams
*/
NEXUS_NODISCARD extern NexusError *blaze_noise_voronoi_diagram_generate(const BVector2i32 *sites, uint32 site_count, uint32 width, uint32 height,
                                                                        uint32 *out_site_indices, uint_large output_capacity);

/*
Summary: initializes one-point-per-cell 3D Voronoi noise from a seed.
Description:
  Selects BNGK_VORONOI and stores the seed and a jitter of 1 in _voronoi.
  Each integer cell hashes its signed 64-bit coordinates, encoded as
  little-endian words, with seeded XXH3-64. That cell hash seeds local
  SplitMix64, which produces one feature offset in [0, 1)^3 followed by the
  feature identifier. blaze_noise_voronoi_jitter_set pulls offsets toward
  the cell center. No RNG, permutation, or feature table is retained.
  Reinitialization replaces the active algorithm.
Params: generator  borrowed output storage; need not be zero-initialized
Ownership: no heap resources; no destroy operation is needed.
Errors: NULL generator asserts.
Thread-safety: initialization requires exclusive access to generator.
Complexity: O(1); no allocation or I/O.
*/
extern void blaze_noise_voronoi_initialize(BNoiseGenerator *generator, uint64 seed);

/*
Summary: initializes Worley's original clamped-Poisson 3D Voronoi variant.
Description:
  Selects BNGK_VORONOI_ORIGINAL. Each cell derives its own SplitMix64 stream
  as in the simple variant. Its first draw selects a Poisson count clamped
  to 1..9; subsequent draws place that many independent offsets in [0, 1)^3,
  each followed by its identifier. Jitter does not apply: pulling Poisson
  points toward the center would stack them on one position.
  mean_feature_count is the Poisson mean BEFORE clamping, not the resulting
  mean density. Worley reports using about 4; 3 gives a sparser field. Eight
  cumulative probabilities are computed once; no sampling-time exp or count
  table allocation is needed. This follows the paper's practical clamped
  variant, not an unbounded Poisson process with empty cells, or its
  historical RNG.
Params: generator  borrowed output storage; unchanged on failure
Returns: Nexus success or a typed noise error; caller must inspect it.
Ownership: no heap resources; no destroy operation is needed.
Errors: NULL generator asserts. Nonpositive/non-finite mean returns
  GLOBAL_BLAZE_ERROR_NOISE_INVALID_DENSITY.
Thread-safety: initialization requires exclusive access to generator.
Complexity: O(1) time and storage; no workspace allocation or I/O.
*/
NEXUS_NODISCARD extern NexusError *blaze_noise_voronoi_original_initialize(BNoiseGenerator *generator, uint64 seed, real64 mean_feature_count);

/*
Summary: finds the nearest Voronoi features using an enum-selected distance.
Description:
  Writes F1..F_feature_count, nearest first, for either Voronoi variant.
  Searches outward from the containing cell, pruning cells by the box their
  feature can occupy (narrowed by jitter). Terminates only when every
  unvisited cell is too far to improve the last requested rank, so asking
  for fewer ranks searches fewer cells.
  Euclidean comparisons use squared distances and take square roots only for
  the returned features. Squared Euclidean returns squared units. Minkowski
  uses scaled powers to avoid overflow for large exponents, and skips them
  for cells and features that a cheaper norm already excludes.
  Both distributions place at least one point in every cell. For all listed
  metrics with p >= 1 and every rank up to BLAZE_NOISE_VORONOI_RANK_MAX, a
  radius-five cap suffices; search usually stops sooner.
  Coordinates must have signed-64-bit floors with five cells of margin on
  each side. Negative coordinates are supported; no periodic wrap is added.
  Input precision lost at large magnitudes cannot be recovered.
Params: generator  borrowed initialized Voronoi or original-Voronoi state
  minkowski_exponent  finite p >= 1 for BNDM_MINKOWSKI; otherwise ignored
  feature_count  ranks to find, in [1, BLAZE_NOISE_VORONOI_RANK_MAX]
  out_features  borrowed output of feature_count elements; must not alias
    generator; unchanged on failure
Ownership: nothing is retained; output contains only values.
Errors:
  NULL storage, uninitialized state, or another generator kind asserts.
  Invalid method/exponent returns GLOBAL_BLAZE_ERROR_NOISE_INVALID_DISTANCE.
  Every other failure comes from the underlying search and arrives wrapped in
  a forwarding marker, with its code along the contained_error chain: a
  feature_count outside its range is
  GLOBAL_BLAZE_ERROR_NOISE_INVALID_FEATURE_COUNT, non-finite or out-of-range
  coordinates are GLOBAL_BLAZE_ERROR_NOISE_COORDINATE_RANGE, and the rest
  follow blaze_noise_voronoi_generate_custom.
Thread-safety: concurrent read-only sampling is safe; no generator mutation.
Complexity: bounded O(1) work and storage; no workspace allocation or I/O.
  Cell points are drawn with Nexus's inline SplitMix64, so sampling cannot
  fail on random draws. Error calls inherit Nexus's lazy per-thread
  diagnostic setup.
See: blaze_noise_voronoi_initialize, blaze_noise_voronoi_original_initialize
*/
NEXUS_NODISCARD extern NexusError *blaze_noise_voronoi_generate(const BNoiseGenerator *generator, real64 x, real64 y, real64 z,
                                                                BNoiseDistanceMethod distance_method, real64 minkowski_exponent, uint32 feature_count,
                                                                BNoiseVoronoiFeature *out_features);

/*
Summary: finds the nearest Voronoi features using a custom distance and bound.
Description:
  Uses the same deterministic features and center-out search as the built-in
  API, with distances returned directly in the callbacks' units. Both
  callbacks are required and must be pure: which cells and features they are
  asked about, and in what order, is not part of this contract, so an invalid
  result is reported only for a displacement the search actually measures.
  Per-cell and outside-shell bounds prove the global F1..F_feature_count
  result; a fixed radius alone is not assumed sufficient for arbitrary
  metrics. No approximate or partial result is returned on exhaustion.
  lower_bound is also asked about whole rows and planes of cells, with a zero
  minimum on each axis left free, and a bound at or above the worst kept
  distance skips them all.
  max_search_radius is in [1, INT32_MAX_VAL-1], measured in integer cells.
  Floors must fit int64 and leave that many cells of margin at both limits.
  A valid but weak bound, including a constant zero, may exhaust the limit.
Params: generator  borrowed initialized Voronoi or original-Voronoi state
  distance  borrowed callback; signed sample-to-feature displacements
  lower_bound  borrowed callback satisfying BNoiseDistanceLowerBoundFunction
  user_data  borrowed context for both callbacks; may be NULL; not retained
  feature_count  ranks to find, in [1, BLAZE_NOISE_VORONOI_RANK_MAX]
  out_features  borrowed output of feature_count elements; must not alias
    generator or context; unchanged on failure
Ownership: callbacks/context need remain alive only during this call.
Errors:
  NULL required storage/callbacks, uninitialized state, or another kind asserts.
  Invalid radius returns GLOBAL_BLAZE_ERROR_NOISE_INVALID_SEARCH_LIMIT;
  a feature_count outside its range returns
  GLOBAL_BLAZE_ERROR_NOISE_INVALID_FEATURE_COUNT; non-finite or out-of-range
  coordinates return GLOBAL_BLAZE_ERROR_NOISE_COORDINATE_RANGE; negative or
  non-finite callback outputs return
  GLOBAL_BLAZE_ERROR_NOISE_INVALID_DISTANCE_RESULT; unproven results at the
  cap return GLOBAL_BLAZE_ERROR_NOISE_SEARCH_LIMIT.
Thread-safety: generator is read-only; callbacks/context govern concurrent use.
Complexity: O((2*max_search_radius+1)^3) cell visits, at most nine features per
  cell, O(1) storage. No workspace allocation or I/O; callbacks may add costs.
*/
NEXUS_NODISCARD extern NexusError *blaze_noise_voronoi_generate_custom(const BNoiseGenerator *generator, real64 x, real64 y, real64 z,
                                                                       BNoiseDistanceFunction           *distance,
                                                                       BNoiseDistanceLowerBoundFunction *lower_bound, void *user_data,
                                                                       uint32 max_search_radius, uint32 feature_count,
                                                                       BNoiseVoronoiFeature *out_features);

/*
Summary: sets how far simple Voronoi features may stray from their cell center.
Description:
  Each feature offset becomes 0.5 + jitter*(r - 0.5) for its random offset r.
  At 0 every feature sits at its cell center, giving a regular grid; at 1,
  the initialization default, features occupy the whole cell. Identifiers do
  not change. The search narrows its bounds to match, so smaller jitter
  prunes more cells.
Params: jitter  in [0, 1]
Errors:
  NULL, uninitialized, or non-BNGK_VORONOI state asserts. A jitter outside
  [0, 1] returns GLOBAL_BLAZE_ERROR_NOISE_INVALID_JITTER and leaves the
  generator unchanged.
Thread-safety: requires exclusive access to generator.
See: blaze_noise_voronoi_initialize
*/
NEXUS_NODISCARD extern NexusError *blaze_noise_voronoi_jitter_set(BNoiseGenerator *generator, real64 jitter);

/*
Summary: selects the interpolation weights of a value noise generator.
Description: initialization selects BNI_QUINTIC. Lattice values are unchanged.
Errors:
  NULL, uninitialized, or non-BNGK_VALUE state asserts. An unknown
  interpolation returns GLOBAL_BLAZE_ERROR_NOISE_INVALID_INTERPOLATION and
  leaves the generator unchanged.
Thread-safety: requires exclusive access to generator.
See: blaze_noise_value_initialize
*/
NEXUS_NODISCARD extern NexusError *blaze_noise_value_interpolation_set(BNoiseGenerator *generator, BNoiseInterpolation interpolation);

/*
Summary: makes Perlin or value noise tile after a whole number of lattice units.
Description:
  The field satisfies N(p + period) = N(p) along each axis, to floating-point
  roundoff, by wrapping lattice indices before hashing. Initialization uses
  256, the largest period the permutation table supports. Applies to both
  Perlin samplers of a BNGK_PERLIN generator and to value noise. Simplex and
  Voronoi generators have no configurable period.
  A period of 1 makes every lattice corner on that axis identical.
Params: period_x, period_y, period_z  each in [1, 256]
Errors:
  NULL, uninitialized, or any other generator kind asserts. A period outside
  [1, 256] returns GLOBAL_BLAZE_ERROR_NOISE_INVALID_PERIOD and leaves the
  generator unchanged.
Thread-safety: requires exclusive access to generator.
*/
NEXUS_NODISCARD extern NexusError *blaze_noise_period_set(BNoiseGenerator *generator, uint32 period_x, uint32 period_y, uint32 period_z);

/* -------------------------------------------------------------------------- */
/* DIMENSIONAL NOISE                                                          */
/* -------------------------------------------------------------------------- */

/*
Summary: caller-owned scratch arrays shared by all N-dimensional samplers.
Description:
  Query counts with blaze_noise_workspace_requirements_get. Capacities are
  element counts, not bytes; bind both arrays explicitly before use. Samplers
  overwrite scratch without relying on initial contents. There is no fixed
  dimension cap: requests fail only when dimension/storage arithmetic cannot
  be represented. Time complexity can still make large dimensions impractical.
Ownership: borrows both arrays for each call; no allocation or retention.
Thread-safety: each concurrent sample needs exclusive workspace arrays.
*/
typedef struct BNoiseWorkspace {
  real64    *real_values;
  uint_large real_capacity;
  int64     *integer_values;
  uint_large integer_capacity;
} BNoiseWorkspace;

/*
Summary: computes scratch element counts for every N-dimensional noise family.
Params: out_real_count, out_integer_count  required distinct outputs; zero on failure
Ownership: no retention or transfer.
Errors: NULL or identical outputs assert. Zero dimensions or unrepresentable
  scratch byte sizes return GLOBAL_BLAZE_ERROR_NOISE_INVALID_DIMENSION.
Complexity: O(1); currently 12*dimensions reals and 3*dimensions integers.
*/
NEXUS_NODISCARD extern NexusError *blaze_noise_workspace_requirements_get(uint_large dimensions, uint_large *out_real_count,
                                                                          uint_large *out_integer_count);

/*
Summary: the sampling contract shared by dimensional lattice and Simplex APIs.
Description:
  Generate true dimensional fields, rather than 3D slices. At dimension 3,
  lattice and Simplex samplers reproduce the existing scalar API exactly.
  New dimensional entry points return NexusError plus an output value.
  All coordinates must be finite. Perlin/value periods use the generator's
  first three axis periods; subsequent axes repeat every 256 lattice units.
  Original Perlin uses seed/hash-derived normalized hypercube gradients;
  improved Perlin uses signed gradients with one zero component (signs only
  in 1D). Neither gradient family claims isotropy in arbitrary dimensions.
  Simplex ranks offsets in a regular N-simplex and visits dimensions+1
  corners, with radial support squared 0.5 and scale 32 outside 1D/3D.
  In 1D it uses the ordinary integer lattice, support squared 1 and scale 2.
  The existing 3D Simplex kernel retains support squared 0.6. High-dimensional
  Simplex support can leave zero-valued regions; values are not normalized.
Params: generator  borrowed state initialized for the selected algorithm
  coordinates  dimensions borrowed real64 coordinates
  workspace  exclusive scratch meeting blaze_noise_workspace_requirements_get
  out_value  required output; unchanged on failure; must not alias any input
Ownership: nothing is retained; scratch must not alias inputs or output.
Errors:
  NULL pointers/arrays, uninitialized or wrong-kind state assert. Invalid
  dimensions return GLOBAL_BLAZE_ERROR_NOISE_INVALID_DIMENSION, insufficient
  scratch returns GLOBAL_BLAZE_ERROR_NOISE_WORKSPACE_CAPACITY, and non-finite
  coordinates or unrepresentable Simplex skew return
  GLOBAL_BLAZE_ERROR_NOISE_COORDINATE_RANGE.
Thread-safety: generator is read-only; workspace/output must be exclusive.
Complexity: lattice O(dimensions*2^dimensions), Simplex O(dimensions^2);
  O(dimensions) scratch, no algorithm-owned allocation or I/O. Gradients are
  drawn with Nexus's inline SplitMix64, so sampling cannot fail on random
  draws; error calls inherit lazy diagnostic setup. The callback type is also
  usable to select a dimensional sampler without per-coordinate dispatch.
*/
typedef NexusError *BNoiseSampleNdFunction(const BNoiseGenerator *generator, const real64 *coordinates, uint_large dimensions,
                                           BNoiseWorkspace *workspace, real64 *out_value);

/*
Summary: samples perlin noise in runtime-selected dimensions.
Description: follows BNoiseSampleNdFunction, including its errors and ownership.
*/
NEXUS_NODISCARD extern NexusError *blaze_noise_perlin_generate_nd(const BNoiseGenerator *generator, const real64 *coordinates, uint_large dimensions,
                                                                  BNoiseWorkspace *workspace, real64 *out_value);

/*
Summary: samples native 1D perlin noise using fixed stack scratch.
Description: follows blaze_noise_perlin_generate_nd at dimension 1;
  the same pointer/state assertions and coordinate errors apply.
Params: out_value  borrowed output; unchanged on failure
Ownership: borrows generator/output; retains nothing.
*/
NEXUS_NODISCARD extern NexusError *blaze_noise_perlin_generate_1d(const BNoiseGenerator *generator, real64 x, real64 *out_value);

/*
Summary: samples native 2D perlin noise using fixed stack scratch.
Description: follows blaze_noise_perlin_generate_nd at dimension 2;
  the same pointer/state assertions and coordinate errors apply.
Params: out_value  borrowed output; unchanged on failure
Ownership: borrows generator/output; retains nothing.
*/
NEXUS_NODISCARD extern NexusError *blaze_noise_perlin_generate_2d(const BNoiseGenerator *generator, real64 x, real64 y, real64 *out_value);

/*
Summary: samples perlin improved noise in runtime-selected dimensions.
Description: follows BNoiseSampleNdFunction, including its errors and ownership.
*/
NEXUS_NODISCARD extern NexusError *blaze_noise_perlin_improved_generate_nd(const BNoiseGenerator *generator, const real64 *coordinates,
                                                                           uint_large dimensions, BNoiseWorkspace *workspace, real64 *out_value);

/*
Summary: samples native 1D perlin improved noise using fixed stack scratch.
Description: follows blaze_noise_perlin_improved_generate_nd at dimension 1;
  the same pointer/state assertions and coordinate errors apply.
Params: out_value  borrowed output; unchanged on failure
Ownership: borrows generator/output; retains nothing.
*/
NEXUS_NODISCARD extern NexusError *blaze_noise_perlin_improved_generate_1d(const BNoiseGenerator *generator, real64 x, real64 *out_value);

/*
Summary: samples native 2D perlin improved noise using fixed stack scratch.
Description: follows blaze_noise_perlin_improved_generate_nd at dimension 2;
  the same pointer/state assertions and coordinate errors apply.
Params: out_value  borrowed output; unchanged on failure
Ownership: borrows generator/output; retains nothing.
*/
NEXUS_NODISCARD extern NexusError *blaze_noise_perlin_improved_generate_2d(const BNoiseGenerator *generator, real64 x, real64 y, real64 *out_value);

/*
Summary: samples simplex noise in runtime-selected dimensions.
Description: follows BNoiseSampleNdFunction, including its errors and ownership.
*/
NEXUS_NODISCARD extern NexusError *blaze_noise_simplex_generate_nd(const BNoiseGenerator *generator, const real64 *coordinates, uint_large dimensions,
                                                                   BNoiseWorkspace *workspace, real64 *out_value);

/*
Summary: samples native 1D simplex noise using fixed stack scratch.
Description: follows blaze_noise_simplex_generate_nd at dimension 1;
  the same pointer/state assertions and coordinate errors apply.
Params: out_value  borrowed output; unchanged on failure
Ownership: borrows generator/output; retains nothing.
*/
NEXUS_NODISCARD extern NexusError *blaze_noise_simplex_generate_1d(const BNoiseGenerator *generator, real64 x, real64 *out_value);

/*
Summary: samples native 2D simplex noise using fixed stack scratch.
Description: follows blaze_noise_simplex_generate_nd at dimension 2;
  the same pointer/state assertions and coordinate errors apply.
Params: out_value  borrowed output; unchanged on failure
Ownership: borrows generator/output; retains nothing.
*/
NEXUS_NODISCARD extern NexusError *blaze_noise_simplex_generate_2d(const BNoiseGenerator *generator, real64 x, real64 y, real64 *out_value);

/*
Summary: samples value noise in runtime-selected dimensions.
Description: follows BNoiseSampleNdFunction, including its errors and ownership.
*/
NEXUS_NODISCARD extern NexusError *blaze_noise_value_generate_nd(const BNoiseGenerator *generator, const real64 *coordinates, uint_large dimensions,
                                                                 BNoiseWorkspace *workspace, real64 *out_value);

/*
Summary: samples native 1D value noise using fixed stack scratch.
Description: follows blaze_noise_value_generate_nd at dimension 1;
  the same pointer/state assertions and coordinate errors apply.
Params: out_value  borrowed output; unchanged on failure
Ownership: borrows generator/output; retains nothing.
*/
NEXUS_NODISCARD extern NexusError *blaze_noise_value_generate_1d(const BNoiseGenerator *generator, real64 x, real64 *out_value);

/*
Summary: samples native 2D value noise using fixed stack scratch.
Description: follows blaze_noise_value_generate_nd at dimension 2;
  the same pointer/state assertions and coordinate errors apply.
Params: out_value  borrowed output; unchanged on failure
Ownership: borrows generator/output; retains nothing.
*/
NEXUS_NODISCARD extern NexusError *blaze_noise_value_generate_2d(const BNoiseGenerator *generator, real64 x, real64 y, real64 *out_value);

/*
Summary: an N-dimensional Voronoi feature; displacement storage is separate.
Description: ordering and identifiers follow BNoiseVoronoiFeature.
Ownership: plain caller-owned values; no retained pointers.
*/
typedef struct BNoiseVoronoiFeatureNd {
  real64 distance;
  uint64 identifier;
} BNoiseVoronoiFeatureNd;

/*
Summary: evaluates an N-dimensional custom metric or conservative box bound.
Description:
  A point callback receives signed displacements. A lower-bound callback
  receives nonnegative minimum absolute displacements and must bound EVERY
  signed vector with at least those absolute components. Return a finite,
  nonnegative value in consistent units, as BNoiseDistanceLowerBoundFunction.
Params: displacements  dimensions borrowed values, valid only during the call
  user_data  borrowed context; may be NULL
Returns: distance or lower bound, according to the callback's role.
Ownership: retains nothing; must not modify displacements or workspace.
Thread-safety: callback/context govern concurrent use.
*/
typedef real64 BNoiseDistanceNdFunction(const real64 *displacements, uint_large dimensions, void *user_data);

/*
Summary: searches seeded Voronoi/Worley features with an N-dimensional metric.
Description:
  Both generator variants, jitter, rank ordering, tie order, cell hashing and
  search proofs follow the existing 3D APIs. At dimension 3 the same callback
  metric and radius reproduce the old search. Displacements are rank-major:
  out_displacements[rank*dimensions + axis]. No dimension cap is imposed.
  Each shell visits O((2*radius+1)^dimensions) cells in the worst case. As in
  the 3D custom search, callbacks must be pure and an invalid result is only
  reported where measured. lower_bound is also asked about groups of cells
  sharing their leading axes, with a zero minimum on each axis left free, and
  a bound at or above the worst kept distance skips the whole group, so a
  tight bound pays off more the more dimensions there are.
Params: coordinates  dimensions borrowed finite positions with int64 floors
  distance, lower_bound  required borrowed callbacks
  user_data  borrowed callback context; may be NULL
  max_search_radius  [1, INT32_MAX_VAL-1]; caller's explicit search budget
  feature_count  [1, BLAZE_NOISE_VORONOI_RANK_MAX]
  out_features  feature_count borrowed outputs; unchanged on failure
  out_displacements  displacement_capacity real64 elements; unchanged on failure
  workspace  exclusive scratch from blaze_noise_workspace_requirements_get
Ownership: retains nothing; outputs, inputs and workspace must not alias.
Errors:
  NULL required storage/callbacks or uninitialized/wrong-kind generator assert.
  Dimension/workspace errors follow BNoiseSampleNdFunction. Invalid ranks,
  radius, coordinates/margins, callback results and exhausted search return
  the same typed noise errors as blaze_noise_voronoi_generate_custom.
  Insufficient displacement capacity returns
  GLOBAL_BLAZE_ERROR_NOISE_OUTPUT_CAPACITY. No partial feature set is written.
Thread-safety: generator is read-only; callbacks and scratch govern concurrency.
Complexity: exponential cell search, O(dimensions*feature_count) storage.
*/
NEXUS_NODISCARD extern NexusError *blaze_noise_voronoi_generate_custom_nd(const BNoiseGenerator *generator, const real64 *coordinates,
                                                                          uint_large dimensions, BNoiseDistanceNdFunction *distance,
                                                                          BNoiseDistanceNdFunction *lower_bound, void *user_data,
                                                                          uint32 max_search_radius, uint32 feature_count,
                                                                          BNoiseVoronoiFeatureNd *out_features, real64 *out_displacements,
                                                                          uint_large displacement_capacity, BNoiseWorkspace *workspace);

/*
Summary: searches N-dimensional Voronoi/Worley with a built-in distance.
Description:
  Uses blaze_noise_voronoi_generate_custom_nd's storage, search budget and
  failure contract. Euclidean comparisons stay squared until final output.
  Dimension 3 reproduces the existing sampler when the budget suffices.
Params: minkowski_exponent  finite p >= 1 only for BNDM_MINKOWSKI
Ownership: all pointers are borrowed; nothing is retained.
Errors: invalid distance/exponent returns GLOBAL_BLAZE_ERROR_NOISE_INVALID_DISTANCE;
  all other assertions and errors follow blaze_noise_voronoi_generate_custom_nd.
*/
NEXUS_NODISCARD extern NexusError *blaze_noise_voronoi_generate_nd(const BNoiseGenerator *generator, const real64 *coordinates, uint_large dimensions,
                                                                   BNoiseDistanceMethod distance_method, real64 minkowski_exponent,
                                                                   uint32 max_search_radius, uint32 feature_count,
                                                                   BNoiseVoronoiFeatureNd *out_features, real64 *out_displacements,
                                                                   uint_large displacement_capacity, BNoiseWorkspace *workspace);

/*
Summary: searches native 1D Voronoi/Worley with fixed stack scratch.
Description: uses blaze_noise_voronoi_generate_nd with radius dimensions+rank.
  Writes BNoiseVoronoiFeature values with unused displacement axes zero.
Params: generator  borrowed Voronoi or original-Worley state
  out_features  feature_count outputs; unchanged on failure; must not alias state
Ownership: retains nothing; no caller scratch is needed.
Errors: pointer/state assertions, invalid metric/exponent/rank and coordinate
  errors follow blaze_noise_voronoi_generate_nd.
*/
NEXUS_NODISCARD extern NexusError *blaze_noise_voronoi_generate_1d(const BNoiseGenerator *generator, real64 x, BNoiseDistanceMethod distance_method,
                                                                   real64 minkowski_exponent, uint32 feature_count,
                                                                   BNoiseVoronoiFeature *out_features);

/*
Summary: searches native 2D Voronoi/Worley with fixed stack scratch.
Description: uses blaze_noise_voronoi_generate_nd with radius dimensions+rank.
  Writes BNoiseVoronoiFeature values with unused displacement axes zero.
Params: generator  borrowed Voronoi or original-Worley state
  out_features  feature_count outputs; unchanged on failure; must not alias state
Ownership: retains nothing; no caller scratch is needed.
Errors: pointer/state assertions, invalid metric/exponent/rank and coordinate
  errors follow blaze_noise_voronoi_generate_nd.
*/
NEXUS_NODISCARD extern NexusError *blaze_noise_voronoi_generate_2d(const BNoiseGenerator *generator, real64 x, real64 y,
                                                                   BNoiseDistanceMethod distance_method, real64 minkowski_exponent,
                                                                   uint32 feature_count, BNoiseVoronoiFeature *out_features);

/* -------------------------------------------------------------------------- */
/* NOISE COMPOSITION                                                          */
/* -------------------------------------------------------------------------- */

/*
Summary: the sampling signature every composable noise field implements.
Description:
  Writes the field's value at (x, y, z) to out_value. Layers reach their
  child through this signature, so a user-written function composes exactly
  like a built-in one. Return NEXUS_PROGRAM_ERROR_SUCCESS() after writing the
  value, or a failure without writing it.
Params: context  the source's borrowed context; meaning is the function's own
  out_value  written only on success
Ownership: borrows context for the call; retains nothing.
Errors:
  implementation-defined typed errors. Test success with
  error->code == GLOBAL_NEXUS_ERROR_SUCCESS. Layers pass a failure upward
  with NEXUS_PROGRAM_ERRORS_FORWARD, so the outermost code of a failure is
  usually GLOBAL_NEXUS_ERROR_FORWARD; the codes named by the built-in
  sources and layers below sit along its contained_error chain.
Thread-safety: concurrent sampling requires a function and context that
  support concurrent reads.
*/
typedef NexusError *BNoiseSampleFunction(const void *context, real64 x, real64 y, real64 z, real64 *out_value);

/*
Summary: a regular 3D sampling grid, including rotated planes and volumes.
Description:
  Position (x, y, z) is evaluated in this order: origin + x*step_x, then
  + y*step_y, then + z*step_z, component by component in real64 arithmetic.
  Output index is (z*height + y)*width + x: X varies fastest. Indices are
  converted to real64; very large indices can lose integer precision.
  Any zero dimension means an empty grid. Use height/depth of 1 for a line
  and depth of 1 for a plane. All vectors must be finite for nonempty grids.
  Steps may be negative or zero; no coordinate array is needed.
Ownership: plain caller-owned descriptor; nothing is retained.
*/
typedef struct BNoiseGrid {
  BVector3f64 origin;
  BVector3f64 step_x;
  BVector3f64 step_y;
  BVector3f64 step_z;

  uint_large width;
  uint_large height;
  uint_large depth;
} BNoiseGrid;

/*
Summary: an optional bulk kernel for a composable noise field.
Description:
  Implements the same values and order as repeated scalar sampling. Called
  only for nonempty, validated buffers. Stop at the first failure, leaving
  a valid prefix of *out_completed values and the entire suffix untouched.
  Success must set *out_completed to count; failure must set it below count.
Params: context  borrowed source context; may be NULL
  coordinates  borrowed array of count positions; do not modify
  out_values  borrowed array with room for count values
  out_completed  out; initialized to zero before calling the kernel
Ownership: retains nothing; output must not alias inputs, context or count.
Errors: same typed errors as the source's scalar function.
Thread-safety: same requirements as BNoiseSampleFunction.
*/
typedef NexusError *BNoiseSampleBatchFunction(const void *context, const BVector3f64 *coordinates, uint_large count, real64 *out_values,
                                              uint_large *out_completed);

/*
Summary: an optional regular-grid kernel for a composable noise field.
Description:
  Uses BNoiseGrid coordinate arithmetic and output ordering. Called only
  for a nonempty grid whose dimensions, finite vectors and output capacity
  have been validated. Generated coordinates can still overflow: stop with
  GLOBAL_BLAZE_ERROR_NOISE_COORDINATE_RANGE before writing that element.
  Completion, suffix preservation and scalar equivalence follow
  BNoiseSampleBatchFunction, with count = width*height*depth.
Params: context  borrowed source context; may be NULL
  grid  borrowed descriptor; do not modify
  out_values  borrowed output with room for the whole grid
  out_completed  out; initialized to zero before calling the kernel
Ownership: retains nothing; output must not alias inputs, context or count.
Errors: coordinate overflow or the source's scalar errors.
Thread-safety: same requirements as BNoiseSampleFunction.
*/
typedef NexusError *BNoiseSampleGridFunction(const void *context, const BNoiseGrid *grid, real64 *out_values, uint_large *out_completed);

/*
Summary: a composable noise field with scalar and optional bulk kernels.
Description:
  A small value, copied freely. The context is a generator or a caller-owned
  layer struct, and each layer holds its child source by value, so a
  composition is a chain of caller-owned structs with no allocation.
  Construct custom sources with blaze_noise_source_make, then optionally
  assign sample_batch and sample_grid. NULL bulk kernels select scalar
  fallback. All fields must be initialized, including the optional ones;
  assigning only sample/context to uninitialized storage is invalid.
  Build one from the inside out: generator source, then layers around it. Layer
  parameters are read at every sample, so editing a layer takes effect
  without rebuilding the sources above it. A layer must not appear among its
  own descendants; such a cycle recurses without end.
Ownership: borrows context, which must outlive every sample taken through
  this source or through any layer built on it.
Thread-safety: concurrent sampling is safe for built-in sources and layers
  while nobody modifies a generator or layer struct in the chain.
*/
typedef struct BNoiseSource {
  BNoiseSampleFunction *sample;
  const void           *context;

  BNoiseSampleBatchFunction *sample_batch;
  BNoiseSampleGridFunction  *sample_grid;
} BNoiseSource;

/* Summary: binds a scalar callback/context and explicitly disables bulk kernels. */
static NEXUS_MAYBE_UNUSED BNoiseSource blaze_noise_source_make(BNoiseSampleFunction *sample, const void *context) {
  BNoiseSource source;

  NEXUS_PROGRAM_PRECONDITION(sample != NULL, "Noise source must have a sample function");

  source.sample       = sample;
  source.context      = context;
  source.sample_batch = NULL;
  source.sample_grid  = NULL;

  return source;
}

/* Summary: samples a composed noise field; see BNoiseSampleFunction for errors. */
static NEXUS_MAYBE_UNUSED NEXUS_NODISCARD NexusError *blaze_noise_source_generate(BNoiseSource source, real64 x, real64 y, real64 z,
                                                                                  real64 *out_value) {
  NEXUS_PROGRAM_PRECONDITION(source.sample != NULL, "Noise source must have a sample function");
  NEXUS_PROGRAM_PRECONDITION(out_value != NULL, "Noise output must not be NULL");

  return source.sample(source.context, x, y, z, out_value);
}

/*
Summary: generates a packed array of samples from arbitrary coordinates.
Description:
  Dispatches once to sample_batch when provided, otherwise calls the scalar
  callback in input order. Allocates no workspace. An empty batch succeeds
  without invoking callbacks. Stops on the first failed sample; only the
  completed prefix is written, including when the callback returns an error.
Params: coordinates  count positions; may be NULL only when count is zero
  count  number of samples; both arrays' byte sizes must fit uint_large
  out_values  room for output_capacity values; NULL only for an empty batch
  output_capacity  available number of real64 elements
  out_completed  required output; zero on validation failure
Ownership: retains nothing. Output arrays and out_completed must not alias
  one another, coordinates, or any state reachable through source.
Errors:
  Missing scalar callback, NULL out_completed or NULL nonempty arrays assert.
  Insufficient capacity or unrepresentable array byte sizes return
  GLOBAL_BLAZE_ERROR_NOISE_OUTPUT_CAPACITY without writing output values.
  Scalar/kernel failures propagate through contained_error.
Thread-safety: same requirements as BNoiseSource; output is caller-exclusive.
Complexity: O(count) source evaluations in fallback, O(1) auxiliary storage.
See: BNoiseSampleBatchFunction, blaze_noise_source_generate_grid
*/
NEXUS_NODISCARD extern NexusError *blaze_noise_source_generate_batch(BNoiseSource source, const BVector3f64 *coordinates, uint_large count,
                                                                     real64 *out_values, uint_large output_capacity, uint_large *out_completed);

/*
Summary: generates a packed line, plane or volume without a coordinate buffer.
Description:
  Dispatches once to sample_grid when provided, otherwise uses the scalar
  callback in BNoiseGrid order. No workspace allocation or intermediate
  image is needed. sample_batch is not used by the grid fallback.
  Empty grids succeed without invoking callbacks or checking vector values.
  Stops at the first failed sample, preserving the unfinished output suffix.
Params: grid  required borrowed descriptor
  out_values  room for output_capacity values; NULL only for an empty grid
  output_capacity  available number of real64 elements
  out_completed  required output; zero on validation failure
Ownership: retains nothing. Output and out_completed must not alias each
  other, grid, or any state reachable through source.
Errors:
  Missing scalar callback, NULL grid/out_completed or NULL nonempty output
  asserts. Dimension/product/byte-size overflow or non-finite grid vectors
  return GLOBAL_BLAZE_ERROR_NOISE_INVALID_GRID. Insufficient capacity returns
  GLOBAL_BLAZE_ERROR_NOISE_OUTPUT_CAPACITY. Both leave output untouched.
  Generated-coordinate overflow returns GLOBAL_BLAZE_ERROR_NOISE_COORDINATE_RANGE
  with the completed prefix intact. Source failures propagate with context.
Thread-safety: same requirements as BNoiseSource; output is caller-exclusive.
Complexity: O(width*height*depth) source evaluations in fallback, O(1) storage.
See: BNoiseGrid, BNoiseSampleGridFunction
*/
NEXUS_NODISCARD extern NexusError *blaze_noise_source_generate_grid(BNoiseSource source, const BNoiseGrid *grid, real64 *out_values,
                                                                    uint_large output_capacity, uint_large *out_completed);

/*
Summary: wraps a Perlin generator as a source of original Perlin noise.
Description:
  Sampling matches blaze_noise_perlin_generate, except that non-finite
  coordinates, which a composition can produce, are returned as errors.
Params: generator  borrowed initialized BNGK_PERLIN state
Returns: a source whose context is generator.
Ownership: borrows generator for the lifetime of the source.
Errors:
  NULL, uninitialized, or non-BNGK_PERLIN state asserts. Sampling returns
  GLOBAL_BLAZE_ERROR_NOISE_COORDINATE_RANGE for non-finite coordinates.
*/
extern BNoiseSource blaze_noise_source_make_perlin(const BNoiseGenerator *generator);

/*
Summary: wraps a Perlin generator as a source of improved Perlin noise.
Description: as blaze_noise_source_make_perlin, using the improved sampler.
Params: generator  borrowed initialized BNGK_PERLIN state
Returns: a source whose context is generator.
Ownership: borrows generator for the lifetime of the source.
Errors:
  NULL, uninitialized, or non-BNGK_PERLIN state asserts. Sampling returns
  GLOBAL_BLAZE_ERROR_NOISE_COORDINATE_RANGE for non-finite coordinates.
*/
extern BNoiseSource blaze_noise_source_make_perlin_improved(const BNoiseGenerator *generator);

/*
Summary: wraps a Simplex generator as a noise source.
Description: as blaze_noise_source_make_perlin, using the Simplex sampler.
Params: generator  borrowed initialized BNGK_SIMPLEX state
Returns: a source whose context is generator.
Ownership: borrows generator for the lifetime of the source.
Errors:
  NULL, uninitialized, or non-BNGK_SIMPLEX state asserts. Sampling returns
  GLOBAL_BLAZE_ERROR_NOISE_COORDINATE_RANGE for non-finite coordinates.
*/
extern BNoiseSource blaze_noise_source_make_simplex(const BNoiseGenerator *generator);

/*
Summary: wraps a value noise generator as a noise source.
Description: as blaze_noise_source_make_perlin, using the value sampler.
Params: generator  borrowed initialized BNGK_VALUE state
Returns: a source whose context is generator.
Ownership: borrows generator for the lifetime of the source.
Errors:
  NULL, uninitialized, or non-BNGK_VALUE state asserts. Sampling returns
  GLOBAL_BLAZE_ERROR_NOISE_COORDINATE_RANGE for non-finite coordinates.
*/
extern BNoiseSource blaze_noise_source_make_value(const BNoiseGenerator *generator);

/*
Summary: selects the scalar a Voronoi source derives from its feature search.
Values:
  BNVO_DISTANCE       F_rank, the distance to the rank-th nearest feature
  BNVO_DIFFERENCE     F2 - F1; rank is ignored
  BNVO_FEATURE_VALUE  the rank-th feature's identifier mapped to [0, 1),
    constant across that feature's region
  BNVO_COUNT          sentinel; not an output
*/
typedef enum BNoiseVoronoiOutput {
  BNVO_DISTANCE,
  BNVO_DIFFERENCE,
  BNVO_FEATURE_VALUE,

  BNVO_COUNT
} BNoiseVoronoiOutput;

/*
Summary: caller-owned settings that turn a Voronoi search into a scalar field.
Description:
  Fill with blaze_noise_voronoi_source_initialize, then change fields. With
  distance NULL the built-in distance_method is used and the three remaining
  custom fields are ignored. A non-NULL distance selects the custom search,
  which also needs lower_bound and max_search_radius.
Fields:
  generator           an initialized Voronoi or original-Voronoi generator
  output              which scalar to derive; default BNVO_DISTANCE
  rank                1 for F1 (default) up to BLAZE_NOISE_VORONOI_RANK_MAX
  distance_method     default BNDM_EUCLIDEAN
  minkowski_exponent  used by BNDM_MINKOWSKI only; default 2
  distance            custom distance, or NULL (default)
  lower_bound         bound for the custom distance; default NULL
  user_data           context for both callbacks; default NULL
  max_search_radius   custom search limit in cells; default 8
Ownership: borrows generator and user_data while sources built on it are used.
*/
typedef struct BNoiseVoronoiSource {
  const BNoiseGenerator *generator;
  BNoiseVoronoiOutput    output;
  uint32                 rank;

  BNoiseDistanceMethod distance_method;
  real64               minkowski_exponent;

  BNoiseDistanceFunction           *distance;
  BNoiseDistanceLowerBoundFunction *lower_bound;
  void                             *user_data;
  uint32                            max_search_radius;
} BNoiseVoronoiSource;

/* Summary: fills a Voronoi source with Euclidean F1 defaults. */
static NEXUS_MAYBE_UNUSED void blaze_noise_voronoi_source_initialize(BNoiseVoronoiSource *voronoi_source, const BNoiseGenerator *generator) {
  NEXUS_PROGRAM_PRECONDITION(voronoi_source != NULL, "Voronoi source settings must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(generator != NULL, "Voronoi source generator must not be NULL");

  voronoi_source->generator          = generator;
  voronoi_source->output             = BNVO_DISTANCE;
  voronoi_source->rank               = 1U;
  voronoi_source->distance_method    = BNDM_EUCLIDEAN;
  voronoi_source->minkowski_exponent = 2.0;
  voronoi_source->distance           = NULL;
  voronoi_source->lower_bound        = NULL;
  voronoi_source->user_data          = NULL;
  voronoi_source->max_search_radius  = 8U;
}

/*
Summary: wraps Voronoi source settings as a noise source.
Params: voronoi_source  borrowed settings, read at every sample
Returns: a source whose context is voronoi_source.
Ownership: borrows voronoi_source and everything it points to.
Errors:
  NULL settings or generator asserts, as do an uninitialized or non-Voronoi
  generator and a custom distance without a lower bound, when sampled.
  Sampling returns GLOBAL_BLAZE_ERROR_NOISE_INVALID_COMPOSITION for an
  unknown output, GLOBAL_BLAZE_ERROR_NOISE_INVALID_FEATURE_COUNT for a rank
  outside its range, and otherwise the errors of
  blaze_noise_voronoi_generate or blaze_noise_voronoi_generate_custom.
*/
extern BNoiseSource blaze_noise_voronoi_source_make(const BNoiseVoronoiSource *voronoi_source);

/*
Summary: rotates, scales and offsets coordinates, then scales and shifts values.
Description:
  Evaluates amplitude * N(frequency * R p + spatial_offset) + bias, where R is
  the 3x3 matrix whose rows are rotation_rows. R is applied as given; supply
  an orthonormal matrix for a pure rotation. Higher frequency makes smaller
  features. spatial_offset is in the child's coordinate space.
Fields:
  source          the field being transformed
  rotation_rows   rows of R; default identity
  spatial_offset  added after rotation and frequency; default zero
  frequency       coordinate multiplier; default 1
  amplitude       value multiplier; default 1
  bias            added to the value; default 0
Ownership: holds source by value and borrows its context.
*/
typedef struct BNoiseTransform {
  BNoiseSource source;

  BVector3f64 rotation_rows[3];
  BVector3f64 spatial_offset;
  real64      frequency;

  real64 amplitude;
  real64 bias;
} BNoiseTransform;

/* Summary: fills a transform that leaves source unchanged. */
static NEXUS_MAYBE_UNUSED void blaze_noise_transform_initialize(BNoiseTransform *transform, BNoiseSource source) {
  NEXUS_PROGRAM_PRECONDITION(transform != NULL, "Noise transform must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(source.sample != NULL, "Noise transform needs a source");

  transform->source           = source;
  transform->rotation_rows[0] = blaze_vector3f64_make(1.0, 0.0, 0.0);
  transform->rotation_rows[1] = blaze_vector3f64_make(0.0, 1.0, 0.0);
  transform->rotation_rows[2] = blaze_vector3f64_make(0.0, 0.0, 1.0);
  transform->spatial_offset   = blaze_vector3f64_make(0.0, 0.0, 0.0);
  transform->frequency        = 1.0;
  transform->amplitude        = 1.0;
  transform->bias             = 0.0;
}

/*
Summary: wraps a transform as a noise source.
Params: transform  borrowed layer, read at every sample
Returns: a source whose context is transform.
Ownership: borrows transform.
Errors:
  NULL transform or a transform without a source asserts. Sampling returns
  GLOBAL_BLAZE_ERROR_NOISE_COORDINATE_RANGE if the transformed coordinates
  are not finite, GLOBAL_BLAZE_ERROR_NOISE_VALUE_RANGE if the result is not
  finite, and otherwise the child's errors.
*/
extern BNoiseSource blaze_noise_transform_source_make(const BNoiseTransform *transform);

/*
Summary: the largest octave count a fractal layer accepts.
*/
#define BLAZE_NOISE_OCTAVE_COUNT_MAX 32U

/*
Summary: fractal Brownian motion: octaves of one source at rising frequency.
Description:
  With f = frequency, L = lacunarity and r = persistence, sums
  r^i * N(f L^i p) for i in [0, octaves), then multiplies by amplitude. When
  normalized, the sum is first divided by the sum of r^i, which keeps the
  child's bounds (scaled by amplitude) whatever the octave count; it does not
  remap any generator into [0, 1]. Octaves are sampled at the same origin,
  so lattice noise that is zero at integer points stays zero at p = 0.
Fields:
  source       the field being layered
  octaves      in [1, BLAZE_NOISE_OCTAVE_COUNT_MAX]; default 1
  frequency    first octave's coordinate multiplier; default 1
  amplitude    overall value multiplier; default 1
  lacunarity   frequency ratio between octaves; default 2
  persistence  weight ratio between octaves, >= 0; default 0.5
  normalized   divide by the total weight; default TRUE
Ownership: holds source by value and borrows its context.
*/
typedef struct BNoiseFbm {
  BNoiseSource source;
  uint32       octaves;

  real64 frequency;
  real64 amplitude;
  real64 lacunarity;
  real64 persistence;

  boolean normalized;
} BNoiseFbm;

/*
Summary: fBm over magnitudes: layers |N| instead of N, creasing at zeros.
Description: parameters and weighting are exactly those of BNoiseFbm.
*/
typedef BNoiseFbm BNoiseTurbulence;

/* Summary: fills a single-octave fBm over source with lacunarity 2, persistence 0.5. */
static NEXUS_MAYBE_UNUSED void blaze_noise_fbm_initialize(BNoiseFbm *fbm, BNoiseSource source) {
  NEXUS_PROGRAM_PRECONDITION(fbm != NULL, "Noise fBm must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(source.sample != NULL, "Noise fBm needs a source");

  fbm->source      = source;
  fbm->octaves     = 1U;
  fbm->frequency   = 1.0;
  fbm->amplitude   = 1.0;
  fbm->lacunarity  = 2.0;
  fbm->persistence = 0.5;
  fbm->normalized  = TRUE;
}

/* Summary: fills turbulence with the defaults of blaze_noise_fbm_initialize. */
static NEXUS_MAYBE_UNUSED void blaze_noise_turbulence_initialize(BNoiseTurbulence *turbulence, BNoiseSource source) {
  blaze_noise_fbm_initialize(turbulence, source);
}

/*
Summary: wraps an fBm layer as a noise source.
Params: fbm  borrowed layer, read at every sample
Returns: a source whose context is fbm.
Ownership: borrows fbm.
Errors:
  NULL layer or a layer without a source asserts. Sampling returns
  GLOBAL_BLAZE_ERROR_NOISE_INVALID_COMPOSITION for an octave count outside
  its range or a negative or non-finite persistence,
  GLOBAL_BLAZE_ERROR_NOISE_COORDINATE_RANGE when an octave's coordinates are
  not finite, GLOBAL_BLAZE_ERROR_NOISE_VALUE_RANGE for a non-finite result,
  and otherwise the child's errors.
Complexity: one child sample per octave; no allocation.
*/
extern BNoiseSource blaze_noise_fbm_source_make(const BNoiseFbm *fbm);

/*
Summary: wraps a turbulence layer as a noise source.
Params: turbulence  borrowed layer, read at every sample
Returns: a source whose context is turbulence.
Ownership: borrows turbulence.
Errors: as blaze_noise_fbm_source_make.
Complexity: one child sample per octave; no allocation.
*/
extern BNoiseSource blaze_noise_turbulence_source_make(const BNoiseTurbulence *turbulence);

/*
Summary: Musgrave's ridged multifractal over any source.
Description:
  The first octave's signal is (ridge_offset - |N(f p)|)^2. Each later signal
  is (ridge_offset - |N(f L^i p)|)^2 multiplied by the previous signal times
  gain, clamped to [0, 1], so detail gathers on existing ridges. The result
  sums persistence^i times signal i, then multiplies by amplitude; when
  normalized it is first divided by the sum of persistence^i. persistence
  corresponds to lacunarity^-H in Musgrave's formulation.
  ridge_offset near 1 puts sharp ridges where a child spanning [-1, 1]
  crosses zero. The result is nonnegative for nonnegative amplitude.
Fields:
  source        the field being layered
  octaves       in [1, BLAZE_NOISE_OCTAVE_COUNT_MAX]; default 1
  frequency     first octave's coordinate multiplier; default 1
  amplitude     overall value multiplier; default 1
  lacunarity    frequency ratio between octaves; default 2
  persistence   weight ratio between octaves, >= 0; default 0.5
  ridge_offset  level the magnitude is subtracted from; default 1
  gain          feedback from one signal into the next; default 2
  normalized    divide by the total weight; default TRUE
Ownership: holds source by value and borrows its context.
*/
typedef struct BNoiseRidged {
  BNoiseSource source;
  uint32       octaves;

  real64 frequency;
  real64 amplitude;
  real64 lacunarity;
  real64 persistence;

  real64 ridge_offset;
  real64 gain;

  boolean normalized;
} BNoiseRidged;

/* Summary: fills a single-octave ridged multifractal with offset 1 and gain 2. */
static NEXUS_MAYBE_UNUSED void blaze_noise_ridged_initialize(BNoiseRidged *ridged, BNoiseSource source) {
  NEXUS_PROGRAM_PRECONDITION(ridged != NULL, "Ridged noise must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(source.sample != NULL, "Ridged noise needs a source");

  ridged->source       = source;
  ridged->octaves      = 1U;
  ridged->frequency    = 1.0;
  ridged->amplitude    = 1.0;
  ridged->lacunarity   = 2.0;
  ridged->persistence  = 0.5;
  ridged->ridge_offset = 1.0;
  ridged->gain         = 2.0;
  ridged->normalized   = TRUE;
}

/*
Summary: wraps a ridged multifractal layer as a noise source.
Params: ridged  borrowed layer, read at every sample
Returns: a source whose context is ridged.
Ownership: borrows ridged.
Errors:
  as blaze_noise_fbm_source_make; a non-finite ridge_offset or gain surfaces
  as GLOBAL_BLAZE_ERROR_NOISE_VALUE_RANGE when it reaches the result.
Complexity: one child sample per octave; no allocation.
*/
extern BNoiseSource blaze_noise_ridged_source_make(const BNoiseRidged *ridged);

/*
Summary: domain warping: displaces the sample point by a second noise field.
Description:
  Builds a displacement vector W from three samples of warp_source at
  frequency * p + component_offsets[axis], then samples source at
  p + amplitude * W. The distinct offsets decorrelate the components. A
  warp_source whose values do not average zero, such as a Voronoi distance,
  also shifts the whole domain; give it a bias through a transform to center
  it. Initialization makes the source warp itself.
Fields:
  source             the field sampled at the displaced point
  warp_source        the field supplying displacement components
  component_offsets  sampling offset per displacement axis
  amplitude          displacement strength; default 0, which changes nothing
  frequency          coordinate multiplier of warp_source; default 1
Ownership: holds both sources by value and borrows their contexts.
*/
typedef struct BNoiseDomainWarp {
  BNoiseSource source;
  BNoiseSource warp_source;

  BVector3f64 component_offsets[3];
  real64      amplitude;
  real64      frequency;
} BNoiseDomainWarp;

/* Summary: fills a zero-strength self-warp of source with decorrelating offsets. */
static NEXUS_MAYBE_UNUSED void blaze_noise_warp_initialize(BNoiseDomainWarp *warp, BNoiseSource source) {
  NEXUS_PROGRAM_PRECONDITION(warp != NULL, "Noise warp must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(source.sample != NULL, "Noise warp needs a source");

  /* Non-integer, so lattice noise is not sampled at its zeros at the origin. */
  warp->source               = source;
  warp->warp_source          = source;
  warp->component_offsets[0] = blaze_vector3f64_make(19.19, 47.77, 101.31);
  warp->component_offsets[1] = blaze_vector3f64_make(73.13, 11.71, 37.37);
  warp->component_offsets[2] = blaze_vector3f64_make(53.53, 89.89, 5.57);
  warp->amplitude            = 0.0;
  warp->frequency            = 1.0;
}

/*
Summary: wraps a domain warp as a noise source.
Params: warp  borrowed layer, read at every sample
Returns: a source whose context is warp.
Ownership: borrows warp.
Errors:
  NULL layer or a layer missing either source asserts. Sampling returns
  GLOBAL_BLAZE_ERROR_NOISE_COORDINATE_RANGE when a warp or displaced
  coordinate is not finite, and otherwise either child's errors. The final
  value is the child's own.
Complexity: three warp samples and one source sample; no allocation.
*/
extern BNoiseSource blaze_noise_warp_source_make(const BNoiseDomainWarp *warp);
