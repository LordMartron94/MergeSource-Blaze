#include <nexus.h>

#include <blaze.h>

#include "../blaze_exact.h"
#include "./b_internal.h"

#define B_INTEGER_LIMB_BITS 64U

/* The largest power of ten in a limb, and its number of digits. */
#define B_INTEGER_DECIMAL_CHUNK  10000000000000000000ULL
#define B_INTEGER_DECIMAL_DIGITS 19U

/* Limbs of the largest finite real64. */
#define B_INTEGER_REAL64_LIMBS 18U

void blaze_integer_view_make(uint64 *limbs, size_t capacity, BInteger *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL && (limbs != NULL || capacity == 0), "%s", "integer storage must not be NULL");

  out->limbs    = limbs;
  out->capacity = capacity;
  out->count    = 0;
  out->negative = FALSE;
}

void blaze_integer_value_wrap(uint64 *limbs, size_t count, boolean negative, BInteger *out) {
  out->limbs    = limbs;
  out->capacity = count;
  out->count    = blaze_limbs_count_normalize(limbs, count);
  out->negative = (boolean)(out->count > 0 && negative);
}

BMathStatus blaze_integer_value_store(const uint64 *limbs, size_t count, boolean negative, BInteger *out) {
  count = blaze_limbs_count_normalize(limbs, count);

  if (count > out->capacity) {
    return BMS_LIMIT;
  }

  if (limbs != out->limbs && count > 0) {
    nexus_memory_bytes_copy(limbs, out->limbs, count * NEXUS_SIZEOF(uint64));
  }

  out->count    = count;
  out->negative = (boolean)(count > 0 && negative);

  return BMS_SUCCESS;
}

BMathStatus blaze_integer_uint64_set(uint64 value, BInteger *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "%s", "integer output must not be NULL");

  return blaze_integer_value_store(&value, 1U, FALSE, out);
}

BMathStatus blaze_integer_int64_set(int64 value, BInteger *out) {
  uint64 magnitude = value < 0 ? (uint64)0 - (uint64)value : (uint64)value;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "%s", "integer output must not be NULL");

  return blaze_integer_value_store(&magnitude, 1U, (boolean)(value < 0), out);
}

BMathStatus blaze_integer_int64_get(const BInteger *value, int64 *out) {
  uint64 magnitude;

  NEXUS_PROGRAM_PRECONDITION(value != NULL && out != NULL, "%s", "integer arguments must not be NULL");

  if (value->count > 1U) {
    return BMS_LIMIT;
  }

  magnitude = value->count == 1U ? value->limbs[0] : 0;

  if (magnitude > (uint64)0x7FFFFFFFFFFFFFFFULL + (value->negative ? 1U : 0U)) {
    return BMS_LIMIT;
  }

  *out = value->negative ? (int64)(-(int64)(magnitude - 1U) - 1) : (int64)magnitude;

  return BMS_SUCCESS;
}

size_t blaze_integer_bits_count(const BInteger *value) {
  NEXUS_PROGRAM_PRECONDITION(value != NULL, "%s", "integer must not be NULL");

  if (value->count == 0) {
    return 0;
  }

  return (value->count * B_INTEGER_LIMB_BITS) - nexus_bits_uint64_leading_zeros(value->limbs[value->count - 1U]);
}

BMathStatus blaze_integer_real64_get(const BInteger *value, real64 *out) {
  size_t bits;
  real64 magnitude;

  NEXUS_PROGRAM_PRECONDITION(value != NULL && out != NULL, "%s", "integer arguments must not be NULL");

  bits = blaze_integer_bits_count(value);

  if (bits <= B_INTEGER_LIMB_BITS) {
    magnitude = bits == 0 ? 0 : (real64)value->limbs[0];
  } else if (bits > 1024U) {
    magnitude = BLAZE_NUMERICS_INFINITY_F64;
  } else {
    /* The top 64 bits, with their lowest bit standing for everything below: the conversion then rounds correctly. */
    size_t drop  = bits - B_INTEGER_LIMB_BITS;
    size_t whole = drop / B_INTEGER_LIMB_BITS;
    uint32 part  = (uint32)(drop % B_INTEGER_LIMB_BITS);
    uint64 top   = value->limbs[whole] >> part;
    size_t index;

    if (part != 0) {
      top |= value->limbs[whole + 1U] << (B_INTEGER_LIMB_BITS - part);

      if ((value->limbs[whole] << (B_INTEGER_LIMB_BITS - part)) != 0) {
        top |= 1U;
      }
    }

    for (index = 0; index < whole; index++) {
      if (value->limbs[index] != 0) {
        top |= 1U;
        break;
      }
    }

    magnitude = blaze_numerics_ldexpf64((real64)top, (int32)drop);
  }

  *out = value->negative ? -magnitude : magnitude;

  return blaze_numerics_is_finitef64(magnitude) ? BMS_SUCCESS : BMS_NONFINITE;
}

