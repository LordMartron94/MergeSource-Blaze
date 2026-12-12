#include <nexus.h>

#include <blaze.h>

#include "../blaze_exact.h"
#include "./b_internal.h"

#define B_NUMBER_LIMB_BITS 64U

/* The leading bits Lehmer's step works on; two below a limb, so its sums stay inside int64. */
#define B_NUMBER_LEADING_SHIFT 2U

/* Small primes tried before Miller-Rabin, and the square of the next one. */
#define B_NUMBER_SMALL_PRIMES_SQUARE 66049U
#define B_NUMBER_SMALL_PRIMES_COUNT  54U

/* Entries of the largest sliding window table. */
#define B_NUMBER_WINDOW_ENTRIES 16U

/* -------------------------------------------------------------------------- */
/* EUCLID                                                                     */
/* -------------------------------------------------------------------------- */

/*
Euclid's algorithm in progress. larger >= smaller after the first step. When
cofactors are wanted, larger = first * a and smaller = second * a modulo b,
the signs being (-1)^steps and its opposite.
*/
typedef struct BNumberEuclid {
  uint64 *larger;
  uint64 *smaller;
  uint64 *larger_spare;
  uint64 *smaller_spare;
  uint64 *first;
  uint64 *second;
  uint64 *first_spare;
  uint64 *second_spare;
  uint64 *quotient;
  uint64 *scratch;
  size_t  larger_count;
  size_t  smaller_count;
  size_t  first_count;
  size_t  second_count;
  size_t  steps;
  boolean tracked;
} BNumberEuclid;

/* A two by two step of Euclid's algorithm with word entries. */
typedef struct BNumberMatrix {
  int64  entries[4];
  uint32 steps;
} BNumberMatrix;

static void b_number_swap(uint64 **left, uint64 **right) {
  uint64 *held = *left;

  *left  = *right;
  *right = held;
}

/* The 64 bits of values ending shift bits below the top of limb count - 1. */
static uint64 b_number_leading_get(const uint64 *values, size_t value_count, size_t count, uint32 shift) {
  uint64 high = value_count >= count ? values[count - 1U] : 0;
  uint64 low  = value_count >= count - 1U ? values[count - 2U] : 0;

  return shift == 0 ? high : (high << shift) | (low >> (B_NUMBER_LIMB_BITS - shift));
}

/*
Knuth's algorithm L: run Euclid on the leading bits for as long as the quotients
provably equal those of the full numbers.
*/
static void b_number_leading_run(uint64 larger_leading, uint64 smaller_leading, BNumberMatrix *matrix) {
  int64  upper = (int64)(larger_leading >> B_NUMBER_LEADING_SHIFT);
  int64  lower = (int64)(smaller_leading >> B_NUMBER_LEADING_SHIFT);
  int64 *held  = matrix->entries;

  held[0]       = 1;
  held[1]       = 0;
  held[2]       = 0;
  held[3]       = 1;
  matrix->steps = 0;

  while (lower + held[2] != 0 && lower + held[3] != 0) {
    int64 quotient = (upper + held[0]) / (lower + held[2]);
    int64 next;

    if (quotient != (upper + held[1]) / (lower + held[3])) {
      break;
    }

    next    = held[0] - (quotient * held[2]);
    held[0] = held[2];
    held[2] = next;
    next    = held[1] - (quotient * held[3]);
    held[1] = held[3];
    held[3] = next;
    next    = upper - (quotient * lower);
    upper   = lower;
    lower   = next;
    matrix->steps++;
  }
}

static uint64 b_number_magnitude_get(int64 value) {
  return value < 0 ? (uint64)0 - (uint64)value : (uint64)value;
}

/* out = plus * plus_word - minus * minus_word over count limbs each; the result is known to fit them. */
static void b_number_difference_combine(const uint64 *plus, uint64 plus_word, const uint64 *minus, uint64 minus_word, size_t count, uint64 *out) {
  uint64 top = blaze_limbs_word_multiply(plus, count, plus_word, out);

  top -= blaze_limbs_word_subtract_multiply(minus, count, minus_word, out);
  (void)top;
}

