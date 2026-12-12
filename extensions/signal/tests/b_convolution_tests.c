#include <nexus.h>

#include <blaze.h>

#include "../blaze_signal.h"

#define CHECK(condition) NEXUS_PROGRAM_ASSERT_ALWAYS((condition), "%s", #condition)

static void b_test_small(void) {
  static const real64 first[4]  = {1, 2, 3, 4};
  static const real64 second[2] = {1, -1};
  real64              out[5];
  real64              reversed[2];

  CHECK(blaze_convolution_size_get(4U, 2U, BCM_FULL) == 5U && blaze_convolution_size_get(4U, 2U, BCM_VALID) == 3U);
  CHECK(blaze_convolution_sequence_compute(first, 4U, second, 2U, BCM_FULL, out, NULL, 0) == BMS_SUCCESS);
  CHECK(out[0] == 1 && out[1] == 1 && out[3] == 1 && out[4] == -4);
  CHECK(blaze_convolution_sequence_compute(first, 4U, second, 2U, BCM_SAME, out, NULL, 0) == BMS_SUCCESS && out[0] == 1 && out[3] == 1);
  /* The longer input may come second. NOLINTNEXTLINE(readability-suspicious-call-argument) */
  CHECK(blaze_convolution_sequence_compute(second, 2U, first, 4U, BCM_VALID, out, NULL, 0) == BMS_SUCCESS && out[0] == 1 && out[2] == 1);
  CHECK(blaze_convolution_sequence_correlate(first, 4U, second, 2U, BCM_VALID, out, reversed, NULL, 0) == BMS_SUCCESS);
  CHECK(out[0] == -1 && out[2] == -1);
  CHECK(blaze_convolution_sequence_compute(first, 0, second, 2U, BCM_FULL, out, NULL, 0) == BMS_INVALID_ARGUMENT);
}

/* Long enough that the transforms are used; they must agree with the direct sum. */
static void b_test_transformed(void) {
  static real64 first[3000];
  static real64 second[2000];
  static real64 out[4999];
  static real64 workspace[100000];
  uint64        state = 3U;
  size_t        needed;
  size_t        index;
  size_t        term;

  for (index = 0; index < 3000U; index++) {
    first[index] = nexus_random_real64_from_uint64(nexus_random_splitmix64_next(&state)) - 0.5;
  }

  for (index = 0; index < 2000U; index++) {
    second[index] = nexus_random_real64_from_uint64(nexus_random_splitmix64_next(&state)) - 0.5;
  }

  needed = blaze_convolution_workspace_count_get(3000U, 2000U);
  CHECK(needed > 0 && needed <= 100000U && blaze_convolution_workspace_count_get(8U, 8U) == 0);
  CHECK(blaze_convolution_sequence_compute(first, 3000U, second, 2000U, BCM_FULL, out, NULL, 0) == BMS_WORKSPACE_TOO_SMALL);
  CHECK(blaze_convolution_sequence_compute(first, 3000U, second, 2000U, BCM_FULL, out, workspace, needed) == BMS_SUCCESS);

  for (index = 0; index < 4999U; index += 97U) {
    real64 sum = 0;

    for (term = 0; term < 3000U; term++) {
      if (index >= term && index - term < 2000U) {
        sum += first[term] * second[index - term];
      }
    }

    CHECK(blaze_numerics_fabsf64(sum - out[index]) < 1.0e-10);
  }
}

int main(void) {
  b_test_small();
  b_test_transformed();

  return 0;
}
