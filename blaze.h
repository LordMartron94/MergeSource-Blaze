#pragma once

#include <nexus.h>
#include <math.h>

/* All angles are in radians. C99 <math.h> functions are required. */

/* -------------------------------------------------------------------------- */
/* NUMERICS                                                                   */
/* -------------------------------------------------------------------------- */

/* --- Unary functions --- */

static NEXUS_MAYBE_UNUSED f_real blaze_numerics_fabs(f_real value) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return fabs(value);
#else
  return fabsf(value);
#endif
}

static NEXUS_MAYBE_UNUSED real32 blaze_numerics_fabsf32(real32 value) {
  return fabsf(value);
}

static NEXUS_MAYBE_UNUSED real64 blaze_numerics_fabsf64(real64 value) {
  return fabs(value);
}

static NEXUS_MAYBE_UNUSED f_real blaze_numerics_sqrt(f_real value) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return sqrt(value);
#else
  return sqrtf(value);
#endif
}

static NEXUS_MAYBE_UNUSED real32 blaze_numerics_sqrtf32(real32 value) {
  return sqrtf(value);
}

static NEXUS_MAYBE_UNUSED real64 blaze_numerics_sqrtf64(real64 value) {
  return sqrt(value);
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
  return ceil(value);
#else
  return ceilf(value);
#endif
}

static NEXUS_MAYBE_UNUSED real32 blaze_numerics_ceilf32(real32 value) {
  return ceilf(value);
}

static NEXUS_MAYBE_UNUSED real64 blaze_numerics_ceilf64(real64 value) {
  return ceil(value);
}

static NEXUS_MAYBE_UNUSED f_real blaze_numerics_floor(f_real value) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return floor(value);
#else
  return floorf(value);
#endif
}

static NEXUS_MAYBE_UNUSED real32 blaze_numerics_floorf32(real32 value) {
  return floorf(value);
}

static NEXUS_MAYBE_UNUSED real64 blaze_numerics_floorf64(real64 value) {
  return floor(value);
}

static NEXUS_MAYBE_UNUSED f_real blaze_numerics_trunc(f_real value) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return trunc(value);
#else
  return truncf(value);
#endif
}

static NEXUS_MAYBE_UNUSED real32 blaze_numerics_truncf32(real32 value) {
  return truncf(value);
}

static NEXUS_MAYBE_UNUSED real64 blaze_numerics_truncf64(real64 value) {
  return trunc(value);
}

static NEXUS_MAYBE_UNUSED f_real blaze_numerics_round(f_real value) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return round(value);
#else
  return roundf(value);
#endif
}

static NEXUS_MAYBE_UNUSED real32 blaze_numerics_roundf32(real32 value) {
  return roundf(value);
}

static NEXUS_MAYBE_UNUSED real64 blaze_numerics_roundf64(real64 value) {
  return round(value);
}

static NEXUS_MAYBE_UNUSED f_real blaze_numerics_nearbyint(f_real value) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return nearbyint(value);
#else
  return nearbyintf(value);
#endif
}

static NEXUS_MAYBE_UNUSED real32 blaze_numerics_nearbyintf32(real32 value) {
  return nearbyintf(value);
}

static NEXUS_MAYBE_UNUSED real64 blaze_numerics_nearbyintf64(real64 value) {
  return nearbyint(value);
}

static NEXUS_MAYBE_UNUSED f_real blaze_numerics_rint(f_real value) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return rint(value);
#else
  return rintf(value);
#endif
}

static NEXUS_MAYBE_UNUSED real32 blaze_numerics_rintf32(real32 value) {
  return rintf(value);
}

static NEXUS_MAYBE_UNUSED real64 blaze_numerics_rintf64(real64 value) {
  return rint(value);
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

static NEXUS_MAYBE_UNUSED f_real blaze_numerics_fmin(f_real left, f_real right) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return fmin(left, right);
#else
  return fminf(left, right);
#endif
}

static NEXUS_MAYBE_UNUSED real32 blaze_numerics_fminf32(real32 left, real32 right) {
  return fminf(left, right);
}

static NEXUS_MAYBE_UNUSED real64 blaze_numerics_fminf64(real64 left, real64 right) {
  return fmin(left, right);
}

static NEXUS_MAYBE_UNUSED f_real blaze_numerics_fmax(f_real left, f_real right) {
#if NEXUS_FLOAT_DOUBLE_PRECISION
  return fmax(left, right);
#else
  return fmaxf(left, right);
#endif
}

static NEXUS_MAYBE_UNUSED real32 blaze_numerics_fmaxf32(real32 left, real32 right) {
  return fmaxf(left, right);
}

static NEXUS_MAYBE_UNUSED real64 blaze_numerics_fmaxf64(real64 left, real64 right) {
  return fmax(left, right);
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
  return copysign(left, right);
#else
  return copysignf(left, right);
#endif
}

static NEXUS_MAYBE_UNUSED real32 blaze_numerics_copysignf32(real32 left, real32 right) {
  return copysignf(left, right);
}

static NEXUS_MAYBE_UNUSED real64 blaze_numerics_copysignf64(real64 left, real64 right) {
  return copysign(left, right);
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
  return fma(a, b, c);
#else
  return fmaf(a, b, c);
#endif
}

static NEXUS_MAYBE_UNUSED real32 blaze_numerics_fmaf32(real32 a, real32 b, real32 c) {
  return fmaf(a, b, c);
}

static NEXUS_MAYBE_UNUSED real64 blaze_numerics_fmaf64(real64 a, real64 b, real64 c) {
  return fma(a, b, c);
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

  if (fabs(b.real) >= fabs(b.imaginary)) {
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
