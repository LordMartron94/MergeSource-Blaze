# blaze.h

Generated from the public headers; do not edit.

## CONSTANTS

### `BLAZE_NUMERICS_INFINITY_F32`, `BLAZE_NUMERICS_INFINITY_F64`

Summary: positive IEEE infinity for extended-real/log-domain results.

```c
#define BLAZE_NUMERICS_INFINITY_F32 ((real32)INFINITY)
#define BLAZE_NUMERICS_INFINITY_F64 ((real64)INFINITY)
```

### `BLAZE_NUMERICS_NAN_F32`, `BLAZE_NUMERICS_NAN_F64`

Summary: quiet NaN for explicit undefined callback results.

```c
#define BLAZE_NUMERICS_NAN_F32 ((real32)NAN)
#define BLAZE_NUMERICS_NAN_F64 ((real64)NAN)
```

### `BLAZE_NUMERICS_PI_F32`, `BLAZE_NUMERICS_PI_F64`

Summary: pi, half a turn in radians.

```c
#define BLAZE_NUMERICS_PI_F32 3.14159265358979323846264338327950288F
#define BLAZE_NUMERICS_PI_F64 3.14159265358979323846264338327950288
```

### `BLAZE_NUMERICS_TAU_F32`, `BLAZE_NUMERICS_TAU_F64`

Summary: tau, a full turn in radians.

```c
#define BLAZE_NUMERICS_TAU_F32 6.28318530717958647692528676655900577F
#define BLAZE_NUMERICS_TAU_F64 6.28318530717958647692528676655900577
```

### `BLAZE_NUMERICS_HALF_PI_F32`, `BLAZE_NUMERICS_HALF_PI_F64`

Summary: pi / 2.

```c
#define BLAZE_NUMERICS_HALF_PI_F32 1.57079632679489661923132169163975144F
#define BLAZE_NUMERICS_HALF_PI_F64 1.57079632679489661923132169163975144
```

### `BLAZE_NUMERICS_QUARTER_PI_F32`, `BLAZE_NUMERICS_QUARTER_PI_F64`

Summary: pi / 4.

```c
#define BLAZE_NUMERICS_QUARTER_PI_F32 0.785398163397448309615660845819875721F
#define BLAZE_NUMERICS_QUARTER_PI_F64 0.785398163397448309615660845819875721
```

### `BLAZE_NUMERICS_ONE_OVER_PI_F32`, `BLAZE_NUMERICS_ONE_OVER_PI_F64`

Summary: 1 / pi.

```c
#define BLAZE_NUMERICS_ONE_OVER_PI_F32 0.318309886183790671537767526745028724F
#define BLAZE_NUMERICS_ONE_OVER_PI_F64 0.318309886183790671537767526745028724
```

### `BLAZE_NUMERICS_E_F32`, `BLAZE_NUMERICS_E_F64`

Summary: the base of natural logarithms.

```c
#define BLAZE_NUMERICS_E_F32 2.71828182845904523536028747135266250F
#define BLAZE_NUMERICS_E_F64 2.71828182845904523536028747135266250
```

### `BLAZE_NUMERICS_LN_2_F32`, `BLAZE_NUMERICS_LN_2_F64`

Summary: the natural logarithm of 2.

```c
#define BLAZE_NUMERICS_LN_2_F32 0.693147180559945309417232121458176568F
#define BLAZE_NUMERICS_LN_2_F64 0.693147180559945309417232121458176568
```

### `BLAZE_NUMERICS_LN_10_F32`, `BLAZE_NUMERICS_LN_10_F64`

Summary: the natural logarithm of 10.

```c
#define BLAZE_NUMERICS_LN_10_F32 2.30258509299404568401799145468436421F
#define BLAZE_NUMERICS_LN_10_F64 2.30258509299404568401799145468436421
```

### `BLAZE_NUMERICS_LOG2_E_F32`, `BLAZE_NUMERICS_LOG2_E_F64`

Summary: the base-2 logarithm of e.

```c
#define BLAZE_NUMERICS_LOG2_E_F32 1.44269504088896340735992468100189214F
#define BLAZE_NUMERICS_LOG2_E_F64 1.44269504088896340735992468100189214
```

### `BLAZE_NUMERICS_LOG10_E_F32`, `BLAZE_NUMERICS_LOG10_E_F64`

Summary: the base-10 logarithm of e.

```c
#define BLAZE_NUMERICS_LOG10_E_F32 0.434294481903251827651128918916605082F
#define BLAZE_NUMERICS_LOG10_E_F64 0.434294481903251827651128918916605082
```

### `BLAZE_NUMERICS_SQRT_2_F32`, `BLAZE_NUMERICS_SQRT_2_F64`

Summary: the square root of 2.

```c
#define BLAZE_NUMERICS_SQRT_2_F32 1.41421356237309504880168872420969808F
#define BLAZE_NUMERICS_SQRT_2_F64 1.41421356237309504880168872420969808
```

### `BLAZE_NUMERICS_SQRT_ONE_HALF_F32`, `BLAZE_NUMERICS_SQRT_ONE_HALF_F64`

Summary: the square root of 1 / 2.

```c
#define BLAZE_NUMERICS_SQRT_ONE_HALF_F32 0.707106781186547524400844362104849039F
#define BLAZE_NUMERICS_SQRT_ONE_HALF_F64 0.707106781186547524400844362104849039
```

### `BLAZE_NUMERICS_SQRT_3_F32`, `BLAZE_NUMERICS_SQRT_3_F64`

Summary: the square root of 3.

```c
#define BLAZE_NUMERICS_SQRT_3_F32 1.73205080756887729352744634150587237F
#define BLAZE_NUMERICS_SQRT_3_F64 1.73205080756887729352744634150587237
```

### `BLAZE_NUMERICS_RADIANS_PER_DEGREE_F32`, `BLAZE_NUMERICS_RADIANS_PER_DEGREE_F64`

Summary: degrees times this are radians.

```c
#define BLAZE_NUMERICS_RADIANS_PER_DEGREE_F32 0.0174532925199432957692369076848861271F
#define BLAZE_NUMERICS_RADIANS_PER_DEGREE_F64 0.0174532925199432957692369076848861271
```

### `BLAZE_NUMERICS_DEGREES_PER_RADIAN_F32`, `BLAZE_NUMERICS_DEGREES_PER_RADIAN_F64`

Summary: radians times this are degrees.

```c
#define BLAZE_NUMERICS_DEGREES_PER_RADIAN_F32 57.2957795130823208767981548141051703F
#define BLAZE_NUMERICS_DEGREES_PER_RADIAN_F64 57.2957795130823208767981548141051703
```

### `BLAZE_NUMERICS_NAN`, `BLAZE_NUMERICS_INFINITY`, `BLAZE_NUMERICS_PI`, `BLAZE_NUMERICS_TAU` and 13 more

```c
#define BLAZE_NUMERICS_NAN                BLAZE_NUMERICS_NAN_F64
#define BLAZE_NUMERICS_INFINITY           BLAZE_NUMERICS_INFINITY_F64
#define BLAZE_NUMERICS_PI                 BLAZE_NUMERICS_PI_F64
#define BLAZE_NUMERICS_TAU                BLAZE_NUMERICS_TAU_F64
#define BLAZE_NUMERICS_HALF_PI            BLAZE_NUMERICS_HALF_PI_F64
#define BLAZE_NUMERICS_QUARTER_PI         BLAZE_NUMERICS_QUARTER_PI_F64
#define BLAZE_NUMERICS_ONE_OVER_PI        BLAZE_NUMERICS_ONE_OVER_PI_F64
#define BLAZE_NUMERICS_E                  BLAZE_NUMERICS_E_F64
#define BLAZE_NUMERICS_LN_2               BLAZE_NUMERICS_LN_2_F64
#define BLAZE_NUMERICS_LN_10              BLAZE_NUMERICS_LN_10_F64
#define BLAZE_NUMERICS_LOG2_E             BLAZE_NUMERICS_LOG2_E_F64
#define BLAZE_NUMERICS_LOG10_E            BLAZE_NUMERICS_LOG10_E_F64
#define BLAZE_NUMERICS_SQRT_2             BLAZE_NUMERICS_SQRT_2_F64
#define BLAZE_NUMERICS_SQRT_ONE_HALF      BLAZE_NUMERICS_SQRT_ONE_HALF_F64
#define BLAZE_NUMERICS_SQRT_3             BLAZE_NUMERICS_SQRT_3_F64
#define BLAZE_NUMERICS_RADIANS_PER_DEGREE BLAZE_NUMERICS_RADIANS_PER_DEGREE_F64
#define BLAZE_NUMERICS_DEGREES_PER_RADIAN BLAZE_NUMERICS_DEGREES_PER_RADIAN_F64
```

## NUMERICS

### `BLAZE_NUMERICS_MATH`

The compiler's own forms expand inline under every C standard, where the library
names would call libm in C89 mode.

```c
#define BLAZE_NUMERICS_MATH(name) __builtin_##name
```

### `blaze_numerics_fabs`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_numerics_fabs(f_real value);
```

### `blaze_numerics_fabsf32`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_numerics_fabsf32(real32 value);
```

### `blaze_numerics_fabsf64`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_fabsf64(real64 value);
```

### `blaze_numerics_sqrt`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_numerics_sqrt(f_real value);
```

### `blaze_numerics_sqrtf32`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_numerics_sqrtf32(real32 value);
```

### `blaze_numerics_sqrtf64`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_sqrtf64(real64 value);
```

### `blaze_numerics_cbrt`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_numerics_cbrt(f_real value);
```

### `blaze_numerics_cbrtf32`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_numerics_cbrtf32(real32 value);
```

### `blaze_numerics_cbrtf64`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_cbrtf64(real64 value);
```

### `blaze_numerics_ceil`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_numerics_ceil(f_real value);
```

### `blaze_numerics_ceilf32`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_numerics_ceilf32(real32 value);
```

### `blaze_numerics_ceilf64`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_ceilf64(real64 value);
```

### `blaze_numerics_floor`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_numerics_floor(f_real value);
```

### `blaze_numerics_floorf32`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_numerics_floorf32(real32 value);
```

### `blaze_numerics_floorf64`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_floorf64(real64 value);
```

### `blaze_numerics_trunc`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_numerics_trunc(f_real value);
```

### `blaze_numerics_truncf32`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_numerics_truncf32(real32 value);
```

### `blaze_numerics_truncf64`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_truncf64(real64 value);
```

### `blaze_numerics_roundf32`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_numerics_roundf32(real32 value);
```

### `blaze_numerics_roundf64`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_roundf64(real64 value);
```

### `blaze_numerics_round`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_numerics_round(f_real value);
```

### `blaze_numerics_nearbyint`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_numerics_nearbyint(f_real value);
```

### `blaze_numerics_nearbyintf32`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_numerics_nearbyintf32(real32 value);
```

### `blaze_numerics_nearbyintf64`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_nearbyintf64(real64 value);
```

### `blaze_numerics_rint`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_numerics_rint(f_real value);
```

### `blaze_numerics_rintf32`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_numerics_rintf32(real32 value);
```

### `blaze_numerics_rintf64`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_rintf64(real64 value);
```

### `blaze_numerics_exp`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_numerics_exp(f_real value);
```

### `blaze_numerics_expf32`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_numerics_expf32(real32 value);
```

### `blaze_numerics_expf64`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_expf64(real64 value);
```

### `blaze_numerics_exp2`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_numerics_exp2(f_real value);
```

### `blaze_numerics_exp2f32`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_numerics_exp2f32(real32 value);
```

### `blaze_numerics_exp2f64`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_exp2f64(real64 value);
```

### `blaze_numerics_expm1`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_numerics_expm1(f_real value);
```

### `blaze_numerics_expm1f32`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_numerics_expm1f32(real32 value);
```

### `blaze_numerics_expm1f64`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_expm1f64(real64 value);
```

### `blaze_numerics_log`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_numerics_log(f_real value);
```

### `blaze_numerics_logf32`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_numerics_logf32(real32 value);
```

### `blaze_numerics_logf64`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_logf64(real64 value);
```

### `blaze_numerics_log2`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_numerics_log2(f_real value);
```

### `blaze_numerics_log2f32`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_numerics_log2f32(real32 value);
```

### `blaze_numerics_log2f64`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_log2f64(real64 value);
```

### `blaze_numerics_log10`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_numerics_log10(f_real value);
```

### `blaze_numerics_log10f32`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_numerics_log10f32(real32 value);
```

### `blaze_numerics_log10f64`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_log10f64(real64 value);
```

### `blaze_numerics_log1p`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_numerics_log1p(f_real value);
```

### `blaze_numerics_log1pf32`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_numerics_log1pf32(real32 value);
```

### `blaze_numerics_log1pf64`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_log1pf64(real64 value);
```

### `blaze_numerics_sin`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_numerics_sin(f_real value);
```

### `blaze_numerics_sinf32`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_numerics_sinf32(real32 value);
```

### `blaze_numerics_sinf64`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_sinf64(real64 value);
```

### `blaze_numerics_cos`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_numerics_cos(f_real value);
```

### `blaze_numerics_cosf32`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_numerics_cosf32(real32 value);
```

### `blaze_numerics_cosf64`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_cosf64(real64 value);
```

### `blaze_numerics_tan`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_numerics_tan(f_real value);
```

### `blaze_numerics_tanf32`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_numerics_tanf32(real32 value);
```

### `blaze_numerics_tanf64`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_tanf64(real64 value);
```

### `blaze_numerics_asin`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_numerics_asin(f_real value);
```

### `blaze_numerics_asinf32`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_numerics_asinf32(real32 value);
```

### `blaze_numerics_asinf64`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_asinf64(real64 value);
```

### `blaze_numerics_acos`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_numerics_acos(f_real value);
```

### `blaze_numerics_acosf32`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_numerics_acosf32(real32 value);
```

### `blaze_numerics_acosf64`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_acosf64(real64 value);
```

### `blaze_numerics_atan`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_numerics_atan(f_real value);
```

### `blaze_numerics_atanf32`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_numerics_atanf32(real32 value);
```

### `blaze_numerics_atanf64`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_atanf64(real64 value);
```

### `blaze_numerics_sinh`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_numerics_sinh(f_real value);
```

### `blaze_numerics_sinhf32`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_numerics_sinhf32(real32 value);
```

### `blaze_numerics_sinhf64`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_sinhf64(real64 value);
```

### `blaze_numerics_cosh`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_numerics_cosh(f_real value);
```

### `blaze_numerics_coshf32`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_numerics_coshf32(real32 value);
```

### `blaze_numerics_coshf64`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_coshf64(real64 value);
```

### `blaze_numerics_tanh`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_numerics_tanh(f_real value);
```

### `blaze_numerics_tanhf32`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_numerics_tanhf32(real32 value);
```

### `blaze_numerics_tanhf64`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_tanhf64(real64 value);
```

### `blaze_numerics_asinh`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_numerics_asinh(f_real value);
```

### `blaze_numerics_asinhf32`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_numerics_asinhf32(real32 value);
```

### `blaze_numerics_asinhf64`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_asinhf64(real64 value);
```

### `blaze_numerics_acosh`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_numerics_acosh(f_real value);
```

### `blaze_numerics_acoshf32`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_numerics_acoshf32(real32 value);
```

### `blaze_numerics_acoshf64`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_acoshf64(real64 value);
```

### `blaze_numerics_atanh`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_numerics_atanh(f_real value);
```

### `blaze_numerics_atanhf32`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_numerics_atanhf32(real32 value);
```

### `blaze_numerics_atanhf64`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_atanhf64(real64 value);
```

### `blaze_numerics_erf`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_numerics_erf(f_real value);
```

### `blaze_numerics_erff32`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_numerics_erff32(real32 value);
```

### `blaze_numerics_erff64`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_erff64(real64 value);
```

### `blaze_numerics_erfc`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_numerics_erfc(f_real value);
```

### `blaze_numerics_erfcf32`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_numerics_erfcf32(real32 value);
```

### `blaze_numerics_erfcf64`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_erfcf64(real64 value);
```

### `blaze_numerics_tgamma`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_numerics_tgamma(f_real value);
```

### `blaze_numerics_tgammaf32`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_numerics_tgammaf32(real32 value);
```

### `blaze_numerics_tgammaf64`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_tgammaf64(real64 value);
```

### `blaze_numerics_lgamma`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_numerics_lgamma(f_real value);
```

### `blaze_numerics_lgammaf32`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_numerics_lgammaf32(real32 value);
```

### `blaze_numerics_lgammaf64`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_lgammaf64(real64 value);
```

### `blaze_numerics_atan2`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_numerics_atan2(f_real left, f_real right);
```

### `blaze_numerics_atan2f32`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_numerics_atan2f32(real32 left, real32 right);
```

### `blaze_numerics_atan2f64`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_atan2f64(real64 left, real64 right);
```

### `blaze_numerics_pow`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_numerics_pow(f_real left, f_real right);
```

### `blaze_numerics_powf32`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_numerics_powf32(real32 left, real32 right);
```

### `blaze_numerics_powf64`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_powf64(real64 left, real64 right);
```

### `blaze_numerics_hypot`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_numerics_hypot(f_real left, f_real right);
```

### `blaze_numerics_hypotf32`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_numerics_hypotf32(real32 left, real32 right);
```

### `blaze_numerics_hypotf64`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_hypotf64(real64 left, real64 right);
```

### `blaze_numerics_fmod`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_numerics_fmod(f_real left, f_real right);
```

### `blaze_numerics_fmodf32`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_numerics_fmodf32(real32 left, real32 right);
```

### `blaze_numerics_fmodf64`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_fmodf64(real64 left, real64 right);
```

### `blaze_numerics_remainder`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_numerics_remainder(f_real left, f_real right);
```

### `blaze_numerics_remainderf32`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_numerics_remainderf32(real32 left, real32 right);
```

### `blaze_numerics_remainderf64`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_remainderf64(real64 left, real64 right);
```

### `blaze_numerics_fminf32`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_numerics_fminf32(real32 left, real32 right);
```

### `blaze_numerics_fminf64`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_fminf64(real64 left, real64 right);
```

### `blaze_numerics_fmin`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_numerics_fmin(f_real left, f_real right);
```

### `blaze_numerics_fmaxf32`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_numerics_fmaxf32(real32 left, real32 right);
```

### `blaze_numerics_fmaxf64`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_fmaxf64(real64 left, real64 right);
```

### `blaze_numerics_fmax`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_numerics_fmax(f_real left, f_real right);
```

### `blaze_numerics_fdim`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_numerics_fdim(f_real left, f_real right);
```

### `blaze_numerics_fdimf32`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_numerics_fdimf32(real32 left, real32 right);
```

### `blaze_numerics_fdimf64`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_fdimf64(real64 left, real64 right);
```

### `blaze_numerics_copysign`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_numerics_copysign(f_real left, f_real right);
```

### `blaze_numerics_copysignf32`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_numerics_copysignf32(real32 left, real32 right);
```

### `blaze_numerics_copysignf64`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_copysignf64(real64 left, real64 right);
```

### `blaze_numerics_nextafter`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_numerics_nextafter(f_real left, f_real right);
```

### `blaze_numerics_nextafterf32`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_numerics_nextafterf32(real32 left, real32 right);
```

### `blaze_numerics_nextafterf64`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_nextafterf64(real64 left, real64 right);
```

### `blaze_numerics_fma`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_numerics_fma(f_real a, f_real b, f_real c);
```

### `blaze_numerics_fmaf32`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_numerics_fmaf32(real32 a, real32 b, real32 c);
```

### `blaze_numerics_fmaf64`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_fmaf64(real64 a, real64 b, real64 c);
```

### `blaze_numerics_min`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_numerics_min(f_real left, f_real right);
```

blaze_numerics_min returns the floating minimum with fmin semantics.

### `blaze_numerics_max`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_numerics_max(f_real left, f_real right);
```

blaze_numerics_max returns the floating maximum with fmax semantics.

### `blaze_numerics_clamp`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_numerics_clamp(f_real value, f_real minimum, f_real maximum);
```

blaze_numerics_clamp bounds a value inclusively, preserving NaN and signed zero.

**Errors:** unordered or NaN bounds are programmer errors (asserts).

### `blaze_numerics_minf32`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_numerics_minf32(real32 left, real32 right);
```

blaze_numerics_minf32 returns the floating minimum with fmin semantics.

### `blaze_numerics_maxf32`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_numerics_maxf32(real32 left, real32 right);
```

blaze_numerics_maxf32 returns the floating maximum with fmax semantics.

### `blaze_numerics_clampf32`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_numerics_clampf32(real32 value, real32 minimum, real32 maximum);
```

blaze_numerics_clampf32 bounds a value inclusively, preserving NaN and signed zero.

**Errors:** unordered or NaN bounds are programmer errors (asserts).

### `blaze_numerics_minf64`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_minf64(real64 left, real64 right);
```

blaze_numerics_minf64 returns the floating minimum with fmin semantics.

### `blaze_numerics_maxf64`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_maxf64(real64 left, real64 right);
```

blaze_numerics_maxf64 returns the floating maximum with fmax semantics.

### `blaze_numerics_clampf64`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_clampf64(real64 value, real64 minimum, real64 maximum);
```

blaze_numerics_clampf64 bounds a value inclusively, preserving NaN and signed zero.

**Errors:** unordered or NaN bounds are programmer errors (asserts).

### `blaze_numerics_mini8`

```c
static NEXUS_MAYBE_UNUSED int8 blaze_numerics_mini8(int8 left, int8 right);
```

blaze_numerics_mini8 returns the smaller integer without conversion.

### `blaze_numerics_maxi8`

```c
static NEXUS_MAYBE_UNUSED int8 blaze_numerics_maxi8(int8 left, int8 right);
```

blaze_numerics_maxi8 returns the larger integer without conversion.

### `blaze_numerics_clampi8`

```c
static NEXUS_MAYBE_UNUSED int8 blaze_numerics_clampi8(int8 value, int8 minimum, int8 maximum);
```

blaze_numerics_clampi8 bounds an integer inclusively.

**Errors:** minimum greater than maximum is a programmer error (asserts).

### `blaze_numerics_mini16`

```c
static NEXUS_MAYBE_UNUSED int16 blaze_numerics_mini16(int16 left, int16 right);
```

blaze_numerics_mini16 returns the smaller integer without conversion.

### `blaze_numerics_maxi16`

```c
static NEXUS_MAYBE_UNUSED int16 blaze_numerics_maxi16(int16 left, int16 right);
```

blaze_numerics_maxi16 returns the larger integer without conversion.

### `blaze_numerics_clampi16`

```c
static NEXUS_MAYBE_UNUSED int16 blaze_numerics_clampi16(int16 value, int16 minimum, int16 maximum);
```

blaze_numerics_clampi16 bounds an integer inclusively.

**Errors:** minimum greater than maximum is a programmer error (asserts).

### `blaze_numerics_mini32`

```c
static NEXUS_MAYBE_UNUSED int32 blaze_numerics_mini32(int32 left, int32 right);
```

blaze_numerics_mini32 returns the smaller integer without conversion.

### `blaze_numerics_maxi32`

```c
static NEXUS_MAYBE_UNUSED int32 blaze_numerics_maxi32(int32 left, int32 right);
```

blaze_numerics_maxi32 returns the larger integer without conversion.

### `blaze_numerics_clampi32`

```c
static NEXUS_MAYBE_UNUSED int32 blaze_numerics_clampi32(int32 value, int32 minimum, int32 maximum);
```

blaze_numerics_clampi32 bounds an integer inclusively.

**Errors:** minimum greater than maximum is a programmer error (asserts).

### `blaze_numerics_mini64`

```c
static NEXUS_MAYBE_UNUSED int64 blaze_numerics_mini64(int64 left, int64 right);
```

blaze_numerics_mini64 returns the smaller integer without conversion.

### `blaze_numerics_maxi64`

```c
static NEXUS_MAYBE_UNUSED int64 blaze_numerics_maxi64(int64 left, int64 right);
```

blaze_numerics_maxi64 returns the larger integer without conversion.

### `blaze_numerics_clampi64`

```c
static NEXUS_MAYBE_UNUSED int64 blaze_numerics_clampi64(int64 value, int64 minimum, int64 maximum);
```

blaze_numerics_clampi64 bounds an integer inclusively.

**Errors:** minimum greater than maximum is a programmer error (asserts).

### `blaze_numerics_minu8`

```c
static NEXUS_MAYBE_UNUSED uint8 blaze_numerics_minu8(uint8 left, uint8 right);
```

blaze_numerics_minu8 returns the smaller integer without conversion.

### `blaze_numerics_maxu8`

```c
static NEXUS_MAYBE_UNUSED uint8 blaze_numerics_maxu8(uint8 left, uint8 right);
```

blaze_numerics_maxu8 returns the larger integer without conversion.

### `blaze_numerics_clampu8`

```c
static NEXUS_MAYBE_UNUSED uint8 blaze_numerics_clampu8(uint8 value, uint8 minimum, uint8 maximum);
```

blaze_numerics_clampu8 bounds an integer inclusively.

**Errors:** minimum greater than maximum is a programmer error (asserts).

### `blaze_numerics_minu16`

```c
static NEXUS_MAYBE_UNUSED uint16 blaze_numerics_minu16(uint16 left, uint16 right);
```

blaze_numerics_minu16 returns the smaller integer without conversion.

### `blaze_numerics_maxu16`

```c
static NEXUS_MAYBE_UNUSED uint16 blaze_numerics_maxu16(uint16 left, uint16 right);
```

blaze_numerics_maxu16 returns the larger integer without conversion.

### `blaze_numerics_clampu16`

```c
static NEXUS_MAYBE_UNUSED uint16 blaze_numerics_clampu16(uint16 value, uint16 minimum, uint16 maximum);
```

blaze_numerics_clampu16 bounds an integer inclusively.

**Errors:** minimum greater than maximum is a programmer error (asserts).

### `blaze_numerics_minu32`

```c
static NEXUS_MAYBE_UNUSED uint32 blaze_numerics_minu32(uint32 left, uint32 right);
```

blaze_numerics_minu32 returns the smaller integer without conversion.

### `blaze_numerics_maxu32`

```c
static NEXUS_MAYBE_UNUSED uint32 blaze_numerics_maxu32(uint32 left, uint32 right);
```

blaze_numerics_maxu32 returns the larger integer without conversion.

### `blaze_numerics_clampu32`

```c
static NEXUS_MAYBE_UNUSED uint32 blaze_numerics_clampu32(uint32 value, uint32 minimum, uint32 maximum);
```

blaze_numerics_clampu32 bounds an integer inclusively.

**Errors:** minimum greater than maximum is a programmer error (asserts).

### `blaze_numerics_minu64`

```c
static NEXUS_MAYBE_UNUSED uint64 blaze_numerics_minu64(uint64 left, uint64 right);
```

blaze_numerics_minu64 returns the smaller integer without conversion.

### `blaze_numerics_maxu64`

```c
static NEXUS_MAYBE_UNUSED uint64 blaze_numerics_maxu64(uint64 left, uint64 right);
```

blaze_numerics_maxu64 returns the larger integer without conversion.

### `blaze_numerics_clampu64`

```c
static NEXUS_MAYBE_UNUSED uint64 blaze_numerics_clampu64(uint64 value, uint64 minimum, uint64 maximum);
```

blaze_numerics_clampu64 bounds an integer inclusively.

**Errors:** minimum greater than maximum is a programmer error (asserts).

### `blaze_numerics_minilarge`

```c
static NEXUS_MAYBE_UNUSED int_large blaze_numerics_minilarge(int_large left, int_large right);
```

blaze_numerics_minilarge returns the smaller integer without conversion.

### `blaze_numerics_maxilarge`

```c
static NEXUS_MAYBE_UNUSED int_large blaze_numerics_maxilarge(int_large left, int_large right);
```

blaze_numerics_maxilarge returns the larger integer without conversion.

### `blaze_numerics_clampilarge`

```c
static NEXUS_MAYBE_UNUSED int_large blaze_numerics_clampilarge(int_large value, int_large minimum, int_large maximum);
```

blaze_numerics_clampilarge bounds an integer inclusively.

**Errors:** minimum greater than maximum is a programmer error (asserts).

### `blaze_numerics_minularge`

```c
static NEXUS_MAYBE_UNUSED uint_large blaze_numerics_minularge(uint_large left, uint_large right);
```

blaze_numerics_minularge returns the smaller integer without conversion.

### `blaze_numerics_maxularge`

```c
static NEXUS_MAYBE_UNUSED uint_large blaze_numerics_maxularge(uint_large left, uint_large right);
```

blaze_numerics_maxularge returns the larger integer without conversion.

### `blaze_numerics_clampularge`

```c
static NEXUS_MAYBE_UNUSED uint_large blaze_numerics_clampularge(uint_large value, uint_large minimum, uint_large maximum);
```

blaze_numerics_clampularge bounds an integer inclusively.

**Errors:** minimum greater than maximum is a programmer error (asserts).

### `blaze_numerics_minu128`

```c
static NEXUS_MAYBE_UNUSED uint128 blaze_numerics_minu128(uint128 left, uint128 right);
```

blaze_numerics_minu128 returns the smaller unsigned 128-bit integer.

### `blaze_numerics_maxu128`

```c
static NEXUS_MAYBE_UNUSED uint128 blaze_numerics_maxu128(uint128 left, uint128 right);
```

blaze_numerics_maxu128 returns the larger unsigned 128-bit integer.

### `blaze_numerics_clampu128`

```c
static NEXUS_MAYBE_UNUSED uint128 blaze_numerics_clampu128(uint128 value, uint128 minimum, uint128 maximum);
```

blaze_numerics_clampu128 bounds an unsigned 128-bit integer inclusively.

**Errors:** minimum greater than maximum is a programmer error (asserts).

### `blaze_numerics_add_checkedi8`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_numerics_add_checkedi8(int8 left, int8 right, int8 *out_sum);
```

blaze_numerics_add_checkedi8 adds two int8 values when the sum is an int8.

**Params:**

- `out_sum` out; written only on TRUE

**Returns:** FALSE when the sum does not fit.

**Errors:** a NULL out_sum is a programmer error (asserts).

### `blaze_numerics_add_checkedi16`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_numerics_add_checkedi16(int16 left, int16 right, int16 *out_sum);
```

blaze_numerics_add_checkedi16 adds two int16 values when the sum is an int16.

**Params:**

- `out_sum` out; written only on TRUE

**Returns:** FALSE when the sum does not fit.

**Errors:** a NULL out_sum is a programmer error (asserts).

### `blaze_numerics_add_checkedi32`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_numerics_add_checkedi32(int32 left, int32 right, int32 *out_sum);
```

blaze_numerics_add_checkedi32 adds two int32 values when the sum is an int32.

**Params:**

- `out_sum` out; written only on TRUE

**Returns:** FALSE when the sum does not fit.

**Errors:** a NULL out_sum is a programmer error (asserts).

### `blaze_numerics_add_checkedi64`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_numerics_add_checkedi64(int64 left, int64 right, int64 *out_sum);
```

blaze_numerics_add_checkedi64 adds two int64 values when the sum is an int64.

**Params:**

- `out_sum` out; written only on TRUE

**Returns:** FALSE when the sum does not fit.

**Errors:** a NULL out_sum is a programmer error (asserts).

### `blaze_numerics_add_checkedu8`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_numerics_add_checkedu8(uint8 left, uint8 right, uint8 *out_sum);
```

blaze_numerics_add_checkedu8 adds two uint8 values when the sum is a uint8.

**Params:**

- `out_sum` out; written only on TRUE

**Returns:** FALSE when the sum does not fit.

**Errors:** a NULL out_sum is a programmer error (asserts).

### `blaze_numerics_add_checkedu16`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_numerics_add_checkedu16(uint16 left, uint16 right, uint16 *out_sum);
```

blaze_numerics_add_checkedu16 adds two uint16 values when the sum is a uint16.

**Params:**

- `out_sum` out; written only on TRUE

**Returns:** FALSE when the sum does not fit.

**Errors:** a NULL out_sum is a programmer error (asserts).

### `blaze_numerics_add_checkedu32`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_numerics_add_checkedu32(uint32 left, uint32 right, uint32 *out_sum);
```

blaze_numerics_add_checkedu32 adds two uint32 values when the sum is a uint32.

**Params:**

- `out_sum` out; written only on TRUE

**Returns:** FALSE when the sum does not fit.

**Errors:** a NULL out_sum is a programmer error (asserts).

### `blaze_numerics_add_checkedu64`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_numerics_add_checkedu64(uint64 left, uint64 right, uint64 *out_sum);
```

blaze_numerics_add_checkedu64 adds two uint64 values when the sum is a uint64.

**Params:**

- `out_sum` out; written only on TRUE

**Returns:** FALSE when the sum does not fit.

**Errors:** a NULL out_sum is a programmer error (asserts).

### `blaze_numerics_add_signed_checkedu8`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_numerics_add_signed_checkedu8(uint8 value, int8 offset, uint8 *out_sum);
```

blaze_numerics_add_signed_checkedu8 adds an int8 offset to a uint8 value when the result is a uint8.

**Params:**

- `out_sum` out; written only on TRUE

**Returns:** FALSE when the result would be below 0 or above the largest uint8.

**Errors:** a NULL out_sum is a programmer error (asserts).

### `blaze_numerics_add_signed_checkedu16`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_numerics_add_signed_checkedu16(uint16 value, int16 offset, uint16 *out_sum);
```

blaze_numerics_add_signed_checkedu16 adds an int16 offset to a uint16 value when the result is a uint16.

**Params:**

- `out_sum` out; written only on TRUE

**Returns:** FALSE when the result would be below 0 or above the largest uint16.

**Errors:** a NULL out_sum is a programmer error (asserts).

### `blaze_numerics_add_signed_checkedu32`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_numerics_add_signed_checkedu32(uint32 value, int32 offset, uint32 *out_sum);
```

blaze_numerics_add_signed_checkedu32 adds an int32 offset to a uint32 value when the result is a uint32.

**Params:**

- `out_sum` out; written only on TRUE

**Returns:** FALSE when the result would be below 0 or above the largest uint32.

**Errors:** a NULL out_sum is a programmer error (asserts).

### `blaze_numerics_add_signed_checkedu64`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_numerics_add_signed_checkedu64(uint64 value, int64 offset, uint64 *out_sum);
```

blaze_numerics_add_signed_checkedu64 adds an int64 offset to a uint64 value when the result is a uint64.

**Params:**

- `out_sum` out; written only on TRUE

**Returns:** FALSE when the result would be below 0 or above the largest uint64.

**Errors:** a NULL out_sum is a programmer error (asserts).

### `blaze_numerics_lerp`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_numerics_lerp(f_real left, f_real right, f_real weight);
```

blaze_numerics_lerp linearly interpolates finite real endpoints.

Weight zero returns left exactly; weight one returns right exactly,
including their zero signs. Weights outside \[0, 1\] extrapolate without
clamping. Equal endpoints return that value for every finite weight.
Interpolation stays finite and between the endpoints, even when their
difference would overflow. Results are monotonic in weight; rounding may
produce plateaus. Extrapolation may overflow to infinity.

**Returns:** an approximation to left + weight \* (right - left).

**Errors:** non-finite endpoints or weight are programmer errors (asserts).

### `blaze_numerics_lerpf32`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_numerics_lerpf32(real32 left, real32 right, real32 weight);
```

blaze_numerics_lerpf32 linearly interpolates finite real endpoints.

Weight zero returns left exactly; weight one returns right exactly,
including their zero signs. Weights outside \[0, 1\] extrapolate without
clamping. Equal endpoints return that value for every finite weight.
Interpolation stays finite and between the endpoints, even when their
difference would overflow. Results are monotonic in weight; rounding may
produce plateaus. Extrapolation may overflow to infinity.

**Returns:** an approximation to left + weight \* (right - left).

**Errors:** non-finite endpoints or weight are programmer errors (asserts).

### `blaze_numerics_lerpf64`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_lerpf64(real64 left, real64 right, real64 weight);
```

blaze_numerics_lerpf64 linearly interpolates finite real endpoints.

Weight zero returns left exactly; weight one returns right exactly,
including their zero signs. Weights outside \[0, 1\] extrapolate without
clamping. Equal endpoints return that value for every finite weight.
Interpolation stays finite and between the endpoints, even when their
difference would overflow. Results are monotonic in weight; rounding may
produce plateaus. Extrapolation may overflow to infinity.

**Returns:** an approximation to left + weight \* (right - left).

**Errors:** non-finite endpoints or weight are programmer errors (asserts).

### `blaze_numerics_lerpi8`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_lerpi8(int8 left, int8 right, real64 weight);
```

blaze_numerics_lerpi8 interpolates int8 endpoints as real64.

Endpoints are converted to real64 before interpolation.
Weight semantics and finite-weight checks follow blaze_numerics_lerpf64.

**Returns:** a real64 result retaining fractional interpolation.

**Errors:** a non-finite weight is a programmer error (asserts).

### `blaze_numerics_lerpi16`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_lerpi16(int16 left, int16 right, real64 weight);
```

blaze_numerics_lerpi16 interpolates int16 endpoints as real64.

Endpoints are converted to real64 before interpolation.
Weight semantics and finite-weight checks follow blaze_numerics_lerpf64.

**Returns:** a real64 result retaining fractional interpolation.

**Errors:** a non-finite weight is a programmer error (asserts).

### `blaze_numerics_lerpi32`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_lerpi32(int32 left, int32 right, real64 weight);
```

blaze_numerics_lerpi32 interpolates int32 endpoints as real64.

Endpoints are converted to real64 before interpolation.
Weight semantics and finite-weight checks follow blaze_numerics_lerpf64.

**Returns:** a real64 result retaining fractional interpolation.

**Errors:** a non-finite weight is a programmer error (asserts).

### `blaze_numerics_lerpi64`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_lerpi64(int64 left, int64 right, real64 weight);
```

blaze_numerics_lerpi64 interpolates int64 endpoints as real64.

Endpoints are converted to real64 before interpolation.
Values beyond 53 significant binary digits may round on conversion;
endpoint and monotonicity guarantees apply to those converted values.
Weight semantics and finite-weight checks follow blaze_numerics_lerpf64.

**Returns:** a real64 result retaining fractional interpolation.

**Errors:** a non-finite weight is a programmer error (asserts).

### `blaze_numerics_lerpu8`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_lerpu8(uint8 left, uint8 right, real64 weight);
```

blaze_numerics_lerpu8 interpolates uint8 endpoints as real64.

Endpoints are converted to real64 before interpolation.
Weight semantics and finite-weight checks follow blaze_numerics_lerpf64.

**Returns:** a real64 result retaining fractional interpolation.

**Errors:** a non-finite weight is a programmer error (asserts).

### `blaze_numerics_lerpu16`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_lerpu16(uint16 left, uint16 right, real64 weight);
```

blaze_numerics_lerpu16 interpolates uint16 endpoints as real64.

Endpoints are converted to real64 before interpolation.
Weight semantics and finite-weight checks follow blaze_numerics_lerpf64.

**Returns:** a real64 result retaining fractional interpolation.

**Errors:** a non-finite weight is a programmer error (asserts).

### `blaze_numerics_lerpu32`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_lerpu32(uint32 left, uint32 right, real64 weight);
```

blaze_numerics_lerpu32 interpolates uint32 endpoints as real64.

Endpoints are converted to real64 before interpolation.
Weight semantics and finite-weight checks follow blaze_numerics_lerpf64.

**Returns:** a real64 result retaining fractional interpolation.

**Errors:** a non-finite weight is a programmer error (asserts).

### `blaze_numerics_lerpu64`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_lerpu64(uint64 left, uint64 right, real64 weight);
```

blaze_numerics_lerpu64 interpolates uint64 endpoints as real64.

Endpoints are converted to real64 before interpolation.
Values beyond 53 significant binary digits may round on conversion;
endpoint and monotonicity guarantees apply to those converted values.
Weight semantics and finite-weight checks follow blaze_numerics_lerpf64.

**Returns:** a real64 result retaining fractional interpolation.

**Errors:** a non-finite weight is a programmer error (asserts).

### `blaze_numerics_lerpilarge`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_lerpilarge(int_large left, int_large right, real64 weight);
```

blaze_numerics_lerpilarge interpolates int_large endpoints as real64.

Endpoints are converted to real64 before interpolation.
Values beyond 53 significant binary digits may round on conversion;
endpoint and monotonicity guarantees apply to those converted values.
Weight semantics and finite-weight checks follow blaze_numerics_lerpf64.

**Returns:** a real64 result retaining fractional interpolation.

**Errors:** a non-finite weight is a programmer error (asserts).

### `blaze_numerics_lerpularge`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_lerpularge(uint_large left, uint_large right, real64 weight);
```

blaze_numerics_lerpularge interpolates uint_large endpoints as real64.

Endpoints are converted to real64 before interpolation.
Values beyond 53 significant binary digits may round on conversion;
endpoint and monotonicity guarantees apply to those converted values.
Weight semantics and finite-weight checks follow blaze_numerics_lerpf64.

**Returns:** a real64 result retaining fractional interpolation.

**Errors:** a non-finite weight is a programmer error (asserts).

### `blaze_numerics_lerpu128`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_lerpu128(uint128 left, uint128 right, real64 weight);
```

blaze_numerics_lerpu128 interpolates uint128 endpoints as real64.

Endpoints are converted to real64 before interpolation.
Values beyond 53 significant binary digits may round on conversion;
endpoint and monotonicity guarantees apply to those converted values.
Weight semantics and finite-weight checks follow blaze_numerics_lerpf64.

**Returns:** a real64 result retaining fractional interpolation.

**Errors:** a non-finite weight is a programmer error (asserts).

### `blaze_numerics_ldexp`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_numerics_ldexp(f_real value, int32 exponent);
```

### `blaze_numerics_ldexpf32`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_numerics_ldexpf32(real32 value, int32 exponent);
```

### `blaze_numerics_ldexpf64`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_ldexpf64(real64 value, int32 exponent);
```

### `blaze_numerics_scalbn`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_numerics_scalbn(f_real value, int32 exponent);
```

### `blaze_numerics_scalbnf32`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_numerics_scalbnf32(real32 value, int32 exponent);
```

### `blaze_numerics_scalbnf64`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_scalbnf64(real64 value, int32 exponent);
```

### `blaze_numerics_scalbln`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_numerics_scalbln(f_real value, long exponent);
```

### `blaze_numerics_scalblnf32`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_numerics_scalblnf32(real32 value, long exponent);
```

### `blaze_numerics_scalblnf64`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_scalblnf64(real64 value, long exponent);
```

### `blaze_numerics_frexp`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_numerics_frexp(f_real value, int32 *exponent);
```

### `blaze_numerics_frexpf32`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_numerics_frexpf32(real32 value, int32 *exponent);
```

### `blaze_numerics_frexpf64`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_frexpf64(real64 value, int32 *exponent);
```

### `blaze_numerics_modf`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_numerics_modf(f_real value, f_real *integer_part);
```

### `blaze_numerics_modff32`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_numerics_modff32(real32 value, real32 *integer_part);
```

### `blaze_numerics_modff64`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_modff64(real64 value, real64 *integer_part);
```

## PROJECTION

### `BPV_AVERAGE_CHANGE`

```c
typedef enum BProjectionVariant {
  BPV_AVERAGE_CHANGE = 0,

  BPV_COUNT
} BProjectionVariant;
```

variants for extrapolating equally spaced numeric observations.

**Values:**

BPV_AVERAGE_CHANGE uses mean consecutive change; BPV_COUNT is a sentinel.

### `BProjectionSeries`

```c
typedef struct BProjectionSeries {
  uint32 history_start_offset;
  uint32 history_size;
} BProjectionSeries;
```

one series within a caller-owned flat history buffer.

sample order is chronological; sample intervals are caller-selected.

**Fields:**

- `history_start_offset` element offset of the first observation
- `history_size` number of observations; at least one for projection

**Ownership:** a plain value owned by the caller; retains no pointers.

### `BLAZE_ERROR_LIBRARY_IDENTIFIER`

```c
#define BLAZE_ERROR_LIBRARY_IDENTIFIER NEXUS_PROGRAM_ERROR_LIBRARY_IDENTIFIER_CREATE((uint32)'B', (uint32)'L', (uint32)'A', (uint32)'Z')
```

Blaze's BLAZ library identifier for Nexus error codes.

### `BLAZE_ERROR_PROJECTION_FACILITY`

```c
#define BLAZE_ERROR_PROJECTION_FACILITY NEXUS_PROGRAM_ERROR_FACILITY_IDENTIFIER_CREATE((uint32)'P', (uint32)'R', (uint32)'O', (uint32)'J')
```

the PROJ facility for numeric projection errors.

### `BProjectionErrorCategory`

```c
typedef enum BProjectionErrorCategory {
  BPEC_INPUT,

  BPEC_COUNT
} BProjectionErrorCategory;
```

categories of numeric projection failures.

### `BLAZE_PROJECTION_ERROR_LIST`

```c
#define BLAZE_PROJECTION_ERROR_LIST(X, library, facility)                                                                                            \
  X(BLAZE_ERROR_PROJECTION_EMPTY_HISTORY, (uint32)BPEC_INPUT, 1u, library, facility)                                                                 \
  X(BLAZE_ERROR_PROJECTION_ZERO_SERIES, (uint32)BPEC_INPUT, 2u, library, facility)                                                                   \
  X(BLAZE_ERROR_PROJECTION_ZERO_PERIODS, (uint32)BPEC_INPUT, 3u, library, facility)                                                                  \
  X(BLAZE_ERROR_PROJECTION_UNSUPPORTED_VARIANT, (uint32)BPEC_INPUT, 4u, library, facility)                                                           \
  X(BLAZE_ERROR_PROJECTION_OUTPUT_TOO_LARGE, (uint32)BPEC_INPUT, 5u, library, facility)                                                              \
  X(BLAZE_ERROR_PROJECTION_NONFINITE_HISTORY, (uint32)BPEC_INPUT, 6u, library, facility)
```

recoverable input errors returned by numeric projections.

### `BProjectionError`

```c
NEXUS_ERROR_FACILITY_DEFINE(BProjectionError, BLAZE_ERROR_LIBRARY_IDENTIFIER, BLAZE_ERROR_PROJECTION_FACILITY, BLAZE_PROJECTION_ERROR_LIST)
```

### `blaze_projection_extrapolate_i8`

```c
extern NexusError *blaze_projection_extrapolate_i8(BProjectionVariant variant, const int8 *history, const BProjectionSeries *series,
                                                   uint32 series_count, uint32 required_projection, int8 *out_projection);
```

extrapolates a batch of int8 series with exact integer arithmetic.

Uses the same batch layout and validation as blaze_projection_extrapolate_u32.
Rounds halfway cases away from zero and saturates to the int8 range.
Retains every input bit, including near the type's limits.

**Ownership:** buffers remain caller-owned; output must not overlap input buffers.

**Errors:**

NULL buffers assert in developer mode. Returns the projection input errors
documented by blaze_projection_extrapolate_u32, leaving output untouched.

**Thread-safety:** valid calls are independent; failures follow Nexus's error-pool policy.

**Complexity:** O(series_count \* required_projection) time and O(1) auxiliary space.

**See:** blaze_projection_extrapolate_u32

### `blaze_projection_extrapolate_u8`

```c
extern NexusError *blaze_projection_extrapolate_u8(BProjectionVariant variant, const uint8 *history, const BProjectionSeries *series,
                                                   uint32 series_count, uint32 required_projection, uint8 *out_projection);
```

extrapolates a batch of uint8 series with exact integer arithmetic.

Uses the same batch layout and validation as blaze_projection_extrapolate_u32.
Rounds halfway cases away from zero and saturates to the uint8 range.
Retains every input bit, including near the type's limits.

**Ownership:** buffers remain caller-owned; output must not overlap input buffers.

**Errors:**

NULL buffers assert in developer mode. Returns the projection input errors
documented by blaze_projection_extrapolate_u32, leaving output untouched.

**Thread-safety:** valid calls are independent; failures follow Nexus's error-pool policy.

**Complexity:** O(series_count \* required_projection) time and O(1) auxiliary space.

**See:** blaze_projection_extrapolate_u32

### `blaze_projection_extrapolate_i16`

```c
extern NexusError *blaze_projection_extrapolate_i16(BProjectionVariant variant, const int16 *history, const BProjectionSeries *series,
                                                    uint32 series_count, uint32 required_projection, int16 *out_projection);
```

extrapolates a batch of int16 series with exact integer arithmetic.

Uses the same batch layout and validation as blaze_projection_extrapolate_u32.
Rounds halfway cases away from zero and saturates to the int16 range.
Retains every input bit, including near the type's limits.

**Ownership:** buffers remain caller-owned; output must not overlap input buffers.

**Errors:**

NULL buffers assert in developer mode. Returns the projection input errors
documented by blaze_projection_extrapolate_u32, leaving output untouched.

**Thread-safety:** valid calls are independent; failures follow Nexus's error-pool policy.

**Complexity:** O(series_count \* required_projection) time and O(1) auxiliary space.

**See:** blaze_projection_extrapolate_u32

### `blaze_projection_extrapolate_u16`

```c
extern NexusError *blaze_projection_extrapolate_u16(BProjectionVariant variant, const uint16 *history, const BProjectionSeries *series,
                                                    uint32 series_count, uint32 required_projection, uint16 *out_projection);
```

extrapolates a batch of uint16 series with exact integer arithmetic.

Uses the same batch layout and validation as blaze_projection_extrapolate_u32.
Rounds halfway cases away from zero and saturates to the uint16 range.
Retains every input bit, including near the type's limits.

**Ownership:** buffers remain caller-owned; output must not overlap input buffers.

**Errors:**

NULL buffers assert in developer mode. Returns the projection input errors
documented by blaze_projection_extrapolate_u32, leaving output untouched.

**Thread-safety:** valid calls are independent; failures follow Nexus's error-pool policy.

**Complexity:** O(series_count \* required_projection) time and O(1) auxiliary space.

**See:** blaze_projection_extrapolate_u32

### `blaze_projection_extrapolate_i32`

```c
extern NexusError *blaze_projection_extrapolate_i32(BProjectionVariant variant, const int32 *history, const BProjectionSeries *series,
                                                    uint32 series_count, uint32 required_projection, int32 *out_projection);
```

extrapolates a batch of int32 series with exact integer arithmetic.

Uses the same batch layout and validation as blaze_projection_extrapolate_u32.
Rounds halfway cases away from zero and saturates to the int32 range.
Retains every input bit, including near the type's limits.

**Ownership:** buffers remain caller-owned; output must not overlap input buffers.

**Errors:**

NULL buffers assert in developer mode. Returns the projection input errors
documented by blaze_projection_extrapolate_u32, leaving output untouched.

**Thread-safety:** valid calls are independent; failures follow Nexus's error-pool policy.

**Complexity:** O(series_count \* required_projection) time and O(1) auxiliary space.

**See:** blaze_projection_extrapolate_u32

### `blaze_projection_extrapolate_u32`

```c
extern NexusError *blaze_projection_extrapolate_u32(BProjectionVariant variant, const uint32 *history, const BProjectionSeries *series,
                                                    uint32 series_count, uint32 required_projection, uint32 *out_projection);
```

extrapolates a batch of uint32 series into densely packed output rows.

BPV_AVERAGE_CHANGE uses drift = (last - first) / (size - 1), or zero for
a single observation. Future sample k is last + drift \* k, starting at k = 1.
Integer arithmetic preserves the full input width. Results round halfway
cases away from zero and saturate to the uint32 range.
Validates the complete batch before writing; dispatches the variant once.

**Params:**

- `history` borrowed flat observations; each series range must fit this buffer
- `series` borrowed array of series_count ranges; ranges may overlap each other
- `required_projection` number of future observations per series, at least one
- `out_projection` writable series_count \* required_projection elements;
  row i begins at i \* required_projection, independent of history offsets

**Ownership:** All buffers remain caller-owned. Output must not overlap history or descriptors.

**Errors:**

NULL buffers are programmer errors (asserts in developer mode).
Returns GLOBAL_BLAZE_ERROR_PROJECTION_EMPTY_HISTORY for an empty series,
GLOBAL_BLAZE_ERROR_PROJECTION_ZERO_SERIES for zero series,
GLOBAL_BLAZE_ERROR_PROJECTION_ZERO_PERIODS for zero projection length,
GLOBAL_BLAZE_ERROR_PROJECTION_UNSUPPORTED_VARIANT for an unknown variant, or
GLOBAL_BLAZE_ERROR_PROJECTION_OUTPUT_TOO_LARGE if output bytes exceed size_t.
Input errors leave every output element untouched.

**Thread-safety:**

Independent for disjoint outputs. Serialize failures with other Nexus
error-pool users unless the pool is configured for concurrent access.

**Complexity:** O(series_count \* required_projection) time, O(1) auxiliary space; no heap allocation.

### `blaze_projection_extrapolate_i64`

```c
extern NexusError *blaze_projection_extrapolate_i64(BProjectionVariant variant, const int64 *history, const BProjectionSeries *series,
                                                    uint32 series_count, uint32 required_projection, int64 *out_projection);
```

extrapolates a batch of int64 series with exact integer arithmetic.

Uses the same batch layout and validation as blaze_projection_extrapolate_u32.
Rounds halfway cases away from zero and saturates to the int64 range.
Retains every input bit, including near the type's limits.

**Ownership:** buffers remain caller-owned; output must not overlap input buffers.

**Errors:**

NULL buffers assert in developer mode. Returns the projection input errors
documented by blaze_projection_extrapolate_u32, leaving output untouched.

**Thread-safety:** valid calls are independent; failures follow Nexus's error-pool policy.

**Complexity:** O(series_count \* required_projection) time and O(1) auxiliary space.

**See:** blaze_projection_extrapolate_u32

### `blaze_projection_extrapolate_u64`

```c
extern NexusError *blaze_projection_extrapolate_u64(BProjectionVariant variant, const uint64 *history, const BProjectionSeries *series,
                                                    uint32 series_count, uint32 required_projection, uint64 *out_projection);
```

extrapolates a batch of uint64 series with exact integer arithmetic.

Uses the same batch layout and validation as blaze_projection_extrapolate_u32.
Rounds halfway cases away from zero and saturates to the uint64 range.
Retains every input bit, including near the type's limits.

**Ownership:** buffers remain caller-owned; output must not overlap input buffers.

**Errors:**

NULL buffers assert in developer mode. Returns the projection input errors
documented by blaze_projection_extrapolate_u32, leaving output untouched.

**Thread-safety:** valid calls are independent; failures follow Nexus's error-pool policy.

**Complexity:** O(series_count \* required_projection) time and O(1) auxiliary space.

**See:** blaze_projection_extrapolate_u32

### `blaze_projection_extrapolate_u128`

```c
extern NexusError *blaze_projection_extrapolate_u128(BProjectionVariant variant, const uint128 *history, const BProjectionSeries *series,
                                                     uint32 series_count, uint32 required_projection, uint128 *out_projection);
```

extrapolates a batch of uint128 series with exact integer arithmetic.

Uses the same batch layout and validation as blaze_projection_extrapolate_u32.
Rounds halfway cases away from zero and saturates to the uint128 range.
Retains every input bit, including near the type's limits.

**Ownership:** buffers remain caller-owned; output must not overlap input buffers.

**Errors:**

NULL buffers assert in developer mode. Returns the projection input errors
documented by blaze_projection_extrapolate_u32, leaving output untouched.

**Thread-safety:** valid calls are independent; failures follow Nexus's error-pool policy.

**Complexity:** O(series_count \* required_projection) time and O(1) auxiliary space.

**See:** blaze_projection_extrapolate_u32

### `blaze_projection_extrapolate_f32`

```c
extern NexusError *blaze_projection_extrapolate_f32(BProjectionVariant variant, const real32 *history, const BProjectionSeries *series,
                                                    uint32 series_count, uint32 required_projection, real32 *out_projection);
```

extrapolates a batch of real32 series, retaining fractional results.

Uses the same batch layout as blaze_projection_extrapolate_u32. The
average-change variant uses only each history's first and last observations.
Those endpoints must be finite; interior samples are not read. Arithmetic
uses real64 and fused multiply-add; output saturates to finite real32 bounds.
A constant series preserves its final observation, including signed zero.

**Ownership:** buffers remain caller-owned; output must not overlap input buffers.

**Errors:**

NULL buffers assert in developer mode. Returns the projection input errors
documented by blaze_projection_extrapolate_u32, plus
GLOBAL_BLAZE_ERROR_PROJECTION_NONFINITE_HISTORY for NaN or infinite endpoints.
Validation of the complete batch precedes all output writes.

**Thread-safety:** valid calls are independent; failures follow Nexus's error-pool policy.

**Complexity:** O(series_count \* required_projection) time and O(1) auxiliary space.

**See:** blaze_projection_extrapolate_u32

### `blaze_projection_extrapolate_f64`

```c
extern NexusError *blaze_projection_extrapolate_f64(BProjectionVariant variant, const real64 *history, const BProjectionSeries *series,
                                                    uint32 series_count, uint32 required_projection, real64 *out_projection);
```

extrapolates a batch of real64 series, retaining fractional results.

Uses the same batch layout as blaze_projection_extrapolate_u32. The
average-change variant uses only each history's first and last observations.
Those endpoints must be finite; interior samples are not read. Arithmetic
uses real64 and fused multiply-add; output saturates to finite real64 bounds.
A constant series preserves its final observation, including signed zero.

**Ownership:** buffers remain caller-owned; output must not overlap input buffers.

**Errors:**

NULL buffers assert in developer mode. Returns the projection input errors
documented by blaze_projection_extrapolate_u32, plus
GLOBAL_BLAZE_ERROR_PROJECTION_NONFINITE_HISTORY for NaN or infinite endpoints.
Validation of the complete batch precedes all output writes.

**Thread-safety:** valid calls are independent; failures follow Nexus's error-pool policy.

**Complexity:** O(series_count \* required_projection) time and O(1) auxiliary space.

**See:** blaze_projection_extrapolate_u32

### `blaze_projection_extrapolate`

```c
#define blaze_projection_extrapolate blaze_projection_extrapolate_f64
```

extrapolates f_real series using the including translation unit's precision.

aliases the fixed-precision operation without changing the library ABI.

**See:** blaze_projection_extrapolate_f32, blaze_projection_extrapolate_f64

### `blaze_projection_extrapolate_ilarge`

```c
#define blaze_projection_extrapolate_ilarge blaze_projection_extrapolate_i64
```

extrapolates native-width signed integer series without narrowing.

**See:** blaze_projection_extrapolate_i32, blaze_projection_extrapolate_i64

### `blaze_projection_extrapolate_ularge`

```c
#define blaze_projection_extrapolate_ularge blaze_projection_extrapolate_u64
```

extrapolates native-width unsigned integer series without narrowing.

**See:** blaze_projection_extrapolate_u32, blaze_projection_extrapolate_u64

### `blaze_numerics_midpoint`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_numerics_midpoint(f_real left, f_real right);
```

average two finite f_real values without premature overflow or underflow.

**Returns:** their floating midpoint, within the closed endpoint interval.

**Errors:** non-finite endpoints assert.

### `blaze_numerics_midpointf32`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_numerics_midpointf32(real32 left, real32 right);
```

average two finite real32 values without premature overflow or underflow.

**Returns:** their floating midpoint, within the closed endpoint interval.

**Errors:** non-finite endpoints assert.

### `blaze_numerics_midpointf64`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_midpointf64(real64 left, real64 right);
```

average two finite real64 values without premature overflow or underflow.

**Returns:** their floating midpoint, within the closed endpoint interval.

**Errors:** non-finite endpoints assert.

## COMPLEX

### `BComplex32`

```c
typedef struct BComplex32 {
  real32 real;
  real32 imaginary;
} BComplex32;
```

### `BComplex64`

```c
typedef struct BComplex64 {
  real64 real;
  real64 imaginary;
} BComplex64;
```

### `blaze_complex32_make`

```c
static NEXUS_MAYBE_UNUSED BComplex32 blaze_complex32_make(real32 real, real32 imaginary);
```

### `blaze_complex32_add`

```c
static NEXUS_MAYBE_UNUSED BComplex32 blaze_complex32_add(BComplex32 a, BComplex32 b);
```

### `blaze_complex32_subtract`

```c
static NEXUS_MAYBE_UNUSED BComplex32 blaze_complex32_subtract(BComplex32 a, BComplex32 b);
```

### `blaze_complex32_multiply`

```c
static NEXUS_MAYBE_UNUSED BComplex32 blaze_complex32_multiply(BComplex32 a, BComplex32 b);
```

### `blaze_complex32_divide`

```c
static NEXUS_MAYBE_UNUSED BComplex32 blaze_complex32_divide(BComplex32 a, BComplex32 b);
```

### `blaze_complex32_scale`

```c
static NEXUS_MAYBE_UNUSED BComplex32 blaze_complex32_scale(BComplex32 value, real32 scalar);
```

### `blaze_complex32_negate`

```c
static NEXUS_MAYBE_UNUSED BComplex32 blaze_complex32_negate(BComplex32 value);
```

### `blaze_complex32_conjugate`

```c
static NEXUS_MAYBE_UNUSED BComplex32 blaze_complex32_conjugate(BComplex32 value);
```

### `blaze_complex32_magnitude_squared`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_complex32_magnitude_squared(BComplex32 value);
```

### `blaze_complex32_magnitude`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_complex32_magnitude(BComplex32 value);
```

### `blaze_complex32_phase`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_complex32_phase(BComplex32 value);
```

### `blaze_complex32_from_polar`

```c
static NEXUS_MAYBE_UNUSED BComplex32 blaze_complex32_from_polar(real32 magnitude, real32 angle);
```

### `blaze_complex32_from_angle`

```c
static NEXUS_MAYBE_UNUSED BComplex32 blaze_complex32_from_angle(real32 angle);
```

### `blaze_complex64_make`

```c
static NEXUS_MAYBE_UNUSED BComplex64 blaze_complex64_make(real64 real, real64 imaginary);
```

### `blaze_complex64_add`

```c
static NEXUS_MAYBE_UNUSED BComplex64 blaze_complex64_add(BComplex64 a, BComplex64 b);
```

### `blaze_complex64_subtract`

```c
static NEXUS_MAYBE_UNUSED BComplex64 blaze_complex64_subtract(BComplex64 a, BComplex64 b);
```

### `blaze_complex64_multiply`

```c
static NEXUS_MAYBE_UNUSED BComplex64 blaze_complex64_multiply(BComplex64 a, BComplex64 b);
```

### `blaze_complex64_divide`

```c
static NEXUS_MAYBE_UNUSED BComplex64 blaze_complex64_divide(BComplex64 a, BComplex64 b);
```

### `blaze_complex64_scale`

```c
static NEXUS_MAYBE_UNUSED BComplex64 blaze_complex64_scale(BComplex64 value, real64 scalar);
```

### `blaze_complex64_negate`

```c
static NEXUS_MAYBE_UNUSED BComplex64 blaze_complex64_negate(BComplex64 value);
```

### `blaze_complex64_conjugate`

```c
static NEXUS_MAYBE_UNUSED BComplex64 blaze_complex64_conjugate(BComplex64 value);
```

### `blaze_complex64_magnitude_squared`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_complex64_magnitude_squared(BComplex64 value);
```

### `blaze_complex64_magnitude`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_complex64_magnitude(BComplex64 value);
```

### `blaze_complex64_phase`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_complex64_phase(BComplex64 value);
```

### `blaze_complex64_from_polar`

```c
static NEXUS_MAYBE_UNUSED BComplex64 blaze_complex64_from_polar(real64 magnitude, real64 angle);
```

### `blaze_complex64_from_angle`

```c
static NEXUS_MAYBE_UNUSED BComplex64 blaze_complex64_from_angle(real64 angle);
```

## VECTORS

### `B_VECTOR2`

```c
#define B_VECTOR2(component_type, label) ...
```

a 2D vector with the selected component type.

### `blaze_vector2f_make`

```c
static NEXUS_MAYBE_UNUSED BVector2f blaze_vector2f_make(f_real x_value, f_real y_value);
```

construct a BVector2f from its components.

### `blaze_vector2f_add`

```c
static NEXUS_MAYBE_UNUSED BVector2f blaze_vector2f_add(BVector2f a, BVector2f b);
```

add two vectors componentwise.

### `blaze_vector2f_subtract`

```c
static NEXUS_MAYBE_UNUSED BVector2f blaze_vector2f_subtract(BVector2f a, BVector2f b);
```

subtract two vectors componentwise.

### `blaze_vector2f_multiply`

```c
static NEXUS_MAYBE_UNUSED BVector2f blaze_vector2f_multiply(BVector2f a, BVector2f b);
```

multiply two vectors componentwise.

### `blaze_vector2f_divide`

```c
static NEXUS_MAYBE_UNUSED BVector2f blaze_vector2f_divide(BVector2f a, BVector2f b);
```

divide two vectors componentwise.

**Errors:** zero divisor components are programmer errors (asserts in developer mode).

### `blaze_vector2f_add_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector2f blaze_vector2f_add_scalar(BVector2f vector, f_real scalar);
```

add a scalar componentwise with a vector.

### `blaze_vector2f_subtract_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector2f blaze_vector2f_subtract_scalar(BVector2f vector, f_real scalar);
```

subtract a scalar from every vector component.

### `blaze_vector2f_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector2f blaze_vector2f_multiply_scalar(BVector2f vector, f_real scalar);
```

multiply a scalar componentwise with a vector.

### `blaze_vector2f_divide_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector2f blaze_vector2f_divide_scalar(BVector2f vector, f_real scalar);
```

divide every vector component by a scalar.

**Errors:** a zero scalar is a programmer error (asserts in developer mode).

### `blaze_vector2f_dot`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_vector2f_dot(BVector2f a, BVector2f b);
```

compute the scalar dot product of two BVector2f values.

### `blaze_vector2f_magnitude`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_vector2f_magnitude(BVector2f vector);
```

compute the Euclidean length of a BVector2f.

### `blaze_vector2f32_make`

```c
static NEXUS_MAYBE_UNUSED BVector2f32 blaze_vector2f32_make(real32 x_value, real32 y_value);
```

construct a BVector2f32 from its components.

### `blaze_vector2f32_add`

```c
static NEXUS_MAYBE_UNUSED BVector2f32 blaze_vector2f32_add(BVector2f32 a, BVector2f32 b);
```

add two vectors componentwise.

### `blaze_vector2f32_subtract`

```c
static NEXUS_MAYBE_UNUSED BVector2f32 blaze_vector2f32_subtract(BVector2f32 a, BVector2f32 b);
```

subtract two vectors componentwise.

### `blaze_vector2f32_multiply`

```c
static NEXUS_MAYBE_UNUSED BVector2f32 blaze_vector2f32_multiply(BVector2f32 a, BVector2f32 b);
```

multiply two vectors componentwise.

### `blaze_vector2f32_divide`

```c
static NEXUS_MAYBE_UNUSED BVector2f32 blaze_vector2f32_divide(BVector2f32 a, BVector2f32 b);
```

divide two vectors componentwise.

**Errors:** zero divisor components are programmer errors (asserts in developer mode).

### `blaze_vector2f32_add_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector2f32 blaze_vector2f32_add_scalar(BVector2f32 vector, real32 scalar);
```

add a scalar componentwise with a vector.

### `blaze_vector2f32_subtract_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector2f32 blaze_vector2f32_subtract_scalar(BVector2f32 vector, real32 scalar);
```

subtract a scalar from every vector component.

### `blaze_vector2f32_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector2f32 blaze_vector2f32_multiply_scalar(BVector2f32 vector, real32 scalar);
```

multiply a scalar componentwise with a vector.

### `blaze_vector2f32_divide_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector2f32 blaze_vector2f32_divide_scalar(BVector2f32 vector, real32 scalar);
```

divide every vector component by a scalar.

**Errors:** a zero scalar is a programmer error (asserts in developer mode).

### `blaze_vector2f32_dot`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_vector2f32_dot(BVector2f32 a, BVector2f32 b);
```

compute the scalar dot product of two BVector2f32 values.

### `blaze_vector2f32_magnitude`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_vector2f32_magnitude(BVector2f32 vector);
```

compute the Euclidean length of a BVector2f32.

### `blaze_vector2f64_make`

```c
static NEXUS_MAYBE_UNUSED BVector2f64 blaze_vector2f64_make(real64 x_value, real64 y_value);
```

construct a BVector2f64 from its components.

### `blaze_vector2f64_add`

```c
static NEXUS_MAYBE_UNUSED BVector2f64 blaze_vector2f64_add(BVector2f64 a, BVector2f64 b);
```

add two vectors componentwise.

### `blaze_vector2f64_subtract`

```c
static NEXUS_MAYBE_UNUSED BVector2f64 blaze_vector2f64_subtract(BVector2f64 a, BVector2f64 b);
```

subtract two vectors componentwise.

### `blaze_vector2f64_multiply`

```c
static NEXUS_MAYBE_UNUSED BVector2f64 blaze_vector2f64_multiply(BVector2f64 a, BVector2f64 b);
```

multiply two vectors componentwise.

### `blaze_vector2f64_divide`

```c
static NEXUS_MAYBE_UNUSED BVector2f64 blaze_vector2f64_divide(BVector2f64 a, BVector2f64 b);
```

divide two vectors componentwise.

**Errors:** zero divisor components are programmer errors (asserts in developer mode).

### `blaze_vector2f64_add_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector2f64 blaze_vector2f64_add_scalar(BVector2f64 vector, real64 scalar);
```

add a scalar componentwise with a vector.

### `blaze_vector2f64_subtract_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector2f64 blaze_vector2f64_subtract_scalar(BVector2f64 vector, real64 scalar);
```

subtract a scalar from every vector component.

### `blaze_vector2f64_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector2f64 blaze_vector2f64_multiply_scalar(BVector2f64 vector, real64 scalar);
```

multiply a scalar componentwise with a vector.

### `blaze_vector2f64_divide_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector2f64 blaze_vector2f64_divide_scalar(BVector2f64 vector, real64 scalar);
```

divide every vector component by a scalar.

**Errors:** a zero scalar is a programmer error (asserts in developer mode).

### `blaze_vector2f64_dot`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_vector2f64_dot(BVector2f64 a, BVector2f64 b);
```

compute the scalar dot product of two BVector2f64 values.

### `blaze_vector2f64_magnitude`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_vector2f64_magnitude(BVector2f64 vector);
```

compute the Euclidean length of a BVector2f64.

### `blaze_vector2i8_make`

```c
static NEXUS_MAYBE_UNUSED BVector2i8 blaze_vector2i8_make(int8 x_value, int8 y_value);
```

construct a BVector2i8 from its components.

### `blaze_vector2i8_add`

```c
static NEXUS_MAYBE_UNUSED BVector2i8 blaze_vector2i8_add(BVector2i8 a, BVector2i8 b);
```

add two vectors componentwise.

### `blaze_vector2i8_add_checked`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_vector2i8_add_checked(BVector2i8 a, BVector2i8 b, BVector2i8 *out_sum);
```

add two BVector2i8 values when every component's sum fits.

**Params:**

- `out_sum` out; written only on TRUE

**Returns:** FALSE when a component's sum does not fit.

**Errors:** a NULL out_sum is a programmer error (asserts).

### `blaze_vector2i8_subtract`

```c
static NEXUS_MAYBE_UNUSED BVector2i8 blaze_vector2i8_subtract(BVector2i8 a, BVector2i8 b);
```

subtract two vectors componentwise.

### `blaze_vector2i8_multiply`

```c
static NEXUS_MAYBE_UNUSED BVector2i8 blaze_vector2i8_multiply(BVector2i8 a, BVector2i8 b);
```

multiply two vectors componentwise.

### `blaze_vector2i8_divide`

```c
static NEXUS_MAYBE_UNUSED BVector2i8 blaze_vector2i8_divide(BVector2i8 a, BVector2i8 b);
```

divide two vectors componentwise.

**Errors:**

zero divisor components are programmer errors (asserts in developer mode).
A minimum signed component divided by -1 also asserts in developer mode.

### `blaze_vector2i8_add_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector2i8 blaze_vector2i8_add_scalar(BVector2i8 vector, int8 scalar);
```

add a scalar componentwise with a vector.

### `blaze_vector2i8_subtract_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector2i8 blaze_vector2i8_subtract_scalar(BVector2i8 vector, int8 scalar);
```

subtract a scalar from every vector component.

### `blaze_vector2i8_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector2i8 blaze_vector2i8_multiply_scalar(BVector2i8 vector, int8 scalar);
```

multiply a scalar componentwise with a vector.

### `blaze_vector2i8_divide_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector2i8 blaze_vector2i8_divide_scalar(BVector2i8 vector, int8 scalar);
```

divide every vector component by a scalar.

**Errors:**

a zero scalar is a programmer error (asserts in developer mode).
A minimum signed component divided by -1 also asserts in developer mode.

### `blaze_vector2i8_dot`

```c
static NEXUS_MAYBE_UNUSED int8 blaze_vector2i8_dot(BVector2i8 a, BVector2i8 b);
```

compute the scalar dot product of two BVector2i8 values.

### `blaze_vector2i8_magnitude`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_vector2i8_magnitude(BVector2i8 vector);
```

compute the Euclidean length of a BVector2i8.

### `blaze_vector2i16_make`

```c
static NEXUS_MAYBE_UNUSED BVector2i16 blaze_vector2i16_make(int16 x_value, int16 y_value);
```

construct a BVector2i16 from its components.

### `blaze_vector2i16_add`

```c
static NEXUS_MAYBE_UNUSED BVector2i16 blaze_vector2i16_add(BVector2i16 a, BVector2i16 b);
```

add two vectors componentwise.

### `blaze_vector2i16_add_checked`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_vector2i16_add_checked(BVector2i16 a, BVector2i16 b, BVector2i16 *out_sum);
```

add two BVector2i16 values when every component's sum fits.

**Params:**

- `out_sum` out; written only on TRUE

**Returns:** FALSE when a component's sum does not fit.

**Errors:** a NULL out_sum is a programmer error (asserts).

### `blaze_vector2i16_subtract`

```c
static NEXUS_MAYBE_UNUSED BVector2i16 blaze_vector2i16_subtract(BVector2i16 a, BVector2i16 b);
```

subtract two vectors componentwise.

### `blaze_vector2i16_multiply`

```c
static NEXUS_MAYBE_UNUSED BVector2i16 blaze_vector2i16_multiply(BVector2i16 a, BVector2i16 b);
```

multiply two vectors componentwise.

### `blaze_vector2i16_divide`

```c
static NEXUS_MAYBE_UNUSED BVector2i16 blaze_vector2i16_divide(BVector2i16 a, BVector2i16 b);
```

divide two vectors componentwise.

**Errors:**

zero divisor components are programmer errors (asserts in developer mode).
A minimum signed component divided by -1 also asserts in developer mode.

### `blaze_vector2i16_add_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector2i16 blaze_vector2i16_add_scalar(BVector2i16 vector, int16 scalar);
```

add a scalar componentwise with a vector.

### `blaze_vector2i16_subtract_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector2i16 blaze_vector2i16_subtract_scalar(BVector2i16 vector, int16 scalar);
```

subtract a scalar from every vector component.

### `blaze_vector2i16_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector2i16 blaze_vector2i16_multiply_scalar(BVector2i16 vector, int16 scalar);
```

multiply a scalar componentwise with a vector.

### `blaze_vector2i16_divide_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector2i16 blaze_vector2i16_divide_scalar(BVector2i16 vector, int16 scalar);
```

divide every vector component by a scalar.

**Errors:**

a zero scalar is a programmer error (asserts in developer mode).
A minimum signed component divided by -1 also asserts in developer mode.

### `blaze_vector2i16_dot`

```c
static NEXUS_MAYBE_UNUSED int16 blaze_vector2i16_dot(BVector2i16 a, BVector2i16 b);
```

compute the scalar dot product of two BVector2i16 values.

### `blaze_vector2i16_magnitude`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_vector2i16_magnitude(BVector2i16 vector);
```

compute the Euclidean length of a BVector2i16.

### `blaze_vector2i32_make`

```c
static NEXUS_MAYBE_UNUSED BVector2i32 blaze_vector2i32_make(int32 x_value, int32 y_value);
```

construct a BVector2i32 from its components.

### `blaze_vector2i32_add`

```c
static NEXUS_MAYBE_UNUSED BVector2i32 blaze_vector2i32_add(BVector2i32 a, BVector2i32 b);
```

add two vectors componentwise.

### `blaze_vector2i32_add_checked`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_vector2i32_add_checked(BVector2i32 a, BVector2i32 b, BVector2i32 *out_sum);
```

add two BVector2i32 values when every component's sum fits.

**Params:**

- `out_sum` out; written only on TRUE

**Returns:** FALSE when a component's sum does not fit.

**Errors:** a NULL out_sum is a programmer error (asserts).

### `blaze_vector2i32_subtract`

```c
static NEXUS_MAYBE_UNUSED BVector2i32 blaze_vector2i32_subtract(BVector2i32 a, BVector2i32 b);
```

subtract two vectors componentwise.

### `blaze_vector2i32_multiply`

```c
static NEXUS_MAYBE_UNUSED BVector2i32 blaze_vector2i32_multiply(BVector2i32 a, BVector2i32 b);
```

multiply two vectors componentwise.

### `blaze_vector2i32_divide`

```c
static NEXUS_MAYBE_UNUSED BVector2i32 blaze_vector2i32_divide(BVector2i32 a, BVector2i32 b);
```

divide two vectors componentwise.

**Errors:**

zero divisor components are programmer errors (asserts in developer mode).
A minimum signed component divided by -1 also asserts in developer mode.

### `blaze_vector2i32_add_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector2i32 blaze_vector2i32_add_scalar(BVector2i32 vector, int32 scalar);
```

add a scalar componentwise with a vector.

### `blaze_vector2i32_subtract_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector2i32 blaze_vector2i32_subtract_scalar(BVector2i32 vector, int32 scalar);
```

subtract a scalar from every vector component.

### `blaze_vector2i32_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector2i32 blaze_vector2i32_multiply_scalar(BVector2i32 vector, int32 scalar);
```

multiply a scalar componentwise with a vector.

### `blaze_vector2i32_divide_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector2i32 blaze_vector2i32_divide_scalar(BVector2i32 vector, int32 scalar);
```

divide every vector component by a scalar.

**Errors:**

a zero scalar is a programmer error (asserts in developer mode).
A minimum signed component divided by -1 also asserts in developer mode.

### `blaze_vector2i32_dot`

```c
static NEXUS_MAYBE_UNUSED int32 blaze_vector2i32_dot(BVector2i32 a, BVector2i32 b);
```

compute the scalar dot product of two BVector2i32 values.

### `blaze_vector2i32_magnitude`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_vector2i32_magnitude(BVector2i32 vector);
```

compute the Euclidean length of a BVector2i32.

### `blaze_vector2i64_make`

```c
static NEXUS_MAYBE_UNUSED BVector2i64 blaze_vector2i64_make(int64 x_value, int64 y_value);
```

construct a BVector2i64 from its components.

### `blaze_vector2i64_add`

```c
static NEXUS_MAYBE_UNUSED BVector2i64 blaze_vector2i64_add(BVector2i64 a, BVector2i64 b);
```

add two vectors componentwise.

### `blaze_vector2i64_add_checked`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_vector2i64_add_checked(BVector2i64 a, BVector2i64 b, BVector2i64 *out_sum);
```

add two BVector2i64 values when every component's sum fits.

**Params:**

- `out_sum` out; written only on TRUE

**Returns:** FALSE when a component's sum does not fit.

**Errors:** a NULL out_sum is a programmer error (asserts).

### `blaze_vector2i64_subtract`

```c
static NEXUS_MAYBE_UNUSED BVector2i64 blaze_vector2i64_subtract(BVector2i64 a, BVector2i64 b);
```

subtract two vectors componentwise.

### `blaze_vector2i64_multiply`

```c
static NEXUS_MAYBE_UNUSED BVector2i64 blaze_vector2i64_multiply(BVector2i64 a, BVector2i64 b);
```

multiply two vectors componentwise.

### `blaze_vector2i64_divide`

```c
static NEXUS_MAYBE_UNUSED BVector2i64 blaze_vector2i64_divide(BVector2i64 a, BVector2i64 b);
```

divide two vectors componentwise.

**Errors:**

zero divisor components are programmer errors (asserts in developer mode).
A minimum signed component divided by -1 also asserts in developer mode.

### `blaze_vector2i64_add_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector2i64 blaze_vector2i64_add_scalar(BVector2i64 vector, int64 scalar);
```

add a scalar componentwise with a vector.

### `blaze_vector2i64_subtract_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector2i64 blaze_vector2i64_subtract_scalar(BVector2i64 vector, int64 scalar);
```

subtract a scalar from every vector component.

### `blaze_vector2i64_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector2i64 blaze_vector2i64_multiply_scalar(BVector2i64 vector, int64 scalar);
```

multiply a scalar componentwise with a vector.

### `blaze_vector2i64_divide_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector2i64 blaze_vector2i64_divide_scalar(BVector2i64 vector, int64 scalar);
```

divide every vector component by a scalar.

**Errors:**

a zero scalar is a programmer error (asserts in developer mode).
A minimum signed component divided by -1 also asserts in developer mode.

### `blaze_vector2i64_dot`

```c
static NEXUS_MAYBE_UNUSED int64 blaze_vector2i64_dot(BVector2i64 a, BVector2i64 b);
```

compute the scalar dot product of two BVector2i64 values.

### `blaze_vector2i64_magnitude`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_vector2i64_magnitude(BVector2i64 vector);
```

compute the Euclidean length of a BVector2i64.

### `blaze_vector2u8_make`

```c
static NEXUS_MAYBE_UNUSED BVector2u8 blaze_vector2u8_make(uint8 x_value, uint8 y_value);
```

construct a BVector2u8 from its components.

### `blaze_vector2u8_add`

```c
static NEXUS_MAYBE_UNUSED BVector2u8 blaze_vector2u8_add(BVector2u8 a, BVector2u8 b);
```

add two vectors componentwise.

### `blaze_vector2u8_add_checked`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_vector2u8_add_checked(BVector2u8 a, BVector2u8 b, BVector2u8 *out_sum);
```

add two BVector2u8 values when every component's sum fits.

**Params:**

- `out_sum` out; written only on TRUE

**Returns:** FALSE when a component's sum does not fit.

**Errors:** a NULL out_sum is a programmer error (asserts).

### `blaze_vector2u8_add_signed_checked`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_vector2u8_add_signed_checked(BVector2u8 value, BVector2i8 offset, BVector2u8 *out_sum);
```

add a BVector2i8 offset to a BVector2u8 value when every component's result fits.

**Params:**

- `out_sum` out; written only on TRUE

**Returns:** FALSE when a component's result would be below 0 or above the largest uint8.

**Errors:** a NULL out_sum is a programmer error (asserts).

### `blaze_vector2u8_subtract`

```c
static NEXUS_MAYBE_UNUSED BVector2u8 blaze_vector2u8_subtract(BVector2u8 a, BVector2u8 b);
```

subtract two vectors componentwise.

### `blaze_vector2u8_multiply`

```c
static NEXUS_MAYBE_UNUSED BVector2u8 blaze_vector2u8_multiply(BVector2u8 a, BVector2u8 b);
```

multiply two vectors componentwise.

### `blaze_vector2u8_divide`

```c
static NEXUS_MAYBE_UNUSED BVector2u8 blaze_vector2u8_divide(BVector2u8 a, BVector2u8 b);
```

divide two vectors componentwise.

**Errors:** zero divisor components are programmer errors (asserts in developer mode).

### `blaze_vector2u8_add_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector2u8 blaze_vector2u8_add_scalar(BVector2u8 vector, uint8 scalar);
```

add a scalar componentwise with a vector.

### `blaze_vector2u8_subtract_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector2u8 blaze_vector2u8_subtract_scalar(BVector2u8 vector, uint8 scalar);
```

subtract a scalar from every vector component.

### `blaze_vector2u8_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector2u8 blaze_vector2u8_multiply_scalar(BVector2u8 vector, uint8 scalar);
```

multiply a scalar componentwise with a vector.

### `blaze_vector2u8_divide_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector2u8 blaze_vector2u8_divide_scalar(BVector2u8 vector, uint8 scalar);
```

divide every vector component by a scalar.

**Errors:** a zero scalar is a programmer error (asserts in developer mode).

### `blaze_vector2u8_dot`

```c
static NEXUS_MAYBE_UNUSED uint8 blaze_vector2u8_dot(BVector2u8 a, BVector2u8 b);
```

compute the scalar dot product of two BVector2u8 values.

### `blaze_vector2u8_magnitude`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_vector2u8_magnitude(BVector2u8 vector);
```

compute the Euclidean length of a BVector2u8.

### `blaze_vector2u16_make`

```c
static NEXUS_MAYBE_UNUSED BVector2u16 blaze_vector2u16_make(uint16 x_value, uint16 y_value);
```

construct a BVector2u16 from its components.

### `blaze_vector2u16_add`

```c
static NEXUS_MAYBE_UNUSED BVector2u16 blaze_vector2u16_add(BVector2u16 a, BVector2u16 b);
```

add two vectors componentwise.

### `blaze_vector2u16_add_checked`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_vector2u16_add_checked(BVector2u16 a, BVector2u16 b, BVector2u16 *out_sum);
```

add two BVector2u16 values when every component's sum fits.

**Params:**

- `out_sum` out; written only on TRUE

**Returns:** FALSE when a component's sum does not fit.

**Errors:** a NULL out_sum is a programmer error (asserts).

### `blaze_vector2u16_add_signed_checked`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_vector2u16_add_signed_checked(BVector2u16 value, BVector2i16 offset, BVector2u16 *out_sum);
```

add a BVector2i16 offset to a BVector2u16 value when every component's result fits.

**Params:**

- `out_sum` out; written only on TRUE

**Returns:** FALSE when a component's result would be below 0 or above the largest uint16.

**Errors:** a NULL out_sum is a programmer error (asserts).

### `blaze_vector2u16_subtract`

```c
static NEXUS_MAYBE_UNUSED BVector2u16 blaze_vector2u16_subtract(BVector2u16 a, BVector2u16 b);
```

subtract two vectors componentwise.

### `blaze_vector2u16_multiply`

```c
static NEXUS_MAYBE_UNUSED BVector2u16 blaze_vector2u16_multiply(BVector2u16 a, BVector2u16 b);
```

multiply two vectors componentwise.

### `blaze_vector2u16_divide`

```c
static NEXUS_MAYBE_UNUSED BVector2u16 blaze_vector2u16_divide(BVector2u16 a, BVector2u16 b);
```

divide two vectors componentwise.

**Errors:** zero divisor components are programmer errors (asserts in developer mode).

### `blaze_vector2u16_add_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector2u16 blaze_vector2u16_add_scalar(BVector2u16 vector, uint16 scalar);
```

add a scalar componentwise with a vector.

### `blaze_vector2u16_subtract_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector2u16 blaze_vector2u16_subtract_scalar(BVector2u16 vector, uint16 scalar);
```

subtract a scalar from every vector component.

### `blaze_vector2u16_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector2u16 blaze_vector2u16_multiply_scalar(BVector2u16 vector, uint16 scalar);
```

multiply a scalar componentwise with a vector.

### `blaze_vector2u16_divide_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector2u16 blaze_vector2u16_divide_scalar(BVector2u16 vector, uint16 scalar);
```

divide every vector component by a scalar.

**Errors:** a zero scalar is a programmer error (asserts in developer mode).

### `blaze_vector2u16_dot`

```c
static NEXUS_MAYBE_UNUSED uint16 blaze_vector2u16_dot(BVector2u16 a, BVector2u16 b);
```

compute the scalar dot product of two BVector2u16 values.

### `blaze_vector2u16_magnitude`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_vector2u16_magnitude(BVector2u16 vector);
```

compute the Euclidean length of a BVector2u16.

### `blaze_vector2u32_make`

```c
static NEXUS_MAYBE_UNUSED BVector2u32 blaze_vector2u32_make(uint32 x_value, uint32 y_value);
```

construct a BVector2u32 from its components.

### `blaze_vector2u32_add`

```c
static NEXUS_MAYBE_UNUSED BVector2u32 blaze_vector2u32_add(BVector2u32 a, BVector2u32 b);
```

add two vectors componentwise.

### `blaze_vector2u32_add_checked`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_vector2u32_add_checked(BVector2u32 a, BVector2u32 b, BVector2u32 *out_sum);
```

add two BVector2u32 values when every component's sum fits.

**Params:**

- `out_sum` out; written only on TRUE

**Returns:** FALSE when a component's sum does not fit.

**Errors:** a NULL out_sum is a programmer error (asserts).

### `blaze_vector2u32_add_signed_checked`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_vector2u32_add_signed_checked(BVector2u32 value, BVector2i32 offset, BVector2u32 *out_sum);
```

add a BVector2i32 offset to a BVector2u32 value when every component's result fits.

**Params:**

- `out_sum` out; written only on TRUE

**Returns:** FALSE when a component's result would be below 0 or above the largest uint32.

**Errors:** a NULL out_sum is a programmer error (asserts).

### `blaze_vector2u32_subtract`

```c
static NEXUS_MAYBE_UNUSED BVector2u32 blaze_vector2u32_subtract(BVector2u32 a, BVector2u32 b);
```

subtract two vectors componentwise.

### `blaze_vector2u32_multiply`

```c
static NEXUS_MAYBE_UNUSED BVector2u32 blaze_vector2u32_multiply(BVector2u32 a, BVector2u32 b);
```

multiply two vectors componentwise.

### `blaze_vector2u32_divide`

```c
static NEXUS_MAYBE_UNUSED BVector2u32 blaze_vector2u32_divide(BVector2u32 a, BVector2u32 b);
```

divide two vectors componentwise.

**Errors:** zero divisor components are programmer errors (asserts in developer mode).

### `blaze_vector2u32_add_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector2u32 blaze_vector2u32_add_scalar(BVector2u32 vector, uint32 scalar);
```

add a scalar componentwise with a vector.

### `blaze_vector2u32_subtract_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector2u32 blaze_vector2u32_subtract_scalar(BVector2u32 vector, uint32 scalar);
```

subtract a scalar from every vector component.

### `blaze_vector2u32_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector2u32 blaze_vector2u32_multiply_scalar(BVector2u32 vector, uint32 scalar);
```

multiply a scalar componentwise with a vector.

### `blaze_vector2u32_divide_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector2u32 blaze_vector2u32_divide_scalar(BVector2u32 vector, uint32 scalar);
```

divide every vector component by a scalar.

**Errors:** a zero scalar is a programmer error (asserts in developer mode).

### `blaze_vector2u32_dot`

```c
static NEXUS_MAYBE_UNUSED uint32 blaze_vector2u32_dot(BVector2u32 a, BVector2u32 b);
```

compute the scalar dot product of two BVector2u32 values.

### `blaze_vector2u32_magnitude`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_vector2u32_magnitude(BVector2u32 vector);
```

compute the Euclidean length of a BVector2u32.

### `blaze_vector2u64_make`

```c
static NEXUS_MAYBE_UNUSED BVector2u64 blaze_vector2u64_make(uint64 x_value, uint64 y_value);
```

construct a BVector2u64 from its components.

### `blaze_vector2u64_add`

```c
static NEXUS_MAYBE_UNUSED BVector2u64 blaze_vector2u64_add(BVector2u64 a, BVector2u64 b);
```

add two vectors componentwise.

### `blaze_vector2u64_add_checked`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_vector2u64_add_checked(BVector2u64 a, BVector2u64 b, BVector2u64 *out_sum);
```

add two BVector2u64 values when every component's sum fits.

**Params:**

- `out_sum` out; written only on TRUE

**Returns:** FALSE when a component's sum does not fit.

**Errors:** a NULL out_sum is a programmer error (asserts).

### `blaze_vector2u64_add_signed_checked`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_vector2u64_add_signed_checked(BVector2u64 value, BVector2i64 offset, BVector2u64 *out_sum);
```

add a BVector2i64 offset to a BVector2u64 value when every component's result fits.

**Params:**

- `out_sum` out; written only on TRUE

**Returns:** FALSE when a component's result would be below 0 or above the largest uint64.

**Errors:** a NULL out_sum is a programmer error (asserts).

### `blaze_vector2u64_subtract`

```c
static NEXUS_MAYBE_UNUSED BVector2u64 blaze_vector2u64_subtract(BVector2u64 a, BVector2u64 b);
```

subtract two vectors componentwise.

### `blaze_vector2u64_multiply`

```c
static NEXUS_MAYBE_UNUSED BVector2u64 blaze_vector2u64_multiply(BVector2u64 a, BVector2u64 b);
```

multiply two vectors componentwise.

### `blaze_vector2u64_divide`

```c
static NEXUS_MAYBE_UNUSED BVector2u64 blaze_vector2u64_divide(BVector2u64 a, BVector2u64 b);
```

divide two vectors componentwise.

**Errors:** zero divisor components are programmer errors (asserts in developer mode).

### `blaze_vector2u64_add_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector2u64 blaze_vector2u64_add_scalar(BVector2u64 vector, uint64 scalar);
```

add a scalar componentwise with a vector.

### `blaze_vector2u64_subtract_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector2u64 blaze_vector2u64_subtract_scalar(BVector2u64 vector, uint64 scalar);
```

subtract a scalar from every vector component.

### `blaze_vector2u64_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector2u64 blaze_vector2u64_multiply_scalar(BVector2u64 vector, uint64 scalar);
```

multiply a scalar componentwise with a vector.

### `blaze_vector2u64_divide_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector2u64 blaze_vector2u64_divide_scalar(BVector2u64 vector, uint64 scalar);
```

divide every vector component by a scalar.

**Errors:** a zero scalar is a programmer error (asserts in developer mode).

### `blaze_vector2u64_dot`

```c
static NEXUS_MAYBE_UNUSED uint64 blaze_vector2u64_dot(BVector2u64 a, BVector2u64 b);
```

compute the scalar dot product of two BVector2u64 values.

### `blaze_vector2u64_magnitude`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_vector2u64_magnitude(BVector2u64 vector);
```

compute the Euclidean length of a BVector2u64.

### `B_VECTOR3`

```c
#define B_VECTOR3(component_type, label) ...
```

a 3D vector with the selected component type.

### `blaze_vector3f_make`

```c
static NEXUS_MAYBE_UNUSED BVector3f blaze_vector3f_make(f_real x_value, f_real y_value, f_real z_value);
```

construct a BVector3f from its components.

### `blaze_vector3f_add`

```c
static NEXUS_MAYBE_UNUSED BVector3f blaze_vector3f_add(BVector3f a, BVector3f b);
```

add two vectors componentwise.

### `blaze_vector3f_subtract`

```c
static NEXUS_MAYBE_UNUSED BVector3f blaze_vector3f_subtract(BVector3f a, BVector3f b);
```

subtract two vectors componentwise.

### `blaze_vector3f_multiply`

```c
static NEXUS_MAYBE_UNUSED BVector3f blaze_vector3f_multiply(BVector3f a, BVector3f b);
```

multiply two vectors componentwise.

### `blaze_vector3f_divide`

```c
static NEXUS_MAYBE_UNUSED BVector3f blaze_vector3f_divide(BVector3f a, BVector3f b);
```

divide two vectors componentwise.

**Errors:** zero divisor components are programmer errors (asserts in developer mode).

### `blaze_vector3f_add_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector3f blaze_vector3f_add_scalar(BVector3f vector, f_real scalar);
```

add a scalar componentwise with a vector.

### `blaze_vector3f_subtract_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector3f blaze_vector3f_subtract_scalar(BVector3f vector, f_real scalar);
```

subtract a scalar from every vector component.

### `blaze_vector3f_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector3f blaze_vector3f_multiply_scalar(BVector3f vector, f_real scalar);
```

multiply a scalar componentwise with a vector.

### `blaze_vector3f_divide_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector3f blaze_vector3f_divide_scalar(BVector3f vector, f_real scalar);
```

divide every vector component by a scalar.

**Errors:** a zero scalar is a programmer error (asserts in developer mode).

### `blaze_vector3f_dot`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_vector3f_dot(BVector3f a, BVector3f b);
```

compute the scalar dot product of two BVector3f values.

### `blaze_vector3f_magnitude`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_vector3f_magnitude(BVector3f vector);
```

compute the Euclidean length of a BVector3f.

### `blaze_vector3f32_make`

```c
static NEXUS_MAYBE_UNUSED BVector3f32 blaze_vector3f32_make(real32 x_value, real32 y_value, real32 z_value);
```

construct a BVector3f32 from its components.

### `blaze_vector3f32_add`

```c
static NEXUS_MAYBE_UNUSED BVector3f32 blaze_vector3f32_add(BVector3f32 a, BVector3f32 b);
```

add two vectors componentwise.

### `blaze_vector3f32_subtract`

```c
static NEXUS_MAYBE_UNUSED BVector3f32 blaze_vector3f32_subtract(BVector3f32 a, BVector3f32 b);
```

subtract two vectors componentwise.

### `blaze_vector3f32_multiply`

```c
static NEXUS_MAYBE_UNUSED BVector3f32 blaze_vector3f32_multiply(BVector3f32 a, BVector3f32 b);
```

multiply two vectors componentwise.

### `blaze_vector3f32_divide`

```c
static NEXUS_MAYBE_UNUSED BVector3f32 blaze_vector3f32_divide(BVector3f32 a, BVector3f32 b);
```

divide two vectors componentwise.

**Errors:** zero divisor components are programmer errors (asserts in developer mode).

### `blaze_vector3f32_add_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector3f32 blaze_vector3f32_add_scalar(BVector3f32 vector, real32 scalar);
```

add a scalar componentwise with a vector.

### `blaze_vector3f32_subtract_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector3f32 blaze_vector3f32_subtract_scalar(BVector3f32 vector, real32 scalar);
```

subtract a scalar from every vector component.

### `blaze_vector3f32_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector3f32 blaze_vector3f32_multiply_scalar(BVector3f32 vector, real32 scalar);
```

multiply a scalar componentwise with a vector.

### `blaze_vector3f32_divide_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector3f32 blaze_vector3f32_divide_scalar(BVector3f32 vector, real32 scalar);
```

divide every vector component by a scalar.

**Errors:** a zero scalar is a programmer error (asserts in developer mode).

### `blaze_vector3f32_dot`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_vector3f32_dot(BVector3f32 a, BVector3f32 b);
```

compute the scalar dot product of two BVector3f32 values.

### `blaze_vector3f32_magnitude`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_vector3f32_magnitude(BVector3f32 vector);
```

compute the Euclidean length of a BVector3f32.

### `blaze_vector3f64_make`

```c
static NEXUS_MAYBE_UNUSED BVector3f64 blaze_vector3f64_make(real64 x_value, real64 y_value, real64 z_value);
```

construct a BVector3f64 from its components.

### `blaze_vector3f64_add`

```c
static NEXUS_MAYBE_UNUSED BVector3f64 blaze_vector3f64_add(BVector3f64 a, BVector3f64 b);
```

add two vectors componentwise.

### `blaze_vector3f64_subtract`

```c
static NEXUS_MAYBE_UNUSED BVector3f64 blaze_vector3f64_subtract(BVector3f64 a, BVector3f64 b);
```

subtract two vectors componentwise.

### `blaze_vector3f64_multiply`

```c
static NEXUS_MAYBE_UNUSED BVector3f64 blaze_vector3f64_multiply(BVector3f64 a, BVector3f64 b);
```

multiply two vectors componentwise.

### `blaze_vector3f64_divide`

```c
static NEXUS_MAYBE_UNUSED BVector3f64 blaze_vector3f64_divide(BVector3f64 a, BVector3f64 b);
```

divide two vectors componentwise.

**Errors:** zero divisor components are programmer errors (asserts in developer mode).

### `blaze_vector3f64_add_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector3f64 blaze_vector3f64_add_scalar(BVector3f64 vector, real64 scalar);
```

add a scalar componentwise with a vector.

### `blaze_vector3f64_subtract_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector3f64 blaze_vector3f64_subtract_scalar(BVector3f64 vector, real64 scalar);
```

subtract a scalar from every vector component.

### `blaze_vector3f64_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector3f64 blaze_vector3f64_multiply_scalar(BVector3f64 vector, real64 scalar);
```

multiply a scalar componentwise with a vector.

### `blaze_vector3f64_divide_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector3f64 blaze_vector3f64_divide_scalar(BVector3f64 vector, real64 scalar);
```

divide every vector component by a scalar.

**Errors:** a zero scalar is a programmer error (asserts in developer mode).

### `blaze_vector3f64_dot`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_vector3f64_dot(BVector3f64 a, BVector3f64 b);
```

compute the scalar dot product of two BVector3f64 values.

### `blaze_vector3f64_magnitude`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_vector3f64_magnitude(BVector3f64 vector);
```

compute the Euclidean length of a BVector3f64.

### `blaze_vector3i8_make`

```c
static NEXUS_MAYBE_UNUSED BVector3i8 blaze_vector3i8_make(int8 x_value, int8 y_value, int8 z_value);
```

construct a BVector3i8 from its components.

### `blaze_vector3i8_add`

```c
static NEXUS_MAYBE_UNUSED BVector3i8 blaze_vector3i8_add(BVector3i8 a, BVector3i8 b);
```

add two vectors componentwise.

### `blaze_vector3i8_add_checked`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_vector3i8_add_checked(BVector3i8 a, BVector3i8 b, BVector3i8 *out_sum);
```

add two BVector3i8 values when every component's sum fits.

**Params:**

- `out_sum` out; written only on TRUE

**Returns:** FALSE when a component's sum does not fit.

**Errors:** a NULL out_sum is a programmer error (asserts).

### `blaze_vector3i8_subtract`

```c
static NEXUS_MAYBE_UNUSED BVector3i8 blaze_vector3i8_subtract(BVector3i8 a, BVector3i8 b);
```

subtract two vectors componentwise.

### `blaze_vector3i8_multiply`

```c
static NEXUS_MAYBE_UNUSED BVector3i8 blaze_vector3i8_multiply(BVector3i8 a, BVector3i8 b);
```

multiply two vectors componentwise.

### `blaze_vector3i8_divide`

```c
static NEXUS_MAYBE_UNUSED BVector3i8 blaze_vector3i8_divide(BVector3i8 a, BVector3i8 b);
```

divide two vectors componentwise.

**Errors:**

zero divisor components are programmer errors (asserts in developer mode).
A minimum signed component divided by -1 also asserts in developer mode.

### `blaze_vector3i8_add_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector3i8 blaze_vector3i8_add_scalar(BVector3i8 vector, int8 scalar);
```

add a scalar componentwise with a vector.

### `blaze_vector3i8_subtract_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector3i8 blaze_vector3i8_subtract_scalar(BVector3i8 vector, int8 scalar);
```

subtract a scalar from every vector component.

### `blaze_vector3i8_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector3i8 blaze_vector3i8_multiply_scalar(BVector3i8 vector, int8 scalar);
```

multiply a scalar componentwise with a vector.

### `blaze_vector3i8_divide_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector3i8 blaze_vector3i8_divide_scalar(BVector3i8 vector, int8 scalar);
```

divide every vector component by a scalar.

**Errors:**

a zero scalar is a programmer error (asserts in developer mode).
A minimum signed component divided by -1 also asserts in developer mode.

### `blaze_vector3i8_dot`

```c
static NEXUS_MAYBE_UNUSED int8 blaze_vector3i8_dot(BVector3i8 a, BVector3i8 b);
```

compute the scalar dot product of two BVector3i8 values.

### `blaze_vector3i8_magnitude`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_vector3i8_magnitude(BVector3i8 vector);
```

compute the Euclidean length of a BVector3i8.

### `blaze_vector3i16_make`

```c
static NEXUS_MAYBE_UNUSED BVector3i16 blaze_vector3i16_make(int16 x_value, int16 y_value, int16 z_value);
```

construct a BVector3i16 from its components.

### `blaze_vector3i16_add`

```c
static NEXUS_MAYBE_UNUSED BVector3i16 blaze_vector3i16_add(BVector3i16 a, BVector3i16 b);
```

add two vectors componentwise.

### `blaze_vector3i16_add_checked`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_vector3i16_add_checked(BVector3i16 a, BVector3i16 b, BVector3i16 *out_sum);
```

add two BVector3i16 values when every component's sum fits.

**Params:**

- `out_sum` out; written only on TRUE

**Returns:** FALSE when a component's sum does not fit.

**Errors:** a NULL out_sum is a programmer error (asserts).

### `blaze_vector3i16_subtract`

```c
static NEXUS_MAYBE_UNUSED BVector3i16 blaze_vector3i16_subtract(BVector3i16 a, BVector3i16 b);
```

subtract two vectors componentwise.

### `blaze_vector3i16_multiply`

```c
static NEXUS_MAYBE_UNUSED BVector3i16 blaze_vector3i16_multiply(BVector3i16 a, BVector3i16 b);
```

multiply two vectors componentwise.

### `blaze_vector3i16_divide`

```c
static NEXUS_MAYBE_UNUSED BVector3i16 blaze_vector3i16_divide(BVector3i16 a, BVector3i16 b);
```

divide two vectors componentwise.

**Errors:**

zero divisor components are programmer errors (asserts in developer mode).
A minimum signed component divided by -1 also asserts in developer mode.

### `blaze_vector3i16_add_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector3i16 blaze_vector3i16_add_scalar(BVector3i16 vector, int16 scalar);
```

add a scalar componentwise with a vector.

### `blaze_vector3i16_subtract_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector3i16 blaze_vector3i16_subtract_scalar(BVector3i16 vector, int16 scalar);
```

subtract a scalar from every vector component.

### `blaze_vector3i16_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector3i16 blaze_vector3i16_multiply_scalar(BVector3i16 vector, int16 scalar);
```

multiply a scalar componentwise with a vector.

### `blaze_vector3i16_divide_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector3i16 blaze_vector3i16_divide_scalar(BVector3i16 vector, int16 scalar);
```

divide every vector component by a scalar.

**Errors:**

a zero scalar is a programmer error (asserts in developer mode).
A minimum signed component divided by -1 also asserts in developer mode.

### `blaze_vector3i16_dot`

```c
static NEXUS_MAYBE_UNUSED int16 blaze_vector3i16_dot(BVector3i16 a, BVector3i16 b);
```

compute the scalar dot product of two BVector3i16 values.

### `blaze_vector3i16_magnitude`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_vector3i16_magnitude(BVector3i16 vector);
```

compute the Euclidean length of a BVector3i16.

### `blaze_vector3i32_make`

```c
static NEXUS_MAYBE_UNUSED BVector3i32 blaze_vector3i32_make(int32 x_value, int32 y_value, int32 z_value);
```

construct a BVector3i32 from its components.

### `blaze_vector3i32_add`

```c
static NEXUS_MAYBE_UNUSED BVector3i32 blaze_vector3i32_add(BVector3i32 a, BVector3i32 b);
```

add two vectors componentwise.

### `blaze_vector3i32_add_checked`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_vector3i32_add_checked(BVector3i32 a, BVector3i32 b, BVector3i32 *out_sum);
```

add two BVector3i32 values when every component's sum fits.

**Params:**

- `out_sum` out; written only on TRUE

**Returns:** FALSE when a component's sum does not fit.

**Errors:** a NULL out_sum is a programmer error (asserts).

### `blaze_vector3i32_subtract`

```c
static NEXUS_MAYBE_UNUSED BVector3i32 blaze_vector3i32_subtract(BVector3i32 a, BVector3i32 b);
```

subtract two vectors componentwise.

### `blaze_vector3i32_multiply`

```c
static NEXUS_MAYBE_UNUSED BVector3i32 blaze_vector3i32_multiply(BVector3i32 a, BVector3i32 b);
```

multiply two vectors componentwise.

### `blaze_vector3i32_divide`

```c
static NEXUS_MAYBE_UNUSED BVector3i32 blaze_vector3i32_divide(BVector3i32 a, BVector3i32 b);
```

divide two vectors componentwise.

**Errors:**

zero divisor components are programmer errors (asserts in developer mode).
A minimum signed component divided by -1 also asserts in developer mode.

### `blaze_vector3i32_add_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector3i32 blaze_vector3i32_add_scalar(BVector3i32 vector, int32 scalar);
```

add a scalar componentwise with a vector.

### `blaze_vector3i32_subtract_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector3i32 blaze_vector3i32_subtract_scalar(BVector3i32 vector, int32 scalar);
```

subtract a scalar from every vector component.

### `blaze_vector3i32_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector3i32 blaze_vector3i32_multiply_scalar(BVector3i32 vector, int32 scalar);
```

multiply a scalar componentwise with a vector.

### `blaze_vector3i32_divide_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector3i32 blaze_vector3i32_divide_scalar(BVector3i32 vector, int32 scalar);
```

divide every vector component by a scalar.

**Errors:**

a zero scalar is a programmer error (asserts in developer mode).
A minimum signed component divided by -1 also asserts in developer mode.

### `blaze_vector3i32_dot`

```c
static NEXUS_MAYBE_UNUSED int32 blaze_vector3i32_dot(BVector3i32 a, BVector3i32 b);
```

compute the scalar dot product of two BVector3i32 values.

### `blaze_vector3i32_magnitude`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_vector3i32_magnitude(BVector3i32 vector);
```

compute the Euclidean length of a BVector3i32.

### `blaze_vector3i64_make`

```c
static NEXUS_MAYBE_UNUSED BVector3i64 blaze_vector3i64_make(int64 x_value, int64 y_value, int64 z_value);
```

construct a BVector3i64 from its components.

### `blaze_vector3i64_add`

```c
static NEXUS_MAYBE_UNUSED BVector3i64 blaze_vector3i64_add(BVector3i64 a, BVector3i64 b);
```

add two vectors componentwise.

### `blaze_vector3i64_add_checked`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_vector3i64_add_checked(BVector3i64 a, BVector3i64 b, BVector3i64 *out_sum);
```

add two BVector3i64 values when every component's sum fits.

**Params:**

- `out_sum` out; written only on TRUE

**Returns:** FALSE when a component's sum does not fit.

**Errors:** a NULL out_sum is a programmer error (asserts).

### `blaze_vector3i64_subtract`

```c
static NEXUS_MAYBE_UNUSED BVector3i64 blaze_vector3i64_subtract(BVector3i64 a, BVector3i64 b);
```

subtract two vectors componentwise.

### `blaze_vector3i64_multiply`

```c
static NEXUS_MAYBE_UNUSED BVector3i64 blaze_vector3i64_multiply(BVector3i64 a, BVector3i64 b);
```

multiply two vectors componentwise.

### `blaze_vector3i64_divide`

```c
static NEXUS_MAYBE_UNUSED BVector3i64 blaze_vector3i64_divide(BVector3i64 a, BVector3i64 b);
```

divide two vectors componentwise.

**Errors:**

zero divisor components are programmer errors (asserts in developer mode).
A minimum signed component divided by -1 also asserts in developer mode.

### `blaze_vector3i64_add_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector3i64 blaze_vector3i64_add_scalar(BVector3i64 vector, int64 scalar);
```

add a scalar componentwise with a vector.

### `blaze_vector3i64_subtract_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector3i64 blaze_vector3i64_subtract_scalar(BVector3i64 vector, int64 scalar);
```

subtract a scalar from every vector component.

### `blaze_vector3i64_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector3i64 blaze_vector3i64_multiply_scalar(BVector3i64 vector, int64 scalar);
```

multiply a scalar componentwise with a vector.

### `blaze_vector3i64_divide_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector3i64 blaze_vector3i64_divide_scalar(BVector3i64 vector, int64 scalar);
```

divide every vector component by a scalar.

**Errors:**

a zero scalar is a programmer error (asserts in developer mode).
A minimum signed component divided by -1 also asserts in developer mode.

### `blaze_vector3i64_dot`

```c
static NEXUS_MAYBE_UNUSED int64 blaze_vector3i64_dot(BVector3i64 a, BVector3i64 b);
```

compute the scalar dot product of two BVector3i64 values.

### `blaze_vector3i64_magnitude`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_vector3i64_magnitude(BVector3i64 vector);
```

compute the Euclidean length of a BVector3i64.

### `blaze_vector3u8_make`

```c
static NEXUS_MAYBE_UNUSED BVector3u8 blaze_vector3u8_make(uint8 x_value, uint8 y_value, uint8 z_value);
```

construct a BVector3u8 from its components.

### `blaze_vector3u8_add`

```c
static NEXUS_MAYBE_UNUSED BVector3u8 blaze_vector3u8_add(BVector3u8 a, BVector3u8 b);
```

add two vectors componentwise.

### `blaze_vector3u8_add_checked`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_vector3u8_add_checked(BVector3u8 a, BVector3u8 b, BVector3u8 *out_sum);
```

add two BVector3u8 values when every component's sum fits.

**Params:**

- `out_sum` out; written only on TRUE

**Returns:** FALSE when a component's sum does not fit.

**Errors:** a NULL out_sum is a programmer error (asserts).

### `blaze_vector3u8_add_signed_checked`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_vector3u8_add_signed_checked(BVector3u8 value, BVector3i8 offset, BVector3u8 *out_sum);
```

add a BVector3i8 offset to a BVector3u8 value when every component's result fits.

**Params:**

- `out_sum` out; written only on TRUE

**Returns:** FALSE when a component's result would be below 0 or above the largest uint8.

**Errors:** a NULL out_sum is a programmer error (asserts).

### `blaze_vector3u8_subtract`

```c
static NEXUS_MAYBE_UNUSED BVector3u8 blaze_vector3u8_subtract(BVector3u8 a, BVector3u8 b);
```

subtract two vectors componentwise.

### `blaze_vector3u8_multiply`

```c
static NEXUS_MAYBE_UNUSED BVector3u8 blaze_vector3u8_multiply(BVector3u8 a, BVector3u8 b);
```

multiply two vectors componentwise.

### `blaze_vector3u8_divide`

```c
static NEXUS_MAYBE_UNUSED BVector3u8 blaze_vector3u8_divide(BVector3u8 a, BVector3u8 b);
```

divide two vectors componentwise.

**Errors:** zero divisor components are programmer errors (asserts in developer mode).

### `blaze_vector3u8_add_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector3u8 blaze_vector3u8_add_scalar(BVector3u8 vector, uint8 scalar);
```

add a scalar componentwise with a vector.

### `blaze_vector3u8_subtract_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector3u8 blaze_vector3u8_subtract_scalar(BVector3u8 vector, uint8 scalar);
```

subtract a scalar from every vector component.

### `blaze_vector3u8_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector3u8 blaze_vector3u8_multiply_scalar(BVector3u8 vector, uint8 scalar);
```

multiply a scalar componentwise with a vector.

### `blaze_vector3u8_divide_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector3u8 blaze_vector3u8_divide_scalar(BVector3u8 vector, uint8 scalar);
```

divide every vector component by a scalar.

**Errors:** a zero scalar is a programmer error (asserts in developer mode).

### `blaze_vector3u8_dot`

```c
static NEXUS_MAYBE_UNUSED uint8 blaze_vector3u8_dot(BVector3u8 a, BVector3u8 b);
```

compute the scalar dot product of two BVector3u8 values.

### `blaze_vector3u8_magnitude`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_vector3u8_magnitude(BVector3u8 vector);
```

compute the Euclidean length of a BVector3u8.

### `blaze_vector3u16_make`

```c
static NEXUS_MAYBE_UNUSED BVector3u16 blaze_vector3u16_make(uint16 x_value, uint16 y_value, uint16 z_value);
```

construct a BVector3u16 from its components.

### `blaze_vector3u16_add`

```c
static NEXUS_MAYBE_UNUSED BVector3u16 blaze_vector3u16_add(BVector3u16 a, BVector3u16 b);
```

add two vectors componentwise.

### `blaze_vector3u16_add_checked`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_vector3u16_add_checked(BVector3u16 a, BVector3u16 b, BVector3u16 *out_sum);
```

add two BVector3u16 values when every component's sum fits.

**Params:**

- `out_sum` out; written only on TRUE

**Returns:** FALSE when a component's sum does not fit.

**Errors:** a NULL out_sum is a programmer error (asserts).

### `blaze_vector3u16_add_signed_checked`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_vector3u16_add_signed_checked(BVector3u16 value, BVector3i16 offset, BVector3u16 *out_sum);
```

add a BVector3i16 offset to a BVector3u16 value when every component's result fits.

**Params:**

- `out_sum` out; written only on TRUE

**Returns:** FALSE when a component's result would be below 0 or above the largest uint16.

**Errors:** a NULL out_sum is a programmer error (asserts).

### `blaze_vector3u16_subtract`

```c
static NEXUS_MAYBE_UNUSED BVector3u16 blaze_vector3u16_subtract(BVector3u16 a, BVector3u16 b);
```

subtract two vectors componentwise.

### `blaze_vector3u16_multiply`

```c
static NEXUS_MAYBE_UNUSED BVector3u16 blaze_vector3u16_multiply(BVector3u16 a, BVector3u16 b);
```

multiply two vectors componentwise.

### `blaze_vector3u16_divide`

```c
static NEXUS_MAYBE_UNUSED BVector3u16 blaze_vector3u16_divide(BVector3u16 a, BVector3u16 b);
```

divide two vectors componentwise.

**Errors:** zero divisor components are programmer errors (asserts in developer mode).

### `blaze_vector3u16_add_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector3u16 blaze_vector3u16_add_scalar(BVector3u16 vector, uint16 scalar);
```

add a scalar componentwise with a vector.

### `blaze_vector3u16_subtract_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector3u16 blaze_vector3u16_subtract_scalar(BVector3u16 vector, uint16 scalar);
```

subtract a scalar from every vector component.

### `blaze_vector3u16_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector3u16 blaze_vector3u16_multiply_scalar(BVector3u16 vector, uint16 scalar);
```

multiply a scalar componentwise with a vector.

### `blaze_vector3u16_divide_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector3u16 blaze_vector3u16_divide_scalar(BVector3u16 vector, uint16 scalar);
```

divide every vector component by a scalar.

**Errors:** a zero scalar is a programmer error (asserts in developer mode).

### `blaze_vector3u16_dot`

```c
static NEXUS_MAYBE_UNUSED uint16 blaze_vector3u16_dot(BVector3u16 a, BVector3u16 b);
```

compute the scalar dot product of two BVector3u16 values.

### `blaze_vector3u16_magnitude`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_vector3u16_magnitude(BVector3u16 vector);
```

compute the Euclidean length of a BVector3u16.

### `blaze_vector3u32_make`

```c
static NEXUS_MAYBE_UNUSED BVector3u32 blaze_vector3u32_make(uint32 x_value, uint32 y_value, uint32 z_value);
```

construct a BVector3u32 from its components.

### `blaze_vector3u32_add`

```c
static NEXUS_MAYBE_UNUSED BVector3u32 blaze_vector3u32_add(BVector3u32 a, BVector3u32 b);
```

add two vectors componentwise.

### `blaze_vector3u32_add_checked`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_vector3u32_add_checked(BVector3u32 a, BVector3u32 b, BVector3u32 *out_sum);
```

add two BVector3u32 values when every component's sum fits.

**Params:**

- `out_sum` out; written only on TRUE

**Returns:** FALSE when a component's sum does not fit.

**Errors:** a NULL out_sum is a programmer error (asserts).

### `blaze_vector3u32_add_signed_checked`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_vector3u32_add_signed_checked(BVector3u32 value, BVector3i32 offset, BVector3u32 *out_sum);
```

add a BVector3i32 offset to a BVector3u32 value when every component's result fits.

**Params:**

- `out_sum` out; written only on TRUE

**Returns:** FALSE when a component's result would be below 0 or above the largest uint32.

**Errors:** a NULL out_sum is a programmer error (asserts).

### `blaze_vector3u32_subtract`

```c
static NEXUS_MAYBE_UNUSED BVector3u32 blaze_vector3u32_subtract(BVector3u32 a, BVector3u32 b);
```

subtract two vectors componentwise.

### `blaze_vector3u32_multiply`

```c
static NEXUS_MAYBE_UNUSED BVector3u32 blaze_vector3u32_multiply(BVector3u32 a, BVector3u32 b);
```

multiply two vectors componentwise.

### `blaze_vector3u32_divide`

```c
static NEXUS_MAYBE_UNUSED BVector3u32 blaze_vector3u32_divide(BVector3u32 a, BVector3u32 b);
```

divide two vectors componentwise.

**Errors:** zero divisor components are programmer errors (asserts in developer mode).

### `blaze_vector3u32_add_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector3u32 blaze_vector3u32_add_scalar(BVector3u32 vector, uint32 scalar);
```

add a scalar componentwise with a vector.

### `blaze_vector3u32_subtract_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector3u32 blaze_vector3u32_subtract_scalar(BVector3u32 vector, uint32 scalar);
```

subtract a scalar from every vector component.

### `blaze_vector3u32_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector3u32 blaze_vector3u32_multiply_scalar(BVector3u32 vector, uint32 scalar);
```

multiply a scalar componentwise with a vector.

### `blaze_vector3u32_divide_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector3u32 blaze_vector3u32_divide_scalar(BVector3u32 vector, uint32 scalar);
```

divide every vector component by a scalar.

**Errors:** a zero scalar is a programmer error (asserts in developer mode).

### `blaze_vector3u32_dot`

```c
static NEXUS_MAYBE_UNUSED uint32 blaze_vector3u32_dot(BVector3u32 a, BVector3u32 b);
```

compute the scalar dot product of two BVector3u32 values.

### `blaze_vector3u32_magnitude`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_vector3u32_magnitude(BVector3u32 vector);
```

compute the Euclidean length of a BVector3u32.

### `blaze_vector3u64_make`

```c
static NEXUS_MAYBE_UNUSED BVector3u64 blaze_vector3u64_make(uint64 x_value, uint64 y_value, uint64 z_value);
```

construct a BVector3u64 from its components.

### `blaze_vector3u64_add`

```c
static NEXUS_MAYBE_UNUSED BVector3u64 blaze_vector3u64_add(BVector3u64 a, BVector3u64 b);
```

add two vectors componentwise.

### `blaze_vector3u64_add_checked`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_vector3u64_add_checked(BVector3u64 a, BVector3u64 b, BVector3u64 *out_sum);
```

add two BVector3u64 values when every component's sum fits.

**Params:**

- `out_sum` out; written only on TRUE

**Returns:** FALSE when a component's sum does not fit.

**Errors:** a NULL out_sum is a programmer error (asserts).

### `blaze_vector3u64_add_signed_checked`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_vector3u64_add_signed_checked(BVector3u64 value, BVector3i64 offset, BVector3u64 *out_sum);
```

add a BVector3i64 offset to a BVector3u64 value when every component's result fits.

**Params:**

- `out_sum` out; written only on TRUE

**Returns:** FALSE when a component's result would be below 0 or above the largest uint64.

**Errors:** a NULL out_sum is a programmer error (asserts).

### `blaze_vector3u64_subtract`

```c
static NEXUS_MAYBE_UNUSED BVector3u64 blaze_vector3u64_subtract(BVector3u64 a, BVector3u64 b);
```

subtract two vectors componentwise.

### `blaze_vector3u64_multiply`

```c
static NEXUS_MAYBE_UNUSED BVector3u64 blaze_vector3u64_multiply(BVector3u64 a, BVector3u64 b);
```

multiply two vectors componentwise.

### `blaze_vector3u64_divide`

```c
static NEXUS_MAYBE_UNUSED BVector3u64 blaze_vector3u64_divide(BVector3u64 a, BVector3u64 b);
```

divide two vectors componentwise.

**Errors:** zero divisor components are programmer errors (asserts in developer mode).

### `blaze_vector3u64_add_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector3u64 blaze_vector3u64_add_scalar(BVector3u64 vector, uint64 scalar);
```

add a scalar componentwise with a vector.

### `blaze_vector3u64_subtract_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector3u64 blaze_vector3u64_subtract_scalar(BVector3u64 vector, uint64 scalar);
```

subtract a scalar from every vector component.

### `blaze_vector3u64_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector3u64 blaze_vector3u64_multiply_scalar(BVector3u64 vector, uint64 scalar);
```

multiply a scalar componentwise with a vector.

### `blaze_vector3u64_divide_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector3u64 blaze_vector3u64_divide_scalar(BVector3u64 vector, uint64 scalar);
```

divide every vector component by a scalar.

**Errors:** a zero scalar is a programmer error (asserts in developer mode).

### `blaze_vector3u64_dot`

```c
static NEXUS_MAYBE_UNUSED uint64 blaze_vector3u64_dot(BVector3u64 a, BVector3u64 b);
```

compute the scalar dot product of two BVector3u64 values.

### `blaze_vector3u64_magnitude`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_vector3u64_magnitude(BVector3u64 vector);
```

compute the Euclidean length of a BVector3u64.

## GEOMETRY

### `B_RECT`

```c
#define B_RECT(coordinate_type, extent_type, label) ...
```

an axis-aligned rectangle.

**Fields:**

- `top_left` position of the rectangle's top-left corner
- `size` nonnegative width (x) and height (y)

### `B_AFFINE2`

```c
#define B_AFFINE2(component_type, label) ...
```

a 2D affine transform with the selected component type.

### `blaze_affine2f_make`

Summary: a transform from its axes and origin.

```c
static NEXUS_MAYBE_UNUSED BAffine2f blaze_affine2f_make(f_real xx, f_real yx, f_real xy, f_real yy, f_real tx, f_real ty);
```

### `blaze_affine2f_identity_make`

Summary: the transform that changes nothing.

```c
static NEXUS_MAYBE_UNUSED BAffine2f blaze_affine2f_identity_make(void);
```

### `blaze_affine2f_translation_make`

Summary: moves points by (x, y).

```c
static NEXUS_MAYBE_UNUSED BAffine2f blaze_affine2f_translation_make(f_real x, f_real y);
```

### `blaze_affine2f_scale_make`

Summary: scales about the origin by x and y.

```c
static NEXUS_MAYBE_UNUSED BAffine2f blaze_affine2f_scale_make(f_real x, f_real y);
```

### `blaze_affine2f_rotation_make`

Summary: turns about the origin by radians, from the x axis towards the y axis.

```c
static NEXUS_MAYBE_UNUSED BAffine2f blaze_affine2f_rotation_make(f_real radians);
```

### `blaze_affine2f_multiply`

Summary: the transform applying inner first and then outer.

```c
static NEXUS_MAYBE_UNUSED BAffine2f blaze_affine2f_multiply(BAffine2f outer, BAffine2f inner);
```

### `blaze_affine2f_point_apply`

Summary: where a transform takes a point.

```c
static NEXUS_MAYBE_UNUSED BVector2f blaze_affine2f_point_apply(BAffine2f transform, BVector2f point);
```

### `blaze_affine2f_vector_apply`

Summary: where a transform takes a direction, which translation does not move.

```c
static NEXUS_MAYBE_UNUSED BVector2f blaze_affine2f_vector_apply(BAffine2f transform, BVector2f vector);
```

### `blaze_affine2f_determinant_get`

Summary: the signed factor by which a transform scales areas; negative when it mirrors.

```c
static NEXUS_MAYBE_UNUSED f_real blaze_affine2f_determinant_get(BAffine2f transform);
```

### `blaze_affine2f_invert`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_affine2f_invert(BAffine2f transform, BAffine2f *out);
```

the transform undoing another.

**Params:**

- `out` out; written only on success

**Returns:**

FALSE when the transform flattens the plane or its determinant or its
reciprocal is not finite.

**Errors:** a NULL out asserts.

### `blaze_affine2f32_make`

Summary: a transform from its axes and origin.

```c
static NEXUS_MAYBE_UNUSED BAffine2f32 blaze_affine2f32_make(real32 xx, real32 yx, real32 xy, real32 yy, real32 tx, real32 ty);
```

### `blaze_affine2f32_identity_make`

Summary: the transform that changes nothing.

```c
static NEXUS_MAYBE_UNUSED BAffine2f32 blaze_affine2f32_identity_make(void);
```

### `blaze_affine2f32_translation_make`

Summary: moves points by (x, y).

```c
static NEXUS_MAYBE_UNUSED BAffine2f32 blaze_affine2f32_translation_make(real32 x, real32 y);
```

### `blaze_affine2f32_scale_make`

Summary: scales about the origin by x and y.

```c
static NEXUS_MAYBE_UNUSED BAffine2f32 blaze_affine2f32_scale_make(real32 x, real32 y);
```

### `blaze_affine2f32_rotation_make`

Summary: turns about the origin by radians, from the x axis towards the y axis.

```c
static NEXUS_MAYBE_UNUSED BAffine2f32 blaze_affine2f32_rotation_make(real32 radians);
```

### `blaze_affine2f32_multiply`

Summary: the transform applying inner first and then outer.

```c
static NEXUS_MAYBE_UNUSED BAffine2f32 blaze_affine2f32_multiply(BAffine2f32 outer, BAffine2f32 inner);
```

### `blaze_affine2f32_point_apply`

Summary: where a transform takes a point.

```c
static NEXUS_MAYBE_UNUSED BVector2f32 blaze_affine2f32_point_apply(BAffine2f32 transform, BVector2f32 point);
```

### `blaze_affine2f32_vector_apply`

Summary: where a transform takes a direction, which translation does not move.

```c
static NEXUS_MAYBE_UNUSED BVector2f32 blaze_affine2f32_vector_apply(BAffine2f32 transform, BVector2f32 vector);
```

### `blaze_affine2f32_determinant_get`

Summary: the signed factor by which a transform scales areas; negative when it mirrors.

```c
static NEXUS_MAYBE_UNUSED real32 blaze_affine2f32_determinant_get(BAffine2f32 transform);
```

### `blaze_affine2f32_invert`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_affine2f32_invert(BAffine2f32 transform, BAffine2f32 *out);
```

the transform undoing another.

**Params:**

- `out` out; written only on success

**Returns:**

FALSE when the transform flattens the plane or its determinant or its
reciprocal is not finite.

**Errors:** a NULL out asserts.

### `blaze_affine2f64_make`

Summary: a transform from its axes and origin.

```c
static NEXUS_MAYBE_UNUSED BAffine2f64 blaze_affine2f64_make(real64 xx, real64 yx, real64 xy, real64 yy, real64 tx, real64 ty);
```

### `blaze_affine2f64_identity_make`

Summary: the transform that changes nothing.

```c
static NEXUS_MAYBE_UNUSED BAffine2f64 blaze_affine2f64_identity_make(void);
```

### `blaze_affine2f64_translation_make`

Summary: moves points by (x, y).

```c
static NEXUS_MAYBE_UNUSED BAffine2f64 blaze_affine2f64_translation_make(real64 x, real64 y);
```

### `blaze_affine2f64_scale_make`

Summary: scales about the origin by x and y.

```c
static NEXUS_MAYBE_UNUSED BAffine2f64 blaze_affine2f64_scale_make(real64 x, real64 y);
```

### `blaze_affine2f64_rotation_make`

Summary: turns about the origin by radians, from the x axis towards the y axis.

```c
static NEXUS_MAYBE_UNUSED BAffine2f64 blaze_affine2f64_rotation_make(real64 radians);
```

### `blaze_affine2f64_multiply`

Summary: the transform applying inner first and then outer.

```c
static NEXUS_MAYBE_UNUSED BAffine2f64 blaze_affine2f64_multiply(BAffine2f64 outer, BAffine2f64 inner);
```

### `blaze_affine2f64_point_apply`

Summary: where a transform takes a point.

```c
static NEXUS_MAYBE_UNUSED BVector2f64 blaze_affine2f64_point_apply(BAffine2f64 transform, BVector2f64 point);
```

### `blaze_affine2f64_vector_apply`

Summary: where a transform takes a direction, which translation does not move.

```c
static NEXUS_MAYBE_UNUSED BVector2f64 blaze_affine2f64_vector_apply(BAffine2f64 transform, BVector2f64 vector);
```

### `blaze_affine2f64_determinant_get`

Summary: the signed factor by which a transform scales areas; negative when it mirrors.

```c
static NEXUS_MAYBE_UNUSED real64 blaze_affine2f64_determinant_get(BAffine2f64 transform);
```

### `blaze_affine2f64_invert`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_affine2f64_invert(BAffine2f64 transform, BAffine2f64 *out);
```

the transform undoing another.

**Params:**

- `out` out; written only on success

**Returns:**

FALSE when the transform flattens the plane or its determinant or its
reciprocal is not finite.

**Errors:** a NULL out asserts.

### `blaze_affine2i8_make`

Summary: a transform from its axes and origin.

```c
static NEXUS_MAYBE_UNUSED BAffine2i8 blaze_affine2i8_make(int8 xx, int8 yx, int8 xy, int8 yy, int8 tx, int8 ty);
```

### `blaze_affine2i8_identity_make`

Summary: the transform that changes nothing.

```c
static NEXUS_MAYBE_UNUSED BAffine2i8 blaze_affine2i8_identity_make(void);
```

### `blaze_affine2i8_translation_make`

Summary: moves points by (x, y).

```c
static NEXUS_MAYBE_UNUSED BAffine2i8 blaze_affine2i8_translation_make(int8 x, int8 y);
```

### `blaze_affine2i8_scale_make`

Summary: scales about the origin by x and y.

```c
static NEXUS_MAYBE_UNUSED BAffine2i8 blaze_affine2i8_scale_make(int8 x, int8 y);
```

### `blaze_affine2i8_multiply`

Summary: the transform applying inner first and then outer.

```c
static NEXUS_MAYBE_UNUSED BAffine2i8 blaze_affine2i8_multiply(BAffine2i8 outer, BAffine2i8 inner);
```

### `blaze_affine2i8_point_apply`

Summary: where a transform takes a point.

```c
static NEXUS_MAYBE_UNUSED BVector2i8 blaze_affine2i8_point_apply(BAffine2i8 transform, BVector2i8 point);
```

### `blaze_affine2i8_vector_apply`

Summary: where a transform takes a direction, which translation does not move.

```c
static NEXUS_MAYBE_UNUSED BVector2i8 blaze_affine2i8_vector_apply(BAffine2i8 transform, BVector2i8 vector);
```

### `blaze_affine2i8_determinant_get`

Summary: the signed factor by which a transform scales areas; negative when it mirrors.

```c
static NEXUS_MAYBE_UNUSED int8 blaze_affine2i8_determinant_get(BAffine2i8 transform);
```

### `blaze_affine2i8_invert`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_affine2i8_invert(BAffine2i8 transform, BAffine2i8 *out);
```

the transform undoing another, in integers.

**Params:**

- `out` out; written only on success

**Returns:**

FALSE unless the determinant is exactly 1 or -1, the only transforms
integers can undo.

**Errors:** a NULL out asserts.

### `blaze_affine2i16_make`

Summary: a transform from its axes and origin.

```c
static NEXUS_MAYBE_UNUSED BAffine2i16 blaze_affine2i16_make(int16 xx, int16 yx, int16 xy, int16 yy, int16 tx, int16 ty);
```

### `blaze_affine2i16_identity_make`

Summary: the transform that changes nothing.

```c
static NEXUS_MAYBE_UNUSED BAffine2i16 blaze_affine2i16_identity_make(void);
```

### `blaze_affine2i16_translation_make`

Summary: moves points by (x, y).

```c
static NEXUS_MAYBE_UNUSED BAffine2i16 blaze_affine2i16_translation_make(int16 x, int16 y);
```

### `blaze_affine2i16_scale_make`

Summary: scales about the origin by x and y.

```c
static NEXUS_MAYBE_UNUSED BAffine2i16 blaze_affine2i16_scale_make(int16 x, int16 y);
```

### `blaze_affine2i16_multiply`

Summary: the transform applying inner first and then outer.

```c
static NEXUS_MAYBE_UNUSED BAffine2i16 blaze_affine2i16_multiply(BAffine2i16 outer, BAffine2i16 inner);
```

### `blaze_affine2i16_point_apply`

Summary: where a transform takes a point.

```c
static NEXUS_MAYBE_UNUSED BVector2i16 blaze_affine2i16_point_apply(BAffine2i16 transform, BVector2i16 point);
```

### `blaze_affine2i16_vector_apply`

Summary: where a transform takes a direction, which translation does not move.

```c
static NEXUS_MAYBE_UNUSED BVector2i16 blaze_affine2i16_vector_apply(BAffine2i16 transform, BVector2i16 vector);
```

### `blaze_affine2i16_determinant_get`

Summary: the signed factor by which a transform scales areas; negative when it mirrors.

```c
static NEXUS_MAYBE_UNUSED int16 blaze_affine2i16_determinant_get(BAffine2i16 transform);
```

### `blaze_affine2i16_invert`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_affine2i16_invert(BAffine2i16 transform, BAffine2i16 *out);
```

the transform undoing another, in integers.

**Params:**

- `out` out; written only on success

**Returns:**

FALSE unless the determinant is exactly 1 or -1, the only transforms
integers can undo.

**Errors:** a NULL out asserts.

### `blaze_affine2i32_make`

Summary: a transform from its axes and origin.

```c
static NEXUS_MAYBE_UNUSED BAffine2i32 blaze_affine2i32_make(int32 xx, int32 yx, int32 xy, int32 yy, int32 tx, int32 ty);
```

### `blaze_affine2i32_identity_make`

Summary: the transform that changes nothing.

```c
static NEXUS_MAYBE_UNUSED BAffine2i32 blaze_affine2i32_identity_make(void);
```

### `blaze_affine2i32_translation_make`

Summary: moves points by (x, y).

```c
static NEXUS_MAYBE_UNUSED BAffine2i32 blaze_affine2i32_translation_make(int32 x, int32 y);
```

### `blaze_affine2i32_scale_make`

Summary: scales about the origin by x and y.

```c
static NEXUS_MAYBE_UNUSED BAffine2i32 blaze_affine2i32_scale_make(int32 x, int32 y);
```

### `blaze_affine2i32_multiply`

Summary: the transform applying inner first and then outer.

```c
static NEXUS_MAYBE_UNUSED BAffine2i32 blaze_affine2i32_multiply(BAffine2i32 outer, BAffine2i32 inner);
```

### `blaze_affine2i32_point_apply`

Summary: where a transform takes a point.

```c
static NEXUS_MAYBE_UNUSED BVector2i32 blaze_affine2i32_point_apply(BAffine2i32 transform, BVector2i32 point);
```

### `blaze_affine2i32_vector_apply`

Summary: where a transform takes a direction, which translation does not move.

```c
static NEXUS_MAYBE_UNUSED BVector2i32 blaze_affine2i32_vector_apply(BAffine2i32 transform, BVector2i32 vector);
```

### `blaze_affine2i32_determinant_get`

Summary: the signed factor by which a transform scales areas; negative when it mirrors.

```c
static NEXUS_MAYBE_UNUSED int32 blaze_affine2i32_determinant_get(BAffine2i32 transform);
```

### `blaze_affine2i32_invert`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_affine2i32_invert(BAffine2i32 transform, BAffine2i32 *out);
```

the transform undoing another, in integers.

**Params:**

- `out` out; written only on success

**Returns:**

FALSE unless the determinant is exactly 1 or -1, the only transforms
integers can undo.

**Errors:** a NULL out asserts.

### `blaze_affine2i64_make`

Summary: a transform from its axes and origin.

```c
static NEXUS_MAYBE_UNUSED BAffine2i64 blaze_affine2i64_make(int64 xx, int64 yx, int64 xy, int64 yy, int64 tx, int64 ty);
```

### `blaze_affine2i64_identity_make`

Summary: the transform that changes nothing.

```c
static NEXUS_MAYBE_UNUSED BAffine2i64 blaze_affine2i64_identity_make(void);
```

### `blaze_affine2i64_translation_make`

Summary: moves points by (x, y).

```c
static NEXUS_MAYBE_UNUSED BAffine2i64 blaze_affine2i64_translation_make(int64 x, int64 y);
```

### `blaze_affine2i64_scale_make`

Summary: scales about the origin by x and y.

```c
static NEXUS_MAYBE_UNUSED BAffine2i64 blaze_affine2i64_scale_make(int64 x, int64 y);
```

### `blaze_affine2i64_multiply`

Summary: the transform applying inner first and then outer.

```c
static NEXUS_MAYBE_UNUSED BAffine2i64 blaze_affine2i64_multiply(BAffine2i64 outer, BAffine2i64 inner);
```

### `blaze_affine2i64_point_apply`

Summary: where a transform takes a point.

```c
static NEXUS_MAYBE_UNUSED BVector2i64 blaze_affine2i64_point_apply(BAffine2i64 transform, BVector2i64 point);
```

### `blaze_affine2i64_vector_apply`

Summary: where a transform takes a direction, which translation does not move.

```c
static NEXUS_MAYBE_UNUSED BVector2i64 blaze_affine2i64_vector_apply(BAffine2i64 transform, BVector2i64 vector);
```

### `blaze_affine2i64_determinant_get`

Summary: the signed factor by which a transform scales areas; negative when it mirrors.

```c
static NEXUS_MAYBE_UNUSED int64 blaze_affine2i64_determinant_get(BAffine2i64 transform);
```

### `blaze_affine2i64_invert`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_affine2i64_invert(BAffine2i64 transform, BAffine2i64 *out);
```

the transform undoing another, in integers.

**Params:**

- `out` out; written only on success

**Returns:**

FALSE unless the determinant is exactly 1 or -1, the only transforms
integers can undo.

**Errors:** a NULL out asserts.

## VECTOR OPERATIONS AND FOUR-COMPONENT VECTORS

fixed vector arithmetic across all component primitives.

Integer arithmetic follows the existing vector representability contract.
Unsigned operations wrap modulo the component width. Integer distances
convert to real64 before subtraction; 64-bit values may lose low bits.
Normalization is available for floating components and leaves output
unchanged for zero or non-finite vectors. Distances and lengths can
overflow when the mathematical result exceeds the return type.

### `B_VECTOR4`

```c
#define B_VECTOR4(component_type, label) ...
```

BVector4 values with the selected component type.

### `blaze_vector2f_magnitude_squared`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_vector2f_magnitude_squared(BVector2f vector);
```

compute the squared length of BVector2f.

### `blaze_vector2f_cross`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_vector2f_cross(BVector2f a, BVector2f b);
```

compute the signed 2D cross product of BVector2f values.

### `blaze_vector2f_distance`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_vector2f_distance(BVector2f a, BVector2f b);
```

compute the Euclidean distance between BVector2f values.

### `blaze_vector2f_lerp`

```c
static NEXUS_MAYBE_UNUSED BVector2f blaze_vector2f_lerp(BVector2f a, BVector2f b, f_real weight);
```

interpolate BVector2f components.

**Errors:** non-finite components or weight assert as in scalar lerp.

### `blaze_vector2f_normalize`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_vector2f_normalize(BVector2f vector, BVector2f *out);
```

normalize BVector2f without overflowing its length.

**Returns:** FALSE for zero or non-finite input, preserving out.

**Ownership:** out is borrowed for the call.

**Errors:** NULL out asserts.

### `blaze_vector2f32_magnitude_squared`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_vector2f32_magnitude_squared(BVector2f32 vector);
```

compute the squared length of BVector2f32.

### `blaze_vector2f32_cross`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_vector2f32_cross(BVector2f32 a, BVector2f32 b);
```

compute the signed 2D cross product of BVector2f32 values.

### `blaze_vector2f32_distance`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_vector2f32_distance(BVector2f32 a, BVector2f32 b);
```

compute the Euclidean distance between BVector2f32 values.

### `blaze_vector2f32_lerp`

```c
static NEXUS_MAYBE_UNUSED BVector2f32 blaze_vector2f32_lerp(BVector2f32 a, BVector2f32 b, real32 weight);
```

interpolate BVector2f32 components.

**Errors:** non-finite components or weight assert as in scalar lerp.

### `blaze_vector2f32_normalize`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_vector2f32_normalize(BVector2f32 vector, BVector2f32 *out);
```

normalize BVector2f32 without overflowing its length.

**Returns:** FALSE for zero or non-finite input, preserving out.

**Ownership:** out is borrowed for the call.

**Errors:** NULL out asserts.

### `blaze_vector2f64_magnitude_squared`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_vector2f64_magnitude_squared(BVector2f64 vector);
```

compute the squared length of BVector2f64.

### `blaze_vector2f64_cross`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_vector2f64_cross(BVector2f64 a, BVector2f64 b);
```

compute the signed 2D cross product of BVector2f64 values.

### `blaze_vector2f64_distance`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_vector2f64_distance(BVector2f64 a, BVector2f64 b);
```

compute the Euclidean distance between BVector2f64 values.

### `blaze_vector2f64_lerp`

```c
static NEXUS_MAYBE_UNUSED BVector2f64 blaze_vector2f64_lerp(BVector2f64 a, BVector2f64 b, real64 weight);
```

interpolate BVector2f64 components.

**Errors:** non-finite components or weight assert as in scalar lerp.

### `blaze_vector2f64_normalize`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_vector2f64_normalize(BVector2f64 vector, BVector2f64 *out);
```

normalize BVector2f64 without overflowing its length.

**Returns:** FALSE for zero or non-finite input, preserving out.

**Ownership:** out is borrowed for the call.

**Errors:** NULL out asserts.

### `blaze_vector2i8_magnitude_squared`

```c
static NEXUS_MAYBE_UNUSED int8 blaze_vector2i8_magnitude_squared(BVector2i8 vector);
```

compute the squared length of BVector2i8.

### `blaze_vector2i8_cross`

```c
static NEXUS_MAYBE_UNUSED int8 blaze_vector2i8_cross(BVector2i8 a, BVector2i8 b);
```

compute the signed 2D cross product of BVector2i8 values.

### `blaze_vector2i8_distance`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_vector2i8_distance(BVector2i8 a, BVector2i8 b);
```

compute the Euclidean distance between BVector2i8 values.

### `blaze_vector2i16_magnitude_squared`

```c
static NEXUS_MAYBE_UNUSED int16 blaze_vector2i16_magnitude_squared(BVector2i16 vector);
```

compute the squared length of BVector2i16.

### `blaze_vector2i16_cross`

```c
static NEXUS_MAYBE_UNUSED int16 blaze_vector2i16_cross(BVector2i16 a, BVector2i16 b);
```

compute the signed 2D cross product of BVector2i16 values.

### `blaze_vector2i16_distance`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_vector2i16_distance(BVector2i16 a, BVector2i16 b);
```

compute the Euclidean distance between BVector2i16 values.

### `blaze_vector2i32_magnitude_squared`

```c
static NEXUS_MAYBE_UNUSED int32 blaze_vector2i32_magnitude_squared(BVector2i32 vector);
```

compute the squared length of BVector2i32.

### `blaze_vector2i32_cross`

```c
static NEXUS_MAYBE_UNUSED int32 blaze_vector2i32_cross(BVector2i32 a, BVector2i32 b);
```

compute the signed 2D cross product of BVector2i32 values.

### `blaze_vector2i32_distance`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_vector2i32_distance(BVector2i32 a, BVector2i32 b);
```

compute the Euclidean distance between BVector2i32 values.

### `blaze_vector2i64_magnitude_squared`

```c
static NEXUS_MAYBE_UNUSED int64 blaze_vector2i64_magnitude_squared(BVector2i64 vector);
```

compute the squared length of BVector2i64.

### `blaze_vector2i64_cross`

```c
static NEXUS_MAYBE_UNUSED int64 blaze_vector2i64_cross(BVector2i64 a, BVector2i64 b);
```

compute the signed 2D cross product of BVector2i64 values.

### `blaze_vector2i64_distance`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_vector2i64_distance(BVector2i64 a, BVector2i64 b);
```

compute the Euclidean distance between BVector2i64 values.

### `blaze_vector2u8_magnitude_squared`

```c
static NEXUS_MAYBE_UNUSED uint8 blaze_vector2u8_magnitude_squared(BVector2u8 vector);
```

compute the squared length of BVector2u8.

### `blaze_vector2u8_distance`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_vector2u8_distance(BVector2u8 a, BVector2u8 b);
```

compute the Euclidean distance between BVector2u8 values.

### `blaze_vector2u16_magnitude_squared`

```c
static NEXUS_MAYBE_UNUSED uint16 blaze_vector2u16_magnitude_squared(BVector2u16 vector);
```

compute the squared length of BVector2u16.

### `blaze_vector2u16_distance`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_vector2u16_distance(BVector2u16 a, BVector2u16 b);
```

compute the Euclidean distance between BVector2u16 values.

### `blaze_vector2u32_magnitude_squared`

```c
static NEXUS_MAYBE_UNUSED uint32 blaze_vector2u32_magnitude_squared(BVector2u32 vector);
```

compute the squared length of BVector2u32.

### `blaze_vector2u32_distance`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_vector2u32_distance(BVector2u32 a, BVector2u32 b);
```

compute the Euclidean distance between BVector2u32 values.

### `blaze_vector2u64_magnitude_squared`

```c
static NEXUS_MAYBE_UNUSED uint64 blaze_vector2u64_magnitude_squared(BVector2u64 vector);
```

compute the squared length of BVector2u64.

### `blaze_vector2u64_distance`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_vector2u64_distance(BVector2u64 a, BVector2u64 b);
```

compute the Euclidean distance between BVector2u64 values.

### `blaze_vector3f_magnitude_squared`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_vector3f_magnitude_squared(BVector3f vector);
```

compute the squared length of BVector3f.

### `blaze_vector3f_cross`

```c
static NEXUS_MAYBE_UNUSED BVector3f blaze_vector3f_cross(BVector3f a, BVector3f b);
```

compute the 3D cross product of BVector3f values.

### `blaze_vector3f_distance`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_vector3f_distance(BVector3f a, BVector3f b);
```

compute the Euclidean distance between BVector3f values.

### `blaze_vector3f_lerp`

```c
static NEXUS_MAYBE_UNUSED BVector3f blaze_vector3f_lerp(BVector3f a, BVector3f b, f_real weight);
```

interpolate BVector3f components.

**Errors:** non-finite components or weight assert as in scalar lerp.

### `blaze_vector3f_normalize`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_vector3f_normalize(BVector3f vector, BVector3f *out);
```

normalize BVector3f without overflowing its length.

**Returns:** FALSE for zero or non-finite input, preserving out.

**Ownership:** out is borrowed for the call.

**Errors:** NULL out asserts.

### `blaze_vector3f32_magnitude_squared`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_vector3f32_magnitude_squared(BVector3f32 vector);
```

compute the squared length of BVector3f32.

### `blaze_vector3f32_cross`

```c
static NEXUS_MAYBE_UNUSED BVector3f32 blaze_vector3f32_cross(BVector3f32 a, BVector3f32 b);
```

compute the 3D cross product of BVector3f32 values.

### `blaze_vector3f32_distance`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_vector3f32_distance(BVector3f32 a, BVector3f32 b);
```

compute the Euclidean distance between BVector3f32 values.

### `blaze_vector3f32_lerp`

```c
static NEXUS_MAYBE_UNUSED BVector3f32 blaze_vector3f32_lerp(BVector3f32 a, BVector3f32 b, real32 weight);
```

interpolate BVector3f32 components.

**Errors:** non-finite components or weight assert as in scalar lerp.

### `blaze_vector3f32_normalize`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_vector3f32_normalize(BVector3f32 vector, BVector3f32 *out);
```

normalize BVector3f32 without overflowing its length.

**Returns:** FALSE for zero or non-finite input, preserving out.

**Ownership:** out is borrowed for the call.

**Errors:** NULL out asserts.

### `blaze_vector3f64_magnitude_squared`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_vector3f64_magnitude_squared(BVector3f64 vector);
```

compute the squared length of BVector3f64.

### `blaze_vector3f64_cross`

```c
static NEXUS_MAYBE_UNUSED BVector3f64 blaze_vector3f64_cross(BVector3f64 a, BVector3f64 b);
```

compute the 3D cross product of BVector3f64 values.

### `blaze_vector3f64_distance`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_vector3f64_distance(BVector3f64 a, BVector3f64 b);
```

compute the Euclidean distance between BVector3f64 values.

### `blaze_vector3f64_lerp`

```c
static NEXUS_MAYBE_UNUSED BVector3f64 blaze_vector3f64_lerp(BVector3f64 a, BVector3f64 b, real64 weight);
```

interpolate BVector3f64 components.

**Errors:** non-finite components or weight assert as in scalar lerp.

### `blaze_vector3f64_normalize`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_vector3f64_normalize(BVector3f64 vector, BVector3f64 *out);
```

normalize BVector3f64 without overflowing its length.

**Returns:** FALSE for zero or non-finite input, preserving out.

**Ownership:** out is borrowed for the call.

**Errors:** NULL out asserts.

### `blaze_vector3i8_magnitude_squared`

```c
static NEXUS_MAYBE_UNUSED int8 blaze_vector3i8_magnitude_squared(BVector3i8 vector);
```

compute the squared length of BVector3i8.

### `blaze_vector3i8_cross`

```c
static NEXUS_MAYBE_UNUSED BVector3i8 blaze_vector3i8_cross(BVector3i8 a, BVector3i8 b);
```

compute the 3D cross product of BVector3i8 values.

### `blaze_vector3i8_distance`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_vector3i8_distance(BVector3i8 a, BVector3i8 b);
```

compute the Euclidean distance between BVector3i8 values.

### `blaze_vector3i16_magnitude_squared`

```c
static NEXUS_MAYBE_UNUSED int16 blaze_vector3i16_magnitude_squared(BVector3i16 vector);
```

compute the squared length of BVector3i16.

### `blaze_vector3i16_cross`

```c
static NEXUS_MAYBE_UNUSED BVector3i16 blaze_vector3i16_cross(BVector3i16 a, BVector3i16 b);
```

compute the 3D cross product of BVector3i16 values.

### `blaze_vector3i16_distance`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_vector3i16_distance(BVector3i16 a, BVector3i16 b);
```

compute the Euclidean distance between BVector3i16 values.

### `blaze_vector3i32_magnitude_squared`

```c
static NEXUS_MAYBE_UNUSED int32 blaze_vector3i32_magnitude_squared(BVector3i32 vector);
```

compute the squared length of BVector3i32.

### `blaze_vector3i32_cross`

```c
static NEXUS_MAYBE_UNUSED BVector3i32 blaze_vector3i32_cross(BVector3i32 a, BVector3i32 b);
```

compute the 3D cross product of BVector3i32 values.

### `blaze_vector3i32_distance`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_vector3i32_distance(BVector3i32 a, BVector3i32 b);
```

compute the Euclidean distance between BVector3i32 values.

### `blaze_vector3i64_magnitude_squared`

```c
static NEXUS_MAYBE_UNUSED int64 blaze_vector3i64_magnitude_squared(BVector3i64 vector);
```

compute the squared length of BVector3i64.

### `blaze_vector3i64_cross`

```c
static NEXUS_MAYBE_UNUSED BVector3i64 blaze_vector3i64_cross(BVector3i64 a, BVector3i64 b);
```

compute the 3D cross product of BVector3i64 values.

### `blaze_vector3i64_distance`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_vector3i64_distance(BVector3i64 a, BVector3i64 b);
```

compute the Euclidean distance between BVector3i64 values.

### `blaze_vector3u8_magnitude_squared`

```c
static NEXUS_MAYBE_UNUSED uint8 blaze_vector3u8_magnitude_squared(BVector3u8 vector);
```

compute the squared length of BVector3u8.

### `blaze_vector3u8_distance`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_vector3u8_distance(BVector3u8 a, BVector3u8 b);
```

compute the Euclidean distance between BVector3u8 values.

### `blaze_vector3u16_magnitude_squared`

```c
static NEXUS_MAYBE_UNUSED uint16 blaze_vector3u16_magnitude_squared(BVector3u16 vector);
```

compute the squared length of BVector3u16.

### `blaze_vector3u16_distance`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_vector3u16_distance(BVector3u16 a, BVector3u16 b);
```

compute the Euclidean distance between BVector3u16 values.

### `blaze_vector3u32_magnitude_squared`

```c
static NEXUS_MAYBE_UNUSED uint32 blaze_vector3u32_magnitude_squared(BVector3u32 vector);
```

compute the squared length of BVector3u32.

### `blaze_vector3u32_distance`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_vector3u32_distance(BVector3u32 a, BVector3u32 b);
```

compute the Euclidean distance between BVector3u32 values.

### `blaze_vector3u64_magnitude_squared`

```c
static NEXUS_MAYBE_UNUSED uint64 blaze_vector3u64_magnitude_squared(BVector3u64 vector);
```

compute the squared length of BVector3u64.

### `blaze_vector3u64_distance`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_vector3u64_distance(BVector3u64 a, BVector3u64 b);
```

compute the Euclidean distance between BVector3u64 values.

### `blaze_vector4f_make`

```c
static NEXUS_MAYBE_UNUSED BVector4f blaze_vector4f_make(f_real x, f_real y, f_real z, f_real w);
```

construct a BVector4f.

### `blaze_vector4f_add`

```c
static NEXUS_MAYBE_UNUSED BVector4f blaze_vector4f_add(BVector4f a, BVector4f b);
```

add BVector4f components.

### `blaze_vector4f_add_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector4f blaze_vector4f_add_scalar(BVector4f a, f_real b);
```

add BVector4f components by a scalar.

### `blaze_vector4f_subtract`

```c
static NEXUS_MAYBE_UNUSED BVector4f blaze_vector4f_subtract(BVector4f a, BVector4f b);
```

subtract BVector4f components.

### `blaze_vector4f_subtract_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector4f blaze_vector4f_subtract_scalar(BVector4f a, f_real b);
```

subtract BVector4f components by a scalar.

### `blaze_vector4f_multiply`

```c
static NEXUS_MAYBE_UNUSED BVector4f blaze_vector4f_multiply(BVector4f a, BVector4f b);
```

multiply BVector4f components.

### `blaze_vector4f_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector4f blaze_vector4f_multiply_scalar(BVector4f a, f_real b);
```

multiply BVector4f components by a scalar.

### `blaze_vector4f_divide`

```c
static NEXUS_MAYBE_UNUSED BVector4f blaze_vector4f_divide(BVector4f a, BVector4f b);
```

divide BVector4f components.

**Errors:** zero divisors and signed MIN / -1 assert.

### `blaze_vector4f_divide_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector4f blaze_vector4f_divide_scalar(BVector4f a, f_real b);
```

divide BVector4f components by a scalar.

**Errors:** zero divisors and signed MIN / -1 assert.

### `blaze_vector4f_dot`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_vector4f_dot(BVector4f a, BVector4f b);
```

compute the dot product of BVector4f values.

### `blaze_vector4f_magnitude`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_vector4f_magnitude(BVector4f vector);
```

compute the Euclidean length of BVector4f.

### `blaze_vector4f_magnitude_squared`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_vector4f_magnitude_squared(BVector4f vector);
```

compute the squared length of BVector4f.

### `blaze_vector4f_distance`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_vector4f_distance(BVector4f a, BVector4f b);
```

compute the Euclidean distance between BVector4f values.

### `blaze_vector4f_lerp`

```c
static NEXUS_MAYBE_UNUSED BVector4f blaze_vector4f_lerp(BVector4f a, BVector4f b, f_real weight);
```

interpolate BVector4f components.

**Errors:** non-finite components or weight assert as in scalar lerp.

### `blaze_vector4f_normalize`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_vector4f_normalize(BVector4f vector, BVector4f *out);
```

normalize BVector4f without overflowing its length.

**Returns:** FALSE for zero or non-finite input, preserving out.

**Ownership:** out is borrowed for the call.

**Errors:** NULL out asserts.

### `blaze_vector4f32_make`

```c
static NEXUS_MAYBE_UNUSED BVector4f32 blaze_vector4f32_make(real32 x, real32 y, real32 z, real32 w);
```

construct a BVector4f32.

### `blaze_vector4f32_add`

```c
static NEXUS_MAYBE_UNUSED BVector4f32 blaze_vector4f32_add(BVector4f32 a, BVector4f32 b);
```

add BVector4f32 components.

### `blaze_vector4f32_add_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector4f32 blaze_vector4f32_add_scalar(BVector4f32 a, real32 b);
```

add BVector4f32 components by a scalar.

### `blaze_vector4f32_subtract`

```c
static NEXUS_MAYBE_UNUSED BVector4f32 blaze_vector4f32_subtract(BVector4f32 a, BVector4f32 b);
```

subtract BVector4f32 components.

### `blaze_vector4f32_subtract_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector4f32 blaze_vector4f32_subtract_scalar(BVector4f32 a, real32 b);
```

subtract BVector4f32 components by a scalar.

### `blaze_vector4f32_multiply`

```c
static NEXUS_MAYBE_UNUSED BVector4f32 blaze_vector4f32_multiply(BVector4f32 a, BVector4f32 b);
```

multiply BVector4f32 components.

### `blaze_vector4f32_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector4f32 blaze_vector4f32_multiply_scalar(BVector4f32 a, real32 b);
```

multiply BVector4f32 components by a scalar.

### `blaze_vector4f32_divide`

```c
static NEXUS_MAYBE_UNUSED BVector4f32 blaze_vector4f32_divide(BVector4f32 a, BVector4f32 b);
```

divide BVector4f32 components.

**Errors:** zero divisors and signed MIN / -1 assert.

### `blaze_vector4f32_divide_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector4f32 blaze_vector4f32_divide_scalar(BVector4f32 a, real32 b);
```

divide BVector4f32 components by a scalar.

**Errors:** zero divisors and signed MIN / -1 assert.

### `blaze_vector4f32_dot`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_vector4f32_dot(BVector4f32 a, BVector4f32 b);
```

compute the dot product of BVector4f32 values.

### `blaze_vector4f32_magnitude`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_vector4f32_magnitude(BVector4f32 vector);
```

compute the Euclidean length of BVector4f32.

### `blaze_vector4f32_magnitude_squared`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_vector4f32_magnitude_squared(BVector4f32 vector);
```

compute the squared length of BVector4f32.

### `blaze_vector4f32_distance`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_vector4f32_distance(BVector4f32 a, BVector4f32 b);
```

compute the Euclidean distance between BVector4f32 values.

### `blaze_vector4f32_lerp`

```c
static NEXUS_MAYBE_UNUSED BVector4f32 blaze_vector4f32_lerp(BVector4f32 a, BVector4f32 b, real32 weight);
```

interpolate BVector4f32 components.

**Errors:** non-finite components or weight assert as in scalar lerp.

### `blaze_vector4f32_normalize`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_vector4f32_normalize(BVector4f32 vector, BVector4f32 *out);
```

normalize BVector4f32 without overflowing its length.

**Returns:** FALSE for zero or non-finite input, preserving out.

**Ownership:** out is borrowed for the call.

**Errors:** NULL out asserts.

### `blaze_vector4f64_make`

```c
static NEXUS_MAYBE_UNUSED BVector4f64 blaze_vector4f64_make(real64 x, real64 y, real64 z, real64 w);
```

construct a BVector4f64.

### `blaze_vector4f64_add`

```c
static NEXUS_MAYBE_UNUSED BVector4f64 blaze_vector4f64_add(BVector4f64 a, BVector4f64 b);
```

add BVector4f64 components.

### `blaze_vector4f64_add_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector4f64 blaze_vector4f64_add_scalar(BVector4f64 a, real64 b);
```

add BVector4f64 components by a scalar.

### `blaze_vector4f64_subtract`

```c
static NEXUS_MAYBE_UNUSED BVector4f64 blaze_vector4f64_subtract(BVector4f64 a, BVector4f64 b);
```

subtract BVector4f64 components.

### `blaze_vector4f64_subtract_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector4f64 blaze_vector4f64_subtract_scalar(BVector4f64 a, real64 b);
```

subtract BVector4f64 components by a scalar.

### `blaze_vector4f64_multiply`

```c
static NEXUS_MAYBE_UNUSED BVector4f64 blaze_vector4f64_multiply(BVector4f64 a, BVector4f64 b);
```

multiply BVector4f64 components.

### `blaze_vector4f64_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector4f64 blaze_vector4f64_multiply_scalar(BVector4f64 a, real64 b);
```

multiply BVector4f64 components by a scalar.

### `blaze_vector4f64_divide`

```c
static NEXUS_MAYBE_UNUSED BVector4f64 blaze_vector4f64_divide(BVector4f64 a, BVector4f64 b);
```

divide BVector4f64 components.

**Errors:** zero divisors and signed MIN / -1 assert.

### `blaze_vector4f64_divide_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector4f64 blaze_vector4f64_divide_scalar(BVector4f64 a, real64 b);
```

divide BVector4f64 components by a scalar.

**Errors:** zero divisors and signed MIN / -1 assert.

### `blaze_vector4f64_dot`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_vector4f64_dot(BVector4f64 a, BVector4f64 b);
```

compute the dot product of BVector4f64 values.

### `blaze_vector4f64_magnitude`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_vector4f64_magnitude(BVector4f64 vector);
```

compute the Euclidean length of BVector4f64.

### `blaze_vector4f64_magnitude_squared`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_vector4f64_magnitude_squared(BVector4f64 vector);
```

compute the squared length of BVector4f64.

### `blaze_vector4f64_distance`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_vector4f64_distance(BVector4f64 a, BVector4f64 b);
```

compute the Euclidean distance between BVector4f64 values.

### `blaze_vector4f64_lerp`

```c
static NEXUS_MAYBE_UNUSED BVector4f64 blaze_vector4f64_lerp(BVector4f64 a, BVector4f64 b, real64 weight);
```

interpolate BVector4f64 components.

**Errors:** non-finite components or weight assert as in scalar lerp.

### `blaze_vector4f64_normalize`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_vector4f64_normalize(BVector4f64 vector, BVector4f64 *out);
```

normalize BVector4f64 without overflowing its length.

**Returns:** FALSE for zero or non-finite input, preserving out.

**Ownership:** out is borrowed for the call.

**Errors:** NULL out asserts.

### `blaze_vector4i8_make`

```c
static NEXUS_MAYBE_UNUSED BVector4i8 blaze_vector4i8_make(int8 x, int8 y, int8 z, int8 w);
```

construct a BVector4i8.

### `blaze_vector4i8_add`

```c
static NEXUS_MAYBE_UNUSED BVector4i8 blaze_vector4i8_add(BVector4i8 a, BVector4i8 b);
```

add BVector4i8 components.

### `blaze_vector4i8_add_checked`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_vector4i8_add_checked(BVector4i8 a, BVector4i8 b, BVector4i8 *out_sum);
```

add two BVector4i8 values when every component's sum fits.

**Params:**

- `out_sum` out; written only on TRUE

**Returns:** FALSE when a component's sum does not fit.

**Errors:** a NULL out_sum is a programmer error (asserts).

### `blaze_vector4i8_add_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector4i8 blaze_vector4i8_add_scalar(BVector4i8 a, int8 b);
```

add BVector4i8 components by a scalar.

### `blaze_vector4i8_subtract`

```c
static NEXUS_MAYBE_UNUSED BVector4i8 blaze_vector4i8_subtract(BVector4i8 a, BVector4i8 b);
```

subtract BVector4i8 components.

### `blaze_vector4i8_subtract_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector4i8 blaze_vector4i8_subtract_scalar(BVector4i8 a, int8 b);
```

subtract BVector4i8 components by a scalar.

### `blaze_vector4i8_multiply`

```c
static NEXUS_MAYBE_UNUSED BVector4i8 blaze_vector4i8_multiply(BVector4i8 a, BVector4i8 b);
```

multiply BVector4i8 components.

### `blaze_vector4i8_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector4i8 blaze_vector4i8_multiply_scalar(BVector4i8 a, int8 b);
```

multiply BVector4i8 components by a scalar.

### `blaze_vector4i8_divide`

```c
static NEXUS_MAYBE_UNUSED BVector4i8 blaze_vector4i8_divide(BVector4i8 a, BVector4i8 b);
```

divide BVector4i8 components.

**Errors:** zero divisors and signed MIN / -1 assert.

### `blaze_vector4i8_divide_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector4i8 blaze_vector4i8_divide_scalar(BVector4i8 a, int8 b);
```

divide BVector4i8 components by a scalar.

**Errors:** zero divisors and signed MIN / -1 assert.

### `blaze_vector4i8_dot`

```c
static NEXUS_MAYBE_UNUSED int8 blaze_vector4i8_dot(BVector4i8 a, BVector4i8 b);
```

compute the dot product of BVector4i8 values.

### `blaze_vector4i8_magnitude`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_vector4i8_magnitude(BVector4i8 vector);
```

compute the Euclidean length of BVector4i8.

### `blaze_vector4i8_magnitude_squared`

```c
static NEXUS_MAYBE_UNUSED int8 blaze_vector4i8_magnitude_squared(BVector4i8 vector);
```

compute the squared length of BVector4i8.

### `blaze_vector4i8_distance`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_vector4i8_distance(BVector4i8 a, BVector4i8 b);
```

compute the Euclidean distance between BVector4i8 values.

### `blaze_vector4i16_make`

```c
static NEXUS_MAYBE_UNUSED BVector4i16 blaze_vector4i16_make(int16 x, int16 y, int16 z, int16 w);
```

construct a BVector4i16.

### `blaze_vector4i16_add`

```c
static NEXUS_MAYBE_UNUSED BVector4i16 blaze_vector4i16_add(BVector4i16 a, BVector4i16 b);
```

add BVector4i16 components.

### `blaze_vector4i16_add_checked`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_vector4i16_add_checked(BVector4i16 a, BVector4i16 b, BVector4i16 *out_sum);
```

add two BVector4i16 values when every component's sum fits.

**Params:**

- `out_sum` out; written only on TRUE

**Returns:** FALSE when a component's sum does not fit.

**Errors:** a NULL out_sum is a programmer error (asserts).

### `blaze_vector4i16_add_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector4i16 blaze_vector4i16_add_scalar(BVector4i16 a, int16 b);
```

add BVector4i16 components by a scalar.

### `blaze_vector4i16_subtract`

```c
static NEXUS_MAYBE_UNUSED BVector4i16 blaze_vector4i16_subtract(BVector4i16 a, BVector4i16 b);
```

subtract BVector4i16 components.

### `blaze_vector4i16_subtract_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector4i16 blaze_vector4i16_subtract_scalar(BVector4i16 a, int16 b);
```

subtract BVector4i16 components by a scalar.

### `blaze_vector4i16_multiply`

```c
static NEXUS_MAYBE_UNUSED BVector4i16 blaze_vector4i16_multiply(BVector4i16 a, BVector4i16 b);
```

multiply BVector4i16 components.

### `blaze_vector4i16_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector4i16 blaze_vector4i16_multiply_scalar(BVector4i16 a, int16 b);
```

multiply BVector4i16 components by a scalar.

### `blaze_vector4i16_divide`

```c
static NEXUS_MAYBE_UNUSED BVector4i16 blaze_vector4i16_divide(BVector4i16 a, BVector4i16 b);
```

divide BVector4i16 components.

**Errors:** zero divisors and signed MIN / -1 assert.

### `blaze_vector4i16_divide_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector4i16 blaze_vector4i16_divide_scalar(BVector4i16 a, int16 b);
```

divide BVector4i16 components by a scalar.

**Errors:** zero divisors and signed MIN / -1 assert.

### `blaze_vector4i16_dot`

```c
static NEXUS_MAYBE_UNUSED int16 blaze_vector4i16_dot(BVector4i16 a, BVector4i16 b);
```

compute the dot product of BVector4i16 values.

### `blaze_vector4i16_magnitude`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_vector4i16_magnitude(BVector4i16 vector);
```

compute the Euclidean length of BVector4i16.

### `blaze_vector4i16_magnitude_squared`

```c
static NEXUS_MAYBE_UNUSED int16 blaze_vector4i16_magnitude_squared(BVector4i16 vector);
```

compute the squared length of BVector4i16.

### `blaze_vector4i16_distance`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_vector4i16_distance(BVector4i16 a, BVector4i16 b);
```

compute the Euclidean distance between BVector4i16 values.

### `blaze_vector4i32_make`

```c
static NEXUS_MAYBE_UNUSED BVector4i32 blaze_vector4i32_make(int32 x, int32 y, int32 z, int32 w);
```

construct a BVector4i32.

### `blaze_vector4i32_add`

```c
static NEXUS_MAYBE_UNUSED BVector4i32 blaze_vector4i32_add(BVector4i32 a, BVector4i32 b);
```

add BVector4i32 components.

### `blaze_vector4i32_add_checked`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_vector4i32_add_checked(BVector4i32 a, BVector4i32 b, BVector4i32 *out_sum);
```

add two BVector4i32 values when every component's sum fits.

**Params:**

- `out_sum` out; written only on TRUE

**Returns:** FALSE when a component's sum does not fit.

**Errors:** a NULL out_sum is a programmer error (asserts).

### `blaze_vector4i32_add_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector4i32 blaze_vector4i32_add_scalar(BVector4i32 a, int32 b);
```

add BVector4i32 components by a scalar.

### `blaze_vector4i32_subtract`

```c
static NEXUS_MAYBE_UNUSED BVector4i32 blaze_vector4i32_subtract(BVector4i32 a, BVector4i32 b);
```

subtract BVector4i32 components.

### `blaze_vector4i32_subtract_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector4i32 blaze_vector4i32_subtract_scalar(BVector4i32 a, int32 b);
```

subtract BVector4i32 components by a scalar.

### `blaze_vector4i32_multiply`

```c
static NEXUS_MAYBE_UNUSED BVector4i32 blaze_vector4i32_multiply(BVector4i32 a, BVector4i32 b);
```

multiply BVector4i32 components.

### `blaze_vector4i32_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector4i32 blaze_vector4i32_multiply_scalar(BVector4i32 a, int32 b);
```

multiply BVector4i32 components by a scalar.

### `blaze_vector4i32_divide`

```c
static NEXUS_MAYBE_UNUSED BVector4i32 blaze_vector4i32_divide(BVector4i32 a, BVector4i32 b);
```

divide BVector4i32 components.

**Errors:** zero divisors and signed MIN / -1 assert.

### `blaze_vector4i32_divide_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector4i32 blaze_vector4i32_divide_scalar(BVector4i32 a, int32 b);
```

divide BVector4i32 components by a scalar.

**Errors:** zero divisors and signed MIN / -1 assert.

### `blaze_vector4i32_dot`

```c
static NEXUS_MAYBE_UNUSED int32 blaze_vector4i32_dot(BVector4i32 a, BVector4i32 b);
```

compute the dot product of BVector4i32 values.

### `blaze_vector4i32_magnitude`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_vector4i32_magnitude(BVector4i32 vector);
```

compute the Euclidean length of BVector4i32.

### `blaze_vector4i32_magnitude_squared`

```c
static NEXUS_MAYBE_UNUSED int32 blaze_vector4i32_magnitude_squared(BVector4i32 vector);
```

compute the squared length of BVector4i32.

### `blaze_vector4i32_distance`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_vector4i32_distance(BVector4i32 a, BVector4i32 b);
```

compute the Euclidean distance between BVector4i32 values.

### `blaze_vector4i64_make`

```c
static NEXUS_MAYBE_UNUSED BVector4i64 blaze_vector4i64_make(int64 x, int64 y, int64 z, int64 w);
```

construct a BVector4i64.

### `blaze_vector4i64_add`

```c
static NEXUS_MAYBE_UNUSED BVector4i64 blaze_vector4i64_add(BVector4i64 a, BVector4i64 b);
```

add BVector4i64 components.

### `blaze_vector4i64_add_checked`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_vector4i64_add_checked(BVector4i64 a, BVector4i64 b, BVector4i64 *out_sum);
```

add two BVector4i64 values when every component's sum fits.

**Params:**

- `out_sum` out; written only on TRUE

**Returns:** FALSE when a component's sum does not fit.

**Errors:** a NULL out_sum is a programmer error (asserts).

### `blaze_vector4i64_add_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector4i64 blaze_vector4i64_add_scalar(BVector4i64 a, int64 b);
```

add BVector4i64 components by a scalar.

### `blaze_vector4i64_subtract`

```c
static NEXUS_MAYBE_UNUSED BVector4i64 blaze_vector4i64_subtract(BVector4i64 a, BVector4i64 b);
```

subtract BVector4i64 components.

### `blaze_vector4i64_subtract_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector4i64 blaze_vector4i64_subtract_scalar(BVector4i64 a, int64 b);
```

subtract BVector4i64 components by a scalar.

### `blaze_vector4i64_multiply`

```c
static NEXUS_MAYBE_UNUSED BVector4i64 blaze_vector4i64_multiply(BVector4i64 a, BVector4i64 b);
```

multiply BVector4i64 components.

### `blaze_vector4i64_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector4i64 blaze_vector4i64_multiply_scalar(BVector4i64 a, int64 b);
```

multiply BVector4i64 components by a scalar.

### `blaze_vector4i64_divide`

```c
static NEXUS_MAYBE_UNUSED BVector4i64 blaze_vector4i64_divide(BVector4i64 a, BVector4i64 b);
```

divide BVector4i64 components.

**Errors:** zero divisors and signed MIN / -1 assert.

### `blaze_vector4i64_divide_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector4i64 blaze_vector4i64_divide_scalar(BVector4i64 a, int64 b);
```

divide BVector4i64 components by a scalar.

**Errors:** zero divisors and signed MIN / -1 assert.

### `blaze_vector4i64_dot`

```c
static NEXUS_MAYBE_UNUSED int64 blaze_vector4i64_dot(BVector4i64 a, BVector4i64 b);
```

compute the dot product of BVector4i64 values.

### `blaze_vector4i64_magnitude`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_vector4i64_magnitude(BVector4i64 vector);
```

compute the Euclidean length of BVector4i64.

### `blaze_vector4i64_magnitude_squared`

```c
static NEXUS_MAYBE_UNUSED int64 blaze_vector4i64_magnitude_squared(BVector4i64 vector);
```

compute the squared length of BVector4i64.

### `blaze_vector4i64_distance`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_vector4i64_distance(BVector4i64 a, BVector4i64 b);
```

compute the Euclidean distance between BVector4i64 values.

### `blaze_vector4u8_make`

```c
static NEXUS_MAYBE_UNUSED BVector4u8 blaze_vector4u8_make(uint8 x, uint8 y, uint8 z, uint8 w);
```

construct a BVector4u8.

### `blaze_vector4u8_add`

```c
static NEXUS_MAYBE_UNUSED BVector4u8 blaze_vector4u8_add(BVector4u8 a, BVector4u8 b);
```

add BVector4u8 components.

### `blaze_vector4u8_add_checked`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_vector4u8_add_checked(BVector4u8 a, BVector4u8 b, BVector4u8 *out_sum);
```

add two BVector4u8 values when every component's sum fits.

**Params:**

- `out_sum` out; written only on TRUE

**Returns:** FALSE when a component's sum does not fit.

**Errors:** a NULL out_sum is a programmer error (asserts).

### `blaze_vector4u8_add_signed_checked`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_vector4u8_add_signed_checked(BVector4u8 value, BVector4i8 offset, BVector4u8 *out_sum);
```

add a BVector4i8 offset to a BVector4u8 value when every component's result fits.

**Params:**

- `out_sum` out; written only on TRUE

**Returns:** FALSE when a component's result would be below 0 or above the largest uint8.

**Errors:** a NULL out_sum is a programmer error (asserts).

### `blaze_vector4u8_add_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector4u8 blaze_vector4u8_add_scalar(BVector4u8 a, uint8 b);
```

add BVector4u8 components by a scalar.

### `blaze_vector4u8_subtract`

```c
static NEXUS_MAYBE_UNUSED BVector4u8 blaze_vector4u8_subtract(BVector4u8 a, BVector4u8 b);
```

subtract BVector4u8 components.

### `blaze_vector4u8_subtract_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector4u8 blaze_vector4u8_subtract_scalar(BVector4u8 a, uint8 b);
```

subtract BVector4u8 components by a scalar.

### `blaze_vector4u8_multiply`

```c
static NEXUS_MAYBE_UNUSED BVector4u8 blaze_vector4u8_multiply(BVector4u8 a, BVector4u8 b);
```

multiply BVector4u8 components.

### `blaze_vector4u8_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector4u8 blaze_vector4u8_multiply_scalar(BVector4u8 a, uint8 b);
```

multiply BVector4u8 components by a scalar.

### `blaze_vector4u8_divide`

```c
static NEXUS_MAYBE_UNUSED BVector4u8 blaze_vector4u8_divide(BVector4u8 a, BVector4u8 b);
```

divide BVector4u8 components.

**Errors:** zero divisors and signed MIN / -1 assert.

### `blaze_vector4u8_divide_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector4u8 blaze_vector4u8_divide_scalar(BVector4u8 a, uint8 b);
```

divide BVector4u8 components by a scalar.

**Errors:** zero divisors and signed MIN / -1 assert.

### `blaze_vector4u8_dot`

```c
static NEXUS_MAYBE_UNUSED uint8 blaze_vector4u8_dot(BVector4u8 a, BVector4u8 b);
```

compute the dot product of BVector4u8 values.

### `blaze_vector4u8_magnitude`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_vector4u8_magnitude(BVector4u8 vector);
```

compute the Euclidean length of BVector4u8.

### `blaze_vector4u8_magnitude_squared`

```c
static NEXUS_MAYBE_UNUSED uint8 blaze_vector4u8_magnitude_squared(BVector4u8 vector);
```

compute the squared length of BVector4u8.

### `blaze_vector4u8_distance`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_vector4u8_distance(BVector4u8 a, BVector4u8 b);
```

compute the Euclidean distance between BVector4u8 values.

### `blaze_vector4u16_make`

```c
static NEXUS_MAYBE_UNUSED BVector4u16 blaze_vector4u16_make(uint16 x, uint16 y, uint16 z, uint16 w);
```

construct a BVector4u16.

### `blaze_vector4u16_add`

```c
static NEXUS_MAYBE_UNUSED BVector4u16 blaze_vector4u16_add(BVector4u16 a, BVector4u16 b);
```

add BVector4u16 components.

### `blaze_vector4u16_add_checked`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_vector4u16_add_checked(BVector4u16 a, BVector4u16 b, BVector4u16 *out_sum);
```

add two BVector4u16 values when every component's sum fits.

**Params:**

- `out_sum` out; written only on TRUE

**Returns:** FALSE when a component's sum does not fit.

**Errors:** a NULL out_sum is a programmer error (asserts).

### `blaze_vector4u16_add_signed_checked`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_vector4u16_add_signed_checked(BVector4u16 value, BVector4i16 offset, BVector4u16 *out_sum);
```

add a BVector4i16 offset to a BVector4u16 value when every component's result fits.

**Params:**

- `out_sum` out; written only on TRUE

**Returns:** FALSE when a component's result would be below 0 or above the largest uint16.

**Errors:** a NULL out_sum is a programmer error (asserts).

### `blaze_vector4u16_add_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector4u16 blaze_vector4u16_add_scalar(BVector4u16 a, uint16 b);
```

add BVector4u16 components by a scalar.

### `blaze_vector4u16_subtract`

```c
static NEXUS_MAYBE_UNUSED BVector4u16 blaze_vector4u16_subtract(BVector4u16 a, BVector4u16 b);
```

subtract BVector4u16 components.

### `blaze_vector4u16_subtract_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector4u16 blaze_vector4u16_subtract_scalar(BVector4u16 a, uint16 b);
```

subtract BVector4u16 components by a scalar.

### `blaze_vector4u16_multiply`

```c
static NEXUS_MAYBE_UNUSED BVector4u16 blaze_vector4u16_multiply(BVector4u16 a, BVector4u16 b);
```

multiply BVector4u16 components.

### `blaze_vector4u16_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector4u16 blaze_vector4u16_multiply_scalar(BVector4u16 a, uint16 b);
```

multiply BVector4u16 components by a scalar.

### `blaze_vector4u16_divide`

```c
static NEXUS_MAYBE_UNUSED BVector4u16 blaze_vector4u16_divide(BVector4u16 a, BVector4u16 b);
```

divide BVector4u16 components.

**Errors:** zero divisors and signed MIN / -1 assert.

### `blaze_vector4u16_divide_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector4u16 blaze_vector4u16_divide_scalar(BVector4u16 a, uint16 b);
```

divide BVector4u16 components by a scalar.

**Errors:** zero divisors and signed MIN / -1 assert.

### `blaze_vector4u16_dot`

```c
static NEXUS_MAYBE_UNUSED uint16 blaze_vector4u16_dot(BVector4u16 a, BVector4u16 b);
```

compute the dot product of BVector4u16 values.

### `blaze_vector4u16_magnitude`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_vector4u16_magnitude(BVector4u16 vector);
```

compute the Euclidean length of BVector4u16.

### `blaze_vector4u16_magnitude_squared`

```c
static NEXUS_MAYBE_UNUSED uint16 blaze_vector4u16_magnitude_squared(BVector4u16 vector);
```

compute the squared length of BVector4u16.

### `blaze_vector4u16_distance`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_vector4u16_distance(BVector4u16 a, BVector4u16 b);
```

compute the Euclidean distance between BVector4u16 values.

### `blaze_vector4u32_make`

```c
static NEXUS_MAYBE_UNUSED BVector4u32 blaze_vector4u32_make(uint32 x, uint32 y, uint32 z, uint32 w);
```

construct a BVector4u32.

### `blaze_vector4u32_add`

```c
static NEXUS_MAYBE_UNUSED BVector4u32 blaze_vector4u32_add(BVector4u32 a, BVector4u32 b);
```

add BVector4u32 components.

### `blaze_vector4u32_add_checked`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_vector4u32_add_checked(BVector4u32 a, BVector4u32 b, BVector4u32 *out_sum);
```

add two BVector4u32 values when every component's sum fits.

**Params:**

- `out_sum` out; written only on TRUE

**Returns:** FALSE when a component's sum does not fit.

**Errors:** a NULL out_sum is a programmer error (asserts).

### `blaze_vector4u32_add_signed_checked`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_vector4u32_add_signed_checked(BVector4u32 value, BVector4i32 offset, BVector4u32 *out_sum);
```

add a BVector4i32 offset to a BVector4u32 value when every component's result fits.

**Params:**

- `out_sum` out; written only on TRUE

**Returns:** FALSE when a component's result would be below 0 or above the largest uint32.

**Errors:** a NULL out_sum is a programmer error (asserts).

### `blaze_vector4u32_add_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector4u32 blaze_vector4u32_add_scalar(BVector4u32 a, uint32 b);
```

add BVector4u32 components by a scalar.

### `blaze_vector4u32_subtract`

```c
static NEXUS_MAYBE_UNUSED BVector4u32 blaze_vector4u32_subtract(BVector4u32 a, BVector4u32 b);
```

subtract BVector4u32 components.

### `blaze_vector4u32_subtract_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector4u32 blaze_vector4u32_subtract_scalar(BVector4u32 a, uint32 b);
```

subtract BVector4u32 components by a scalar.

### `blaze_vector4u32_multiply`

```c
static NEXUS_MAYBE_UNUSED BVector4u32 blaze_vector4u32_multiply(BVector4u32 a, BVector4u32 b);
```

multiply BVector4u32 components.

### `blaze_vector4u32_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector4u32 blaze_vector4u32_multiply_scalar(BVector4u32 a, uint32 b);
```

multiply BVector4u32 components by a scalar.

### `blaze_vector4u32_divide`

```c
static NEXUS_MAYBE_UNUSED BVector4u32 blaze_vector4u32_divide(BVector4u32 a, BVector4u32 b);
```

divide BVector4u32 components.

**Errors:** zero divisors and signed MIN / -1 assert.

### `blaze_vector4u32_divide_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector4u32 blaze_vector4u32_divide_scalar(BVector4u32 a, uint32 b);
```

divide BVector4u32 components by a scalar.

**Errors:** zero divisors and signed MIN / -1 assert.

### `blaze_vector4u32_dot`

```c
static NEXUS_MAYBE_UNUSED uint32 blaze_vector4u32_dot(BVector4u32 a, BVector4u32 b);
```

compute the dot product of BVector4u32 values.

### `blaze_vector4u32_magnitude`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_vector4u32_magnitude(BVector4u32 vector);
```

compute the Euclidean length of BVector4u32.

### `blaze_vector4u32_magnitude_squared`

```c
static NEXUS_MAYBE_UNUSED uint32 blaze_vector4u32_magnitude_squared(BVector4u32 vector);
```

compute the squared length of BVector4u32.

### `blaze_vector4u32_distance`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_vector4u32_distance(BVector4u32 a, BVector4u32 b);
```

compute the Euclidean distance between BVector4u32 values.

### `blaze_vector4u64_make`

```c
static NEXUS_MAYBE_UNUSED BVector4u64 blaze_vector4u64_make(uint64 x, uint64 y, uint64 z, uint64 w);
```

construct a BVector4u64.

### `blaze_vector4u64_add`

```c
static NEXUS_MAYBE_UNUSED BVector4u64 blaze_vector4u64_add(BVector4u64 a, BVector4u64 b);
```

add BVector4u64 components.

### `blaze_vector4u64_add_checked`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_vector4u64_add_checked(BVector4u64 a, BVector4u64 b, BVector4u64 *out_sum);
```

add two BVector4u64 values when every component's sum fits.

**Params:**

- `out_sum` out; written only on TRUE

**Returns:** FALSE when a component's sum does not fit.

**Errors:** a NULL out_sum is a programmer error (asserts).

### `blaze_vector4u64_add_signed_checked`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_vector4u64_add_signed_checked(BVector4u64 value, BVector4i64 offset, BVector4u64 *out_sum);
```

add a BVector4i64 offset to a BVector4u64 value when every component's result fits.

**Params:**

- `out_sum` out; written only on TRUE

**Returns:** FALSE when a component's result would be below 0 or above the largest uint64.

**Errors:** a NULL out_sum is a programmer error (asserts).

### `blaze_vector4u64_add_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector4u64 blaze_vector4u64_add_scalar(BVector4u64 a, uint64 b);
```

add BVector4u64 components by a scalar.

### `blaze_vector4u64_subtract`

```c
static NEXUS_MAYBE_UNUSED BVector4u64 blaze_vector4u64_subtract(BVector4u64 a, BVector4u64 b);
```

subtract BVector4u64 components.

### `blaze_vector4u64_subtract_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector4u64 blaze_vector4u64_subtract_scalar(BVector4u64 a, uint64 b);
```

subtract BVector4u64 components by a scalar.

### `blaze_vector4u64_multiply`

```c
static NEXUS_MAYBE_UNUSED BVector4u64 blaze_vector4u64_multiply(BVector4u64 a, BVector4u64 b);
```

multiply BVector4u64 components.

### `blaze_vector4u64_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector4u64 blaze_vector4u64_multiply_scalar(BVector4u64 a, uint64 b);
```

multiply BVector4u64 components by a scalar.

### `blaze_vector4u64_divide`

```c
static NEXUS_MAYBE_UNUSED BVector4u64 blaze_vector4u64_divide(BVector4u64 a, BVector4u64 b);
```

divide BVector4u64 components.

**Errors:** zero divisors and signed MIN / -1 assert.

### `blaze_vector4u64_divide_scalar`

```c
static NEXUS_MAYBE_UNUSED BVector4u64 blaze_vector4u64_divide_scalar(BVector4u64 a, uint64 b);
```

divide BVector4u64 components by a scalar.

**Errors:** zero divisors and signed MIN / -1 assert.

### `blaze_vector4u64_dot`

```c
static NEXUS_MAYBE_UNUSED uint64 blaze_vector4u64_dot(BVector4u64 a, BVector4u64 b);
```

compute the dot product of BVector4u64 values.

### `blaze_vector4u64_magnitude`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_vector4u64_magnitude(BVector4u64 vector);
```

compute the Euclidean length of BVector4u64.

### `blaze_vector4u64_magnitude_squared`

```c
static NEXUS_MAYBE_UNUSED uint64 blaze_vector4u64_magnitude_squared(BVector4u64 vector);
```

compute the squared length of BVector4u64.

### `blaze_vector4u64_distance`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_vector4u64_distance(BVector4u64 a, BVector4u64 b);
```

compute the Euclidean distance between BVector4u64 values.

### `blaze_vector2f_negate`

```c
static NEXUS_MAYBE_UNUSED BVector2f blaze_vector2f_negate(BVector2f vector);
```

negate BVector2f components.

### `blaze_vector2f_min`

```c
static NEXUS_MAYBE_UNUSED BVector2f blaze_vector2f_min(BVector2f a, BVector2f b);
```

take the componentwise min of BVector2f values.

### `blaze_vector2f_max`

```c
static NEXUS_MAYBE_UNUSED BVector2f blaze_vector2f_max(BVector2f a, BVector2f b);
```

take the componentwise max of BVector2f values.

### `blaze_vector2f_clamp`

```c
static NEXUS_MAYBE_UNUSED BVector2f blaze_vector2f_clamp(BVector2f vector, BVector2f minimum, BVector2f maximum);
```

clamp BVector2f components to their bounds.

**Errors:** a reversed component bound asserts as in scalar clamp.

### `blaze_vector2f_reflect`

```c
static NEXUS_MAYBE_UNUSED BVector2f blaze_vector2f_reflect(BVector2f vector, BVector2f unit_normal);
```

reflect BVector2f about a unit normal.

### `blaze_vector2f32_negate`

```c
static NEXUS_MAYBE_UNUSED BVector2f32 blaze_vector2f32_negate(BVector2f32 vector);
```

negate BVector2f32 components.

### `blaze_vector2f32_min`

```c
static NEXUS_MAYBE_UNUSED BVector2f32 blaze_vector2f32_min(BVector2f32 a, BVector2f32 b);
```

take the componentwise min of BVector2f32 values.

### `blaze_vector2f32_max`

```c
static NEXUS_MAYBE_UNUSED BVector2f32 blaze_vector2f32_max(BVector2f32 a, BVector2f32 b);
```

take the componentwise max of BVector2f32 values.

### `blaze_vector2f32_clamp`

```c
static NEXUS_MAYBE_UNUSED BVector2f32 blaze_vector2f32_clamp(BVector2f32 vector, BVector2f32 minimum, BVector2f32 maximum);
```

clamp BVector2f32 components to their bounds.

**Errors:** a reversed component bound asserts as in scalar clamp.

### `blaze_vector2f32_reflect`

```c
static NEXUS_MAYBE_UNUSED BVector2f32 blaze_vector2f32_reflect(BVector2f32 vector, BVector2f32 unit_normal);
```

reflect BVector2f32 about a unit normal.

### `blaze_vector2f64_negate`

```c
static NEXUS_MAYBE_UNUSED BVector2f64 blaze_vector2f64_negate(BVector2f64 vector);
```

negate BVector2f64 components.

### `blaze_vector2f64_min`

```c
static NEXUS_MAYBE_UNUSED BVector2f64 blaze_vector2f64_min(BVector2f64 a, BVector2f64 b);
```

take the componentwise min of BVector2f64 values.

### `blaze_vector2f64_max`

```c
static NEXUS_MAYBE_UNUSED BVector2f64 blaze_vector2f64_max(BVector2f64 a, BVector2f64 b);
```

take the componentwise max of BVector2f64 values.

### `blaze_vector2f64_clamp`

```c
static NEXUS_MAYBE_UNUSED BVector2f64 blaze_vector2f64_clamp(BVector2f64 vector, BVector2f64 minimum, BVector2f64 maximum);
```

clamp BVector2f64 components to their bounds.

**Errors:** a reversed component bound asserts as in scalar clamp.

### `blaze_vector2f64_reflect`

```c
static NEXUS_MAYBE_UNUSED BVector2f64 blaze_vector2f64_reflect(BVector2f64 vector, BVector2f64 unit_normal);
```

reflect BVector2f64 about a unit normal.

### `blaze_vector2i8_negate`

```c
static NEXUS_MAYBE_UNUSED BVector2i8 blaze_vector2i8_negate(BVector2i8 vector);
```

negate BVector2i8 components.

**Errors:** a signed minimum component asserts.

### `blaze_vector2i8_min`

```c
static NEXUS_MAYBE_UNUSED BVector2i8 blaze_vector2i8_min(BVector2i8 a, BVector2i8 b);
```

take the componentwise min of BVector2i8 values.

### `blaze_vector2i8_max`

```c
static NEXUS_MAYBE_UNUSED BVector2i8 blaze_vector2i8_max(BVector2i8 a, BVector2i8 b);
```

take the componentwise max of BVector2i8 values.

### `blaze_vector2i8_clamp`

```c
static NEXUS_MAYBE_UNUSED BVector2i8 blaze_vector2i8_clamp(BVector2i8 vector, BVector2i8 minimum, BVector2i8 maximum);
```

clamp BVector2i8 components to their bounds.

**Errors:** a reversed component bound asserts as in scalar clamp.

### `blaze_vector2i8_lerp`

```c
static NEXUS_MAYBE_UNUSED BVector2f64 blaze_vector2i8_lerp(BVector2i8 a, BVector2i8 b, real64 weight);
```

interpolate integer BVector2i8 components into real64.

64-bit endpoints may round when converted to real64.

**Errors:** non-finite weight asserts as in scalar lerp.

### `blaze_vector2i16_negate`

```c
static NEXUS_MAYBE_UNUSED BVector2i16 blaze_vector2i16_negate(BVector2i16 vector);
```

negate BVector2i16 components.

**Errors:** a signed minimum component asserts.

### `blaze_vector2i16_min`

```c
static NEXUS_MAYBE_UNUSED BVector2i16 blaze_vector2i16_min(BVector2i16 a, BVector2i16 b);
```

take the componentwise min of BVector2i16 values.

### `blaze_vector2i16_max`

```c
static NEXUS_MAYBE_UNUSED BVector2i16 blaze_vector2i16_max(BVector2i16 a, BVector2i16 b);
```

take the componentwise max of BVector2i16 values.

### `blaze_vector2i16_clamp`

```c
static NEXUS_MAYBE_UNUSED BVector2i16 blaze_vector2i16_clamp(BVector2i16 vector, BVector2i16 minimum, BVector2i16 maximum);
```

clamp BVector2i16 components to their bounds.

**Errors:** a reversed component bound asserts as in scalar clamp.

### `blaze_vector2i16_lerp`

```c
static NEXUS_MAYBE_UNUSED BVector2f64 blaze_vector2i16_lerp(BVector2i16 a, BVector2i16 b, real64 weight);
```

interpolate integer BVector2i16 components into real64.

64-bit endpoints may round when converted to real64.

**Errors:** non-finite weight asserts as in scalar lerp.

### `blaze_vector2i32_negate`

```c
static NEXUS_MAYBE_UNUSED BVector2i32 blaze_vector2i32_negate(BVector2i32 vector);
```

negate BVector2i32 components.

**Errors:** a signed minimum component asserts.

### `blaze_vector2i32_min`

```c
static NEXUS_MAYBE_UNUSED BVector2i32 blaze_vector2i32_min(BVector2i32 a, BVector2i32 b);
```

take the componentwise min of BVector2i32 values.

### `blaze_vector2i32_max`

```c
static NEXUS_MAYBE_UNUSED BVector2i32 blaze_vector2i32_max(BVector2i32 a, BVector2i32 b);
```

take the componentwise max of BVector2i32 values.

### `blaze_vector2i32_clamp`

```c
static NEXUS_MAYBE_UNUSED BVector2i32 blaze_vector2i32_clamp(BVector2i32 vector, BVector2i32 minimum, BVector2i32 maximum);
```

clamp BVector2i32 components to their bounds.

**Errors:** a reversed component bound asserts as in scalar clamp.

### `blaze_vector2i32_lerp`

```c
static NEXUS_MAYBE_UNUSED BVector2f64 blaze_vector2i32_lerp(BVector2i32 a, BVector2i32 b, real64 weight);
```

interpolate integer BVector2i32 components into real64.

64-bit endpoints may round when converted to real64.

**Errors:** non-finite weight asserts as in scalar lerp.

### `blaze_vector2i64_negate`

```c
static NEXUS_MAYBE_UNUSED BVector2i64 blaze_vector2i64_negate(BVector2i64 vector);
```

negate BVector2i64 components.

**Errors:** a signed minimum component asserts.

### `blaze_vector2i64_min`

```c
static NEXUS_MAYBE_UNUSED BVector2i64 blaze_vector2i64_min(BVector2i64 a, BVector2i64 b);
```

take the componentwise min of BVector2i64 values.

### `blaze_vector2i64_max`

```c
static NEXUS_MAYBE_UNUSED BVector2i64 blaze_vector2i64_max(BVector2i64 a, BVector2i64 b);
```

take the componentwise max of BVector2i64 values.

### `blaze_vector2i64_clamp`

```c
static NEXUS_MAYBE_UNUSED BVector2i64 blaze_vector2i64_clamp(BVector2i64 vector, BVector2i64 minimum, BVector2i64 maximum);
```

clamp BVector2i64 components to their bounds.

**Errors:** a reversed component bound asserts as in scalar clamp.

### `blaze_vector2i64_lerp`

```c
static NEXUS_MAYBE_UNUSED BVector2f64 blaze_vector2i64_lerp(BVector2i64 a, BVector2i64 b, real64 weight);
```

interpolate integer BVector2i64 components into real64.

64-bit endpoints may round when converted to real64.

**Errors:** non-finite weight asserts as in scalar lerp.

### `blaze_vector2u8_min`

```c
static NEXUS_MAYBE_UNUSED BVector2u8 blaze_vector2u8_min(BVector2u8 a, BVector2u8 b);
```

take the componentwise min of BVector2u8 values.

### `blaze_vector2u8_max`

```c
static NEXUS_MAYBE_UNUSED BVector2u8 blaze_vector2u8_max(BVector2u8 a, BVector2u8 b);
```

take the componentwise max of BVector2u8 values.

### `blaze_vector2u8_clamp`

```c
static NEXUS_MAYBE_UNUSED BVector2u8 blaze_vector2u8_clamp(BVector2u8 vector, BVector2u8 minimum, BVector2u8 maximum);
```

clamp BVector2u8 components to their bounds.

**Errors:** a reversed component bound asserts as in scalar clamp.

### `blaze_vector2u8_lerp`

```c
static NEXUS_MAYBE_UNUSED BVector2f64 blaze_vector2u8_lerp(BVector2u8 a, BVector2u8 b, real64 weight);
```

interpolate integer BVector2u8 components into real64.

64-bit endpoints may round when converted to real64.

**Errors:** non-finite weight asserts as in scalar lerp.

### `blaze_vector2u16_min`

```c
static NEXUS_MAYBE_UNUSED BVector2u16 blaze_vector2u16_min(BVector2u16 a, BVector2u16 b);
```

take the componentwise min of BVector2u16 values.

### `blaze_vector2u16_max`

```c
static NEXUS_MAYBE_UNUSED BVector2u16 blaze_vector2u16_max(BVector2u16 a, BVector2u16 b);
```

take the componentwise max of BVector2u16 values.

### `blaze_vector2u16_clamp`

```c
static NEXUS_MAYBE_UNUSED BVector2u16 blaze_vector2u16_clamp(BVector2u16 vector, BVector2u16 minimum, BVector2u16 maximum);
```

clamp BVector2u16 components to their bounds.

**Errors:** a reversed component bound asserts as in scalar clamp.

### `blaze_vector2u16_lerp`

```c
static NEXUS_MAYBE_UNUSED BVector2f64 blaze_vector2u16_lerp(BVector2u16 a, BVector2u16 b, real64 weight);
```

interpolate integer BVector2u16 components into real64.

64-bit endpoints may round when converted to real64.

**Errors:** non-finite weight asserts as in scalar lerp.

### `blaze_vector2u32_min`

```c
static NEXUS_MAYBE_UNUSED BVector2u32 blaze_vector2u32_min(BVector2u32 a, BVector2u32 b);
```

take the componentwise min of BVector2u32 values.

### `blaze_vector2u32_max`

```c
static NEXUS_MAYBE_UNUSED BVector2u32 blaze_vector2u32_max(BVector2u32 a, BVector2u32 b);
```

take the componentwise max of BVector2u32 values.

### `blaze_vector2u32_clamp`

```c
static NEXUS_MAYBE_UNUSED BVector2u32 blaze_vector2u32_clamp(BVector2u32 vector, BVector2u32 minimum, BVector2u32 maximum);
```

clamp BVector2u32 components to their bounds.

**Errors:** a reversed component bound asserts as in scalar clamp.

### `blaze_vector2u32_lerp`

```c
static NEXUS_MAYBE_UNUSED BVector2f64 blaze_vector2u32_lerp(BVector2u32 a, BVector2u32 b, real64 weight);
```

interpolate integer BVector2u32 components into real64.

64-bit endpoints may round when converted to real64.

**Errors:** non-finite weight asserts as in scalar lerp.

### `blaze_vector2u64_min`

```c
static NEXUS_MAYBE_UNUSED BVector2u64 blaze_vector2u64_min(BVector2u64 a, BVector2u64 b);
```

take the componentwise min of BVector2u64 values.

### `blaze_vector2u64_max`

```c
static NEXUS_MAYBE_UNUSED BVector2u64 blaze_vector2u64_max(BVector2u64 a, BVector2u64 b);
```

take the componentwise max of BVector2u64 values.

### `blaze_vector2u64_clamp`

```c
static NEXUS_MAYBE_UNUSED BVector2u64 blaze_vector2u64_clamp(BVector2u64 vector, BVector2u64 minimum, BVector2u64 maximum);
```

clamp BVector2u64 components to their bounds.

**Errors:** a reversed component bound asserts as in scalar clamp.

### `blaze_vector2u64_lerp`

```c
static NEXUS_MAYBE_UNUSED BVector2f64 blaze_vector2u64_lerp(BVector2u64 a, BVector2u64 b, real64 weight);
```

interpolate integer BVector2u64 components into real64.

64-bit endpoints may round when converted to real64.

**Errors:** non-finite weight asserts as in scalar lerp.

### `blaze_vector3f_negate`

```c
static NEXUS_MAYBE_UNUSED BVector3f blaze_vector3f_negate(BVector3f vector);
```

negate BVector3f components.

### `blaze_vector3f_min`

```c
static NEXUS_MAYBE_UNUSED BVector3f blaze_vector3f_min(BVector3f a, BVector3f b);
```

take the componentwise min of BVector3f values.

### `blaze_vector3f_max`

```c
static NEXUS_MAYBE_UNUSED BVector3f blaze_vector3f_max(BVector3f a, BVector3f b);
```

take the componentwise max of BVector3f values.

### `blaze_vector3f_clamp`

```c
static NEXUS_MAYBE_UNUSED BVector3f blaze_vector3f_clamp(BVector3f vector, BVector3f minimum, BVector3f maximum);
```

clamp BVector3f components to their bounds.

**Errors:** a reversed component bound asserts as in scalar clamp.

### `blaze_vector3f_reflect`

```c
static NEXUS_MAYBE_UNUSED BVector3f blaze_vector3f_reflect(BVector3f vector, BVector3f unit_normal);
```

reflect BVector3f about a unit normal.

### `blaze_vector3f32_negate`

```c
static NEXUS_MAYBE_UNUSED BVector3f32 blaze_vector3f32_negate(BVector3f32 vector);
```

negate BVector3f32 components.

### `blaze_vector3f32_min`

```c
static NEXUS_MAYBE_UNUSED BVector3f32 blaze_vector3f32_min(BVector3f32 a, BVector3f32 b);
```

take the componentwise min of BVector3f32 values.

### `blaze_vector3f32_max`

```c
static NEXUS_MAYBE_UNUSED BVector3f32 blaze_vector3f32_max(BVector3f32 a, BVector3f32 b);
```

take the componentwise max of BVector3f32 values.

### `blaze_vector3f32_clamp`

```c
static NEXUS_MAYBE_UNUSED BVector3f32 blaze_vector3f32_clamp(BVector3f32 vector, BVector3f32 minimum, BVector3f32 maximum);
```

clamp BVector3f32 components to their bounds.

**Errors:** a reversed component bound asserts as in scalar clamp.

### `blaze_vector3f32_reflect`

```c
static NEXUS_MAYBE_UNUSED BVector3f32 blaze_vector3f32_reflect(BVector3f32 vector, BVector3f32 unit_normal);
```

reflect BVector3f32 about a unit normal.

### `blaze_vector3f64_negate`

```c
static NEXUS_MAYBE_UNUSED BVector3f64 blaze_vector3f64_negate(BVector3f64 vector);
```

negate BVector3f64 components.

### `blaze_vector3f64_min`

```c
static NEXUS_MAYBE_UNUSED BVector3f64 blaze_vector3f64_min(BVector3f64 a, BVector3f64 b);
```

take the componentwise min of BVector3f64 values.

### `blaze_vector3f64_max`

```c
static NEXUS_MAYBE_UNUSED BVector3f64 blaze_vector3f64_max(BVector3f64 a, BVector3f64 b);
```

take the componentwise max of BVector3f64 values.

### `blaze_vector3f64_clamp`

```c
static NEXUS_MAYBE_UNUSED BVector3f64 blaze_vector3f64_clamp(BVector3f64 vector, BVector3f64 minimum, BVector3f64 maximum);
```

clamp BVector3f64 components to their bounds.

**Errors:** a reversed component bound asserts as in scalar clamp.

### `blaze_vector3f64_reflect`

```c
static NEXUS_MAYBE_UNUSED BVector3f64 blaze_vector3f64_reflect(BVector3f64 vector, BVector3f64 unit_normal);
```

reflect BVector3f64 about a unit normal.

### `blaze_vector3i8_negate`

```c
static NEXUS_MAYBE_UNUSED BVector3i8 blaze_vector3i8_negate(BVector3i8 vector);
```

negate BVector3i8 components.

**Errors:** a signed minimum component asserts.

### `blaze_vector3i8_min`

```c
static NEXUS_MAYBE_UNUSED BVector3i8 blaze_vector3i8_min(BVector3i8 a, BVector3i8 b);
```

take the componentwise min of BVector3i8 values.

### `blaze_vector3i8_max`

```c
static NEXUS_MAYBE_UNUSED BVector3i8 blaze_vector3i8_max(BVector3i8 a, BVector3i8 b);
```

take the componentwise max of BVector3i8 values.

### `blaze_vector3i8_clamp`

```c
static NEXUS_MAYBE_UNUSED BVector3i8 blaze_vector3i8_clamp(BVector3i8 vector, BVector3i8 minimum, BVector3i8 maximum);
```

clamp BVector3i8 components to their bounds.

**Errors:** a reversed component bound asserts as in scalar clamp.

### `blaze_vector3i8_lerp`

```c
static NEXUS_MAYBE_UNUSED BVector3f64 blaze_vector3i8_lerp(BVector3i8 a, BVector3i8 b, real64 weight);
```

interpolate integer BVector3i8 components into real64.

64-bit endpoints may round when converted to real64.

**Errors:** non-finite weight asserts as in scalar lerp.

### `blaze_vector3i16_negate`

```c
static NEXUS_MAYBE_UNUSED BVector3i16 blaze_vector3i16_negate(BVector3i16 vector);
```

negate BVector3i16 components.

**Errors:** a signed minimum component asserts.

### `blaze_vector3i16_min`

```c
static NEXUS_MAYBE_UNUSED BVector3i16 blaze_vector3i16_min(BVector3i16 a, BVector3i16 b);
```

take the componentwise min of BVector3i16 values.

### `blaze_vector3i16_max`

```c
static NEXUS_MAYBE_UNUSED BVector3i16 blaze_vector3i16_max(BVector3i16 a, BVector3i16 b);
```

take the componentwise max of BVector3i16 values.

### `blaze_vector3i16_clamp`

```c
static NEXUS_MAYBE_UNUSED BVector3i16 blaze_vector3i16_clamp(BVector3i16 vector, BVector3i16 minimum, BVector3i16 maximum);
```

clamp BVector3i16 components to their bounds.

**Errors:** a reversed component bound asserts as in scalar clamp.

### `blaze_vector3i16_lerp`

```c
static NEXUS_MAYBE_UNUSED BVector3f64 blaze_vector3i16_lerp(BVector3i16 a, BVector3i16 b, real64 weight);
```

interpolate integer BVector3i16 components into real64.

64-bit endpoints may round when converted to real64.

**Errors:** non-finite weight asserts as in scalar lerp.

### `blaze_vector3i32_negate`

```c
static NEXUS_MAYBE_UNUSED BVector3i32 blaze_vector3i32_negate(BVector3i32 vector);
```

negate BVector3i32 components.

**Errors:** a signed minimum component asserts.

### `blaze_vector3i32_min`

```c
static NEXUS_MAYBE_UNUSED BVector3i32 blaze_vector3i32_min(BVector3i32 a, BVector3i32 b);
```

take the componentwise min of BVector3i32 values.

### `blaze_vector3i32_max`

```c
static NEXUS_MAYBE_UNUSED BVector3i32 blaze_vector3i32_max(BVector3i32 a, BVector3i32 b);
```

take the componentwise max of BVector3i32 values.

### `blaze_vector3i32_clamp`

```c
static NEXUS_MAYBE_UNUSED BVector3i32 blaze_vector3i32_clamp(BVector3i32 vector, BVector3i32 minimum, BVector3i32 maximum);
```

clamp BVector3i32 components to their bounds.

**Errors:** a reversed component bound asserts as in scalar clamp.

### `blaze_vector3i32_lerp`

```c
static NEXUS_MAYBE_UNUSED BVector3f64 blaze_vector3i32_lerp(BVector3i32 a, BVector3i32 b, real64 weight);
```

interpolate integer BVector3i32 components into real64.

64-bit endpoints may round when converted to real64.

**Errors:** non-finite weight asserts as in scalar lerp.

### `blaze_vector3i64_negate`

```c
static NEXUS_MAYBE_UNUSED BVector3i64 blaze_vector3i64_negate(BVector3i64 vector);
```

negate BVector3i64 components.

**Errors:** a signed minimum component asserts.

### `blaze_vector3i64_min`

```c
static NEXUS_MAYBE_UNUSED BVector3i64 blaze_vector3i64_min(BVector3i64 a, BVector3i64 b);
```

take the componentwise min of BVector3i64 values.

### `blaze_vector3i64_max`

```c
static NEXUS_MAYBE_UNUSED BVector3i64 blaze_vector3i64_max(BVector3i64 a, BVector3i64 b);
```

take the componentwise max of BVector3i64 values.

### `blaze_vector3i64_clamp`

```c
static NEXUS_MAYBE_UNUSED BVector3i64 blaze_vector3i64_clamp(BVector3i64 vector, BVector3i64 minimum, BVector3i64 maximum);
```

clamp BVector3i64 components to their bounds.

**Errors:** a reversed component bound asserts as in scalar clamp.

### `blaze_vector3i64_lerp`

```c
static NEXUS_MAYBE_UNUSED BVector3f64 blaze_vector3i64_lerp(BVector3i64 a, BVector3i64 b, real64 weight);
```

interpolate integer BVector3i64 components into real64.

64-bit endpoints may round when converted to real64.

**Errors:** non-finite weight asserts as in scalar lerp.

### `blaze_vector3u8_min`

```c
static NEXUS_MAYBE_UNUSED BVector3u8 blaze_vector3u8_min(BVector3u8 a, BVector3u8 b);
```

take the componentwise min of BVector3u8 values.

### `blaze_vector3u8_max`

```c
static NEXUS_MAYBE_UNUSED BVector3u8 blaze_vector3u8_max(BVector3u8 a, BVector3u8 b);
```

take the componentwise max of BVector3u8 values.

### `blaze_vector3u8_clamp`

```c
static NEXUS_MAYBE_UNUSED BVector3u8 blaze_vector3u8_clamp(BVector3u8 vector, BVector3u8 minimum, BVector3u8 maximum);
```

clamp BVector3u8 components to their bounds.

**Errors:** a reversed component bound asserts as in scalar clamp.

### `blaze_vector3u8_lerp`

```c
static NEXUS_MAYBE_UNUSED BVector3f64 blaze_vector3u8_lerp(BVector3u8 a, BVector3u8 b, real64 weight);
```

interpolate integer BVector3u8 components into real64.

64-bit endpoints may round when converted to real64.

**Errors:** non-finite weight asserts as in scalar lerp.

### `blaze_vector3u16_min`

```c
static NEXUS_MAYBE_UNUSED BVector3u16 blaze_vector3u16_min(BVector3u16 a, BVector3u16 b);
```

take the componentwise min of BVector3u16 values.

### `blaze_vector3u16_max`

```c
static NEXUS_MAYBE_UNUSED BVector3u16 blaze_vector3u16_max(BVector3u16 a, BVector3u16 b);
```

take the componentwise max of BVector3u16 values.

### `blaze_vector3u16_clamp`

```c
static NEXUS_MAYBE_UNUSED BVector3u16 blaze_vector3u16_clamp(BVector3u16 vector, BVector3u16 minimum, BVector3u16 maximum);
```

clamp BVector3u16 components to their bounds.

**Errors:** a reversed component bound asserts as in scalar clamp.

### `blaze_vector3u16_lerp`

```c
static NEXUS_MAYBE_UNUSED BVector3f64 blaze_vector3u16_lerp(BVector3u16 a, BVector3u16 b, real64 weight);
```

interpolate integer BVector3u16 components into real64.

64-bit endpoints may round when converted to real64.

**Errors:** non-finite weight asserts as in scalar lerp.

### `blaze_vector3u32_min`

```c
static NEXUS_MAYBE_UNUSED BVector3u32 blaze_vector3u32_min(BVector3u32 a, BVector3u32 b);
```

take the componentwise min of BVector3u32 values.

### `blaze_vector3u32_max`

```c
static NEXUS_MAYBE_UNUSED BVector3u32 blaze_vector3u32_max(BVector3u32 a, BVector3u32 b);
```

take the componentwise max of BVector3u32 values.

### `blaze_vector3u32_clamp`

```c
static NEXUS_MAYBE_UNUSED BVector3u32 blaze_vector3u32_clamp(BVector3u32 vector, BVector3u32 minimum, BVector3u32 maximum);
```

clamp BVector3u32 components to their bounds.

**Errors:** a reversed component bound asserts as in scalar clamp.

### `blaze_vector3u32_lerp`

```c
static NEXUS_MAYBE_UNUSED BVector3f64 blaze_vector3u32_lerp(BVector3u32 a, BVector3u32 b, real64 weight);
```

interpolate integer BVector3u32 components into real64.

64-bit endpoints may round when converted to real64.

**Errors:** non-finite weight asserts as in scalar lerp.

### `blaze_vector3u64_min`

```c
static NEXUS_MAYBE_UNUSED BVector3u64 blaze_vector3u64_min(BVector3u64 a, BVector3u64 b);
```

take the componentwise min of BVector3u64 values.

### `blaze_vector3u64_max`

```c
static NEXUS_MAYBE_UNUSED BVector3u64 blaze_vector3u64_max(BVector3u64 a, BVector3u64 b);
```

take the componentwise max of BVector3u64 values.

### `blaze_vector3u64_clamp`

```c
static NEXUS_MAYBE_UNUSED BVector3u64 blaze_vector3u64_clamp(BVector3u64 vector, BVector3u64 minimum, BVector3u64 maximum);
```

clamp BVector3u64 components to their bounds.

**Errors:** a reversed component bound asserts as in scalar clamp.

### `blaze_vector3u64_lerp`

```c
static NEXUS_MAYBE_UNUSED BVector3f64 blaze_vector3u64_lerp(BVector3u64 a, BVector3u64 b, real64 weight);
```

interpolate integer BVector3u64 components into real64.

64-bit endpoints may round when converted to real64.

**Errors:** non-finite weight asserts as in scalar lerp.

### `blaze_vector4f_negate`

```c
static NEXUS_MAYBE_UNUSED BVector4f blaze_vector4f_negate(BVector4f vector);
```

negate BVector4f components.

### `blaze_vector4f_min`

```c
static NEXUS_MAYBE_UNUSED BVector4f blaze_vector4f_min(BVector4f a, BVector4f b);
```

take the componentwise min of BVector4f values.

### `blaze_vector4f_max`

```c
static NEXUS_MAYBE_UNUSED BVector4f blaze_vector4f_max(BVector4f a, BVector4f b);
```

take the componentwise max of BVector4f values.

### `blaze_vector4f_clamp`

```c
static NEXUS_MAYBE_UNUSED BVector4f blaze_vector4f_clamp(BVector4f vector, BVector4f minimum, BVector4f maximum);
```

clamp BVector4f components to their bounds.

**Errors:** a reversed component bound asserts as in scalar clamp.

### `blaze_vector4f_reflect`

```c
static NEXUS_MAYBE_UNUSED BVector4f blaze_vector4f_reflect(BVector4f vector, BVector4f unit_normal);
```

reflect BVector4f about a unit normal.

### `blaze_vector4f32_negate`

```c
static NEXUS_MAYBE_UNUSED BVector4f32 blaze_vector4f32_negate(BVector4f32 vector);
```

negate BVector4f32 components.

### `blaze_vector4f32_min`

```c
static NEXUS_MAYBE_UNUSED BVector4f32 blaze_vector4f32_min(BVector4f32 a, BVector4f32 b);
```

take the componentwise min of BVector4f32 values.

### `blaze_vector4f32_max`

```c
static NEXUS_MAYBE_UNUSED BVector4f32 blaze_vector4f32_max(BVector4f32 a, BVector4f32 b);
```

take the componentwise max of BVector4f32 values.

### `blaze_vector4f32_clamp`

```c
static NEXUS_MAYBE_UNUSED BVector4f32 blaze_vector4f32_clamp(BVector4f32 vector, BVector4f32 minimum, BVector4f32 maximum);
```

clamp BVector4f32 components to their bounds.

**Errors:** a reversed component bound asserts as in scalar clamp.

### `blaze_vector4f32_reflect`

```c
static NEXUS_MAYBE_UNUSED BVector4f32 blaze_vector4f32_reflect(BVector4f32 vector, BVector4f32 unit_normal);
```

reflect BVector4f32 about a unit normal.

### `blaze_vector4f64_negate`

```c
static NEXUS_MAYBE_UNUSED BVector4f64 blaze_vector4f64_negate(BVector4f64 vector);
```

negate BVector4f64 components.

### `blaze_vector4f64_min`

```c
static NEXUS_MAYBE_UNUSED BVector4f64 blaze_vector4f64_min(BVector4f64 a, BVector4f64 b);
```

take the componentwise min of BVector4f64 values.

### `blaze_vector4f64_max`

```c
static NEXUS_MAYBE_UNUSED BVector4f64 blaze_vector4f64_max(BVector4f64 a, BVector4f64 b);
```

take the componentwise max of BVector4f64 values.

### `blaze_vector4f64_clamp`

```c
static NEXUS_MAYBE_UNUSED BVector4f64 blaze_vector4f64_clamp(BVector4f64 vector, BVector4f64 minimum, BVector4f64 maximum);
```

clamp BVector4f64 components to their bounds.

**Errors:** a reversed component bound asserts as in scalar clamp.

### `blaze_vector4f64_reflect`

```c
static NEXUS_MAYBE_UNUSED BVector4f64 blaze_vector4f64_reflect(BVector4f64 vector, BVector4f64 unit_normal);
```

reflect BVector4f64 about a unit normal.

### `blaze_vector4i8_negate`

```c
static NEXUS_MAYBE_UNUSED BVector4i8 blaze_vector4i8_negate(BVector4i8 vector);
```

negate BVector4i8 components.

**Errors:** a signed minimum component asserts.

### `blaze_vector4i8_min`

```c
static NEXUS_MAYBE_UNUSED BVector4i8 blaze_vector4i8_min(BVector4i8 a, BVector4i8 b);
```

take the componentwise min of BVector4i8 values.

### `blaze_vector4i8_max`

```c
static NEXUS_MAYBE_UNUSED BVector4i8 blaze_vector4i8_max(BVector4i8 a, BVector4i8 b);
```

take the componentwise max of BVector4i8 values.

### `blaze_vector4i8_clamp`

```c
static NEXUS_MAYBE_UNUSED BVector4i8 blaze_vector4i8_clamp(BVector4i8 vector, BVector4i8 minimum, BVector4i8 maximum);
```

clamp BVector4i8 components to their bounds.

**Errors:** a reversed component bound asserts as in scalar clamp.

### `blaze_vector4i8_lerp`

```c
static NEXUS_MAYBE_UNUSED BVector4f64 blaze_vector4i8_lerp(BVector4i8 a, BVector4i8 b, real64 weight);
```

interpolate integer BVector4i8 components into real64.

64-bit endpoints may round when converted to real64.

**Errors:** non-finite weight asserts as in scalar lerp.

### `blaze_vector4i16_negate`

```c
static NEXUS_MAYBE_UNUSED BVector4i16 blaze_vector4i16_negate(BVector4i16 vector);
```

negate BVector4i16 components.

**Errors:** a signed minimum component asserts.

### `blaze_vector4i16_min`

```c
static NEXUS_MAYBE_UNUSED BVector4i16 blaze_vector4i16_min(BVector4i16 a, BVector4i16 b);
```

take the componentwise min of BVector4i16 values.

### `blaze_vector4i16_max`

```c
static NEXUS_MAYBE_UNUSED BVector4i16 blaze_vector4i16_max(BVector4i16 a, BVector4i16 b);
```

take the componentwise max of BVector4i16 values.

### `blaze_vector4i16_clamp`

```c
static NEXUS_MAYBE_UNUSED BVector4i16 blaze_vector4i16_clamp(BVector4i16 vector, BVector4i16 minimum, BVector4i16 maximum);
```

clamp BVector4i16 components to their bounds.

**Errors:** a reversed component bound asserts as in scalar clamp.

### `blaze_vector4i16_lerp`

```c
static NEXUS_MAYBE_UNUSED BVector4f64 blaze_vector4i16_lerp(BVector4i16 a, BVector4i16 b, real64 weight);
```

interpolate integer BVector4i16 components into real64.

64-bit endpoints may round when converted to real64.

**Errors:** non-finite weight asserts as in scalar lerp.

### `blaze_vector4i32_negate`

```c
static NEXUS_MAYBE_UNUSED BVector4i32 blaze_vector4i32_negate(BVector4i32 vector);
```

negate BVector4i32 components.

**Errors:** a signed minimum component asserts.

### `blaze_vector4i32_min`

```c
static NEXUS_MAYBE_UNUSED BVector4i32 blaze_vector4i32_min(BVector4i32 a, BVector4i32 b);
```

take the componentwise min of BVector4i32 values.

### `blaze_vector4i32_max`

```c
static NEXUS_MAYBE_UNUSED BVector4i32 blaze_vector4i32_max(BVector4i32 a, BVector4i32 b);
```

take the componentwise max of BVector4i32 values.

### `blaze_vector4i32_clamp`

```c
static NEXUS_MAYBE_UNUSED BVector4i32 blaze_vector4i32_clamp(BVector4i32 vector, BVector4i32 minimum, BVector4i32 maximum);
```

clamp BVector4i32 components to their bounds.

**Errors:** a reversed component bound asserts as in scalar clamp.

### `blaze_vector4i32_lerp`

```c
static NEXUS_MAYBE_UNUSED BVector4f64 blaze_vector4i32_lerp(BVector4i32 a, BVector4i32 b, real64 weight);
```

interpolate integer BVector4i32 components into real64.

64-bit endpoints may round when converted to real64.

**Errors:** non-finite weight asserts as in scalar lerp.

### `blaze_vector4i64_negate`

```c
static NEXUS_MAYBE_UNUSED BVector4i64 blaze_vector4i64_negate(BVector4i64 vector);
```

negate BVector4i64 components.

**Errors:** a signed minimum component asserts.

### `blaze_vector4i64_min`

```c
static NEXUS_MAYBE_UNUSED BVector4i64 blaze_vector4i64_min(BVector4i64 a, BVector4i64 b);
```

take the componentwise min of BVector4i64 values.

### `blaze_vector4i64_max`

```c
static NEXUS_MAYBE_UNUSED BVector4i64 blaze_vector4i64_max(BVector4i64 a, BVector4i64 b);
```

take the componentwise max of BVector4i64 values.

### `blaze_vector4i64_clamp`

```c
static NEXUS_MAYBE_UNUSED BVector4i64 blaze_vector4i64_clamp(BVector4i64 vector, BVector4i64 minimum, BVector4i64 maximum);
```

clamp BVector4i64 components to their bounds.

**Errors:** a reversed component bound asserts as in scalar clamp.

### `blaze_vector4i64_lerp`

```c
static NEXUS_MAYBE_UNUSED BVector4f64 blaze_vector4i64_lerp(BVector4i64 a, BVector4i64 b, real64 weight);
```

interpolate integer BVector4i64 components into real64.

64-bit endpoints may round when converted to real64.

**Errors:** non-finite weight asserts as in scalar lerp.

### `blaze_vector4u8_min`

```c
static NEXUS_MAYBE_UNUSED BVector4u8 blaze_vector4u8_min(BVector4u8 a, BVector4u8 b);
```

take the componentwise min of BVector4u8 values.

### `blaze_vector4u8_max`

```c
static NEXUS_MAYBE_UNUSED BVector4u8 blaze_vector4u8_max(BVector4u8 a, BVector4u8 b);
```

take the componentwise max of BVector4u8 values.

### `blaze_vector4u8_clamp`

```c
static NEXUS_MAYBE_UNUSED BVector4u8 blaze_vector4u8_clamp(BVector4u8 vector, BVector4u8 minimum, BVector4u8 maximum);
```

clamp BVector4u8 components to their bounds.

**Errors:** a reversed component bound asserts as in scalar clamp.

### `blaze_vector4u8_lerp`

```c
static NEXUS_MAYBE_UNUSED BVector4f64 blaze_vector4u8_lerp(BVector4u8 a, BVector4u8 b, real64 weight);
```

interpolate integer BVector4u8 components into real64.

64-bit endpoints may round when converted to real64.

**Errors:** non-finite weight asserts as in scalar lerp.

### `blaze_vector4u16_min`

```c
static NEXUS_MAYBE_UNUSED BVector4u16 blaze_vector4u16_min(BVector4u16 a, BVector4u16 b);
```

take the componentwise min of BVector4u16 values.

### `blaze_vector4u16_max`

```c
static NEXUS_MAYBE_UNUSED BVector4u16 blaze_vector4u16_max(BVector4u16 a, BVector4u16 b);
```

take the componentwise max of BVector4u16 values.

### `blaze_vector4u16_clamp`

```c
static NEXUS_MAYBE_UNUSED BVector4u16 blaze_vector4u16_clamp(BVector4u16 vector, BVector4u16 minimum, BVector4u16 maximum);
```

clamp BVector4u16 components to their bounds.

**Errors:** a reversed component bound asserts as in scalar clamp.

### `blaze_vector4u16_lerp`

```c
static NEXUS_MAYBE_UNUSED BVector4f64 blaze_vector4u16_lerp(BVector4u16 a, BVector4u16 b, real64 weight);
```

interpolate integer BVector4u16 components into real64.

64-bit endpoints may round when converted to real64.

**Errors:** non-finite weight asserts as in scalar lerp.

### `blaze_vector4u32_min`

```c
static NEXUS_MAYBE_UNUSED BVector4u32 blaze_vector4u32_min(BVector4u32 a, BVector4u32 b);
```

take the componentwise min of BVector4u32 values.

### `blaze_vector4u32_max`

```c
static NEXUS_MAYBE_UNUSED BVector4u32 blaze_vector4u32_max(BVector4u32 a, BVector4u32 b);
```

take the componentwise max of BVector4u32 values.

### `blaze_vector4u32_clamp`

```c
static NEXUS_MAYBE_UNUSED BVector4u32 blaze_vector4u32_clamp(BVector4u32 vector, BVector4u32 minimum, BVector4u32 maximum);
```

clamp BVector4u32 components to their bounds.

**Errors:** a reversed component bound asserts as in scalar clamp.

### `blaze_vector4u32_lerp`

```c
static NEXUS_MAYBE_UNUSED BVector4f64 blaze_vector4u32_lerp(BVector4u32 a, BVector4u32 b, real64 weight);
```

interpolate integer BVector4u32 components into real64.

64-bit endpoints may round when converted to real64.

**Errors:** non-finite weight asserts as in scalar lerp.

### `blaze_vector4u64_min`

```c
static NEXUS_MAYBE_UNUSED BVector4u64 blaze_vector4u64_min(BVector4u64 a, BVector4u64 b);
```

take the componentwise min of BVector4u64 values.

### `blaze_vector4u64_max`

```c
static NEXUS_MAYBE_UNUSED BVector4u64 blaze_vector4u64_max(BVector4u64 a, BVector4u64 b);
```

take the componentwise max of BVector4u64 values.

### `blaze_vector4u64_clamp`

```c
static NEXUS_MAYBE_UNUSED BVector4u64 blaze_vector4u64_clamp(BVector4u64 vector, BVector4u64 minimum, BVector4u64 maximum);
```

clamp BVector4u64 components to their bounds.

**Errors:** a reversed component bound asserts as in scalar clamp.

### `blaze_vector4u64_lerp`

```c
static NEXUS_MAYBE_UNUSED BVector4f64 blaze_vector4u64_lerp(BVector4u64 a, BVector4u64 b, real64 weight);
```

interpolate integer BVector4u64 components into real64.

64-bit endpoints may round when converted to real64.

**Errors:** non-finite weight asserts as in scalar lerp.

## FIXED SQUARE MATRICES

row-major square matrices acting on column vectors.

elements\[row\]\[column\] stores one scalar. multiply(a,b) applies b first.
Every pointer is borrowed for the call; outputs may alias inputs.
Arithmetic and determinant intermediates must be representable for
signed components; unsigned arithmetic is modulo the component width.
Floating formulas follow component precision and can overflow or lose
accuracy through cancellation. Solves use partial pivoting separately.
All operations use bounded stack storage and perform no allocation.

**Errors:** NULL input or output pointers assert.

### `B_MATRIX2`

```c
#define B_MATRIX2(component_type, label) ...
```

BMatrix2 values with the selected component type.

### `BMatrix2f`

```c
typedef BMatrix2f64 BMatrix2f;
```

### `blaze_matrix2f_zero_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2f_zero_make(BMatrix2f *out);
```

construct the zero BMatrix2f.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix2f_identity_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2f_identity_make(BMatrix2f *out);
```

construct the identity BMatrix2f.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix2f_add`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2f_add(const BMatrix2f *a, const BMatrix2f *b, BMatrix2f *out);
```

add BMatrix2f values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix2f_subtract`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2f_subtract(const BMatrix2f *a, const BMatrix2f *b, BMatrix2f *out);
```

subtract BMatrix2f values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix2f_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2f_multiply_scalar(const BMatrix2f *a, f_real scalar, BMatrix2f *out);
```

multiply scalar BMatrix2f values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix2f_multiply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2f_multiply(const BMatrix2f *a, const BMatrix2f *b, BMatrix2f *out);
```

multiply BMatrix2f values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix2f_transpose`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2f_transpose(const BMatrix2f *a, BMatrix2f *out);
```

transpose BMatrix2f values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix2f_trace_get`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_matrix2f_trace_get(const BMatrix2f *matrix);
```

get the trace of BMatrix2f.

**Returns:** sum of the diagonal.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix2f_determinant_get`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_matrix2f_determinant_get(const BMatrix2f *matrix);
```

get the algebraic determinant of BMatrix2f.

**Returns:** determinant in the component arithmetic.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix2f_vector_apply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2f_vector_apply(const BMatrix2f *matrix, const BVector2f *vector, BVector2f *out);
```

apply BMatrix2f to a column vector.

**Ownership:** pointers are borrowed; out may alias vector.

**Errors:** NULL pointers assert.

### `blaze_matrix2f32_zero_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2f32_zero_make(BMatrix2f32 *out);
```

construct the zero BMatrix2f32.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix2f32_identity_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2f32_identity_make(BMatrix2f32 *out);
```

construct the identity BMatrix2f32.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix2f32_add`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2f32_add(const BMatrix2f32 *a, const BMatrix2f32 *b, BMatrix2f32 *out);
```

add BMatrix2f32 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix2f32_subtract`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2f32_subtract(const BMatrix2f32 *a, const BMatrix2f32 *b, BMatrix2f32 *out);
```

subtract BMatrix2f32 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix2f32_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2f32_multiply_scalar(const BMatrix2f32 *a, real32 scalar, BMatrix2f32 *out);
```

multiply scalar BMatrix2f32 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix2f32_multiply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2f32_multiply(const BMatrix2f32 *a, const BMatrix2f32 *b, BMatrix2f32 *out);
```

multiply BMatrix2f32 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix2f32_transpose`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2f32_transpose(const BMatrix2f32 *a, BMatrix2f32 *out);
```

transpose BMatrix2f32 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix2f32_trace_get`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_matrix2f32_trace_get(const BMatrix2f32 *matrix);
```

get the trace of BMatrix2f32.

**Returns:** sum of the diagonal.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix2f32_determinant_get`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_matrix2f32_determinant_get(const BMatrix2f32 *matrix);
```

get the algebraic determinant of BMatrix2f32.

**Returns:** determinant in the component arithmetic.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix2f32_vector_apply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2f32_vector_apply(const BMatrix2f32 *matrix, const BVector2f32 *vector, BVector2f32 *out);
```

apply BMatrix2f32 to a column vector.

**Ownership:** pointers are borrowed; out may alias vector.

**Errors:** NULL pointers assert.

### `blaze_matrix2f32_solve`

```c
extern boolean blaze_matrix2f32_solve(const BMatrix2f32 *matrix, const BVector2f32 *right, BVector2f32 *out);
```

solve a BMatrix2f32 using partial pivoting.

finite inputs only; output is committed only on success.

**Returns:** FALSE for singular, non-finite, or overflowing arithmetic.

**Ownership:** pointers are borrowed; output may alias input.

**Errors:** NULL pointers assert.

### `blaze_matrix2f32_invert`

```c
extern boolean blaze_matrix2f32_invert(const BMatrix2f32 *matrix, BMatrix2f32 *out);
```

invert a BMatrix2f32 using partial pivoting.

finite inputs only; output is committed only on success.

**Returns:** FALSE for singular, non-finite, or overflowing arithmetic.

**Ownership:** pointers are borrowed; output may alias input.

**Errors:** NULL pointers assert.

### `blaze_matrix2f64_zero_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2f64_zero_make(BMatrix2f64 *out);
```

construct the zero BMatrix2f64.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix2f64_identity_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2f64_identity_make(BMatrix2f64 *out);
```

construct the identity BMatrix2f64.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix2f64_add`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2f64_add(const BMatrix2f64 *a, const BMatrix2f64 *b, BMatrix2f64 *out);
```

add BMatrix2f64 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix2f64_subtract`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2f64_subtract(const BMatrix2f64 *a, const BMatrix2f64 *b, BMatrix2f64 *out);
```

subtract BMatrix2f64 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix2f64_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2f64_multiply_scalar(const BMatrix2f64 *a, real64 scalar, BMatrix2f64 *out);
```

multiply scalar BMatrix2f64 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix2f64_multiply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2f64_multiply(const BMatrix2f64 *a, const BMatrix2f64 *b, BMatrix2f64 *out);
```

multiply BMatrix2f64 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix2f64_transpose`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2f64_transpose(const BMatrix2f64 *a, BMatrix2f64 *out);
```

transpose BMatrix2f64 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix2f64_trace_get`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_matrix2f64_trace_get(const BMatrix2f64 *matrix);
```

get the trace of BMatrix2f64.

**Returns:** sum of the diagonal.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix2f64_determinant_get`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_matrix2f64_determinant_get(const BMatrix2f64 *matrix);
```

get the algebraic determinant of BMatrix2f64.

**Returns:** determinant in the component arithmetic.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix2f64_vector_apply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2f64_vector_apply(const BMatrix2f64 *matrix, const BVector2f64 *vector, BVector2f64 *out);
```

apply BMatrix2f64 to a column vector.

**Ownership:** pointers are borrowed; out may alias vector.

**Errors:** NULL pointers assert.

### `blaze_matrix2f64_solve`

```c
extern boolean blaze_matrix2f64_solve(const BMatrix2f64 *matrix, const BVector2f64 *right, BVector2f64 *out);
```

solve a BMatrix2f64 using partial pivoting.

finite inputs only; output is committed only on success.

**Returns:** FALSE for singular, non-finite, or overflowing arithmetic.

**Ownership:** pointers are borrowed; output may alias input.

**Errors:** NULL pointers assert.

### `blaze_matrix2f64_invert`

```c
extern boolean blaze_matrix2f64_invert(const BMatrix2f64 *matrix, BMatrix2f64 *out);
```

invert a BMatrix2f64 using partial pivoting.

finite inputs only; output is committed only on success.

**Returns:** FALSE for singular, non-finite, or overflowing arithmetic.

**Ownership:** pointers are borrowed; output may alias input.

**Errors:** NULL pointers assert.

### `blaze_matrix2i8_zero_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2i8_zero_make(BMatrix2i8 *out);
```

construct the zero BMatrix2i8.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix2i8_identity_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2i8_identity_make(BMatrix2i8 *out);
```

construct the identity BMatrix2i8.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix2i8_add`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2i8_add(const BMatrix2i8 *a, const BMatrix2i8 *b, BMatrix2i8 *out);
```

add BMatrix2i8 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix2i8_subtract`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2i8_subtract(const BMatrix2i8 *a, const BMatrix2i8 *b, BMatrix2i8 *out);
```

subtract BMatrix2i8 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix2i8_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2i8_multiply_scalar(const BMatrix2i8 *a, int8 scalar, BMatrix2i8 *out);
```

multiply scalar BMatrix2i8 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix2i8_multiply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2i8_multiply(const BMatrix2i8 *a, const BMatrix2i8 *b, BMatrix2i8 *out);
```

multiply BMatrix2i8 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix2i8_transpose`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2i8_transpose(const BMatrix2i8 *a, BMatrix2i8 *out);
```

transpose BMatrix2i8 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix2i8_trace_get`

```c
static NEXUS_MAYBE_UNUSED int8 blaze_matrix2i8_trace_get(const BMatrix2i8 *matrix);
```

get the trace of BMatrix2i8.

**Returns:** sum of the diagonal.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix2i8_determinant_get`

```c
static NEXUS_MAYBE_UNUSED int8 blaze_matrix2i8_determinant_get(const BMatrix2i8 *matrix);
```

get the algebraic determinant of BMatrix2i8.

**Returns:** determinant in the component arithmetic.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix2i8_vector_apply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2i8_vector_apply(const BMatrix2i8 *matrix, const BVector2i8 *vector, BVector2i8 *out);
```

apply BMatrix2i8 to a column vector.

**Ownership:** pointers are borrowed; out may alias vector.

**Errors:** NULL pointers assert.

### `blaze_matrix2i16_zero_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2i16_zero_make(BMatrix2i16 *out);
```

construct the zero BMatrix2i16.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix2i16_identity_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2i16_identity_make(BMatrix2i16 *out);
```

construct the identity BMatrix2i16.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix2i16_add`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2i16_add(const BMatrix2i16 *a, const BMatrix2i16 *b, BMatrix2i16 *out);
```

add BMatrix2i16 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix2i16_subtract`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2i16_subtract(const BMatrix2i16 *a, const BMatrix2i16 *b, BMatrix2i16 *out);
```

subtract BMatrix2i16 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix2i16_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2i16_multiply_scalar(const BMatrix2i16 *a, int16 scalar, BMatrix2i16 *out);
```

multiply scalar BMatrix2i16 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix2i16_multiply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2i16_multiply(const BMatrix2i16 *a, const BMatrix2i16 *b, BMatrix2i16 *out);
```

multiply BMatrix2i16 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix2i16_transpose`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2i16_transpose(const BMatrix2i16 *a, BMatrix2i16 *out);
```

transpose BMatrix2i16 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix2i16_trace_get`

```c
static NEXUS_MAYBE_UNUSED int16 blaze_matrix2i16_trace_get(const BMatrix2i16 *matrix);
```

get the trace of BMatrix2i16.

**Returns:** sum of the diagonal.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix2i16_determinant_get`

```c
static NEXUS_MAYBE_UNUSED int16 blaze_matrix2i16_determinant_get(const BMatrix2i16 *matrix);
```

get the algebraic determinant of BMatrix2i16.

**Returns:** determinant in the component arithmetic.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix2i16_vector_apply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2i16_vector_apply(const BMatrix2i16 *matrix, const BVector2i16 *vector, BVector2i16 *out);
```

apply BMatrix2i16 to a column vector.

**Ownership:** pointers are borrowed; out may alias vector.

**Errors:** NULL pointers assert.

### `blaze_matrix2i32_zero_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2i32_zero_make(BMatrix2i32 *out);
```

construct the zero BMatrix2i32.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix2i32_identity_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2i32_identity_make(BMatrix2i32 *out);
```

construct the identity BMatrix2i32.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix2i32_add`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2i32_add(const BMatrix2i32 *a, const BMatrix2i32 *b, BMatrix2i32 *out);
```

add BMatrix2i32 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix2i32_subtract`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2i32_subtract(const BMatrix2i32 *a, const BMatrix2i32 *b, BMatrix2i32 *out);
```

subtract BMatrix2i32 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix2i32_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2i32_multiply_scalar(const BMatrix2i32 *a, int32 scalar, BMatrix2i32 *out);
```

multiply scalar BMatrix2i32 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix2i32_multiply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2i32_multiply(const BMatrix2i32 *a, const BMatrix2i32 *b, BMatrix2i32 *out);
```

multiply BMatrix2i32 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix2i32_transpose`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2i32_transpose(const BMatrix2i32 *a, BMatrix2i32 *out);
```

transpose BMatrix2i32 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix2i32_trace_get`

```c
static NEXUS_MAYBE_UNUSED int32 blaze_matrix2i32_trace_get(const BMatrix2i32 *matrix);
```

get the trace of BMatrix2i32.

**Returns:** sum of the diagonal.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix2i32_determinant_get`

```c
static NEXUS_MAYBE_UNUSED int32 blaze_matrix2i32_determinant_get(const BMatrix2i32 *matrix);
```

get the algebraic determinant of BMatrix2i32.

**Returns:** determinant in the component arithmetic.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix2i32_vector_apply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2i32_vector_apply(const BMatrix2i32 *matrix, const BVector2i32 *vector, BVector2i32 *out);
```

apply BMatrix2i32 to a column vector.

**Ownership:** pointers are borrowed; out may alias vector.

**Errors:** NULL pointers assert.

### `blaze_matrix2i64_zero_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2i64_zero_make(BMatrix2i64 *out);
```

construct the zero BMatrix2i64.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix2i64_identity_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2i64_identity_make(BMatrix2i64 *out);
```

construct the identity BMatrix2i64.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix2i64_add`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2i64_add(const BMatrix2i64 *a, const BMatrix2i64 *b, BMatrix2i64 *out);
```

add BMatrix2i64 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix2i64_subtract`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2i64_subtract(const BMatrix2i64 *a, const BMatrix2i64 *b, BMatrix2i64 *out);
```

subtract BMatrix2i64 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix2i64_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2i64_multiply_scalar(const BMatrix2i64 *a, int64 scalar, BMatrix2i64 *out);
```

multiply scalar BMatrix2i64 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix2i64_multiply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2i64_multiply(const BMatrix2i64 *a, const BMatrix2i64 *b, BMatrix2i64 *out);
```

multiply BMatrix2i64 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix2i64_transpose`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2i64_transpose(const BMatrix2i64 *a, BMatrix2i64 *out);
```

transpose BMatrix2i64 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix2i64_trace_get`

```c
static NEXUS_MAYBE_UNUSED int64 blaze_matrix2i64_trace_get(const BMatrix2i64 *matrix);
```

get the trace of BMatrix2i64.

**Returns:** sum of the diagonal.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix2i64_determinant_get`

```c
static NEXUS_MAYBE_UNUSED int64 blaze_matrix2i64_determinant_get(const BMatrix2i64 *matrix);
```

get the algebraic determinant of BMatrix2i64.

**Returns:** determinant in the component arithmetic.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix2i64_vector_apply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2i64_vector_apply(const BMatrix2i64 *matrix, const BVector2i64 *vector, BVector2i64 *out);
```

apply BMatrix2i64 to a column vector.

**Ownership:** pointers are borrowed; out may alias vector.

**Errors:** NULL pointers assert.

### `blaze_matrix2u8_zero_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2u8_zero_make(BMatrix2u8 *out);
```

construct the zero BMatrix2u8.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix2u8_identity_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2u8_identity_make(BMatrix2u8 *out);
```

construct the identity BMatrix2u8.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix2u8_add`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2u8_add(const BMatrix2u8 *a, const BMatrix2u8 *b, BMatrix2u8 *out);
```

add BMatrix2u8 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix2u8_subtract`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2u8_subtract(const BMatrix2u8 *a, const BMatrix2u8 *b, BMatrix2u8 *out);
```

subtract BMatrix2u8 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix2u8_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2u8_multiply_scalar(const BMatrix2u8 *a, uint8 scalar, BMatrix2u8 *out);
```

multiply scalar BMatrix2u8 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix2u8_multiply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2u8_multiply(const BMatrix2u8 *a, const BMatrix2u8 *b, BMatrix2u8 *out);
```

multiply BMatrix2u8 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix2u8_transpose`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2u8_transpose(const BMatrix2u8 *a, BMatrix2u8 *out);
```

transpose BMatrix2u8 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix2u8_trace_get`

```c
static NEXUS_MAYBE_UNUSED uint8 blaze_matrix2u8_trace_get(const BMatrix2u8 *matrix);
```

get the trace of BMatrix2u8.

**Returns:** sum of the diagonal.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix2u8_determinant_get`

```c
static NEXUS_MAYBE_UNUSED uint8 blaze_matrix2u8_determinant_get(const BMatrix2u8 *matrix);
```

get the algebraic determinant of BMatrix2u8.

**Returns:** determinant in the component arithmetic.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix2u8_vector_apply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2u8_vector_apply(const BMatrix2u8 *matrix, const BVector2u8 *vector, BVector2u8 *out);
```

apply BMatrix2u8 to a column vector.

**Ownership:** pointers are borrowed; out may alias vector.

**Errors:** NULL pointers assert.

### `blaze_matrix2u16_zero_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2u16_zero_make(BMatrix2u16 *out);
```

construct the zero BMatrix2u16.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix2u16_identity_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2u16_identity_make(BMatrix2u16 *out);
```

construct the identity BMatrix2u16.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix2u16_add`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2u16_add(const BMatrix2u16 *a, const BMatrix2u16 *b, BMatrix2u16 *out);
```

add BMatrix2u16 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix2u16_subtract`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2u16_subtract(const BMatrix2u16 *a, const BMatrix2u16 *b, BMatrix2u16 *out);
```

subtract BMatrix2u16 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix2u16_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2u16_multiply_scalar(const BMatrix2u16 *a, uint16 scalar, BMatrix2u16 *out);
```

multiply scalar BMatrix2u16 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix2u16_multiply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2u16_multiply(const BMatrix2u16 *a, const BMatrix2u16 *b, BMatrix2u16 *out);
```

multiply BMatrix2u16 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix2u16_transpose`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2u16_transpose(const BMatrix2u16 *a, BMatrix2u16 *out);
```

transpose BMatrix2u16 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix2u16_trace_get`

```c
static NEXUS_MAYBE_UNUSED uint16 blaze_matrix2u16_trace_get(const BMatrix2u16 *matrix);
```

get the trace of BMatrix2u16.

**Returns:** sum of the diagonal.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix2u16_determinant_get`

```c
static NEXUS_MAYBE_UNUSED uint16 blaze_matrix2u16_determinant_get(const BMatrix2u16 *matrix);
```

get the algebraic determinant of BMatrix2u16.

**Returns:** determinant in the component arithmetic.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix2u16_vector_apply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2u16_vector_apply(const BMatrix2u16 *matrix, const BVector2u16 *vector, BVector2u16 *out);
```

apply BMatrix2u16 to a column vector.

**Ownership:** pointers are borrowed; out may alias vector.

**Errors:** NULL pointers assert.

### `blaze_matrix2u32_zero_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2u32_zero_make(BMatrix2u32 *out);
```

construct the zero BMatrix2u32.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix2u32_identity_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2u32_identity_make(BMatrix2u32 *out);
```

construct the identity BMatrix2u32.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix2u32_add`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2u32_add(const BMatrix2u32 *a, const BMatrix2u32 *b, BMatrix2u32 *out);
```

add BMatrix2u32 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix2u32_subtract`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2u32_subtract(const BMatrix2u32 *a, const BMatrix2u32 *b, BMatrix2u32 *out);
```

subtract BMatrix2u32 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix2u32_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2u32_multiply_scalar(const BMatrix2u32 *a, uint32 scalar, BMatrix2u32 *out);
```

multiply scalar BMatrix2u32 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix2u32_multiply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2u32_multiply(const BMatrix2u32 *a, const BMatrix2u32 *b, BMatrix2u32 *out);
```

multiply BMatrix2u32 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix2u32_transpose`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2u32_transpose(const BMatrix2u32 *a, BMatrix2u32 *out);
```

transpose BMatrix2u32 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix2u32_trace_get`

```c
static NEXUS_MAYBE_UNUSED uint32 blaze_matrix2u32_trace_get(const BMatrix2u32 *matrix);
```

get the trace of BMatrix2u32.

**Returns:** sum of the diagonal.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix2u32_determinant_get`

```c
static NEXUS_MAYBE_UNUSED uint32 blaze_matrix2u32_determinant_get(const BMatrix2u32 *matrix);
```

get the algebraic determinant of BMatrix2u32.

**Returns:** determinant in the component arithmetic.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix2u32_vector_apply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2u32_vector_apply(const BMatrix2u32 *matrix, const BVector2u32 *vector, BVector2u32 *out);
```

apply BMatrix2u32 to a column vector.

**Ownership:** pointers are borrowed; out may alias vector.

**Errors:** NULL pointers assert.

### `blaze_matrix2u64_zero_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2u64_zero_make(BMatrix2u64 *out);
```

construct the zero BMatrix2u64.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix2u64_identity_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2u64_identity_make(BMatrix2u64 *out);
```

construct the identity BMatrix2u64.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix2u64_add`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2u64_add(const BMatrix2u64 *a, const BMatrix2u64 *b, BMatrix2u64 *out);
```

add BMatrix2u64 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix2u64_subtract`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2u64_subtract(const BMatrix2u64 *a, const BMatrix2u64 *b, BMatrix2u64 *out);
```

subtract BMatrix2u64 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix2u64_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2u64_multiply_scalar(const BMatrix2u64 *a, uint64 scalar, BMatrix2u64 *out);
```

multiply scalar BMatrix2u64 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix2u64_multiply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2u64_multiply(const BMatrix2u64 *a, const BMatrix2u64 *b, BMatrix2u64 *out);
```

multiply BMatrix2u64 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix2u64_transpose`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2u64_transpose(const BMatrix2u64 *a, BMatrix2u64 *out);
```

transpose BMatrix2u64 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix2u64_trace_get`

```c
static NEXUS_MAYBE_UNUSED uint64 blaze_matrix2u64_trace_get(const BMatrix2u64 *matrix);
```

get the trace of BMatrix2u64.

**Returns:** sum of the diagonal.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix2u64_determinant_get`

```c
static NEXUS_MAYBE_UNUSED uint64 blaze_matrix2u64_determinant_get(const BMatrix2u64 *matrix);
```

get the algebraic determinant of BMatrix2u64.

**Returns:** determinant in the component arithmetic.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix2u64_vector_apply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix2u64_vector_apply(const BMatrix2u64 *matrix, const BVector2u64 *vector, BVector2u64 *out);
```

apply BMatrix2u64 to a column vector.

**Ownership:** pointers are borrowed; out may alias vector.

**Errors:** NULL pointers assert.

### `B_MATRIX3`

```c
#define B_MATRIX3(component_type, label) ...
```

BMatrix3 values with the selected component type.

### `BMatrix3f`

```c
typedef BMatrix3f64 BMatrix3f;
```

### `blaze_matrix3f_zero_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3f_zero_make(BMatrix3f *out);
```

construct the zero BMatrix3f.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix3f_identity_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3f_identity_make(BMatrix3f *out);
```

construct the identity BMatrix3f.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix3f_add`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3f_add(const BMatrix3f *a, const BMatrix3f *b, BMatrix3f *out);
```

add BMatrix3f values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix3f_subtract`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3f_subtract(const BMatrix3f *a, const BMatrix3f *b, BMatrix3f *out);
```

subtract BMatrix3f values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix3f_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3f_multiply_scalar(const BMatrix3f *a, f_real scalar, BMatrix3f *out);
```

multiply scalar BMatrix3f values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix3f_multiply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3f_multiply(const BMatrix3f *a, const BMatrix3f *b, BMatrix3f *out);
```

multiply BMatrix3f values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix3f_transpose`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3f_transpose(const BMatrix3f *a, BMatrix3f *out);
```

transpose BMatrix3f values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix3f_trace_get`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_matrix3f_trace_get(const BMatrix3f *matrix);
```

get the trace of BMatrix3f.

**Returns:** sum of the diagonal.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix3f_determinant_get`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_matrix3f_determinant_get(const BMatrix3f *matrix);
```

get the algebraic determinant of BMatrix3f.

**Returns:** determinant in the component arithmetic.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix3f_vector_apply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3f_vector_apply(const BMatrix3f *matrix, const BVector3f *vector, BVector3f *out);
```

apply BMatrix3f to a column vector.

**Ownership:** pointers are borrowed; out may alias vector.

**Errors:** NULL pointers assert.

### `blaze_matrix3f32_zero_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3f32_zero_make(BMatrix3f32 *out);
```

construct the zero BMatrix3f32.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix3f32_identity_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3f32_identity_make(BMatrix3f32 *out);
```

construct the identity BMatrix3f32.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix3f32_add`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3f32_add(const BMatrix3f32 *a, const BMatrix3f32 *b, BMatrix3f32 *out);
```

add BMatrix3f32 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix3f32_subtract`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3f32_subtract(const BMatrix3f32 *a, const BMatrix3f32 *b, BMatrix3f32 *out);
```

subtract BMatrix3f32 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix3f32_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3f32_multiply_scalar(const BMatrix3f32 *a, real32 scalar, BMatrix3f32 *out);
```

multiply scalar BMatrix3f32 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix3f32_multiply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3f32_multiply(const BMatrix3f32 *a, const BMatrix3f32 *b, BMatrix3f32 *out);
```

multiply BMatrix3f32 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix3f32_transpose`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3f32_transpose(const BMatrix3f32 *a, BMatrix3f32 *out);
```

transpose BMatrix3f32 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix3f32_trace_get`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_matrix3f32_trace_get(const BMatrix3f32 *matrix);
```

get the trace of BMatrix3f32.

**Returns:** sum of the diagonal.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix3f32_determinant_get`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_matrix3f32_determinant_get(const BMatrix3f32 *matrix);
```

get the algebraic determinant of BMatrix3f32.

**Returns:** determinant in the component arithmetic.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix3f32_vector_apply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3f32_vector_apply(const BMatrix3f32 *matrix, const BVector3f32 *vector, BVector3f32 *out);
```

apply BMatrix3f32 to a column vector.

**Ownership:** pointers are borrowed; out may alias vector.

**Errors:** NULL pointers assert.

### `blaze_matrix3f32_solve`

```c
extern boolean blaze_matrix3f32_solve(const BMatrix3f32 *matrix, const BVector3f32 *right, BVector3f32 *out);
```

solve a BMatrix3f32 using partial pivoting.

finite inputs only; output is committed only on success.

**Returns:** FALSE for singular, non-finite, or overflowing arithmetic.

**Ownership:** pointers are borrowed; output may alias input.

**Errors:** NULL pointers assert.

### `blaze_matrix3f32_invert`

```c
extern boolean blaze_matrix3f32_invert(const BMatrix3f32 *matrix, BMatrix3f32 *out);
```

invert a BMatrix3f32 using partial pivoting.

finite inputs only; output is committed only on success.

**Returns:** FALSE for singular, non-finite, or overflowing arithmetic.

**Ownership:** pointers are borrowed; output may alias input.

**Errors:** NULL pointers assert.

### `blaze_matrix3f64_zero_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3f64_zero_make(BMatrix3f64 *out);
```

construct the zero BMatrix3f64.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix3f64_identity_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3f64_identity_make(BMatrix3f64 *out);
```

construct the identity BMatrix3f64.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix3f64_add`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3f64_add(const BMatrix3f64 *a, const BMatrix3f64 *b, BMatrix3f64 *out);
```

add BMatrix3f64 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix3f64_subtract`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3f64_subtract(const BMatrix3f64 *a, const BMatrix3f64 *b, BMatrix3f64 *out);
```

subtract BMatrix3f64 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix3f64_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3f64_multiply_scalar(const BMatrix3f64 *a, real64 scalar, BMatrix3f64 *out);
```

multiply scalar BMatrix3f64 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix3f64_multiply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3f64_multiply(const BMatrix3f64 *a, const BMatrix3f64 *b, BMatrix3f64 *out);
```

multiply BMatrix3f64 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix3f64_transpose`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3f64_transpose(const BMatrix3f64 *a, BMatrix3f64 *out);
```

transpose BMatrix3f64 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix3f64_trace_get`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_matrix3f64_trace_get(const BMatrix3f64 *matrix);
```

get the trace of BMatrix3f64.

**Returns:** sum of the diagonal.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix3f64_determinant_get`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_matrix3f64_determinant_get(const BMatrix3f64 *matrix);
```

get the algebraic determinant of BMatrix3f64.

**Returns:** determinant in the component arithmetic.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix3f64_vector_apply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3f64_vector_apply(const BMatrix3f64 *matrix, const BVector3f64 *vector, BVector3f64 *out);
```

apply BMatrix3f64 to a column vector.

**Ownership:** pointers are borrowed; out may alias vector.

**Errors:** NULL pointers assert.

### `blaze_matrix3f64_solve`

```c
extern boolean blaze_matrix3f64_solve(const BMatrix3f64 *matrix, const BVector3f64 *right, BVector3f64 *out);
```

solve a BMatrix3f64 using partial pivoting.

finite inputs only; output is committed only on success.

**Returns:** FALSE for singular, non-finite, or overflowing arithmetic.

**Ownership:** pointers are borrowed; output may alias input.

**Errors:** NULL pointers assert.

### `blaze_matrix3f64_invert`

```c
extern boolean blaze_matrix3f64_invert(const BMatrix3f64 *matrix, BMatrix3f64 *out);
```

invert a BMatrix3f64 using partial pivoting.

finite inputs only; output is committed only on success.

**Returns:** FALSE for singular, non-finite, or overflowing arithmetic.

**Ownership:** pointers are borrowed; output may alias input.

**Errors:** NULL pointers assert.

### `blaze_matrix3i8_zero_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3i8_zero_make(BMatrix3i8 *out);
```

construct the zero BMatrix3i8.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix3i8_identity_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3i8_identity_make(BMatrix3i8 *out);
```

construct the identity BMatrix3i8.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix3i8_add`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3i8_add(const BMatrix3i8 *a, const BMatrix3i8 *b, BMatrix3i8 *out);
```

add BMatrix3i8 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix3i8_subtract`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3i8_subtract(const BMatrix3i8 *a, const BMatrix3i8 *b, BMatrix3i8 *out);
```

subtract BMatrix3i8 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix3i8_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3i8_multiply_scalar(const BMatrix3i8 *a, int8 scalar, BMatrix3i8 *out);
```

multiply scalar BMatrix3i8 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix3i8_multiply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3i8_multiply(const BMatrix3i8 *a, const BMatrix3i8 *b, BMatrix3i8 *out);
```

multiply BMatrix3i8 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix3i8_transpose`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3i8_transpose(const BMatrix3i8 *a, BMatrix3i8 *out);
```

transpose BMatrix3i8 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix3i8_trace_get`

```c
static NEXUS_MAYBE_UNUSED int8 blaze_matrix3i8_trace_get(const BMatrix3i8 *matrix);
```

get the trace of BMatrix3i8.

**Returns:** sum of the diagonal.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix3i8_determinant_get`

```c
static NEXUS_MAYBE_UNUSED int8 blaze_matrix3i8_determinant_get(const BMatrix3i8 *matrix);
```

get the algebraic determinant of BMatrix3i8.

**Returns:** determinant in the component arithmetic.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix3i8_vector_apply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3i8_vector_apply(const BMatrix3i8 *matrix, const BVector3i8 *vector, BVector3i8 *out);
```

apply BMatrix3i8 to a column vector.

**Ownership:** pointers are borrowed; out may alias vector.

**Errors:** NULL pointers assert.

### `blaze_matrix3i16_zero_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3i16_zero_make(BMatrix3i16 *out);
```

construct the zero BMatrix3i16.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix3i16_identity_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3i16_identity_make(BMatrix3i16 *out);
```

construct the identity BMatrix3i16.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix3i16_add`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3i16_add(const BMatrix3i16 *a, const BMatrix3i16 *b, BMatrix3i16 *out);
```

add BMatrix3i16 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix3i16_subtract`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3i16_subtract(const BMatrix3i16 *a, const BMatrix3i16 *b, BMatrix3i16 *out);
```

subtract BMatrix3i16 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix3i16_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3i16_multiply_scalar(const BMatrix3i16 *a, int16 scalar, BMatrix3i16 *out);
```

multiply scalar BMatrix3i16 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix3i16_multiply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3i16_multiply(const BMatrix3i16 *a, const BMatrix3i16 *b, BMatrix3i16 *out);
```

multiply BMatrix3i16 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix3i16_transpose`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3i16_transpose(const BMatrix3i16 *a, BMatrix3i16 *out);
```

transpose BMatrix3i16 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix3i16_trace_get`

```c
static NEXUS_MAYBE_UNUSED int16 blaze_matrix3i16_trace_get(const BMatrix3i16 *matrix);
```

get the trace of BMatrix3i16.

**Returns:** sum of the diagonal.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix3i16_determinant_get`

```c
static NEXUS_MAYBE_UNUSED int16 blaze_matrix3i16_determinant_get(const BMatrix3i16 *matrix);
```

get the algebraic determinant of BMatrix3i16.

**Returns:** determinant in the component arithmetic.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix3i16_vector_apply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3i16_vector_apply(const BMatrix3i16 *matrix, const BVector3i16 *vector, BVector3i16 *out);
```

apply BMatrix3i16 to a column vector.

**Ownership:** pointers are borrowed; out may alias vector.

**Errors:** NULL pointers assert.

### `blaze_matrix3i32_zero_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3i32_zero_make(BMatrix3i32 *out);
```

construct the zero BMatrix3i32.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix3i32_identity_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3i32_identity_make(BMatrix3i32 *out);
```

construct the identity BMatrix3i32.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix3i32_add`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3i32_add(const BMatrix3i32 *a, const BMatrix3i32 *b, BMatrix3i32 *out);
```

add BMatrix3i32 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix3i32_subtract`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3i32_subtract(const BMatrix3i32 *a, const BMatrix3i32 *b, BMatrix3i32 *out);
```

subtract BMatrix3i32 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix3i32_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3i32_multiply_scalar(const BMatrix3i32 *a, int32 scalar, BMatrix3i32 *out);
```

multiply scalar BMatrix3i32 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix3i32_multiply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3i32_multiply(const BMatrix3i32 *a, const BMatrix3i32 *b, BMatrix3i32 *out);
```

multiply BMatrix3i32 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix3i32_transpose`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3i32_transpose(const BMatrix3i32 *a, BMatrix3i32 *out);
```

transpose BMatrix3i32 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix3i32_trace_get`

```c
static NEXUS_MAYBE_UNUSED int32 blaze_matrix3i32_trace_get(const BMatrix3i32 *matrix);
```

get the trace of BMatrix3i32.

**Returns:** sum of the diagonal.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix3i32_determinant_get`

```c
static NEXUS_MAYBE_UNUSED int32 blaze_matrix3i32_determinant_get(const BMatrix3i32 *matrix);
```

get the algebraic determinant of BMatrix3i32.

**Returns:** determinant in the component arithmetic.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix3i32_vector_apply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3i32_vector_apply(const BMatrix3i32 *matrix, const BVector3i32 *vector, BVector3i32 *out);
```

apply BMatrix3i32 to a column vector.

**Ownership:** pointers are borrowed; out may alias vector.

**Errors:** NULL pointers assert.

### `blaze_matrix3i64_zero_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3i64_zero_make(BMatrix3i64 *out);
```

construct the zero BMatrix3i64.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix3i64_identity_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3i64_identity_make(BMatrix3i64 *out);
```

construct the identity BMatrix3i64.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix3i64_add`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3i64_add(const BMatrix3i64 *a, const BMatrix3i64 *b, BMatrix3i64 *out);
```

add BMatrix3i64 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix3i64_subtract`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3i64_subtract(const BMatrix3i64 *a, const BMatrix3i64 *b, BMatrix3i64 *out);
```

subtract BMatrix3i64 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix3i64_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3i64_multiply_scalar(const BMatrix3i64 *a, int64 scalar, BMatrix3i64 *out);
```

multiply scalar BMatrix3i64 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix3i64_multiply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3i64_multiply(const BMatrix3i64 *a, const BMatrix3i64 *b, BMatrix3i64 *out);
```

multiply BMatrix3i64 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix3i64_transpose`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3i64_transpose(const BMatrix3i64 *a, BMatrix3i64 *out);
```

transpose BMatrix3i64 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix3i64_trace_get`

```c
static NEXUS_MAYBE_UNUSED int64 blaze_matrix3i64_trace_get(const BMatrix3i64 *matrix);
```

get the trace of BMatrix3i64.

**Returns:** sum of the diagonal.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix3i64_determinant_get`

```c
static NEXUS_MAYBE_UNUSED int64 blaze_matrix3i64_determinant_get(const BMatrix3i64 *matrix);
```

get the algebraic determinant of BMatrix3i64.

**Returns:** determinant in the component arithmetic.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix3i64_vector_apply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3i64_vector_apply(const BMatrix3i64 *matrix, const BVector3i64 *vector, BVector3i64 *out);
```

apply BMatrix3i64 to a column vector.

**Ownership:** pointers are borrowed; out may alias vector.

**Errors:** NULL pointers assert.

### `blaze_matrix3u8_zero_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3u8_zero_make(BMatrix3u8 *out);
```

construct the zero BMatrix3u8.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix3u8_identity_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3u8_identity_make(BMatrix3u8 *out);
```

construct the identity BMatrix3u8.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix3u8_add`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3u8_add(const BMatrix3u8 *a, const BMatrix3u8 *b, BMatrix3u8 *out);
```

add BMatrix3u8 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix3u8_subtract`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3u8_subtract(const BMatrix3u8 *a, const BMatrix3u8 *b, BMatrix3u8 *out);
```

subtract BMatrix3u8 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix3u8_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3u8_multiply_scalar(const BMatrix3u8 *a, uint8 scalar, BMatrix3u8 *out);
```

multiply scalar BMatrix3u8 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix3u8_multiply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3u8_multiply(const BMatrix3u8 *a, const BMatrix3u8 *b, BMatrix3u8 *out);
```

multiply BMatrix3u8 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix3u8_transpose`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3u8_transpose(const BMatrix3u8 *a, BMatrix3u8 *out);
```

transpose BMatrix3u8 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix3u8_trace_get`

```c
static NEXUS_MAYBE_UNUSED uint8 blaze_matrix3u8_trace_get(const BMatrix3u8 *matrix);
```

get the trace of BMatrix3u8.

**Returns:** sum of the diagonal.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix3u8_determinant_get`

```c
static NEXUS_MAYBE_UNUSED uint8 blaze_matrix3u8_determinant_get(const BMatrix3u8 *matrix);
```

get the algebraic determinant of BMatrix3u8.

**Returns:** determinant in the component arithmetic.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix3u8_vector_apply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3u8_vector_apply(const BMatrix3u8 *matrix, const BVector3u8 *vector, BVector3u8 *out);
```

apply BMatrix3u8 to a column vector.

**Ownership:** pointers are borrowed; out may alias vector.

**Errors:** NULL pointers assert.

### `blaze_matrix3u16_zero_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3u16_zero_make(BMatrix3u16 *out);
```

construct the zero BMatrix3u16.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix3u16_identity_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3u16_identity_make(BMatrix3u16 *out);
```

construct the identity BMatrix3u16.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix3u16_add`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3u16_add(const BMatrix3u16 *a, const BMatrix3u16 *b, BMatrix3u16 *out);
```

add BMatrix3u16 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix3u16_subtract`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3u16_subtract(const BMatrix3u16 *a, const BMatrix3u16 *b, BMatrix3u16 *out);
```

subtract BMatrix3u16 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix3u16_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3u16_multiply_scalar(const BMatrix3u16 *a, uint16 scalar, BMatrix3u16 *out);
```

multiply scalar BMatrix3u16 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix3u16_multiply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3u16_multiply(const BMatrix3u16 *a, const BMatrix3u16 *b, BMatrix3u16 *out);
```

multiply BMatrix3u16 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix3u16_transpose`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3u16_transpose(const BMatrix3u16 *a, BMatrix3u16 *out);
```

transpose BMatrix3u16 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix3u16_trace_get`

```c
static NEXUS_MAYBE_UNUSED uint16 blaze_matrix3u16_trace_get(const BMatrix3u16 *matrix);
```

get the trace of BMatrix3u16.

**Returns:** sum of the diagonal.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix3u16_determinant_get`

```c
static NEXUS_MAYBE_UNUSED uint16 blaze_matrix3u16_determinant_get(const BMatrix3u16 *matrix);
```

get the algebraic determinant of BMatrix3u16.

**Returns:** determinant in the component arithmetic.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix3u16_vector_apply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3u16_vector_apply(const BMatrix3u16 *matrix, const BVector3u16 *vector, BVector3u16 *out);
```

apply BMatrix3u16 to a column vector.

**Ownership:** pointers are borrowed; out may alias vector.

**Errors:** NULL pointers assert.

### `blaze_matrix3u32_zero_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3u32_zero_make(BMatrix3u32 *out);
```

construct the zero BMatrix3u32.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix3u32_identity_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3u32_identity_make(BMatrix3u32 *out);
```

construct the identity BMatrix3u32.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix3u32_add`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3u32_add(const BMatrix3u32 *a, const BMatrix3u32 *b, BMatrix3u32 *out);
```

add BMatrix3u32 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix3u32_subtract`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3u32_subtract(const BMatrix3u32 *a, const BMatrix3u32 *b, BMatrix3u32 *out);
```

subtract BMatrix3u32 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix3u32_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3u32_multiply_scalar(const BMatrix3u32 *a, uint32 scalar, BMatrix3u32 *out);
```

multiply scalar BMatrix3u32 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix3u32_multiply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3u32_multiply(const BMatrix3u32 *a, const BMatrix3u32 *b, BMatrix3u32 *out);
```

multiply BMatrix3u32 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix3u32_transpose`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3u32_transpose(const BMatrix3u32 *a, BMatrix3u32 *out);
```

transpose BMatrix3u32 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix3u32_trace_get`

```c
static NEXUS_MAYBE_UNUSED uint32 blaze_matrix3u32_trace_get(const BMatrix3u32 *matrix);
```

get the trace of BMatrix3u32.

**Returns:** sum of the diagonal.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix3u32_determinant_get`

```c
static NEXUS_MAYBE_UNUSED uint32 blaze_matrix3u32_determinant_get(const BMatrix3u32 *matrix);
```

get the algebraic determinant of BMatrix3u32.

**Returns:** determinant in the component arithmetic.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix3u32_vector_apply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3u32_vector_apply(const BMatrix3u32 *matrix, const BVector3u32 *vector, BVector3u32 *out);
```

apply BMatrix3u32 to a column vector.

**Ownership:** pointers are borrowed; out may alias vector.

**Errors:** NULL pointers assert.

### `blaze_matrix3u64_zero_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3u64_zero_make(BMatrix3u64 *out);
```

construct the zero BMatrix3u64.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix3u64_identity_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3u64_identity_make(BMatrix3u64 *out);
```

construct the identity BMatrix3u64.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix3u64_add`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3u64_add(const BMatrix3u64 *a, const BMatrix3u64 *b, BMatrix3u64 *out);
```

add BMatrix3u64 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix3u64_subtract`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3u64_subtract(const BMatrix3u64 *a, const BMatrix3u64 *b, BMatrix3u64 *out);
```

subtract BMatrix3u64 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix3u64_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3u64_multiply_scalar(const BMatrix3u64 *a, uint64 scalar, BMatrix3u64 *out);
```

multiply scalar BMatrix3u64 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix3u64_multiply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3u64_multiply(const BMatrix3u64 *a, const BMatrix3u64 *b, BMatrix3u64 *out);
```

multiply BMatrix3u64 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix3u64_transpose`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3u64_transpose(const BMatrix3u64 *a, BMatrix3u64 *out);
```

transpose BMatrix3u64 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix3u64_trace_get`

```c
static NEXUS_MAYBE_UNUSED uint64 blaze_matrix3u64_trace_get(const BMatrix3u64 *matrix);
```

get the trace of BMatrix3u64.

**Returns:** sum of the diagonal.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix3u64_determinant_get`

```c
static NEXUS_MAYBE_UNUSED uint64 blaze_matrix3u64_determinant_get(const BMatrix3u64 *matrix);
```

get the algebraic determinant of BMatrix3u64.

**Returns:** determinant in the component arithmetic.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix3u64_vector_apply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix3u64_vector_apply(const BMatrix3u64 *matrix, const BVector3u64 *vector, BVector3u64 *out);
```

apply BMatrix3u64 to a column vector.

**Ownership:** pointers are borrowed; out may alias vector.

**Errors:** NULL pointers assert.

### `B_MATRIX4`

```c
#define B_MATRIX4(component_type, label) ...
```

BMatrix4 values with the selected component type.

### `BMatrix4f`

```c
typedef BMatrix4f64 BMatrix4f;
```

### `blaze_matrix4f_zero_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4f_zero_make(BMatrix4f *out);
```

construct the zero BMatrix4f.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix4f_identity_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4f_identity_make(BMatrix4f *out);
```

construct the identity BMatrix4f.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix4f_add`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4f_add(const BMatrix4f *a, const BMatrix4f *b, BMatrix4f *out);
```

add BMatrix4f values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix4f_subtract`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4f_subtract(const BMatrix4f *a, const BMatrix4f *b, BMatrix4f *out);
```

subtract BMatrix4f values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix4f_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4f_multiply_scalar(const BMatrix4f *a, f_real scalar, BMatrix4f *out);
```

multiply scalar BMatrix4f values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix4f_multiply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4f_multiply(const BMatrix4f *a, const BMatrix4f *b, BMatrix4f *out);
```

multiply BMatrix4f values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix4f_transpose`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4f_transpose(const BMatrix4f *a, BMatrix4f *out);
```

transpose BMatrix4f values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix4f_trace_get`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_matrix4f_trace_get(const BMatrix4f *matrix);
```

get the trace of BMatrix4f.

**Returns:** sum of the diagonal.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix4f_determinant_get`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_matrix4f_determinant_get(const BMatrix4f *matrix);
```

get the algebraic determinant of BMatrix4f.

**Returns:** determinant in the component arithmetic.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix4f_vector_apply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4f_vector_apply(const BMatrix4f *matrix, const BVector4f *vector, BVector4f *out);
```

apply BMatrix4f to a column vector.

**Ownership:** pointers are borrowed; out may alias vector.

**Errors:** NULL pointers assert.

### `blaze_matrix4f32_zero_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4f32_zero_make(BMatrix4f32 *out);
```

construct the zero BMatrix4f32.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix4f32_identity_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4f32_identity_make(BMatrix4f32 *out);
```

construct the identity BMatrix4f32.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix4f32_add`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4f32_add(const BMatrix4f32 *a, const BMatrix4f32 *b, BMatrix4f32 *out);
```

add BMatrix4f32 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix4f32_subtract`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4f32_subtract(const BMatrix4f32 *a, const BMatrix4f32 *b, BMatrix4f32 *out);
```

subtract BMatrix4f32 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix4f32_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4f32_multiply_scalar(const BMatrix4f32 *a, real32 scalar, BMatrix4f32 *out);
```

multiply scalar BMatrix4f32 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix4f32_multiply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4f32_multiply(const BMatrix4f32 *a, const BMatrix4f32 *b, BMatrix4f32 *out);
```

multiply BMatrix4f32 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix4f32_transpose`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4f32_transpose(const BMatrix4f32 *a, BMatrix4f32 *out);
```

transpose BMatrix4f32 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix4f32_trace_get`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_matrix4f32_trace_get(const BMatrix4f32 *matrix);
```

get the trace of BMatrix4f32.

**Returns:** sum of the diagonal.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix4f32_determinant_get`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_matrix4f32_determinant_get(const BMatrix4f32 *matrix);
```

get the algebraic determinant of BMatrix4f32.

**Returns:** determinant in the component arithmetic.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix4f32_vector_apply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4f32_vector_apply(const BMatrix4f32 *matrix, const BVector4f32 *vector, BVector4f32 *out);
```

apply BMatrix4f32 to a column vector.

**Ownership:** pointers are borrowed; out may alias vector.

**Errors:** NULL pointers assert.

### `blaze_matrix4f32_solve`

```c
extern boolean blaze_matrix4f32_solve(const BMatrix4f32 *matrix, const BVector4f32 *right, BVector4f32 *out);
```

solve a BMatrix4f32 using partial pivoting.

finite inputs only; output is committed only on success.

**Returns:** FALSE for singular, non-finite, or overflowing arithmetic.

**Ownership:** pointers are borrowed; output may alias input.

**Errors:** NULL pointers assert.

### `blaze_matrix4f32_invert`

```c
extern boolean blaze_matrix4f32_invert(const BMatrix4f32 *matrix, BMatrix4f32 *out);
```

invert a BMatrix4f32 using partial pivoting.

finite inputs only; output is committed only on success.

**Returns:** FALSE for singular, non-finite, or overflowing arithmetic.

**Ownership:** pointers are borrowed; output may alias input.

**Errors:** NULL pointers assert.

### `blaze_matrix4f64_zero_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4f64_zero_make(BMatrix4f64 *out);
```

construct the zero BMatrix4f64.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix4f64_identity_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4f64_identity_make(BMatrix4f64 *out);
```

construct the identity BMatrix4f64.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix4f64_add`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4f64_add(const BMatrix4f64 *a, const BMatrix4f64 *b, BMatrix4f64 *out);
```

add BMatrix4f64 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix4f64_subtract`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4f64_subtract(const BMatrix4f64 *a, const BMatrix4f64 *b, BMatrix4f64 *out);
```

subtract BMatrix4f64 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix4f64_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4f64_multiply_scalar(const BMatrix4f64 *a, real64 scalar, BMatrix4f64 *out);
```

multiply scalar BMatrix4f64 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix4f64_multiply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4f64_multiply(const BMatrix4f64 *a, const BMatrix4f64 *b, BMatrix4f64 *out);
```

multiply BMatrix4f64 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix4f64_transpose`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4f64_transpose(const BMatrix4f64 *a, BMatrix4f64 *out);
```

transpose BMatrix4f64 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix4f64_trace_get`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_matrix4f64_trace_get(const BMatrix4f64 *matrix);
```

get the trace of BMatrix4f64.

**Returns:** sum of the diagonal.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix4f64_determinant_get`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_matrix4f64_determinant_get(const BMatrix4f64 *matrix);
```

get the algebraic determinant of BMatrix4f64.

**Returns:** determinant in the component arithmetic.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix4f64_vector_apply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4f64_vector_apply(const BMatrix4f64 *matrix, const BVector4f64 *vector, BVector4f64 *out);
```

apply BMatrix4f64 to a column vector.

**Ownership:** pointers are borrowed; out may alias vector.

**Errors:** NULL pointers assert.

### `blaze_matrix4f64_solve`

```c
extern boolean blaze_matrix4f64_solve(const BMatrix4f64 *matrix, const BVector4f64 *right, BVector4f64 *out);
```

solve a BMatrix4f64 using partial pivoting.

finite inputs only; output is committed only on success.

**Returns:** FALSE for singular, non-finite, or overflowing arithmetic.

**Ownership:** pointers are borrowed; output may alias input.

**Errors:** NULL pointers assert.

### `blaze_matrix4f64_invert`

```c
extern boolean blaze_matrix4f64_invert(const BMatrix4f64 *matrix, BMatrix4f64 *out);
```

invert a BMatrix4f64 using partial pivoting.

finite inputs only; output is committed only on success.

**Returns:** FALSE for singular, non-finite, or overflowing arithmetic.

**Ownership:** pointers are borrowed; output may alias input.

**Errors:** NULL pointers assert.

### `blaze_matrix4i8_zero_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4i8_zero_make(BMatrix4i8 *out);
```

construct the zero BMatrix4i8.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix4i8_identity_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4i8_identity_make(BMatrix4i8 *out);
```

construct the identity BMatrix4i8.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix4i8_add`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4i8_add(const BMatrix4i8 *a, const BMatrix4i8 *b, BMatrix4i8 *out);
```

add BMatrix4i8 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix4i8_subtract`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4i8_subtract(const BMatrix4i8 *a, const BMatrix4i8 *b, BMatrix4i8 *out);
```

subtract BMatrix4i8 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix4i8_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4i8_multiply_scalar(const BMatrix4i8 *a, int8 scalar, BMatrix4i8 *out);
```

multiply scalar BMatrix4i8 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix4i8_multiply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4i8_multiply(const BMatrix4i8 *a, const BMatrix4i8 *b, BMatrix4i8 *out);
```

multiply BMatrix4i8 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix4i8_transpose`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4i8_transpose(const BMatrix4i8 *a, BMatrix4i8 *out);
```

transpose BMatrix4i8 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix4i8_trace_get`

```c
static NEXUS_MAYBE_UNUSED int8 blaze_matrix4i8_trace_get(const BMatrix4i8 *matrix);
```

get the trace of BMatrix4i8.

**Returns:** sum of the diagonal.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix4i8_determinant_get`

```c
static NEXUS_MAYBE_UNUSED int8 blaze_matrix4i8_determinant_get(const BMatrix4i8 *matrix);
```

get the algebraic determinant of BMatrix4i8.

**Returns:** determinant in the component arithmetic.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix4i8_vector_apply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4i8_vector_apply(const BMatrix4i8 *matrix, const BVector4i8 *vector, BVector4i8 *out);
```

apply BMatrix4i8 to a column vector.

**Ownership:** pointers are borrowed; out may alias vector.

**Errors:** NULL pointers assert.

### `blaze_matrix4i16_zero_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4i16_zero_make(BMatrix4i16 *out);
```

construct the zero BMatrix4i16.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix4i16_identity_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4i16_identity_make(BMatrix4i16 *out);
```

construct the identity BMatrix4i16.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix4i16_add`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4i16_add(const BMatrix4i16 *a, const BMatrix4i16 *b, BMatrix4i16 *out);
```

add BMatrix4i16 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix4i16_subtract`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4i16_subtract(const BMatrix4i16 *a, const BMatrix4i16 *b, BMatrix4i16 *out);
```

subtract BMatrix4i16 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix4i16_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4i16_multiply_scalar(const BMatrix4i16 *a, int16 scalar, BMatrix4i16 *out);
```

multiply scalar BMatrix4i16 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix4i16_multiply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4i16_multiply(const BMatrix4i16 *a, const BMatrix4i16 *b, BMatrix4i16 *out);
```

multiply BMatrix4i16 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix4i16_transpose`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4i16_transpose(const BMatrix4i16 *a, BMatrix4i16 *out);
```

transpose BMatrix4i16 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix4i16_trace_get`

```c
static NEXUS_MAYBE_UNUSED int16 blaze_matrix4i16_trace_get(const BMatrix4i16 *matrix);
```

get the trace of BMatrix4i16.

**Returns:** sum of the diagonal.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix4i16_determinant_get`

```c
static NEXUS_MAYBE_UNUSED int16 blaze_matrix4i16_determinant_get(const BMatrix4i16 *matrix);
```

get the algebraic determinant of BMatrix4i16.

**Returns:** determinant in the component arithmetic.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix4i16_vector_apply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4i16_vector_apply(const BMatrix4i16 *matrix, const BVector4i16 *vector, BVector4i16 *out);
```

apply BMatrix4i16 to a column vector.

**Ownership:** pointers are borrowed; out may alias vector.

**Errors:** NULL pointers assert.

### `blaze_matrix4i32_zero_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4i32_zero_make(BMatrix4i32 *out);
```

construct the zero BMatrix4i32.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix4i32_identity_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4i32_identity_make(BMatrix4i32 *out);
```

construct the identity BMatrix4i32.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix4i32_add`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4i32_add(const BMatrix4i32 *a, const BMatrix4i32 *b, BMatrix4i32 *out);
```

add BMatrix4i32 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix4i32_subtract`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4i32_subtract(const BMatrix4i32 *a, const BMatrix4i32 *b, BMatrix4i32 *out);
```

subtract BMatrix4i32 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix4i32_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4i32_multiply_scalar(const BMatrix4i32 *a, int32 scalar, BMatrix4i32 *out);
```

multiply scalar BMatrix4i32 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix4i32_multiply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4i32_multiply(const BMatrix4i32 *a, const BMatrix4i32 *b, BMatrix4i32 *out);
```

multiply BMatrix4i32 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix4i32_transpose`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4i32_transpose(const BMatrix4i32 *a, BMatrix4i32 *out);
```

transpose BMatrix4i32 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix4i32_trace_get`

```c
static NEXUS_MAYBE_UNUSED int32 blaze_matrix4i32_trace_get(const BMatrix4i32 *matrix);
```

get the trace of BMatrix4i32.

**Returns:** sum of the diagonal.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix4i32_determinant_get`

```c
static NEXUS_MAYBE_UNUSED int32 blaze_matrix4i32_determinant_get(const BMatrix4i32 *matrix);
```

get the algebraic determinant of BMatrix4i32.

**Returns:** determinant in the component arithmetic.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix4i32_vector_apply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4i32_vector_apply(const BMatrix4i32 *matrix, const BVector4i32 *vector, BVector4i32 *out);
```

apply BMatrix4i32 to a column vector.

**Ownership:** pointers are borrowed; out may alias vector.

**Errors:** NULL pointers assert.

### `blaze_matrix4i64_zero_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4i64_zero_make(BMatrix4i64 *out);
```

construct the zero BMatrix4i64.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix4i64_identity_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4i64_identity_make(BMatrix4i64 *out);
```

construct the identity BMatrix4i64.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix4i64_add`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4i64_add(const BMatrix4i64 *a, const BMatrix4i64 *b, BMatrix4i64 *out);
```

add BMatrix4i64 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix4i64_subtract`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4i64_subtract(const BMatrix4i64 *a, const BMatrix4i64 *b, BMatrix4i64 *out);
```

subtract BMatrix4i64 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix4i64_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4i64_multiply_scalar(const BMatrix4i64 *a, int64 scalar, BMatrix4i64 *out);
```

multiply scalar BMatrix4i64 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix4i64_multiply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4i64_multiply(const BMatrix4i64 *a, const BMatrix4i64 *b, BMatrix4i64 *out);
```

multiply BMatrix4i64 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix4i64_transpose`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4i64_transpose(const BMatrix4i64 *a, BMatrix4i64 *out);
```

transpose BMatrix4i64 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix4i64_trace_get`

```c
static NEXUS_MAYBE_UNUSED int64 blaze_matrix4i64_trace_get(const BMatrix4i64 *matrix);
```

get the trace of BMatrix4i64.

**Returns:** sum of the diagonal.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix4i64_determinant_get`

```c
static NEXUS_MAYBE_UNUSED int64 blaze_matrix4i64_determinant_get(const BMatrix4i64 *matrix);
```

get the algebraic determinant of BMatrix4i64.

**Returns:** determinant in the component arithmetic.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix4i64_vector_apply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4i64_vector_apply(const BMatrix4i64 *matrix, const BVector4i64 *vector, BVector4i64 *out);
```

apply BMatrix4i64 to a column vector.

**Ownership:** pointers are borrowed; out may alias vector.

**Errors:** NULL pointers assert.

### `blaze_matrix4u8_zero_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4u8_zero_make(BMatrix4u8 *out);
```

construct the zero BMatrix4u8.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix4u8_identity_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4u8_identity_make(BMatrix4u8 *out);
```

construct the identity BMatrix4u8.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix4u8_add`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4u8_add(const BMatrix4u8 *a, const BMatrix4u8 *b, BMatrix4u8 *out);
```

add BMatrix4u8 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix4u8_subtract`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4u8_subtract(const BMatrix4u8 *a, const BMatrix4u8 *b, BMatrix4u8 *out);
```

subtract BMatrix4u8 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix4u8_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4u8_multiply_scalar(const BMatrix4u8 *a, uint8 scalar, BMatrix4u8 *out);
```

multiply scalar BMatrix4u8 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix4u8_multiply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4u8_multiply(const BMatrix4u8 *a, const BMatrix4u8 *b, BMatrix4u8 *out);
```

multiply BMatrix4u8 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix4u8_transpose`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4u8_transpose(const BMatrix4u8 *a, BMatrix4u8 *out);
```

transpose BMatrix4u8 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix4u8_trace_get`

```c
static NEXUS_MAYBE_UNUSED uint8 blaze_matrix4u8_trace_get(const BMatrix4u8 *matrix);
```

get the trace of BMatrix4u8.

**Returns:** sum of the diagonal.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix4u8_determinant_get`

```c
static NEXUS_MAYBE_UNUSED uint8 blaze_matrix4u8_determinant_get(const BMatrix4u8 *matrix);
```

get the algebraic determinant of BMatrix4u8.

**Returns:** determinant in the component arithmetic.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix4u8_vector_apply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4u8_vector_apply(const BMatrix4u8 *matrix, const BVector4u8 *vector, BVector4u8 *out);
```

apply BMatrix4u8 to a column vector.

**Ownership:** pointers are borrowed; out may alias vector.

**Errors:** NULL pointers assert.

### `blaze_matrix4u16_zero_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4u16_zero_make(BMatrix4u16 *out);
```

construct the zero BMatrix4u16.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix4u16_identity_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4u16_identity_make(BMatrix4u16 *out);
```

construct the identity BMatrix4u16.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix4u16_add`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4u16_add(const BMatrix4u16 *a, const BMatrix4u16 *b, BMatrix4u16 *out);
```

add BMatrix4u16 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix4u16_subtract`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4u16_subtract(const BMatrix4u16 *a, const BMatrix4u16 *b, BMatrix4u16 *out);
```

subtract BMatrix4u16 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix4u16_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4u16_multiply_scalar(const BMatrix4u16 *a, uint16 scalar, BMatrix4u16 *out);
```

multiply scalar BMatrix4u16 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix4u16_multiply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4u16_multiply(const BMatrix4u16 *a, const BMatrix4u16 *b, BMatrix4u16 *out);
```

multiply BMatrix4u16 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix4u16_transpose`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4u16_transpose(const BMatrix4u16 *a, BMatrix4u16 *out);
```

transpose BMatrix4u16 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix4u16_trace_get`

```c
static NEXUS_MAYBE_UNUSED uint16 blaze_matrix4u16_trace_get(const BMatrix4u16 *matrix);
```

get the trace of BMatrix4u16.

**Returns:** sum of the diagonal.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix4u16_determinant_get`

```c
static NEXUS_MAYBE_UNUSED uint16 blaze_matrix4u16_determinant_get(const BMatrix4u16 *matrix);
```

get the algebraic determinant of BMatrix4u16.

**Returns:** determinant in the component arithmetic.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix4u16_vector_apply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4u16_vector_apply(const BMatrix4u16 *matrix, const BVector4u16 *vector, BVector4u16 *out);
```

apply BMatrix4u16 to a column vector.

**Ownership:** pointers are borrowed; out may alias vector.

**Errors:** NULL pointers assert.

### `blaze_matrix4u32_zero_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4u32_zero_make(BMatrix4u32 *out);
```

construct the zero BMatrix4u32.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix4u32_identity_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4u32_identity_make(BMatrix4u32 *out);
```

construct the identity BMatrix4u32.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix4u32_add`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4u32_add(const BMatrix4u32 *a, const BMatrix4u32 *b, BMatrix4u32 *out);
```

add BMatrix4u32 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix4u32_subtract`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4u32_subtract(const BMatrix4u32 *a, const BMatrix4u32 *b, BMatrix4u32 *out);
```

subtract BMatrix4u32 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix4u32_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4u32_multiply_scalar(const BMatrix4u32 *a, uint32 scalar, BMatrix4u32 *out);
```

multiply scalar BMatrix4u32 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix4u32_multiply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4u32_multiply(const BMatrix4u32 *a, const BMatrix4u32 *b, BMatrix4u32 *out);
```

multiply BMatrix4u32 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix4u32_transpose`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4u32_transpose(const BMatrix4u32 *a, BMatrix4u32 *out);
```

transpose BMatrix4u32 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix4u32_trace_get`

```c
static NEXUS_MAYBE_UNUSED uint32 blaze_matrix4u32_trace_get(const BMatrix4u32 *matrix);
```

get the trace of BMatrix4u32.

**Returns:** sum of the diagonal.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix4u32_determinant_get`

```c
static NEXUS_MAYBE_UNUSED uint32 blaze_matrix4u32_determinant_get(const BMatrix4u32 *matrix);
```

get the algebraic determinant of BMatrix4u32.

**Returns:** determinant in the component arithmetic.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix4u32_vector_apply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4u32_vector_apply(const BMatrix4u32 *matrix, const BVector4u32 *vector, BVector4u32 *out);
```

apply BMatrix4u32 to a column vector.

**Ownership:** pointers are borrowed; out may alias vector.

**Errors:** NULL pointers assert.

### `blaze_matrix4u64_zero_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4u64_zero_make(BMatrix4u64 *out);
```

construct the zero BMatrix4u64.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix4u64_identity_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4u64_identity_make(BMatrix4u64 *out);
```

construct the identity BMatrix4u64.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix4u64_add`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4u64_add(const BMatrix4u64 *a, const BMatrix4u64 *b, BMatrix4u64 *out);
```

add BMatrix4u64 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix4u64_subtract`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4u64_subtract(const BMatrix4u64 *a, const BMatrix4u64 *b, BMatrix4u64 *out);
```

subtract BMatrix4u64 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix4u64_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4u64_multiply_scalar(const BMatrix4u64 *a, uint64 scalar, BMatrix4u64 *out);
```

multiply scalar BMatrix4u64 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix4u64_multiply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4u64_multiply(const BMatrix4u64 *a, const BMatrix4u64 *b, BMatrix4u64 *out);
```

multiply BMatrix4u64 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix4u64_transpose`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4u64_transpose(const BMatrix4u64 *a, BMatrix4u64 *out);
```

transpose BMatrix4u64 values.

**Ownership:** pointers are borrowed; out may alias either input.

**Errors:** NULL pointers assert.

### `blaze_matrix4u64_trace_get`

```c
static NEXUS_MAYBE_UNUSED uint64 blaze_matrix4u64_trace_get(const BMatrix4u64 *matrix);
```

get the trace of BMatrix4u64.

**Returns:** sum of the diagonal.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix4u64_determinant_get`

```c
static NEXUS_MAYBE_UNUSED uint64 blaze_matrix4u64_determinant_get(const BMatrix4u64 *matrix);
```

get the algebraic determinant of BMatrix4u64.

**Returns:** determinant in the component arithmetic.

**Ownership:** matrix is borrowed.

**Errors:** NULL matrix asserts.

### `blaze_matrix4u64_vector_apply`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4u64_vector_apply(const BMatrix4u64 *matrix, const BVector4u64 *vector, BVector4u64 *out);
```

apply BMatrix4u64 to a column vector.

**Ownership:** pointers are borrowed; out may alias vector.

**Errors:** NULL pointers assert.

### `blaze_matrix2f_solve`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_matrix2f_solve(const BMatrix2f *matrix, const BVector2f *right, BVector2f *out);
```

solve a BMatrix2f using partial pivoting.

finite inputs only; output is committed only on success.

**Returns:** FALSE for singular, non-finite, or overflowing arithmetic.

**Ownership:** pointers are borrowed; output may alias input.

**Errors:** NULL pointers assert.

### `blaze_matrix2f_invert`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_matrix2f_invert(const BMatrix2f *matrix, BMatrix2f *out);
```

invert a BMatrix2f using partial pivoting.

finite inputs only; output is committed only on success.

**Returns:** FALSE for singular, non-finite, or overflowing arithmetic.

**Ownership:** pointers are borrowed; output may alias input.

**Errors:** NULL pointers assert.

### `blaze_matrix3f_solve`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_matrix3f_solve(const BMatrix3f *matrix, const BVector3f *right, BVector3f *out);
```

solve a BMatrix3f using partial pivoting.

finite inputs only; output is committed only on success.

**Returns:** FALSE for singular, non-finite, or overflowing arithmetic.

**Ownership:** pointers are borrowed; output may alias input.

**Errors:** NULL pointers assert.

### `blaze_matrix3f_invert`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_matrix3f_invert(const BMatrix3f *matrix, BMatrix3f *out);
```

invert a BMatrix3f using partial pivoting.

finite inputs only; output is committed only on success.

**Returns:** FALSE for singular, non-finite, or overflowing arithmetic.

**Ownership:** pointers are borrowed; output may alias input.

**Errors:** NULL pointers assert.

### `blaze_matrix4f_solve`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_matrix4f_solve(const BMatrix4f *matrix, const BVector4f *right, BVector4f *out);
```

solve a BMatrix4f using partial pivoting.

finite inputs only; output is committed only on success.

**Returns:** FALSE for singular, non-finite, or overflowing arithmetic.

**Ownership:** pointers are borrowed; output may alias input.

**Errors:** NULL pointers assert.

### `blaze_matrix4f_invert`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_matrix4f_invert(const BMatrix4f *matrix, BMatrix4f *out);
```

invert a BMatrix4f using partial pivoting.

finite inputs only; output is committed only on success.

**Returns:** FALSE for singular, non-finite, or overflowing arithmetic.

**Ownership:** pointers are borrowed; output may alias input.

**Errors:** NULL pointers assert.

## QUATERNIONS

### `B_QUATERNION`

```c
#define B_QUATERNION(component_type, label) ...
```

BQuaternion values with the selected component type.

Hamilton quaternions representing right-handed rotations.

x/y/z are the imaginary components and w is real. multiply(a,b)
applies b first. Rotation requires a unit quaternion; normalize first.
Values own no resources. Axis-angle construction normalizes the axis
and rejects zero/non-finite axes or angles without modifying output.

### `blaze_quaternionf_make`

```c
static NEXUS_MAYBE_UNUSED BQuaternionf blaze_quaternionf_make(f_real x, f_real y, f_real z, f_real w);
```

construct a BQuaternionf.

### `blaze_quaternionf_identity_make`

```c
static NEXUS_MAYBE_UNUSED BQuaternionf blaze_quaternionf_identity_make(void);
```

construct the identity BQuaternionf.

### `blaze_quaternionf_conjugate`

```c
static NEXUS_MAYBE_UNUSED BQuaternionf blaze_quaternionf_conjugate(BQuaternionf quaternion);
```

conjugate BQuaternionf.

### `blaze_quaternionf_dot`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_quaternionf_dot(BQuaternionf a, BQuaternionf b);
```

compute the dot product of BQuaternionf values.

### `blaze_quaternionf_multiply`

```c
static NEXUS_MAYBE_UNUSED BQuaternionf blaze_quaternionf_multiply(BQuaternionf a, BQuaternionf b);
```

compute the Hamilton product of BQuaternionf values.

### `blaze_quaternionf_normalize`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_quaternionf_normalize(BQuaternionf quaternion, BQuaternionf *out);
```

normalize BQuaternionf without overflowing its length.

**Returns:** FALSE for zero/non-finite input, preserving out.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_quaternionf_axis_angle_make`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_quaternionf_axis_angle_make(BVector3f axis, f_real angle, BQuaternionf *out);
```

construct a BQuaternionf rotation from an axis and radians.

**Returns:** FALSE for invalid axis/angle, preserving out.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_quaternionf_vector_apply`

```c
static NEXUS_MAYBE_UNUSED BVector3f blaze_quaternionf_vector_apply(BQuaternionf quaternion, BVector3f vector);
```

rotate a vector by a unit BQuaternionf.

### `blaze_quaternionf32_make`

```c
static NEXUS_MAYBE_UNUSED BQuaternionf32 blaze_quaternionf32_make(real32 x, real32 y, real32 z, real32 w);
```

construct a BQuaternionf32.

### `blaze_quaternionf32_identity_make`

```c
static NEXUS_MAYBE_UNUSED BQuaternionf32 blaze_quaternionf32_identity_make(void);
```

construct the identity BQuaternionf32.

### `blaze_quaternionf32_conjugate`

```c
static NEXUS_MAYBE_UNUSED BQuaternionf32 blaze_quaternionf32_conjugate(BQuaternionf32 quaternion);
```

conjugate BQuaternionf32.

### `blaze_quaternionf32_dot`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_quaternionf32_dot(BQuaternionf32 a, BQuaternionf32 b);
```

compute the dot product of BQuaternionf32 values.

### `blaze_quaternionf32_multiply`

```c
static NEXUS_MAYBE_UNUSED BQuaternionf32 blaze_quaternionf32_multiply(BQuaternionf32 a, BQuaternionf32 b);
```

compute the Hamilton product of BQuaternionf32 values.

### `blaze_quaternionf32_normalize`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_quaternionf32_normalize(BQuaternionf32 quaternion, BQuaternionf32 *out);
```

normalize BQuaternionf32 without overflowing its length.

**Returns:** FALSE for zero/non-finite input, preserving out.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_quaternionf32_axis_angle_make`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_quaternionf32_axis_angle_make(BVector3f32 axis, real32 angle, BQuaternionf32 *out);
```

construct a BQuaternionf32 rotation from an axis and radians.

**Returns:** FALSE for invalid axis/angle, preserving out.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_quaternionf32_vector_apply`

```c
static NEXUS_MAYBE_UNUSED BVector3f32 blaze_quaternionf32_vector_apply(BQuaternionf32 quaternion, BVector3f32 vector);
```

rotate a vector by a unit BQuaternionf32.

### `blaze_quaternionf64_make`

```c
static NEXUS_MAYBE_UNUSED BQuaternionf64 blaze_quaternionf64_make(real64 x, real64 y, real64 z, real64 w);
```

construct a BQuaternionf64.

### `blaze_quaternionf64_identity_make`

```c
static NEXUS_MAYBE_UNUSED BQuaternionf64 blaze_quaternionf64_identity_make(void);
```

construct the identity BQuaternionf64.

### `blaze_quaternionf64_conjugate`

```c
static NEXUS_MAYBE_UNUSED BQuaternionf64 blaze_quaternionf64_conjugate(BQuaternionf64 quaternion);
```

conjugate BQuaternionf64.

### `blaze_quaternionf64_dot`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_quaternionf64_dot(BQuaternionf64 a, BQuaternionf64 b);
```

compute the dot product of BQuaternionf64 values.

### `blaze_quaternionf64_multiply`

```c
static NEXUS_MAYBE_UNUSED BQuaternionf64 blaze_quaternionf64_multiply(BQuaternionf64 a, BQuaternionf64 b);
```

compute the Hamilton product of BQuaternionf64 values.

### `blaze_quaternionf64_normalize`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_quaternionf64_normalize(BQuaternionf64 quaternion, BQuaternionf64 *out);
```

normalize BQuaternionf64 without overflowing its length.

**Returns:** FALSE for zero/non-finite input, preserving out.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_quaternionf64_axis_angle_make`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_quaternionf64_axis_angle_make(BVector3f64 axis, real64 angle, BQuaternionf64 *out);
```

construct a BQuaternionf64 rotation from an axis and radians.

**Returns:** FALSE for invalid axis/angle, preserving out.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_quaternionf64_vector_apply`

```c
static NEXUS_MAYBE_UNUSED BVector3f64 blaze_quaternionf64_vector_apply(BQuaternionf64 quaternion, BVector3f64 vector);
```

rotate a vector by a unit BQuaternionf64.

## ROTATIONS AND TRANSFORMS

### `blaze_quaternionf_nlerp`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_quaternionf_nlerp(BQuaternionf a, BQuaternionf b, f_real weight, BQuaternionf *out);
```

normalized linear interpolation of BQuaternionf rotations along the shortest arc.

Inputs should be unit quaternions. weight 0 yields a and 1 yields b (up to
sign); weights outside \[0, 1\] extrapolate. Cheaper than slerp but the
angular speed is not constant.

**Returns:** FALSE for non-finite input or a zero-length blend, preserving out.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_quaternionf_slerp`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_quaternionf_slerp(BQuaternionf a, BQuaternionf b, f_real weight, BQuaternionf *out);
```

spherical linear interpolation of BQuaternionf rotations along the shortest arc.

Inputs should be unit quaternions. The angular speed is constant in weight;
nearly parallel inputs fall back to nlerp. weight 0 yields a and 1 yields b
(up to sign); weights outside \[0, 1\] extrapolate.

**Returns:** FALSE for non-finite input or a zero-length blend, preserving out.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_quaternionf_matrix3_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_quaternionf_matrix3_make(BQuaternionf quaternion, BMatrix3f *out);
```

build the BMatrix3f rotation matrix of a unit BQuaternionf.

the matrix acts on column vectors; normalize the quaternion first.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_quaternionf_from_matrix3`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_quaternionf_from_matrix3(const BMatrix3f *matrix, BQuaternionf *out);
```

recover the unit BQuaternionf of a BMatrix3f rotation.

the matrix should be orthonormal with determinant one; the result is normalized.

**Returns:** FALSE for non-finite input or a degenerate matrix, preserving out.

**Ownership:** pointers are borrowed.

**Errors:** NULL pointers assert.

### `blaze_quaternionf_euler_make`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_quaternionf_euler_make(f_real x_angle, f_real y_angle, f_real z_angle, BQuaternionf *out);
```

build a BQuaternionf from rotations about x, then y, then z (fixed axes), in radians.

equals multiply(about_z, multiply(about_y, about_x)); the x rotation applies first.

**Returns:** FALSE for non-finite angles, preserving out.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_quaternionf_euler_get`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_quaternionf_euler_get(BQuaternionf quaternion, BVector3f *out);
```

recover the x, y and z angles (radians) that blaze_quaternionf_euler_make would turn into this unit quaternion.

the y angle lies in \[-pi/2, pi/2\]; at the poles the x and z angles are not unique.

**Returns:** FALSE for non-finite input, preserving out.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_quaternionf_rotation_between`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_quaternionf_rotation_between(BVector3f source, BVector3f target, BQuaternionf *out);
```

the shortest-arc unit BQuaternionf that turns direction source onto direction target.

both vectors are normalized first; opposite directions yield a half turn about an axis perpendicular to source.

**Returns:** FALSE for zero or non-finite vectors, preserving out.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix4f_translation_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4f_translation_make(BVector3f translation, BMatrix4f *out);
```

construct the BMatrix4f that translates column points by translation.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix4f_scale_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4f_scale_make(BVector3f scale, BMatrix4f *out);
```

construct the BMatrix4f that scales each axis by the matching component of scale.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix4f_rotation_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4f_rotation_make(BQuaternionf rotation, BMatrix4f *out);
```

construct the BMatrix4f rotation of a unit BQuaternionf.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix4f_compose`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4f_compose(BVector3f translation, BQuaternionf rotation, BVector3f scale, BMatrix4f *out);
```

compose translation, rotation and scale into one BMatrix4f (translate after rotate after scale).

rotation must be a unit quaternion. Column points map to translation + rotation \* (scale \* point).

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix4f_decompose`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_matrix4f_decompose(const BMatrix4f *matrix, BVector3f *out_translation, BQuaternionf *out_rotation,
                                                           BVector3f *out_scale);
```

split a BMatrix4f made of translation, rotation and scale (no shear, no projection) into its parts.

a negative determinant becomes a negative x scale. The rotation is a unit quaternion.

**Returns:** FALSE for non-finite input or a zero scale axis, preserving every output.

**Ownership:** pointers are borrowed.

**Errors:** NULL pointers assert.

### `blaze_matrix4f_point_apply`

```c
static NEXUS_MAYBE_UNUSED BVector3f blaze_matrix4f_point_apply(const BMatrix4f *matrix, BVector3f point);
```

transform a point by a BMatrix4f as a column vector with w = 1, ignoring the last row.

exact for affine matrices; use blaze_matrix4f_point_project for projections.

**Errors:** NULL matrix asserts.

### `blaze_matrix4f_direction_apply`

```c
static NEXUS_MAYBE_UNUSED BVector3f blaze_matrix4f_direction_apply(const BMatrix4f *matrix, BVector3f direction);
```

transform a direction by a BMatrix4f as a column vector with w = 0 (no translation).

**Errors:** NULL matrix asserts.

### `blaze_matrix4f_point_project`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_matrix4f_point_project(const BMatrix4f *matrix, BVector3f point, BVector3f *out);
```

transform a point by a BMatrix4f with w = 1 and divide by the resulting w.

**Returns:** FALSE when the resulting w is zero or not finite, preserving out.

**Ownership:** pointers are borrowed.

**Errors:** NULL pointers assert.

### `blaze_matrix4f_look_at`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_matrix4f_look_at(BVector3f eye, BVector3f target, BVector3f up, BMatrix4f *out);
```

construct a right-handed view BMatrix4f that looks from eye towards target (camera looks along -z, y up).

**Returns:** FALSE when eye equals target, up is zero or parallel to the view direction, or an input is not finite; out is preserved.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix4f_perspective`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_matrix4f_perspective(f_real fov_y, f_real aspect, f_real near_plane, f_real far_plane, BMatrix4f *out);
```

construct a right-handed perspective BMatrix4f mapping view depth -near_plane..-far_plane to clip depth 0..1.

vertical field of view in radians; aspect is width over height; y is up.

**Returns:** FALSE unless 0 \< fov \< pi, aspect > 0 and 0 \< near_plane \< far_plane, all finite; out is preserved.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix4f_orthographic`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_matrix4f_orthographic(f_real left, f_real right, f_real bottom, f_real top, f_real near_plane,
                                                              f_real far_plane, BMatrix4f *out);
```

construct a right-handed orthographic BMatrix4f mapping view depth -near_plane..-far_plane to clip depth 0..1.

**Returns:** FALSE for an empty or non-finite volume (right == left, top == bottom, near_plane == far_plane); out is preserved.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_quaternionf32_nlerp`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_quaternionf32_nlerp(BQuaternionf32 a, BQuaternionf32 b, real32 weight, BQuaternionf32 *out);
```

normalized linear interpolation of BQuaternionf32 rotations along the shortest arc.

Inputs should be unit quaternions. weight 0 yields a and 1 yields b (up to
sign); weights outside \[0, 1\] extrapolate. Cheaper than slerp but the
angular speed is not constant.

**Returns:** FALSE for non-finite input or a zero-length blend, preserving out.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_quaternionf32_slerp`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_quaternionf32_slerp(BQuaternionf32 a, BQuaternionf32 b, real32 weight, BQuaternionf32 *out);
```

spherical linear interpolation of BQuaternionf32 rotations along the shortest arc.

Inputs should be unit quaternions. The angular speed is constant in weight;
nearly parallel inputs fall back to nlerp. weight 0 yields a and 1 yields b
(up to sign); weights outside \[0, 1\] extrapolate.

**Returns:** FALSE for non-finite input or a zero-length blend, preserving out.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_quaternionf32_matrix3_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_quaternionf32_matrix3_make(BQuaternionf32 quaternion, BMatrix3f32 *out);
```

build the BMatrix3f32 rotation matrix of a unit BQuaternionf32.

the matrix acts on column vectors; normalize the quaternion first.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_quaternionf32_from_matrix3`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_quaternionf32_from_matrix3(const BMatrix3f32 *matrix, BQuaternionf32 *out);
```

recover the unit BQuaternionf32 of a BMatrix3f32 rotation.

the matrix should be orthonormal with determinant one; the result is normalized.

**Returns:** FALSE for non-finite input or a degenerate matrix, preserving out.

**Ownership:** pointers are borrowed.

**Errors:** NULL pointers assert.

### `blaze_quaternionf32_euler_make`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_quaternionf32_euler_make(real32 x_angle, real32 y_angle, real32 z_angle, BQuaternionf32 *out);
```

build a BQuaternionf32 from rotations about x, then y, then z (fixed axes), in radians.

equals multiply(about_z, multiply(about_y, about_x)); the x rotation applies first.

**Returns:** FALSE for non-finite angles, preserving out.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_quaternionf32_euler_get`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_quaternionf32_euler_get(BQuaternionf32 quaternion, BVector3f32 *out);
```

recover the x, y and z angles (radians) that blaze_quaternionf32_euler_make would turn into this unit quaternion.

the y angle lies in \[-pi/2, pi/2\]; at the poles the x and z angles are not unique.

**Returns:** FALSE for non-finite input, preserving out.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_quaternionf32_rotation_between`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_quaternionf32_rotation_between(BVector3f32 source, BVector3f32 target, BQuaternionf32 *out);
```

the shortest-arc unit BQuaternionf32 that turns direction source onto direction target.

both vectors are normalized first; opposite directions yield a half turn about an axis perpendicular to source.

**Returns:** FALSE for zero or non-finite vectors, preserving out.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix4f32_translation_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4f32_translation_make(BVector3f32 translation, BMatrix4f32 *out);
```

construct the BMatrix4f32 that translates column points by translation.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix4f32_scale_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4f32_scale_make(BVector3f32 scale, BMatrix4f32 *out);
```

construct the BMatrix4f32 that scales each axis by the matching component of scale.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix4f32_rotation_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4f32_rotation_make(BQuaternionf32 rotation, BMatrix4f32 *out);
```

construct the BMatrix4f32 rotation of a unit BQuaternionf32.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix4f32_compose`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4f32_compose(BVector3f32 translation, BQuaternionf32 rotation, BVector3f32 scale, BMatrix4f32 *out);
```

compose translation, rotation and scale into one BMatrix4f32 (translate after rotate after scale).

rotation must be a unit quaternion. Column points map to translation + rotation \* (scale \* point).

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix4f32_decompose`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_matrix4f32_decompose(const BMatrix4f32 *matrix, BVector3f32 *out_translation, BQuaternionf32 *out_rotation,
                                                             BVector3f32 *out_scale);
```

split a BMatrix4f32 made of translation, rotation and scale (no shear, no projection) into its parts.

a negative determinant becomes a negative x scale. The rotation is a unit quaternion.

**Returns:** FALSE for non-finite input or a zero scale axis, preserving every output.

**Ownership:** pointers are borrowed.

**Errors:** NULL pointers assert.

### `blaze_matrix4f32_point_apply`

```c
static NEXUS_MAYBE_UNUSED BVector3f32 blaze_matrix4f32_point_apply(const BMatrix4f32 *matrix, BVector3f32 point);
```

transform a point by a BMatrix4f32 as a column vector with w = 1, ignoring the last row.

exact for affine matrices; use blaze_matrix4f32_point_project for projections.

**Errors:** NULL matrix asserts.

### `blaze_matrix4f32_direction_apply`

```c
static NEXUS_MAYBE_UNUSED BVector3f32 blaze_matrix4f32_direction_apply(const BMatrix4f32 *matrix, BVector3f32 direction);
```

transform a direction by a BMatrix4f32 as a column vector with w = 0 (no translation).

**Errors:** NULL matrix asserts.

### `blaze_matrix4f32_point_project`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_matrix4f32_point_project(const BMatrix4f32 *matrix, BVector3f32 point, BVector3f32 *out);
```

transform a point by a BMatrix4f32 with w = 1 and divide by the resulting w.

**Returns:** FALSE when the resulting w is zero or not finite, preserving out.

**Ownership:** pointers are borrowed.

**Errors:** NULL pointers assert.

### `blaze_matrix4f32_look_at`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_matrix4f32_look_at(BVector3f32 eye, BVector3f32 target, BVector3f32 up, BMatrix4f32 *out);
```

construct a right-handed view BMatrix4f32 that looks from eye towards target (camera looks along -z, y up).

**Returns:** FALSE when eye equals target, up is zero or parallel to the view direction, or an input is not finite; out is preserved.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix4f32_perspective`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_matrix4f32_perspective(real32 fov_y, real32 aspect, real32 near_plane, real32 far_plane, BMatrix4f32 *out);
```

construct a right-handed perspective BMatrix4f32 mapping view depth -near_plane..-far_plane to clip depth 0..1.

vertical field of view in radians; aspect is width over height; y is up.

**Returns:** FALSE unless 0 \< fov \< pi, aspect > 0 and 0 \< near_plane \< far_plane, all finite; out is preserved.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix4f32_orthographic`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_matrix4f32_orthographic(real32 left, real32 right, real32 bottom, real32 top, real32 near_plane,
                                                                real32 far_plane, BMatrix4f32 *out);
```

construct a right-handed orthographic BMatrix4f32 mapping view depth -near_plane..-far_plane to clip depth 0..1.

**Returns:** FALSE for an empty or non-finite volume (right == left, top == bottom, near_plane == far_plane); out is preserved.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_quaternionf64_nlerp`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_quaternionf64_nlerp(BQuaternionf64 a, BQuaternionf64 b, real64 weight, BQuaternionf64 *out);
```

normalized linear interpolation of BQuaternionf64 rotations along the shortest arc.

Inputs should be unit quaternions. weight 0 yields a and 1 yields b (up to
sign); weights outside \[0, 1\] extrapolate. Cheaper than slerp but the
angular speed is not constant.

**Returns:** FALSE for non-finite input or a zero-length blend, preserving out.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_quaternionf64_slerp`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_quaternionf64_slerp(BQuaternionf64 a, BQuaternionf64 b, real64 weight, BQuaternionf64 *out);
```

spherical linear interpolation of BQuaternionf64 rotations along the shortest arc.

Inputs should be unit quaternions. The angular speed is constant in weight;
nearly parallel inputs fall back to nlerp. weight 0 yields a and 1 yields b
(up to sign); weights outside \[0, 1\] extrapolate.

**Returns:** FALSE for non-finite input or a zero-length blend, preserving out.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_quaternionf64_matrix3_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_quaternionf64_matrix3_make(BQuaternionf64 quaternion, BMatrix3f64 *out);
```

build the BMatrix3f64 rotation matrix of a unit BQuaternionf64.

the matrix acts on column vectors; normalize the quaternion first.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_quaternionf64_from_matrix3`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_quaternionf64_from_matrix3(const BMatrix3f64 *matrix, BQuaternionf64 *out);
```

recover the unit BQuaternionf64 of a BMatrix3f64 rotation.

the matrix should be orthonormal with determinant one; the result is normalized.

**Returns:** FALSE for non-finite input or a degenerate matrix, preserving out.

**Ownership:** pointers are borrowed.

**Errors:** NULL pointers assert.

### `blaze_quaternionf64_euler_make`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_quaternionf64_euler_make(real64 x_angle, real64 y_angle, real64 z_angle, BQuaternionf64 *out);
```

build a BQuaternionf64 from rotations about x, then y, then z (fixed axes), in radians.

equals multiply(about_z, multiply(about_y, about_x)); the x rotation applies first.

**Returns:** FALSE for non-finite angles, preserving out.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_quaternionf64_euler_get`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_quaternionf64_euler_get(BQuaternionf64 quaternion, BVector3f64 *out);
```

recover the x, y and z angles (radians) that blaze_quaternionf64_euler_make would turn into this unit quaternion.

the y angle lies in \[-pi/2, pi/2\]; at the poles the x and z angles are not unique.

**Returns:** FALSE for non-finite input, preserving out.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_quaternionf64_rotation_between`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_quaternionf64_rotation_between(BVector3f64 source, BVector3f64 target, BQuaternionf64 *out);
```

the shortest-arc unit BQuaternionf64 that turns direction source onto direction target.

both vectors are normalized first; opposite directions yield a half turn about an axis perpendicular to source.

**Returns:** FALSE for zero or non-finite vectors, preserving out.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix4f64_translation_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4f64_translation_make(BVector3f64 translation, BMatrix4f64 *out);
```

construct the BMatrix4f64 that translates column points by translation.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix4f64_scale_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4f64_scale_make(BVector3f64 scale, BMatrix4f64 *out);
```

construct the BMatrix4f64 that scales each axis by the matching component of scale.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix4f64_rotation_make`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4f64_rotation_make(BQuaternionf64 rotation, BMatrix4f64 *out);
```

construct the BMatrix4f64 rotation of a unit BQuaternionf64.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix4f64_compose`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrix4f64_compose(BVector3f64 translation, BQuaternionf64 rotation, BVector3f64 scale, BMatrix4f64 *out);
```

compose translation, rotation and scale into one BMatrix4f64 (translate after rotate after scale).

rotation must be a unit quaternion. Column points map to translation + rotation \* (scale \* point).

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix4f64_decompose`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_matrix4f64_decompose(const BMatrix4f64 *matrix, BVector3f64 *out_translation, BQuaternionf64 *out_rotation,
                                                             BVector3f64 *out_scale);
```

split a BMatrix4f64 made of translation, rotation and scale (no shear, no projection) into its parts.

a negative determinant becomes a negative x scale. The rotation is a unit quaternion.

**Returns:** FALSE for non-finite input or a zero scale axis, preserving every output.

**Ownership:** pointers are borrowed.

**Errors:** NULL pointers assert.

### `blaze_matrix4f64_point_apply`

```c
static NEXUS_MAYBE_UNUSED BVector3f64 blaze_matrix4f64_point_apply(const BMatrix4f64 *matrix, BVector3f64 point);
```

transform a point by a BMatrix4f64 as a column vector with w = 1, ignoring the last row.

exact for affine matrices; use blaze_matrix4f64_point_project for projections.

**Errors:** NULL matrix asserts.

### `blaze_matrix4f64_direction_apply`

```c
static NEXUS_MAYBE_UNUSED BVector3f64 blaze_matrix4f64_direction_apply(const BMatrix4f64 *matrix, BVector3f64 direction);
```

transform a direction by a BMatrix4f64 as a column vector with w = 0 (no translation).

**Errors:** NULL matrix asserts.

### `blaze_matrix4f64_point_project`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_matrix4f64_point_project(const BMatrix4f64 *matrix, BVector3f64 point, BVector3f64 *out);
```

transform a point by a BMatrix4f64 with w = 1 and divide by the resulting w.

**Returns:** FALSE when the resulting w is zero or not finite, preserving out.

**Ownership:** pointers are borrowed.

**Errors:** NULL pointers assert.

### `blaze_matrix4f64_look_at`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_matrix4f64_look_at(BVector3f64 eye, BVector3f64 target, BVector3f64 up, BMatrix4f64 *out);
```

construct a right-handed view BMatrix4f64 that looks from eye towards target (camera looks along -z, y up).

**Returns:** FALSE when eye equals target, up is zero or parallel to the view direction, or an input is not finite; out is preserved.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix4f64_perspective`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_matrix4f64_perspective(real64 fov_y, real64 aspect, real64 near_plane, real64 far_plane, BMatrix4f64 *out);
```

construct a right-handed perspective BMatrix4f64 mapping view depth -near_plane..-far_plane to clip depth 0..1.

vertical field of view in radians; aspect is width over height; y is up.

**Returns:** FALSE unless 0 \< fov \< pi, aspect > 0 and 0 \< near_plane \< far_plane, all finite; out is preserved.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

### `blaze_matrix4f64_orthographic`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_matrix4f64_orthographic(real64 left, real64 right, real64 bottom, real64 top, real64 near_plane,
                                                                real64 far_plane, BMatrix4f64 *out);
```

construct a right-handed orthographic BMatrix4f64 mapping view depth -near_plane..-far_plane to clip depth 0..1.

**Returns:** FALSE for an empty or non-finite volume (right == left, top == bottom, near_plane == far_plane); out is preserved.

**Ownership:** out is borrowed.

**Errors:** NULL out asserts.

## BOUNDS, RAYS AND TRIANGLES

### `B_AABB3`

```c
#define B_AABB3(label) ...
```

axis-aligned 3D box (BAabb3) and ray (BRay3) values with the selected component type.

A box is valid when min \<= max on every axis. The empty box has min above
max, so that expanding it by a point yields that point's box. A ray's
direction need not be unit length; intersection parameters are in units of
the direction.

### `blaze_aabb3f_make`

```c
static NEXUS_MAYBE_UNUSED BAabb3f blaze_aabb3f_make(BVector3f minimum, BVector3f maximum);
```

construct a BAabb3f from its corners.

the box is valid when minimum \<= maximum on every axis.

### `blaze_aabb3f_empty_make`

```c
static NEXUS_MAYBE_UNUSED BAabb3f blaze_aabb3f_empty_make(void);
```

construct the empty BAabb3f, which expanding by a point turns into that point's box.

### `blaze_aabb3f_is_valid`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_aabb3f_is_valid(BAabb3f box);
```

whether a BAabb3f has minimum \<= maximum on every axis (NaN is invalid).

### `blaze_aabb3f_expand_point`

```c
static NEXUS_MAYBE_UNUSED BAabb3f blaze_aabb3f_expand_point(BAabb3f box, BVector3f point);
```

the smallest BAabb3f containing a box and a point.

### `blaze_aabb3f_union`

```c
static NEXUS_MAYBE_UNUSED BAabb3f blaze_aabb3f_union(BAabb3f a, BAabb3f b);
```

the smallest BAabb3f containing both boxes.

### `blaze_aabb3f_center_get`

```c
static NEXUS_MAYBE_UNUSED BVector3f blaze_aabb3f_center_get(BAabb3f box);
```

the centre of a valid BAabb3f.

### `blaze_aabb3f_extent_get`

```c
static NEXUS_MAYBE_UNUSED BVector3f blaze_aabb3f_extent_get(BAabb3f box);
```

the size (maximum minus minimum) of a valid BAabb3f.

### `blaze_aabb3f_surface_area_get`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_aabb3f_surface_area_get(BAabb3f box);
```

the surface area of a BAabb3f, zero for an invalid or empty box.

### `blaze_aabb3f_contains_point`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_aabb3f_contains_point(BAabb3f box, BVector3f point);
```

whether a BAabb3f contains a point, boundary included.

### `blaze_aabb3f_overlaps`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_aabb3f_overlaps(BAabb3f a, BAabb3f b);
```

whether two BAabb3f boxes share at least a boundary point.

### `blaze_aabb3f_transform`

```c
static NEXUS_MAYBE_UNUSED BAabb3f blaze_aabb3f_transform(BAabb3f box, const BMatrix4f *matrix);
```

the BAabb3f bounding a valid box after an affine BMatrix4f transform (Arvo's method, exact for affine matrices).

**Errors:** NULL matrix asserts.

### `blaze_ray3f_make`

```c
static NEXUS_MAYBE_UNUSED BRay3f blaze_ray3f_make(BVector3f origin, BVector3f direction);
```

construct a BRay3f from an origin and a direction (not required to be unit length).

### `blaze_ray3f_point_get`

```c
static NEXUS_MAYBE_UNUSED BVector3f blaze_ray3f_point_get(BRay3f ray, f_real distance);
```

the point origin + direction \* distance along a BRay3f.

### `blaze_ray3f_aabb3_intersect`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_ray3f_aabb3_intersect(BRay3f ray, BAabb3f box, f_real t_min, f_real t_max, f_real *out_t_near);
```

intersect a BRay3f with a BAabb3f over the interval \[t_min, t_max\] (slab test).

a zero direction component is handled through IEEE infinities; an origin exactly on a slab boundary of a parallel axis counts as inside. out_t_near is the entry parameter, at least t_min.

**Returns:** FALSE when the ray misses the box inside the interval, preserving out_t_near.

**Ownership:** out_t_near is borrowed.

**Errors:** NULL out_t_near asserts.

### `blaze_ray3f_triangle_intersect`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_ray3f_triangle_intersect(BRay3f ray, BVector3f a, BVector3f b, BVector3f c, f_real t_min, f_real t_max,
                                                                 f_real *out_t, f_real *out_u, f_real *out_v);
```

intersect a BRay3f with the triangle a, b, c (Moller-Trumbore, both sides) over \[t_min, t_max\].

out_u and out_v are the barycentric weights of b and c; the hit point is a + u (b - a) + v (c - a).

**Returns:** FALSE for a miss, a ray parallel to the triangle or a hit outside the interval, preserving the outputs.

**Ownership:** outputs are borrowed.

**Errors:** NULL outputs assert.

### `blaze_ray3f_sphere_intersect`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_ray3f_sphere_intersect(BRay3f ray, BVector3f center, f_real radius, f_real t_min, f_real t_max,
                                                               f_real *out_t);
```

intersect a BRay3f with a sphere over \[t_min, t_max\], returning the nearest hit inside the interval.

**Returns:** FALSE for a miss or a zero direction, preserving out_t.

**Ownership:** out_t is borrowed.

**Errors:** NULL out_t asserts.

### `blaze_triangle3f_normal_get`

```c
static NEXUS_MAYBE_UNUSED BVector3f blaze_triangle3f_normal_get(BVector3f a, BVector3f b, BVector3f c);
```

the unnormalized normal (b - a) x (c - a) of a triangle; its length is twice the area.

### `blaze_triangle3f_area_get`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_triangle3f_area_get(BVector3f a, BVector3f b, BVector3f c);
```

the area of a triangle.

### `blaze_triangle3f_barycentric_get`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_triangle3f_barycentric_get(BVector3f point, BVector3f a, BVector3f b, BVector3f c, f_real *out_u,
                                                                   f_real *out_v, f_real *out_w);
```

the barycentric weights of the projection of a point onto the plane of triangle a, b, c.

point = u a + v b + w c with u + v + w = 1.

**Returns:** FALSE for a degenerate triangle, preserving the outputs.

**Ownership:** outputs are borrowed.

**Errors:** NULL outputs assert.

### `blaze_triangle3f_closest_point_get`

```c
static NEXUS_MAYBE_UNUSED BVector3f blaze_triangle3f_closest_point_get(BVector3f point, BVector3f a, BVector3f b, BVector3f c);
```

the point of triangle a, b, c closest to a point (Ericson, Real-Time Collision Detection 5.1.5).

### `blaze_segment3f_closest_point_get`

```c
static NEXUS_MAYBE_UNUSED BVector3f blaze_segment3f_closest_point_get(BVector3f point, BVector3f a, BVector3f b);
```

the point of segment a, b closest to a point; a degenerate segment yields a.

### `blaze_aabb3f32_make`

```c
static NEXUS_MAYBE_UNUSED BAabb3f32 blaze_aabb3f32_make(BVector3f32 minimum, BVector3f32 maximum);
```

construct a BAabb3f32 from its corners.

the box is valid when minimum \<= maximum on every axis.

### `blaze_aabb3f32_empty_make`

```c
static NEXUS_MAYBE_UNUSED BAabb3f32 blaze_aabb3f32_empty_make(void);
```

construct the empty BAabb3f32, which expanding by a point turns into that point's box.

### `blaze_aabb3f32_is_valid`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_aabb3f32_is_valid(BAabb3f32 box);
```

whether a BAabb3f32 has minimum \<= maximum on every axis (NaN is invalid).

### `blaze_aabb3f32_expand_point`

```c
static NEXUS_MAYBE_UNUSED BAabb3f32 blaze_aabb3f32_expand_point(BAabb3f32 box, BVector3f32 point);
```

the smallest BAabb3f32 containing a box and a point.

### `blaze_aabb3f32_union`

```c
static NEXUS_MAYBE_UNUSED BAabb3f32 blaze_aabb3f32_union(BAabb3f32 a, BAabb3f32 b);
```

the smallest BAabb3f32 containing both boxes.

### `blaze_aabb3f32_center_get`

```c
static NEXUS_MAYBE_UNUSED BVector3f32 blaze_aabb3f32_center_get(BAabb3f32 box);
```

the centre of a valid BAabb3f32.

### `blaze_aabb3f32_extent_get`

```c
static NEXUS_MAYBE_UNUSED BVector3f32 blaze_aabb3f32_extent_get(BAabb3f32 box);
```

the size (maximum minus minimum) of a valid BAabb3f32.

### `blaze_aabb3f32_surface_area_get`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_aabb3f32_surface_area_get(BAabb3f32 box);
```

the surface area of a BAabb3f32, zero for an invalid or empty box.

### `blaze_aabb3f32_contains_point`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_aabb3f32_contains_point(BAabb3f32 box, BVector3f32 point);
```

whether a BAabb3f32 contains a point, boundary included.

### `blaze_aabb3f32_overlaps`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_aabb3f32_overlaps(BAabb3f32 a, BAabb3f32 b);
```

whether two BAabb3f32 boxes share at least a boundary point.

### `blaze_aabb3f32_transform`

```c
static NEXUS_MAYBE_UNUSED BAabb3f32 blaze_aabb3f32_transform(BAabb3f32 box, const BMatrix4f32 *matrix);
```

the BAabb3f32 bounding a valid box after an affine BMatrix4f32 transform (Arvo's method, exact for affine matrices).

**Errors:** NULL matrix asserts.

### `blaze_ray3f32_make`

```c
static NEXUS_MAYBE_UNUSED BRay3f32 blaze_ray3f32_make(BVector3f32 origin, BVector3f32 direction);
```

construct a BRay3f32 from an origin and a direction (not required to be unit length).

### `blaze_ray3f32_point_get`

```c
static NEXUS_MAYBE_UNUSED BVector3f32 blaze_ray3f32_point_get(BRay3f32 ray, real32 distance);
```

the point origin + direction \* distance along a BRay3f32.

### `blaze_ray3f32_aabb3_intersect`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_ray3f32_aabb3_intersect(BRay3f32 ray, BAabb3f32 box, real32 t_min, real32 t_max, real32 *out_t_near);
```

intersect a BRay3f32 with a BAabb3f32 over the interval \[t_min, t_max\] (slab test).

a zero direction component is handled through IEEE infinities; an origin exactly on a slab boundary of a parallel axis counts as inside. out_t_near is the entry parameter, at least t_min.

**Returns:** FALSE when the ray misses the box inside the interval, preserving out_t_near.

**Ownership:** out_t_near is borrowed.

**Errors:** NULL out_t_near asserts.

### `blaze_ray3f32_triangle_intersect`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_ray3f32_triangle_intersect(BRay3f32 ray, BVector3f32 a, BVector3f32 b, BVector3f32 c, real32 t_min,
                                                                   real32 t_max, real32 *out_t, real32 *out_u, real32 *out_v);
```

intersect a BRay3f32 with the triangle a, b, c (Moller-Trumbore, both sides) over \[t_min, t_max\].

out_u and out_v are the barycentric weights of b and c; the hit point is a + u (b - a) + v (c - a).

**Returns:** FALSE for a miss, a ray parallel to the triangle or a hit outside the interval, preserving the outputs.

**Ownership:** outputs are borrowed.

**Errors:** NULL outputs assert.

### `blaze_ray3f32_sphere_intersect`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_ray3f32_sphere_intersect(BRay3f32 ray, BVector3f32 center, real32 radius, real32 t_min, real32 t_max,
                                                                 real32 *out_t);
```

intersect a BRay3f32 with a sphere over \[t_min, t_max\], returning the nearest hit inside the interval.

**Returns:** FALSE for a miss or a zero direction, preserving out_t.

**Ownership:** out_t is borrowed.

**Errors:** NULL out_t asserts.

### `blaze_triangle3f32_normal_get`

```c
static NEXUS_MAYBE_UNUSED BVector3f32 blaze_triangle3f32_normal_get(BVector3f32 a, BVector3f32 b, BVector3f32 c);
```

the unnormalized normal (b - a) x (c - a) of a triangle; its length is twice the area.

### `blaze_triangle3f32_area_get`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_triangle3f32_area_get(BVector3f32 a, BVector3f32 b, BVector3f32 c);
```

the area of a triangle.

### `blaze_triangle3f32_barycentric_get`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_triangle3f32_barycentric_get(BVector3f32 point, BVector3f32 a, BVector3f32 b, BVector3f32 c, real32 *out_u,
                                                                     real32 *out_v, real32 *out_w);
```

the barycentric weights of the projection of a point onto the plane of triangle a, b, c.

point = u a + v b + w c with u + v + w = 1.

**Returns:** FALSE for a degenerate triangle, preserving the outputs.

**Ownership:** outputs are borrowed.

**Errors:** NULL outputs assert.

### `blaze_triangle3f32_closest_point_get`

```c
static NEXUS_MAYBE_UNUSED BVector3f32 blaze_triangle3f32_closest_point_get(BVector3f32 point, BVector3f32 a, BVector3f32 b, BVector3f32 c);
```

the point of triangle a, b, c closest to a point (Ericson, Real-Time Collision Detection 5.1.5).

### `blaze_segment3f32_closest_point_get`

```c
static NEXUS_MAYBE_UNUSED BVector3f32 blaze_segment3f32_closest_point_get(BVector3f32 point, BVector3f32 a, BVector3f32 b);
```

the point of segment a, b closest to a point; a degenerate segment yields a.

### `blaze_aabb3f64_make`

```c
static NEXUS_MAYBE_UNUSED BAabb3f64 blaze_aabb3f64_make(BVector3f64 minimum, BVector3f64 maximum);
```

construct a BAabb3f64 from its corners.

the box is valid when minimum \<= maximum on every axis.

### `blaze_aabb3f64_empty_make`

```c
static NEXUS_MAYBE_UNUSED BAabb3f64 blaze_aabb3f64_empty_make(void);
```

construct the empty BAabb3f64, which expanding by a point turns into that point's box.

### `blaze_aabb3f64_is_valid`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_aabb3f64_is_valid(BAabb3f64 box);
```

whether a BAabb3f64 has minimum \<= maximum on every axis (NaN is invalid).

### `blaze_aabb3f64_expand_point`

```c
static NEXUS_MAYBE_UNUSED BAabb3f64 blaze_aabb3f64_expand_point(BAabb3f64 box, BVector3f64 point);
```

the smallest BAabb3f64 containing a box and a point.

### `blaze_aabb3f64_union`

```c
static NEXUS_MAYBE_UNUSED BAabb3f64 blaze_aabb3f64_union(BAabb3f64 a, BAabb3f64 b);
```

the smallest BAabb3f64 containing both boxes.

### `blaze_aabb3f64_center_get`

```c
static NEXUS_MAYBE_UNUSED BVector3f64 blaze_aabb3f64_center_get(BAabb3f64 box);
```

the centre of a valid BAabb3f64.

### `blaze_aabb3f64_extent_get`

```c
static NEXUS_MAYBE_UNUSED BVector3f64 blaze_aabb3f64_extent_get(BAabb3f64 box);
```

the size (maximum minus minimum) of a valid BAabb3f64.

### `blaze_aabb3f64_surface_area_get`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_aabb3f64_surface_area_get(BAabb3f64 box);
```

the surface area of a BAabb3f64, zero for an invalid or empty box.

### `blaze_aabb3f64_contains_point`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_aabb3f64_contains_point(BAabb3f64 box, BVector3f64 point);
```

whether a BAabb3f64 contains a point, boundary included.

### `blaze_aabb3f64_overlaps`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_aabb3f64_overlaps(BAabb3f64 a, BAabb3f64 b);
```

whether two BAabb3f64 boxes share at least a boundary point.

### `blaze_aabb3f64_transform`

```c
static NEXUS_MAYBE_UNUSED BAabb3f64 blaze_aabb3f64_transform(BAabb3f64 box, const BMatrix4f64 *matrix);
```

the BAabb3f64 bounding a valid box after an affine BMatrix4f64 transform (Arvo's method, exact for affine matrices).

**Errors:** NULL matrix asserts.

### `blaze_ray3f64_make`

```c
static NEXUS_MAYBE_UNUSED BRay3f64 blaze_ray3f64_make(BVector3f64 origin, BVector3f64 direction);
```

construct a BRay3f64 from an origin and a direction (not required to be unit length).

### `blaze_ray3f64_point_get`

```c
static NEXUS_MAYBE_UNUSED BVector3f64 blaze_ray3f64_point_get(BRay3f64 ray, real64 distance);
```

the point origin + direction \* distance along a BRay3f64.

### `blaze_ray3f64_aabb3_intersect`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_ray3f64_aabb3_intersect(BRay3f64 ray, BAabb3f64 box, real64 t_min, real64 t_max, real64 *out_t_near);
```

intersect a BRay3f64 with a BAabb3f64 over the interval \[t_min, t_max\] (slab test).

a zero direction component is handled through IEEE infinities; an origin exactly on a slab boundary of a parallel axis counts as inside. out_t_near is the entry parameter, at least t_min.

**Returns:** FALSE when the ray misses the box inside the interval, preserving out_t_near.

**Ownership:** out_t_near is borrowed.

**Errors:** NULL out_t_near asserts.

### `blaze_ray3f64_triangle_intersect`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_ray3f64_triangle_intersect(BRay3f64 ray, BVector3f64 a, BVector3f64 b, BVector3f64 c, real64 t_min,
                                                                   real64 t_max, real64 *out_t, real64 *out_u, real64 *out_v);
```

intersect a BRay3f64 with the triangle a, b, c (Moller-Trumbore, both sides) over \[t_min, t_max\].

out_u and out_v are the barycentric weights of b and c; the hit point is a + u (b - a) + v (c - a).

**Returns:** FALSE for a miss, a ray parallel to the triangle or a hit outside the interval, preserving the outputs.

**Ownership:** outputs are borrowed.

**Errors:** NULL outputs assert.

### `blaze_ray3f64_sphere_intersect`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_ray3f64_sphere_intersect(BRay3f64 ray, BVector3f64 center, real64 radius, real64 t_min, real64 t_max,
                                                                 real64 *out_t);
```

intersect a BRay3f64 with a sphere over \[t_min, t_max\], returning the nearest hit inside the interval.

**Returns:** FALSE for a miss or a zero direction, preserving out_t.

**Ownership:** out_t is borrowed.

**Errors:** NULL out_t asserts.

### `blaze_triangle3f64_normal_get`

```c
static NEXUS_MAYBE_UNUSED BVector3f64 blaze_triangle3f64_normal_get(BVector3f64 a, BVector3f64 b, BVector3f64 c);
```

the unnormalized normal (b - a) x (c - a) of a triangle; its length is twice the area.

### `blaze_triangle3f64_area_get`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_triangle3f64_area_get(BVector3f64 a, BVector3f64 b, BVector3f64 c);
```

the area of a triangle.

### `blaze_triangle3f64_barycentric_get`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_triangle3f64_barycentric_get(BVector3f64 point, BVector3f64 a, BVector3f64 b, BVector3f64 c, real64 *out_u,
                                                                     real64 *out_v, real64 *out_w);
```

the barycentric weights of the projection of a point onto the plane of triangle a, b, c.

point = u a + v b + w c with u + v + w = 1.

**Returns:** FALSE for a degenerate triangle, preserving the outputs.

**Ownership:** outputs are borrowed.

**Errors:** NULL outputs assert.

### `blaze_triangle3f64_closest_point_get`

```c
static NEXUS_MAYBE_UNUSED BVector3f64 blaze_triangle3f64_closest_point_get(BVector3f64 point, BVector3f64 a, BVector3f64 b, BVector3f64 c);
```

the point of triangle a, b, c closest to a point (Ericson, Real-Time Collision Detection 5.1.5).

### `blaze_segment3f64_closest_point_get`

```c
static NEXUS_MAYBE_UNUSED BVector3f64 blaze_segment3f64_closest_point_get(BVector3f64 point, BVector3f64 a, BVector3f64 b);
```

the point of segment a, b closest to a point; a degenerate segment yields a.

## SAMPLING

### `blaze_samplingf_disk_concentric`

```c
static NEXUS_MAYBE_UNUSED BVector2f blaze_samplingf_disk_concentric(f_real u, f_real v);
```

map two uniform numbers in \[0, 1) to a point of the unit disk with Shirley-Chiu concentric mapping.

keeps neighbouring samples neighbouring, which suits stratified and low-discrepancy sequences.

### `blaze_samplingf_sphere_uniform`

```c
static NEXUS_MAYBE_UNUSED BVector3f blaze_samplingf_sphere_uniform(f_real u, f_real v);
```

map two uniform numbers in \[0, 1) to a uniformly distributed unit vector on the sphere.

### `blaze_samplingf_hemisphere_uniform`

```c
static NEXUS_MAYBE_UNUSED BVector3f blaze_samplingf_hemisphere_uniform(f_real u, f_real v);
```

map two uniform numbers in \[0, 1) to a uniformly distributed unit vector on the hemisphere around +z.

### `blaze_samplingf_hemisphere_cosine`

```c
static NEXUS_MAYBE_UNUSED BVector3f blaze_samplingf_hemisphere_cosine(f_real u, f_real v);
```

map two uniform numbers in \[0, 1) to a cosine-weighted unit vector on the hemisphere around +z.

the density is cos(theta) / pi, so the z component is the cosine of the angle to the axis.

### `blaze_samplingf_cone_uniform`

```c
static NEXUS_MAYBE_UNUSED BVector3f blaze_samplingf_cone_uniform(f_real u, f_real v, f_real cos_theta_max);
```

map two uniform numbers in \[0, 1) to a uniformly distributed unit vector inside the cone around +z whose half-angle has cosine cos_theta_max.

cos_theta_max in \[-1, 1\]; 1 yields +z and -1 the whole sphere.

### `blaze_samplingf_orthonormal_basis`

```c
static NEXUS_MAYBE_UNUSED void blaze_samplingf_orthonormal_basis(BVector3f normal, BVector3f *out_tangent, BVector3f *out_bitangent);
```

build two unit vectors that with a unit normal form a right-handed orthonormal basis (Duff et al., branchless).

**Ownership:** outputs are borrowed.

**Errors:** NULL outputs assert; the normal must be unit length.

### `blaze_samplingf_power_heuristic`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_samplingf_power_heuristic(f_real pdf_a, f_real pdf_b);
```

Veach's power heuristic (exponent 2) weight of sampling strategy a against b for multiple importance sampling.

returns 0 when both densities are zero.

### `blaze_samplingf32_disk_concentric`

```c
static NEXUS_MAYBE_UNUSED BVector2f32 blaze_samplingf32_disk_concentric(real32 u, real32 v);
```

map two uniform numbers in \[0, 1) to a point of the unit disk with Shirley-Chiu concentric mapping.

keeps neighbouring samples neighbouring, which suits stratified and low-discrepancy sequences.

### `blaze_samplingf32_sphere_uniform`

```c
static NEXUS_MAYBE_UNUSED BVector3f32 blaze_samplingf32_sphere_uniform(real32 u, real32 v);
```

map two uniform numbers in \[0, 1) to a uniformly distributed unit vector on the sphere.

### `blaze_samplingf32_hemisphere_uniform`

```c
static NEXUS_MAYBE_UNUSED BVector3f32 blaze_samplingf32_hemisphere_uniform(real32 u, real32 v);
```

map two uniform numbers in \[0, 1) to a uniformly distributed unit vector on the hemisphere around +z.

### `blaze_samplingf32_hemisphere_cosine`

```c
static NEXUS_MAYBE_UNUSED BVector3f32 blaze_samplingf32_hemisphere_cosine(real32 u, real32 v);
```

map two uniform numbers in \[0, 1) to a cosine-weighted unit vector on the hemisphere around +z.

the density is cos(theta) / pi, so the z component is the cosine of the angle to the axis.

### `blaze_samplingf32_cone_uniform`

```c
static NEXUS_MAYBE_UNUSED BVector3f32 blaze_samplingf32_cone_uniform(real32 u, real32 v, real32 cos_theta_max);
```

map two uniform numbers in \[0, 1) to a uniformly distributed unit vector inside the cone around +z whose half-angle has cosine cos_theta_max.

cos_theta_max in \[-1, 1\]; 1 yields +z and -1 the whole sphere.

### `blaze_samplingf32_orthonormal_basis`

```c
static NEXUS_MAYBE_UNUSED void blaze_samplingf32_orthonormal_basis(BVector3f32 normal, BVector3f32 *out_tangent, BVector3f32 *out_bitangent);
```

build two unit vectors that with a unit normal form a right-handed orthonormal basis (Duff et al., branchless).

**Ownership:** outputs are borrowed.

**Errors:** NULL outputs assert; the normal must be unit length.

### `blaze_samplingf32_power_heuristic`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_samplingf32_power_heuristic(real32 pdf_a, real32 pdf_b);
```

Veach's power heuristic (exponent 2) weight of sampling strategy a against b for multiple importance sampling.

returns 0 when both densities are zero.

### `blaze_samplingf64_disk_concentric`

```c
static NEXUS_MAYBE_UNUSED BVector2f64 blaze_samplingf64_disk_concentric(real64 u, real64 v);
```

map two uniform numbers in \[0, 1) to a point of the unit disk with Shirley-Chiu concentric mapping.

keeps neighbouring samples neighbouring, which suits stratified and low-discrepancy sequences.

### `blaze_samplingf64_sphere_uniform`

```c
static NEXUS_MAYBE_UNUSED BVector3f64 blaze_samplingf64_sphere_uniform(real64 u, real64 v);
```

map two uniform numbers in \[0, 1) to a uniformly distributed unit vector on the sphere.

### `blaze_samplingf64_hemisphere_uniform`

```c
static NEXUS_MAYBE_UNUSED BVector3f64 blaze_samplingf64_hemisphere_uniform(real64 u, real64 v);
```

map two uniform numbers in \[0, 1) to a uniformly distributed unit vector on the hemisphere around +z.

### `blaze_samplingf64_hemisphere_cosine`

```c
static NEXUS_MAYBE_UNUSED BVector3f64 blaze_samplingf64_hemisphere_cosine(real64 u, real64 v);
```

map two uniform numbers in \[0, 1) to a cosine-weighted unit vector on the hemisphere around +z.

the density is cos(theta) / pi, so the z component is the cosine of the angle to the axis.

### `blaze_samplingf64_cone_uniform`

```c
static NEXUS_MAYBE_UNUSED BVector3f64 blaze_samplingf64_cone_uniform(real64 u, real64 v, real64 cos_theta_max);
```

map two uniform numbers in \[0, 1) to a uniformly distributed unit vector inside the cone around +z whose half-angle has cosine cos_theta_max.

cos_theta_max in \[-1, 1\]; 1 yields +z and -1 the whole sphere.

### `blaze_samplingf64_orthonormal_basis`

```c
static NEXUS_MAYBE_UNUSED void blaze_samplingf64_orthonormal_basis(BVector3f64 normal, BVector3f64 *out_tangent, BVector3f64 *out_bitangent);
```

build two unit vectors that with a unit normal form a right-handed orthonormal basis (Duff et al., branchless).

**Ownership:** outputs are borrowed.

**Errors:** NULL outputs assert; the normal must be unit length.

### `blaze_samplingf64_power_heuristic`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_samplingf64_power_heuristic(real64 pdf_a, real64 pdf_b);
```

Veach's power heuristic (exponent 2) weight of sampling strategy a against b for multiple importance sampling.

returns 0 when both densities are zero.

## SPECIAL FUNCTIONS

### `blaze_numerics_sinc`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_numerics_sinc(f_real x);
```

the normalized sinc function, sin(pi \* x) / (pi \* x), equal to 1 at 0.

Zero at every nonzero integer and even in x, so sinc(0.5) is 2 / pi. This is
the ideal low-pass impulse response used to build resampling kernels; the
argument is scaled by pi inside. A NaN argument yields NaN.

### `blaze_numerics_bessel_i0`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_numerics_bessel_i0(f_real x);
```

the modified Bessel function of the first kind of order zero, I0(x).

Even in x and at least 1. Summed from its power series, whose terms are all
positive, so the sum is stable for every finite x until it overflows to
infinity (about 713 in 64-bit, about 88 in 32-bit). The Kaiser window is
built from it. A NaN argument yields NaN. Accuracy is a few ulps.

### `blaze_numerics_sincf32`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_numerics_sincf32(real32 x);
```

the normalized sinc function, sin(pi \* x) / (pi \* x), equal to 1 at 0.

Zero at every nonzero integer and even in x, so sinc(0.5) is 2 / pi. This is
the ideal low-pass impulse response used to build resampling kernels; the
argument is scaled by pi inside. A NaN argument yields NaN.

### `blaze_numerics_bessel_i0f32`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_numerics_bessel_i0f32(real32 x);
```

the modified Bessel function of the first kind of order zero, I0(x).

Even in x and at least 1. Summed from its power series, whose terms are all
positive, so the sum is stable for every finite x until it overflows to
infinity (about 713 in 64-bit, about 88 in 32-bit). The Kaiser window is
built from it. A NaN argument yields NaN. Accuracy is a few ulps.

### `blaze_numerics_sincf64`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_sincf64(real64 x);
```

the normalized sinc function, sin(pi \* x) / (pi \* x), equal to 1 at 0.

Zero at every nonzero integer and even in x, so sinc(0.5) is 2 / pi. This is
the ideal low-pass impulse response used to build resampling kernels; the
argument is scaled by pi inside. A NaN argument yields NaN.

### `blaze_numerics_bessel_i0f64`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_numerics_bessel_i0f64(real64 x);
```

the modified Bessel function of the first kind of order zero, I0(x).

Even in x and at least 1. Summed from its power series, whose terms are all
positive, so the sum is stable for every finite x until it overflows to
infinity (about 713 in 64-bit, about 88 in 32-bit). The Kaiser window is
built from it. A NaN argument yields NaN. Accuracy is a few ulps.

### `blaze_numerics_is_finite`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_numerics_is_finite(f_real value);
```

whether a value is a finite number: neither NaN nor an infinity.

### `blaze_numerics_is_finitef32`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_numerics_is_finitef32(real32 value);
```

whether a value is a finite number: neither NaN nor an infinity.

### `blaze_numerics_is_finitef64`

```c
static NEXUS_MAYBE_UNUSED boolean blaze_numerics_is_finitef64(real64 value);
```

whether a value is a finite number: neither NaN nor an infinity.

### `blaze_numerics_is_nan`, `blaze_numerics_is_nanf32`, `blaze_numerics_is_nanf64`

Summary: classify NaN without rejecting extended-real infinities.

```c
static NEXUS_MAYBE_UNUSED boolean blaze_numerics_is_nan(f_real value);
static NEXUS_MAYBE_UNUSED boolean blaze_numerics_is_nanf32(real32 value);
static NEXUS_MAYBE_UNUSED boolean blaze_numerics_is_nanf64(real64 value);
```

## POLYNOMIALS

dense polynomials with coefficients in ascending power order.

coefficients\[i\] multiplies x^i. count is positive; constants have one
coefficient. evaluate and derivative_evaluate use Horner recurrence.
derivative_get writes max(count-1,1) coefficients; antiderivative_get
writes count+1, with the supplied integration constant at index zero.
Both permit exact in-place operation when output has sufficient capacity.
Integral evaluation uses an allocation-free Horner antiderivative.
All arithmetic uses the selected floating precision.

**Ownership:** every pointer is borrowed; no storage is retained or allocated.

**Errors:** NULL pointers or count == 0 assert.

**Thread-safety:** safe for independent outputs.

### `blaze_polynomial_evaluatef32`

```c
extern real32 blaze_polynomial_evaluatef32(const real32 *coefficients, uint32 count, real32 x);
```

evaluate a polynomial with Horner recurrence.

**Returns:** the computed scalar.

**Ownership:** pointers are borrowed; coefficient transforms permit in-place use.

**Errors:** NULL pointers or zero count assert.

**Complexity:** O(count) time and O(1) additional storage.

### `blaze_polynomial_derivative_evaluatef32`

```c
extern real32 blaze_polynomial_derivative_evaluatef32(const real32 *coefficients, uint32 count, real32 x);
```

evaluate the first derivative without a coefficient buffer.

**Returns:** the computed scalar.

**Ownership:** pointers are borrowed; coefficient transforms permit in-place use.

**Errors:** NULL pointers or zero count assert.

**Complexity:** O(count) time and O(1) additional storage.

### `blaze_polynomial_derivative_getf32`

```c
extern void blaze_polynomial_derivative_getf32(const real32 *coefficients, uint32 count, real32 *out);
```

differentiate polynomial coefficients.

**Ownership:** pointers are borrowed; coefficient transforms permit in-place use.

**Errors:** NULL pointers or zero count assert.

**Complexity:** O(count) time and O(1) additional storage.

### `blaze_polynomial_antiderivative_getf32`

```c
extern void blaze_polynomial_antiderivative_getf32(const real32 *coefficients, uint32 count, real32 constant, real32 *out);
```

integrate polynomial coefficients.

**Ownership:** pointers are borrowed; coefficient transforms permit in-place use.

**Errors:** NULL pointers or zero count assert.

**Complexity:** O(count) time and O(1) additional storage.

### `blaze_polynomial_integral_betweenf32`

```c
extern real32 blaze_polynomial_integral_betweenf32(const real32 *coefficients, uint32 count, real32 left, real32 right);
```

evaluate a polynomial definite integral.

**Returns:** the computed scalar.

**Ownership:** pointers are borrowed; coefficient transforms permit in-place use.

**Errors:** NULL pointers or zero count assert.

**Complexity:** O(count) time and O(1) additional storage.

### `blaze_polynomial_evaluatef64`

```c
extern real64 blaze_polynomial_evaluatef64(const real64 *coefficients, uint32 count, real64 x);
```

evaluate a polynomial with Horner recurrence.

**Returns:** the computed scalar.

**Ownership:** pointers are borrowed; coefficient transforms permit in-place use.

**Errors:** NULL pointers or zero count assert.

**Complexity:** O(count) time and O(1) additional storage.

### `blaze_polynomial_derivative_evaluatef64`

```c
extern real64 blaze_polynomial_derivative_evaluatef64(const real64 *coefficients, uint32 count, real64 x);
```

evaluate the first derivative without a coefficient buffer.

**Returns:** the computed scalar.

**Ownership:** pointers are borrowed; coefficient transforms permit in-place use.

**Errors:** NULL pointers or zero count assert.

**Complexity:** O(count) time and O(1) additional storage.

### `blaze_polynomial_derivative_getf64`

```c
extern void blaze_polynomial_derivative_getf64(const real64 *coefficients, uint32 count, real64 *out);
```

differentiate polynomial coefficients.

**Ownership:** pointers are borrowed; coefficient transforms permit in-place use.

**Errors:** NULL pointers or zero count assert.

**Complexity:** O(count) time and O(1) additional storage.

### `blaze_polynomial_antiderivative_getf64`

```c
extern void blaze_polynomial_antiderivative_getf64(const real64 *coefficients, uint32 count, real64 constant, real64 *out);
```

integrate polynomial coefficients.

**Ownership:** pointers are borrowed; coefficient transforms permit in-place use.

**Errors:** NULL pointers or zero count assert.

**Complexity:** O(count) time and O(1) additional storage.

### `blaze_polynomial_integral_betweenf64`

```c
extern real64 blaze_polynomial_integral_betweenf64(const real64 *coefficients, uint32 count, real64 left, real64 right);
```

evaluate a polynomial definite integral.

**Returns:** the computed scalar.

**Ownership:** pointers are borrowed; coefficient transforms permit in-place use.

**Errors:** NULL pointers or zero count assert.

**Complexity:** O(count) time and O(1) additional storage.

### `blaze_polynomial_evaluate`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_polynomial_evaluate(const f_real *coefficients, uint32 count, f_real x);
```

evaluate a polynomial with Horner recurrence.

**Returns:** the computed scalar.

**Ownership:** pointers are borrowed; coefficient transforms permit in-place use.

**Errors:** NULL pointers or zero count assert.

**Complexity:** O(count) time and O(1) additional storage.

### `blaze_polynomial_derivative_evaluate`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_polynomial_derivative_evaluate(const f_real *coefficients, uint32 count, f_real x);
```

evaluate the first derivative without a coefficient buffer.

**Returns:** the computed scalar.

**Ownership:** pointers are borrowed; coefficient transforms permit in-place use.

**Errors:** NULL pointers or zero count assert.

**Complexity:** O(count) time and O(1) additional storage.

### `blaze_polynomial_derivative_get`

```c
static NEXUS_MAYBE_UNUSED void blaze_polynomial_derivative_get(const f_real *coefficients, uint32 count, f_real *out);
```

differentiate polynomial coefficients.

**Ownership:** pointers are borrowed; coefficient transforms permit in-place use.

**Errors:** NULL pointers or zero count assert.

**Complexity:** O(count) time and O(1) additional storage.

### `blaze_polynomial_antiderivative_get`

```c
static NEXUS_MAYBE_UNUSED void blaze_polynomial_antiderivative_get(const f_real *coefficients, uint32 count, f_real constant, f_real *out);
```

integrate polynomial coefficients.

**Ownership:** pointers are borrowed; coefficient transforms permit in-place use.

**Errors:** NULL pointers or zero count assert.

**Complexity:** O(count) time and O(1) additional storage.

### `blaze_polynomial_integral_between`

```c
static NEXUS_MAYBE_UNUSED f_real blaze_polynomial_integral_between(const f_real *coefficients, uint32 count, f_real left, f_real right);
```

evaluate a polynomial definite integral.

**Returns:** the computed scalar.

**Ownership:** pointers are borrowed; coefficient transforms permit in-place use.

**Errors:** NULL pointers or zero count assert.

**Complexity:** O(count) time and O(1) additional storage.

## NUMERICAL CALCULUS

### `BMathStatus`

```c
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
  BMS_SINGULAR,
  BMS_NOT_POSITIVE_DEFINITE
} BMathStatus;
```

termination states for numerical algorithms and runtime matrix operations.

**Values:**

- `BMS_SUCCESS` requested tolerance was met using an estimated error
- `BMS_INVALID_ARGUMENT` invalid finite bounds, order, step, or tolerance
- `BMS_NONFINITE` callback or arithmetic produced a non-finite value
- `BMS_LIMIT` the evaluation or workspace budget was exhausted
- `BMS_ROUNDOFF` floating spacing or roundoff prevented refinement
- `BMS_NOT_BRACKETED` root endpoints have the same nonzero sign
- `BMS_SHAPE_MISMATCH` matrix dimensions do not match the operation
- `BMS_WORKSPACE_TOO_SMALL` supplied scratch capacity is insufficient
- `BMS_OVERLAP` storage spans overlap where disjoint storage is required
- `BMS_SINGULAR` a square solve or inverse has a zero pivot
- `BMS_NOT_POSITIVE_DEFINITE` a Cholesky pivot is not strictly positive

callback-driven, allocation-free numerical differentiation and integration.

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

scalar callback for real32 numerical calculus.

**Ownership:** context is borrowed for the synchronous call.

### `BCalculusResultf32`

```c
typedef struct BCalculusResultf32 {
  real32 value;
  real32 absolute_error;
  uint32 evaluations;
  uint32 iterations;
} BCalculusResultf32;
```

best completed real32 numerical estimate and work counters.

**Fields:**

- `value` best completed estimate, or zero before an estimate exists
- `absolute_error` estimated absolute error; maximal before an estimate
- `evaluations` number of callback invocations
- `iterations` completed refinements

### `BCalculusIntervalf32`

```c
typedef struct BCalculusIntervalf32 {
  real32 left;
  real32 right;
  real32 value;
  real32 error;
} BCalculusIntervalf32;
```

caller-owned real32 integration heap entry.

scratch storage; callers allocate an array, Blaze fills it.

### `blaze_calculus_differentiatef32`

```c
extern BMathStatus blaze_calculus_differentiatef32(BFunctionf32 *function, const void *context, real32 x, real32 step, uint32 order,
                                                   real32 absolute_tolerance, real32 relative_tolerance, uint32 maximum_evaluations,
                                                   BCalculusResultf32 *out);
```

estimate a first or second derivative with Richardson refinement.

order is 1 or 2; step is finite and positive. Uses at most 12
central-difference levels, two samples each, plus one for order 2.
Refinement stops at the requested tolerance, evaluation budget, or roundoff.

**Returns:** a BMathStatus; see the shared numerical-calculus contract.

**Ownership:** pointers are borrowed; workspace and out must be disjoint.

**Errors:** NULL function/out (or integration workspace) asserts.

### `blaze_calculus_integratef32`

```c
extern BMathStatus blaze_calculus_integratef32(BFunctionf32 *function, const void *context, real32 left, real32 right, real32 absolute_tolerance,
                                               real32 relative_tolerance, uint32 maximum_evaluations, BCalculusResultf32 *out,
                                               BCalculusIntervalf32 *workspace, uint32 workspace_count);
```

integrate over finite bounds with adaptive Gauss-Kronrod 7/15.

Reversed bounds negate the answer; equal bounds require no samples.
Each initial interval costs 15 evaluations and a split costs 30.
workspace_count must be positive. A max-error heap selects refinements
in O(log workspace_count). Nodes are interior in exact arithmetic;
floating rounding can place a sample on an endpoint.
This is a finite-interval quadrature, not a singularity certification.

**Returns:** a BMathStatus; see the shared numerical-calculus contract.

**Ownership:** pointers are borrowed; workspace and out must be disjoint.

**Errors:** NULL function/out (or integration workspace) asserts.

### `blaze_calculus_root_findf32`

```c
extern BMathStatus blaze_calculus_root_findf32(BFunctionf32 *function, const void *context, real32 left, real32 right, real32 absolute_tolerance,
                                               real32 relative_tolerance, uint32 maximum_evaluations, BCalculusResultf32 *out);
```

find a bracketed real root with safeguarded secant and bisection.

Requires a continuous function with opposite endpoint signs or an
endpoint root. Each refinement costs one sample. On success the root
lies within absolute_error of value, subject to the continuity premise.
Absolute tolerance has x units and relative tolerance scales with x.

**Returns:** a BMathStatus; see the shared numerical-calculus contract.

**Ownership:** pointers are borrowed; workspace and out must be disjoint.

**Errors:** NULL function/out (or integration workspace) asserts.

scalar callback for real64 numerical calculus.

**Ownership:** context is borrowed for the synchronous call.

### `BCalculusResultf64`

```c
typedef struct BCalculusResultf64 {
  real64 value;
  real64 absolute_error;
  uint32 evaluations;
  uint32 iterations;
} BCalculusResultf64;
```

best completed real64 numerical estimate and work counters.

**Fields:**

- `value` best completed estimate, or zero before an estimate exists
- `absolute_error` estimated absolute error; maximal before an estimate
- `evaluations` number of callback invocations
- `iterations` completed refinements

### `BCalculusIntervalf64`

```c
typedef struct BCalculusIntervalf64 {
  real64 left;
  real64 right;
  real64 value;
  real64 error;
} BCalculusIntervalf64;
```

caller-owned real64 integration heap entry.

scratch storage; callers allocate an array, Blaze fills it.

### `blaze_calculus_differentiatef64`

```c
extern BMathStatus blaze_calculus_differentiatef64(BFunctionf64 *function, const void *context, real64 x, real64 step, uint32 order,
                                                   real64 absolute_tolerance, real64 relative_tolerance, uint32 maximum_evaluations,
                                                   BCalculusResultf64 *out);
```

estimate a first or second derivative with Richardson refinement.

order is 1 or 2; step is finite and positive. Uses at most 12
central-difference levels, two samples each, plus one for order 2.
Refinement stops at the requested tolerance, evaluation budget, or roundoff.

**Returns:** a BMathStatus; see the shared numerical-calculus contract.

**Ownership:** pointers are borrowed; workspace and out must be disjoint.

**Errors:** NULL function/out (or integration workspace) asserts.

### `blaze_calculus_integratef64`

```c
extern BMathStatus blaze_calculus_integratef64(BFunctionf64 *function, const void *context, real64 left, real64 right, real64 absolute_tolerance,
                                               real64 relative_tolerance, uint32 maximum_evaluations, BCalculusResultf64 *out,
                                               BCalculusIntervalf64 *workspace, uint32 workspace_count);
```

integrate over finite bounds with adaptive Gauss-Kronrod 7/15.

Reversed bounds negate the answer; equal bounds require no samples.
Each initial interval costs 15 evaluations and a split costs 30.
workspace_count must be positive. A max-error heap selects refinements
in O(log workspace_count). Nodes are interior in exact arithmetic;
floating rounding can place a sample on an endpoint.
This is a finite-interval quadrature, not a singularity certification.

**Returns:** a BMathStatus; see the shared numerical-calculus contract.

**Ownership:** pointers are borrowed; workspace and out must be disjoint.

**Errors:** NULL function/out (or integration workspace) asserts.

### `blaze_calculus_root_findf64`

```c
extern BMathStatus blaze_calculus_root_findf64(BFunctionf64 *function, const void *context, real64 left, real64 right, real64 absolute_tolerance,
                                               real64 relative_tolerance, uint32 maximum_evaluations, BCalculusResultf64 *out);
```

find a bracketed real root with safeguarded secant and bisection.

Requires a continuous function with opposite endpoint signs or an
endpoint root. Each refinement costs one sample. On success the root
lies within absolute_error of value, subject to the continuity premise.
Absolute tolerance has x units and relative tolerance scales with x.

**Returns:** a BMathStatus; see the shared numerical-calculus contract.

**Ownership:** pointers are borrowed; workspace and out must be disjoint.

**Errors:** NULL function/out (or integration workspace) asserts.

## COMPLEX NUMBERS

complex numbers as a pair of reals, real part first, in both precisions.

An array of them is interleaved real and imaginary parts, the layout C, C++,
Fortran and NumPy use. div scales to avoid overflow in the intermediates;
argument is in (-pi, pi\]; log and sqrt are the principal branches, cut along
the negative real axis. Everything else follows IEEE arithmetic on the parts.

### `BComplexf32`

```c
typedef struct BComplexf32 {
  real32 real;
  real32 imaginary;
} BComplexf32;
```

### `blaze_complexf32_make`

```c
static NEXUS_MAYBE_UNUSED BComplexf32 blaze_complexf32_make(real32 real, real32 imaginary);
```

### `blaze_complexf32_add`

```c
static NEXUS_MAYBE_UNUSED BComplexf32 blaze_complexf32_add(BComplexf32 left, BComplexf32 right);
```

### `blaze_complexf32_sub`

```c
static NEXUS_MAYBE_UNUSED BComplexf32 blaze_complexf32_sub(BComplexf32 left, BComplexf32 right);
```

### `blaze_complexf32_mul`

```c
static NEXUS_MAYBE_UNUSED BComplexf32 blaze_complexf32_mul(BComplexf32 left, BComplexf32 right);
```

### `blaze_complexf32_div`

```c
static NEXUS_MAYBE_UNUSED BComplexf32 blaze_complexf32_div(BComplexf32 left, BComplexf32 right);
```

### `blaze_complexf32_scale`

```c
static NEXUS_MAYBE_UNUSED BComplexf32 blaze_complexf32_scale(BComplexf32 value, real32 factor);
```

### `blaze_complexf32_conjugate`

```c
static NEXUS_MAYBE_UNUSED BComplexf32 blaze_complexf32_conjugate(BComplexf32 value);
```

### `blaze_complexf32_abs`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_complexf32_abs(BComplexf32 value);
```

### `blaze_complexf32_abs_squared`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_complexf32_abs_squared(BComplexf32 value);
```

### `blaze_complexf32_argument`

```c
static NEXUS_MAYBE_UNUSED real32 blaze_complexf32_argument(BComplexf32 value);
```

### `blaze_complexf32_polar`

```c
static NEXUS_MAYBE_UNUSED BComplexf32 blaze_complexf32_polar(real32 magnitude, real32 angle);
```

### `blaze_complexf32_exp`

```c
static NEXUS_MAYBE_UNUSED BComplexf32 blaze_complexf32_exp(BComplexf32 value);
```

### `blaze_complexf32_log`

```c
static NEXUS_MAYBE_UNUSED BComplexf32 blaze_complexf32_log(BComplexf32 value);
```

### `blaze_complexf32_sqrt`

```c
static NEXUS_MAYBE_UNUSED BComplexf32 blaze_complexf32_sqrt(BComplexf32 value);
```

### `BComplexf64`

```c
typedef struct BComplexf64 {
  real64 real;
  real64 imaginary;
} BComplexf64;
```

### `blaze_complexf64_make`

```c
static NEXUS_MAYBE_UNUSED BComplexf64 blaze_complexf64_make(real64 real, real64 imaginary);
```

### `blaze_complexf64_add`

```c
static NEXUS_MAYBE_UNUSED BComplexf64 blaze_complexf64_add(BComplexf64 left, BComplexf64 right);
```

### `blaze_complexf64_sub`

```c
static NEXUS_MAYBE_UNUSED BComplexf64 blaze_complexf64_sub(BComplexf64 left, BComplexf64 right);
```

### `blaze_complexf64_mul`

```c
static NEXUS_MAYBE_UNUSED BComplexf64 blaze_complexf64_mul(BComplexf64 left, BComplexf64 right);
```

### `blaze_complexf64_div`

```c
static NEXUS_MAYBE_UNUSED BComplexf64 blaze_complexf64_div(BComplexf64 left, BComplexf64 right);
```

### `blaze_complexf64_scale`

```c
static NEXUS_MAYBE_UNUSED BComplexf64 blaze_complexf64_scale(BComplexf64 value, real64 factor);
```

### `blaze_complexf64_conjugate`

```c
static NEXUS_MAYBE_UNUSED BComplexf64 blaze_complexf64_conjugate(BComplexf64 value);
```

### `blaze_complexf64_abs`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_complexf64_abs(BComplexf64 value);
```

### `blaze_complexf64_abs_squared`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_complexf64_abs_squared(BComplexf64 value);
```

### `blaze_complexf64_argument`

```c
static NEXUS_MAYBE_UNUSED real64 blaze_complexf64_argument(BComplexf64 value);
```

### `blaze_complexf64_polar`

```c
static NEXUS_MAYBE_UNUSED BComplexf64 blaze_complexf64_polar(real64 magnitude, real64 angle);
```

### `blaze_complexf64_exp`

```c
static NEXUS_MAYBE_UNUSED BComplexf64 blaze_complexf64_exp(BComplexf64 value);
```

### `blaze_complexf64_log`

```c
static NEXUS_MAYBE_UNUSED BComplexf64 blaze_complexf64_log(BComplexf64 value);
```

### `blaze_complexf64_sqrt`

```c
static NEXUS_MAYBE_UNUSED BComplexf64 blaze_complexf64_sqrt(BComplexf64 value);
```

## ARRAY KERNELS

### `blaze_kernel_dotf32`, `blaze_kernel_dot_fusedf32`, `blaze_kernel_squared_distancef32`, `blaze_kernel_squared_distance_fusedf32` and 18 more

```c
extern real32 blaze_kernel_dotf32(const real32 *left, const real32 *right, size_t count);
extern real32 blaze_kernel_dot_fusedf32(const real32 *left, const real32 *right, size_t count);
extern real32 blaze_kernel_squared_distancef32(const real32 *left, const real32 *right, size_t count);
extern real32 blaze_kernel_squared_distance_fusedf32(const real32 *left, const real32 *right, size_t count);
extern real32 blaze_kernel_sumf32(const real32 *values, size_t count);
extern void   blaze_kernel_add_scaledf32(real32 scale, const real32 *values, real32 *accumulator, size_t count);
extern void   blaze_kernel_add_scaled_fusedf32(real32 scale, const real32 *values, real32 *accumulator, size_t count);
extern void   blaze_kernel_matrix_vectorf32(const real32 *matrix, size_t row_stride, const real32 *vector, real32 *out, uint32 rows, uint32 columns);
extern void   blaze_kernel_matrix_vector_fusedf32(const real32 *matrix, size_t row_stride, const real32 *vector, real32 *out, uint32 rows,
                                                  uint32 columns);
extern void   blaze_kernel_matrix_multiplyf32(const real32 *left, size_t left_stride, const real32 *right, size_t right_stride, real32 *out,
                                              size_t out_stride, uint32 rows, uint32 inner, uint32 columns, NexusThreadsPool *pool);
extern void   blaze_kernel_matrix_multiply_fusedf32(const real32 *left, size_t left_stride, const real32 *right, size_t right_stride, real32 *out,
                                                    size_t out_stride, uint32 rows, uint32 inner, uint32 columns, NexusThreadsPool *pool);
extern real64 blaze_kernel_dotf64(const real64 *left, const real64 *right, size_t count);
extern real64 blaze_kernel_dot_fusedf64(const real64 *left, const real64 *right, size_t count);
extern real64 blaze_kernel_squared_distancef64(const real64 *left, const real64 *right, size_t count);
extern real64 blaze_kernel_squared_distance_fusedf64(const real64 *left, const real64 *right, size_t count);
extern real64 blaze_kernel_sumf64(const real64 *values, size_t count);
extern void   blaze_kernel_add_scaledf64(real64 scale, const real64 *values, real64 *accumulator, size_t count);
extern void   blaze_kernel_add_scaled_fusedf64(real64 scale, const real64 *values, real64 *accumulator, size_t count);
extern void   blaze_kernel_matrix_vectorf64(const real64 *matrix, size_t row_stride, const real64 *vector, real64 *out, uint32 rows, uint32 columns);
extern void   blaze_kernel_matrix_vector_fusedf64(const real64 *matrix, size_t row_stride, const real64 *vector, real64 *out, uint32 rows,
                                                  uint32 columns);
extern void   blaze_kernel_matrix_multiplyf64(const real64 *left, size_t left_stride, const real64 *right, size_t right_stride, real64 *out,
                                              size_t out_stride, uint32 rows, uint32 inner, uint32 columns, NexusThreadsPool *pool);
extern void   blaze_kernel_matrix_multiply_fusedf64(const real64 *left, size_t left_stride, const real64 *right, size_t right_stride, real64 *out,
                                                    size_t out_stride, uint32 rows, uint32 inner, uint32 columns, NexusThreadsPool *pool);
```

the fast loops over arrays of reals, using AVX2 where the processor has it.

```text
A kernel without "fused" in its name gives the same bits on every machine and
path: each product and sum is rounded on its own, in an order that does not
depend on the instruction set. NaN payloads are not part of that promise.
  - dot and sum: element i, below count rounded down to a multiple of 8 (4 for
    real64), is added to lane i mod 32 (16). Lanes a, b, c, d that are a
    quarter of the lanes apart fold as (a + b) + (c + d), then the upper half
    of what remains folds onto the lower until one value is left. The other
    elements are then added in order.
  - squared_distance: (left[i] - right[i]) squared, summed in dot's order.
  - add_scaled: accumulator[i] + (scale * values[i]).
  - matrix_vector: each row's dot with the vector.
  - matrix_multiply: every element of out is 0 plus its products, added in the
    order of the inner index; right-hand rows are never reassociated.
A "fused" kernel rounds each multiply-add once. It is faster and usually more
accurate, but its bits depend on the processor; without FMA it runs the
unfused code. add_scaled has the two forms for the same reason.
```

**Params:**

- `count` elements; zero is allowed and reads nothing
- `row_stride and others` elements from one row to the next, at least the row's length
- `rows, inner, columns` out is rows by columns, left rows by inner, right inner by columns
- `pool` nullable; with one, large products are split by rows
  over it. The result has the same bits either way.

**Ownership:**

every pointer is borrowed. out must not overlap an input;
accumulator may be values itself, or must not overlap it.

**Errors:** NULL pointers with a nonzero size, short strides and overlap assert.

**Thread-safety:** safe from any thread on distinct outputs.

**Complexity:**

dot, squared_distance, sum and add_scaled O(count); matrix_vector O(rows \* columns);
matrix_multiply O(rows \* inner \* columns) with 16 KiB of stack and no
allocation, apart from what a pool job takes.

## RUNTIME-SIZED MATRICES

### `B_MATRIX_ND`

```c
#define B_MATRIX_ND(mutable_pointer_type, const_pointer_type, label) ...
```

borrowed, strided, runtime-sized rectangular matrix views.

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

**Fields:**

- `elements` non-NULL scalar array, with at least capacity elements
- `rows` positive logical row count
- `columns` positive logical column count
- `row_stride` elements between rows; at least columns
- `capacity` accessible elements starting at elements, including padding

**Ownership:** all pointers/storage are borrowed; views never retain resources.

**Thread-safety:** synchronize writes to storage shared by any views.

### `BMatrixNdf`, `BMatrixNdConstf`

```c
typedef BMatrixNdf64      BMatrixNdf;
typedef BMatrixNdConstf64 BMatrixNdConstf;
```

### `blaze_matrixndf32_view_make`

```c
extern BMathStatus blaze_matrixndf32_view_make(real32 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity, BMatrixNdf32 *out);
```

construct a checked BMatrixNdf32 without allocating.

**Returns:** BMS_INVALID_ARGUMENT for invalid spans; otherwise BMS_SUCCESS.

**Ownership:** storage and out are borrowed; output is committed on success.

**Errors:** NULL out asserts.

### `blaze_matrixndf32_const_view_make`

```c
extern BMathStatus blaze_matrixndf32_const_view_make(const real32 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity,
                                                     BMatrixNdConstf32 *out);
```

construct a checked BMatrixNdConstf32 without allocating.

**Returns:** BMS_INVALID_ARGUMENT for invalid spans; otherwise BMS_SUCCESS.

**Ownership:** storage and out are borrowed; output is committed on success.

**Errors:** NULL out asserts.

### `blaze_matrixndf32_read_view_get`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrixndf32_read_view_get(const BMatrixNdf32 *matrix, BMatrixNdConstf32 *out);
```

borrow a read-only descriptor from a BMatrixNdf32.

**Ownership:** descriptors and underlying storage are borrowed.

**Errors:** NULL matrix/out asserts.

### `blaze_matrixndf32_fill`

```c
extern BMathStatus blaze_matrixndf32_fill(BMatrixNdf32 *out, real32 value);
```

fill runtime-sized real32 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndf32_identity_set`

```c
extern BMathStatus blaze_matrixndf32_identity_set(BMatrixNdf32 *out);
```

identity set runtime-sized real32 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndf32_add`

```c
extern BMathStatus blaze_matrixndf32_add(const BMatrixNdConstf32 *a, const BMatrixNdConstf32 *b, BMatrixNdf32 *out);
```

add runtime-sized real32 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndf32_subtract`

```c
extern BMathStatus blaze_matrixndf32_subtract(const BMatrixNdConstf32 *a, const BMatrixNdConstf32 *b, BMatrixNdf32 *out);
```

subtract runtime-sized real32 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndf32_multiply_scalar`

```c
extern BMathStatus blaze_matrixndf32_multiply_scalar(const BMatrixNdConstf32 *a, real32 scalar, BMatrixNdf32 *out);
```

multiply scalar runtime-sized real32 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndf32_multiply`

```c
extern BMathStatus blaze_matrixndf32_multiply(const BMatrixNdConstf32 *a, const BMatrixNdConstf32 *b, BMatrixNdf32 *out);
```

multiply runtime-sized real32 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndf32_multiply_fused`

```c
extern BMathStatus blaze_matrixndf32_multiply_fused(const BMatrixNdConstf32 *a, const BMatrixNdConstf32 *b, BMatrixNdf32 *out);
```

multiply runtime-sized real32 matrices with fused multiply-add.

as blaze_matrixndf32_multiply, rounding once per term instead of
twice. It is close to twice as fast on processors with FMA; its last bits can
differ from a processor without one, which the unfused product never does.
In an OpenBLAS build both products are the backend's.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:** O(rows \* inner \* columns), constant additional storage.

### `blaze_matrixndf32_transpose`

```c
extern BMathStatus blaze_matrixndf32_transpose(const BMatrixNdConstf32 *a, BMatrixNdf32 *out);
```

transpose runtime-sized real32 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndf32_trace_get`

```c
extern BMathStatus blaze_matrixndf32_trace_get(const BMatrixNdConstf32 *a, real32 *out);
```

trace get runtime-sized real32 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndf64_view_make`

```c
extern BMathStatus blaze_matrixndf64_view_make(real64 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity, BMatrixNdf64 *out);
```

construct a checked BMatrixNdf64 without allocating.

**Returns:** BMS_INVALID_ARGUMENT for invalid spans; otherwise BMS_SUCCESS.

**Ownership:** storage and out are borrowed; output is committed on success.

**Errors:** NULL out asserts.

### `blaze_matrixndf64_const_view_make`

```c
extern BMathStatus blaze_matrixndf64_const_view_make(const real64 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity,
                                                     BMatrixNdConstf64 *out);
```

construct a checked BMatrixNdConstf64 without allocating.

**Returns:** BMS_INVALID_ARGUMENT for invalid spans; otherwise BMS_SUCCESS.

**Ownership:** storage and out are borrowed; output is committed on success.

**Errors:** NULL out asserts.

### `blaze_matrixndf64_read_view_get`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrixndf64_read_view_get(const BMatrixNdf64 *matrix, BMatrixNdConstf64 *out);
```

borrow a read-only descriptor from a BMatrixNdf64.

**Ownership:** descriptors and underlying storage are borrowed.

**Errors:** NULL matrix/out asserts.

### `blaze_matrixndf64_fill`

```c
extern BMathStatus blaze_matrixndf64_fill(BMatrixNdf64 *out, real64 value);
```

fill runtime-sized real64 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndf64_identity_set`

```c
extern BMathStatus blaze_matrixndf64_identity_set(BMatrixNdf64 *out);
```

identity set runtime-sized real64 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndf64_add`

```c
extern BMathStatus blaze_matrixndf64_add(const BMatrixNdConstf64 *a, const BMatrixNdConstf64 *b, BMatrixNdf64 *out);
```

add runtime-sized real64 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndf64_subtract`

```c
extern BMathStatus blaze_matrixndf64_subtract(const BMatrixNdConstf64 *a, const BMatrixNdConstf64 *b, BMatrixNdf64 *out);
```

subtract runtime-sized real64 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndf64_multiply_scalar`

```c
extern BMathStatus blaze_matrixndf64_multiply_scalar(const BMatrixNdConstf64 *a, real64 scalar, BMatrixNdf64 *out);
```

multiply scalar runtime-sized real64 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndf64_multiply`

```c
extern BMathStatus blaze_matrixndf64_multiply(const BMatrixNdConstf64 *a, const BMatrixNdConstf64 *b, BMatrixNdf64 *out);
```

multiply runtime-sized real64 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndf64_multiply_fused`

```c
extern BMathStatus blaze_matrixndf64_multiply_fused(const BMatrixNdConstf64 *a, const BMatrixNdConstf64 *b, BMatrixNdf64 *out);
```

multiply runtime-sized real64 matrices with fused multiply-add.

as blaze_matrixndf64_multiply, rounding once per term instead of
twice. It is close to twice as fast on processors with FMA; its last bits can
differ from a processor without one, which the unfused product never does.
In an OpenBLAS build both products are the backend's.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:** O(rows \* inner \* columns), constant additional storage.

### `blaze_matrixndf64_transpose`

```c
extern BMathStatus blaze_matrixndf64_transpose(const BMatrixNdConstf64 *a, BMatrixNdf64 *out);
```

transpose runtime-sized real64 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndf64_trace_get`

```c
extern BMathStatus blaze_matrixndf64_trace_get(const BMatrixNdConstf64 *a, real64 *out);
```

trace get runtime-sized real64 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndi8_view_make`

```c
extern BMathStatus blaze_matrixndi8_view_make(int8 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity, BMatrixNdi8 *out);
```

construct a checked BMatrixNdi8 without allocating.

**Returns:** BMS_INVALID_ARGUMENT for invalid spans; otherwise BMS_SUCCESS.

**Ownership:** storage and out are borrowed; output is committed on success.

**Errors:** NULL out asserts.

### `blaze_matrixndi8_const_view_make`

```c
extern BMathStatus blaze_matrixndi8_const_view_make(const int8 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity,
                                                    BMatrixNdConsti8 *out);
```

construct a checked BMatrixNdConsti8 without allocating.

**Returns:** BMS_INVALID_ARGUMENT for invalid spans; otherwise BMS_SUCCESS.

**Ownership:** storage and out are borrowed; output is committed on success.

**Errors:** NULL out asserts.

### `blaze_matrixndi8_read_view_get`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrixndi8_read_view_get(const BMatrixNdi8 *matrix, BMatrixNdConsti8 *out);
```

borrow a read-only descriptor from a BMatrixNdi8.

**Ownership:** descriptors and underlying storage are borrowed.

**Errors:** NULL matrix/out asserts.

### `blaze_matrixndi8_fill`

```c
extern BMathStatus blaze_matrixndi8_fill(BMatrixNdi8 *out, int8 value);
```

fill runtime-sized int8 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndi8_identity_set`

```c
extern BMathStatus blaze_matrixndi8_identity_set(BMatrixNdi8 *out);
```

identity set runtime-sized int8 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndi8_add`

```c
extern BMathStatus blaze_matrixndi8_add(const BMatrixNdConsti8 *a, const BMatrixNdConsti8 *b, BMatrixNdi8 *out);
```

add runtime-sized int8 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndi8_subtract`

```c
extern BMathStatus blaze_matrixndi8_subtract(const BMatrixNdConsti8 *a, const BMatrixNdConsti8 *b, BMatrixNdi8 *out);
```

subtract runtime-sized int8 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndi8_multiply_scalar`

```c
extern BMathStatus blaze_matrixndi8_multiply_scalar(const BMatrixNdConsti8 *a, int8 scalar, BMatrixNdi8 *out);
```

multiply scalar runtime-sized int8 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndi8_multiply`

```c
extern BMathStatus blaze_matrixndi8_multiply(const BMatrixNdConsti8 *a, const BMatrixNdConsti8 *b, BMatrixNdi8 *out);
```

multiply runtime-sized int8 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndi8_transpose`

```c
extern BMathStatus blaze_matrixndi8_transpose(const BMatrixNdConsti8 *a, BMatrixNdi8 *out);
```

transpose runtime-sized int8 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndi8_trace_get`

```c
extern BMathStatus blaze_matrixndi8_trace_get(const BMatrixNdConsti8 *a, int8 *out);
```

trace get runtime-sized int8 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndi16_view_make`

```c
extern BMathStatus blaze_matrixndi16_view_make(int16 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity, BMatrixNdi16 *out);
```

construct a checked BMatrixNdi16 without allocating.

**Returns:** BMS_INVALID_ARGUMENT for invalid spans; otherwise BMS_SUCCESS.

**Ownership:** storage and out are borrowed; output is committed on success.

**Errors:** NULL out asserts.

### `blaze_matrixndi16_const_view_make`

```c
extern BMathStatus blaze_matrixndi16_const_view_make(const int16 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity,
                                                     BMatrixNdConsti16 *out);
```

construct a checked BMatrixNdConsti16 without allocating.

**Returns:** BMS_INVALID_ARGUMENT for invalid spans; otherwise BMS_SUCCESS.

**Ownership:** storage and out are borrowed; output is committed on success.

**Errors:** NULL out asserts.

### `blaze_matrixndi16_read_view_get`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrixndi16_read_view_get(const BMatrixNdi16 *matrix, BMatrixNdConsti16 *out);
```

borrow a read-only descriptor from a BMatrixNdi16.

**Ownership:** descriptors and underlying storage are borrowed.

**Errors:** NULL matrix/out asserts.

### `blaze_matrixndi16_fill`

```c
extern BMathStatus blaze_matrixndi16_fill(BMatrixNdi16 *out, int16 value);
```

fill runtime-sized int16 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndi16_identity_set`

```c
extern BMathStatus blaze_matrixndi16_identity_set(BMatrixNdi16 *out);
```

identity set runtime-sized int16 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndi16_add`

```c
extern BMathStatus blaze_matrixndi16_add(const BMatrixNdConsti16 *a, const BMatrixNdConsti16 *b, BMatrixNdi16 *out);
```

add runtime-sized int16 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndi16_subtract`

```c
extern BMathStatus blaze_matrixndi16_subtract(const BMatrixNdConsti16 *a, const BMatrixNdConsti16 *b, BMatrixNdi16 *out);
```

subtract runtime-sized int16 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndi16_multiply_scalar`

```c
extern BMathStatus blaze_matrixndi16_multiply_scalar(const BMatrixNdConsti16 *a, int16 scalar, BMatrixNdi16 *out);
```

multiply scalar runtime-sized int16 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndi16_multiply`

```c
extern BMathStatus blaze_matrixndi16_multiply(const BMatrixNdConsti16 *a, const BMatrixNdConsti16 *b, BMatrixNdi16 *out);
```

multiply runtime-sized int16 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndi16_transpose`

```c
extern BMathStatus blaze_matrixndi16_transpose(const BMatrixNdConsti16 *a, BMatrixNdi16 *out);
```

transpose runtime-sized int16 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndi16_trace_get`

```c
extern BMathStatus blaze_matrixndi16_trace_get(const BMatrixNdConsti16 *a, int16 *out);
```

trace get runtime-sized int16 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndi32_view_make`

```c
extern BMathStatus blaze_matrixndi32_view_make(int32 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity, BMatrixNdi32 *out);
```

construct a checked BMatrixNdi32 without allocating.

**Returns:** BMS_INVALID_ARGUMENT for invalid spans; otherwise BMS_SUCCESS.

**Ownership:** storage and out are borrowed; output is committed on success.

**Errors:** NULL out asserts.

### `blaze_matrixndi32_const_view_make`

```c
extern BMathStatus blaze_matrixndi32_const_view_make(const int32 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity,
                                                     BMatrixNdConsti32 *out);
```

construct a checked BMatrixNdConsti32 without allocating.

**Returns:** BMS_INVALID_ARGUMENT for invalid spans; otherwise BMS_SUCCESS.

**Ownership:** storage and out are borrowed; output is committed on success.

**Errors:** NULL out asserts.

### `blaze_matrixndi32_read_view_get`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrixndi32_read_view_get(const BMatrixNdi32 *matrix, BMatrixNdConsti32 *out);
```

borrow a read-only descriptor from a BMatrixNdi32.

**Ownership:** descriptors and underlying storage are borrowed.

**Errors:** NULL matrix/out asserts.

### `blaze_matrixndi32_fill`

```c
extern BMathStatus blaze_matrixndi32_fill(BMatrixNdi32 *out, int32 value);
```

fill runtime-sized int32 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndi32_identity_set`

```c
extern BMathStatus blaze_matrixndi32_identity_set(BMatrixNdi32 *out);
```

identity set runtime-sized int32 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndi32_add`

```c
extern BMathStatus blaze_matrixndi32_add(const BMatrixNdConsti32 *a, const BMatrixNdConsti32 *b, BMatrixNdi32 *out);
```

add runtime-sized int32 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndi32_subtract`

```c
extern BMathStatus blaze_matrixndi32_subtract(const BMatrixNdConsti32 *a, const BMatrixNdConsti32 *b, BMatrixNdi32 *out);
```

subtract runtime-sized int32 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndi32_multiply_scalar`

```c
extern BMathStatus blaze_matrixndi32_multiply_scalar(const BMatrixNdConsti32 *a, int32 scalar, BMatrixNdi32 *out);
```

multiply scalar runtime-sized int32 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndi32_multiply`

```c
extern BMathStatus blaze_matrixndi32_multiply(const BMatrixNdConsti32 *a, const BMatrixNdConsti32 *b, BMatrixNdi32 *out);
```

multiply runtime-sized int32 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndi32_transpose`

```c
extern BMathStatus blaze_matrixndi32_transpose(const BMatrixNdConsti32 *a, BMatrixNdi32 *out);
```

transpose runtime-sized int32 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndi32_trace_get`

```c
extern BMathStatus blaze_matrixndi32_trace_get(const BMatrixNdConsti32 *a, int32 *out);
```

trace get runtime-sized int32 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndi64_view_make`

```c
extern BMathStatus blaze_matrixndi64_view_make(int64 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity, BMatrixNdi64 *out);
```

construct a checked BMatrixNdi64 without allocating.

**Returns:** BMS_INVALID_ARGUMENT for invalid spans; otherwise BMS_SUCCESS.

**Ownership:** storage and out are borrowed; output is committed on success.

**Errors:** NULL out asserts.

### `blaze_matrixndi64_const_view_make`

```c
extern BMathStatus blaze_matrixndi64_const_view_make(const int64 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity,
                                                     BMatrixNdConsti64 *out);
```

construct a checked BMatrixNdConsti64 without allocating.

**Returns:** BMS_INVALID_ARGUMENT for invalid spans; otherwise BMS_SUCCESS.

**Ownership:** storage and out are borrowed; output is committed on success.

**Errors:** NULL out asserts.

### `blaze_matrixndi64_read_view_get`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrixndi64_read_view_get(const BMatrixNdi64 *matrix, BMatrixNdConsti64 *out);
```

borrow a read-only descriptor from a BMatrixNdi64.

**Ownership:** descriptors and underlying storage are borrowed.

**Errors:** NULL matrix/out asserts.

### `blaze_matrixndi64_fill`

```c
extern BMathStatus blaze_matrixndi64_fill(BMatrixNdi64 *out, int64 value);
```

fill runtime-sized int64 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndi64_identity_set`

```c
extern BMathStatus blaze_matrixndi64_identity_set(BMatrixNdi64 *out);
```

identity set runtime-sized int64 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndi64_add`

```c
extern BMathStatus blaze_matrixndi64_add(const BMatrixNdConsti64 *a, const BMatrixNdConsti64 *b, BMatrixNdi64 *out);
```

add runtime-sized int64 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndi64_subtract`

```c
extern BMathStatus blaze_matrixndi64_subtract(const BMatrixNdConsti64 *a, const BMatrixNdConsti64 *b, BMatrixNdi64 *out);
```

subtract runtime-sized int64 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndi64_multiply_scalar`

```c
extern BMathStatus blaze_matrixndi64_multiply_scalar(const BMatrixNdConsti64 *a, int64 scalar, BMatrixNdi64 *out);
```

multiply scalar runtime-sized int64 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndi64_multiply`

```c
extern BMathStatus blaze_matrixndi64_multiply(const BMatrixNdConsti64 *a, const BMatrixNdConsti64 *b, BMatrixNdi64 *out);
```

multiply runtime-sized int64 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndi64_transpose`

```c
extern BMathStatus blaze_matrixndi64_transpose(const BMatrixNdConsti64 *a, BMatrixNdi64 *out);
```

transpose runtime-sized int64 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndi64_trace_get`

```c
extern BMathStatus blaze_matrixndi64_trace_get(const BMatrixNdConsti64 *a, int64 *out);
```

trace get runtime-sized int64 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndu8_view_make`

```c
extern BMathStatus blaze_matrixndu8_view_make(uint8 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity, BMatrixNdu8 *out);
```

construct a checked BMatrixNdu8 without allocating.

**Returns:** BMS_INVALID_ARGUMENT for invalid spans; otherwise BMS_SUCCESS.

**Ownership:** storage and out are borrowed; output is committed on success.

**Errors:** NULL out asserts.

### `blaze_matrixndu8_const_view_make`

```c
extern BMathStatus blaze_matrixndu8_const_view_make(const uint8 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity,
                                                    BMatrixNdConstu8 *out);
```

construct a checked BMatrixNdConstu8 without allocating.

**Returns:** BMS_INVALID_ARGUMENT for invalid spans; otherwise BMS_SUCCESS.

**Ownership:** storage and out are borrowed; output is committed on success.

**Errors:** NULL out asserts.

### `blaze_matrixndu8_read_view_get`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrixndu8_read_view_get(const BMatrixNdu8 *matrix, BMatrixNdConstu8 *out);
```

borrow a read-only descriptor from a BMatrixNdu8.

**Ownership:** descriptors and underlying storage are borrowed.

**Errors:** NULL matrix/out asserts.

### `blaze_matrixndu8_fill`

```c
extern BMathStatus blaze_matrixndu8_fill(BMatrixNdu8 *out, uint8 value);
```

fill runtime-sized uint8 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndu8_identity_set`

```c
extern BMathStatus blaze_matrixndu8_identity_set(BMatrixNdu8 *out);
```

identity set runtime-sized uint8 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndu8_add`

```c
extern BMathStatus blaze_matrixndu8_add(const BMatrixNdConstu8 *a, const BMatrixNdConstu8 *b, BMatrixNdu8 *out);
```

add runtime-sized uint8 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndu8_subtract`

```c
extern BMathStatus blaze_matrixndu8_subtract(const BMatrixNdConstu8 *a, const BMatrixNdConstu8 *b, BMatrixNdu8 *out);
```

subtract runtime-sized uint8 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndu8_multiply_scalar`

```c
extern BMathStatus blaze_matrixndu8_multiply_scalar(const BMatrixNdConstu8 *a, uint8 scalar, BMatrixNdu8 *out);
```

multiply scalar runtime-sized uint8 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndu8_multiply`

```c
extern BMathStatus blaze_matrixndu8_multiply(const BMatrixNdConstu8 *a, const BMatrixNdConstu8 *b, BMatrixNdu8 *out);
```

multiply runtime-sized uint8 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndu8_transpose`

```c
extern BMathStatus blaze_matrixndu8_transpose(const BMatrixNdConstu8 *a, BMatrixNdu8 *out);
```

transpose runtime-sized uint8 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndu8_trace_get`

```c
extern BMathStatus blaze_matrixndu8_trace_get(const BMatrixNdConstu8 *a, uint8 *out);
```

trace get runtime-sized uint8 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndu16_view_make`

```c
extern BMathStatus blaze_matrixndu16_view_make(uint16 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity, BMatrixNdu16 *out);
```

construct a checked BMatrixNdu16 without allocating.

**Returns:** BMS_INVALID_ARGUMENT for invalid spans; otherwise BMS_SUCCESS.

**Ownership:** storage and out are borrowed; output is committed on success.

**Errors:** NULL out asserts.

### `blaze_matrixndu16_const_view_make`

```c
extern BMathStatus blaze_matrixndu16_const_view_make(const uint16 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity,
                                                     BMatrixNdConstu16 *out);
```

construct a checked BMatrixNdConstu16 without allocating.

**Returns:** BMS_INVALID_ARGUMENT for invalid spans; otherwise BMS_SUCCESS.

**Ownership:** storage and out are borrowed; output is committed on success.

**Errors:** NULL out asserts.

### `blaze_matrixndu16_read_view_get`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrixndu16_read_view_get(const BMatrixNdu16 *matrix, BMatrixNdConstu16 *out);
```

borrow a read-only descriptor from a BMatrixNdu16.

**Ownership:** descriptors and underlying storage are borrowed.

**Errors:** NULL matrix/out asserts.

### `blaze_matrixndu16_fill`

```c
extern BMathStatus blaze_matrixndu16_fill(BMatrixNdu16 *out, uint16 value);
```

fill runtime-sized uint16 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndu16_identity_set`

```c
extern BMathStatus blaze_matrixndu16_identity_set(BMatrixNdu16 *out);
```

identity set runtime-sized uint16 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndu16_add`

```c
extern BMathStatus blaze_matrixndu16_add(const BMatrixNdConstu16 *a, const BMatrixNdConstu16 *b, BMatrixNdu16 *out);
```

add runtime-sized uint16 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndu16_subtract`

```c
extern BMathStatus blaze_matrixndu16_subtract(const BMatrixNdConstu16 *a, const BMatrixNdConstu16 *b, BMatrixNdu16 *out);
```

subtract runtime-sized uint16 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndu16_multiply_scalar`

```c
extern BMathStatus blaze_matrixndu16_multiply_scalar(const BMatrixNdConstu16 *a, uint16 scalar, BMatrixNdu16 *out);
```

multiply scalar runtime-sized uint16 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndu16_multiply`

```c
extern BMathStatus blaze_matrixndu16_multiply(const BMatrixNdConstu16 *a, const BMatrixNdConstu16 *b, BMatrixNdu16 *out);
```

multiply runtime-sized uint16 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndu16_transpose`

```c
extern BMathStatus blaze_matrixndu16_transpose(const BMatrixNdConstu16 *a, BMatrixNdu16 *out);
```

transpose runtime-sized uint16 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndu16_trace_get`

```c
extern BMathStatus blaze_matrixndu16_trace_get(const BMatrixNdConstu16 *a, uint16 *out);
```

trace get runtime-sized uint16 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndu32_view_make`

```c
extern BMathStatus blaze_matrixndu32_view_make(uint32 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity, BMatrixNdu32 *out);
```

construct a checked BMatrixNdu32 without allocating.

**Returns:** BMS_INVALID_ARGUMENT for invalid spans; otherwise BMS_SUCCESS.

**Ownership:** storage and out are borrowed; output is committed on success.

**Errors:** NULL out asserts.

### `blaze_matrixndu32_const_view_make`

```c
extern BMathStatus blaze_matrixndu32_const_view_make(const uint32 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity,
                                                     BMatrixNdConstu32 *out);
```

construct a checked BMatrixNdConstu32 without allocating.

**Returns:** BMS_INVALID_ARGUMENT for invalid spans; otherwise BMS_SUCCESS.

**Ownership:** storage and out are borrowed; output is committed on success.

**Errors:** NULL out asserts.

### `blaze_matrixndu32_read_view_get`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrixndu32_read_view_get(const BMatrixNdu32 *matrix, BMatrixNdConstu32 *out);
```

borrow a read-only descriptor from a BMatrixNdu32.

**Ownership:** descriptors and underlying storage are borrowed.

**Errors:** NULL matrix/out asserts.

### `blaze_matrixndu32_fill`

```c
extern BMathStatus blaze_matrixndu32_fill(BMatrixNdu32 *out, uint32 value);
```

fill runtime-sized uint32 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndu32_identity_set`

```c
extern BMathStatus blaze_matrixndu32_identity_set(BMatrixNdu32 *out);
```

identity set runtime-sized uint32 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndu32_add`

```c
extern BMathStatus blaze_matrixndu32_add(const BMatrixNdConstu32 *a, const BMatrixNdConstu32 *b, BMatrixNdu32 *out);
```

add runtime-sized uint32 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndu32_subtract`

```c
extern BMathStatus blaze_matrixndu32_subtract(const BMatrixNdConstu32 *a, const BMatrixNdConstu32 *b, BMatrixNdu32 *out);
```

subtract runtime-sized uint32 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndu32_multiply_scalar`

```c
extern BMathStatus blaze_matrixndu32_multiply_scalar(const BMatrixNdConstu32 *a, uint32 scalar, BMatrixNdu32 *out);
```

multiply scalar runtime-sized uint32 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndu32_multiply`

```c
extern BMathStatus blaze_matrixndu32_multiply(const BMatrixNdConstu32 *a, const BMatrixNdConstu32 *b, BMatrixNdu32 *out);
```

multiply runtime-sized uint32 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndu32_transpose`

```c
extern BMathStatus blaze_matrixndu32_transpose(const BMatrixNdConstu32 *a, BMatrixNdu32 *out);
```

transpose runtime-sized uint32 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndu32_trace_get`

```c
extern BMathStatus blaze_matrixndu32_trace_get(const BMatrixNdConstu32 *a, uint32 *out);
```

trace get runtime-sized uint32 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndu64_view_make`

```c
extern BMathStatus blaze_matrixndu64_view_make(uint64 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity, BMatrixNdu64 *out);
```

construct a checked BMatrixNdu64 without allocating.

**Returns:** BMS_INVALID_ARGUMENT for invalid spans; otherwise BMS_SUCCESS.

**Ownership:** storage and out are borrowed; output is committed on success.

**Errors:** NULL out asserts.

### `blaze_matrixndu64_const_view_make`

```c
extern BMathStatus blaze_matrixndu64_const_view_make(const uint64 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity,
                                                     BMatrixNdConstu64 *out);
```

construct a checked BMatrixNdConstu64 without allocating.

**Returns:** BMS_INVALID_ARGUMENT for invalid spans; otherwise BMS_SUCCESS.

**Ownership:** storage and out are borrowed; output is committed on success.

**Errors:** NULL out asserts.

### `blaze_matrixndu64_read_view_get`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrixndu64_read_view_get(const BMatrixNdu64 *matrix, BMatrixNdConstu64 *out);
```

borrow a read-only descriptor from a BMatrixNdu64.

**Ownership:** descriptors and underlying storage are borrowed.

**Errors:** NULL matrix/out asserts.

### `blaze_matrixndu64_fill`

```c
extern BMathStatus blaze_matrixndu64_fill(BMatrixNdu64 *out, uint64 value);
```

fill runtime-sized uint64 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndu64_identity_set`

```c
extern BMathStatus blaze_matrixndu64_identity_set(BMatrixNdu64 *out);
```

identity set runtime-sized uint64 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndu64_add`

```c
extern BMathStatus blaze_matrixndu64_add(const BMatrixNdConstu64 *a, const BMatrixNdConstu64 *b, BMatrixNdu64 *out);
```

add runtime-sized uint64 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndu64_subtract`

```c
extern BMathStatus blaze_matrixndu64_subtract(const BMatrixNdConstu64 *a, const BMatrixNdConstu64 *b, BMatrixNdu64 *out);
```

subtract runtime-sized uint64 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndu64_multiply_scalar`

```c
extern BMathStatus blaze_matrixndu64_multiply_scalar(const BMatrixNdConstu64 *a, uint64 scalar, BMatrixNdu64 *out);
```

multiply scalar runtime-sized uint64 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndu64_multiply`

```c
extern BMathStatus blaze_matrixndu64_multiply(const BMatrixNdConstu64 *a, const BMatrixNdConstu64 *b, BMatrixNdu64 *out);
```

multiply runtime-sized uint64 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndu64_transpose`

```c
extern BMathStatus blaze_matrixndu64_transpose(const BMatrixNdConstu64 *a, BMatrixNdu64 *out);
```

transpose runtime-sized uint64 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndu64_trace_get`

```c
extern BMathStatus blaze_matrixndu64_trace_get(const BMatrixNdConstu64 *a, uint64 *out);
```

trace get runtime-sized uint64 matrices.

**Returns:** BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, or OVERLAP.

**Ownership:** pointers are borrowed; overlap rules are in the view contract.

**Errors:** NULL descriptor/output pointers assert.

**Complexity:**

multiplication O(rows \* inner \* columns); other operations
O(logical elements) or O(diagonal length), constant additional storage.

### `blaze_matrixndf32_workspace_count_get`

```c
extern BMathStatus blaze_matrixndf32_workspace_count_get(uint32 dimension, uint32 right_columns, size_t *out_count);
```

get packed elimination workspace capacity for real32.

dimension squared plus dimension \* right_columns elements;
use right_columns == dimension for inverse, zero for determinant.

**Returns:** BMS_SUCCESS or BMS_INVALID_ARGUMENT on zero/overflowing dimension.

**Ownership:** out_count is borrowed and committed only on success.

**Errors:** NULL out_count asserts.

### `blaze_matrixndf32_solve`

```c
extern BMathStatus blaze_matrixndf32_solve(const BMatrixNdConstf32 *matrix, const BMatrixNdConstf32 *right, BMatrixNdf32 *out, real32 *workspace,
                                           size_t workspace_count);
```

solve a runtime-sized square real32 matrix.

Partial pivoting; solve supports multiple RHS columns. Workspace holds
packed copies and must be disjoint from input/output spans. Outputs
may overlap inputs and are committed only on success; scratch may
change on failure. Determinants use a scaled mantissa/exponent product
to avoid intermediate product overflow; singular determinants are zero.

**Returns:**

BMS_SUCCESS or a shape, workspace, overlap, singular, invalid,
or non-finite status. A finite determinant may underflow to zero.

**Ownership:** all descriptors, scalar arrays and scratch are borrowed.

**Errors:** NULL descriptors/output/workspace assert.

**Complexity:**

O(n^3 + n^2 \* right_columns) time for elimination; workspace
capacity is supplied by workspace_count_get; no allocation or recursion.

### `blaze_matrixndf32_invert`

```c
extern BMathStatus blaze_matrixndf32_invert(const BMatrixNdConstf32 *matrix, BMatrixNdf32 *out, real32 *workspace, size_t workspace_count);
```

invert a runtime-sized square real32 matrix.

Partial pivoting; solve supports multiple RHS columns. Workspace holds
packed copies and must be disjoint from input/output spans. Outputs
may overlap inputs and are committed only on success; scratch may
change on failure. Determinants use a scaled mantissa/exponent product
to avoid intermediate product overflow; singular determinants are zero.

**Returns:**

BMS_SUCCESS or a shape, workspace, overlap, singular, invalid,
or non-finite status. A finite determinant may underflow to zero.

**Ownership:** all descriptors, scalar arrays and scratch are borrowed.

**Errors:** NULL descriptors/output/workspace assert.

**Complexity:**

O(n^3 + n^2 \* right_columns) time for elimination; workspace
capacity is supplied by workspace_count_get; no allocation or recursion.

### `blaze_matrixndf32_determinant_get`

```c
extern BMathStatus blaze_matrixndf32_determinant_get(const BMatrixNdConstf32 *matrix, real32 *out, real32 *workspace, size_t workspace_count);
```

determinant get a runtime-sized square real32 matrix.

Partial pivoting; solve supports multiple RHS columns. Workspace holds
packed copies and must be disjoint from input/output spans. Outputs
may overlap inputs and are committed only on success; scratch may
change on failure. Determinants use a scaled mantissa/exponent product
to avoid intermediate product overflow; singular determinants are zero.

**Returns:**

BMS_SUCCESS or a shape, workspace, overlap, singular, invalid,
or non-finite status. A finite determinant may underflow to zero.

**Ownership:** all descriptors, scalar arrays and scratch are borrowed.

**Errors:** NULL descriptors/output/workspace assert.

**Complexity:**

O(n^3 + n^2 \* right_columns) time for elimination; workspace
capacity is supplied by workspace_count_get; no allocation or recursion.

### `blaze_matrixndf64_workspace_count_get`

```c
extern BMathStatus blaze_matrixndf64_workspace_count_get(uint32 dimension, uint32 right_columns, size_t *out_count);
```

get packed elimination workspace capacity for real64.

dimension squared plus dimension \* right_columns elements;
use right_columns == dimension for inverse, zero for determinant.

**Returns:** BMS_SUCCESS or BMS_INVALID_ARGUMENT on zero/overflowing dimension.

**Ownership:** out_count is borrowed and committed only on success.

**Errors:** NULL out_count asserts.

### `blaze_matrixndf64_solve`

```c
extern BMathStatus blaze_matrixndf64_solve(const BMatrixNdConstf64 *matrix, const BMatrixNdConstf64 *right, BMatrixNdf64 *out, real64 *workspace,
                                           size_t workspace_count);
```

solve a runtime-sized square real64 matrix.

Partial pivoting; solve supports multiple RHS columns. Workspace holds
packed copies and must be disjoint from input/output spans. Outputs
may overlap inputs and are committed only on success; scratch may
change on failure. Determinants use a scaled mantissa/exponent product
to avoid intermediate product overflow; singular determinants are zero.

**Returns:**

BMS_SUCCESS or a shape, workspace, overlap, singular, invalid,
or non-finite status. A finite determinant may underflow to zero.

**Ownership:** all descriptors, scalar arrays and scratch are borrowed.

**Errors:** NULL descriptors/output/workspace assert.

**Complexity:**

O(n^3 + n^2 \* right_columns) time for elimination; workspace
capacity is supplied by workspace_count_get; no allocation or recursion.

### `blaze_matrixndf64_invert`

```c
extern BMathStatus blaze_matrixndf64_invert(const BMatrixNdConstf64 *matrix, BMatrixNdf64 *out, real64 *workspace, size_t workspace_count);
```

invert a runtime-sized square real64 matrix.

Partial pivoting; solve supports multiple RHS columns. Workspace holds
packed copies and must be disjoint from input/output spans. Outputs
may overlap inputs and are committed only on success; scratch may
change on failure. Determinants use a scaled mantissa/exponent product
to avoid intermediate product overflow; singular determinants are zero.

**Returns:**

BMS_SUCCESS or a shape, workspace, overlap, singular, invalid,
or non-finite status. A finite determinant may underflow to zero.

**Ownership:** all descriptors, scalar arrays and scratch are borrowed.

**Errors:** NULL descriptors/output/workspace assert.

**Complexity:**

O(n^3 + n^2 \* right_columns) time for elimination; workspace
capacity is supplied by workspace_count_get; no allocation or recursion.

### `blaze_matrixndf64_determinant_get`

```c
extern BMathStatus blaze_matrixndf64_determinant_get(const BMatrixNdConstf64 *matrix, real64 *out, real64 *workspace, size_t workspace_count);
```

determinant get a runtime-sized square real64 matrix.

Partial pivoting; solve supports multiple RHS columns. Workspace holds
packed copies and must be disjoint from input/output spans. Outputs
may overlap inputs and are committed only on success; scratch may
change on failure. Determinants use a scaled mantissa/exponent product
to avoid intermediate product overflow; singular determinants are zero.

**Returns:**

BMS_SUCCESS or a shape, workspace, overlap, singular, invalid,
or non-finite status. A finite determinant may underflow to zero.

**Ownership:** all descriptors, scalar arrays and scratch are borrowed.

**Errors:** NULL descriptors/output/workspace assert.

**Complexity:**

O(n^3 + n^2 \* right_columns) time for elimination; workspace
capacity is supplied by workspace_count_get; no allocation or recursion.

### `blaze_matrixndf_view_make`

```c
static NEXUS_MAYBE_UNUSED BMathStatus blaze_matrixndf_view_make(f_real *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity,
                                                                BMatrixNdf *out);
```

dispatch blaze_matrixndf_view_make in the configured floating precision.

**Returns:** the fixed-width operation status; see the nD view contract.

**Ownership:** pointers are borrowed.

**Errors:** NULL descriptors/output/workspace assert as in the target operation.

### `blaze_matrixndf_const_view_make`

```c
static NEXUS_MAYBE_UNUSED BMathStatus blaze_matrixndf_const_view_make(const f_real *elements, uint32 rows, uint32 columns, size_t row_stride,
                                                                      size_t capacity, BMatrixNdConstf *out);
```

dispatch blaze_matrixndf_const_view_make in the configured floating precision.

**Returns:** the fixed-width operation status; see the nD view contract.

**Ownership:** pointers are borrowed.

**Errors:** NULL descriptors/output/workspace assert as in the target operation.

### `blaze_matrixndf_fill`

```c
static NEXUS_MAYBE_UNUSED BMathStatus blaze_matrixndf_fill(BMatrixNdf *out, f_real value);
```

dispatch blaze_matrixndf_fill in the configured floating precision.

**Returns:** the fixed-width operation status; see the nD view contract.

**Ownership:** pointers are borrowed.

**Errors:** NULL descriptors/output/workspace assert as in the target operation.

### `blaze_matrixndf_identity_set`

```c
static NEXUS_MAYBE_UNUSED BMathStatus blaze_matrixndf_identity_set(BMatrixNdf *out);
```

dispatch blaze_matrixndf_identity_set in the configured floating precision.

**Returns:** the fixed-width operation status; see the nD view contract.

**Ownership:** pointers are borrowed.

**Errors:** NULL descriptors/output/workspace assert as in the target operation.

### `blaze_matrixndf_add`

```c
static NEXUS_MAYBE_UNUSED BMathStatus blaze_matrixndf_add(const BMatrixNdConstf *a, const BMatrixNdConstf *b, BMatrixNdf *out);
```

dispatch blaze_matrixndf_add in the configured floating precision.

**Returns:** the fixed-width operation status; see the nD view contract.

**Ownership:** pointers are borrowed.

**Errors:** NULL descriptors/output/workspace assert as in the target operation.

### `blaze_matrixndf_subtract`

```c
static NEXUS_MAYBE_UNUSED BMathStatus blaze_matrixndf_subtract(const BMatrixNdConstf *a, const BMatrixNdConstf *b, BMatrixNdf *out);
```

dispatch blaze_matrixndf_subtract in the configured floating precision.

**Returns:** the fixed-width operation status; see the nD view contract.

**Ownership:** pointers are borrowed.

**Errors:** NULL descriptors/output/workspace assert as in the target operation.

### `blaze_matrixndf_multiply_scalar`

```c
static NEXUS_MAYBE_UNUSED BMathStatus blaze_matrixndf_multiply_scalar(const BMatrixNdConstf *a, f_real scalar, BMatrixNdf *out);
```

dispatch blaze_matrixndf_multiply_scalar in the configured floating precision.

**Returns:** the fixed-width operation status; see the nD view contract.

**Ownership:** pointers are borrowed.

**Errors:** NULL descriptors/output/workspace assert as in the target operation.

### `blaze_matrixndf_multiply`

```c
static NEXUS_MAYBE_UNUSED BMathStatus blaze_matrixndf_multiply(const BMatrixNdConstf *a, const BMatrixNdConstf *b, BMatrixNdf *out);
```

dispatch blaze_matrixndf_multiply in the configured floating precision.

**Returns:** the fixed-width operation status; see the nD view contract.

**Ownership:** pointers are borrowed.

**Errors:** NULL descriptors/output/workspace assert as in the target operation.

### `blaze_matrixndf_multiply_fused`

Summary: dispatch blaze_matrixndf_multiply_fused in the configured floating precision.

```c
static NEXUS_MAYBE_UNUSED BMathStatus blaze_matrixndf_multiply_fused(const BMatrixNdConstf *a, const BMatrixNdConstf *b, BMatrixNdf *out);
```

### `blaze_matrixndf_transpose`

```c
static NEXUS_MAYBE_UNUSED BMathStatus blaze_matrixndf_transpose(const BMatrixNdConstf *a, BMatrixNdf *out);
```

dispatch blaze_matrixndf_transpose in the configured floating precision.

**Returns:** the fixed-width operation status; see the nD view contract.

**Ownership:** pointers are borrowed.

**Errors:** NULL descriptors/output/workspace assert as in the target operation.

### `blaze_matrixndf_trace_get`

```c
static NEXUS_MAYBE_UNUSED BMathStatus blaze_matrixndf_trace_get(const BMatrixNdConstf *a, f_real *out);
```

dispatch blaze_matrixndf_trace_get in the configured floating precision.

**Returns:** the fixed-width operation status; see the nD view contract.

**Ownership:** pointers are borrowed.

**Errors:** NULL descriptors/output/workspace assert as in the target operation.

### `blaze_matrixndf_workspace_count_get`

```c
static NEXUS_MAYBE_UNUSED BMathStatus blaze_matrixndf_workspace_count_get(uint32 dimension, uint32 right_columns, size_t *out_count);
```

dispatch blaze_matrixndf_workspace_count_get in the configured floating precision.

**Returns:** the fixed-width operation status; see the nD view contract.

**Ownership:** pointers are borrowed.

**Errors:** NULL descriptors/output/workspace assert as in the target operation.

### `blaze_matrixndf_solve`

```c
static NEXUS_MAYBE_UNUSED BMathStatus blaze_matrixndf_solve(const BMatrixNdConstf *matrix, const BMatrixNdConstf *right, BMatrixNdf *out,
                                                            f_real *workspace, size_t workspace_count);
```

dispatch blaze_matrixndf_solve in the configured floating precision.

**Returns:** the fixed-width operation status; see the nD view contract.

**Ownership:** pointers are borrowed.

**Errors:** NULL descriptors/output/workspace assert as in the target operation.

### `blaze_matrixndf_invert`

```c
static NEXUS_MAYBE_UNUSED BMathStatus blaze_matrixndf_invert(const BMatrixNdConstf *matrix, BMatrixNdf *out, f_real *workspace,
                                                             size_t workspace_count);
```

dispatch blaze_matrixndf_invert in the configured floating precision.

**Returns:** the fixed-width operation status; see the nD view contract.

**Ownership:** pointers are borrowed.

**Errors:** NULL descriptors/output/workspace assert as in the target operation.

### `blaze_matrixndf_determinant_get`

```c
static NEXUS_MAYBE_UNUSED BMathStatus blaze_matrixndf_determinant_get(const BMatrixNdConstf *matrix, f_real *out, f_real *workspace,
                                                                      size_t workspace_count);
```

dispatch blaze_matrixndf_determinant_get in the configured floating precision.

**Returns:** the fixed-width operation status; see the nD view contract.

**Ownership:** pointers are borrowed.

**Errors:** NULL descriptors/output/workspace assert as in the target operation.

### `blaze_matrixndf_read_view_get`

```c
static NEXUS_MAYBE_UNUSED void blaze_matrixndf_read_view_get(const BMatrixNdf *matrix, BMatrixNdConstf *out);
```

borrow a read-only descriptor in the configured precision.

**Ownership:** descriptors/storage are borrowed.

**Errors:** NULL descriptors assert.

### `BFunctionf`, `BCalculusResultf`, `BCalculusIntervalf`

Configurable precision routes through the fixed-width implementation.

```c
typedef BFunctionf64         BFunctionf;
typedef BCalculusResultf64   BCalculusResultf;
typedef BCalculusIntervalf64 BCalculusIntervalf;
```

### `blaze_calculus_differentiate`

```c
static NEXUS_MAYBE_UNUSED BMathStatus blaze_calculus_differentiate(BFunctionf *function, const void *context, f_real x, f_real step, uint32 order,
                                                                   f_real absolute_tolerance, f_real relative_tolerance, uint32 maximum_evaluations,
                                                                   BCalculusResultf *out);
```

estimate a first or second derivative with Richardson refinement.

order is 1 or 2; step is finite and positive. Uses at most 12
central-difference levels, two samples each, plus one for order 2.
Refinement stops at the requested tolerance, evaluation budget, or roundoff.

**Returns:** a BMathStatus; see the shared numerical-calculus contract.

**Ownership:** pointers are borrowed; workspace and out must be disjoint.

**Errors:** NULL function/out (or integration workspace) asserts.

### `blaze_calculus_integrate`

```c
static NEXUS_MAYBE_UNUSED BMathStatus blaze_calculus_integrate(BFunctionf *function, const void *context, f_real left, f_real right,
                                                               f_real absolute_tolerance, f_real relative_tolerance, uint32 maximum_evaluations,
                                                               BCalculusResultf *out, BCalculusIntervalf *workspace, uint32 workspace_count);
```

integrate over finite bounds with adaptive Gauss-Kronrod 7/15.

Reversed bounds negate the answer; equal bounds require no samples.
Each initial interval costs 15 evaluations and a split costs 30.
workspace_count must be positive. A max-error heap selects refinements
in O(log workspace_count). Nodes are interior in exact arithmetic;
floating rounding can place a sample on an endpoint.
This is a finite-interval quadrature, not a singularity certification.

**Returns:** a BMathStatus; see the shared numerical-calculus contract.

**Ownership:** pointers are borrowed; workspace and out must be disjoint.

**Errors:** NULL function/out (or integration workspace) asserts.

### `blaze_calculus_root_find`

```c
static NEXUS_MAYBE_UNUSED BMathStatus blaze_calculus_root_find(BFunctionf *function, const void *context, f_real left, f_real right,
                                                               f_real absolute_tolerance, f_real relative_tolerance, uint32 maximum_evaluations,
                                                               BCalculusResultf *out);
```

find a bracketed real root with safeguarded secant and bisection.

Requires a continuous function with opposite endpoint signs or an
endpoint root. Each refinement costs one sample. On success the root
lies within absolute_error of value, subject to the continuity premise.
Absolute tolerance has x units and relative tolerance scales with x.

**Returns:** a BMathStatus; see the shared numerical-calculus contract.

**Ownership:** pointers are borrowed; workspace and out must be disjoint.

**Errors:** NULL function/out (or integration workspace) asserts.

### `blaze_matrixnd_layout_validate`

```c
extern NEXUS_NODISCARD boolean blaze_matrixnd_layout_validate(const void *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity,
                                                              size_t scalar_size, size_t *out_span);
```

accepts a strided matrix layout whose byte span is representable.

**Params:**

- `out_span` out; bytes from elements to the end of the last row

**Returns:**

TRUE when elements is non-NULL, both extents are positive, row_stride
and capacity cover a row and every row, and no size or address wraps.

**Errors:**

NULL out_span or zero scalar_size asserts. FALSE leaves out_span
unspecified.

**Complexity:** O(1).

## REUSABLE DENSE FACTORIZATIONS

### `blaze_matrixnd_triangular_solvef32`

```c
extern NEXUS_NODISCARD BMathStatus blaze_matrixnd_triangular_solvef32(const BMatrixNdConstf32 *factor, boolean lower, boolean transpose,
                                                                      boolean unit_diagonal, BMatrixNdf32 *right);
```

blaze_matrixnd_triangular_solvef32 solves a triangular system in place for one or more right sides.

Uses lower/upper, transpose, and unit-diagonal flags. The unused triangle is
ignored by substitution but all logical factor entries must be finite.
Validates layouts, square shape, overlap, and nonzero used diagonals before
changing right. Arithmetic failure can leave a partial right-hand side.

**Params:**

- `factor` borrowed square triangular factor
- `right` in/out; rows equal factor size; columns are independent right sides

**Returns:** BMS_SUCCESS on success; otherwise the explicit status below.

**Ownership:** descriptors, factors, metadata, and output storage remain caller-owned.

**Errors:**

NULL factor or right asserts. Returns BMS_INVALID_ARGUMENT for invalid
spans, BMS_SHAPE_MISMATCH for incompatible dimensions, BMS_OVERLAP for
overlapping factor/right spans, BMS_SINGULAR for a zero non-unit diagonal,
or BMS_NONFINITE for non-finite data/arithmetic.

**Thread-safety:** caller synchronizes shared writable storage; factors can be shared read-only.

**Complexity:** O(N^2 \* R) time, O(1) scratch; no allocation.

### `blaze_matrixnd_lu_factorf32`

```c
extern NEXUS_NODISCARD BMathStatus blaze_matrixnd_lu_factorf32(BMatrixNdf32 *matrix, uint32 *pivots, size_t pivot_capacity);
```

blaze_matrixnd_lu_factorf32 computes a packed partial-pivoting LU factorization in place.

Works for rectangular M-by-N matrices. Unit L is implicit; strict-lower
entries hold its multipliers, and the upper trapezoid holds U. pivots\[k\]
records the zero-based row swapped with k. For P formed by those swaps,
P\*A=L\*U. No arbitrary epsilon rejects small nonzero pivots.
On arithmetic/singular failure, matrix and pivots contain partial factors
and must be discarded. Argument-validation failures precede mutation.

**Params:**

- `matrix` in/out; logical entries become packed factors; padding preserved
- `pivots` out; at least min(rows,columns) uint32 entries

**Returns:** BMS_SUCCESS on success; otherwise the explicit status below.

**Ownership:** descriptors, factors, metadata, and output storage remain caller-owned.

**Errors:**

NULL matrix or pivots asserts. Returns BMS_INVALID_ARGUMENT for invalid
spans, BMS_WORKSPACE_TOO_SMALL for pivot capacity, BMS_OVERLAP for
matrix/pivot overlap, BMS_SINGULAR for an exact zero pivot, or BMS_NONFINITE
for non-finite input/arithmetic.

**Thread-safety:** caller synchronizes shared writable storage; factors can be shared read-only.

**Complexity:** O(M\*N\*min(M,N)) time, O(1) scratch plus caller pivot output; no allocation.

### `blaze_matrixnd_lu_solvef32`

```c
extern NEXUS_NODISCARD BMathStatus blaze_matrixnd_lu_solvef32(const BMatrixNdConstf32 *factor, const uint32 *pivots, size_t pivot_capacity,
                                                              BMatrixNdf32 *right);
```

blaze_matrixnd_lu_solvef32 reuses packed square LU factors to solve in place.

Applies pivot swaps, unit-lower substitution, then upper substitution.
Factors and pivots must come from a successful LU factorization. Invalid
input and zero diagonals are rejected before changing right; arithmetic
failure can leave a partial solution. A factorization is not a condition
estimate or a guarantee of small forward error.

**Params:**

- `factor/pivots` borrowed successful square LU factors and pivot sequence
- `right` in/out; one or more right-hand sides

**Returns:** BMS_SUCCESS on success; otherwise the explicit status below.

**Ownership:** descriptors, factors, metadata, and output storage remain caller-owned.

**Errors:**

NULL factor, pivots, or right asserts. Returns BMS_INVALID_ARGUMENT for
invalid spans/pivot indices; BMS_SHAPE_MISMATCH, BMS_WORKSPACE_TOO_SMALL,
BMS_OVERLAP, BMS_SINGULAR, or BMS_NONFINITE as applicable.

**Thread-safety:** caller synchronizes shared writable storage; factors can be shared read-only.

**Complexity:** O(N^2 \* R) time, O(1) scratch; no allocation.

### `blaze_matrixnd_cholesky_factorf32`

```c
extern NEXUS_NODISCARD BMathStatus blaze_matrixnd_cholesky_factorf32(BMatrixNdf32 *matrix, real32 relative_symmetry_tolerance);
```

blaze_matrixnd_cholesky_factorf32 computes a lower Cholesky factor in place.

Requires symmetric positive-definite input. Symmetry is checked relative
to the largest absolute input entry, with a caller tolerance in \[0,1).
The lower triangle is authoritative after this check. On success A=L\*L^T
and the upper triangle is zero. Strictly positive pivots are required;
there is no hidden covariance regularization or absolute small-pivot cutoff.
Numerical/definiteness failure leaves partial factors; discard them.

**Params:**

- `matrix` in/out; square matrix; padding preserved
- `relative_symmetry_tolerance` finite; zero requires exact symmetry

**Returns:** BMS_SUCCESS on success; otherwise the explicit status below.

**Ownership:** descriptors, factors, metadata, and output storage remain caller-owned.

**Errors:**

NULL matrix asserts. Invalid spans/tolerance or failed symmetry return
BMS_INVALID_ARGUMENT; nonsquare shape returns BMS_SHAPE_MISMATCH;
non-finite input/arithmetic returns BMS_NONFINITE; a nonpositive pivot
returns BMS_NOT_POSITIVE_DEFINITE.

**Thread-safety:** caller synchronizes shared writable storage; factors can be shared read-only.

**Complexity:** O(N^3) time, O(1) scratch; no allocation.

### `blaze_matrixnd_cholesky_solvef32`

```c
extern NEXUS_NODISCARD BMathStatus blaze_matrixnd_cholesky_solvef32(const BMatrixNdConstf32 *factor, BMatrixNdf32 *right);
```

blaze_matrixnd_cholesky_solvef32 reuses a lower Cholesky factor to solve in place.

Applies lower and transposed-lower substitutions. The factor must be a
successful Cholesky factor. Argument/diagonal validation precedes mutation;
arithmetic failure can leave a partial solution.

**Params:**

- `factor` borrowed successful lower Cholesky factor
- `right` in/out; one or more right-hand sides

**Returns:** BMS_SUCCESS on success; otherwise the explicit status below.

**Ownership:** descriptors, factors, metadata, and output storage remain caller-owned.

**Errors:**

NULL factor or right asserts. Returns BMS_INVALID_ARGUMENT,
BMS_SHAPE_MISMATCH, BMS_OVERLAP, BMS_SINGULAR, or BMS_NONFINITE as for
triangular substitution.

**Thread-safety:** caller synchronizes shared writable storage; factors can be shared read-only.

**Complexity:** O(N^2 \* R) time, O(1) scratch; no allocation.

### `blaze_matrixnd_cholesky_log_determinantf32`

```c
extern NEXUS_NODISCARD BMathStatus blaze_matrixnd_cholesky_log_determinantf32(const BMatrixNdConstf32 *factor, real32 *out_value);
```

blaze_matrixnd_cholesky_log_determinantf32 computes log(det(A)) from a lower Cholesky factor.

Uses twice the compensated sum of logarithms of positive factor diagonals;
it never forms the determinant product. No model regularization is applied.

**Params:**

- `factor` borrowed square Cholesky factor
- `out_value` out; assigned only on success

**Returns:** BMS_SUCCESS on success; otherwise the explicit status below.

**Ownership:** descriptors, factors, metadata, and output storage remain caller-owned.

**Errors:**

NULL factor/output asserts. Returns BMS_INVALID_ARGUMENT for invalid
spans, BMS_SHAPE_MISMATCH for nonsquare input, BMS_NONFINITE for non-finite
factors, or BMS_NOT_POSITIVE_DEFINITE for a nonpositive diagonal.

**Thread-safety:** caller synchronizes shared writable storage; factors can be shared read-only.

**Complexity:** O(N^2) validation and O(N) summation; O(1) scratch; no allocation.

### `blaze_matrixnd_qr_factorf32`

```c
extern NEXUS_NODISCARD BMathStatus blaze_matrixnd_qr_factorf32(BMatrixNdf32 *matrix, real32 *tau, size_t tau_capacity, uint32 *permutation,
                                                               size_t permutation_capacity, real32 relative_rank_cutoff, uint32 *out_rank);
```

blaze_matrixnd_qr_factorf32 computes column-pivoted Householder QR factors in place.

For A\[:,permutation\]=Q\*R, stores R on/above the diagonal and Householder
tails below it; each implicit reflector starts with one. tau stores its
scalar coefficients. Recomputed trailing column norms avoid downdate
cancellation. Ratio-based reflector construction and scaled application
reduce overflow risk. Q is not explicitly allocated.
Rank counts |R_ii| > relative_rank_cutoff \* max_j |R_jj|; it is a numerical
estimate, not an exact algebraic rank certificate. Cutoff must be in \[0,1).
Rank-deficient QR still succeeds. Arithmetic failure leaves partial factors
and rank zero; argument-validation failures leave outputs untouched.

**Params:**

- `matrix` in/out; rectangular matrix; padding preserved
- `tau` out; min(rows,columns) entries; disjoint from matrix/permutation/rank
- `permutation` out; columns entries; new column j originated at this index
- `out_rank` out; disjoint from all other writable storage

**Returns:** BMS_SUCCESS on success; otherwise the explicit status below.

**Ownership:** descriptors, factors, metadata, and output storage remain caller-owned.

**Errors:**

NULL matrix/tau/permutation/rank asserts. Returns BMS_INVALID_ARGUMENT
for spans/cutoff, BMS_WORKSPACE_TOO_SMALL for metadata capacities,
BMS_OVERLAP for overlapping outputs, or BMS_NONFINITE for input/arithmetic.

**Thread-safety:** caller synchronizes shared writable storage; factors can be shared read-only.

**Complexity:** O(M\*N\*min(M,N)) time; O(1) scratch plus caller metadata; no allocation.

### `blaze_matrixnd_qr_applyf32`

```c
extern NEXUS_NODISCARD BMathStatus blaze_matrixnd_qr_applyf32(const BMatrixNdConstf32 *factor, const real32 *tau, size_t tau_capacity,
                                                              boolean transpose, BMatrixNdf32 *right);
```

blaze_matrixnd_qr_applyf32 applies Q or Q^T from packed Householder factors in place.

The factor and tau must come from successful QR. transpose selects Q^T;
otherwise applies Q. Does not apply the column permutation. Passing an
identity right-hand side explicitly constructs Q. Validation precedes
mutation; arithmetic failure can leave partial output.

**Params:**

- `factor/tau` borrowed packed QR representation
- `right` in/out; rows equal factor rows; columns are independent vectors

**Returns:** BMS_SUCCESS on success; otherwise the explicit status below.

**Ownership:** descriptors, factors, metadata, and output storage remain caller-owned.

**Errors:**

NULL factor/tau/right asserts. Returns BMS_INVALID_ARGUMENT for invalid
spans or tau outside \[0,2\], BMS_SHAPE_MISMATCH, BMS_WORKSPACE_TOO_SMALL,
BMS_OVERLAP, or BMS_NONFINITE as applicable.

**Thread-safety:** caller synchronizes shared writable storage; factors can be shared read-only.

**Complexity:** O(M \* min(M,N) \* R) time, O(1) scratch; no allocation.

### `blaze_matrixnd_qr_solvef32`

```c
extern NEXUS_NODISCARD BMathStatus blaze_matrixnd_qr_solvef32(const BMatrixNdConstf32 *factor, const real32 *tau, size_t tau_capacity,
                                                              const uint32 *permutation, size_t permutation_capacity, real32 relative_rank_cutoff,
                                                              const BMatrixNdConstf32 *right, BMatrixNdf32 *out, real32 *workspace,
                                                              size_t workspace_count);
```

blaze_matrixnd_qr_solvef32 solves full-column-rank least squares using reusable pivoted QR.

Requires M>=N. Applies Q^T to a workspace copy, solves the leading upper
system, and restores original variable order. Relative cutoff in \[0,1)
rejects numerically rank-deficient factors. Rank-deficient/underdetermined
minimum-norm problems require SVD/pseudoinverse instead.
Output is committed only on success; scratch can change on failure.
Permutation validity is checked in linear time using scratch flags.

**Params:**

- `factor/tau/permutation` borrowed successful QR representation
- `right` borrowed M-by-R right-hand side
- `out` N-by-R output; may overlap right, but not factors or metadata
- `workspace` writable; M\*R+N scalar entries; disjoint from all other storage

**Returns:** BMS_SUCCESS on success; otherwise the explicit status below.

**Ownership:** descriptors, factors, metadata, and output storage remain caller-owned.

**Errors:**

NULL factor/tau/permutation/right/out/workspace asserts. Returns
BMS_INVALID_ARGUMENT for spans, cutoff, or malformed permutation;
BMS_SHAPE_MISMATCH, BMS_WORKSPACE_TOO_SMALL, BMS_OVERLAP, BMS_NONFINITE,
or BMS_SINGULAR for a diagonal at/below the selected rank cutoff.

**Thread-safety:** caller synchronizes shared writable storage; factors can be shared read-only.

**Complexity:** O(M\*N\*R + N^2\*R) time; M\*R+N caller scratch; no allocation.

### `blaze_matrixnd_triangular_solvef64`

```c
extern NEXUS_NODISCARD BMathStatus blaze_matrixnd_triangular_solvef64(const BMatrixNdConstf64 *factor, boolean lower, boolean transpose,
                                                                      boolean unit_diagonal, BMatrixNdf64 *right);
```

blaze_matrixnd_triangular_solvef64 solves a triangular system in place for one or more right sides.

Uses lower/upper, transpose, and unit-diagonal flags. The unused triangle is
ignored by substitution but all logical factor entries must be finite.
Validates layouts, square shape, overlap, and nonzero used diagonals before
changing right. Arithmetic failure can leave a partial right-hand side.

**Params:**

- `factor` borrowed square triangular factor
- `right` in/out; rows equal factor size; columns are independent right sides

**Returns:** BMS_SUCCESS on success; otherwise the explicit status below.

**Ownership:** descriptors, factors, metadata, and output storage remain caller-owned.

**Errors:**

NULL factor or right asserts. Returns BMS_INVALID_ARGUMENT for invalid
spans, BMS_SHAPE_MISMATCH for incompatible dimensions, BMS_OVERLAP for
overlapping factor/right spans, BMS_SINGULAR for a zero non-unit diagonal,
or BMS_NONFINITE for non-finite data/arithmetic.

**Thread-safety:** caller synchronizes shared writable storage; factors can be shared read-only.

**Complexity:** O(N^2 \* R) time, O(1) scratch; no allocation.

### `blaze_matrixnd_lu_factorf64`

```c
extern NEXUS_NODISCARD BMathStatus blaze_matrixnd_lu_factorf64(BMatrixNdf64 *matrix, uint32 *pivots, size_t pivot_capacity);
```

blaze_matrixnd_lu_factorf64 computes a packed partial-pivoting LU factorization in place.

Works for rectangular M-by-N matrices. Unit L is implicit; strict-lower
entries hold its multipliers, and the upper trapezoid holds U. pivots\[k\]
records the zero-based row swapped with k. For P formed by those swaps,
P\*A=L\*U. No arbitrary epsilon rejects small nonzero pivots.
On arithmetic/singular failure, matrix and pivots contain partial factors
and must be discarded. Argument-validation failures precede mutation.

**Params:**

- `matrix` in/out; logical entries become packed factors; padding preserved
- `pivots` out; at least min(rows,columns) uint32 entries

**Returns:** BMS_SUCCESS on success; otherwise the explicit status below.

**Ownership:** descriptors, factors, metadata, and output storage remain caller-owned.

**Errors:**

NULL matrix or pivots asserts. Returns BMS_INVALID_ARGUMENT for invalid
spans, BMS_WORKSPACE_TOO_SMALL for pivot capacity, BMS_OVERLAP for
matrix/pivot overlap, BMS_SINGULAR for an exact zero pivot, or BMS_NONFINITE
for non-finite input/arithmetic.

**Thread-safety:** caller synchronizes shared writable storage; factors can be shared read-only.

**Complexity:** O(M\*N\*min(M,N)) time, O(1) scratch plus caller pivot output; no allocation.

### `blaze_matrixnd_lu_solvef64`

```c
extern NEXUS_NODISCARD BMathStatus blaze_matrixnd_lu_solvef64(const BMatrixNdConstf64 *factor, const uint32 *pivots, size_t pivot_capacity,
                                                              BMatrixNdf64 *right);
```

blaze_matrixnd_lu_solvef64 reuses packed square LU factors to solve in place.

Applies pivot swaps, unit-lower substitution, then upper substitution.
Factors and pivots must come from a successful LU factorization. Invalid
input and zero diagonals are rejected before changing right; arithmetic
failure can leave a partial solution. A factorization is not a condition
estimate or a guarantee of small forward error.

**Params:**

- `factor/pivots` borrowed successful square LU factors and pivot sequence
- `right` in/out; one or more right-hand sides

**Returns:** BMS_SUCCESS on success; otherwise the explicit status below.

**Ownership:** descriptors, factors, metadata, and output storage remain caller-owned.

**Errors:**

NULL factor, pivots, or right asserts. Returns BMS_INVALID_ARGUMENT for
invalid spans/pivot indices; BMS_SHAPE_MISMATCH, BMS_WORKSPACE_TOO_SMALL,
BMS_OVERLAP, BMS_SINGULAR, or BMS_NONFINITE as applicable.

**Thread-safety:** caller synchronizes shared writable storage; factors can be shared read-only.

**Complexity:** O(N^2 \* R) time, O(1) scratch; no allocation.

### `blaze_matrixnd_cholesky_factorf64`

```c
extern NEXUS_NODISCARD BMathStatus blaze_matrixnd_cholesky_factorf64(BMatrixNdf64 *matrix, real64 relative_symmetry_tolerance);
```

blaze_matrixnd_cholesky_factorf64 computes a lower Cholesky factor in place.

Requires symmetric positive-definite input. Symmetry is checked relative
to the largest absolute input entry, with a caller tolerance in \[0,1).
The lower triangle is authoritative after this check. On success A=L\*L^T
and the upper triangle is zero. Strictly positive pivots are required;
there is no hidden covariance regularization or absolute small-pivot cutoff.
Numerical/definiteness failure leaves partial factors; discard them.

**Params:**

- `matrix` in/out; square matrix; padding preserved
- `relative_symmetry_tolerance` finite; zero requires exact symmetry

**Returns:** BMS_SUCCESS on success; otherwise the explicit status below.

**Ownership:** descriptors, factors, metadata, and output storage remain caller-owned.

**Errors:**

NULL matrix asserts. Invalid spans/tolerance or failed symmetry return
BMS_INVALID_ARGUMENT; nonsquare shape returns BMS_SHAPE_MISMATCH;
non-finite input/arithmetic returns BMS_NONFINITE; a nonpositive pivot
returns BMS_NOT_POSITIVE_DEFINITE.

**Thread-safety:** caller synchronizes shared writable storage; factors can be shared read-only.

**Complexity:** O(N^3) time, O(1) scratch; no allocation.

### `blaze_matrixnd_cholesky_solvef64`

```c
extern NEXUS_NODISCARD BMathStatus blaze_matrixnd_cholesky_solvef64(const BMatrixNdConstf64 *factor, BMatrixNdf64 *right);
```

blaze_matrixnd_cholesky_solvef64 reuses a lower Cholesky factor to solve in place.

Applies lower and transposed-lower substitutions. The factor must be a
successful Cholesky factor. Argument/diagonal validation precedes mutation;
arithmetic failure can leave a partial solution.

**Params:**

- `factor` borrowed successful lower Cholesky factor
- `right` in/out; one or more right-hand sides

**Returns:** BMS_SUCCESS on success; otherwise the explicit status below.

**Ownership:** descriptors, factors, metadata, and output storage remain caller-owned.

**Errors:**

NULL factor or right asserts. Returns BMS_INVALID_ARGUMENT,
BMS_SHAPE_MISMATCH, BMS_OVERLAP, BMS_SINGULAR, or BMS_NONFINITE as for
triangular substitution.

**Thread-safety:** caller synchronizes shared writable storage; factors can be shared read-only.

**Complexity:** O(N^2 \* R) time, O(1) scratch; no allocation.

### `blaze_matrixnd_cholesky_log_determinantf64`

```c
extern NEXUS_NODISCARD BMathStatus blaze_matrixnd_cholesky_log_determinantf64(const BMatrixNdConstf64 *factor, real64 *out_value);
```

blaze_matrixnd_cholesky_log_determinantf64 computes log(det(A)) from a lower Cholesky factor.

Uses twice the compensated sum of logarithms of positive factor diagonals;
it never forms the determinant product. No model regularization is applied.

**Params:**

- `factor` borrowed square Cholesky factor
- `out_value` out; assigned only on success

**Returns:** BMS_SUCCESS on success; otherwise the explicit status below.

**Ownership:** descriptors, factors, metadata, and output storage remain caller-owned.

**Errors:**

NULL factor/output asserts. Returns BMS_INVALID_ARGUMENT for invalid
spans, BMS_SHAPE_MISMATCH for nonsquare input, BMS_NONFINITE for non-finite
factors, or BMS_NOT_POSITIVE_DEFINITE for a nonpositive diagonal.

**Thread-safety:** caller synchronizes shared writable storage; factors can be shared read-only.

**Complexity:** O(N^2) validation and O(N) summation; O(1) scratch; no allocation.

### `blaze_matrixnd_qr_factorf64`

```c
extern NEXUS_NODISCARD BMathStatus blaze_matrixnd_qr_factorf64(BMatrixNdf64 *matrix, real64 *tau, size_t tau_capacity, uint32 *permutation,
                                                               size_t permutation_capacity, real64 relative_rank_cutoff, uint32 *out_rank);
```

blaze_matrixnd_qr_factorf64 computes column-pivoted Householder QR factors in place.

For A\[:,permutation\]=Q\*R, stores R on/above the diagonal and Householder
tails below it; each implicit reflector starts with one. tau stores its
scalar coefficients. Recomputed trailing column norms avoid downdate
cancellation. Ratio-based reflector construction and scaled application
reduce overflow risk. Q is not explicitly allocated.
Rank counts |R_ii| > relative_rank_cutoff \* max_j |R_jj|; it is a numerical
estimate, not an exact algebraic rank certificate. Cutoff must be in \[0,1).
Rank-deficient QR still succeeds. Arithmetic failure leaves partial factors
and rank zero; argument-validation failures leave outputs untouched.

**Params:**

- `matrix` in/out; rectangular matrix; padding preserved
- `tau` out; min(rows,columns) entries; disjoint from matrix/permutation/rank
- `permutation` out; columns entries; new column j originated at this index
- `out_rank` out; disjoint from all other writable storage

**Returns:** BMS_SUCCESS on success; otherwise the explicit status below.

**Ownership:** descriptors, factors, metadata, and output storage remain caller-owned.

**Errors:**

NULL matrix/tau/permutation/rank asserts. Returns BMS_INVALID_ARGUMENT
for spans/cutoff, BMS_WORKSPACE_TOO_SMALL for metadata capacities,
BMS_OVERLAP for overlapping outputs, or BMS_NONFINITE for input/arithmetic.

**Thread-safety:** caller synchronizes shared writable storage; factors can be shared read-only.

**Complexity:** O(M\*N\*min(M,N)) time; O(1) scratch plus caller metadata; no allocation.

### `blaze_matrixnd_qr_applyf64`

```c
extern NEXUS_NODISCARD BMathStatus blaze_matrixnd_qr_applyf64(const BMatrixNdConstf64 *factor, const real64 *tau, size_t tau_capacity,
                                                              boolean transpose, BMatrixNdf64 *right);
```

blaze_matrixnd_qr_applyf64 applies Q or Q^T from packed Householder factors in place.

The factor and tau must come from successful QR. transpose selects Q^T;
otherwise applies Q. Does not apply the column permutation. Passing an
identity right-hand side explicitly constructs Q. Validation precedes
mutation; arithmetic failure can leave partial output.

**Params:**

- `factor/tau` borrowed packed QR representation
- `right` in/out; rows equal factor rows; columns are independent vectors

**Returns:** BMS_SUCCESS on success; otherwise the explicit status below.

**Ownership:** descriptors, factors, metadata, and output storage remain caller-owned.

**Errors:**

NULL factor/tau/right asserts. Returns BMS_INVALID_ARGUMENT for invalid
spans or tau outside \[0,2\], BMS_SHAPE_MISMATCH, BMS_WORKSPACE_TOO_SMALL,
BMS_OVERLAP, or BMS_NONFINITE as applicable.

**Thread-safety:** caller synchronizes shared writable storage; factors can be shared read-only.

**Complexity:** O(M \* min(M,N) \* R) time, O(1) scratch; no allocation.

### `blaze_matrixnd_qr_solvef64`

```c
extern NEXUS_NODISCARD BMathStatus blaze_matrixnd_qr_solvef64(const BMatrixNdConstf64 *factor, const real64 *tau, size_t tau_capacity,
                                                              const uint32 *permutation, size_t permutation_capacity, real64 relative_rank_cutoff,
                                                              const BMatrixNdConstf64 *right, BMatrixNdf64 *out, real64 *workspace,
                                                              size_t workspace_count);
```

blaze_matrixnd_qr_solvef64 solves full-column-rank least squares using reusable pivoted QR.

Requires M>=N. Applies Q^T to a workspace copy, solves the leading upper
system, and restores original variable order. Relative cutoff in \[0,1)
rejects numerically rank-deficient factors. Rank-deficient/underdetermined
minimum-norm problems require SVD/pseudoinverse instead.
Output is committed only on success; scratch can change on failure.
Permutation validity is checked in linear time using scratch flags.

**Params:**

- `factor/tau/permutation` borrowed successful QR representation
- `right` borrowed M-by-R right-hand side
- `out` N-by-R output; may overlap right, but not factors or metadata
- `workspace` writable; M\*R+N scalar entries; disjoint from all other storage

**Returns:** BMS_SUCCESS on success; otherwise the explicit status below.

**Ownership:** descriptors, factors, metadata, and output storage remain caller-owned.

**Errors:**

NULL factor/tau/permutation/right/out/workspace asserts. Returns
BMS_INVALID_ARGUMENT for spans, cutoff, or malformed permutation;
BMS_SHAPE_MISMATCH, BMS_WORKSPACE_TOO_SMALL, BMS_OVERLAP, BMS_NONFINITE,
or BMS_SINGULAR for a diagonal at/below the selected rank cutoff.

**Thread-safety:** caller synchronizes shared writable storage; factors can be shared read-only.

**Complexity:** O(M\*N\*R + N^2\*R) time; M\*R+N caller scratch; no allocation.

### `blaze_matrixnd_triangular_solve`

Summary: dispatches blaze_matrixnd_triangular_solve in the caller's floating precision.

```c
static NEXUS_MAYBE_UNUSED BMathStatus blaze_matrixnd_triangular_solve(const BMatrixNdConstf *factor, boolean lower, boolean transpose,
                                                                      boolean unit_diagonal, BMatrixNdf *right);
```

### `blaze_matrixnd_lu_factor`

Summary: dispatches blaze_matrixnd_lu_factor in the caller's floating precision.

```c
static NEXUS_MAYBE_UNUSED BMathStatus blaze_matrixnd_lu_factor(BMatrixNdf *matrix, uint32 *pivots, size_t pivot_capacity);
```

### `blaze_matrixnd_lu_solve`

Summary: dispatches blaze_matrixnd_lu_solve in the caller's floating precision.

```c
static NEXUS_MAYBE_UNUSED BMathStatus blaze_matrixnd_lu_solve(const BMatrixNdConstf *factor, const uint32 *pivots, size_t pivot_capacity,
                                                              BMatrixNdf *right);
```

### `blaze_matrixnd_cholesky_factor`

Summary: dispatches blaze_matrixnd_cholesky_factor in the caller's floating precision.

```c
static NEXUS_MAYBE_UNUSED BMathStatus blaze_matrixnd_cholesky_factor(BMatrixNdf *matrix, f_real relative_symmetry_tolerance);
```

### `blaze_matrixnd_cholesky_solve`

Summary: dispatches blaze_matrixnd_cholesky_solve in the caller's floating precision.

```c
static NEXUS_MAYBE_UNUSED BMathStatus blaze_matrixnd_cholesky_solve(const BMatrixNdConstf *factor, BMatrixNdf *right);
```

### `blaze_matrixnd_cholesky_log_determinant`

Summary: dispatches blaze_matrixnd_cholesky_log_determinant in the caller's floating precision.

```c
static NEXUS_MAYBE_UNUSED BMathStatus blaze_matrixnd_cholesky_log_determinant(const BMatrixNdConstf *factor, f_real *out_value);
```

### `blaze_matrixnd_qr_factor`

Summary: dispatches blaze_matrixnd_qr_factor in the caller's floating precision.

```c
static NEXUS_MAYBE_UNUSED BMathStatus blaze_matrixnd_qr_factor(BMatrixNdf *matrix, f_real *tau, size_t tau_capacity, uint32 *permutation,
                                                               size_t permutation_capacity, f_real relative_rank_cutoff, uint32 *out_rank);
```

### `blaze_matrixnd_qr_apply`

Summary: dispatches blaze_matrixnd_qr_apply in the caller's floating precision.

```c
static NEXUS_MAYBE_UNUSED BMathStatus blaze_matrixnd_qr_apply(const BMatrixNdConstf *factor, const f_real *tau, size_t tau_capacity,
                                                              boolean transpose, BMatrixNdf *right);
```

### `blaze_matrixnd_qr_solve`

Summary: dispatches blaze_matrixnd_qr_solve in the caller's floating precision.

```c
static NEXUS_MAYBE_UNUSED BMathStatus blaze_matrixnd_qr_solve(const BMatrixNdConstf *factor, const f_real *tau, size_t tau_capacity,
                                                              const uint32 *permutation, size_t permutation_capacity, f_real relative_rank_cutoff,
                                                              const BMatrixNdConstf *right, BMatrixNdf *out, f_real *workspace,
                                                              size_t workspace_count);
```

## REAL SPECTRAL DECOMPOSITIONS

### `BMatrixSpectralResult`

```c
typedef struct BMatrixSpectralResult {
  uint32 sweeps;
  real64 residual;
} BMatrixSpectralResult;
```

diagnostics for bounded Jacobi spectral iteration.

sweeps counts completed cyclic sweeps. residual is maximum absolute
normalized column correlation for SVD, or maximum off-diagonal entry divided
by the largest original entry for symmetric eigen iteration. These are working
residuals, not certified forward errors or condition estimates.

### `blaze_matrixnd_eigen_symmetric_workspace_count_get`, `blaze_matrixnd_svd_workspace_count_get`, `blaze_matrixnd_pseudoinverse_workspace_count_get`

```c
extern NEXUS_NODISCARD BMathStatus blaze_matrixnd_eigen_symmetric_workspace_count_get(uint32 dimension, size_t *out_count);
extern NEXUS_NODISCARD BMathStatus blaze_matrixnd_svd_workspace_count_get(uint32 rows, uint32 columns, size_t *out_count);
extern NEXUS_NODISCARD BMathStatus blaze_matrixnd_pseudoinverse_workspace_count_get(uint32 rows, uint32 columns, size_t *out_count);
```

obtain spectral workspace capacities in scalar elements, without allocation.

eigen needs 2\*N\*N; SVD needs M\*N+K\*K+K, K=min(M,N).
Pseudoinverse adds M\*K+K\*N+K for thin factors to the SVD workspace.
The typed calls also check byte/address representability.

**Returns:**

BMS_SUCCESS, or BMS_INVALID_ARGUMENT for zero sizes/count overflow.
out_count is assigned only on success. NULL output asserts.

**Ownership:** output is caller-owned. Thread-safety: reentrant. Complexity: O(1).

### `blaze_matrixnd_eigen_symmetricf32`

```c
extern NEXUS_NODISCARD BMathStatus blaze_matrixnd_eigen_symmetricf32(const BMatrixNdConstf32 *matrix, real32 symmetry_tolerance, real32 tolerance,
                                                                     uint32 maximum_sweeps, real32 *eigenvalues, size_t eigenvalue_capacity,
                                                                     BMatrixNdf32 *eigenvectors, real32 *workspace, size_t workspace_count,
                                                                     BMatrixSpectralResult *result);
```

blaze_matrixnd_eigen_symmetricf32 computes a real symmetric eigendecomposition by cyclic Jacobi rotations.

A=V\*diag(eigenvalues)\*V^T; eigenvalues ascend and eigenvectors are columns.
Requires square input and N-by-N output. Finite symmetry_tolerance is in
\[0,1), relative to maximum absolute input entry; zero requires raw equality.
The lower triangle is authoritative after validation. tolerance is in (0,1)
and controls the working off-diagonal residual. Small eigenvalues need not
have small relative error. Repeated eigenvalues permit arbitrary bases.
Zero/diagonal inputs may converge with zero sweeps.
The converging off-diagonals pass through subnormal numbers, which on x86 can cost this f32 solver an
order of magnitude. The caller's floating-point setting is kept; see nexus_platform_denormal_policy_push.

**Complexity:**

O(maximum_sweeps\*N^3) time plus O(N^2) validation/output; O(N^2) scratch.

**Params:**

matrix is a borrowed finite strided input; outputs/scratch are caller-owned.
  Capacity arguments are scalar element counts. Padding is preserved.
  Outputs may alias input after it has been copied; outputs must be mutually
  disjoint, and scratch/result must be disjoint from all input/output storage.

**Returns:**

BMS_SUCCESS on convergence. NULL required descriptors/storage assert.
Returns BMS_INVALID_ARGUMENT for spans/tolerances/symmetry; BMS_SHAPE_MISMATCH,
BMS_WORKSPACE_TOO_SMALL, BMS_OVERLAP, BMS_NONFINITE as applicable.
BMS_LIMIT means sweep exhaustion; BMS_ROUNDOFF means representable refinement
failed. Final outputs are untouched on failure; workspace may change. result
is updated once iteration starts; otherwise it is untouched.

**Ownership:** no allocation or retained pointers. Thread-safety: reentrant with independent writable buffers.

### `blaze_matrixnd_svdf32`

```c
extern NEXUS_NODISCARD BMathStatus blaze_matrixnd_svdf32(const BMatrixNdConstf32 *matrix, real32 tolerance, uint32 maximum_sweeps,
                                                         BMatrixNdf32 *left_vectors, real32 *singular_values, size_t singular_capacity,
                                                         BMatrixNdf32 *right_transpose, real32 *workspace, size_t workspace_count,
                                                         BMatrixSpectralResult *result);
```

blaze_matrixnd_svdf32 computes a thin real singular value decomposition with one-sided Jacobi rotations.

A=U\*diag(s)\*V^T, K=min(M,N); left_vectors is M-by-K, right_transpose is
K-by-N, singular_values has K nonnegative entries in descending order.
Wide inputs are handled by transposing into workspace. Never forms A^T\*A.
tolerance is finite in (0,1), controlling normalized column correlation.
Values near machine epsilon times dimension are usually appropriate; tighter
targets can fail through roundoff. Zero singular columns receive a completed
orthonormal basis. Signs/repeated-singular-value bases are unspecified.
Rotated subnormal columns are deflated to zero after normal relative
precision is exhausted; untouched tiny orthogonal columns are retained.
Norm/rotation overflow and unrepresentable scale ratios fail explicitly;
this unscaled implementation does not guarantee success across every finite
input's exponent range. Zero/orthogonal inputs may need zero sweeps.

**Complexity:**

O(maximum_sweeps\*M\*N\*K) time plus O(max(M,N)\*K^2) basis completion;
O(M\*N+K^2) caller scratch.

**Params:**

matrix is a borrowed finite strided input; outputs/scratch are caller-owned.
  Capacity arguments are scalar element counts. Padding is preserved.
  Outputs may alias input after it has been copied; outputs must be mutually
  disjoint, and scratch/result must be disjoint from all input/output storage.

**Returns:**

BMS_SUCCESS on convergence. NULL required descriptors/storage assert.
Returns BMS_INVALID_ARGUMENT for spans/tolerances/symmetry; BMS_SHAPE_MISMATCH,
BMS_WORKSPACE_TOO_SMALL, BMS_OVERLAP, BMS_NONFINITE as applicable.
BMS_LIMIT means sweep exhaustion; BMS_ROUNDOFF means representable refinement
failed. Final outputs are untouched on failure; workspace may change. result
is updated once iteration starts; otherwise it is untouched.

**Ownership:** no allocation or retained pointers. Thread-safety: reentrant with independent writable buffers.

### `blaze_matrixnd_pseudoinversef32`

```c
extern NEXUS_NODISCARD BMathStatus blaze_matrixnd_pseudoinversef32(const BMatrixNdConstf32 *matrix, real32 relative_cutoff, real32 tolerance,
                                                                   uint32 maximum_sweeps, BMatrixNdf32 *out, real32 *workspace,
                                                                   size_t workspace_count, BMatrixSpectralResult *result);
```

blaze_matrixnd_pseudoinversef32 computes an SVD-truncated Moore-Penrose pseudoinverse.

Output is N-by-M. Drops s==0 or s/s_max\<=relative_cutoff, finite in \[0,1).
Retained modes contribute V\*(1/s)\*U^T; exponent-scaled products avoid
prematurely overflowing the reciprocal of a tiny singular value. Final
sums can still overflow or lose precision through cancellation. A positive
cutoff gives the pseudoinverse of the truncated model, not of discarded modes.
Inherits SVD tolerance/sweep limits. Use for minimum-norm/rank-deficient
systems; prefer QR/LU/Cholesky solves when their assumptions apply.

**Complexity:**

SVD cost plus O(M\*N\*K); caller scratch from the count query.

**Params:**

matrix is a borrowed finite strided input; outputs/scratch are caller-owned.
  Capacity arguments are scalar element counts. Padding is preserved.
  Outputs may alias input after it has been copied; outputs must be mutually
  disjoint, and scratch/result must be disjoint from all input/output storage.

**Returns:**

BMS_SUCCESS on convergence. NULL required descriptors/storage assert.
Returns BMS_INVALID_ARGUMENT for spans/tolerances/symmetry; BMS_SHAPE_MISMATCH,
BMS_WORKSPACE_TOO_SMALL, BMS_OVERLAP, BMS_NONFINITE as applicable.
BMS_LIMIT means sweep exhaustion; BMS_ROUNDOFF means representable refinement
failed. Final outputs are untouched on failure; workspace may change. result
is updated once iteration starts; otherwise it is untouched.

**Ownership:** no allocation or retained pointers. Thread-safety: reentrant with independent writable buffers.

### `blaze_matrixnd_eigen_symmetricf64`

```c
extern NEXUS_NODISCARD BMathStatus blaze_matrixnd_eigen_symmetricf64(const BMatrixNdConstf64 *matrix, real64 symmetry_tolerance, real64 tolerance,
                                                                     uint32 maximum_sweeps, real64 *eigenvalues, size_t eigenvalue_capacity,
                                                                     BMatrixNdf64 *eigenvectors, real64 *workspace, size_t workspace_count,
                                                                     BMatrixSpectralResult *result);
```

blaze_matrixnd_eigen_symmetricf64 computes a real symmetric eigendecomposition by cyclic Jacobi rotations.

A=V\*diag(eigenvalues)\*V^T; eigenvalues ascend and eigenvectors are columns.
Requires square input and N-by-N output. Finite symmetry_tolerance is in
\[0,1), relative to maximum absolute input entry; zero requires raw equality.
The lower triangle is authoritative after validation. tolerance is in (0,1)
and controls the working off-diagonal residual. Small eigenvalues need not
have small relative error. Repeated eigenvalues permit arbitrary bases.
Zero/diagonal inputs may converge with zero sweeps.

**Complexity:**

O(maximum_sweeps\*N^3) time plus O(N^2) validation/output; O(N^2) scratch.

**Params:**

matrix is a borrowed finite strided input; outputs/scratch are caller-owned.
  Capacity arguments are scalar element counts. Padding is preserved.
  Outputs may alias input after it has been copied; outputs must be mutually
  disjoint, and scratch/result must be disjoint from all input/output storage.

**Returns:**

BMS_SUCCESS on convergence. NULL required descriptors/storage assert.
Returns BMS_INVALID_ARGUMENT for spans/tolerances/symmetry; BMS_SHAPE_MISMATCH,
BMS_WORKSPACE_TOO_SMALL, BMS_OVERLAP, BMS_NONFINITE as applicable.
BMS_LIMIT means sweep exhaustion; BMS_ROUNDOFF means representable refinement
failed. Final outputs are untouched on failure; workspace may change. result
is updated once iteration starts; otherwise it is untouched.

**Ownership:** no allocation or retained pointers. Thread-safety: reentrant with independent writable buffers.

### `blaze_matrixnd_svdf64`

```c
extern NEXUS_NODISCARD BMathStatus blaze_matrixnd_svdf64(const BMatrixNdConstf64 *matrix, real64 tolerance, uint32 maximum_sweeps,
                                                         BMatrixNdf64 *left_vectors, real64 *singular_values, size_t singular_capacity,
                                                         BMatrixNdf64 *right_transpose, real64 *workspace, size_t workspace_count,
                                                         BMatrixSpectralResult *result);
```

blaze_matrixnd_svdf64 computes a thin real singular value decomposition with one-sided Jacobi rotations.

A=U\*diag(s)\*V^T, K=min(M,N); left_vectors is M-by-K, right_transpose is
K-by-N, singular_values has K nonnegative entries in descending order.
Wide inputs are handled by transposing into workspace. Never forms A^T\*A.
tolerance is finite in (0,1), controlling normalized column correlation.
Values near machine epsilon times dimension are usually appropriate; tighter
targets can fail through roundoff. Zero singular columns receive a completed
orthonormal basis. Signs/repeated-singular-value bases are unspecified.
Rotated subnormal columns are deflated to zero after normal relative
precision is exhausted; untouched tiny orthogonal columns are retained.
Norm/rotation overflow and unrepresentable scale ratios fail explicitly;
this unscaled implementation does not guarantee success across every finite
input's exponent range. Zero/orthogonal inputs may need zero sweeps.

**Complexity:**

O(maximum_sweeps\*M\*N\*K) time plus O(max(M,N)\*K^2) basis completion;
O(M\*N+K^2) caller scratch.

**Params:**

matrix is a borrowed finite strided input; outputs/scratch are caller-owned.
  Capacity arguments are scalar element counts. Padding is preserved.
  Outputs may alias input after it has been copied; outputs must be mutually
  disjoint, and scratch/result must be disjoint from all input/output storage.

**Returns:**

BMS_SUCCESS on convergence. NULL required descriptors/storage assert.
Returns BMS_INVALID_ARGUMENT for spans/tolerances/symmetry; BMS_SHAPE_MISMATCH,
BMS_WORKSPACE_TOO_SMALL, BMS_OVERLAP, BMS_NONFINITE as applicable.
BMS_LIMIT means sweep exhaustion; BMS_ROUNDOFF means representable refinement
failed. Final outputs are untouched on failure; workspace may change. result
is updated once iteration starts; otherwise it is untouched.

**Ownership:** no allocation or retained pointers. Thread-safety: reentrant with independent writable buffers.

### `blaze_matrixnd_pseudoinversef64`

```c
extern NEXUS_NODISCARD BMathStatus blaze_matrixnd_pseudoinversef64(const BMatrixNdConstf64 *matrix, real64 relative_cutoff, real64 tolerance,
                                                                   uint32 maximum_sweeps, BMatrixNdf64 *out, real64 *workspace,
                                                                   size_t workspace_count, BMatrixSpectralResult *result);
```

blaze_matrixnd_pseudoinversef64 computes an SVD-truncated Moore-Penrose pseudoinverse.

Output is N-by-M. Drops s==0 or s/s_max\<=relative_cutoff, finite in \[0,1).
Retained modes contribute V\*(1/s)\*U^T; exponent-scaled products avoid
prematurely overflowing the reciprocal of a tiny singular value. Final
sums can still overflow or lose precision through cancellation. A positive
cutoff gives the pseudoinverse of the truncated model, not of discarded modes.
Inherits SVD tolerance/sweep limits. Use for minimum-norm/rank-deficient
systems; prefer QR/LU/Cholesky solves when their assumptions apply.

**Complexity:**

SVD cost plus O(M\*N\*K); caller scratch from the count query.

**Params:**

matrix is a borrowed finite strided input; outputs/scratch are caller-owned.
  Capacity arguments are scalar element counts. Padding is preserved.
  Outputs may alias input after it has been copied; outputs must be mutually
  disjoint, and scratch/result must be disjoint from all input/output storage.

**Returns:**

BMS_SUCCESS on convergence. NULL required descriptors/storage assert.
Returns BMS_INVALID_ARGUMENT for spans/tolerances/symmetry; BMS_SHAPE_MISMATCH,
BMS_WORKSPACE_TOO_SMALL, BMS_OVERLAP, BMS_NONFINITE as applicable.
BMS_LIMIT means sweep exhaustion; BMS_ROUNDOFF means representable refinement
failed. Final outputs are untouched on failure; workspace may change. result
is updated once iteration starts; otherwise it is untouched.

**Ownership:** no allocation or retained pointers. Thread-safety: reentrant with independent writable buffers.

### `blaze_matrixnd_eigen_symmetric_tridiagonal_workspace_count_get`, `blaze_matrixnd_svd_bidiagonal_workspace_count_get`, `blaze_matrixnd_pseudoinverse_bidiagonal_workspace_count_get`

```c
extern NEXUS_NODISCARD BMathStatus blaze_matrixnd_eigen_symmetric_tridiagonal_workspace_count_get(uint32 dimension, size_t *out_count);
extern NEXUS_NODISCARD BMathStatus blaze_matrixnd_svd_bidiagonal_workspace_count_get(uint32 rows, uint32 columns, size_t *out_count);
extern NEXUS_NODISCARD BMathStatus blaze_matrixnd_pseudoinverse_bidiagonal_workspace_count_get(uint32 rows, uint32 columns, size_t *out_count);
```

workspace, in scalar elements, of the fast spectral routines.

a native build needs about 2\*N\*N for the eigen routine and, with
K=min(M,N) and X=max(M,N), about K\*X+K\*K for the SVD, or twice K\*X+K\*K when
X >= 2\*K. An OpenBLAS build needs more; ask, never compute it. The
pseudoinverse adds M\*K+K\*N+K to the SVD's.

**Returns:**

BMS_SUCCESS, or BMS_INVALID_ARGUMENT for zero sizes/count overflow.
out_count is assigned only on success. NULL output asserts.

**Ownership:** output is caller-owned. Thread-safety: reentrant. Complexity: O(1).

### `blaze_matrixnd_eigen_symmetric_tridiagonalf32`, `blaze_matrixnd_eigen_symmetric_tridiagonalf64`

```c
extern NEXUS_NODISCARD BMathStatus blaze_matrixnd_eigen_symmetric_tridiagonalf32(const BMatrixNdConstf32 *matrix, real32 symmetry_tolerance,
                                                                                 real32 *eigenvalues, size_t eigenvalue_capacity,
                                                                                 BMatrixNdf32 *eigenvectors, real32 *workspace,
                                                                                 size_t workspace_count);
extern NEXUS_NODISCARD BMathStatus blaze_matrixnd_eigen_symmetric_tridiagonalf64(const BMatrixNdConstf64 *matrix, real64 symmetry_tolerance,
                                                                                 real64 *eigenvalues, size_t eigenvalue_capacity,
                                                                                 BMatrixNdf64 *eigenvectors, real64 *workspace,
                                                                                 size_t workspace_count);
```

the fast real symmetric eigendecomposition, by tridiagonalisation.

The same result as blaze_matrixnd_eigen_symmetricf64 (ascending eigenvalues,
eigenvectors as columns, lower triangle authoritative after validation), by
Householder tridiagonalisation and implicit QL, many times faster from a few
dozen rows. Choose it unless small eigenvalues matter: its errors are small
against the largest eigenvalue, so an eigenvalue 1e-12 times the largest may
keep only a few digits, where the Jacobi routine usually keeps more on graded
matrices. In an OpenBLAS build LAPACK's divide and conquer computes it.

**Params:**

matrix is a borrowed finite strided input; outputs/scratch are
  caller-owned, capacities in scalar elements, padding preserved. Outputs may
  alias input and must be mutually disjoint; workspace must be disjoint from
  all. Returns: BMS_SUCCESS; BMS_INVALID_ARGUMENT, BMS_SHAPE_MISMATCH,
  BMS_WORKSPACE_TOO_SMALL, BMS_OVERLAP or BMS_NONFINITE; BMS_LIMIT when the
  iteration does not converge. Outputs are untouched on failure.

**Ownership:**

no allocation or retained pointers. Thread-safety: reentrant with
independent writable buffers.

**Complexity:** O(N^3) time, O(N^2) scratch.

### `blaze_matrixnd_svd_bidiagonalf32`, `blaze_matrixnd_svd_bidiagonalf64`

```c
extern NEXUS_NODISCARD BMathStatus blaze_matrixnd_svd_bidiagonalf32(const BMatrixNdConstf32 *matrix, BMatrixNdf32 *left_vectors,
                                                                    real32 *singular_values, size_t singular_capacity, BMatrixNdf32 *right_transpose,
                                                                    real32 *workspace, size_t workspace_count);
extern NEXUS_NODISCARD BMathStatus blaze_matrixnd_svd_bidiagonalf64(const BMatrixNdConstf64 *matrix, BMatrixNdf64 *left_vectors,
                                                                    real64 *singular_values, size_t singular_capacity, BMatrixNdf64 *right_transpose,
                                                                    real64 *workspace, size_t workspace_count);
```

the fast thin singular value decomposition, by bidiagonalisation.

The same result as blaze_matrixnd_svdf64 (A = U\*diag(s)\*V^T, K=min(M,N),
left_vectors M-by-K, right_transpose K-by-N, values descending, orthonormal
even for zero values), by Householder bidiagonalisation and implicit-shift QR,
with a QR factorisation first when one side is twice the other. Choose it
unless tiny singular values matter: its errors are small against the largest,
where the Jacobi routine keeps more digits of small ones. It scales its input,
so no finite range fails. In an OpenBLAS build LAPACK's gesdd computes it.

**Params:**

as blaze_matrixnd_svdf64, without tolerance or sweep limit.

**Returns:**

BMS_SUCCESS; BMS_INVALID_ARGUMENT, BMS_SHAPE_MISMATCH,
BMS_WORKSPACE_TOO_SMALL, BMS_OVERLAP or BMS_NONFINITE; BMS_LIMIT when the
iteration does not converge. Outputs are untouched on failure.

**Ownership:**

no allocation or retained pointers. Thread-safety: reentrant with
independent writable buffers.

**Complexity:** O(M\*N\*K) time, O(M\*N+K^2) scratch.

### `blaze_matrixnd_pseudoinverse_bidiagonalf32`, `blaze_matrixnd_pseudoinverse_bidiagonalf64`

```c
extern NEXUS_NODISCARD BMathStatus blaze_matrixnd_pseudoinverse_bidiagonalf32(const BMatrixNdConstf32 *matrix, real32 relative_cutoff,
                                                                              BMatrixNdf32 *out, real32 *workspace, size_t workspace_count);
extern NEXUS_NODISCARD BMathStatus blaze_matrixnd_pseudoinverse_bidiagonalf64(const BMatrixNdConstf64 *matrix, real64 relative_cutoff,
                                                                              BMatrixNdf64 *out, real64 *workspace, size_t workspace_count);
```

the pseudoinverse through blaze_matrixnd_svd_bidiagonal.

as blaze_matrixnd_pseudoinversef64, with the accuracy trade-off of
the fast SVD: keep relative_cutoff above the accuracy the small singular
values have, about 1e-13 in real64 and 1e-5 in real32. Returns: as
blaze_matrixnd_svd_bidiagonalf64. out is untouched on failure. Ownership: no
allocation or retained pointers. Thread-safety: reentrant with independent
writable buffers. Complexity: that of the SVD plus O(M\*N\*K).

### `blaze_matrixnd_eigen_symmetric_tridiagonalf`

Summary: dispatches blaze_matrixnd_eigen_symmetric_tridiagonal in the
\* caller's floating precision. 

```c
static NEXUS_MAYBE_UNUSED NEXUS_NODISCARD BMathStatus blaze_matrixnd_eigen_symmetric_tridiagonalf(const BMatrixNdConstf *matrix,
                                                                                                  f_real symmetry_tolerance, f_real *eigenvalues,
                                                                                                  size_t      eigenvalue_capacity,
                                                                                                  BMatrixNdf *eigenvectors, f_real *workspace,
                                                                                                  size_t workspace_count);
```

### `blaze_matrixnd_svd_bidiagonalf`

Summary: dispatches blaze_matrixnd_svd_bidiagonal in the caller's floating
\* precision. 

```c
static NEXUS_MAYBE_UNUSED NEXUS_NODISCARD BMathStatus blaze_matrixnd_svd_bidiagonalf(const BMatrixNdConstf *matrix, BMatrixNdf *left_vectors,
                                                                                     f_real *singular_values, size_t singular_capacity,
                                                                                     BMatrixNdf *right_transpose, f_real *workspace,
                                                                                     size_t workspace_count);
```

### `blaze_matrixnd_pseudoinverse_bidiagonalf`

Summary: dispatches blaze_matrixnd_pseudoinverse_bidiagonal in the caller's
\* floating precision. 

```c
static NEXUS_MAYBE_UNUSED NEXUS_NODISCARD BMathStatus blaze_matrixnd_pseudoinverse_bidiagonalf(const BMatrixNdConstf *matrix, f_real relative_cutoff,
                                                                                               BMatrixNdf *out, f_real *workspace,
                                                                                               size_t workspace_count);
```

### `blaze_matrixnd_eigen_symmetricf`

```c
static NEXUS_MAYBE_UNUSED NEXUS_NODISCARD BMathStatus blaze_matrixnd_eigen_symmetricf(const BMatrixNdConstf *matrix, f_real symmetry_tolerance,
                                                                                      f_real tolerance, uint32 maximum_sweeps, f_real *eigenvalues,
                                                                                      size_t eigenvalue_capacity, BMatrixNdf *eigenvectors,
                                                                                      f_real *workspace, size_t workspace_count,
                                                                                      BMatrixSpectralResult *result);
```

### `blaze_matrixnd_svdf`

```c
static NEXUS_MAYBE_UNUSED NEXUS_NODISCARD BMathStatus blaze_matrixnd_svdf(const BMatrixNdConstf *matrix, f_real tolerance, uint32 maximum_sweeps,
                                                                          BMatrixNdf *left_vectors, f_real *singular_values, size_t singular_capacity,
                                                                          BMatrixNdf *right_transpose, f_real *workspace, size_t workspace_count,
                                                                          BMatrixSpectralResult *result);
```

### `blaze_matrixnd_pseudoinversef`

```c
static NEXUS_MAYBE_UNUSED NEXUS_NODISCARD BMathStatus blaze_matrixnd_pseudoinversef(const BMatrixNdConstf *matrix, f_real relative_cutoff,
                                                                                    f_real tolerance, uint32 maximum_sweeps, BMatrixNdf *out,
                                                                                    f_real *workspace, size_t workspace_count,
                                                                                    BMatrixSpectralResult *result);
```

## SPARSE REAL LINEAR ALGEBRA

### `BIterativeMethod`

```c
typedef enum BIterativeMethod {
  BIM_CONJUGATE_GRADIENT,
  BIM_BICGSTAB
} BIterativeMethod;
```

bounded, unpreconditioned iterative sparse methods.

conjugate gradient requires a symmetric positive-definite operator;
BiCGSTAB accepts nonsymmetric operators but can break down. Neither method
establishes conditioning, uniqueness, or definiteness from a successful solve.

### `BLinearIterationResult`

Summary: completed iterations and the norm of the last verified b-A\*x.

```c
typedef struct BLinearIterationResult {
  uint32 iterations;
  real64 residual_norm;
} BLinearIterationResult;
```

### `blaze_sparse_csr_solve_workspace_count_get`

```c
extern NEXUS_NODISCARD BMathStatus blaze_sparse_csr_solve_workspace_count_get(uint32 dimension, BIterativeMethod method, size_t *out_count);
```

get iterative solve workspace in scalar elements: 4\*N for CG, 7\*N for BiCGSTAB.

**Returns:**

BMS_SUCCESS, or BMS_INVALID_ARGUMENT for zero size, bad method, or overflow.
NULL output asserts; the output is assigned only on success.

**Ownership:** caller output; no allocation. Thread-safety: reentrant. Complexity: O(1).

### `BSparseCsrConstf32`

```c
typedef struct BSparseCsrConstf32 {
  const real32 *elements;
  const uint32 *column_indices;
  const size_t *row_offsets;
  uint32        rows;
  uint32        columns;
  size_t        entries;
  size_t        row_offset_capacity;
  size_t        entry_capacity;
} BSparseCsrConstf32;
```

borrowed canonical compressed sparse row view.

positive rows/columns; row_offsets has rows+1 accessible size_t
entries, elements/column_indices each have entry_capacity slots. entries is
the logical stored count, which may be zero (then data/index pointers may be
NULL). Capacities are element counts. Values may explicitly be zero. No array
or descriptor storage may overlap a writable descriptor itself.

**Ownership:** arrays remain caller-owned; the view never allocates or frees.

### `BSparseCsrf32`

```c
typedef struct BSparseCsrf32 {
  real32 *elements;
  uint32 *column_indices;
  size_t *row_offsets;
  uint32  rows;
  uint32  columns;
  size_t  entries;
  size_t  row_offset_capacity;
  size_t  entry_capacity;
} BSparseCsrf32;
```

borrowed canonical compressed sparse row view.

positive rows/columns; row_offsets has rows+1 accessible size_t
entries, elements/column_indices each have entry_capacity slots. entries is
the logical stored count, which may be zero (then data/index pointers may be
NULL). Capacities are element counts. Values may explicitly be zero. No array
or descriptor storage may overlap a writable descriptor itself.

**Ownership:** arrays remain caller-owned; the view never allocates or frees.

### `blaze_sparse_csr_validatef32`

```c
extern NEXUS_NODISCARD BMathStatus blaze_sparse_csr_validatef32(const BSparseCsrConstf32 *matrix);
```

blaze_sparse_csr_validatef32 checks the complete CSR layout and finite logical values.

row offsets start at zero, end at entries, and are nondecreasing;
columns must be strictly ascending in each row, unique, and in range.
Empty rows/matrices are allowed with positive dimensions and zero entries.

**Returns:**

BMS_SUCCESS, BMS_INVALID_ARGUMENT for bad metadata/structure, or
BMS_NONFINITE for a nonfinite value. NULL descriptor asserts.

**Ownership:** borrowed; no writes/allocations. Thread-safety: read-only sharing.

**Complexity:** O(rows+entries) time, O(1) scratch.

### `blaze_sparse_csr_multiplyf32`

```c
extern NEXUS_NODISCARD BMathStatus blaze_sparse_csr_multiplyf32(const BSparseCsrConstf32 *matrix, boolean transpose, const BMatrixNdConstf32 *right,
                                                                BMatrixNdf32 *out);
```

blaze_sparse_csr_multiplyf32 multiplies a CSR matrix (or its transpose) by dense right-hand sides.

right/out are borrowed strided M-by-R views with conforming dimensions.
Output padding is preserved. No scratch is needed; output must be disjoint
from right and all CSR storage. Scalar right vectors are one-column views.

**Returns:**

BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, OVERLAP, or NONFINITE.
NULL descriptors assert. Validation failures precede output writes;
arithmetic failure can leave partial output, which must be discarded.

**Ownership:** caller storage; no allocation. Thread-safety: independent writable output.

**Complexity:** O((rows+columns+entries)\*R) time, O(1) scratch.

### `blaze_sparse_csr_product_size_getf32`

```c
extern NEXUS_NODISCARD BMathStatus blaze_sparse_csr_product_size_getf32(const BSparseCsrConstf32 *left, const BSparseCsrConstf32 *right,
                                                                        uint32 *markers, size_t marker_capacity, size_t *out_entries);
```

blaze_sparse_csr_product_size_getf32 counts the structural entries of a CSR-by-CSR product.

follows all structural paths, retaining entries even if their values
cancel to zero. markers needs right->columns uint32 entries, disjoint from
inputs/output; its contents are scratch. Repeated row paths count once.

**Returns:**

BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, WORKSPACE_TOO_SMALL,
OVERLAP, or NONFINITE. NULL required pointers assert. out_entries commits
only on success; scratch may change.

**Ownership:** caller storage; no allocation. Thread-safety: independent scratch.

**Complexity:**

O(rows+input entries+right columns+structural multiplication paths);
O(right columns) uint32 scratch.

### `blaze_sparse_csr_productf32`

```c
extern NEXUS_NODISCARD BMathStatus blaze_sparse_csr_productf32(const BSparseCsrConstf32 *left, const BSparseCsrConstf32 *right, BSparseCsrf32 *out,
                                                               real32 *accumulator, size_t accumulator_capacity, uint32 *index_workspace,
                                                               size_t index_capacity);
```

blaze_sparse_csr_productf32 computes a canonical CSR-by-CSR product using a row accumulator.

out dimensions must match left rows/right columns; row offsets need
rows+1 slots and entry_capacity must hold the structural count. The initial
out entries field is ignored; it is set on success. Explicit zero products
are retained. Uses right columns scalar accumulator slots and twice that many
uint32 scratch entries. Sorts each touched row with Nexus introsort.
All writable arrays must be mutually disjoint and disjoint from inputs.

**Returns:**

BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, WORKSPACE_TOO_SMALL,
OVERLAP, or NONFINITE. NULL descriptors/scratch assert. Insufficient capacity
precedes output writes; scratch may change. Arithmetic failure can leave
partial invalid output: discard it. entries is committed only on success.

**Ownership:** caller storage; no allocation. Thread-safety: independent writable buffers.

**Complexity:**

symbolic pass plus O(paths+sum(row_entries\*log(row_entries))) time,
O(right columns) scalar/index scratch; no allocation in sorting or accumulation.

### `blaze_sparse_csr_solvef32`

```c
extern NEXUS_NODISCARD BMathStatus blaze_sparse_csr_solvef32(const BSparseCsrConstf32 *matrix, BIterativeMethod method, const real32 *right,
                                                             size_t right_capacity, real32 relative_tolerance, real32 absolute_tolerance,
                                                             uint32 maximum_iterations, real32 *solution, size_t solution_capacity, real32 *workspace,
                                                             size_t workspace_count, BLinearIterationResult *result);
```

blaze_sparse_csr_solvef32 solves a square CSR system from a caller initial guess.

solution is in/out; no implicit zeroing. Success requires verified
||b-A\*x||\_2 \<= max(absolute_tolerance, relative_tolerance\*||b||\_2).
Relative tolerance is finite in \[0,1), absolute tolerance finite nonnegative;
at least one must be positive. Zero iterations can accept an exact initial
solution. Conjugate gradient requires symmetric positive-definite input;
negative curvature is detected, but the operation does not certify SPD.
BiCGSTAB supports general nonsymmetric systems but may break down.
Every complete iterate is checked using a fresh sparse matvec before commit;
true-residual replacement reduces drift at additional matvec cost.
No hidden preconditioning is applied. Native dot products can overflow or
underflow; scaling/preconditioning remains the caller's responsibility.
Solution, right, scratch, and result must be disjoint; writable storage must
be disjoint from all CSR arrays. Use the workspace query before calling.

**Returns:**

BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, WORKSPACE_TOO_SMALL,
OVERLAP, or NONFINITE; BMS_NOT_POSITIVE_DEFINITE on nonpositive CG curvature;
BMS_ROUNDOFF on a vanishing recurrence/breakdown; BMS_LIMIT on exhaustion.
NULL required pointers assert. Validation leaves outputs untouched. Once
iteration begins, solution/result retain the last verified complete iterate
on failure; scratch is unspecified. No convergence is inferred from stagnation.

**Ownership:** caller storage; no allocation. Thread-safety: independent writable buffers.

**Complexity:**

O(rows+entries) validation; O(max_iterations\*(rows+entries)) time;
O(rows) explicit scratch.

### `BSparseCsrConstf64`

```c
typedef struct BSparseCsrConstf64 {
  const real64 *elements;
  const uint32 *column_indices;
  const size_t *row_offsets;
  uint32        rows;
  uint32        columns;
  size_t        entries;
  size_t        row_offset_capacity;
  size_t        entry_capacity;
} BSparseCsrConstf64;
```

borrowed canonical compressed sparse row view.

positive rows/columns; row_offsets has rows+1 accessible size_t
entries, elements/column_indices each have entry_capacity slots. entries is
the logical stored count, which may be zero (then data/index pointers may be
NULL). Capacities are element counts. Values may explicitly be zero. No array
or descriptor storage may overlap a writable descriptor itself.

**Ownership:** arrays remain caller-owned; the view never allocates or frees.

### `BSparseCsrf64`

```c
typedef struct BSparseCsrf64 {
  real64 *elements;
  uint32 *column_indices;
  size_t *row_offsets;
  uint32  rows;
  uint32  columns;
  size_t  entries;
  size_t  row_offset_capacity;
  size_t  entry_capacity;
} BSparseCsrf64;
```

borrowed canonical compressed sparse row view.

positive rows/columns; row_offsets has rows+1 accessible size_t
entries, elements/column_indices each have entry_capacity slots. entries is
the logical stored count, which may be zero (then data/index pointers may be
NULL). Capacities are element counts. Values may explicitly be zero. No array
or descriptor storage may overlap a writable descriptor itself.

**Ownership:** arrays remain caller-owned; the view never allocates or frees.

### `blaze_sparse_csr_validatef64`

```c
extern NEXUS_NODISCARD BMathStatus blaze_sparse_csr_validatef64(const BSparseCsrConstf64 *matrix);
```

blaze_sparse_csr_validatef64 checks the complete CSR layout and finite logical values.

row offsets start at zero, end at entries, and are nondecreasing;
columns must be strictly ascending in each row, unique, and in range.
Empty rows/matrices are allowed with positive dimensions and zero entries.

**Returns:**

BMS_SUCCESS, BMS_INVALID_ARGUMENT for bad metadata/structure, or
BMS_NONFINITE for a nonfinite value. NULL descriptor asserts.

**Ownership:** borrowed; no writes/allocations. Thread-safety: read-only sharing.

**Complexity:** O(rows+entries) time, O(1) scratch.

### `blaze_sparse_csr_multiplyf64`

```c
extern NEXUS_NODISCARD BMathStatus blaze_sparse_csr_multiplyf64(const BSparseCsrConstf64 *matrix, boolean transpose, const BMatrixNdConstf64 *right,
                                                                BMatrixNdf64 *out);
```

blaze_sparse_csr_multiplyf64 multiplies a CSR matrix (or its transpose) by dense right-hand sides.

right/out are borrowed strided M-by-R views with conforming dimensions.
Output padding is preserved. No scratch is needed; output must be disjoint
from right and all CSR storage. Scalar right vectors are one-column views.

**Returns:**

BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, OVERLAP, or NONFINITE.
NULL descriptors assert. Validation failures precede output writes;
arithmetic failure can leave partial output, which must be discarded.

**Ownership:** caller storage; no allocation. Thread-safety: independent writable output.

**Complexity:** O((rows+columns+entries)\*R) time, O(1) scratch.

### `blaze_sparse_csr_product_size_getf64`

```c
extern NEXUS_NODISCARD BMathStatus blaze_sparse_csr_product_size_getf64(const BSparseCsrConstf64 *left, const BSparseCsrConstf64 *right,
                                                                        uint32 *markers, size_t marker_capacity, size_t *out_entries);
```

blaze_sparse_csr_product_size_getf64 counts the structural entries of a CSR-by-CSR product.

follows all structural paths, retaining entries even if their values
cancel to zero. markers needs right->columns uint32 entries, disjoint from
inputs/output; its contents are scratch. Repeated row paths count once.

**Returns:**

BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, WORKSPACE_TOO_SMALL,
OVERLAP, or NONFINITE. NULL required pointers assert. out_entries commits
only on success; scratch may change.

**Ownership:** caller storage; no allocation. Thread-safety: independent scratch.

**Complexity:**

O(rows+input entries+right columns+structural multiplication paths);
O(right columns) uint32 scratch.

### `blaze_sparse_csr_productf64`

```c
extern NEXUS_NODISCARD BMathStatus blaze_sparse_csr_productf64(const BSparseCsrConstf64 *left, const BSparseCsrConstf64 *right, BSparseCsrf64 *out,
                                                               real64 *accumulator, size_t accumulator_capacity, uint32 *index_workspace,
                                                               size_t index_capacity);
```

blaze_sparse_csr_productf64 computes a canonical CSR-by-CSR product using a row accumulator.

out dimensions must match left rows/right columns; row offsets need
rows+1 slots and entry_capacity must hold the structural count. The initial
out entries field is ignored; it is set on success. Explicit zero products
are retained. Uses right columns scalar accumulator slots and twice that many
uint32 scratch entries. Sorts each touched row with Nexus introsort.
All writable arrays must be mutually disjoint and disjoint from inputs.

**Returns:**

BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, WORKSPACE_TOO_SMALL,
OVERLAP, or NONFINITE. NULL descriptors/scratch assert. Insufficient capacity
precedes output writes; scratch may change. Arithmetic failure can leave
partial invalid output: discard it. entries is committed only on success.

**Ownership:** caller storage; no allocation. Thread-safety: independent writable buffers.

**Complexity:**

symbolic pass plus O(paths+sum(row_entries\*log(row_entries))) time,
O(right columns) scalar/index scratch; no allocation in sorting or accumulation.

### `blaze_sparse_csr_solvef64`

```c
extern NEXUS_NODISCARD BMathStatus blaze_sparse_csr_solvef64(const BSparseCsrConstf64 *matrix, BIterativeMethod method, const real64 *right,
                                                             size_t right_capacity, real64 relative_tolerance, real64 absolute_tolerance,
                                                             uint32 maximum_iterations, real64 *solution, size_t solution_capacity, real64 *workspace,
                                                             size_t workspace_count, BLinearIterationResult *result);
```

blaze_sparse_csr_solvef64 solves a square CSR system from a caller initial guess.

solution is in/out; no implicit zeroing. Success requires verified
||b-A\*x||\_2 \<= max(absolute_tolerance, relative_tolerance\*||b||\_2).
Relative tolerance is finite in \[0,1), absolute tolerance finite nonnegative;
at least one must be positive. Zero iterations can accept an exact initial
solution. Conjugate gradient requires symmetric positive-definite input;
negative curvature is detected, but the operation does not certify SPD.
BiCGSTAB supports general nonsymmetric systems but may break down.
Every complete iterate is checked using a fresh sparse matvec before commit;
true-residual replacement reduces drift at additional matvec cost.
No hidden preconditioning is applied. Native dot products can overflow or
underflow; scaling/preconditioning remains the caller's responsibility.
Solution, right, scratch, and result must be disjoint; writable storage must
be disjoint from all CSR arrays. Use the workspace query before calling.

**Returns:**

BMS_SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, WORKSPACE_TOO_SMALL,
OVERLAP, or NONFINITE; BMS_NOT_POSITIVE_DEFINITE on nonpositive CG curvature;
BMS_ROUNDOFF on a vanishing recurrence/breakdown; BMS_LIMIT on exhaustion.
NULL required pointers assert. Validation leaves outputs untouched. Once
iteration begins, solution/result retain the last verified complete iterate
on failure; scratch is unspecified. No convergence is inferred from stagnation.

**Ownership:** caller storage; no allocation. Thread-safety: independent writable buffers.

**Complexity:**

O(rows+entries) validation; O(max_iterations\*(rows+entries)) time;
O(rows) explicit scratch.

### `BSparseCsrf`, `BSparseCsrConstf`

```c
typedef BSparseCsrf64      BSparseCsrf;
typedef BSparseCsrConstf64 BSparseCsrConstf;
```

### `blaze_sparse_csr_validatef`

```c
static NEXUS_MAYBE_UNUSED NEXUS_NODISCARD BMathStatus blaze_sparse_csr_validatef(const BSparseCsrConstf *matrix);
```

### `blaze_sparse_csr_multiplyf`

```c
static NEXUS_MAYBE_UNUSED NEXUS_NODISCARD BMathStatus blaze_sparse_csr_multiplyf(const BSparseCsrConstf *matrix, boolean transpose,
                                                                                 const BMatrixNdConstf *right, BMatrixNdf *out);
```

### `blaze_sparse_csr_product_size_getf`

```c
static NEXUS_MAYBE_UNUSED NEXUS_NODISCARD BMathStatus blaze_sparse_csr_product_size_getf(const BSparseCsrConstf *left, const BSparseCsrConstf *right,
                                                                                         uint32 *markers, size_t marker_capacity,
                                                                                         size_t *out_entries);
```

### `blaze_sparse_csr_productf`

```c
static NEXUS_MAYBE_UNUSED NEXUS_NODISCARD BMathStatus blaze_sparse_csr_productf(const BSparseCsrConstf *left, const BSparseCsrConstf *right,
                                                                                BSparseCsrf *out, f_real *accumulator, size_t accumulator_capacity,
                                                                                uint32 *index_workspace, size_t index_capacity);
```

### `blaze_sparse_csr_solvef`

```c
static NEXUS_MAYBE_UNUSED NEXUS_NODISCARD BMathStatus blaze_sparse_csr_solvef(const BSparseCsrConstf *matrix, BIterativeMethod method,
                                                                              const f_real *right, size_t right_capacity, f_real relative_tolerance,
                                                                              f_real absolute_tolerance, uint32 maximum_iterations, f_real *solution,
                                                                              size_t solution_capacity, f_real *workspace, size_t workspace_count,
                                                                              BLinearIterationResult *result);
```

## BOUNDED SPECIAL FUNCTIONS AND LOG-DOMAIN ARITHMETIC

### `BSpecialFunctionResult`

```c
typedef struct BSpecialFunctionResult {
  uint32 iterations;
  real64 relative_update;
} BSpecialFunctionResult;
```

diagnostics for bounded scalar recurrences.

iterations counts primary recurrence updates; relative_update is
the last relative series term or continued-fraction multiplicative change.
Neither is a certified error estimate. Gamma/beta log-prefactors can additionally
use bounded Taylor updates before the primary recurrence, each with the same budget.

### `blaze_numerics_log_betaf32`

```c
extern NEXUS_NODISCARD BMathStatus blaze_numerics_log_betaf32(real32 first_shape, real32 second_shape, real32 *out);
```

blaze_numerics_log_betaf32 computes log(B(a,b)) for positive finite shapes.

shifts small arguments to a>=8,b>=8, then uses log ratios and
a Stirling correction. Does not form gamma products or subtract huge lgamma
values. The finite native result can still overflow for extreme shapes.

**Returns:**

SUCCESS; INVALID_ARGUMENT for nonpositive/nonfinite shapes; NONFINITE
for unrepresentable arithmetic. NULL output asserts; output commits on success.

**Ownership:** caller scalar. Thread-safety: reentrant. Complexity: O(1); no allocation.

### `blaze_numerics_log1p_minus_xf32`

```c
extern NEXUS_NODISCARD BMathStatus blaze_numerics_log1p_minus_xf32(real32 value, real32 tolerance, uint32 maximum_iterations, real32 *out,
                                                                   BSpecialFunctionResult *result);
```

blaze_numerics_log1p_minus_xf32 computes log(1+x)-x without small-x cancellation.

x>-1 must be finite. For |x|\<=1/4 uses a Taylor series with an
explicit update tolerance and budget; otherwise uses log1p directly. The
quadratic result may underflow to zero. Zero input needs no iterations.

**Returns:**

SUCCESS; INVALID_ARGUMENT for domain or tolerance not in (0,1);
OVERLAP for output/result aliasing; LIMIT on exhaustion. NULL pointers assert.
Output commits only on success; diagnostics update after validation.

**Ownership:**

disjoint caller scalars. Thread-safety: reentrant. Complexity: O(budget)
time, O(1) scratch; no allocation.

### `blaze_numerics_gamma_regularizedf32`

```c
extern NEXUS_NODISCARD BMathStatus blaze_numerics_gamma_regularizedf32(real32 shape, real32 value, real32 tolerance, uint32 maximum_iterations,
                                                                       real32 *out_lower, real32 *out_upper, BSpecialFunctionResult *result);
```

blaze_numerics_gamma_regularizedf32 computes regularized lower/upper incomplete gamma probabilities P(a,x), Q(a,x).

finite a>0,x>=0. Uses a lower series when x-a\<1 and a modified
Lentz upper continued fraction otherwise. Near x=a a stable log-prefactor
uses log1p-minus-x and a Stirling correction. x=0 is exact without iterations.
tolerance in (0,1) controls the recurrence update, not global/relative tail
accuracy. The complementary tail is formed by subtraction and may lose
relative accuracy near zero. Raw native arithmetic and very large shapes
can fail or need more iterations; no uniform asymptotic backend is implied.

**Returns:**

SUCCESS; INVALID_ARGUMENT for domain/tolerance; OVERLAP for outputs;
LIMIT for budget exhaustion; NONFINITE/ROUNDOFF for arithmetic failure.
NULL pointers assert. Probability outputs commit together only on success;
diagnostics update after validation. All three outputs must be disjoint.

**Ownership:**

caller storage. Thread-safety: reentrant. Complexity: O(budget) time,
O(1) scratch; no allocation.

### `blaze_numerics_beta_regularizedf32`

```c
extern NEXUS_NODISCARD BMathStatus blaze_numerics_beta_regularizedf32(real32 first_shape, real32 second_shape, real32 value, real32 tolerance,
                                                                      uint32 maximum_iterations, real32 *out_lower, real32 *out_upper,
                                                                      BSpecialFunctionResult *result);
```

blaze_numerics_beta_regularizedf32 computes I_x(a,b) and its complement for positive finite shapes.

finite x in \[0,1\]. Uses symmetry and a modified Lentz continued
fraction with a centered log-kernel. Endpoints and a=b,x=0.5 are exact without
updates. If both shapes cannot retain unit recurrence increments, returns
ROUNDOFF instead of treating coefficient stagnation as convergence.
tolerance in (0,1) controls multiplicative updates, not a certified probability
error. Complement subtraction can lose relative tail accuracy; large shape
log-prefactor cancellation and native exponent range limit accuracy.

**Returns:**

SUCCESS; INVALID_ARGUMENT for domain/tolerance; OVERLAP for outputs;
LIMIT for budget exhaustion; NONFINITE/ROUNDOFF for arithmetic failure.
NULL pointers assert. Probability outputs commit only on success; diagnostics
update after validation. All three outputs must be disjoint.

**Ownership:**

caller storage. Thread-safety: reentrant. Complexity: O(budget) time,
O(1) scratch; no allocation.

### `blaze_numerics_log_sum_expf32`

```c
extern NEXUS_NODISCARD BMathStatus blaze_numerics_log_sum_expf32(const real32 *values, size_t count, real32 *out);
```

blaze_numerics_log_sum_expf32 computes log(sum(exp(values))) with max shifting and compensated accumulation.

negative infinities denote zero terms. Empty/all-negative-infinity
inputs return negative infinity; any positive infinity returns positive
infinity after checking for NaN. NaN is rejected. count zero permits NULL input.

**Returns:**

SUCCESS, INVALID_ARGUMENT for spans, OVERLAP for input/output, or
NONFINITE for NaN/finite-input arithmetic overflow. NULL required storage asserts.
Output commits on success. Successful extended-infinity results are intentional.

**Ownership:**

disjoint caller buffers. Thread-safety: reentrant. Complexity: O(count)
time, O(1) scratch; no allocation.

### `blaze_numerics_log_betaf64`

```c
extern NEXUS_NODISCARD BMathStatus blaze_numerics_log_betaf64(real64 first_shape, real64 second_shape, real64 *out);
```

blaze_numerics_log_betaf64 computes log(B(a,b)) for positive finite shapes.

shifts small arguments to a>=8,b>=8, then uses log ratios and
a Stirling correction. Does not form gamma products or subtract huge lgamma
values. The finite native result can still overflow for extreme shapes.

**Returns:**

SUCCESS; INVALID_ARGUMENT for nonpositive/nonfinite shapes; NONFINITE
for unrepresentable arithmetic. NULL output asserts; output commits on success.

**Ownership:** caller scalar. Thread-safety: reentrant. Complexity: O(1); no allocation.

### `blaze_numerics_log1p_minus_xf64`

```c
extern NEXUS_NODISCARD BMathStatus blaze_numerics_log1p_minus_xf64(real64 value, real64 tolerance, uint32 maximum_iterations, real64 *out,
                                                                   BSpecialFunctionResult *result);
```

blaze_numerics_log1p_minus_xf64 computes log(1+x)-x without small-x cancellation.

x>-1 must be finite. For |x|\<=1/4 uses a Taylor series with an
explicit update tolerance and budget; otherwise uses log1p directly. The
quadratic result may underflow to zero. Zero input needs no iterations.

**Returns:**

SUCCESS; INVALID_ARGUMENT for domain or tolerance not in (0,1);
OVERLAP for output/result aliasing; LIMIT on exhaustion. NULL pointers assert.
Output commits only on success; diagnostics update after validation.

**Ownership:**

disjoint caller scalars. Thread-safety: reentrant. Complexity: O(budget)
time, O(1) scratch; no allocation.

### `blaze_numerics_gamma_regularizedf64`

```c
extern NEXUS_NODISCARD BMathStatus blaze_numerics_gamma_regularizedf64(real64 shape, real64 value, real64 tolerance, uint32 maximum_iterations,
                                                                       real64 *out_lower, real64 *out_upper, BSpecialFunctionResult *result);
```

blaze_numerics_gamma_regularizedf64 computes regularized lower/upper incomplete gamma probabilities P(a,x), Q(a,x).

finite a>0,x>=0. Uses a lower series when x-a\<1 and a modified
Lentz upper continued fraction otherwise. Near x=a a stable log-prefactor
uses log1p-minus-x and a Stirling correction. x=0 is exact without iterations.
tolerance in (0,1) controls the recurrence update, not global/relative tail
accuracy. The complementary tail is formed by subtraction and may lose
relative accuracy near zero. Raw native arithmetic and very large shapes
can fail or need more iterations; no uniform asymptotic backend is implied.

**Returns:**

SUCCESS; INVALID_ARGUMENT for domain/tolerance; OVERLAP for outputs;
LIMIT for budget exhaustion; NONFINITE/ROUNDOFF for arithmetic failure.
NULL pointers assert. Probability outputs commit together only on success;
diagnostics update after validation. All three outputs must be disjoint.

**Ownership:**

caller storage. Thread-safety: reentrant. Complexity: O(budget) time,
O(1) scratch; no allocation.

### `blaze_numerics_beta_regularizedf64`

```c
extern NEXUS_NODISCARD BMathStatus blaze_numerics_beta_regularizedf64(real64 first_shape, real64 second_shape, real64 value, real64 tolerance,
                                                                      uint32 maximum_iterations, real64 *out_lower, real64 *out_upper,
                                                                      BSpecialFunctionResult *result);
```

blaze_numerics_beta_regularizedf64 computes I_x(a,b) and its complement for positive finite shapes.

finite x in \[0,1\]. Uses symmetry and a modified Lentz continued
fraction with a centered log-kernel. Endpoints and a=b,x=0.5 are exact without
updates. If both shapes cannot retain unit recurrence increments, returns
ROUNDOFF instead of treating coefficient stagnation as convergence.
tolerance in (0,1) controls multiplicative updates, not a certified probability
error. Complement subtraction can lose relative tail accuracy; large shape
log-prefactor cancellation and native exponent range limit accuracy.

**Returns:**

SUCCESS; INVALID_ARGUMENT for domain/tolerance; OVERLAP for outputs;
LIMIT for budget exhaustion; NONFINITE/ROUNDOFF for arithmetic failure.
NULL pointers assert. Probability outputs commit only on success; diagnostics
update after validation. All three outputs must be disjoint.

**Ownership:**

caller storage. Thread-safety: reentrant. Complexity: O(budget) time,
O(1) scratch; no allocation.

### `blaze_numerics_log_sum_expf64`

```c
extern NEXUS_NODISCARD BMathStatus blaze_numerics_log_sum_expf64(const real64 *values, size_t count, real64 *out);
```

blaze_numerics_log_sum_expf64 computes log(sum(exp(values))) with max shifting and compensated accumulation.

negative infinities denote zero terms. Empty/all-negative-infinity
inputs return negative infinity; any positive infinity returns positive
infinity after checking for NaN. NaN is rejected. count zero permits NULL input.

**Returns:**

SUCCESS, INVALID_ARGUMENT for spans, OVERLAP for input/output, or
NONFINITE for NaN/finite-input arithmetic overflow. NULL required storage asserts.
Output commits on success. Successful extended-infinity results are intentional.

**Ownership:**

disjoint caller buffers. Thread-safety: reentrant. Complexity: O(count)
time, O(1) scratch; no allocation.

### `blaze_numerics_log_betaf`

```c
static NEXUS_MAYBE_UNUSED NEXUS_NODISCARD BMathStatus blaze_numerics_log_betaf(f_real first_shape, f_real second_shape, f_real *out);
```

### `blaze_numerics_log1p_minus_xf`

```c
static NEXUS_MAYBE_UNUSED NEXUS_NODISCARD BMathStatus blaze_numerics_log1p_minus_xf(f_real value, f_real tolerance, uint32 maximum_iterations,
                                                                                    f_real *out, BSpecialFunctionResult *result);
```

### `blaze_numerics_gamma_regularizedf`

```c
static NEXUS_MAYBE_UNUSED NEXUS_NODISCARD BMathStatus blaze_numerics_gamma_regularizedf(f_real shape, f_real value, f_real tolerance,
                                                                                        uint32 maximum_iterations, f_real *out_lower,
                                                                                        f_real *out_upper, BSpecialFunctionResult *result);
```

### `blaze_numerics_beta_regularizedf`

```c
static NEXUS_MAYBE_UNUSED NEXUS_NODISCARD BMathStatus blaze_numerics_beta_regularizedf(f_real first_shape, f_real second_shape, f_real value,
                                                                                       f_real tolerance, uint32 maximum_iterations, f_real *out_lower,
                                                                                       f_real *out_upper, BSpecialFunctionResult *result);
```

### `blaze_numerics_log_sum_expf`

```c
static NEXUS_MAYBE_UNUSED NEXUS_NODISCARD BMathStatus blaze_numerics_log_sum_expf(const f_real *values, size_t count, f_real *out);
```

### `blaze_numerics_gamma_log_kernelf32`

```c
extern NEXUS_NODISCARD BMathStatus blaze_numerics_gamma_log_kernelf32(real32 shape, real32 value, real32 tolerance, uint32 maximum_iterations,
                                                                      real32 *out);
```

blaze_numerics_gamma_log_kernelf32 computes log(x^a\*exp(-x)/Gamma(a)) with a stable near-mode form.

finite a>0, x>=0; positive infinity x and zero return negative
infinity. Near x=a uses log1p-minus-x and a Stirling correction. This kernel
supports Gamma/Poisson likelihoods without subtracting huge lgamma terms.
tolerance in (0,1) and budget bound the near-mode Taylor recurrence.

**Returns:**

SUCCESS, INVALID_ARGUMENT, LIMIT, or NONFINITE for unrepresentable
arithmetic. NULL output asserts; output commits only on success.

**Ownership:**

caller scalar. Thread-safety: reentrant. Complexity: O(budget) time,
O(1) scratch; no allocation.

### `blaze_numerics_beta_log_kernelf32`

```c
extern NEXUS_NODISCARD BMathStatus blaze_numerics_beta_log_kernelf32(real32 first_shape, real32 second_shape, real32 value, real32 tolerance,
                                                                     uint32 maximum_iterations, real32 *out);
```

blaze_numerics_beta_log_kernelf32 computes log(x^a\*(1-x)^b/B(a,b)) without large near-mode cancellation.

positive finite a,b and x in \[0,1\]; endpoints return negative
infinity. For both shapes>=8 uses a centered deviance, compensated shape sum,
fused residual, and Stirling correction. Smaller shapes use log-beta directly.
tolerance in (0,1) and budget bound each of two possible Taylor recurrences.
Shape-sum overflow and unrepresentable arithmetic remain explicit failures.

**Returns:**

SUCCESS, INVALID_ARGUMENT, LIMIT, or NONFINITE. NULL output asserts;
output commits only on success. No certified forward-error bound is implied.

**Ownership:**

caller scalar. Thread-safety: reentrant. Complexity: O(budget) time,
O(1) scratch; no allocation.

### `blaze_numerics_gamma_log_kernelf64`

```c
extern NEXUS_NODISCARD BMathStatus blaze_numerics_gamma_log_kernelf64(real64 shape, real64 value, real64 tolerance, uint32 maximum_iterations,
                                                                      real64 *out);
```

blaze_numerics_gamma_log_kernelf64 computes log(x^a\*exp(-x)/Gamma(a)) with a stable near-mode form.

finite a>0, x>=0; positive infinity x and zero return negative
infinity. Near x=a uses log1p-minus-x and a Stirling correction. This kernel
supports Gamma/Poisson likelihoods without subtracting huge lgamma terms.
tolerance in (0,1) and budget bound the near-mode Taylor recurrence.

**Returns:**

SUCCESS, INVALID_ARGUMENT, LIMIT, or NONFINITE for unrepresentable
arithmetic. NULL output asserts; output commits only on success.

**Ownership:**

caller scalar. Thread-safety: reentrant. Complexity: O(budget) time,
O(1) scratch; no allocation.

### `blaze_numerics_beta_log_kernelf64`

```c
extern NEXUS_NODISCARD BMathStatus blaze_numerics_beta_log_kernelf64(real64 first_shape, real64 second_shape, real64 value, real64 tolerance,
                                                                     uint32 maximum_iterations, real64 *out);
```

blaze_numerics_beta_log_kernelf64 computes log(x^a\*(1-x)^b/B(a,b)) without large near-mode cancellation.

positive finite a,b and x in \[0,1\]; endpoints return negative
infinity. For both shapes>=8 uses a centered deviance, compensated shape sum,
fused residual, and Stirling correction. Smaller shapes use log-beta directly.
tolerance in (0,1) and budget bound each of two possible Taylor recurrences.
Shape-sum overflow and unrepresentable arithmetic remain explicit failures.

**Returns:**

SUCCESS, INVALID_ARGUMENT, LIMIT, or NONFINITE. NULL output asserts;
output commits only on success. No certified forward-error bound is implied.

**Ownership:**

caller scalar. Thread-safety: reentrant. Complexity: O(budget) time,
O(1) scratch; no allocation.

### `blaze_numerics_gamma_log_kernelf`

```c
static NEXUS_MAYBE_UNUSED NEXUS_NODISCARD BMathStatus blaze_numerics_gamma_log_kernelf(f_real shape, f_real value, f_real tolerance,
                                                                                       uint32 maximum_iterations, f_real *out);
```

### `blaze_numerics_beta_log_kernelf`

```c
static NEXUS_MAYBE_UNUSED NEXUS_NODISCARD BMathStatus blaze_numerics_beta_log_kernelf(f_real first_shape, f_real second_shape, f_real value,
                                                                                      f_real tolerance, uint32 maximum_iterations, f_real *out);
```

### `blaze_numerics_log_ratiof32`

```c
extern NEXUS_NODISCARD BMathStatus blaze_numerics_log_ratiof32(real32 numerator, real32 denominator, real32 *out);
```

compute log(numerator/denominator) for positive finite arguments.

uses log1p of a relative difference near one; elsewhere subtracts
logarithms so the quotient can overflow/underflow without losing the log ratio.

**Returns:** SUCCESS or INVALID_ARGUMENT. NULL output asserts; output commits on success.

**Ownership:** caller scalar. Thread-safety: reentrant. Complexity: O(1), no allocation.

### `blaze_numerics_log_ratiof64`

```c
extern NEXUS_NODISCARD BMathStatus blaze_numerics_log_ratiof64(real64 numerator, real64 denominator, real64 *out);
```

compute log(numerator/denominator) for positive finite arguments.

uses log1p of a relative difference near one; elsewhere subtracts
logarithms so the quotient can overflow/underflow without losing the log ratio.

**Returns:** SUCCESS or INVALID_ARGUMENT. NULL output asserts; output commits on success.

**Ownership:** caller scalar. Thread-safety: reentrant. Complexity: O(1), no allocation.

### `blaze_numerics_log_ratiof`

```c
static NEXUS_MAYBE_UNUSED NEXUS_NODISCARD BMathStatus blaze_numerics_log_ratiof(f_real numerator, f_real denominator, f_real *out);
```
