#include <nexus.h>

#include <blaze.h>

#include "../blaze_exact.h"

#define CHECK(condition) NEXUS_PROGRAM_ASSERT_ALWAYS((condition), "%s", #condition)

#define B_TEST_LIMBS     64U
#define B_TEST_WORKSPACE 4096U
#define B_TEST_TEXT      512U

static uint64 b_test_workspace[B_TEST_WORKSPACE];

static boolean b_test_reads(const BInteger *value, const char *expected) {
  char   text[B_TEST_TEXT];
  size_t length;
  size_t index;

  CHECK(blaze_integer_text_format(value, 10U, text, B_TEST_TEXT, &length, b_test_workspace, B_TEST_WORKSPACE) == BMS_SUCCESS);

  /* Both end in a zero byte: stop at the first difference or at the shared end. */
  for (index = 0; index <= length; index++) {
    if (expected[index] != text[index]) {
      return FALSE;
    }

    if (expected[index] == '\0') {
      break;
    }
  }

  return TRUE;
}

#define B_TEST_LONG_DIGITS 40000U
#define B_TEST_LONG_LIMBS  2200U

/* The long parser against the plain one, over lengths either side of where it starts splitting. */
static void b_test_long_parse(void) {
  static const size_t lengths[] = {1U, 19U, 607U, 608U, 609U, 610U, 1216U, 1217U, 2000U, 4864U, 4865U, 10000U, 39999U};
  static char         digits[B_TEST_LONG_DIGITS + 2U];
  static uint64       plain_limbs[B_TEST_LONG_LIMBS];
  static uint64       long_limbs[B_TEST_LONG_LIMBS];
  static uint64       workspace[(48U * B_TEST_LONG_LIMBS) + 512U];
  uint64              state = 12345U;
  BInteger            plain;
  BInteger            quick;
  size_t              needed;
  size_t              round;
  size_t              index;

  blaze_integer_view_make(plain_limbs, B_TEST_LONG_LIMBS, &plain);
  blaze_integer_view_make(long_limbs, B_TEST_LONG_LIMBS, &quick);
  CHECK(blaze_exact_workspace_count_get(B_TEST_LONG_LIMBS, &needed) == BMS_SUCCESS && needed <= (48U * B_TEST_LONG_LIMBS) + 512U);

  for (round = 0; round < NEXUS_ARRAY_SIZE_ELEMENTS(lengths) * 3U; round++) {
    size_t length = lengths[round % NEXUS_ARRAY_SIZE_ELEMENTS(lengths)];
    size_t shape  = round / NEXUS_ARRAY_SIZE_ELEMENTS(lengths);

    digits[0] = '-';
    for (index = 0; index < length; index++) {
      state              = (state * 6364136223846793005ULL) + 1442695040888963407ULL;
      digits[index + 1U] = (char)('0' + (char)((state >> 33) % 10U));
      /* All nines, then long runs of zeros, which leave whole halves empty. */
      if (shape == 1U) {
        digits[index + 1U] = '9';
      } else if (shape == 2U && index % 1500U > 2U) {
        digits[index + 1U] = '0';
      }
    }

    CHECK(blaze_integer_text_parse(digits, length + 1U, 10U, &plain) == BMS_SUCCESS);
    CHECK(blaze_integer_text_parse_large(digits, length + 1U, 10U, &quick, workspace, needed) == BMS_SUCCESS);
    CHECK(quick.count == plain.count && quick.negative == plain.negative && blaze_integer_value_compare(&quick, &plain) == 0);
  }

  blaze_integer_view_make(long_limbs, 40U, &quick);
  CHECK(blaze_integer_text_parse_large(digits, 5000U, 10U, &quick, workspace, needed) == BMS_LIMIT && quick.count == 0);
  blaze_integer_view_make(long_limbs, B_TEST_LONG_LIMBS, &quick);
  CHECK(blaze_integer_text_parse_large(digits, 5000U, 10U, &quick, workspace, 4U) == BMS_WORKSPACE_TOO_SMALL);
  CHECK(blaze_integer_text_parse_large("ff", 2U, 16U, &quick, workspace, needed) == BMS_SUCCESS && quick.count == 1U && long_limbs[0] == 255U);
  CHECK(blaze_integer_text_parse_large("1x", 2U, 10U, &quick, workspace, needed) == BMS_INVALID_ARGUMENT);
}

