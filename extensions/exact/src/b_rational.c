#include <nexus.h>

#include <blaze.h>

#include "../blaze_exact.h"
#include "./b_internal.h"

/* The arrays a fraction operation keeps before its scratch. */
#define B_RATIONAL_ARRAYS 8U

/* Bits of the quotient a real64 is rounded from: 53 and two guard bits. */
#define B_RATIONAL_QUOTIENT_BITS 55

/* Limbs of the largest numerator or denominator a real64 has. */
#define B_RATIONAL_REAL64_LIMBS 18U

/* The layout of one operation: arrays of width limbs, then scratch. */
typedef struct BRationalSpace {
  uint64 *arrays;
  uint64 *scratch;
  size_t  width;
} BRationalSpace;

static uint64 *b_rational_array_get(const BRationalSpace *space, uint32 index) {
  return space->arrays + ((size_t)index * space->width);
}

/* total: the four limb counts of the operands added up. */
static BMathStatus b_rational_space_prepare(uint64 *workspace, size_t workspace_count, size_t total, BRationalSpace *space) {
  if (!blaze_exact_workspace_validate(total, workspace_count)) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  space->width   = total + 2U;
  space->arrays  = workspace;
  space->scratch = workspace + (B_RATIONAL_ARRAYS * space->width);

  return BMS_SUCCESS;
}

static size_t b_rational_magnitude_multiply(const uint64 *left, size_t left_count, const uint64 *right, size_t right_count, uint64 *out,
                                            uint64 *scratch) {
  if (left_count == 0 || right_count == 0) {
    return 0;
  }

  blaze_limbs_product_compute(left, left_count, right, right_count, out, scratch);

  return blaze_limbs_count_normalize(out, left_count + right_count);
}

/* values / divisor when it divides exactly. */
static size_t b_rational_magnitude_divide(const uint64 *values, size_t count, const uint64 *divisor, size_t divisor_count, uint64 *out,
                                          uint64 *scratch) {
  if (count < divisor_count) {
    return 0;
  }

  blaze_limbs_quotient_compute(values, count, divisor, divisor_count, out, NULL, scratch);

  return blaze_limbs_count_normalize(out, count - divisor_count + 1U);
}

/* out = (-1)^left_negative left + (-1)^right_negative right; returns its limbs. */
static size_t b_rational_signed_add(const uint64 *left, size_t left_count, boolean left_negative, const uint64 *right, size_t right_count,
                                    boolean right_negative, uint64 *out, boolean *negative) {
  if (blaze_limbs_magnitude_compare(left, left_count, right, right_count) < 0) {
    const uint64 *swap_limbs    = left;
    size_t        swap_count    = left_count;
    boolean       swap_negative = left_negative;

    left           = right;
    left_count     = right_count;
    left_negative  = right_negative;
    right          = swap_limbs;
    right_count    = swap_count;
    right_negative = swap_negative;
  }

  *negative = left_negative;

  if (left_negative == right_negative) {
    out[left_count] = blaze_limbs_sum_compute(left, left_count, right, right_count, out);

    return blaze_limbs_count_normalize(out, left_count + 1U);
  }

  (void)blaze_limbs_difference_compute(left, left_count, right, right_count, out);

  return blaze_limbs_count_normalize(out, left_count);
}

/* Store a reduced fraction, both parts or neither. A zero numerator takes the denominator 1. */
static BMathStatus b_rational_value_store(const uint64 *numerator, size_t numerator_count, boolean negative, const uint64 *denominator,
                                          size_t denominator_count, BRational *out) {
  static const uint64 one = 1U;

  if (numerator_count == 0) {
    denominator       = &one;
    denominator_count = 1U;
  }

  if (numerator_count > out->numerator.capacity || denominator_count > out->denominator.capacity) {
    return BMS_LIMIT;
  }

  (void)blaze_integer_value_store(numerator, numerator_count, negative, &out->numerator);
  (void)blaze_integer_value_store(denominator, denominator_count, FALSE, &out->denominator);

  return BMS_SUCCESS;
}