/* Apply a matrix to the two remainders and, when tracked, to the cofactors. */
static void b_number_matrix_apply(BNumberEuclid *euclid, const BNumberMatrix *matrix) {
  const int64 *entries      = matrix->entries;
  uint64       top_left     = b_number_magnitude_get(entries[0]);
  uint64       top_right    = b_number_magnitude_get(entries[1]);
  uint64       bottom_left  = b_number_magnitude_get(entries[2]);
  uint64       bottom_right = b_number_magnitude_get(entries[3]);
  size_t       count        = euclid->larger_count;

  nexus_memory_bytes_clear(euclid->smaller + euclid->smaller_count, (count - euclid->smaller_count) * NEXUS_SIZEOF(uint64));

  /* The signs of the matrix alternate with the number of steps. */
  if (matrix->steps % 2U == 0) {
    b_number_difference_combine(euclid->larger, top_left, euclid->smaller, top_right, count, euclid->larger_spare);
    b_number_difference_combine(euclid->smaller, bottom_right, euclid->larger, bottom_left, count, euclid->smaller_spare);
  } else {
    b_number_difference_combine(euclid->smaller, top_right, euclid->larger, top_left, count, euclid->larger_spare);
    b_number_difference_combine(euclid->larger, bottom_left, euclid->smaller, bottom_right, count, euclid->smaller_spare);
  }

  b_number_swap(&euclid->larger, &euclid->larger_spare);
  b_number_swap(&euclid->smaller, &euclid->smaller_spare);
  euclid->larger_count  = blaze_limbs_count_normalize(euclid->larger, count);
  euclid->smaller_count = blaze_limbs_count_normalize(euclid->smaller, count);
  euclid->steps += matrix->steps;

  if (euclid->tracked) {
    size_t width = euclid->first_count > euclid->second_count ? euclid->first_count : euclid->second_count;

    nexus_memory_bytes_clear(euclid->first + euclid->first_count, (width - euclid->first_count) * NEXUS_SIZEOF(uint64));
    nexus_memory_bytes_clear(euclid->second + euclid->second_count, (width - euclid->second_count) * NEXUS_SIZEOF(uint64));

    /* The cofactors alternate in sign as the entries do, so their magnitudes add. */
    euclid->first_spare[width] = blaze_limbs_word_multiply(euclid->first, width, top_left, euclid->first_spare);
    euclid->first_spare[width] += blaze_limbs_word_add_multiply(euclid->second, width, top_right, euclid->first_spare);
    euclid->second_spare[width] = blaze_limbs_word_multiply(euclid->first, width, bottom_left, euclid->second_spare);
    euclid->second_spare[width] += blaze_limbs_word_add_multiply(euclid->second, width, bottom_right, euclid->second_spare);

    b_number_swap(&euclid->first, &euclid->first_spare);
    b_number_swap(&euclid->second, &euclid->second_spare);
    euclid->first_count  = blaze_limbs_count_normalize(euclid->first, width + 1U);
    euclid->second_count = blaze_limbs_count_normalize(euclid->second, width + 1U);
  }
}

/* One ordinary step: (larger, smaller) becomes (smaller, larger mod smaller). */
static void b_number_division_step(BNumberEuclid *euclid) {
  size_t length = euclid->larger_count;
  size_t width  = euclid->smaller_count;
  size_t digits = 0;

  if (length >= width) {
    blaze_limbs_quotient_compute(euclid->larger, length, euclid->smaller, width, euclid->quotient, euclid->larger_spare, euclid->scratch);
    digits = blaze_limbs_count_normalize(euclid->quotient, length - width + 1U);
  } else {
    nexus_memory_bytes_copy(euclid->larger, euclid->larger_spare, length * NEXUS_SIZEOF(uint64));
  }

  b_number_swap(&euclid->larger, &euclid->smaller);
  b_number_swap(&euclid->smaller, &euclid->larger_spare);
  euclid->larger_count  = width;
  euclid->smaller_count = blaze_limbs_count_normalize(euclid->smaller, length >= width ? width : length);
  euclid->steps++;

  if (euclid->tracked) {
    /* (first, second) becomes (second, first + quotient * second). */
    size_t count = 0;

    if (digits > 0 && euclid->second_count > 0) {
      count = digits + euclid->second_count;
      blaze_limbs_product_compute(euclid->quotient, digits, euclid->second, euclid->second_count, euclid->second_spare, euclid->scratch);
      count = blaze_limbs_count_normalize(euclid->second_spare, count);
    }

    if (count >= euclid->first_count) {
      uint64 carry = blaze_limbs_sum_compute(euclid->second_spare, count, euclid->first, euclid->first_count, euclid->second_spare);

      euclid->second_spare[count] = carry;
    } else {
      uint64 carry = blaze_limbs_sum_compute(euclid->first, euclid->first_count, euclid->second_spare, count, euclid->second_spare);

      count                       = euclid->first_count;
      euclid->second_spare[count] = carry;
    }

    b_number_swap(&euclid->first, &euclid->second);
    b_number_swap(&euclid->second, &euclid->second_spare);
    euclid->first_count  = euclid->second_count;
    euclid->second_count = blaze_limbs_count_normalize(euclid->second, count + 1U);
  }
}

/* Words only, without cofactors. */
static void b_number_word_finish(BNumberEuclid *euclid) {
  uint64 larger  = euclid->larger[0];
  uint64 smaller = euclid->smaller[0];

  while (smaller != 0) {
    uint64 rest = larger % smaller;

    larger  = smaller;
    smaller = rest;
  }

  euclid->larger[0]     = larger;
  euclid->smaller_count = 0;
}

