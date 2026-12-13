#ifndef BLAZE_EXACT_H
#define BLAZE_EXACT_H

/*
Summary: arithmetic without rounding: integers of any size and fractions.
Description:
  Every number lives in limbs the caller owns; nothing is allocated. An
  operation whose result does not fit reports BMS_LIMIT and leaves its number
  outputs unchanged. Any output may be one of the inputs.

  Operations that need scratch take a workspace of 64-bit words.
  blaze_exact_workspace_count_get says how many are always enough.
Layer: above Blaze core and Nexus.
*/

#include <nexus.h>

#include <blaze.h>

/* -------------------------------------------------------------------------- */
/* NUMBERS                                                                    */
/* -------------------------------------------------------------------------- */

/*
Summary: a signed integer of any size.
Params:
  limbs     its magnitude in base 2^64, least significant first, no leading zeros
  capacity  limbs the storage can hold
  count     limbs in use; 0 is zero
  negative  never set for zero
*/
typedef struct BInteger {
  uint64 *limbs;
  size_t  capacity;
  size_t  count;
  boolean negative;
} BInteger;

/*
Summary: a fraction in lowest terms with a positive denominator.
*/
typedef struct BRational {
  BInteger numerator;
  BInteger denominator;
} BRational;

/*
Summary: a workspace size that suffices for every operation on numbers of at
  most this many limbs.
Description:
  "limbs" is that of the largest operand or result. For operations on fractions
  it is the four limb counts of both operands' numerators and denominators added
  up, and for reading text it is length / 16 + 4.
Returns: BMS_SUCCESS, or BMS_LIMIT when the count overflows.
*/
extern NEXUS_NODISCARD BMathStatus blaze_exact_workspace_count_get(size_t limbs, size_t *out_count);

/* -------------------------------------------------------------------------- */
/* INTEGERS                                                                   */
/* -------------------------------------------------------------------------- */

/*
Summary: a zero in the given storage.
Errors: NULL pointers assert.
*/
extern void blaze_integer_view_make(uint64 *limbs, size_t capacity, BInteger *out);

/*
Summary: store a machine integer.
Returns: BMS_SUCCESS or BMS_LIMIT.
*/
extern NEXUS_NODISCARD BMathStatus blaze_integer_int64_set(int64 value, BInteger *out);
extern NEXUS_NODISCARD BMathStatus blaze_integer_uint64_set(uint64 value, BInteger *out);

/*
Summary: read back as a machine integer.
Returns: BMS_SUCCESS, or BMS_LIMIT when it does not fit.
*/
extern NEXUS_NODISCARD BMathStatus blaze_integer_int64_get(const BInteger *value, int64 *out);

/*
Summary: the nearest real64, ties to even.
Returns: BMS_SUCCESS, or BMS_NONFINITE (with a signed infinity) when too large.
*/
extern NEXUS_NODISCARD BMathStatus blaze_integer_real64_get(const BInteger *value, real64 *out);

/*
Summary: store a whole real64 exactly.
Returns: BMS_SUCCESS; BMS_INVALID_ARGUMENT when not a finite whole number; or
  BMS_LIMIT.
*/
extern NEXUS_NODISCARD BMathStatus blaze_integer_real64_set(real64 value, BInteger *out);

extern NEXUS_NODISCARD BMathStatus blaze_integer_value_copy(const BInteger *source, BInteger *out);
extern NEXUS_NODISCARD BMathStatus blaze_integer_value_negate(const BInteger *source, BInteger *out);

/*
Returns: -1, 0 or 1 as left is below, equal to or above right.
*/
extern NEXUS_NODISCARD int32 blaze_integer_value_compare(const BInteger *left, const BInteger *right);

/*
Returns: the number of bits of the magnitude; 0 for zero.
*/
extern NEXUS_NODISCARD size_t blaze_integer_bits_count(const BInteger *value);

/*
Summary: left + right; left - right.
Returns: BMS_SUCCESS or BMS_LIMIT.
Complexity: O(limbs).
*/
extern NEXUS_NODISCARD BMathStatus blaze_integer_sum_compute(const BInteger *left, const BInteger *right, BInteger *out);
extern NEXUS_NODISCARD BMathStatus blaze_integer_difference_compute(const BInteger *left, const BInteger *right, BInteger *out);

