#include <nexus.h>

#include "../blaze.h"

extern int32 blaze_probability_reference_samples(const BProbabilityDistributionDescriptor *descriptor, uint64 seed, uint32 count, real64 *out,
                                                 uint32 *out_written);
int32        blaze_probability_reference_samples(const BProbabilityDistributionDescriptor *descriptor, uint64 seed, uint32 count, real64 *out,
                                                 uint32 *out_written) {
  BProbabilityDistribution *model;
  BMathStatus               status;
  NexusRandomGenerator      generator;
  NexusError               *error;
  uint32                    index;
  *out_written = 0;
  model        = NULL;
  status       = blaze_probability_distribution_create(descriptor, &model);
  if (status != BMS_SUCCESS) {
    return (int32)status;
  }
  nexus_random_generator_initialize_pcg32(&generator, seed, 54U);
  for (index = 0; index < count; index++) {
    error = blaze_probability_distribution_sample(model, &generator, 10000U, &out[index]);
    if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
      blaze_probability_distribution_destroy(model);
      return -1;
    }
    *out_written = index + 1U;
  }
  blaze_probability_distribution_destroy(model);
  return 0;
}
