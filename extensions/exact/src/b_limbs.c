#include <nexus.h>

#include "./b_internal.h"

size_t blaze_limbs_count_normalize(const uint64 *limbs, size_t count) {
  while (count > 0 && limbs[count - 1U] == 0) {
    count--;
  }

  return count;
}

int32 blaze_limbs_magnitude_compare(const uint64 *left, size_t left_count, const uint64 *right, size_t right_count) {
  size_t index;

  if (left_count != right_count) {
    return left_count < right_count ? -1 : 1;
  }

  for (index = left_count; index > 0; index--) {
    if (left[index - 1U] != right[index - 1U]) {
      return left[index - 1U] < right[index - 1U] ? -1 : 1;
    }
  }

  return 0;
}

uint64 blaze_limbs_sum_compute(const uint64 *left, size_t left_count, const uint64 *right, size_t right_count, uint64 *out) {
  uint64 carry = 0;
  size_t index;

  for (index = 0; index < right_count; index++) {
    uint64 first  = left[index] + carry;
    uint64 second = first + right[index];

    carry      = (uint64)(first < carry) + (uint64)(second < first);
    out[index] = second;
  }

  for (; index < left_count; index++) {
    uint64 sum = left[index] + carry;

    carry      = (uint64)(sum < carry);
    out[index] = sum;
  }

  return carry;
}

uint64 blaze_limbs_difference_compute(const uint64 *left, size_t left_count, const uint64 *right, size_t right_count, uint64 *out) {
  uint64 borrow = 0;
  size_t index;

  for (index = 0; index < right_count; index++) {
    uint64 value = left[index];
    uint64 first = value - borrow;
    uint64 other = right[index];

    borrow     = (uint64)(value < borrow) + (uint64)(first < other);
    out[index] = first - other;
  }

  for (; index < left_count; index++) {
    uint64 value = left[index];

    out[index] = value - borrow;
    borrow     = (uint64)(value < borrow);
  }

  return borrow;
}

uint64 blaze_limbs_word_multiply(const uint64 *values, size_t count, uint64 word, uint64 *out) {
  uint64 carry = 0;
  size_t index;

  for (index = 0; index < count; index++) {
    uint64 high;
    uint64 low = nexus_uint128_word_multiply(values[index], word, &high);

    low += carry;
    high += (uint64)(low < carry);
    out[index] = low;
    carry      = high;
  }

  return carry;
}

uint64 blaze_limbs_word_add_multiply(const uint64 *values, size_t count, uint64 word, uint64 *out) {
  uint64 carry = 0;
  size_t index;

  for (index = 0; index < count; index++) {
    uint64 high;
    uint64 low = nexus_uint128_word_multiply(values[index], word, &high);

    low += carry;
    high += (uint64)(low < carry);
    low += out[index];
    high += (uint64)(low < out[index]);
    out[index] = low;
    carry      = high;
  }

  return carry;
}

uint64 blaze_limbs_word_subtract_multiply(const uint64 *values, size_t count, uint64 word, uint64 *out) {
  uint64 borrow = 0;
  size_t index;

  for (index = 0; index < count; index++) {
    uint64 high;
    uint64 low   = nexus_uint128_word_multiply(values[index], word, &high);
    uint64 value = out[index];

    low += borrow;
    high += (uint64)(low < borrow);
    high += (uint64)(value < low);
    out[index] = value - low;
    borrow     = high;
  }

  return borrow;
}

uint64 blaze_limbs_bits_shift_left(const uint64 *values, size_t count, uint32 bits, uint64 *out) {
  uint64 spill;
  size_t index;

  if (count == 0) {
    return 0;
  }

  if (bits == 0) {
    for (index = count; index > 0; index--) {
      out[index - 1U] = values[index - 1U];
    }

    return 0;
  }

  spill = values[count - 1U] >> (64U - bits);

  for (index = count - 1U; index > 0; index--) {
    out[index] = (values[index] << bits) | (values[index - 1U] >> (64U - bits));
  }

  out[0] = values[0] << bits;

  return spill;
}

