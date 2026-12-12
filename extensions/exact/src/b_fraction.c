/*
Fractions of two machine words. Factors are cancelled before multiplying, so an
intermediate overflows 128 bits never, and a result that leaves 64 bits is
reported.
*/

#include <nexus.h>

#include <blaze.h>

#include "../blaze_exact.h"

typedef __int128          BFractionWide;
typedef unsigned __int128 BFractionMagnitude;

#define B_FRACTION_LIMIT ((BFractionMagnitude)INT64_MAX_VAL)

static uint64 b_fraction_magnitude(int64 value) {
  return value < 0 ? 0U - (uint64)value : (uint64)value;
}

/* Binary greatest common divisor; the other value when one is 0. */
static uint64 b_fraction_divisor(uint64 left, uint64 right) {
  uint32 shift;

  if (left == 0U || right == 0U) {
    return left | right;
  }

  shift = (uint32)__builtin_ctzll(left | right);
  left >>= (uint32)__builtin_ctzll(left);

  do {
    uint64 difference;

    right >>= (uint32)__builtin_ctzll(right);
    difference = left > right ? left - right : right - left;
    left       = left > right ? right : left;
    right      = difference;
  } while (right != 0U);

  return left << shift;
}

/* Store a fraction already in lowest terms, denominator positive. */
static BMathStatus b_fraction_store(boolean negative, BFractionMagnitude numerator, BFractionMagnitude denominator, BFraction *out) {
  if (numerator > B_FRACTION_LIMIT || denominator > B_FRACTION_LIMIT) {
    return BMS_LIMIT;
  }

  out->numerator   = negative ? -(int64)numerator : (int64)numerator;
  out->denominator = numerator == 0U ? 1 : (int64)denominator;

  return BMS_SUCCESS;
}

/* left + right, or left - right when negate. */
static BMathStatus b_fraction_add(const BFraction *left, const BFraction *right, boolean negate, BFraction *out) {
  uint64             common = b_fraction_divisor((uint64)left->denominator, (uint64)right->denominator);
  uint64             left_scale;
  uint64             right_scale;
  BFractionWide      total;
  BFractionMagnitude magnitude;
  uint64             second;

  /* Whole numbers are the usual case. */
  if (left->denominator == 1 && right->denominator == 1) {
    total = (BFractionWide)left->numerator + (negate ? -(BFractionWide)right->numerator : (BFractionWide)right->numerator);

    return b_fraction_store((boolean)(total < 0), total < 0 ? (BFractionMagnitude)-total : (BFractionMagnitude)total, 1U, out);
  }

  left_scale  = (uint64)right->denominator / common;
  right_scale = (uint64)left->denominator / common;
  total       = (BFractionWide)left->numerator * (BFractionWide)left_scale;
  total += (negate ? -(BFractionWide)right->numerator : (BFractionWide)right->numerator) * (BFractionWide)right_scale;
  magnitude = total < 0 ? (BFractionMagnitude)-total : (BFractionMagnitude)total;

  /* Only factors of the denominators' common part can still cancel. */
  second = common == 1U ? 1U : b_fraction_divisor((uint64)(magnitude % common), common);

  return b_fraction_store((boolean)(total < 0), magnitude / second, (BFractionMagnitude)right_scale * ((uint64)right->denominator / second), out);
}

/* (left_top / left_bottom) * (right_top / right_bottom), both in lowest terms. */
static BMathStatus b_fraction_multiply(boolean negative, uint64 left_top, uint64 left_bottom, uint64 right_top, uint64 right_bottom, BFraction *out) {
  uint64 first = right_bottom == 1U ? 1U : b_fraction_divisor(left_top, right_bottom);
  /* NOLINTNEXTLINE(readability-suspicious-call-argument): cross-cancelling, where order does not matter. */
  uint64 second = left_bottom == 1U ? 1U : b_fraction_divisor(right_top, left_bottom);

  return b_fraction_store(negative, (BFractionMagnitude)(left_top / first) * (right_top / second),
                          (BFractionMagnitude)(left_bottom / second) * (right_bottom / first), out);
}

