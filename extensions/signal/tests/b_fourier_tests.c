#include <nexus.h>

#include <blaze.h>

#include "../blaze_signal.h"

#define CHECK(condition) NEXUS_PROGRAM_ASSERT_ALWAYS((condition), "%s", #condition)

#define B_TEST_LENGTH 1024U

/* Compares a transform with the sum it computes, then inverts it. */
static void b_test_length(size_t length) {
  static real64      memory[(size_t)64U * B_TEST_LENGTH];
  static BComplexf64 in[B_TEST_LENGTH];
  static BComplexf64 out[B_TEST_LENGTH];
  static BComplexf64 back[B_TEST_LENGTH];
  static BComplexf64 scratch[(size_t)8U * B_TEST_LENGTH];
  static real64      reals[B_TEST_LENGTH];
  static real64      restored[B_TEST_LENGTH];
  BFourierPlan      *plan;
  uint64             state = length;
  size_t             index;
  size_t             term;

  for (index = 0; index < length; index++) {
    in[index]    = blaze_complexf64_make(nexus_random_real64_from_uint64(nexus_random_splitmix64_next(&state)) - 0.5,
                                         nexus_random_real64_from_uint64(nexus_random_splitmix64_next(&state)) - 0.5);
    reals[index] = in[index].real;
  }

  CHECK(blaze_fourier_plan_create(memory, NEXUS_SIZEOF(memory), BFK_COMPLEX, length, &plan) == BMS_SUCCESS);
  CHECK(blaze_fourier_scratch_count_get(plan) <= (size_t)8U * B_TEST_LENGTH);
  CHECK(blaze_fourier_complex_transform(plan, in, out, scratch, FALSE) == BMS_SUCCESS);

  for (index = 0; index < length; index++) {
    BComplexf64 sum = blaze_complexf64_make(0, 0);

    for (term = 0; term < length; term++) {
      real64 angle = -BLAZE_NUMERICS_TAU_F64 * (real64)((index * term) % length) / (real64)length;

      sum = blaze_complexf64_add(sum, blaze_complexf64_mul(in[term], blaze_complexf64_polar(1, angle)));
    }

    CHECK(blaze_complexf64_abs(blaze_complexf64_sub(sum, out[index])) < 1.0e-10);
  }

  CHECK(blaze_fourier_complex_transform(plan, out, back, scratch, TRUE) == BMS_SUCCESS);

  for (index = 0; index < length; index++) {
    CHECK(blaze_complexf64_abs(blaze_complexf64_sub(back[index], in[index])) < 1.0e-12);
  }

  CHECK(blaze_fourier_real_transform(plan, reals, out, scratch) == BMS_INVALID_ARGUMENT);
  CHECK(blaze_fourier_plan_create(memory, NEXUS_SIZEOF(memory), BFK_REAL, length, &plan) == BMS_SUCCESS);
  CHECK(blaze_fourier_real_transform(plan, reals, out, scratch) == BMS_SUCCESS);

  for (index = 0; index <= length / 2U; index++) {
    BComplexf64 sum = blaze_complexf64_make(0, 0);

    for (term = 0; term < length; term++) {
      real64 angle = -BLAZE_NUMERICS_TAU_F64 * (real64)((index * term) % length) / (real64)length;

      sum = blaze_complexf64_add(sum, blaze_complexf64_scale(blaze_complexf64_polar(1, angle), reals[term]));
    }

    CHECK(blaze_complexf64_abs(blaze_complexf64_sub(sum, out[index])) < 1.0e-10);
  }

  CHECK(blaze_fourier_real_invert(plan, out, restored, scratch) == BMS_SUCCESS);

  for (index = 0; index < length; index++) {
    CHECK(blaze_numerics_fabsf64(restored[index] - reals[index]) < 1.0e-12);
  }
}

int main(void) {
  static const size_t lengths[16] = {1, 2, 3, 4, 5, 6, 7, 8, 13, 17, 34, 60, 97, 101, 385, 512};
  static real64       memory[16];
  BFourierPlan       *plan;
  size_t              index;

  for (index = 0; index < 16U; index++) {
    b_test_length(lengths[index]);
  }

  CHECK(blaze_fourier_plan_bytes_get(BFK_COMPLEX, 0) == 0);
  CHECK(blaze_fourier_plan_create(memory, NEXUS_SIZEOF(memory), BFK_COMPLEX, 64U, &plan) == BMS_WORKSPACE_TOO_SMALL);

  return 0;
}
