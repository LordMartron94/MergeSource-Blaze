#include <nexus.h>

#include "../blaze.h"
#include "./b_internal.h"

BMathStatus blaze_optimization_gradient_step(real64 *parameters, const real64 *gradient, uint_large count, real64 learning_rate, real64 *workspace,
                                             uint_large workspace_capacity) {
  size_t     parameter_span;
  size_t     gradient_span;
  size_t     workspace_span;
  real64     value;
  uint_large index;
  NEXUS_PROGRAM_PRECONDITION(count == 0 || (parameters != NULL && gradient != NULL && workspace != NULL), "%s",
                             "nonempty gradient update storage must not be NULL");
  if (!blaze_numerics_is_finitef64(learning_rate) || learning_rate < 0) {
    return BMS_INVALID_ARGUMENT;
  }
  if (workspace_capacity < count) {
    return BMS_WORKSPACE_TOO_SMALL;
  }
  if (!b_matrixnd_array_span_validate(parameters, count, NEXUS_SIZEOF(real64), &parameter_span) ||
      !b_matrixnd_array_span_validate(gradient, count, NEXUS_SIZEOF(real64), &gradient_span) ||
      !b_matrixnd_array_span_validate(workspace, count, NEXUS_SIZEOF(real64), &workspace_span)) {
    return BMS_INVALID_ARGUMENT;
  }
  if (b_matrixnd_ranges_overlap(workspace, workspace_span, parameters, parameter_span) ||
      b_matrixnd_ranges_overlap(workspace, workspace_span, gradient, gradient_span)) {
    return BMS_OVERLAP;
  }
  for (index = 0; index < count; index++) {
    if (!blaze_numerics_is_finitef64(parameters[index]) || !blaze_numerics_is_finitef64(gradient[index])) {
      return BMS_NONFINITE;
    }
    value =
        learning_rate == 0 || gradient[index] == 0 ? parameters[index] : blaze_numerics_fmaf64(-learning_rate, gradient[index], parameters[index]);
    if (!blaze_numerics_is_finitef64(value)) {
      return BMS_NONFINITE;
    }
    workspace[index] = value;
  }
  if (count != 0) {
    nexus_memory_bytes_copy(workspace, parameters, parameter_span);
  }
  return BMS_SUCCESS;
}

struct BOptimizationAdam {
  BOptimizationAdamDescriptor descriptor;
  real64                     *moments;
  real64                      first_log;
  real64                      second_log;
  real64                      second_root_decay;
  real64                      second_root_innovation;
};

BMathStatus blaze_optimization_adam_create(uint_large dimension, real64 first_decay, real64 second_decay, real64 epsilon,
                                           BOptimizationAdam **out_model) {
  BOptimizationAdam *model;
  NEXUS_PROGRAM_PRECONDITION(out_model != NULL, "%s", "Adam output handle must not be NULL");
  if (dimension == 0 || dimension > UINT_LARGE_MAX_VAL / (3U * NEXUS_SIZEOF(real64)) || !blaze_numerics_is_finitef64(first_decay) ||
      first_decay < 0 || first_decay >= 1 || !blaze_numerics_is_finitef64(second_decay) || second_decay < 0 || second_decay >= 1 ||
      !blaze_numerics_is_finitef64(epsilon) || epsilon <= 0) {
    return BMS_INVALID_ARGUMENT;
  }
  model                             = (BOptimizationAdam *)nexus_memory_allocate(NEXUS_SIZEOF(*model));
  model->descriptor.dimension       = dimension;
  model->descriptor.first_decay     = first_decay;
  model->descriptor.second_decay    = second_decay;
  model->descriptor.epsilon         = epsilon;
  model->descriptor.steps           = 0;
  model->descriptor.workspace_count = 3U * dimension;
  model->moments                    = (real64 *)nexus_memory_allocate(2U * dimension * NEXUS_SIZEOF(real64));
  nexus_memory_bytes_clear(model->moments, 2U * dimension * NEXUS_SIZEOF(real64));
  model->first_log              = first_decay == 0 ? 0 : blaze_numerics_logf64(first_decay);
  model->second_log             = second_decay == 0 ? 0 : blaze_numerics_logf64(second_decay);
  model->second_root_decay      = blaze_numerics_sqrtf64(second_decay);
  model->second_root_innovation = blaze_numerics_sqrtf64(1 - second_decay);
  *out_model                    = model;
  return BMS_SUCCESS;
}

