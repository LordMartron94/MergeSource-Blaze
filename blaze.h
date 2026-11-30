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
Summary: 2D vector with f_real components.
*/
typedef struct BVector2f {
  f_real x;
  f_real y;
} BVector2f;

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
Summary: 2D vector with real32 components.
*/
typedef struct BVector2f32 {
  real32 x;
  real32 y;
} BVector2f32;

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
Summary: 2D vector with real64 components.
*/
typedef struct BVector2f64 {
  real64 x;
  real64 y;
} BVector2f64;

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
Summary: 2D vector with int8 components.
*/
typedef struct BVector2i8 {
  int8 x;
  int8 y;
} BVector2i8;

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
Summary: 2D vector with int16 components.
*/
typedef struct BVector2i16 {
  int16 x;
  int16 y;
} BVector2i16;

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
Summary: 2D vector with int32 components.
*/
typedef struct BVector2i32 {
  int32 x;
  int32 y;
} BVector2i32;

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
Summary: 2D vector with int64 components.
*/
typedef struct BVector2i64 {
  int64 x;
  int64 y;
} BVector2i64;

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
Summary: 2D vector with uint8 components.
*/
typedef struct BVector2u8 {
  uint8 x;
  uint8 y;
} BVector2u8;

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
Summary: 2D vector with uint16 components.
*/
typedef struct BVector2u16 {
  uint16 x;
  uint16 y;
} BVector2u16;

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
Summary: 2D vector with uint32 components.
*/
typedef struct BVector2u32 {
  uint32 x;
  uint32 y;
} BVector2u32;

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
Summary: 2D vector with uint64 components.
*/
typedef struct BVector2u64 {
  uint64 x;
  uint64 y;
} BVector2u64;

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
Summary: 3D vector with f_real components.
*/
typedef struct BVector3f {
  f_real x;
  f_real y;
  f_real z;
} BVector3f;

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
Summary: 3D vector with real32 components.
*/
typedef struct BVector3f32 {
  real32 x;
  real32 y;
  real32 z;
} BVector3f32;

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
Summary: 3D vector with real64 components.
*/
typedef struct BVector3f64 {
  real64 x;
  real64 y;
  real64 z;
} BVector3f64;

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
Summary: 3D vector with int8 components.
*/
typedef struct BVector3i8 {
  int8 x;
  int8 y;
  int8 z;
} BVector3i8;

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
Summary: 3D vector with int16 components.
*/
typedef struct BVector3i16 {
  int16 x;
  int16 y;
  int16 z;
} BVector3i16;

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
Summary: 3D vector with int32 components.
*/
typedef struct BVector3i32 {
  int32 x;
  int32 y;
  int32 z;
} BVector3i32;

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
Summary: 3D vector with int64 components.
*/
typedef struct BVector3i64 {
  int64 x;
  int64 y;
  int64 z;
} BVector3i64;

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
Summary: 3D vector with uint8 components.
*/
typedef struct BVector3u8 {
  uint8 x;
  uint8 y;
  uint8 z;
} BVector3u8;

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
Summary: 3D vector with uint16 components.
*/
typedef struct BVector3u16 {
  uint16 x;
  uint16 y;
  uint16 z;
} BVector3u16;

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
Summary: 3D vector with uint32 components.
*/
typedef struct BVector3u32 {
  uint32 x;
  uint32 y;
  uint32 z;
} BVector3u32;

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
Summary: 3D vector with uint64 components.
*/
typedef struct BVector3u64 {
  uint64 x;
  uint64 y;
  uint64 z;
} BVector3u64;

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
Summary: a 2D affine transform with f_real components.
*/
typedef struct BAffine2f {
  f_real xx;
  f_real yx;
  f_real xy;
  f_real yy;
  f_real tx;
  f_real ty;
} BAffine2f;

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

/*
Summary: a 2D affine transform with real32 components.
*/
typedef struct BAffine2f32 {
  real32 xx;
  real32 yx;
  real32 xy;
  real32 yy;
  real32 tx;
  real32 ty;
} BAffine2f32;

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

/*
Summary: a 2D affine transform with real64 components.
*/
typedef struct BAffine2f64 {
  real64 xx;
  real64 yx;
  real64 xy;
  real64 yy;
  real64 tx;
  real64 ty;
} BAffine2f64;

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

/*
Summary: a 2D affine transform with int8 components.
*/
typedef struct BAffine2i8 {
  int8 xx;
  int8 yx;
  int8 xy;
  int8 yy;
  int8 tx;
  int8 ty;
} BAffine2i8;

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

/*
Summary: a 2D affine transform with int16 components.
*/
typedef struct BAffine2i16 {
  int16 xx;
  int16 yx;
  int16 xy;
  int16 yy;
  int16 tx;
  int16 ty;
} BAffine2i16;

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

/*
Summary: a 2D affine transform with int32 components.
*/
typedef struct BAffine2i32 {
  int32 xx;
  int32 yx;
  int32 xy;
  int32 yy;
  int32 tx;
  int32 ty;
} BAffine2i32;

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

/*
Summary: a 2D affine transform with int64 components.
*/
typedef struct BAffine2i64 {
  int64 xx;
  int64 yx;
  int64 xy;
  int64 yy;
  int64 tx;
  int64 ty;
} BAffine2i64;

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
/* COLOR                                                                      */
/* -------------------------------------------------------------------------- */

/*
Summary: a CIELAB colour with a caller-selected reference white.
Description: L is lightness, a is the green/red axis, b is the blue/yellow axis. Fixed real64 fields keep the ABI independent of f_real.
Ownership: a plain value owned by the caller.
*/
typedef struct BColorLab {
  real64 l;
  real64 a;
  real64 b;
} BColorLab;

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
Summary: converts packed opaque sRGB to CIELAB using the D65 reference white.
Params: out  receives the converted colour
Ownership: out is borrowed for the call.
Errors: NULL out or a non-opaque colour asserts.
*/
extern void blaze_color_srgb_lab_get(uint32 color, BColorLab *out);

/*
Summary: CIEDE2000 difference of two CIELAB colours under the same reference white, kL=kC=kH=1.
Description: colour separation, not a measure of text legibility. Implements the zero-chroma and hue-wrap cases from Sharma, Wu and Dalal (2005).
Returns: the nonnegative colour difference.
Ownership: inputs are borrowed for the call.
Errors: NULL inputs or non-finite or out-of-range components assert; L must be 0..100 and a/b -200..200.
*/
extern real64 blaze_color_lab_delta_e_2000_get(const BColorLab *first, const BColorLab *second);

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
