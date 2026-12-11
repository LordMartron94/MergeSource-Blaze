#include <nexus.h>

#include "../blaze.h"

int main(void) {
  BProbabilityCategorical           *categorical;
  BProbabilityCategorical           *invalid_categorical;
  BProbabilityCategoricalDescriptor  categorical_descriptor;
  BProbabilityCategoricalItem        categorical_item;
  uint64                             weights[4]   = {50U, 0, 30U, 20U};
  uint64                             excessive[2] = {UINT64_MAX_VAL, 1U};
  uint_large                         selected;
  BProbabilityDistributionDescriptor descriptor;
  BProbabilityDistributionDescriptor snapshot;
  BProbabilityDistribution          *model;
  BMathStatus                        status;
  BSpecialFunctionResult             diagnostics;
  BCalculusResultf64                 quantile;
  NexusRandomGenerator               generator;
  NexusRandomGenerator               replay;
  NexusError                        *error;
  real64                             value;
  real64                             other;
  real64                             lower;
  real64                             upper;
  byte                               tape[16] = {0};
  uint32                             index;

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
  blaze_probability_distribution_destroy(model);
  return 0;
}