void blaze_optimization_adam_reset(BOptimizationAdam *model) {
  NEXUS_PROGRAM_PRECONDITION(model != NULL, "%s", "Adam model must not be NULL");
  nexus_memory_bytes_clear(model->moments, 2U * model->descriptor.dimension * NEXUS_SIZEOF(real64));
  model->descriptor.steps = 0;
}

void blaze_optimization_adam_descriptor_get(const BOptimizationAdam *model, BOptimizationAdamDescriptor *out) {
  NEXUS_PROGRAM_PRECONDITION(model != NULL && out != NULL, "%s", "Adam descriptor storage must not be NULL");
  *out = model->descriptor;
}

void blaze_optimization_adam_destroy(BOptimizationAdam *model) {
  NEXUS_PROGRAM_PRECONDITION(model != NULL, "%s", "Adam model must not be NULL");
  nexus_memory_deallocate(model->moments);
  nexus_memory_deallocate(model);
}

BMathStatus blaze_optimization_adam_moments_get(const BOptimizationAdam *model, real64 *out_first, uint_large first_capacity, real64 *out_second_root,
                                                uint_large second_capacity) {
  size_t first_span;
  size_t second_span;
  NEXUS_PROGRAM_PRECONDITION(model != NULL && out_first != NULL && out_second_root != NULL, "%s", "Adam moment outputs must not be NULL");
  if (first_capacity < model->descriptor.dimension || second_capacity < model->descriptor.dimension) {
    return BMS_WORKSPACE_TOO_SMALL;
  }
  if (!b_matrixnd_array_span_validate(out_first, model->descriptor.dimension, NEXUS_SIZEOF(real64), &first_span) ||
      !b_matrixnd_array_span_validate(out_second_root, model->descriptor.dimension, NEXUS_SIZEOF(real64), &second_span)) {
    return BMS_INVALID_ARGUMENT;
  }
  if (b_matrixnd_ranges_overlap(out_first, first_span, out_second_root, second_span)) {
    return BMS_OVERLAP;
  }
  nexus_memory_bytes_copy(model->moments, out_first, first_span);
  nexus_memory_bytes_copy(model->moments + model->descriptor.dimension, out_second_root, second_span);
  return BMS_SUCCESS;
}

