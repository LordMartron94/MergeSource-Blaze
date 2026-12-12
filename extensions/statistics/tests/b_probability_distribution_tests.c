#include <nexus.h>

#include <blaze.h>

#include "../blaze_statistics.h"

int main(void) {
  BProbabilityMultivariateNormal          *multivariate;
  BProbabilityMultivariateNormalDescriptor multivariate_descriptor;
  BMatrixNdConstf64                        gaussian_covariance;
  BMatrixNdf64                             gaussian_factor;
  real64                                   gaussian_mean[2]   = {1, -2};
  real64                                   gaussian_matrix[4] = {4, 1, 1, 9};
  real64                                   gaussian_point[2]  = {1, -2};
  real64                                   gaussian_workspace[6];
  real64                                   gaussian_lower[4];
  real64                                   gaussian_mean_copy[2];
  real64                                   gaussian_sample[2];
  BProbabilityCategorical                 *categorical;
  BProbabilityCategorical                 *invalid_categorical;
  BProbabilityCategoricalDescriptor        categorical_descriptor;
  BProbabilityCategoricalItem              categorical_item;
  uint64                                   weights[4]   = {50U, 0, 30U, 20U};
  uint64                                   excessive[2] = {UINT64_MAX_VAL, 1U};
  uint_large                               selected;
  BProbabilityDistributionDescriptor       descriptor;
  BProbabilityDistributionDescriptor       snapshot;
  BProbabilityDistribution                *model;
  BMathStatus                              status;
  BSpecialFunctionResult                   diagnostics;
  BCalculusResultf64                       quantile;
  NexusRandomGenerator                     generator;
  NexusRandomGenerator                     replay;
  NexusError                              *error;
  real64                                   value;
  real64                                   other;
  real64                                   lower;
  real64                                   upper;
  byte                                     tape[16] = {0};
  uint32                                   index;

  nexus_memory_object_clear(descriptor);
  descriptor.kind                                 = BPD_NORMAL;
  descriptor.parameters.normal.standard_deviation = 1;
  model                                           = NULL;
  status                                          = blaze_probability_distribution_create(&descriptor, &model);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS && model != NULL, "%s", "normal distribution creation failed");
  descriptor.parameters.normal.mean = 7;
  blaze_probability_distribution_descriptor_get(model, &snapshot);
  NEXUS_PROGRAM_ASSERT_ALWAYS(snapshot.parameters.normal.mean == 0, "%s", "model borrowed mutable parameters");
  descriptor.parameters.normal.standard_deviation = 0;
  status                                          = blaze_probability_distribution_parameters_set(model, &descriptor);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_INVALID_ARGUMENT, "%s", "zero deviation accepted");
  status = blaze_probability_distribution_density(model, 0, &value);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS && blaze_numerics_fabsf64(value - (1 / blaze_numerics_sqrtf64(BLAZE_NUMERICS_TAU_F64))) < 1e-14,
                              "%s", "normal density identity failed");
  status = blaze_probability_distribution_cdf(model, 0, 1e-14, 0, &lower, &upper, &diagnostics);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS && lower == 0.5 && upper == 0.5 && diagnostics.iterations == 0U, "%s",
                              "normal CDF identity failed");
  status = blaze_probability_distribution_quantile(model, 0.975, 1e-12, 1e-12, 512U, 1024U, &quantile);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS && blaze_numerics_fabsf64(quantile.value - 1.959963984540054) < 1e-10, "%s",
                              "normal quantile identity failed");
  nexus_random_generator_initialize_pcg32(&generator, 42U, 54U);
  nexus_random_generator_initialize_pcg32(&replay, 42U, 54U);
  for (index = 0; index < 64U; index++) {
    error = blaze_probability_distribution_sample(model, &generator, 128U, &value);
    NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && blaze_numerics_is_finitef64(value), "%s", "normal sample failed");
    error = blaze_probability_distribution_sample(model, &replay, 128U, &other);
    NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && value == other, "%s", "external RNG replay differed");
  }
  value = -77;
  nexus_random_generator_initialize_tape(&generator, NULL, 0);
  error = blaze_probability_distribution_sample(model, &generator, 8U, &value);
  while (error->contained_error != NULL) {
    error = error->contained_error;
  }
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_RANDOM_ERROR_TAPE_EXHAUSTED && value == -77, "%s", "RNG exhaustion was not propagated");
  nexus_random_generator_initialize_tape(&generator, tape, NEXUS_SIZEOF(tape));
  error = blaze_probability_distribution_sample(model, &generator, 2U, &value);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_BLAZE_ERROR_PROBABILITY_ITERATION_LIMIT && value == -77, "%s",
                              "open-uniform rejection budget failed");
  nexus_memory_object_clear(descriptor);
  descriptor.kind                       = BPD_UNIFORM;
  descriptor.parameters.uniform.minimum = -REAL64_MAX_VAL;
  descriptor.parameters.uniform.maximum = REAL64_MAX_VAL;
  status                                = blaze_probability_distribution_parameters_set(model, &descriptor);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS, "%s", "extended uniform width rejected");
  status = blaze_probability_distribution_cdf(model, 0, 1e-14, 0, &lower, &upper, &diagnostics);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS && lower == 0.5 && upper == 0.5, "%s", "extended uniform CDF failed");
  nexus_random_generator_initialize_tape(&generator, tape, 8U);
  error = blaze_probability_distribution_sample(model, &generator, 0, &value);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && value == -REAL64_MAX_VAL, "%s", "uniform RNG mapping failed");
  nexus_memory_object_clear(descriptor);
  descriptor.kind                        = BPD_EXPONENTIAL;
  descriptor.parameters.exponential.rate = 1;
  status                                 = blaze_probability_distribution_parameters_set(model, &descriptor);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS, "%s", "exponential parameters rejected");
  nexus_random_generator_initialize_tape(&generator, tape, 8U);
  error = blaze_probability_distribution_sample(model, &generator, 0, &value);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && value == 0, "%s", "exponential zero endpoint rejected");
  nexus_memory_object_clear(descriptor);
  descriptor.kind                  = BPD_BETA;
  descriptor.parameters.beta.alpha = 0.001;
  descriptor.parameters.beta.beta  = 0.001;
  status                           = blaze_probability_distribution_parameters_set(model, &descriptor);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS, "%s", "tiny beta shapes rejected");
  nexus_random_generator_initialize_pcg32(&generator, 97U, 54U);
  for (index = 0; index < 64U; index++) {
    error = blaze_probability_distribution_sample(model, &generator, 1024U, &value);
    NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && value >= 0 && value <= 1, "%s",
                                "gamma underflow destroyed beta sampling");
  }
  nexus_memory_object_clear(descriptor);
  descriptor.kind                            = BPD_BINOMIAL;
  descriptor.parameters.binomial.trials      = 10U;
  descriptor.parameters.binomial.probability = 0.5;
  status                                     = blaze_probability_distribution_parameters_set(model, &descriptor);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS, "%s", "binomial parameters rejected");
  status = blaze_probability_distribution_density(model, 5, &value);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS && blaze_numerics_fabsf64(value - (252.0 / 1024.0)) < 1e-14, "%s",
                              "binomial mass identity failed");
  status = blaze_probability_distribution_density(model, 5.5, &value);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS && value == 0, "%s", "noninteger binomial mass accepted");
  descriptor.parameters.binomial.trials      = 7U;
  descriptor.parameters.binomial.probability = 1;
  status                                     = blaze_probability_distribution_parameters_set(model, &descriptor);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS, "%s", "degenerate binomial parameters rejected");
  nexus_random_generator_initialize_tape(&generator, NULL, 0);
  error = blaze_probability_distribution_sample(model, &generator, 0, &value);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && value == 7, "%s", "degenerate law consumed randomness");
  status = blaze_probability_distribution_quantile(model, 0, 1e-12, 1e-12, 0, 0, &quantile);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS && quantile.value == 7 && quantile.evaluations == 0U, "%s", "degenerate quantile failed");
  descriptor.parameters.binomial.trials = (uint64)BLAZE_PROBABILITY_COUNT_MAX_F64 + 1U;
  status                                = blaze_probability_distribution_parameters_set(model, &descriptor);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_INVALID_ARGUMENT, "%s", "inexact real64 count range accepted");
  nexus_memory_object_clear(descriptor);
  descriptor.kind                    = BPD_POISSON;
  descriptor.parameters.poisson.rate = 4;
  status                             = blaze_probability_distribution_parameters_set(model, &descriptor);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS, "%s", "Poisson parameters rejected");
  status = blaze_probability_distribution_cdf(model, 2.9, 1e-14, 1024U, &lower, &upper, &diagnostics);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS && blaze_numerics_fabsf64(lower - (13 * blaze_numerics_expf64(-4))) < 1e-14, "%s",
                              "Poisson floored CDF failed");
  value  = -77;
  status = blaze_probability_distribution_density(model, BLAZE_PROBABILITY_COUNT_MAX_F64 + 1, &value);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_ROUNDOFF && value == -77, "%s", "oversized count corrupted output");
  quantile.value = -77;
  status         = blaze_probability_distribution_quantile(model, 0.9, 1e-12, 1e-12, 0, 1024U, &quantile);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_LIMIT && quantile.value == -77, "%s", "discrete search budget failed");
  error = blaze_probability_distribution_sample(model, &generator, 0, &value);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_BLAZE_ERROR_PROBABILITY_ITERATION_LIMIT && value == -77, "%s", "Poisson sampling budget failed");
  nexus_memory_object_clear(descriptor);
  descriptor.kind                             = BPD_GEOMETRIC;
  descriptor.parameters.geometric.probability = 0.5;
  status                                      = blaze_probability_distribution_parameters_set(model, &descriptor);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS, "%s", "geometric parameters rejected");
  nexus_random_generator_initialize_tape(&generator, tape, 8U);
  error = blaze_probability_distribution_sample(model, &generator, 0, &value);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && value == 0, "%s", "geometric zero-failure convention failed");
  nexus_memory_object_clear(descriptor);
  descriptor.kind                             = BPD_BERNOULLI;
  descriptor.parameters.bernoulli.probability = 0.1;
  status                                      = blaze_probability_distribution_parameters_set(model, &descriptor);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS, "%s", "Bernoulli parameters rejected");
  status = blaze_probability_distribution_quantile(model, 0.9, 1e-12, 1e-12, 0, 0, &quantile);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS && quantile.value == 1, "%s", "Bernoulli threshold lost the exact binary comparison");
  nexus_memory_object_clear(descriptor);
  descriptor.kind                            = BPD_BINOMIAL;
  descriptor.parameters.binomial.trials      = 2U;
  descriptor.parameters.binomial.probability = 0.9;
  status                                     = blaze_probability_distribution_parameters_set(model, &descriptor);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS, "%s", "near-jump binomial parameters rejected");
  quantile.value = -77;
  status         = blaze_probability_distribution_quantile(model, 0.01, 1e-12, 1e-12, 256U, 1024U, &quantile);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_ROUNDOFF && quantile.value == -77, "%s", "unresolved discrete CDF jump silently selected an integer");
  categorical = NULL;
  status      = blaze_probability_categorical_create(weights, 4U, &categorical);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS && categorical != NULL, "%s", "categorical construction failed");
  weights[0] = 0;
  status     = blaze_probability_categorical_item_get(categorical, 0, &categorical_item);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS && categorical_item.weight == 50U && categorical_item.probability == 0.5, "%s",
                              "categorical weights were borrowed");
  invalid_categorical = NULL;
  status              = blaze_probability_categorical_create(excessive, 2U, &invalid_categorical);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_INVALID_ARGUMENT && invalid_categorical == NULL, "%s", "categorical total overflow accepted");
  status = blaze_probability_categorical_weight_set(categorical, 0, UINT64_MAX_VAL);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_INVALID_ARGUMENT, "%s", "categorical replacement overflow accepted");
  blaze_probability_categorical_descriptor_get(categorical, &categorical_descriptor);
  NEXUS_PROGRAM_ASSERT_ALWAYS(categorical_descriptor.count == 4U && categorical_descriptor.total_weight == 100U, "%s",
                              "failed categorical mutation changed total");
  nexus_random_generator_initialize_tape(&generator, tape, 8U);
  error = blaze_probability_categorical_sample(categorical, &generator, &selected);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && selected == 0U, "%s", "categorical zero uniform failed");
  selected = 99U;
  nexus_random_generator_initialize_tape(&generator, NULL, 0);
  error = blaze_probability_categorical_sample(categorical, &generator, &selected);
  while (error->contained_error != NULL) {
    error = error->contained_error;
  }
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_RANDOM_ERROR_TAPE_EXHAUSTED && selected == 99U, "%s",
                              "categorical source failure lost its cause/output");
  status = blaze_probability_categorical_weight_set(categorical, 0, 0);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS, "%s", "categorical weight removal failed");
  status = blaze_probability_categorical_weight_set(categorical, 2U, 0);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS, "%s", "categorical second weight removal failed");
  error = blaze_probability_categorical_sample(categorical, &generator, &selected);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && selected == 3U, "%s", "deterministic category consumed randomness");
  status = blaze_probability_categorical_weight_set(categorical, 3U, 0);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_INVALID_ARGUMENT, "%s", "empty categorical support accepted");
  status = blaze_probability_categorical_item_get(categorical, 4U, &categorical_item);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_INVALID_ARGUMENT, "%s", "categorical upper bound was not rejected");
  blaze_probability_categorical_destroy(categorical);
  gaussian_covariance.elements   = gaussian_matrix;
  gaussian_covariance.rows       = 2U;
  gaussian_covariance.columns    = 2U;
  gaussian_covariance.row_stride = 2U;
  gaussian_covariance.capacity   = 4U;
  multivariate                   = NULL;
  status                         = blaze_probability_multivariate_normal_create(gaussian_mean, 2U, &gaussian_covariance, 0, &multivariate);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS && multivariate != NULL, "%s", "multivariate normal construction failed");
  blaze_probability_multivariate_normal_descriptor_get(multivariate, &multivariate_descriptor);
  NEXUS_PROGRAM_ASSERT_ALWAYS(multivariate_descriptor.dimension == 2U && multivariate_descriptor.parameter_scratch_count == 6U &&
                                  multivariate_descriptor.evaluation_scratch_count == 2U && multivariate_descriptor.sampling_scratch_count == 4U,
                              "%s", "multivariate scratch counts failed");
  gaussian_factor.elements   = gaussian_lower;
  gaussian_factor.rows       = 2U;
  gaussian_factor.columns    = 2U;
  gaussian_factor.row_stride = 2U;
  gaussian_factor.capacity   = 4U;
  gaussian_mean[0]           = 99;
  gaussian_matrix[0]         = 999;
  status                     = blaze_probability_multivariate_normal_factor_get(multivariate, gaussian_mean_copy, 2U, &gaussian_factor);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS && gaussian_mean_copy[0] == 1 && gaussian_lower[0] == 2 && gaussian_lower[1] == 0, "%s",
                              "multivariate normal borrowed input parameters");
  status = blaze_probability_multivariate_normal_log_density(multivariate, gaussian_point, 2U, gaussian_workspace, 6U, &value);
  other  = -blaze_numerics_logf64(BLAZE_NUMERICS_TAU_F64) - (0.5 * blaze_numerics_logf64(35));
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS && blaze_numerics_fabsf64(value - other) < 1e-14, "%s",
                              "multivariate normal mean likelihood failed");
  gaussian_mean[0]   = 5;
  gaussian_mean[1]   = 6;
  gaussian_matrix[0] = 1;
  gaussian_matrix[1] = 2;
  gaussian_matrix[2] = 2;
  gaussian_matrix[3] = 1;
  status = blaze_probability_multivariate_normal_parameters_set(multivariate, gaussian_mean, 2U, &gaussian_covariance, 0, gaussian_workspace, 6U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_NOT_POSITIVE_DEFINITE, "%s", "indefinite Gaussian covariance accepted");
  status = blaze_probability_multivariate_normal_log_density(multivariate, gaussian_point, 2U, gaussian_workspace, 6U, &value);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS && blaze_numerics_fabsf64(value - other) < 1e-14, "%s",
                              "failed Gaussian update corrupted the model");
  gaussian_matrix[1] = 0;
  gaussian_matrix[2] = 0;
  status = blaze_probability_multivariate_normal_parameters_set(multivariate, gaussian_mean, 2U, &gaussian_covariance, 0, gaussian_workspace, 6U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS, "%s", "Gaussian parameter scratch update failed");
  value  = -77;
  status = blaze_probability_multivariate_normal_log_density(multivariate, gaussian_point, 2U, gaussian_point, 2U, &value);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_OVERLAP && value == -77, "%s", "Gaussian evaluation accepted overlapping scratch");
  gaussian_workspace[0] = 123;
  status                = blaze_probability_multivariate_normal_density(multivariate, gaussian_point, 2U, gaussian_workspace, 6U, gaussian_workspace);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_OVERLAP && gaussian_workspace[0] == 123, "%s", "Gaussian density hid its scalar output overlap");
  gaussian_sample[0] = -77;
  gaussian_sample[1] = -88;
  nexus_random_generator_initialize_tape(&generator, NULL, 0);
  error = blaze_probability_multivariate_normal_sample(multivariate, &generator, 128U, gaussian_workspace, 6U, gaussian_sample, 2U);
  while (error->contained_error != NULL) {
    error = error->contained_error;
  }
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_RANDOM_ERROR_TAPE_EXHAUSTED && gaussian_sample[0] == -77 && gaussian_sample[1] == -88, "%s",
                              "Gaussian source exhaustion lost its chain/output");
  error = blaze_probability_multivariate_normal_sample(multivariate, &generator, 128U, gaussian_workspace, 3U, gaussian_sample, 2U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_BLAZE_ERROR_PROBABILITY_INVALID_ARGUMENT && gaussian_sample[0] == -77 &&
                                  gaussian_sample[1] == -88,
                              "%s", "Gaussian sampling scratch capacity failed");
  nexus_random_generator_initialize_pcg32(&generator, 73U, 54U);
  error = blaze_probability_multivariate_normal_sample(multivariate, &generator, 128U, gaussian_workspace, 6U, gaussian_sample, 2U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(error->code == GLOBAL_NEXUS_ERROR_SUCCESS && blaze_numerics_is_finitef64(gaussian_sample[0]) &&
                                  blaze_numerics_is_finitef64(gaussian_sample[1]),
                              "%s", "Gaussian sampled transform failed");
  blaze_probability_multivariate_normal_destroy(multivariate);
  blaze_probability_distribution_destroy(model);
  return 0;
}