void blaze_limbs_bits_shift_right(const uint64 *values, size_t count, uint32 bits, uint64 *out) {
  size_t index;

  if (count == 0) {
    return;
  }

  if (bits == 0) {
    for (index = 0; index < count; index++) {
      out[index] = values[index];
    }

    return;
  }

  for (index = 0; index + 1U < count; index++) {
    out[index] = (values[index] >> bits) | (values[index + 1U] << (64U - bits));
  }

  out[count - 1U] = values[count - 1U] >> bits;
}

/*
The quotient of remainder:limb by a divisor with its top bit set, from the precomputed
reciprocal floor((2^128 - 1) / divisor) - 2^64 (Moller and Granlund): two multiplications
in place of a hardware division.
*/
static uint64 b_limbs_reciprocal_divide(uint64 limb, uint64 divisor, uint64 reciprocal, uint64 *remainder) {
  uint64 high;
  uint64 low = nexus_uint128_word_multiply(reciprocal, *remainder, &high);
  uint64 rest;

  low += limb;
  high += *remainder + (uint64)(low < limb) + 1U;
  rest = limb - (high * divisor);

  if (rest > low) {
    high--;
    rest += divisor;
  }

  if (rest >= divisor) {
    high++;
    rest -= divisor;
  }

  *remainder = rest;

  return high;
}

uint64 blaze_limbs_word_divide(const uint64 *values, size_t count, uint64 divisor, uint64 *quotient) {
  uint64 remainder = 0;
  uint64 reciprocal;
  uint64 unused;
  uint64 scaled;
  uint32 shift;
  size_t index;

  if (count == 0) {
    return 0;
  }

  /* Dividend and divisor are shifted until the divisor's top bit is set; the remainder shifts back. */
  shift      = nexus_bits_uint64_leading_zeros(divisor);
  scaled     = divisor << shift;
  reciprocal = nexus_uint128_word_divide(~scaled, ~(uint64)0, scaled, &unused);

  if (shift != 0) {
    remainder = values[count - 1U] >> (64U - shift);
  }

  for (index = count; index > 0; index--) {
    uint64 limb = values[index - 1U] << shift;
    uint64 digit;

    if (shift != 0 && index > 1U) {
      limb |= values[index - 2U] >> (64U - shift);
    }

    digit = b_limbs_reciprocal_divide(limb, scaled, reciprocal, &remainder);

    if (quotient != NULL) {
      quotient[index - 1U] = digit;
    }
  }

  return remainder >> shift;
}

/* The schoolbook product, one row per limb of the shorter factor. */
static void b_limbs_row_multiply(const uint64 *left, size_t left_count, const uint64 *right, size_t right_count, uint64 *out) {
  size_t row;

  out[left_count] = blaze_limbs_word_multiply(left, left_count, right[0], out);

  for (row = 1; row < right_count; row++) {
    out[left_count + row] = blaze_limbs_word_add_multiply(left, left_count, right[row], out + row);
  }
}

/* A square from the products above the diagonal, doubled, plus the diagonal. */
static void b_limbs_row_square(const uint64 *values, size_t count, uint64 *out) {
  uint64 carry = 0;
  size_t index;

  out[0]                 = 0;
  out[(2U * count) - 1U] = 0;

  if (count > 1) {
    out[count] = blaze_limbs_word_multiply(values + 1, count - 1U, values[0], out + 1);

    for (index = 1; index + 1U < count; index++) {
      out[count + index] = blaze_limbs_word_add_multiply(values + index + 1U, count - index - 1U, values[index], out + (2U * index) + 1U);
    }

    (void)blaze_limbs_bits_shift_left(out, 2U * count, 1U, out);
  }

  for (index = 0; index < count; index++) {
    uint64 high;
    uint64 low   = nexus_uint128_word_multiply(values[index], values[index], &high);
    uint64 first = out[2U * index] + carry;
    uint64 over  = (uint64)(first < carry);

    first += low;
    over += (uint64)(first < low);
    out[2U * index] = first;

    first = out[(2U * index) + 1U] + over;
    carry = (uint64)(first < over);
    first += high;
    carry += (uint64)(first < high);
    out[(2U * index) + 1U] = first;
  }
}

