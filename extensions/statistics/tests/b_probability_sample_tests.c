#include <nexus.h>

#include "../blaze_statistics.h"

int main(void) {
  NexusError *error;
  real64      invalid;
  uint64      count;

  count = 0U;
  error = blaze_probability_sample_count_estimate(0.01, 0.05, &count);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && count == 18445U, "%s", "Hoeffding example is incorrect");
  error = blaze_probability_sample_count_estimate(0.01, 0.01, &count);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && count == 26492U, "%s",
                              "confidence increase did not increase sample count");
  error = blaze_probability_sample_count_estimate(0.02, 0.05, &count);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && count == 4612U, "%s", "looser accuracy has the wrong count");
  error = blaze_probability_sample_count_estimate(0.0, 0.05, &count);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_BLAZE_ERROR_PROBABILITY_INVALID_ARGUMENT && count == 4612U, "%s",
                              "invalid accuracy changed output");
  error = blaze_probability_sample_count_estimate(0.01, 0.0, &count);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_BLAZE_ERROR_PROBABILITY_INVALID_ARGUMENT, "%s", "zero failure probability was accepted");
  error = blaze_probability_sample_count_estimate(0.01, 1.0, &count);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_BLAZE_ERROR_PROBABILITY_INVALID_ARGUMENT, "%s", "unit failure probability was accepted");
  invalid = nexus_bits_real64_from_uint64(0x7ff8000000000000ULL);
  error   = blaze_probability_sample_count_estimate(invalid, 0.05, &count);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_BLAZE_ERROR_PROBABILITY_INVALID_ARGUMENT, "%s", "NaN accuracy was accepted");
  error = blaze_probability_sample_count_estimate(1.0e-200, 0.05, &count);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_BLAZE_ERROR_PROBABILITY_COUNT_RANGE && count == 4612U, "%s",
                              "unrepresentable count was converted");
  error = blaze_probability_sample_count_estimate(1.0, nexus_bits_real64_from_uint64(1U), &count);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && count > 300U, "%s", "small delta overflowed the logarithm");

  return 0;
}