static void b_number_euclid_run(BNumberEuclid *euclid) {
  while (euclid->smaller_count > 0) {
    boolean ordered = (boolean)(blaze_limbs_magnitude_compare(euclid->larger, euclid->larger_count, euclid->smaller, euclid->smaller_count) >= 0);

    if (ordered && !euclid->tracked && euclid->larger_count == 1U) {
      b_number_word_finish(euclid);
      return;
    }

    if (ordered && euclid->smaller_count >= 2U) {
      size_t        count = euclid->larger_count;
      uint32        shift = nexus_bits_uint64_leading_zeros(euclid->larger[count - 1U]);
      BNumberMatrix matrix;

      b_number_leading_run(b_number_leading_get(euclid->larger, count, count, shift),
                           b_number_leading_get(euclid->smaller, euclid->smaller_count, count, shift), &matrix);

      if (matrix.entries[1] != 0) {
        b_number_matrix_apply(euclid, &matrix);
        continue;
      }
    }

    b_number_division_step(euclid);
  }
}

/*
Lay Euclid out in the workspace: ten arrays of the longer input's limbs (plus
two) and 9 times that of scratch. Returns the scratch, free again after the run:
the results stay in the arrays before it.
*/
static uint64 *b_number_euclid_prepare(BNumberEuclid *euclid, const uint64 *left, size_t left_count, const uint64 *right, size_t right_count,
                                       boolean tracked, uint64 *workspace) {
  size_t width = (left_count > right_count ? left_count : right_count) + 2U;

  euclid->larger        = workspace;
  euclid->smaller       = euclid->larger + width;
  euclid->larger_spare  = euclid->smaller + width;
  euclid->smaller_spare = euclid->larger_spare + width;
  euclid->quotient      = euclid->smaller_spare + width;
  euclid->first         = euclid->quotient + width;
  euclid->second        = euclid->first + width;
  euclid->first_spare   = euclid->second + width;
  euclid->second_spare  = euclid->first_spare + width;
  euclid->scratch       = euclid->second_spare + width;

  if (left_count > 0) {
    nexus_memory_bytes_copy(left, euclid->larger, left_count * NEXUS_SIZEOF(uint64));
  }

  if (right_count > 0) {
    nexus_memory_bytes_copy(right, euclid->smaller, right_count * NEXUS_SIZEOF(uint64));
  }

  euclid->larger_count  = left_count;
  euclid->smaller_count = right_count;
  euclid->steps         = 0;
  euclid->tracked       = tracked;
  euclid->first[0]      = 1U;
  euclid->first_count   = 1U;
  euclid->second_count  = 0;

  return euclid->scratch;
}

size_t blaze_number_magnitude_reduce(const uint64 *left, size_t left_count, const uint64 *right, size_t right_count, uint64 *out, uint64 *workspace) {
  BNumberEuclid euclid;

  (void)b_number_euclid_prepare(&euclid, left, left_count, right, right_count, FALSE, workspace);
  b_number_euclid_run(&euclid);

  if (euclid.larger_count > 0) {
    nexus_memory_bytes_copy(euclid.larger, out, euclid.larger_count * NEXUS_SIZEOF(uint64));
  }

  return euclid.larger_count;
}

BMathStatus blaze_number_divisor_compute(const BInteger *left, const BInteger *right, BInteger *out, uint64 *workspace, size_t workspace_count) {
  BNumberEuclid euclid;

  NEXUS_PROGRAM_PRECONDITION(left != NULL && right != NULL && out != NULL && workspace != NULL, "%s", "number arguments must not be NULL");

  if (!blaze_exact_workspace_validate(left->count > right->count ? left->count : right->count, workspace_count)) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  (void)b_number_euclid_prepare(&euclid, left->limbs, left->count, right->limbs, right->count, FALSE, workspace);
  b_number_euclid_run(&euclid);

  return blaze_integer_value_store(euclid.larger, euclid.larger_count, FALSE, out);
}