BMathStatus blaze_optimization_adam_step(BOptimizationAdam *model, real64 *parameters, uint_large parameter_capacity, const real64 *gradient,
                                         uint_large gradient_capacity, real64 learning_rate, real64 *workspace, uint_large workspace_capacity) {
  size_t     parameter_span;
  size_t     gradient_span;
  size_t     workspace_span;
  uint_large dimension;
  uint_large index;
  uint64     steps;
  real64     first_bias;
  real64     second_root_bias;
  real64     first;
  real64     first_weight;
  boolean    use_innovation;
  real64     root;
  real64     scale;
  real64     denominator;
  real64     direction;
  real64     value;
  real64     old_first;
  real64     old_root;
  real64     first_decay;
  real64     second_decay;
  real64     epsilon;
  real64     root_decay;
  real64     root_innovation;
  NEXUS_PROGRAM_PRECONDITION(model != NULL && parameters != NULL && gradient != NULL && workspace != NULL, "%s",
                             "Adam update storage must not be NULL");
  dimension = model->descriptor.dimension;
  if (!blaze_numerics_is_finitef64(learning_rate) || learning_rate < 0) {
    return BMS_INVALID_ARGUMENT;
  }
  if (parameter_capacity < dimension || gradient_capacity < dimension || workspace_capacity < model->descriptor.workspace_count) {
    return BMS_WORKSPACE_TOO_SMALL;
  }
  if (!b_matrixnd_array_span_validate(parameters, dimension, NEXUS_SIZEOF(real64), &parameter_span) ||
      !b_matrixnd_array_span_validate(gradient, dimension, NEXUS_SIZEOF(real64), &gradient_span) ||
      !b_matrixnd_array_span_validate(workspace, model->descriptor.workspace_count, NEXUS_SIZEOF(real64), &workspace_span)) {
    return BMS_INVALID_ARGUMENT;
  }
  if (b_matrixnd_ranges_overlap(workspace, workspace_span, parameters, parameter_span) ||
      b_matrixnd_ranges_overlap(workspace, workspace_span, gradient, gradient_span)) {
    return BMS_OVERLAP;
  }
  if (model->descriptor.steps == UINT64_MAX_VAL) {
    return BMS_LIMIT;
  }
  steps            = model->descriptor.steps + 1U;
  first_bias       = model->descriptor.first_decay == 0 ? 1 : -blaze_numerics_expm1f64((real64)steps * model->first_log);
  second_root_bias = model->descriptor.second_decay == 0 ? 1 : blaze_numerics_sqrtf64(-blaze_numerics_expm1f64((real64)steps * model->second_log));
  use_innovation   = model->descriptor.first_decay >= 0.5;
  first_weight     = use_innovation ? 1 - model->descriptor.first_decay : model->descriptor.first_decay;
  first_decay      = model->descriptor.first_decay;
  second_decay     = model->descriptor.second_decay;
  epsilon          = model->descriptor.epsilon;
  root_decay       = model->second_root_decay;
  root_innovation  = model->second_root_innovation;
  for (index = 0; index < dimension; index++) {
    if (!blaze_numerics_is_finitef64(parameters[index]) || !blaze_numerics_is_finitef64(gradient[index])) {
      return BMS_NONFINITE;
    }
    old_first = model->moments[index];
    old_root  = model->moments[dimension + index];
    first     = use_innovation ? blaze_numerics_lerpf64(old_first, gradient[index], first_weight)
                               : blaze_numerics_lerpf64(gradient[index], old_first, first_weight);
    root      = blaze_numerics_hypotf64(root_decay * old_root, root_innovation * gradient[index]);
    if (!blaze_numerics_is_finitef64(first) || !blaze_numerics_is_finitef64(root)) {
      return BMS_NONFINITE;
    }
    if ((root == 0 && (gradient[index] != 0 || (old_root != 0 && second_decay != 0))) ||
        (first == 0 && ((gradient[index] != 0 && old_first == 0) || (gradient[index] == 0 && old_first != 0 && first_decay != 0)))) {
      return BMS_ROUNDOFF;
    }
    value = parameters[index];
    if (learning_rate != 0 && first != 0) {
      scale       = blaze_numerics_fmaxf64(root, epsilon);
      denominator = (root / scale) + ((epsilon / scale) * second_root_bias);
      direction   = ((first / scale) / denominator) * (second_root_bias / first_bias);
      if (!blaze_numerics_is_finitef64(direction)) {
        return BMS_NONFINITE;
      }
      if (direction == 0) {
        return BMS_ROUNDOFF;
      }
      value = blaze_numerics_fmaf64(-learning_rate, direction, value);
      if (!blaze_numerics_is_finitef64(value)) {
        return BMS_NONFINITE;
      }
    }
    workspace[index]                    = value;
    workspace[dimension + index]        = first;
    workspace[(2U * dimension) + index] = root;
  }
  nexus_memory_bytes_copy(workspace, parameters, parameter_span);
  nexus_memory_bytes_copy(workspace + dimension, model->moments, 2U * parameter_span);
  model->descriptor.steps = steps;
  return BMS_SUCCESS;
}
