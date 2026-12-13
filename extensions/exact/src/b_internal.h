#ifndef BLAZE_EXACT_INTERNAL_H
#define BLAZE_EXACT_INTERNAL_H

/*
Summary: arithmetic on magnitudes: little endian arrays of 64-bit limbs.
Description:
  No signs, no capacities, no checks: callers size every array. A count may
  include leading zeros unless a function says otherwise.
*/

#include <nexus.h>

#include "../blaze_exact.h"

/* Below this many limbs the schoolbook product, or square, is faster than splitting (measured). */
#define B_LIMBS_KARATSUBA_THRESHOLD 32U
#define B_LIMBS_SQUARE_THRESHOLD    48U

/* Quotient and divisor limbs from which division by halves is faster than long division (measured). */
#define B_LIMBS_DIVIDE_THRESHOLD 64U

/* count without the leading zero limbs */
extern size_t blaze_limbs_count_normalize(const uint64 *limbs, size_t count);

/* both without leading zeros */
extern int32 blaze_limbs_magnitude_compare(const uint64 *left, size_t left_count, const uint64 *right, size_t right_count);

/* out = left + right over left_count >= right_count limbs; returns the carry. out may be either input. */
extern uint64 blaze_limbs_sum_compute(const uint64 *left, size_t left_count, const uint64 *right, size_t right_count, uint64 *out);

/* out = left - right over left_count >= right_count limbs; returns the borrow. out may be either input. */
extern uint64 blaze_limbs_difference_compute(const uint64 *left, size_t left_count, const uint64 *right, size_t right_count, uint64 *out);

/* out = values * word; returns the top limb. */
extern uint64 blaze_limbs_word_multiply(const uint64 *values, size_t count, uint64 word, uint64 *out);

/* out += values * word; returns the carry limb. */
extern uint64 blaze_limbs_word_add_multiply(const uint64 *values, size_t count, uint64 word, uint64 *out);

/* out -= values * word; returns the borrow limb. */
extern uint64 blaze_limbs_word_subtract_multiply(const uint64 *values, size_t count, uint64 word, uint64 *out);

/* out = values << bits, bits below 64; returns the bits shifted out. */
extern uint64 blaze_limbs_bits_shift_left(const uint64 *values, size_t count, uint32 bits, uint64 *out);

/* out = values >> bits, bits below 64. */
extern void blaze_limbs_bits_shift_right(const uint64 *values, size_t count, uint32 bits, uint64 *out);

/* quotient = values / divisor (quotient may be NULL or values); returns the remainder. */
extern uint64 blaze_limbs_word_divide(const uint64 *values, size_t count, uint64 divisor, uint64 *quotient);

/*
out = left * right, left_count + right_count limbs, apart from both inputs; the
counts are at least 1. workspace: 8 * (left_count + right_count) + 128 limbs.
*/
extern void blaze_limbs_product_compute(const uint64 *left, size_t left_count, const uint64 *right, size_t right_count, uint64 *out,
                                        uint64 *workspace);

/*
divisor without leading zeros, dividend_count >= divisor_count. quotient gets
dividend_count - divisor_count + 1 limbs, remainder divisor_count; either may be
NULL. workspace: dividend_count + divisor_count + 1 limbs.
*/
extern void blaze_limbs_quotient_compute(const uint64 *dividend, size_t dividend_count, const uint64 *divisor, size_t divisor_count, uint64 *quotient,
                                         uint64 *remainder, uint64 *workspace);

/*
As blaze_limbs_quotient_compute, in the time of a few products where the schoolbook method is
quadratic. quotient must not be NULL. workspace: dividend_count + 10 divisor_count + 129 limbs.
*/
extern void blaze_limbs_quotient_large(const uint64 *dividend, size_t dividend_count, const uint64 *divisor, size_t divisor_count, uint64 *quotient,
                                       uint64 *remainder, uint64 *workspace);

/* TRUE when workspace_count words are enough for numbers of at most this many limbs. */
extern boolean blaze_exact_workspace_validate(size_t limbs, size_t workspace_count);

/*
out = the greatest common divisor of two magnitudes; returns its limbs. out holds
the longer input's count. workspace: blaze_exact_workspace_count_get of it.
*/
extern size_t blaze_number_magnitude_reduce(const uint64 *left, size_t left_count, const uint64 *right, size_t right_count, uint64 *out,
                                            uint64 *workspace);

/* A signed view of a magnitude already in limbs. */
extern void blaze_integer_value_wrap(uint64 *limbs, size_t count, boolean negative, BInteger *out);

/* Store a magnitude and sign, or report BMS_LIMIT; limbs may be out's own. */
extern BMathStatus blaze_integer_value_store(const uint64 *limbs, size_t count, boolean negative, BInteger *out);

#endif