BMathStatus blaze_number_bezout_compute(const BInteger *left, const BInteger *right, BInteger *divisor, BInteger *left_factor, BInteger *right_factor,
                                        uint64 *workspace, size_t workspace_count) {
  BNumberEuclid euclid;
  uint64       *found;
  uint64       *factor;
  uint64       *other = NULL;
  boolean       factor_negative;
  boolean       other_negative = FALSE;
  size_t        longest;
  size_t        common;
  size_t        factor_count;
  size_t        other_count = 0;

  NEXUS_PROGRAM_PRECONDITION(left != NULL && right != NULL && divisor != NULL && left_factor != NULL && right_factor != NULL && workspace != NULL,
                             "%s", "number arguments must not be NULL");

  longest = left->count > right->count ? left->count : right->count;

  if (!blaze_exact_workspace_validate(longest, workspace_count)) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  found = b_number_euclid_prepare(&euclid, left->limbs, left->count, right->limbs, right->count, TRUE, workspace);
  b_number_euclid_run(&euclid);
  common          = euclid.larger_count;
  factor          = euclid.first;
  factor_count    = common == 0 ? 0 : euclid.first_count;
  factor_negative = (boolean)((euclid.steps % 2U != 0) != (left->negative != FALSE));

  /* right_factor = (divisor - left * left_factor) / right, which divides exactly. */
  if (right->count > 0) {
    uint64 *wide        = found;
    uint64 *digits      = wide + (2U * longest) + 8U;
    uint64 *deeper      = digits + (2U * longest) + 8U;
    size_t  wide_count  = 0;
    boolean wide_is_sum = FALSE;

    if (factor_count > 0 && left->count > 0) {
      wide_count = left->count + factor_count;
      blaze_limbs_product_compute(left->limbs, left->count, factor, factor_count, wide, deeper);
      wide_count = blaze_limbs_count_normalize(wide, wide_count);
    }

    /* left * left_factor has the sign of the two; subtracting it from the divisor either adds or subtracts. */
    if (wide_count > 0 && (boolean)(left->negative != factor_negative)) {
      wide_is_sum = TRUE;
    }

    if (wide_is_sum) {
      uint64 carry = wide_count >= common ? blaze_limbs_sum_compute(wide, wide_count, euclid.larger, common, wide)
                                          : blaze_limbs_sum_compute(euclid.larger, common, wide, wide_count, wide);

      wide_count       = wide_count >= common ? wide_count : common;
      wide[wide_count] = carry;
      wide_count       = blaze_limbs_count_normalize(wide, wide_count + 1U);
      other_negative   = FALSE;
    } else if (blaze_limbs_magnitude_compare(wide, wide_count, euclid.larger, common) > 0) {
      (void)blaze_limbs_difference_compute(wide, wide_count, euclid.larger, common, wide);
      wide_count     = blaze_limbs_count_normalize(wide, wide_count);
      other_negative = TRUE;
    } else {
      (void)blaze_limbs_difference_compute(euclid.larger, common, wide, wide_count, wide);
      wide_count     = blaze_limbs_count_normalize(wide, common);
      other_negative = FALSE;
    }

    if (wide_count >= right->count) {
      blaze_limbs_quotient_compute(wide, wide_count, right->limbs, right->count, digits, NULL, deeper);
      other       = digits;
      other_count = blaze_limbs_count_normalize(digits, wide_count - right->count + 1U);
    }

    other_negative = (boolean)(other_negative != right->negative);
  }

  if (common > divisor->capacity || factor_count > left_factor->capacity || other_count > right_factor->capacity) {
    return BMS_LIMIT;
  }

  (void)blaze_integer_value_store(euclid.larger, common, FALSE, divisor);
  (void)blaze_integer_value_store(factor, factor_count, factor_negative, left_factor);
  (void)blaze_integer_value_store(other, other_count, other_negative, right_factor);

  return BMS_SUCCESS;
}

/* -------------------------------------------------------------------------- */
/* MODULAR ARITHMETIC                                                         */
/* -------------------------------------------------------------------------- */

/* A modulus and the storage multiplying under it needs. */
typedef struct BNumberModulus {
  const uint64 *limbs;
  size_t        count;
  uint64        inverse; /* -1 / limbs[0] modulo 2^64, for an odd modulus */
  uint64       *wide;    /* 2 count + 1 */
  uint64       *scratch; /* 16 count + 128 */
} BNumberModulus;

/* out = values mod modulus over count limbs; values may be shorter than the modulus. */
static void b_number_residue_compute(const BNumberModulus *modulus, const uint64 *values, size_t value_count, uint64 *out) {
  if (value_count >= modulus->count) {
    blaze_limbs_quotient_compute(values, value_count, modulus->limbs, modulus->count, NULL, out, modulus->scratch);
    return;
  }

  nexus_memory_bytes_clear(out, modulus->count * NEXUS_SIZEOF(uint64));

  if (value_count > 0) {
    nexus_memory_bytes_copy(values, out, value_count * NEXUS_SIZEOF(uint64));
  }
}

/* left * right / 2^(64 count) modulo an odd modulus (Montgomery). */
static void b_number_montgomery_multiply(const BNumberModulus *modulus, const uint64 *left, const uint64 *right, uint64 *out) {
  size_t  count = modulus->count;
  uint64 *wide  = modulus->wide;
  uint64  extra = 0;
  uint64 *high;
  size_t  index;

  blaze_limbs_product_compute(left, count, right, count, wide, modulus->scratch);

  /* Each round clears one low limb by adding a multiple of the modulus. */
  for (index = 0; index < count; index++) {
    uint64 factor = wide[index] * modulus->inverse;
    uint64 carry  = blaze_limbs_word_add_multiply(modulus->limbs, count, factor, wide + index);
    uint64 first  = wide[index + count] + carry;
    uint64 second = first + extra;

    extra               = (uint64)(first < carry) + (uint64)(second < first);
    wide[index + count] = second;
  }

  high = wide + count;

  if (extra != 0 || blaze_limbs_magnitude_compare(high, count, modulus->limbs, count) >= 0) {
    (void)blaze_limbs_difference_compute(high, count, modulus->limbs, count, out);
  } else {
    nexus_memory_bytes_copy(high, out, count * NEXUS_SIZEOF(uint64));
  }
}