void blaze_rational_view_make(uint64 *numerator_limbs, size_t numerator_capacity, uint64 *denominator_limbs, size_t denominator_capacity,
                              BRational *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL && denominator_limbs != NULL && denominator_capacity > 0, "%s", "a fraction needs room for its denominator");

  blaze_integer_view_make(numerator_limbs, numerator_capacity, &out->numerator);
  blaze_integer_view_make(denominator_limbs, denominator_capacity, &out->denominator);
  denominator_limbs[0]   = 1U;
  out->denominator.count = 1U;
}

BMathStatus blaze_rational_value_copy(const BRational *source, BRational *out) {
  NEXUS_PROGRAM_PRECONDITION(source != NULL && out != NULL, "%s", "fraction arguments must not be NULL");

  return b_rational_value_store(source->numerator.limbs, source->numerator.count, source->numerator.negative, source->denominator.limbs,
                                source->denominator.count, out);
}

BMathStatus blaze_rational_ratio_set(const BInteger *numerator, const BInteger *denominator, BRational *out, uint64 *workspace,
                                     size_t workspace_count) {
  BRationalSpace space;
  uint64        *divisor;
  uint64        *top;
  uint64        *bottom;
  boolean        negative;
  size_t         divisor_count;
  size_t         top_count;
  size_t         bottom_count;
  BMathStatus    status;

  NEXUS_PROGRAM_PRECONDITION(numerator != NULL && denominator != NULL && out != NULL && workspace != NULL, "%s",
                             "fraction arguments must not be NULL");

  if (denominator->count == 0) {
    return BMS_INVALID_ARGUMENT;
  }

  status = b_rational_space_prepare(workspace, workspace_count, numerator->count + denominator->count, &space);

  if (status != BMS_SUCCESS) {
    return status;
  }

  divisor       = b_rational_array_get(&space, 0);
  top           = b_rational_array_get(&space, 1U);
  bottom        = b_rational_array_get(&space, 2U);
  negative      = (boolean)(numerator->negative != denominator->negative);
  divisor_count = blaze_number_magnitude_reduce(numerator->limbs, numerator->count, denominator->limbs, denominator->count, divisor, space.scratch);
  top_count     = b_rational_magnitude_divide(numerator->limbs, numerator->count, divisor, divisor_count, top, space.scratch);
  bottom_count  = b_rational_magnitude_divide(denominator->limbs, denominator->count, divisor, divisor_count, bottom, space.scratch);

  return b_rational_value_store(top, top_count, negative, bottom, bottom_count, out);
}