/*
Summary: left * right.
Returns: BMS_SUCCESS, BMS_LIMIT or BMS_WORKSPACE_TOO_SMALL.
Complexity: O(n^1.58) beyond a few dozen limbs (Karatsuba).
*/
extern NEXUS_NODISCARD BMathStatus blaze_integer_product_compute(const BInteger *left, const BInteger *right, BInteger *out, uint64 *workspace,
                                                                 size_t workspace_count);

/*
Summary: divide, rounding toward zero as C does: the remainder has the sign of
  the dividend and dividend = quotient * divisor + remainder.
Params:  quotient, remainder  either may be NULL; they must differ
Returns: BMS_SUCCESS; BMS_INVALID_ARGUMENT for a zero divisor; BMS_LIMIT; or
  BMS_WORKSPACE_TOO_SMALL.
Complexity: O(quotient limbs * divisor limbs); when both are long, that of a few
  products of their size.
*/
extern NEXUS_NODISCARD BMathStatus blaze_integer_quotient_compute(const BInteger *dividend, const BInteger *divisor, BInteger *quotient,
                                                                  BInteger *remainder, uint64 *workspace, size_t workspace_count);

/*
Summary: multiply or divide the magnitude by a power of two, keeping the sign
  (the right shift rounds toward zero).
Returns: BMS_SUCCESS or BMS_LIMIT.
*/
extern NEXUS_NODISCARD BMathStatus blaze_integer_bits_shift_left(const BInteger *value, size_t bits, BInteger *out);
extern NEXUS_NODISCARD BMathStatus blaze_integer_bits_shift_right(const BInteger *value, size_t bits, BInteger *out);

/*
Summary: read digits, with an optional leading sign, in base 10 or 16.
Returns: BMS_SUCCESS; BMS_INVALID_ARGUMENT for anything else; or BMS_LIMIT, with
  out set to zero.
Complexity: O(n^2), O(n) in base 16.
*/
extern NEXUS_NODISCARD BMathStatus blaze_integer_text_parse(const char *text, size_t length, uint32 base, BInteger *out);

/*
Summary: as blaze_integer_text_parse, for long decimals: the halves of the
  number are read apart and joined by products. Faster above a few hundred
  digits, several times so at a hundred thousand.
Params:  workspace  blaze_exact_workspace_count_get of out->capacity, apart from
  text and out
Returns: as blaze_integer_text_parse, and BMS_WORKSPACE_TOO_SMALL.
Complexity: O(M(n) log n) in base 10, M(n) the cost of a product of n limbs;
  O(n) in base 16.
*/
extern NEXUS_NODISCARD BMathStatus blaze_integer_text_parse_large(const char *text, size_t length, uint32 base, BInteger *out, uint64 *workspace,
                                                                  size_t workspace_count);

/*
Summary: write the digits, lower case, with a leading minus when negative, and a
  terminating zero byte.
Params:  length  characters written, without the zero byte
Returns: BMS_SUCCESS; BMS_INVALID_ARGUMENT for another base; BMS_LIMIT when
  capacity is too small; or BMS_WORKSPACE_TOO_SMALL.
Complexity: O(M(n) log n) in base 10, M(n) the cost of a product of n limbs;
  O(n) in base 16.
*/
extern NEXUS_NODISCARD BMathStatus blaze_integer_text_format(const BInteger *value, uint32 base, char *text, size_t capacity, size_t *length,
                                                             uint64 *workspace, size_t workspace_count);

/* -------------------------------------------------------------------------- */
/* NUMBER THEORY                                                              */
/* -------------------------------------------------------------------------- */

/*
Summary: the greatest common divisor, never negative; 0 only for two zeros.
Returns: BMS_SUCCESS, BMS_LIMIT or BMS_WORKSPACE_TOO_SMALL.
Complexity: O(n^2) (Lehmer).
*/
extern NEXUS_NODISCARD BMathStatus blaze_number_divisor_compute(const BInteger *left, const BInteger *right, BInteger *out, uint64 *workspace,
                                                                size_t workspace_count);

/*
Summary: the greatest common divisor with factors such that
  left * left_factor + right * right_factor = divisor.
*/
extern NEXUS_NODISCARD BMathStatus blaze_number_bezout_compute(const BInteger *left, const BInteger *right, BInteger *divisor, BInteger *left_factor,
                                                               BInteger *right_factor, uint64 *workspace, size_t workspace_count);