BMathStatus blaze_fraction_value_make(int64 numerator, int64 denominator, BFraction *out) {
  uint64 top    = b_fraction_magnitude(numerator);
  uint64 bottom = b_fraction_magnitude(denominator);
  uint64 common;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "%s", "fraction output must not be NULL");

  if (bottom == 0U) {
    return BMS_INVALID_ARGUMENT;
  }

  common = b_fraction_divisor(top, bottom);

  return b_fraction_store((boolean)(top != 0U && (numerator < 0) != (denominator < 0)), top / common, bottom / common, out);
}

BMathStatus blaze_fraction_sum_compute(const BFraction *left, const BFraction *right, BFraction *out) {
  NEXUS_PROGRAM_PRECONDITION(left != NULL && right != NULL && out != NULL, "%s", "fraction arguments must not be NULL");

  return b_fraction_add(left, right, FALSE, out);
}

BMathStatus blaze_fraction_difference_compute(const BFraction *left, const BFraction *right, BFraction *out) {
  NEXUS_PROGRAM_PRECONDITION(left != NULL && right != NULL && out != NULL, "%s", "fraction arguments must not be NULL");

  return b_fraction_add(left, right, TRUE, out);
}

BMathStatus blaze_fraction_product_compute(const BFraction *left, const BFraction *right, BFraction *out) {
  NEXUS_PROGRAM_PRECONDITION(left != NULL && right != NULL && out != NULL, "%s", "fraction arguments must not be NULL");

  return b_fraction_multiply((boolean)((left->numerator < 0) != (right->numerator < 0)), b_fraction_magnitude(left->numerator),
                             (uint64)left->denominator, b_fraction_magnitude(right->numerator), (uint64)right->denominator, out);
}

BMathStatus blaze_fraction_quotient_compute(const BFraction *left, const BFraction *right, BFraction *out) {
  NEXUS_PROGRAM_PRECONDITION(left != NULL && right != NULL && out != NULL, "%s", "fraction arguments must not be NULL");

  if (right->numerator == 0) {
    return BMS_INVALID_ARGUMENT;
  }

  return b_fraction_multiply((boolean)((left->numerator < 0) != (right->numerator < 0)), b_fraction_magnitude(left->numerator),
                             (uint64)left->denominator, (uint64)right->denominator, b_fraction_magnitude(right->numerator), out);
}

int32 blaze_fraction_value_compare(const BFraction *left, const BFraction *right) {
  BFractionWide first;
  BFractionWide second;

  NEXUS_PROGRAM_PRECONDITION(left != NULL && right != NULL, "%s", "fractions must not be NULL");

  first  = (BFractionWide)left->numerator * right->denominator;
  second = (BFractionWide)right->numerator * left->denominator;

  return (first > second) - (first < second);
}

BMathStatus blaze_fraction_value_store(const BFraction *value, BRational *out) {
  NEXUS_PROGRAM_PRECONDITION(value != NULL && out != NULL, "%s", "fraction arguments must not be NULL");

  /* Both storages are checked first, so a failure changes nothing. */
  if ((value->numerator != 0 && out->numerator.capacity < 1U) || out->denominator.capacity < 1U) {
    return BMS_LIMIT;
  }

  if (blaze_integer_int64_set(value->numerator, &out->numerator) != BMS_SUCCESS) {
    return BMS_LIMIT;
  }

  return blaze_integer_int64_set(value->denominator, &out->denominator);
}

BMathStatus blaze_fraction_value_load(const BRational *value, BFraction *out) {
  int64 numerator;
  int64 denominator;

  NEXUS_PROGRAM_PRECONDITION(value != NULL && out != NULL, "%s", "fraction arguments must not be NULL");

  if (blaze_integer_int64_get(&value->numerator, &numerator) != BMS_SUCCESS ||
      blaze_integer_int64_get(&value->denominator, &denominator) != BMS_SUCCESS || b_fraction_magnitude(numerator) > (uint64)INT64_MAX_VAL) {
    return BMS_LIMIT;
  }

  out->numerator   = numerator;
  out->denominator = denominator;

  return BMS_SUCCESS;
}