/* left + right, or left - right when subtract is set (Knuth 4.5.1: reduce by the denominators' common factor). */
static BMathStatus b_rational_add(const BRational *left, const BRational *right, boolean subtract, BRational *out, uint64 *workspace,
                                  size_t workspace_count) {
  const BInteger *first_top     = &left->numerator;
  const BInteger *first_bottom  = &left->denominator;
  const BInteger *second_top    = &right->numerator;
  const BInteger *second_bottom = &right->denominator;
  BRationalSpace  space;
  uint64         *common;
  uint64         *first_rest;
  uint64         *second_rest;
  uint64         *first_part;
  uint64         *second_part;
  uint64         *total;
  uint64         *shared;
  uint64         *bottom;
  boolean         second_negative;
  boolean         negative;
  size_t          common_count;
  size_t          first_rest_count;
  size_t          second_rest_count;
  size_t          first_count;
  size_t          second_count;
  size_t          total_count;
  size_t          shared_count;
  size_t          bottom_count;
  BMathStatus     status;

  status =
      b_rational_space_prepare(workspace, workspace_count, first_top->count + first_bottom->count + second_top->count + second_bottom->count, &space);

  if (status != BMS_SUCCESS) {
    return status;
  }

  common      = b_rational_array_get(&space, 0);
  first_rest  = b_rational_array_get(&space, 1U);
  second_rest = b_rational_array_get(&space, 2U);
  first_part  = b_rational_array_get(&space, 3U);
  second_part = b_rational_array_get(&space, 4U);
  total       = b_rational_array_get(&space, 5U);
  shared      = b_rational_array_get(&space, 6U);
  bottom      = b_rational_array_get(&space, 7U);
  common_count =
      blaze_number_magnitude_reduce(first_bottom->limbs, first_bottom->count, second_bottom->limbs, second_bottom->count, common, space.scratch);

  first_rest_count  = b_rational_magnitude_divide(first_bottom->limbs, first_bottom->count, common, common_count, first_rest, space.scratch);
  second_rest_count = b_rational_magnitude_divide(second_bottom->limbs, second_bottom->count, common, common_count, second_rest, space.scratch);
  first_count       = b_rational_magnitude_multiply(first_top->limbs, first_top->count, second_rest, second_rest_count, first_part, space.scratch);
  second_count      = b_rational_magnitude_multiply(second_top->limbs, second_top->count, first_rest, first_rest_count, second_part, space.scratch);
  second_negative   = (boolean)(second_top->negative != subtract);
  total_count = b_rational_signed_add(first_part, first_count, first_top->negative, second_part, second_count, second_negative, total, &negative);

  if (total_count == 0) {
    return b_rational_value_store(total, 0, FALSE, total, 0, out);
  }

  /* Only factors of the common part can still cancel. */
  shared_count      = blaze_number_magnitude_reduce(total, total_count, common, common_count, shared, space.scratch);
  first_count       = b_rational_magnitude_divide(total, total_count, shared, shared_count, first_part, space.scratch);
  second_rest_count = b_rational_magnitude_divide(second_bottom->limbs, second_bottom->count, shared, shared_count, second_part, space.scratch);
  bottom_count      = b_rational_magnitude_multiply(first_rest, first_rest_count, second_part, second_rest_count, bottom, space.scratch);

  return b_rational_value_store(first_part, first_count, negative, bottom, bottom_count, out);
}

BMathStatus blaze_rational_sum_compute(const BRational *left, const BRational *right, BRational *out, uint64 *workspace, size_t workspace_count) {
  NEXUS_PROGRAM_PRECONDITION(left != NULL && right != NULL && out != NULL && workspace != NULL, "%s", "fraction arguments must not be NULL");

  return b_rational_add(left, right, FALSE, out, workspace, workspace_count);
}

BMathStatus blaze_rational_difference_compute(const BRational *left, const BRational *right, BRational *out, uint64 *workspace,
                                              size_t workspace_count) {
  NEXUS_PROGRAM_PRECONDITION(left != NULL && right != NULL && out != NULL && workspace != NULL, "%s", "fraction arguments must not be NULL");

  return b_rational_add(left, right, TRUE, out, workspace, workspace_count);
}