/*
Summary: base to a power.
Returns: BMS_SUCCESS, BMS_LIMIT or BMS_WORKSPACE_TOO_SMALL.
*/
extern NEXUS_NODISCARD BMathStatus blaze_number_power_compute(const BInteger *base, uint64 exponent, BInteger *out, uint64 *workspace,
                                                              size_t workspace_count);

/*
Summary: base^exponent modulo a positive modulus; the result is in [0, modulus).
Returns: as blaze_number_power_compute; BMS_INVALID_ARGUMENT for a negative
  exponent or a modulus below 1.
Complexity: O(exponent bits * multiplication); Montgomery for odd moduli.
*/
extern NEXUS_NODISCARD BMathStatus blaze_number_modular_power_compute(const BInteger *base, const BInteger *exponent, const BInteger *modulus,
                                                                      BInteger *out, uint64 *workspace, size_t workspace_count);

/*
Summary: the x in [0, modulus) with value * x = 1 modulo modulus.
Returns: BMS_SUCCESS; BMS_SINGULAR when value and modulus share a factor;
  BMS_INVALID_ARGUMENT for a modulus below 1; BMS_LIMIT or
  BMS_WORKSPACE_TOO_SMALL.
*/
extern NEXUS_NODISCARD BMathStatus blaze_number_modular_inverse_compute(const BInteger *value, const BInteger *modulus, BInteger *out,
                                                                        uint64 *workspace, size_t workspace_count);

/*
Summary: the largest integer whose square does not exceed a non-negative value.
Returns: as blaze_number_power_compute; BMS_INVALID_ARGUMENT for a negative one.
*/
extern NEXUS_NODISCARD BMathStatus blaze_number_root_compute(const BInteger *value, BInteger *out, uint64 *workspace, size_t workspace_count);

/*
Summary: Miller-Rabin.
Description:
  Below 2^64 the answer is certain. Above, "prime" may be wrong with probability
  at most 4^-rounds; "composite" is always right.
Params:
  rounds  random bases to try on large values, at least 1
  random  a splitmix64 state, advanced
Returns: BMS_SUCCESS, BMS_INVALID_ARGUMENT or BMS_WORKSPACE_TOO_SMALL.
*/
extern NEXUS_NODISCARD BMathStatus blaze_number_primality_test(const BInteger *value, uint32 rounds, uint64 *random, boolean *prime,
                                                               uint64 *workspace, size_t workspace_count);

/* -------------------------------------------------------------------------- */
/* FRACTIONS                                                                  */
/* -------------------------------------------------------------------------- */

/*
Summary: zero (0/1) in the given storage.
Errors: NULL pointers and an empty denominator storage assert.
*/
extern void blaze_rational_view_make(uint64 *numerator_limbs, size_t numerator_capacity, uint64 *denominator_limbs, size_t denominator_capacity,
                                     BRational *out);

/*
Summary: numerator / denominator, brought to lowest terms.
Returns: BMS_SUCCESS; BMS_INVALID_ARGUMENT for a zero denominator; BMS_LIMIT or
  BMS_WORKSPACE_TOO_SMALL.
*/
extern NEXUS_NODISCARD BMathStatus blaze_rational_ratio_set(const BInteger *numerator, const BInteger *denominator, BRational *out, uint64 *workspace,
                                                            size_t workspace_count);

/*
Summary: a finite real64 exactly (0.1 becomes its binary value, not 1/10).
Returns: BMS_SUCCESS, BMS_NONFINITE or BMS_LIMIT.
*/
extern NEXUS_NODISCARD BMathStatus blaze_rational_real64_set(real64 value, BRational *out);

/*
Summary: the nearest real64, ties to even, subnormals included.
Returns: BMS_SUCCESS; BMS_NONFINITE (with a signed infinity) when too large; or
  BMS_WORKSPACE_TOO_SMALL.
*/
extern NEXUS_NODISCARD BMathStatus blaze_rational_real64_get(const BRational *value, real64 *out, uint64 *workspace, size_t workspace_count);

extern NEXUS_NODISCARD BMathStatus blaze_rational_value_copy(const BRational *source, BRational *out);

/*
Params:  order  -1, 0 or 1 as left is below, equal to or above right
Returns: BMS_SUCCESS or BMS_WORKSPACE_TOO_SMALL.
*/
extern NEXUS_NODISCARD BMathStatus blaze_rational_value_compare(const BRational *left, const BRational *right, int32 *order, uint64 *workspace,
                                                                size_t workspace_count);