BMathStatus blaze_integer_real64_set(real64 value, BInteger *out) {
  uint64 limbs[B_INTEGER_REAL64_LIMBS];
  uint64 mantissa;
  int32  exponent;
  size_t whole;
  uint32 part;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "%s", "integer output must not be NULL");

  if (!blaze_numerics_is_finitef64(value) || blaze_numerics_truncf64(value) != value) {
    return BMS_INVALID_ARGUMENT;
  }

  mantissa = (uint64)blaze_numerics_ldexpf64(blaze_numerics_fabsf64(blaze_numerics_frexpf64(value, &exponent)), 53);
  exponent -= 53;

  if (mantissa == 0) {
    return blaze_integer_value_store(&mantissa, 0, FALSE, out);
  }

  if (exponent < 0) {
    mantissa >>= (uint32)(-exponent);
    exponent = 0;
  }

  whole = (size_t)exponent / B_INTEGER_LIMB_BITS;
  part  = (uint32)exponent % B_INTEGER_LIMB_BITS;
  nexus_memory_bytes_clear(limbs, NEXUS_SIZEOF(limbs));
  limbs[whole] = mantissa << part;

  if (part != 0) {
    limbs[whole + 1U] = mantissa >> (B_INTEGER_LIMB_BITS - part);
  }

  return blaze_integer_value_store(limbs, B_INTEGER_REAL64_LIMBS, (boolean)(value < 0), out);
}

BMathStatus blaze_integer_value_copy(const BInteger *source, BInteger *out) {
  NEXUS_PROGRAM_PRECONDITION(source != NULL && out != NULL, "%s", "integer arguments must not be NULL");

  return blaze_integer_value_store(source->limbs, source->count, source->negative, out);
}

BMathStatus blaze_integer_value_negate(const BInteger *source, BInteger *out) {
  NEXUS_PROGRAM_PRECONDITION(source != NULL && out != NULL, "%s", "integer arguments must not be NULL");

  return blaze_integer_value_store(source->limbs, source->count, (boolean)!source->negative, out);
}

int32 blaze_integer_value_compare(const BInteger *left, const BInteger *right) {
  int32 order;

  NEXUS_PROGRAM_PRECONDITION(left != NULL && right != NULL, "%s", "integer arguments must not be NULL");

  if (left->negative != right->negative) {
    return left->negative ? -1 : 1;
  }

  order = blaze_limbs_magnitude_compare(left->limbs, left->count, right->limbs, right->count);

  return left->negative ? -order : order;
}

/* The limbs |larger| + |smaller| takes, without writing it. */
static size_t b_integer_sum_count_get(const BInteger *larger, const BInteger *smaller) {
  uint64 carry = 0;
  size_t index;

  for (index = 0; index < larger->count; index++) {
    uint64 first  = larger->limbs[index] + carry;
    uint64 second = first + (index < smaller->count ? smaller->limbs[index] : 0);

    carry = (uint64)(first < carry) + (uint64)(second < first);
  }

  return larger->count + (size_t)carry;
}

/* The limbs |larger| - |smaller| takes, without writing it. */
static size_t b_integer_difference_count_get(const BInteger *larger, const BInteger *smaller) {
  uint64 borrow = 0;
  size_t used   = 0;
  size_t index;

  for (index = 0; index < larger->count; index++) {
    uint64 value = larger->limbs[index];
    uint64 first = value - borrow;
    uint64 other = index < smaller->count ? smaller->limbs[index] : 0;

    borrow = (uint64)(value < borrow) + (uint64)(first < other);

    if (first != other) {
      used = index + 1U;
    }
  }

  return used;
}