/* |left - right| over count limbs, the right one padded with zeros; TRUE when left was smaller. */
static boolean b_limbs_gap_compute(const uint64 *left, size_t left_count, const uint64 *right, size_t right_count, uint64 *out) {
  size_t first  = blaze_limbs_count_normalize(left, left_count);
  size_t second = blaze_limbs_count_normalize(right, right_count);

  if (blaze_limbs_magnitude_compare(left, first, right, second) >= 0) {
    (void)blaze_limbs_difference_compute(left, left_count, right, second, out);
    return FALSE;
  }

  /* NOLINTNEXTLINE(readability-suspicious-call-argument): the larger one goes first. */
  (void)blaze_limbs_difference_compute(right, second, left, first, out);
  nexus_memory_bytes_clear(out + second, (left_count - second) * NEXUS_SIZEOF(uint64));

  return TRUE;
}

void blaze_limbs_product_compute(const uint64 *left, size_t left_count, const uint64 *right, size_t right_count, uint64 *out, uint64 *workspace) {
  uint64 *gap_left;
  uint64 *gap_right;
  uint64 *cross;
  uint64 *middle;
  uint64 *deeper;
  boolean square;
  boolean negative;
  size_t  half;
  size_t  left_high;
  size_t  right_high;
  uint64  carry;

  if (left_count < right_count) {
    const uint64 *swap  = left;
    size_t        count = left_count;

    left        = right;
    left_count  = right_count;
    right       = swap;
    right_count = count;
  }

  square = (boolean)(left == right && left_count == right_count);

  if (right_count < (square ? B_LIMBS_SQUARE_THRESHOLD : B_LIMBS_KARATSUBA_THRESHOLD)) {
    if (square) {
      b_limbs_row_square(left, left_count, out);
    } else {
      b_limbs_row_multiply(left, left_count, right, right_count, out);
    }

    return;
  }

  half = (left_count + 1U) / 2U;

  if (right_count <= half) {
    /* Very unequal factors: the long one in pieces as long as the short one. */
    size_t at;

    nexus_memory_bytes_clear(out, (left_count + right_count) * NEXUS_SIZEOF(uint64));

    for (at = 0; at < left_count; at += right_count) {
      size_t piece = left_count - at < right_count ? left_count - at : right_count;

      blaze_limbs_product_compute(left + at, piece, right, right_count, workspace, workspace + piece + right_count);
      (void)blaze_limbs_sum_compute(out + at, left_count + right_count - at, workspace, piece + right_count, out + at);
    }

    return;
  }

  /* Karatsuba: the middle term is low + high - (a0 - a1)(b0 - b1). */
  left_high  = left_count - half;
  right_high = right_count - half;
  gap_left   = workspace;
  gap_right  = gap_left + half;
  cross      = gap_right + half;
  middle     = cross + (2U * half);
  deeper     = middle + (2U * half) + 1U;

  negative = b_limbs_gap_compute(left, half, left + half, left_high, gap_left);

  if (square) {
    gap_right = gap_left;
    negative  = FALSE;
  } else {
    negative = (boolean)(negative != b_limbs_gap_compute(right, half, right + half, right_high, gap_right));
  }

  blaze_limbs_product_compute(gap_left, half, gap_right, half, cross, deeper);
  blaze_limbs_product_compute(left, half, square ? left : right, half, out, deeper);
  blaze_limbs_product_compute(left + half, left_high, square ? left + half : right + half, right_high, out + (2U * half), deeper);

  /* NOLINTNEXTLINE(readability-suspicious-call-argument): out is the first summand here. */
  middle[2U * half] = blaze_limbs_sum_compute(out, 2U * half, out + (2U * half), left_high + right_high, middle);

  if (negative) {
    middle[2U * half] += blaze_limbs_sum_compute(middle, 2U * half, cross, 2U * half, middle);
  } else {
    middle[2U * half] -= blaze_limbs_difference_compute(middle, 2U * half, cross, 2U * half, middle);
  }

  /* The top of middle may reach past the product only with zeros. */
  carry = blaze_limbs_count_normalize(middle, (2U * half) + 1U);
  (void)blaze_limbs_sum_compute(out + half, left_count + right_count - half, middle, (size_t)carry, out + half);
}

