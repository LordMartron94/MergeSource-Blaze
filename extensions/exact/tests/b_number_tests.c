#include <nexus.h>

#include <blaze.h>

#include "../blaze_exact.h"

#define CHECK(condition) NEXUS_PROGRAM_ASSERT_ALWAYS((condition), "%s", #condition)

#define B_TEST_LIMBS     32U
#define B_TEST_WORKSPACE 4096U

static uint64 b_test_workspace[B_TEST_WORKSPACE];

static int64 b_test_value(const BInteger *value) {
  int64 machine = 0;

  CHECK(blaze_integer_int64_get(value, &machine) == BMS_SUCCESS);

  return machine;
}

int main(void) {
  uint64   limbs[6][B_TEST_LIMBS];
  BInteger first;
  BInteger second;
  BInteger third;
  BInteger fourth;
  BInteger fifth;
  BInteger sixth;
  uint64   random = 7U;
  boolean  prime  = FALSE;

  blaze_integer_view_make(limbs[0], B_TEST_LIMBS, &first);
  blaze_integer_view_make(limbs[1], B_TEST_LIMBS, &second);
  blaze_integer_view_make(limbs[2], B_TEST_LIMBS, &third);
  blaze_integer_view_make(limbs[3], B_TEST_LIMBS, &fourth);
  blaze_integer_view_make(limbs[4], B_TEST_LIMBS, &fifth);
  blaze_integer_view_make(limbs[5], B_TEST_LIMBS, &sixth);

  CHECK(blaze_integer_int64_set(240, &first) == BMS_SUCCESS && blaze_integer_int64_set(-46, &second) == BMS_SUCCESS);
  CHECK(blaze_number_divisor_compute(&first, &second, &third, b_test_workspace, B_TEST_WORKSPACE) == BMS_SUCCESS && b_test_value(&third) == 2);
  CHECK(blaze_number_bezout_compute(&first, &second, &third, &fourth, &fifth, b_test_workspace, B_TEST_WORKSPACE) == BMS_SUCCESS);
  CHECK(b_test_value(&third) == 2 && (240 * b_test_value(&fourth)) + (-46 * b_test_value(&fifth)) == 2);

  CHECK(blaze_integer_int64_set(3, &first) == BMS_SUCCESS);
  CHECK(blaze_number_power_compute(&first, 39U, &second, b_test_workspace, B_TEST_WORKSPACE) == BMS_SUCCESS);
  CHECK(b_test_value(&second) == (int64)4052555153018976267LL);
  CHECK(blaze_number_root_compute(&second, &third, b_test_workspace, B_TEST_WORKSPACE) == BMS_SUCCESS && b_test_value(&third) == 2013095912LL);

  /* 3^(10^9+6) = 1 modulo the prime 10^9+7 (Fermat). */
  CHECK(blaze_integer_int64_set(1000000007, &second) == BMS_SUCCESS && blaze_integer_int64_set(1000000006, &third) == BMS_SUCCESS);
  CHECK(blaze_number_modular_power_compute(&first, &third, &second, &fourth, b_test_workspace, B_TEST_WORKSPACE) == BMS_SUCCESS);
  CHECK(b_test_value(&fourth) == 1);
  CHECK(blaze_number_modular_inverse_compute(&first, &second, &fourth, b_test_workspace, B_TEST_WORKSPACE) == BMS_SUCCESS);
  CHECK(b_test_value(&fourth) == 333333336);
  CHECK(blaze_integer_int64_set(6, &second) == BMS_SUCCESS);
  CHECK(blaze_number_modular_inverse_compute(&first, &second, &fourth, b_test_workspace, B_TEST_WORKSPACE) == BMS_SINGULAR);

  CHECK(blaze_integer_int64_set(1000000007, &first) == BMS_SUCCESS);
  CHECK(blaze_number_primality_test(&first, 8U, &random, &prime, b_test_workspace, B_TEST_WORKSPACE) == BMS_SUCCESS && prime);
  CHECK(blaze_integer_int64_set(3215031751LL, &first) == BMS_SUCCESS); /* a strong pseudoprime to 2, 3, 5 and 7 */
  CHECK(blaze_number_primality_test(&first, 8U, &random, &prime, b_test_workspace, B_TEST_WORKSPACE) == BMS_SUCCESS && !prime);
  /* The Mersenne prime 2^127 - 1. */
  CHECK(blaze_integer_int64_set(1, &first) == BMS_SUCCESS && blaze_integer_bits_shift_left(&first, 127U, &second) == BMS_SUCCESS);
  CHECK(blaze_integer_difference_compute(&second, &first, &sixth) == BMS_SUCCESS);
  CHECK(blaze_number_primality_test(&sixth, 8U, &random, &prime, b_test_workspace, B_TEST_WORKSPACE) == BMS_SUCCESS && prime);

  return 0;
}