/* -1 / word modulo 2^64 for an odd word, by Newton's iteration. */
static uint64 b_number_inverse_get(uint64 word) {
  uint64 inverse = word;
  uint32 round;

  for (round = 0; round < 5U; round++) {
    inverse *= 2U - (word * inverse);
  }

  return (uint64)0 - inverse;
}

/* The Montgomery form of a residue: residue * 2^(64 count) mod modulus. scratch_wide: 2 count limbs. */
static void b_number_montgomery_enter(const BNumberModulus *modulus, const uint64 *residue, uint64 *scratch_wide, uint64 *out) {
  nexus_memory_bytes_clear(scratch_wide, modulus->count * NEXUS_SIZEOF(uint64));
  nexus_memory_bytes_copy(residue, scratch_wide + modulus->count, modulus->count * NEXUS_SIZEOF(uint64));
  blaze_limbs_quotient_compute(scratch_wide, 2U * modulus->count, modulus->limbs, modulus->count, NULL, out, modulus->scratch);
}

static uint32 b_number_bit_get(const uint64 *values, size_t index) {
  return (uint32)((values[index / B_NUMBER_LIMB_BITS] >> (index % B_NUMBER_LIMB_BITS)) & 1U);
}

/* Window bits for an exponent of this many: wider tables pay off only on longer ones. */
static size_t b_number_window_get(size_t bits) {
  if (bits > 512U) {
    return 5U;
  }

  if (bits > 128U) {
    return 4U;
  }

  return bits > 24U ? 3U : 1U;
}

/*
out = base^exponent in Montgomery form, by sliding windows. base and one are in
Montgomery form; table holds B_NUMBER_WINDOW_ENTRIES residues.
*/
static void b_number_montgomery_raise(const BNumberModulus *modulus, const uint64 *base, const uint64 *one, const uint64 *exponent,
                                      size_t exponent_count, uint64 *table, uint64 *out) {
  size_t count   = modulus->count;
  size_t bits    = exponent_count == 0 ? 0 : (exponent_count * B_NUMBER_LIMB_BITS) - nexus_bits_uint64_leading_zeros(exponent[exponent_count - 1U]);
  size_t window  = b_number_window_get(bits);
  size_t entries = (size_t)1U << (window - 1U);
  size_t index;
  size_t at;

  /* The odd powers base^1, base^3, ...; the square waits in out meanwhile. */
  nexus_memory_bytes_copy(base, table, count * NEXUS_SIZEOF(uint64));

  if (entries > 1U) {
    b_number_montgomery_multiply(modulus, base, base, out);

    for (index = 1; index < entries; index++) {
      b_number_montgomery_multiply(modulus, table + ((index - 1U) * count), out, table + (index * count));
    }
  }

  nexus_memory_bytes_copy(one, out, count * NEXUS_SIZEOF(uint64));

  for (at = bits; at > 0;) {
    size_t low;
    size_t value = 0;

    if (b_number_bit_get(exponent, at - 1U) == 0) {
      b_number_montgomery_multiply(modulus, out, out, out);
      at--;
      continue;
    }

    /* The longest window ending in a one bit. */
    low = at > window ? at - window : 0;

    while (b_number_bit_get(exponent, low) == 0) {
      low++;
    }

    for (index = at; index > low; index--) {
      b_number_montgomery_multiply(modulus, out, out, out);
      value = (value << 1U) | b_number_bit_get(exponent, index - 1U);
    }

    b_number_montgomery_multiply(modulus, out, table + ((value >> 1U) * count), out);
    at = low;
  }
}