/* (left_top / left_bottom) * (right_top / right_bottom), cancelling across before multiplying. */
static BMathStatus b_rational_multiply(const BInteger *left_top, const BInteger *left_bottom, const BInteger *right_top, const BInteger *right_bottom,
                                       BRational *out, uint64 *workspace, size_t workspace_count) {
  BRationalSpace space;
  uint64        *first_common;
  uint64        *second_common;
  uint64        *first_factor;
  uint64        *second_factor;
  uint64        *top;
  uint64        *bottom;
  boolean        negative;
  size_t         first_common_count;
  size_t         second_common_count;
  size_t         first_count;
  size_t         second_count;
  size_t         top_count;
  size_t         bottom_count;
  BMathStatus    status;

  status =
      b_rational_space_prepare(workspace, workspace_count, left_top->count + left_bottom->count + right_top->count + right_bottom->count, &space);

  if (status != BMS_SUCCESS) {
    return status;
  }

  first_common  = b_rational_array_get(&space, 0);
  second_common = b_rational_array_get(&space, 1U);
  first_factor  = b_rational_array_get(&space, 2U);
  second_factor = b_rational_array_get(&space, 3U);
  top           = b_rational_array_get(&space, 4U);
  bottom        = b_rational_array_get(&space, 5U);
  negative      = (boolean)(left_top->negative != right_top->negative);

  if (left_top->count == 0 || right_top->count == 0) {
    return b_rational_value_store(top, 0, FALSE, top, 0, out);
  }

  first_common_count =
      blaze_number_magnitude_reduce(left_top->limbs, left_top->count, right_bottom->limbs, right_bottom->count, first_common, space.scratch);
  second_common_count =
      blaze_number_magnitude_reduce(right_top->limbs, right_top->count, left_bottom->limbs, left_bottom->count, second_common, space.scratch);
  first_count  = b_rational_magnitude_divide(left_top->limbs, left_top->count, first_common, first_common_count, first_factor, space.scratch);
  second_count = b_rational_magnitude_divide(right_top->limbs, right_top->count, second_common, second_common_count, second_factor, space.scratch);
  top_count    = b_rational_magnitude_multiply(first_factor, first_count, second_factor, second_count, top, space.scratch);
  first_count  = b_rational_magnitude_divide(left_bottom->limbs, left_bottom->count, second_common, second_common_count, first_factor, space.scratch);
  second_count =
      b_rational_magnitude_divide(right_bottom->limbs, right_bottom->count, first_common, first_common_count, second_factor, space.scratch);
  bottom_count = b_rational_magnitude_multiply(first_factor, first_count, second_factor, second_count, bottom, space.scratch);

  return b_rational_value_store(top, top_count, negative, bottom, bottom_count, out);
}

BMathStatus blaze_rational_product_compute(const BRational *left, const BRational *right, BRational *out, uint64 *workspace, size_t workspace_count) {
  NEXUS_PROGRAM_PRECONDITION(left != NULL && right != NULL && out != NULL && workspace != NULL, "%s", "fraction arguments must not be NULL");

  return b_rational_multiply(&left->numerator, &left->denominator, &right->numerator, &right->denominator, out, workspace, workspace_count);
}

BMathStatus blaze_rational_quotient_compute(const BRational *left, const BRational *right, BRational *out, uint64 *workspace,
                                            size_t workspace_count) {
  BInteger top;
  BInteger bottom;

  NEXUS_PROGRAM_PRECONDITION(left != NULL && right != NULL && out != NULL && workspace != NULL, "%s", "fraction arguments must not be NULL");

  if (right->numerator.count == 0) {
    return BMS_INVALID_ARGUMENT;
  }

  /* The reciprocal, its sign on top. */
  top             = right->denominator;
  top.negative    = right->numerator.negative;
  bottom          = right->numerator;
  bottom.negative = FALSE;

  return b_rational_multiply(&left->numerator, &left->denominator, &top, &bottom, out, workspace, workspace_count);
}

static int32 b_rational_sign_get(const BInteger *value) {
  if (value->count == 0) {
    return 0;
  }

  return value->negative ? -1 : 1;
}

BMathStatus blaze_rational_value_compare(const BRational *left, const BRational *right, int32 *order, uint64 *workspace, size_t workspace_count) {
  BRationalSpace space;
  uint64        *first;
  uint64        *second;
  int32          left_sign;
  int32          right_sign;
  size_t         first_count;
  size_t         second_count;
  BMathStatus    status;

  NEXUS_PROGRAM_PRECONDITION(left != NULL && right != NULL && order != NULL && workspace != NULL, "%s", "fraction arguments must not be NULL");

  left_sign  = b_rational_sign_get(&left->numerator);
  right_sign = b_rational_sign_get(&right->numerator);

  if (left_sign != right_sign || left_sign == 0) {
    *order = (int32)(left_sign > right_sign) - (int32)(left_sign < right_sign);

    return BMS_SUCCESS;
  }

  status = b_rational_space_prepare(workspace, workspace_count,
                                    left->numerator.count + left->denominator.count + right->numerator.count + right->denominator.count, &space);

  if (status != BMS_SUCCESS) {
    return status;
  }

  first       = b_rational_array_get(&space, 0);
  second      = b_rational_array_get(&space, 1U);
  first_count = b_rational_magnitude_multiply(left->numerator.limbs, left->numerator.count, right->denominator.limbs, right->denominator.count, first,
                                              space.scratch);
  second_count = b_rational_magnitude_multiply(right->numerator.limbs, right->numerator.count, left->denominator.limbs, left->denominator.count,
                                               second, space.scratch);
  *order       = left_sign * blaze_limbs_magnitude_compare(first, first_count, second, second_count);

  return BMS_SUCCESS;
}

