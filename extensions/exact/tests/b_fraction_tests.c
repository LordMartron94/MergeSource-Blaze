#include <nexus.h>

#include <blaze.h>

#include "../blaze_exact.h"

#define CHECK(condition) NEXUS_PROGRAM_ASSERT_ALWAYS((condition), "%s", #condition)

#define B_TEST_LIMBS     8U
#define B_TEST_WORKSPACE 1024U
#define B_TEST_ROUNDS    200000U

static uint64 b_test_workspace[B_TEST_WORKSPACE];

/* A word of any size, small and boundary values often. */
static int64 b_test_word(uint64 *random) {
  uint64 value = nexus_random_splitmix64_next(random);
  uint32 shape = (uint32)(value >> 60U);

  value = nexus_random_splitmix64_next(random);

  if (shape < 6U) {
    return (int64)(value % 41U) - 20;
  }

  if (shape < 9U) {
    return (int64)(value >> (value % 63U));
  }

  if (shape < 11U) {
    return INT64_MAX_VAL - (int64)(value % 3U);
  }

  if (shape < 12U) {
    return -INT64_MAX_VAL + (int64)(value % 3U);
  }

  return (int64)value;
}

int main(void) {
  uint64    limbs[6][B_TEST_LIMBS];
  uint64    random = 11U;
  BRational first;
  BRational second;
  BRational expected;
  BFraction left;
  BFraction right;
  BFraction result;
  uint32    index;
  uint32    fitted    = 0U;
  uint32    overflows = 0U;

  blaze_rational_view_make(limbs[0], B_TEST_LIMBS, limbs[1], B_TEST_LIMBS, &first);
  blaze_rational_view_make(limbs[2], B_TEST_LIMBS, limbs[3], B_TEST_LIMBS, &second);
  blaze_rational_view_make(limbs[4], B_TEST_LIMBS, limbs[5], B_TEST_LIMBS, &expected);

  CHECK(blaze_fraction_value_make(6, -8, &left) == BMS_SUCCESS && left.numerator == -3 && left.denominator == 4);
  CHECK(blaze_fraction_value_make(0, -8, &left) == BMS_SUCCESS && left.numerator == 0 && left.denominator == 1);
  CHECK(blaze_fraction_value_make(1, 0, &left) == BMS_INVALID_ARGUMENT);
  CHECK(blaze_fraction_value_make(INT64_MIN_VAL, 1, &left) == BMS_LIMIT);
  CHECK(blaze_fraction_value_make(INT64_MIN_VAL, 2, &left) == BMS_SUCCESS && left.numerator == INT64_MIN_VAL / 2 && left.denominator == 1);
  CHECK(blaze_fraction_value_make(0, 1, &right) == BMS_SUCCESS);
  CHECK(blaze_fraction_quotient_compute(&left, &right, &result) == BMS_INVALID_ARGUMENT);

  /* Every operation against the same one on BRational. */
  for (index = 0; index < B_TEST_ROUNDS; index++) {
    int64       top    = b_test_word(&random);
    int64       bottom = b_test_word(&random);
    BMathStatus status;
    BMathStatus reference;
    BFraction   wanted = {0, 1};
    int32       order;
    uint32      operation = index % 4U;

    if (bottom == 0 || blaze_fraction_value_make(top, bottom, &left) != BMS_SUCCESS) {
      continue;
    }

    top    = b_test_word(&random);
    bottom = b_test_word(&random);

    if (bottom == 0 || blaze_fraction_value_make(top, bottom, &right) != BMS_SUCCESS) {
      continue;
    }

    CHECK(blaze_fraction_value_store(&left, &first) == BMS_SUCCESS && blaze_fraction_value_store(&right, &second) == BMS_SUCCESS);
    CHECK(blaze_rational_value_compare(&first, &second, &order, b_test_workspace, B_TEST_WORKSPACE) == BMS_SUCCESS);
    CHECK(blaze_fraction_value_compare(&left, &right) == order);

    switch (operation) {
    case 0:
      status    = blaze_fraction_sum_compute(&left, &right, &result);
      reference = blaze_rational_sum_compute(&first, &second, &expected, b_test_workspace, B_TEST_WORKSPACE);
      break;
    case 1U:
      status    = blaze_fraction_difference_compute(&left, &right, &result);
      reference = blaze_rational_difference_compute(&first, &second, &expected, b_test_workspace, B_TEST_WORKSPACE);
      break;
    case 2U:
      status    = blaze_fraction_product_compute(&left, &right, &result);
      reference = blaze_rational_product_compute(&first, &second, &expected, b_test_workspace, B_TEST_WORKSPACE);
      break;
    default:
      status    = blaze_fraction_quotient_compute(&left, &right, &result);
      reference = blaze_rational_quotient_compute(&first, &second, &expected, b_test_workspace, B_TEST_WORKSPACE);
      break;
    }

    if (right.numerator == 0 && operation == 3U) {
      CHECK(status == BMS_INVALID_ARGUMENT && reference == BMS_INVALID_ARGUMENT);
      continue;
    }

    CHECK(reference == BMS_SUCCESS);

    /* It reports a limit exactly when the exact result does not fit. */
    if (blaze_fraction_value_load(&expected, &wanted) == BMS_SUCCESS) {
      CHECK(status == BMS_SUCCESS && result.numerator == wanted.numerator && result.denominator == wanted.denominator);
      fitted++;
    } else {
      CHECK(status == BMS_LIMIT);
      overflows++;
    }
  }

  CHECK(fitted > B_TEST_ROUNDS / 8U && overflows > B_TEST_ROUNDS / 8U);

  return 0;
}
