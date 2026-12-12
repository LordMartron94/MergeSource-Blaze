#include <nexus.h>

#include <blaze.h>

#include "../blaze_optimization.h"

int main(void) {
  BOptimizationAdam          *model;
  BOptimizationAdamDescriptor descriptor;
  BMathStatus                 status;
  real64                      parameters[2] = {1, -2};
  real64                      gradient[2]   = {4, -8};
  real64                      first[2];
  real64                      root[2];
  real64                      workspace[6];

  status = blaze_optimization_gradient_step(parameters, gradient, 2U, 0.25, workspace, 2U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS && parameters[0] == 0 && parameters[1] == 0, "%s", "analytic gradient step failed");

  status = blaze_optimization_gradient_step(parameters, gradient, 2U, 0.25, workspace, 1U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_WORKSPACE_TOO_SMALL && parameters[0] == 0, "%s", "short gradient scratch accepted");

  status = blaze_optimization_gradient_step(parameters, gradient, 2U, -1, workspace, 2U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_INVALID_ARGUMENT && parameters[1] == 0, "%s", "negative learning rate accepted");

  status = blaze_optimization_gradient_step(parameters, gradient, 2U, 0.25, parameters, 2U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_OVERLAP, "%s", "aliased gradient scratch accepted");

  model  = NULL;
  status = blaze_optimization_adam_create(2U, 1, 0.999, 1e-8, &model);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_INVALID_ARGUMENT && model == NULL, "%s", "unit Adam decay accepted");

  status = blaze_optimization_adam_create(2U, 0.9, 0.999, 1e-8, &model);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS, "%s", "Adam creation failed");

  /* The first bias-corrected Adam step moves every coordinate by the learning rate. */
  status = blaze_optimization_adam_step(model, parameters, 2U, gradient, 2U, 0.5, workspace, 6U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS && blaze_numerics_fabsf64(parameters[0] + 0.5) < 1e-7 &&
                                  blaze_numerics_fabsf64(parameters[1] - 0.5) < 1e-7,
                              "%s", "analytic first Adam step failed");

  status = blaze_optimization_adam_moments_get(model, first, 2U, root, 2U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS && blaze_numerics_fabsf64(first[0] - 0.4) < 1e-12 &&
                                  blaze_numerics_fabsf64(root[1] - (8 * blaze_numerics_sqrtf64(0.001))) < 1e-12,
                              "%s", "Adam moment snapshot failed");

  status = blaze_optimization_adam_step(model, parameters, 2U, gradient, 2U, 0.5, workspace, 5U);
  blaze_optimization_adam_descriptor_get(model, &descriptor);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_WORKSPACE_TOO_SMALL && descriptor.steps == 1U && descriptor.workspace_count == 6U, "%s",
                              "failed Adam step advanced state");

  blaze_optimization_adam_reset(model);
  blaze_optimization_adam_descriptor_get(model, &descriptor);
  status = blaze_optimization_adam_moments_get(model, first, 2U, root, 2U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS && descriptor.steps == 0 && first[0] == 0 && root[1] == 0, "%s", "Adam reset failed");

  blaze_optimization_adam_destroy(model);

  return 0;
}
