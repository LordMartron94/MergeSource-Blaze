#include <nexus.h>

#include <blaze.h>

#include "../blaze_statistics.h"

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

extern int32 blaze_probability_reference_categorical_samples(const uint64 *weights, uint_large categories, uint64 seed, uint32 count, uint_large *out,
                                                             uint32 *out_written);
int32        blaze_probability_reference_categorical_samples(const uint64 *weights, uint_large categories, uint64 seed, uint32 count, uint_large *out,
                                                             uint32 *out_written) {
  BProbabilityCategorical *model;
  NexusRandomGenerator     generator;
  NexusError              *error;
  BMathStatus              status;
  uint32                   index;
  model        = NULL;
  *out_written = 0;
  status       = blaze_probability_categorical_create(weights, categories, &model);
  if (status != BMS_SUCCESS) {
    return (int32)status;
  }
  nexus_random_generator_initialize_pcg32(&generator, seed, 54U);
  for (index = 0; index < count; index++) {
    error = blaze_probability_categorical_sample(model, &generator, &out[index]);
    if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
      blaze_probability_categorical_destroy(model);
      return -1;
    }
    *out_written = index + 1U;
  }
  blaze_probability_categorical_destroy(model);
  return 0;
}

extern int32 blaze_probability_reference_multivariate_samples(const real64 *mean, uint_large mean_capacity, const BMatrixNdConstf64 *covariance,
                                                              uint64 seed, uint32 count, real64 *out, uint32 *out_written);
int32 blaze_probability_reference_multivariate_samples(const real64 *mean, uint_large mean_capacity, const BMatrixNdConstf64 *covariance, uint64 seed,
                                                       uint32 count, real64 *out, uint32 *out_written) {
  BProbabilityMultivariateNormal          *model;
  BProbabilityMultivariateNormalDescriptor descriptor;
  NexusRandomGenerator                     generator;
  NexusError                              *error;
  BMathStatus                              status;
  real64                                  *workspace;
  uint32                                   index;
  model        = NULL;
  *out_written = 0;
  status       = blaze_probability_multivariate_normal_create(mean, mean_capacity, covariance, 1e-14, &model);
  if (status != BMS_SUCCESS) {
    return (int32)status;
  }
  blaze_probability_multivariate_normal_descriptor_get(model, &descriptor);
  workspace = (real64 *)nexus_memory_allocate(descriptor.sampling_scratch_count * NEXUS_SIZEOF(real64));
  nexus_random_generator_initialize_pcg32(&generator, seed, 54U);
  for (index = 0; index < count; index++) {
    error = blaze_probability_multivariate_normal_sample(model, &generator, 10000U, workspace, descriptor.sampling_scratch_count,
                                                         out + ((size_t)index * descriptor.dimension), descriptor.dimension);
    if (error->code != GLOBAL_NEXUS_ERROR_SUCCESS) {
      nexus_memory_deallocate(workspace);
      blaze_probability_multivariate_normal_destroy(model);
      return -1;
    }
    *out_written = index + 1U;
  }
  nexus_memory_deallocate(workspace);
  blaze_probability_multivariate_normal_destroy(model);
  return 0;
}