BMathStatus blaze_rational_real64_set(real64 value, BRational *out) {
  uint64 top[B_RATIONAL_REAL64_LIMBS];
  uint64 bottom[B_RATIONAL_REAL64_LIMBS];
  uint64 mantissa;
  int32  exponent;
  uint32 shift;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "%s", "fraction output must not be NULL");

  if (!blaze_numerics_is_finitef64(value)) {
    return BMS_NONFINITE;
  }

  mantissa = (uint64)blaze_numerics_ldexpf64(blaze_numerics_fabsf64(blaze_numerics_frexpf64(value, &exponent)), 53);
  exponent -= 53;
  nexus_memory_bytes_clear(top, NEXUS_SIZEOF(top));
  nexus_memory_bytes_clear(bottom, NEXUS_SIZEOF(bottom));

  if (mantissa == 0) {
    return b_rational_value_store(top, 0, FALSE, bottom, 0, out);
  }

  /* An odd mantissa over a power of two is already in lowest terms. */
  shift = nexus_bits_uint64_trailing_zeros(mantissa);
  mantissa >>= shift;
  exponent += (int32)shift;

  if (exponent >= 0) {
    top[(uint32)exponent / 64U] = mantissa << ((uint32)exponent % 64U);

    if ((uint32)exponent % 64U != 0) {
      top[((uint32)exponent / 64U) + 1U] = mantissa >> (64U - ((uint32)exponent % 64U));
    }

    bottom[0] = 1U;
  } else {
    top[0]                            = mantissa;
    bottom[(uint32)(-exponent) / 64U] = (uint64)1U << ((uint32)(-exponent) % 64U);
  }

  return b_rational_value_store(top, blaze_limbs_count_normalize(top, B_RATIONAL_REAL64_LIMBS), (boolean)(value < 0), bottom,
                                blaze_limbs_count_normalize(bottom, B_RATIONAL_REAL64_LIMBS), out);
}

/* Round quotient * 2^-scale, plus a fraction when sticky, to the nearest real64 (ties to even). */
static real64 b_rational_quotient_round(uint64 quotient, boolean sticky, int64 scale) {
  int64  bits      = 64 - (int64)nexus_bits_uint64_leading_zeros(quotient);
  int64  top       = bits - 1 - scale;
  int64  precision = 53;
  int64  drop;
  uint64 keep;
  uint64 rest;
  uint64 half;

  if (top > 1023) {
    return BLAZE_NUMERICS_INFINITY_F64;
  }

  /* Subnormals keep fewer bits. */
  if (top < -1022) {
    precision = 53 - (-1022 - top);
  }

  if (precision < 0) {
    return 0;
  }

  drop = bits - precision;
  keep = quotient >> drop;
  rest = quotient & (((uint64)1U << drop) - 1U);
  half = (uint64)1U << (drop - 1);

  if (rest > half || (rest == half && (sticky || (keep & 1U) != 0))) {
    keep++;
  }

  return blaze_numerics_ldexpf64((real64)keep, (int32)(drop - scale));
}

