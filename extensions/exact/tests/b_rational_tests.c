#include <nexus.h>

#include <blaze.h>

#include "../blaze_exact.h"

#define CHECK(condition) NEXUS_PROGRAM_ASSERT_ALWAYS((condition), "%s", #condition)

#define B_TEST_LIMBS     32U
#define B_TEST_WORKSPACE 4096U
#define B_TEST_TEXT      256U

static uint64 b_test_workspace[B_TEST_WORKSPACE];

static boolean b_test_reads(const BRational *value, const char *expected) {
  char   text[B_TEST_TEXT];
  size_t length;
  size_t index;

  CHECK(blaze_rational_text_format(value, text, B_TEST_TEXT, &length, b_test_workspace, B_TEST_WORKSPACE) == BMS_SUCCESS);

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

int main(void) {
  uint64    limbs[6][B_TEST_LIMBS];
  BRational first;
  BRational second;
  BRational third;
  real64    real;
  int32     order;

  blaze_rational_view_make(limbs[0], B_TEST_LIMBS, limbs[1], B_TEST_LIMBS, &first);
  blaze_rational_view_make(limbs[2], B_TEST_LIMBS, limbs[3], B_TEST_LIMBS, &second);
  blaze_rational_view_make(limbs[4], B_TEST_LIMBS, limbs[5], B_TEST_LIMBS, &third);
  CHECK(b_test_reads(&first, "0"));

  CHECK(blaze_rational_text_parse("6/8", 3U, &first, b_test_workspace, B_TEST_WORKSPACE) == BMS_SUCCESS && b_test_reads(&first, "3/4"));
  CHECK(blaze_rational_text_parse("-0.125", 6U, &second, b_test_workspace, B_TEST_WORKSPACE) == BMS_SUCCESS && b_test_reads(&second, "-1/8"));
  CHECK(blaze_rational_sum_compute(&first, &second, &third, b_test_workspace, B_TEST_WORKSPACE) == BMS_SUCCESS && b_test_reads(&third, "5/8"));
  CHECK(blaze_rational_difference_compute(&first, &first, &third, b_test_workspace, B_TEST_WORKSPACE) == BMS_SUCCESS && b_test_reads(&third, "0"));
  CHECK(blaze_rational_product_compute(&first, &second, &third, b_test_workspace, B_TEST_WORKSPACE) == BMS_SUCCESS && b_test_reads(&third, "-3/32"));
  CHECK(blaze_rational_quotient_compute(&first, &second, &first, b_test_workspace, B_TEST_WORKSPACE) == BMS_SUCCESS && b_test_reads(&first, "-6"));
  CHECK(blaze_rational_value_compare(&first, &second, &order, b_test_workspace, B_TEST_WORKSPACE) == BMS_SUCCESS && order == -1);
  CHECK(blaze_rational_real64_get(&second, &real, b_test_workspace, B_TEST_WORKSPACE) == BMS_SUCCESS && real == -0.125);
  CHECK(blaze_rational_real64_set(0.1, &third) == BMS_SUCCESS && b_test_reads(&third, "3602879701896397/36028797018963968"));
  CHECK(blaze_rational_real64_get(&third, &real, b_test_workspace, B_TEST_WORKSPACE) == BMS_SUCCESS && real == 0.1);
  CHECK(blaze_rational_text_parse("1/0", 3U, &first, b_test_workspace, B_TEST_WORKSPACE) == BMS_INVALID_ARGUMENT);
  CHECK(blaze_rational_text_parse("0", 1U, &second, b_test_workspace, B_TEST_WORKSPACE) == BMS_SUCCESS);
  CHECK(blaze_rational_quotient_compute(&first, &second, &third, b_test_workspace, B_TEST_WORKSPACE) == BMS_INVALID_ARGUMENT);

  return 0;
}
