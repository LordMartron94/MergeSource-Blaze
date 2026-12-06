#include <nexus.h>
#include "../blaze.h"

#define B_SPECIAL_REQUIRE(condition)                                                                                                                 \
  do {                                                                                                                                               \
    if (!(condition)) {                                                                                                                              \
      (void)nexus_stdio_stderr_write_formatted("Blaze special function test failed at line %d: %s\n", __LINE__, #condition);                         \
      return 1;                                                                                                                                      \
    }                                                                                                                                                \
  } while (0)

#define B_SPECIAL_ABS(value)                     ((value) < 0 ? -(value) : (value))
#define B_SPECIAL_CLOSE(value, expected, tol)    (B_SPECIAL_ABS((value) - (expected)) <= (tol))
#define B_SPECIAL_RELATIVE(value, expected, tol) (B_SPECIAL_ABS((value) - (expected)) <= (tol) * B_SPECIAL_ABS(expected))

#define B_SPECIAL_SUITE(suffix, scalar, tol, pi, sinc, bessel, finite, maximum)                                                                      \
  static int b_special_##suffix(void) {                                                                                                              \
    scalar not_a_number;                                                                                                                             \
    scalar infinity;                                                                                                                                 \
                                                                                                                                                     \
    /* sinc: 1 at 0, zero at the integers, 2 / pi at one half, even, and 1 / (3 pi) at 3/2 in magnitude. */                                          \
    B_SPECIAL_REQUIRE(B_SPECIAL_CLOSE(sinc((scalar)0), (scalar)1, tol));                                                                             \
    B_SPECIAL_REQUIRE(B_SPECIAL_CLOSE(sinc((scalar)1), (scalar)0, tol));                                                                             \
    B_SPECIAL_REQUIRE(B_SPECIAL_CLOSE(sinc((scalar) - 3), (scalar)0, tol));                                                                          \
    B_SPECIAL_REQUIRE(B_SPECIAL_CLOSE(sinc((scalar)0.5), (scalar)2 / (pi), tol));                                                                    \
    B_SPECIAL_REQUIRE(B_SPECIAL_CLOSE(sinc((scalar) - 0.5), sinc((scalar)0.5), tol));                                                                \
    B_SPECIAL_REQUIRE(B_SPECIAL_CLOSE(sinc((scalar)1.5), (scalar) - 2 / ((scalar)3 * (pi)), tol));                                                   \
    B_SPECIAL_REQUIRE(B_SPECIAL_CLOSE(sinc((scalar)0.00000001), (scalar)1, tol));                                                                    \
                                                                                                                                                     \
    /* I0: reference values of the series, evenness, growth, and the Kaiser-window sizes. */                                                         \
    B_SPECIAL_REQUIRE(B_SPECIAL_CLOSE(bessel((scalar)0), (scalar)1, tol));                                                                           \
    B_SPECIAL_REQUIRE(B_SPECIAL_RELATIVE(bessel((scalar)1), (scalar)1.2660658777520082, tol));                                                       \
    B_SPECIAL_REQUIRE(B_SPECIAL_RELATIVE(bessel((scalar)2), (scalar)2.2795853023360673, tol));                                                       \
    B_SPECIAL_REQUIRE(B_SPECIAL_RELATIVE(bessel((scalar)5), (scalar)27.239871823604442, tol));                                                       \
    B_SPECIAL_REQUIRE(B_SPECIAL_RELATIVE(bessel((scalar)10), (scalar)2815.716628466254, tol));                                                       \
    B_SPECIAL_REQUIRE(B_SPECIAL_RELATIVE(bessel((scalar) - 5), bessel((scalar)5), tol));                                                             \
    B_SPECIAL_REQUIRE(bessel((scalar)20) > bessel((scalar)19));                                                                                      \
                                                                                                                                                     \
    /* Finiteness: ordinary values and the largest finite value pass, NaN and both infinities do not. */                                             \
    B_SPECIAL_REQUIRE(finite((scalar)0) && finite((scalar) - 123.5) && finite((maximum)) && finite(-(maximum)));                                     \
                                                                                                                                                     \
    /* Not-a-number propagates; infinity does not hang the series. */                                                                                \
    not_a_number = (scalar)0 / (scalar)0 * (scalar)1;                                                                                                \
    infinity     = (maximum) * (scalar)2;                                                                                                            \
    B_SPECIAL_REQUIRE(sinc(not_a_number) != sinc(not_a_number));                                                                                     \
    B_SPECIAL_REQUIRE(bessel(not_a_number) != bessel(not_a_number));                                                                                 \
    B_SPECIAL_REQUIRE(bessel(infinity) > (scalar)1e30);                                                                                              \
    B_SPECIAL_REQUIRE(!finite(not_a_number) && !finite(infinity) && !finite(-infinity));                                                             \
    return 0;                                                                                                                                        \
  }

B_SPECIAL_SUITE(f32, real32, 0.00001F, BLAZE_NUMERICS_PI_F32, blaze_numerics_sincf32, blaze_numerics_bessel_i0f32, blaze_numerics_is_finitef32,
                REAL32_MAX_VAL)
B_SPECIAL_SUITE(f64, real64, 0.000000000001, BLAZE_NUMERICS_PI_F64, blaze_numerics_sincf64, blaze_numerics_bessel_i0f64, blaze_numerics_is_finitef64,
                REAL64_MAX_VAL)
#if NEXUS_FLOAT_DOUBLE_PRECISION
B_SPECIAL_SUITE(f, f_real, 0.000000000001, BLAZE_NUMERICS_PI, blaze_numerics_sinc, blaze_numerics_bessel_i0, blaze_numerics_is_finite, F_REAL_MAX)
#else
B_SPECIAL_SUITE(f, f_real, 0.00001F, BLAZE_NUMERICS_PI, blaze_numerics_sinc, blaze_numerics_bessel_i0, blaze_numerics_is_finite, F_REAL_MAX)
#endif

int main(void) {
  if (b_special_f32() != 0 || b_special_f64() != 0 || b_special_f() != 0) {
    return 1;
  }

  return 0;
}