BMathStatus blaze_rational_real64_get(const BRational *value, real64 *out, uint64 *workspace, size_t workspace_count) {
  BRationalSpace space;
  BInteger       top;
  BInteger       bottom;
  BInteger       shifted;
  uint64        *quotient;
  uint64        *remainder;
  int64          scale;
  real64         magnitude;
  size_t         total;
  size_t         top_count;
  size_t         bottom_count;
  BMathStatus    status;

  NEXUS_PROGRAM_PRECONDITION(value != NULL && out != NULL && workspace != NULL, "%s", "fraction arguments must not be NULL");

  top    = value->numerator;
  bottom = value->denominator;

  if (top.count == 0) {
    *out = 0;

    return BMS_SUCCESS;
  }

  total  = top.count + bottom.count;
  status = b_rational_space_prepare(workspace, workspace_count, total, &space);

  if (status != BMS_SUCCESS) {
    return status;
  }

  /* Shift one side so that the integer quotient has 55 or 56 bits. */
  scale        = (int64)B_RATIONAL_QUOTIENT_BITS - ((int64)blaze_integer_bits_count(&top) - (int64)blaze_integer_bits_count(&bottom));
  quotient     = b_rational_array_get(&space, 2U);
  remainder    = b_rational_array_get(&space, 4U);
  top_count    = top.count;
  bottom_count = bottom.count;
  blaze_integer_view_make(b_rational_array_get(&space, 0), 2U * space.width, &shifted);

  /* A scale past the range of real64 needs no division. */
  if (scale < -1100) {
    magnitude = BLAZE_NUMERICS_INFINITY_F64;
  } else if (scale > 1200) {
    magnitude = 0;
  } else {
    const uint64 *dividend = top.limbs;
    const uint64 *divisor  = bottom.limbs;
    boolean       sticky;
    size_t        quotient_count;

    if (scale > 0) {
      /* The shifted numerator has bits(bottom) + 55 bits, so it fits. */
      status    = blaze_integer_bits_shift_left(&top, (size_t)scale, &shifted);
      dividend  = shifted.limbs;
      top_count = shifted.count;
    } else if (scale < 0) {
      status       = blaze_integer_bits_shift_left(&bottom, (size_t)(-scale), &shifted);
      divisor      = shifted.limbs;
      bottom_count = shifted.count;
    }

    if (status != BMS_SUCCESS) {
      return status;
    }

    blaze_limbs_quotient_compute(dividend, top_count, divisor, bottom_count, quotient, remainder, space.scratch);
    quotient_count = blaze_limbs_count_normalize(quotient, top_count - bottom_count + 1U);
    sticky         = (boolean)(blaze_limbs_count_normalize(remainder, bottom_count) != 0);
    magnitude      = quotient_count == 0 ? 0 : b_rational_quotient_round(quotient[0], sticky, scale);
  }

  *out = top.negative ? -magnitude : magnitude;

  return blaze_numerics_is_finitef64(magnitude) ? BMS_SUCCESS : BMS_NONFINITE;
}

static boolean b_rational_digits_are_valid(const char *text, size_t length) {
  size_t index;

  for (index = 0; index < length; index++) {
    if (text[index] < '0' || text[index] > '9') {
      return FALSE;
    }
  }

  return (boolean)(length > 0);
}

/* values = values * 10 + digit; returns the new count. */
static size_t b_rational_digit_append(uint64 *values, size_t count, uint64 digit) {
  uint64 carry = blaze_limbs_word_multiply(values, count, 10U, values);

  if (count == 0) {
    carry = digit;
  } else {
    carry += blaze_limbs_sum_compute(values, count, &digit, 1U, values);
  }

  if (carry != 0) {
    values[count] = carry;
    count++;
  }

  return count;
}