/* left + right, the sign of right given apart so that subtraction shares this. */
static BMathStatus b_integer_signed_add(const BInteger *left, const BInteger *right, boolean right_negative, BInteger *out) {
  boolean left_negative = left->negative;
  boolean negative      = left_negative;
  size_t  count;

  if (blaze_limbs_magnitude_compare(left->limbs, left->count, right->limbs, right->count) < 0) {
    const BInteger *swap = left;

    left     = right;
    right    = swap;
    negative = right_negative;
  }

  count = left->count;

  if (left_negative == right_negative) {
    uint64 carry;

    if (count >= out->capacity && b_integer_sum_count_get(left, right) > out->capacity) {
      return BMS_LIMIT;
    }

    carry = blaze_limbs_sum_compute(left->limbs, count, right->limbs, right->count, out->limbs);

    if (carry != 0) {
      out->limbs[count] = carry;
      count++;
    }
  } else {
    if (count > out->capacity) {
      /* The difference may still fit; only the part that does is written. */
      size_t needed = b_integer_difference_count_get(left, right);
      uint64 borrow = 0;
      size_t index;

      if (needed > out->capacity) {
        return BMS_LIMIT;
      }

      for (index = 0; index < needed; index++) {
        uint64 value = left->limbs[index];
        uint64 first = value - borrow;
        uint64 other = index < right->count ? right->limbs[index] : 0;

        borrow            = (uint64)(value < borrow) + (uint64)(first < other);
        out->limbs[index] = first - other;
      }

      count = needed;
    } else {
      (void)blaze_limbs_difference_compute(left->limbs, count, right->limbs, right->count, out->limbs);
      count = blaze_limbs_count_normalize(out->limbs, count);
    }
  }

  out->count    = count;
  out->negative = (boolean)(count > 0 && negative);

  return BMS_SUCCESS;
}

BMathStatus blaze_integer_sum_compute(const BInteger *left, const BInteger *right, BInteger *out) {
  NEXUS_PROGRAM_PRECONDITION(left != NULL && right != NULL && out != NULL, "%s", "integer arguments must not be NULL");

  return b_integer_signed_add(left, right, right->negative, out);
}

BMathStatus blaze_integer_difference_compute(const BInteger *left, const BInteger *right, BInteger *out) {
  NEXUS_PROGRAM_PRECONDITION(left != NULL && right != NULL && out != NULL, "%s", "integer arguments must not be NULL");

  return b_integer_signed_add(left, right, (boolean)(right->count > 0 && !right->negative), out);
}

BMathStatus blaze_integer_product_compute(const BInteger *left, const BInteger *right, BInteger *out, uint64 *workspace, size_t workspace_count) {
  size_t count;

  NEXUS_PROGRAM_PRECONDITION(left != NULL && right != NULL && out != NULL && workspace != NULL, "%s", "integer arguments must not be NULL");

  if (left->count == 0 || right->count == 0) {
    out->count    = 0;
    out->negative = FALSE;

    return BMS_SUCCESS;
  }

  if (!blaze_exact_workspace_validate(left->count > right->count ? left->count : right->count, workspace_count)) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  count = left->count + right->count;
  blaze_limbs_product_compute(left->limbs, left->count, right->limbs, right->count, workspace, workspace + count);

  return blaze_integer_value_store(workspace, count, (boolean)(left->negative != right->negative), out);
}