int main(void) {
  uint64   first_limbs[B_TEST_LIMBS];
  uint64   second_limbs[B_TEST_LIMBS];
  uint64   third_limbs[B_TEST_LIMBS];
  uint64   small_limbs[1];
  BInteger first;
  BInteger second;
  BInteger third;
  BInteger small;
  size_t   needed;
  int64    machine;
  real64   real;

  blaze_integer_view_make(first_limbs, B_TEST_LIMBS, &first);
  blaze_integer_view_make(second_limbs, B_TEST_LIMBS, &second);
  blaze_integer_view_make(third_limbs, B_TEST_LIMBS, &third);
  blaze_integer_view_make(small_limbs, 1U, &small);
  CHECK(blaze_exact_workspace_count_get(B_TEST_LIMBS, &needed) == BMS_SUCCESS && needed <= B_TEST_WORKSPACE);

  CHECK(blaze_integer_text_parse("-123456789012345678901234567890", 31U, 10U, &first) == BMS_SUCCESS);
  CHECK(b_test_reads(&first, "-123456789012345678901234567890"));
  CHECK(blaze_integer_text_parse("ffffffffffffffff", 16U, 16U, &second) == BMS_SUCCESS && second.count == 1U);
  CHECK(blaze_integer_sum_compute(&second, &second, &small) == BMS_LIMIT && small.count == 0);
  CHECK(blaze_integer_sum_compute(&second, &second, &third) == BMS_SUCCESS && b_test_reads(&third, "36893488147419103230"));
  CHECK(blaze_integer_difference_compute(&third, &second, &small) == BMS_SUCCESS && small_limbs[0] == ~(uint64)0);
  CHECK(blaze_integer_product_compute(&first, &second, &third, b_test_workspace, B_TEST_WORKSPACE) == BMS_SUCCESS);
  CHECK(b_test_reads(&third, "-2277375791072698140124934049010216029110176642350"));
  CHECK(blaze_integer_quotient_compute(&third, &second, &third, &small, b_test_workspace, B_TEST_WORKSPACE) == BMS_SUCCESS);
  CHECK(small.count == 0 && blaze_integer_value_compare(&third, &first) == 0);

  /* Division rounds toward zero: -7 / 2 = -3 remainder -1. */
  CHECK(blaze_integer_int64_set(-7, &first) == BMS_SUCCESS && blaze_integer_int64_set(2, &second) == BMS_SUCCESS);
  CHECK(blaze_integer_quotient_compute(&first, &second, &third, &small, b_test_workspace, B_TEST_WORKSPACE) == BMS_SUCCESS);
  CHECK(blaze_integer_int64_get(&third, &machine) == BMS_SUCCESS && machine == -3);
  CHECK(blaze_integer_int64_get(&small, &machine) == BMS_SUCCESS && machine == -1);
  CHECK(blaze_integer_int64_set(0, &second) == BMS_SUCCESS);
  CHECK(blaze_integer_quotient_compute(&first, &second, &third, NULL, b_test_workspace, B_TEST_WORKSPACE) == BMS_INVALID_ARGUMENT);

  CHECK(blaze_integer_int64_set((int64)(-9223372036854775807LL - 1), &first) == BMS_SUCCESS);
  CHECK(blaze_integer_int64_get(&first, &machine) == BMS_SUCCESS && machine < 0);
  CHECK(blaze_integer_value_negate(&first, &first) == BMS_SUCCESS && blaze_integer_int64_get(&first, &machine) == BMS_LIMIT);

  CHECK(blaze_integer_uint64_set(1U, &first) == BMS_SUCCESS);
  CHECK(blaze_integer_bits_shift_left(&first, 200U, &first) == BMS_SUCCESS && blaze_integer_bits_count(&first) == 201U);
  CHECK(blaze_integer_real64_get(&first, &real) == BMS_SUCCESS && real == blaze_numerics_ldexpf64(1.0, 200));
  CHECK(blaze_integer_bits_shift_right(&first, 199U, &first) == BMS_SUCCESS && b_test_reads(&first, "2"));
  CHECK(blaze_integer_real64_set(-12.0, &first) == BMS_SUCCESS && b_test_reads(&first, "-12"));
  CHECK(blaze_integer_real64_set(0.5, &first) == BMS_INVALID_ARGUMENT);
  CHECK(blaze_integer_text_parse("12x", 3U, 10U, &first) == BMS_INVALID_ARGUMENT);
  CHECK(blaze_integer_product_compute(&third, &third, &first, b_test_workspace, 4U) == BMS_WORKSPACE_TOO_SMALL);

  b_test_long_parse();

  return 0;
}