BMathStatus blaze_rational_text_parse(const char *text, size_t length, BRational *out, uint64 *workspace, size_t workspace_count) {
  BInteger       top;
  BInteger       bottom;
  BRationalSpace space;
  uint64        *divisor;
  uint64        *reduced_top;
  uint64        *reduced_bottom;
  boolean        negative  = FALSE;
  char           separator = '\0';
  size_t         first     = 0;
  size_t         at;
  size_t         width;
  size_t         divisor_count;
  size_t         top_count;
  size_t         bottom_count;
  size_t         index;

  NEXUS_PROGRAM_PRECONDITION(text != NULL && out != NULL && workspace != NULL, "%s", "fraction arguments must not be NULL");

  if (length > 0 && (text[0] == '-' || text[0] == '+')) {
    negative = (boolean)(text[0] == '-');
    first    = 1U;
  }

  for (at = first; at < length && text[at] != '/' && text[at] != '.'; at++) {
  }

  if (at < length) {
    separator = text[at];
  }

  if (!b_rational_digits_are_valid(text + first, at - first) ||
      (separator != '\0' && !b_rational_digits_are_valid(text + at + 1U, length - at - 1U))) {
    return BMS_INVALID_ARGUMENT;
  }

  /* length / 16 + 4 limbs hold either part; the two arrays of that take the digits. */
  width = (length / 16U) + 4U;

  if (b_rational_space_prepare(workspace, workspace_count, width, &space) != BMS_SUCCESS) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  blaze_integer_view_make(b_rational_array_get(&space, 0), width, &top);
  blaze_integer_view_make(b_rational_array_get(&space, 1U), width, &bottom);
  divisor        = b_rational_array_get(&space, 2U);
  reduced_top    = b_rational_array_get(&space, 3U);
  reduced_bottom = b_rational_array_get(&space, 4U);

  if (blaze_integer_text_parse(text + first, at - first, 10U, &top) != BMS_SUCCESS) {
    return BMS_LIMIT;
  }

  top_count       = top.count;
  bottom.limbs[0] = 1U;
  bottom_count    = 1U;

  if (separator == '/') {
    if (blaze_integer_text_parse(text + at + 1U, length - at - 1U, 10U, &bottom) != BMS_SUCCESS) {
      return BMS_LIMIT;
    }

    bottom_count = bottom.count;

    if (bottom_count == 0) {
      return BMS_INVALID_ARGUMENT;
    }
  } else if (separator == '.') {
    for (index = at + 1U; index < length; index++) {
      top_count    = b_rational_digit_append(top.limbs, top_count, (uint64)(text[index] - '0'));
      bottom_count = b_rational_digit_append(bottom.limbs, bottom_count, 0);
    }
  }

  divisor_count = blaze_number_magnitude_reduce(top.limbs, top_count, bottom.limbs, bottom_count, divisor, space.scratch);
  top_count     = b_rational_magnitude_divide(top.limbs, top_count, divisor, divisor_count, reduced_top, space.scratch);
  bottom_count  = b_rational_magnitude_divide(bottom.limbs, bottom_count, divisor, divisor_count, reduced_bottom, space.scratch);

  return b_rational_value_store(reduced_top, top_count, negative, reduced_bottom, bottom_count, out);
}

BMathStatus blaze_rational_text_format(const BRational *value, char *text, size_t capacity, size_t *length, uint64 *workspace,
                                       size_t workspace_count) {
  size_t      written;
  size_t      rest;
  BMathStatus status;

  NEXUS_PROGRAM_PRECONDITION(value != NULL && text != NULL && length != NULL && workspace != NULL, "%s", "fraction arguments must not be NULL");

  status = blaze_integer_text_format(&value->numerator, 10U, text, capacity, &written, workspace, workspace_count);

  if (status != BMS_SUCCESS) {
    return status;
  }

  if (value->denominator.count != 1U || value->denominator.limbs[0] != 1U) {
    if (written + 1U >= capacity) {
      return BMS_LIMIT;
    }

    text[written] = '/';
    status = blaze_integer_text_format(&value->denominator, 10U, text + written + 1U, capacity - written - 1U, &rest, workspace, workspace_count);

    if (status != BMS_SUCCESS) {
      return status;
    }

    written += rest + 1U;
  }

  *length = written;

  return BMS_SUCCESS;
}