/*
Knuth's algorithm D. window has count + digits limbs and its limbs above the lowest digits are below
the divisor, whose top bit is set; count is at least 2. Writes digits quotient limbs, unless quotient
is NULL, and leaves the remainder in the lowest count limbs of window.
*/
static void b_limbs_schoolbook_divide(uint64 *window, const uint64 *divisor, size_t count, uint64 *quotient, size_t digits) {
  uint64 top    = divisor[count - 1U];
  uint64 second = divisor[count - 2U];
  size_t step;

  for (step = digits; step > 0; step--) {
    size_t  at    = step - 1U;
    uint64 *part  = window + at;
    uint64  upper = part[count];
    uint64  next  = part[count - 1U];
    uint64  digit;
    uint64  over;
    uint64  borrow;
    boolean refine = TRUE;

    if (upper >= top) {
      digit  = ~(uint64)0;
      over   = next + top;
      refine = (boolean)(over >= top);
    } else {
      digit = nexus_uint128_word_divide(upper, next, top, &over);
    }

    while (refine) {
      uint64 high;
      uint64 low = nexus_uint128_word_multiply(digit, second, &high);

      if (high < over || (high == over && low <= part[count - 2U])) {
        break;
      }

      digit--;
      over += top;
      refine = (boolean)(over >= top);
    }

    borrow = blaze_limbs_word_subtract_multiply(divisor, count, digit, part);

    if (part[count] < borrow) {
      part[count] -= borrow;
      digit--;
      part[count] += blaze_limbs_sum_compute(part, count, divisor, count, part);
    } else {
      part[count] -= borrow;
    }

    if (quotient != NULL) {
      quotient[at] = digit;
    }
  }
}

static void b_limbs_block_divide(uint64 *window, const uint64 *divisor, size_t count, uint64 *quotient, size_t digits, uint64 *workspace);

/*
b_limbs_block_divide for digits < count: the top 2 digits limbs are divided by the top digits limbs of
the divisor, and what the rest of the divisor owes is subtracted afterwards. The estimate is at most 2
too large. workspace: 9 count + 128 limbs.
*/
static void b_limbs_estimate_divide(uint64 *window, const uint64 *divisor, size_t count, uint64 *quotient, size_t digits, uint64 *workspace) {
  size_t        low   = count - digits;
  const uint64 *upper = divisor + low;
  uint64       *owed  = workspace;
  int32         top   = 0;
  size_t        index;

  if (blaze_limbs_magnitude_compare(window + count, digits, upper, digits) < 0) {
    b_limbs_block_divide(window + low, upper, digits, quotient, digits, workspace);
  } else {
    /* The top limbs equal the divisor's, so the quotient saturates. */
    for (index = 0; index < digits; index++) {
      quotient[index] = ~(uint64)0;
    }

    top = (int32)blaze_limbs_sum_compute(window + low, digits, upper, digits, window + low);
    nexus_memory_bytes_clear(window + count, digits * NEXUS_SIZEOF(uint64));
  }

  blaze_limbs_product_compute(quotient, digits, divisor, low, owed, workspace + count);
  top -= (int32)blaze_limbs_difference_compute(window, count, owed, count, window);

  while (top < 0) {
    for (index = 0; index < digits && quotient[index]-- == 0; index++) {
    }

    top += (int32)blaze_limbs_sum_compute(window, count, divisor, count, window);
  }

  window[count] = 0;
}