/*
Summary: left + right, left - right, left * right and left / right, in lowest
  terms.
Returns: BMS_SUCCESS; BMS_INVALID_ARGUMENT when dividing by zero; BMS_LIMIT or
  BMS_WORKSPACE_TOO_SMALL.
*/
extern NEXUS_NODISCARD BMathStatus blaze_rational_sum_compute(const BRational *left, const BRational *right, BRational *out, uint64 *workspace,
                                                              size_t workspace_count);
extern NEXUS_NODISCARD BMathStatus blaze_rational_difference_compute(const BRational *left, const BRational *right, BRational *out, uint64 *workspace,
                                                                     size_t workspace_count);
extern NEXUS_NODISCARD BMathStatus blaze_rational_product_compute(const BRational *left, const BRational *right, BRational *out, uint64 *workspace,
                                                                  size_t workspace_count);
extern NEXUS_NODISCARD BMathStatus blaze_rational_quotient_compute(const BRational *left, const BRational *right, BRational *out, uint64 *workspace,
                                                                   size_t workspace_count);

/*
Summary: read "-3", "-3/4" or "-0.75" (base 10; a decimal is taken exactly).
Returns: BMS_SUCCESS; BMS_INVALID_ARGUMENT (also for a zero denominator);
  BMS_LIMIT or BMS_WORKSPACE_TOO_SMALL.
*/
extern NEXUS_NODISCARD BMathStatus blaze_rational_text_parse(const char *text, size_t length, BRational *out, uint64 *workspace,
                                                             size_t workspace_count);

/*
Summary: write "n" or "n/d" with a terminating zero byte.
Returns: as blaze_integer_text_format.
*/
extern NEXUS_NODISCARD BMathStatus blaze_rational_text_format(const BRational *value, char *text, size_t capacity, size_t *length, uint64 *workspace,
                                                              size_t workspace_count);

/* -------------------------------------------------------------------------- */
/* WORD FRACTIONS                                                             */
/* -------------------------------------------------------------------------- */

/*
Summary: a fraction of two machine words, for the common case that stays small.
Description:
  In lowest terms, the denominator positive and both magnitudes at most
  INT64_MAX, so a value can always be negated; zero is 0/1. An operation whose
  result does not fit reports BMS_LIMIT and leaves its output unchanged: carry
  on with BRational. Outputs may be inputs.
*/
typedef struct BFraction {
  int64 numerator;
  int64 denominator;
} BFraction;

/*
Summary: numerator / denominator, brought to lowest terms.
Returns: BMS_SUCCESS; BMS_INVALID_ARGUMENT for a zero denominator; BMS_LIMIT.
*/
extern NEXUS_NODISCARD BMathStatus blaze_fraction_value_make(int64 numerator, int64 denominator, BFraction *out);

/*
Summary: left + right, left - right, left * right and left / right.
Returns: BMS_SUCCESS; BMS_INVALID_ARGUMENT when dividing by zero; BMS_LIMIT.
*/
extern NEXUS_NODISCARD BMathStatus blaze_fraction_sum_compute(const BFraction *left, const BFraction *right, BFraction *out);
extern NEXUS_NODISCARD BMathStatus blaze_fraction_difference_compute(const BFraction *left, const BFraction *right, BFraction *out);
extern NEXUS_NODISCARD BMathStatus blaze_fraction_product_compute(const BFraction *left, const BFraction *right, BFraction *out);
extern NEXUS_NODISCARD BMathStatus blaze_fraction_quotient_compute(const BFraction *left, const BFraction *right, BFraction *out);

/*
Returns: -1, 0 or 1 as left is below, equal to or above right.
*/
extern NEXUS_NODISCARD int32 blaze_fraction_value_compare(const BFraction *left, const BFraction *right);

/*
Summary: the same number as a BRational.
Returns: BMS_SUCCESS or BMS_LIMIT.
*/
extern NEXUS_NODISCARD BMathStatus blaze_fraction_value_store(const BFraction *value, BRational *out);

/*
Returns: BMS_SUCCESS, or BMS_LIMIT when the number does not fit a BFraction.
*/
extern NEXUS_NODISCARD BMathStatus blaze_fraction_value_load(const BRational *value, BFraction *out);

#endif