BMathStatus blaze_number_modular_power_compute(const BInteger *base, const BInteger *exponent, const BInteger *modulus, BInteger *out,
                                               uint64 *workspace, size_t workspace_count) {
  BNumberModulus context;
  uint64        *residue;
  uint64        *result;
  size_t         count;
  size_t         index;

  NEXUS_PROGRAM_PRECONDITION(base != NULL && exponent != NULL && modulus != NULL && out != NULL && workspace != NULL, "%s",
                             "number arguments must not be NULL");

  count = modulus->count;

  if (count == 0 || modulus->negative || exponent->negative) {
    return BMS_INVALID_ARGUMENT;
  }

  if (!blaze_exact_workspace_validate(base->count > count ? base->count : count, workspace_count)) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  if (count == 1U && modulus->limbs[0] == 1U) {
    out->count    = 0;
    out->negative = FALSE;

    return BMS_SUCCESS;
  }

  residue         = workspace;
  result          = residue + count;
  context.limbs   = modulus->limbs;
  context.count   = count;
  context.wide    = result + count;
  context.scratch = context.wide + (2U * count) + 1U;
  context.inverse = 0;
  /* A base longer than the modulus divides here before anything else lives past the scratch. */
  b_number_residue_compute(&context, base->limbs, base->count, residue);

  if (base->negative && blaze_limbs_count_normalize(residue, count) != 0) {
    (void)blaze_limbs_difference_compute(modulus->limbs, count, residue, count, residue);
  }

  if ((modulus->limbs[0] & 1U) != 0) {
    uint64 *one   = context.scratch + (16U * count) + 128U;
    uint64 *form  = one + count;
    uint64 *table = form + count;
    uint64 *wide  = table + (B_NUMBER_WINDOW_ENTRIES * count);

    context.inverse = b_number_inverse_get(modulus->limbs[0]);
    nexus_memory_bytes_clear(form, count * NEXUS_SIZEOF(uint64));
    form[0] = 1U;
    b_number_montgomery_enter(&context, form, wide, one);
    b_number_montgomery_enter(&context, residue, wide, form);
    b_number_montgomery_raise(&context, form, one, exponent->limbs, exponent->count, table, result);

    /* Multiplying by plain 1 leaves Montgomery form. */
    nexus_memory_bytes_clear(form, count * NEXUS_SIZEOF(uint64));
    form[0] = 1U;
    b_number_montgomery_multiply(&context, result, form, result);
  } else {
    size_t bits = blaze_integer_bits_count(exponent);

    nexus_memory_bytes_clear(result, count * NEXUS_SIZEOF(uint64));
    result[0] = 1U;

    for (index = bits; index > 0; index--) {
      blaze_limbs_product_compute(result, count, result, count, context.wide, context.scratch);
      blaze_limbs_quotient_compute(context.wide, 2U * count, context.limbs, count, NULL, result, context.scratch);

      if (b_number_bit_get(exponent->limbs, index - 1U) != 0) {
        blaze_limbs_product_compute(result, count, residue, count, context.wide, context.scratch);
        blaze_limbs_quotient_compute(context.wide, 2U * count, context.limbs, count, NULL, result, context.scratch);
      }
    }
  }

  return blaze_integer_value_store(result, count, FALSE, out);
}

BMathStatus blaze_number_modular_inverse_compute(const BInteger *value, const BInteger *modulus, BInteger *out, uint64 *workspace,
                                                 size_t workspace_count) {
  BNumberEuclid  euclid;
  BNumberModulus context;
  uint64        *residue;
  size_t         count;
  size_t         longest;
  size_t         used;

  NEXUS_PROGRAM_PRECONDITION(value != NULL && modulus != NULL && out != NULL && workspace != NULL, "%s", "number arguments must not be NULL");

  count = modulus->count;

  if (count == 0 || modulus->negative) {
    return BMS_INVALID_ARGUMENT;
  }

  longest = value->count > count ? value->count : count;

  if (!blaze_exact_workspace_validate(longest, workspace_count)) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  if (count == 1U && modulus->limbs[0] == 1U) {
    out->count    = 0;
    out->negative = FALSE;

    return BMS_SUCCESS;
  }

  residue         = workspace;
  context.limbs   = modulus->limbs;
  context.count   = count;
  context.scratch = residue + count;
  b_number_residue_compute(&context, value->limbs, value->count, residue);

  if (value->negative && blaze_limbs_count_normalize(residue, count) != 0) {
    (void)blaze_limbs_difference_compute(modulus->limbs, count, residue, count, residue);
  }

  used = blaze_limbs_count_normalize(residue, count);
  (void)b_number_euclid_prepare(&euclid, residue, used, modulus->limbs, count, TRUE, context.scratch);
  b_number_euclid_run(&euclid);

  if (euclid.larger_count != 1U || euclid.larger[0] != 1U) {
    return BMS_SINGULAR;
  }

  /* The cofactor is negative after an odd number of steps: add the modulus. */
  if (euclid.steps % 2U != 0 && euclid.first_count > 0) {
    nexus_memory_bytes_clear(euclid.first + euclid.first_count, (count - euclid.first_count) * NEXUS_SIZEOF(uint64));
    (void)blaze_limbs_difference_compute(modulus->limbs, count, euclid.first, count, euclid.first);
    euclid.first_count = blaze_limbs_count_normalize(euclid.first, count);
  }

  return blaze_integer_value_store(euclid.first, euclid.first_count, FALSE, out);
}

/* -------------------------------------------------------------------------- */
/* POWERS AND ROOTS                                                           */
/* -------------------------------------------------------------------------- */