/*
As b_limbs_schoolbook_divide, for digits <= count and with a quotient, by halves where that lets the
fast product do the work (Burnikel and Ziegler). The limbs of window above count are left undefined.
workspace: 9 count + 128 limbs.
*/
static void b_limbs_block_divide(uint64 *window, const uint64 *divisor, size_t count, uint64 *quotient, size_t digits, uint64 *workspace) {
  if (digits < B_LIMBS_DIVIDE_THRESHOLD) {
    b_limbs_schoolbook_divide(window, divisor, count, quotient, digits);
  } else if (digits < count) {
    b_limbs_estimate_divide(window, divisor, count, quotient, digits, workspace);
  } else {
    size_t half = digits / 2U;

    b_limbs_block_divide(window + half, divisor, count, quotient + half, digits - half, workspace);
    b_limbs_block_divide(window, divisor, count, quotient, half, workspace);
  }
}

/*
The shared body of the quotient functions: the divisor is shifted until its top bit is set, the
dividend with it, and the quotient is found over blocks of as many limbs as the divisor has.
*/
static void b_limbs_normalized_divide(const uint64 *dividend, size_t dividend_count, const uint64 *divisor, size_t divisor_count, uint64 *quotient,
                                      uint64 *remainder, uint64 *workspace, boolean recursive) {
  uint64 *rest   = workspace;
  uint64 *scaled = workspace + dividend_count + 1U;
  size_t  digits = dividend_count - divisor_count + 1U;
  uint32  shift;

  if (divisor_count == 1U) {
    uint64 left = blaze_limbs_word_divide(dividend, dividend_count, divisor[0], quotient);

    if (remainder != NULL) {
      remainder[0] = left;
    }

    return;
  }

  /* With the divisor's top bit set each estimated digit is at most 2 too large. */
  shift = nexus_bits_uint64_leading_zeros(divisor[divisor_count - 1U]);
  (void)blaze_limbs_bits_shift_left(divisor, divisor_count, shift, scaled);
  rest[dividend_count] = blaze_limbs_bits_shift_left(dividend, dividend_count, shift, rest);

  if (recursive && divisor_count >= B_LIMBS_DIVIDE_THRESHOLD && digits >= B_LIMBS_DIVIDE_THRESHOLD) {
    /* The top block takes what does not fill a whole one. */
    size_t block = digits % divisor_count == 0 ? divisor_count : digits % divisor_count;
    size_t at    = digits;

    while (at > 0) {
      at -= block;
      b_limbs_block_divide(rest + at, scaled, divisor_count, quotient + at, block, scaled + divisor_count);
      block = divisor_count;
    }
  } else {
    b_limbs_schoolbook_divide(rest, scaled, divisor_count, quotient, digits);
  }

  if (remainder != NULL) {
    blaze_limbs_bits_shift_right(rest, divisor_count, shift, remainder);
  }
}

void blaze_limbs_quotient_compute(const uint64 *dividend, size_t dividend_count, const uint64 *divisor, size_t divisor_count, uint64 *quotient,
                                  uint64 *remainder, uint64 *workspace) {
  b_limbs_normalized_divide(dividend, dividend_count, divisor, divisor_count, quotient, remainder, workspace, FALSE);
}

void blaze_limbs_quotient_large(const uint64 *dividend, size_t dividend_count, const uint64 *divisor, size_t divisor_count, uint64 *quotient,
                                uint64 *remainder, uint64 *workspace) {
  b_limbs_normalized_divide(dividend, dividend_count, divisor, divisor_count, quotient, remainder, workspace, TRUE);
}