BMathStatus blaze_integer_quotient_compute(const BInteger *dividend, const BInteger *divisor, BInteger *quotient, BInteger *remainder,
                                           uint64 *workspace, size_t workspace_count) {
  uint64 *digits;
  uint64 *rest;
  boolean quotient_negative;
  boolean remainder_negative;
  size_t  digit_count;
  size_t  rest_count;
  size_t  length;
  size_t  width;

  NEXUS_PROGRAM_PRECONDITION(dividend != NULL && divisor != NULL && workspace != NULL, "%s", "integer arguments must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(quotient == NULL || quotient != remainder, "%s", "quotient and remainder must differ");

  length = dividend->count;
  width  = divisor->count;

  if (width == 0) {
    return BMS_INVALID_ARGUMENT;
  }

  if (!blaze_exact_workspace_validate(length > width ? length : width, workspace_count)) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  if (blaze_limbs_magnitude_compare(dividend->limbs, length, divisor->limbs, width) < 0) {
    if (remainder != NULL && length > remainder->capacity) {
      return BMS_LIMIT;
    }

    /* The remainder first: the quotient may share the dividend's storage. */
    if (remainder != NULL) {
      (void)blaze_integer_value_store(dividend->limbs, length, dividend->negative, remainder);
    }

    if (quotient != NULL) {
      quotient->count    = 0;
      quotient->negative = FALSE;
    }

    return BMS_SUCCESS;
  }

  quotient_negative  = (boolean)(dividend->negative != divisor->negative);
  remainder_negative = dividend->negative;
  digits             = workspace;
  rest               = digits + (length - width + 1U);
  blaze_limbs_quotient_compute(dividend->limbs, length, divisor->limbs, width, digits, rest, rest + width);
  digit_count = blaze_limbs_count_normalize(digits, length - width + 1U);
  rest_count  = blaze_limbs_count_normalize(rest, width);

  if ((quotient != NULL && digit_count > quotient->capacity) || (remainder != NULL && rest_count > remainder->capacity)) {
    return BMS_LIMIT;
  }

  if (quotient != NULL) {
    (void)blaze_integer_value_store(digits, digit_count, quotient_negative, quotient);
  }

  if (remainder != NULL) {
    (void)blaze_integer_value_store(rest, rest_count, remainder_negative, remainder);
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_integer_bits_shift_left(const BInteger *value, size_t bits, BInteger *out) {
  size_t whole = bits / B_INTEGER_LIMB_BITS;
  uint32 part  = (uint32)(bits % B_INTEGER_LIMB_BITS);
  size_t count;
  size_t index;
  uint64 spill;

  NEXUS_PROGRAM_PRECONDITION(value != NULL && out != NULL, "%s", "integer arguments must not be NULL");

  count = value->count;

  if (count == 0) {
    return blaze_integer_value_store(value->limbs, 0, FALSE, out);
  }

  if (whole >= out->capacity || count > out->capacity - whole) {
    return BMS_LIMIT;
  }

  spill = part != 0 ? value->limbs[count - 1U] >> (B_INTEGER_LIMB_BITS - part) : 0;

  if (spill != 0 && count + whole >= out->capacity) {
    return BMS_LIMIT;
  }

  out->negative = value->negative;

  /* From the top down, so that the source may be the output. */
  for (index = count; index > 0; index--) {
    uint64 limb = value->limbs[index - 1U] << part;

    if (part != 0 && index > 1U) {
      limb |= value->limbs[index - 2U] >> (B_INTEGER_LIMB_BITS - part);
    }

    out->limbs[index - 1U + whole] = limb;
  }

  nexus_memory_bytes_clear(out->limbs, whole * NEXUS_SIZEOF(uint64));
  count += whole;

  if (spill != 0) {
    out->limbs[count] = spill;
    count++;
  }

  out->count = count;

  return BMS_SUCCESS;
}

BMathStatus blaze_integer_bits_shift_right(const BInteger *value, size_t bits, BInteger *out) {
  size_t whole = bits / B_INTEGER_LIMB_BITS;
  uint32 part  = (uint32)(bits % B_INTEGER_LIMB_BITS);
  size_t length;
  size_t count;
  size_t index;

  NEXUS_PROGRAM_PRECONDITION(value != NULL && out != NULL, "%s", "integer arguments must not be NULL");

  length = blaze_integer_bits_count(value);

  if (length <= bits) {
    out->count    = 0;
    out->negative = FALSE;

    return BMS_SUCCESS;
  }

  count = (length - bits + B_INTEGER_LIMB_BITS - 1U) / B_INTEGER_LIMB_BITS;

  if (count > out->capacity) {
    return BMS_LIMIT;
  }

  out->negative = value->negative;

  for (index = 0; index < count; index++) {
    uint64 limb = value->limbs[index + whole] >> part;

    if (part != 0 && index + whole + 1U < value->count) {
      limb |= value->limbs[index + whole + 1U] << (B_INTEGER_LIMB_BITS - part);
    }

    out->limbs[index] = limb;
  }

  out->count = count;

  return BMS_SUCCESS;
}

/* The value of one digit, or 16 for anything that is not one. */
static uint32 b_integer_digit_get(char letter) {
  if (letter >= '0' && letter <= '9') {
    return (uint32)(letter - '0');
  }

  if (letter >= 'a' && letter <= 'f') {
    return (uint32)(letter - 'a') + 10U;
  }

  if (letter >= 'A' && letter <= 'F') {
    return (uint32)(letter - 'A') + 10U;
  }

  return 16U;
}

BMathStatus blaze_integer_text_parse(const char *text, size_t length, uint32 base, BInteger *out) {
  boolean negative = FALSE;
  size_t  first    = 0;
  size_t  count    = 0;
  size_t  index;

  NEXUS_PROGRAM_PRECONDITION(text != NULL && out != NULL, "%s", "integer arguments must not be NULL");

  if (base != 10U && base != 16U) {
    return BMS_INVALID_ARGUMENT;
  }

  if (length > 0 && (text[0] == '-' || text[0] == '+')) {
    negative = (boolean)(text[0] == '-');
    first    = 1U;
  }

  if (first == length) {
    return BMS_INVALID_ARGUMENT;
  }

  for (index = first; index < length; index++) {
    if (b_integer_digit_get(text[index]) >= base) {
      return BMS_INVALID_ARGUMENT;
    }
  }

  while (first < length && text[first] == '0') {
    first++;
  }

  out->count    = 0;
  out->negative = FALSE;

  if (base == 16U) {
    size_t digits = length - first;

    count = (digits + 15U) / 16U;

    if (count > out->capacity) {
      return BMS_LIMIT;
    }

    if (count > 0) {
      nexus_memory_bytes_clear(out->limbs, count * NEXUS_SIZEOF(uint64));
    }

    for (index = 0; index < digits; index++) {
      out->limbs[index / 16U] |= (uint64)b_integer_digit_get(text[length - 1U - index]) << (4U * (index % 16U));
    }
  } else {
    /* A leading short chunk, then whole ones: value = value * 10^19 + chunk. */
    size_t at    = first;
    size_t width = (length - first) % B_INTEGER_DECIMAL_DIGITS;

    if (width == 0) {
      width = B_INTEGER_DECIMAL_DIGITS;
    }

    while (at < length) {
      uint64 chunk = 0;
      uint64 carry;

      for (index = 0; index < width; index++) {
        chunk = (chunk * 10U) + b_integer_digit_get(text[at + index]);
      }

      at += width;
      width = B_INTEGER_DECIMAL_DIGITS;
      carry = blaze_limbs_word_multiply(out->limbs, count, B_INTEGER_DECIMAL_CHUNK, out->limbs);
      carry += blaze_limbs_sum_compute(out->limbs, count, &chunk, count > 0 ? 1U : 0U, out->limbs);

      if (count == 0) {
        carry = chunk;
      }

      if (carry != 0) {
        if (count == out->capacity) {
          return BMS_LIMIT;
        }

        out->limbs[count] = carry;
        count++;
      }
    }
  }

  out->count    = count;
  out->negative = (boolean)(count > 0 && negative);

  return BMS_SUCCESS;
}

/* Write count hexadecimal or decimal digits of word so that the last is at end - 1. */
static void b_integer_word_write(uint64 word, uint32 base, size_t count, char *end) {
  static const char symbols[] = "0123456789abcdef";

  for (; count > 0; count--) {
    end--;
    *end = symbols[word % base];
    word /= base;
  }
}

static size_t b_integer_word_digits_count(uint64 word, uint32 base) {
  size_t count = 1U;

  for (word /= base; word > 0; word /= base) {
    count++;
  }

  return count;
}

BMathStatus blaze_integer_text_format(const BInteger *value, uint32 base, char *text, size_t capacity, size_t *length, uint64 *workspace,
                                      size_t workspace_count) {
  const uint64 *chunks;
  uint32        per_chunk = 16U;
  size_t        chunk_count;
  size_t        digits;
  size_t        sign;
  size_t        index;
  char         *end;

  NEXUS_PROGRAM_PRECONDITION(value != NULL && text != NULL && length != NULL && workspace != NULL, "%s", "integer arguments must not be NULL");

  if (base != 10U && base != 16U) {
    return BMS_INVALID_ARGUMENT;
  }

  if (!blaze_exact_workspace_validate(value->count, workspace_count)) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  chunks      = value->limbs;
  chunk_count = value->count;

  if (base == 10U && value->count > 0) {
    uint64 *work  = workspace;
    uint64 *found = workspace + value->count;
    size_t  rest  = value->count;

    nexus_memory_bytes_copy(value->limbs, work, rest * NEXUS_SIZEOF(uint64));

    for (chunk_count = 0; rest > 0; chunk_count++) {
      found[chunk_count] = blaze_limbs_word_divide(work, rest, B_INTEGER_DECIMAL_CHUNK, work);
      rest               = blaze_limbs_count_normalize(work, rest);
    }

    chunks    = found;
    per_chunk = B_INTEGER_DECIMAL_DIGITS;
  }

  digits = chunk_count == 0 ? 1U : ((chunk_count - 1U) * per_chunk) + b_integer_word_digits_count(chunks[chunk_count - 1U], base);
  sign   = value->negative ? 1U : 0U;

  if (digits + sign >= capacity) {
    return BMS_LIMIT;
  }

  end  = text + sign + digits;
  *end = '\0';

  if (value->negative) {
    text[0] = '-';
  }

  if (chunk_count == 0) {
    text[0] = '0';
  }

  for (index = 0; index < chunk_count; index++) {
    size_t width = index + 1U < chunk_count ? per_chunk : digits - (index * per_chunk);

    b_integer_word_write(chunks[index], base, width, end);
    end -= width;
  }

  *length = sign + digits;

  return BMS_SUCCESS;
}