BMathStatus blaze_number_power_compute(const BInteger *base, uint64 exponent, BInteger *out, uint64 *workspace, size_t workspace_count) {
  boolean negative;
  uint64 *held;
  uint64 *next;
  uint64 *scratch;
  size_t  bits;
  size_t  upper;
  size_t  count = 1U;
  uint32  position;

  NEXUS_PROGRAM_PRECONDITION(base != NULL && out != NULL && workspace != NULL, "%s", "number arguments must not be NULL");

  bits     = blaze_integer_bits_count(base);
  negative = (boolean)(base->negative && (exponent % 2U) != 0);

  if (exponent == 0 || bits == 1U) {
    uint64 one = 1U;

    return blaze_integer_value_store(&one, 1U, negative, out);
  }

  if (bits == 0) {
    out->count    = 0;
    out->negative = FALSE;

    return BMS_SUCCESS;
  }

  /* The result has at least (bits - 1) * exponent + 1 bits. */
  if (out->capacity == 0 || exponent > (((uint64)out->capacity * B_NUMBER_LIMB_BITS) - 1U) / (bits - 1U)) {
    return BMS_LIMIT;
  }

  upper = (size_t)(((uint64)bits * exponent) / B_NUMBER_LIMB_BITS) + 2U;

  if (!blaze_exact_workspace_validate(upper > base->count ? upper : base->count, workspace_count)) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  held    = workspace;
  next    = held + upper + base->count + 1U;
  scratch = next + upper + base->count + 1U;
  held[0] = 1U;

  /* Left to right: square, and multiply by the base where the exponent has a one. */
  for (position = B_NUMBER_LIMB_BITS - nexus_bits_uint64_leading_zeros(exponent); position > 0; position--) {
    blaze_limbs_product_compute(held, count, held, count, next, scratch);
    count = blaze_limbs_count_normalize(next, 2U * count);
    b_number_swap(&held, &next);

    if (((exponent >> (position - 1U)) & 1U) != 0) {
      blaze_limbs_product_compute(held, count, base->limbs, base->count, next, scratch);
      count = blaze_limbs_count_normalize(next, count + base->count);
      b_number_swap(&held, &next);
    }
  }

  return blaze_integer_value_store(held, count, negative, out);
}

BMathStatus blaze_number_root_compute(const BInteger *value, BInteger *out, uint64 *workspace, size_t workspace_count) {
  uint64 *current;
  uint64 *next;
  uint64 *digits;
  uint64 *scratch;
  uint64  estimate;
  size_t  bits;
  size_t  count;
  size_t  shift;
  size_t  length;

  NEXUS_PROGRAM_PRECONDITION(value != NULL && out != NULL && workspace != NULL, "%s", "number arguments must not be NULL");

  if (value->negative) {
    return BMS_INVALID_ARGUMENT;
  }

  if (!blaze_exact_workspace_validate(value->count, workspace_count)) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  length = value->count;
  bits   = blaze_integer_bits_count(value);

  if (bits <= 52U) {
    uint64 number = length == 0 ? 0 : value->limbs[0];
    uint64 root   = (uint64)blaze_numerics_sqrtf64((real64)number);

    while (root * root > number) {
      root--;
    }

    while ((root + 1U) * (root + 1U) <= number) {
      root++;
    }

    return blaze_integer_value_store(&root, 1U, FALSE, out);
  }

  current = workspace;
  next    = current + length + 2U;
  digits  = next + length + 2U;
  scratch = digits + length + 2U;

  /* Start just above the root, from the root of the leading bits. */
  shift = bits - 50U;
  shift += shift % 2U;
  {
    size_t whole = shift / B_NUMBER_LIMB_BITS;
    uint32 part  = (uint32)(shift % B_NUMBER_LIMB_BITS);
    uint64 top   = value->limbs[whole] >> part;

    if (part != 0 && whole + 1U < length) {
      top |= value->limbs[whole + 1U] << (B_NUMBER_LIMB_BITS - part);
    }

    estimate = (uint64)blaze_numerics_sqrtf64((real64)top) + 1U;
  }

  count = (shift / 2U) / B_NUMBER_LIMB_BITS;
  nexus_memory_bytes_clear(current, (count + 2U) * NEXUS_SIZEOF(uint64));
  current[count]      = estimate << ((shift / 2U) % B_NUMBER_LIMB_BITS);
  current[count + 1U] = ((shift / 2U) % B_NUMBER_LIMB_BITS) == 0 ? 0 : estimate >> (B_NUMBER_LIMB_BITS - ((shift / 2U) % B_NUMBER_LIMB_BITS));
  count               = blaze_limbs_count_normalize(current, count + 2U);

  /* Newton's iteration from above decreases until it reaches the floor of the root. */
  for (;;) {
    size_t digit_count = length - count + 1U;
    size_t sum_count;

    blaze_limbs_quotient_compute(value->limbs, length, current, count, digits, NULL, scratch);
    digit_count     = blaze_limbs_count_normalize(digits, digit_count);
    sum_count       = digit_count > count ? digit_count : count;
    next[sum_count] = digit_count >= count ? blaze_limbs_sum_compute(digits, digit_count, current, count, next)
                                           : blaze_limbs_sum_compute(current, count, digits, digit_count, next);
    blaze_limbs_bits_shift_right(next, sum_count + 1U, 1U, next);
    sum_count = blaze_limbs_count_normalize(next, sum_count + 1U);

    if (blaze_limbs_magnitude_compare(next, sum_count, current, count) >= 0) {
      break;
    }

    b_number_swap(&current, &next);
    count = sum_count;
  }

  return blaze_integer_value_store(current, count, FALSE, out);
}

/* -------------------------------------------------------------------------- */
/* PRIMES                                                                     */
/* -------------------------------------------------------------------------- */

static const uint32 b_number_small_primes[B_NUMBER_SMALL_PRIMES_COUNT] = {
    2U,   3U,   5U,   7U,   11U,  13U,  17U,  19U,  23U,  29U,  31U,  37U,  41U,  43U,  47U,  53U,  59U,  61U,
    67U,  71U,  73U,  79U,  83U,  89U,  97U,  101U, 103U, 107U, 109U, 113U, 127U, 131U, 137U, 139U, 149U, 151U,
    157U, 163U, 167U, 173U, 179U, 181U, 191U, 193U, 197U, 199U, 211U, 223U, 227U, 229U, 233U, 239U, 241U, 251U};

/* The first twelve primes as bases decide every value below 3.3 * 10^24. */
#define B_NUMBER_CERTAIN_BASES 12U

BMathStatus blaze_number_primality_test(const BInteger *value, uint32 rounds, uint64 *random, boolean *prime, uint64 *workspace,
                                        size_t workspace_count) {
  BNumberModulus context;
  uint64        *odd;
  uint64        *one;
  uint64        *minus_one;
  uint64        *base;
  uint64        *form;
  uint64        *power;
  uint64        *table;
  uint64        *wide;
  size_t         count;
  size_t         odd_count;
  size_t         twos = 0;
  uint32         bases;
  uint32         round;
  uint32         index;

  NEXUS_PROGRAM_PRECONDITION(value != NULL && random != NULL && prime != NULL && workspace != NULL, "%s", "number arguments must not be NULL");

  if (rounds == 0) {
    return BMS_INVALID_ARGUMENT;
  }

  count = value->count;

  if (!blaze_exact_workspace_validate(count, workspace_count)) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  *prime = FALSE;

  if (value->negative || count == 0 || (count == 1U && value->limbs[0] < 2U)) {
    return BMS_SUCCESS;
  }

  for (index = 0; index < B_NUMBER_SMALL_PRIMES_COUNT; index++) {
    uint64 small = b_number_small_primes[index];

    if (blaze_limbs_word_divide(value->limbs, count, small, NULL) == 0) {
      *prime = (boolean)(count == 1U && value->limbs[0] == small);

      return BMS_SUCCESS;
    }
  }

  if (count == 1U && value->limbs[0] < B_NUMBER_SMALL_PRIMES_SQUARE) {
    *prime = TRUE;

    return BMS_SUCCESS;
  }

  odd             = workspace;
  one             = odd + count;
  minus_one       = one + count;
  base            = minus_one + count;
  form            = base + count;
  power           = form + count;
  table           = power + count;
  wide            = table + (B_NUMBER_WINDOW_ENTRIES * count);
  context.limbs   = value->limbs;
  context.count   = count;
  context.wide    = wide + (2U * count);
  context.scratch = context.wide + (2U * count) + 1U;
  context.inverse = b_number_inverse_get(value->limbs[0]);

  /* value - 1 = odd * 2^twos */
  nexus_memory_bytes_copy(value->limbs, odd, count * NEXUS_SIZEOF(uint64));
  odd[0]--;

  while (odd[twos / B_NUMBER_LIMB_BITS] == 0) {
    twos += B_NUMBER_LIMB_BITS;
  }

  twos += nexus_bits_uint64_trailing_zeros(odd[twos / B_NUMBER_LIMB_BITS]);
  odd_count = count - (twos / B_NUMBER_LIMB_BITS);
  blaze_limbs_bits_shift_right(odd + (twos / B_NUMBER_LIMB_BITS), odd_count, (uint32)(twos % B_NUMBER_LIMB_BITS), odd);
  odd_count = blaze_limbs_count_normalize(odd, odd_count);

  nexus_memory_bytes_clear(base, count * NEXUS_SIZEOF(uint64));
  base[0] = 1U;
  b_number_montgomery_enter(&context, base, wide, one);
  (void)blaze_limbs_difference_compute(value->limbs, count, one, count, minus_one);
  bases = count == 1U ? B_NUMBER_CERTAIN_BASES : rounds;

  for (round = 0; round < bases; round++) {
    size_t squaring;

    nexus_memory_bytes_clear(base, count * NEXUS_SIZEOF(uint64));

    if (count == 1U) {
      base[0] = b_number_small_primes[round];
    } else {
      /* A uniform enough base in [2, value - 2]: a random residue of the low limbs, far below the top one. */
      size_t limb;

      for (limb = 0; limb + 1U < count; limb++) {
        base[limb] = nexus_random_splitmix64_next(random);
      }

      base[0] |= 2U;
    }

    b_number_montgomery_enter(&context, base, wide, form);
    b_number_montgomery_raise(&context, form, one, odd, odd_count, table, power);

    if (blaze_limbs_magnitude_compare(power, count, one, count) == 0 || blaze_limbs_magnitude_compare(power, count, minus_one, count) == 0) {
      continue;
    }

    for (squaring = 1; squaring < twos; squaring++) {
      b_number_montgomery_multiply(&context, power, power, power);

      if (blaze_limbs_magnitude_compare(power, count, minus_one, count) == 0) {
        break;
      }
    }

    if (squaring >= twos) {
      return BMS_SUCCESS;
    }
  }

  *prime = TRUE;

  return BMS_SUCCESS;
}
