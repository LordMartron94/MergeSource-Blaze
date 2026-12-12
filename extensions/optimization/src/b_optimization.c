#include <nexus.h>

#include <blaze.h>

#include "../blaze_optimization.h"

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
  if (!nexus_memory_span_validate(parameters, count, NEXUS_SIZEOF(real64), &parameter_span) ||
      !nexus_memory_span_validate(gradient, count, NEXUS_SIZEOF(real64), &gradient_span) ||
      !nexus_memory_span_validate(workspace, count, NEXUS_SIZEOF(real64), &workspace_span)) {
    return BMS_INVALID_ARGUMENT;
  }
  if (nexus_memory_ranges_overlap(workspace, workspace_span, parameters, parameter_span) ||
      nexus_memory_ranges_overlap(workspace, workspace_span, gradient, gradient_span)) {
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
  if (!nexus_memory_span_validate(out_first, model->descriptor.dimension, NEXUS_SIZEOF(real64), &first_span) ||
      !nexus_memory_span_validate(out_second_root, model->descriptor.dimension, NEXUS_SIZEOF(real64), &second_span)) {
    return BMS_INVALID_ARGUMENT;
  }
  if (nexus_memory_ranges_overlap(out_first, first_span, out_second_root, second_span)) {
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
  if (!nexus_memory_span_validate(parameters, dimension, NEXUS_SIZEOF(real64), &parameter_span) ||
      !nexus_memory_span_validate(gradient, dimension, NEXUS_SIZEOF(real64), &gradient_span) ||
      !nexus_memory_span_validate(workspace, model->descriptor.workspace_count, NEXUS_SIZEOF(real64), &workspace_span)) {
    return BMS_INVALID_ARGUMENT;
  }
  if (nexus_memory_ranges_overlap(workspace, workspace_span, parameters, parameter_span) ||
      nexus_memory_ranges_overlap(workspace, workspace_span, gradient, gradient_span)) {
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

/* -------------------------------------------------------------------------- */
/* MINIMIZATION                                                               */
/* -------------------------------------------------------------------------- */

/* Sufficient decrease and curvature constants of the strong Wolfe conditions. */
#define B_OPTIMIZATION_DECREASE  1.0e-4
#define B_OPTIMIZATION_CURVATURE 0.9

/* Bisections after which a bracket is as narrow as real64 can express. */
#define B_OPTIMIZATION_ZOOM_LIMIT 64U

/* Shifts of a Hessian tried before giving up on making it positive definite. */
#define B_OPTIMIZATION_SHIFT_LIMIT 80U
#define B_OPTIMIZATION_SHIFT_FIRST 1.0e-3

/* One search: the problem, its budget and the point it stands on. */
typedef struct BOptimizationSearch {
  const BOptimizationProblem *problem;
  const BOptimizationOptions *options;
  real64                     *parameters;
  real64                     *gradient;
  real64                     *direction;
  real64                     *trial;
  real64                     *trial_gradient;
  real64                     *low_gradient;
  real64                      value;
  real64                      trial_value;
  uint_large                  evaluations;
  BMathStatus                 status; /* a callback's error */
} BOptimizationSearch;

static boolean b_optimization_are_finite(const real64 *values, uint_large count) {
  uint_large index;

  for (index = 0; index < count; index++) {
    if (!blaze_numerics_is_finitef64(values[index])) {
      return FALSE;
    }
  }

  return TRUE;
}

static real64 b_optimization_largest(const real64 *values, uint_large count) {
  real64     largest = 0;
  uint_large index;

  for (index = 0; index < count; index++) {
    largest = blaze_numerics_fmaxf64(largest, blaze_numerics_fabsf64(values[index]));
  }

  return largest;
}

/*
Evaluates at parameters + step * direction into the trial buffers and gives the slope
along the direction. FALSE when the budget or a callback ends the search; a point where
the function is not finite counts as infinitely high.
*/
static boolean b_optimization_probe(BOptimizationSearch *search, real64 step, real64 *out_slope) {
  uint_large dimension = search->problem->dimension;
  uint_large index;

  if (search->evaluations >= search->options->max_evaluations) {
    return FALSE;
  }

  for (index = 0; index < dimension; index++) {
    search->trial[index] = search->parameters[index] + (step * search->direction[index]);
  }

  search->evaluations++;
  search->status = search->problem->objective(search->trial, dimension, &search->trial_value, search->trial_gradient, search->problem->user_data);

  if (search->status != BMS_SUCCESS) {
    return FALSE;
  }

  if (!blaze_numerics_is_finitef64(search->trial_value) || !b_optimization_are_finite(search->trial_gradient, dimension)) {
    search->trial_value = BLAZE_NUMERICS_INFINITY_F64;
    *out_slope          = BLAZE_NUMERICS_INFINITY_F64;

    return TRUE;
  }

  *out_slope = blaze_kernel_dotf64(search->trial_gradient, search->direction, (size_t)dimension);

  return TRUE;
}

/*
The strong Wolfe line search of Nocedal and Wright (algorithms 3.5 and 3.6), with a
safeguarded quadratic step inside the bracket. On TRUE the trial buffers hold the
accepted point. When the curvature condition cannot be met, the best point that does
decrease enough is accepted.
*/
static boolean b_optimization_line_search(BOptimizationSearch *search, real64 slope, real64 first_step) {
  uint_large dimension  = search->problem->dimension;
  real64     low        = 0;
  real64     low_value  = search->value;
  real64     low_slope  = slope;
  real64     high       = 0;
  real64     high_value = 0;
  real64     step       = first_step;
  real64     trial_slope;
  boolean    bracketed = FALSE;
  uint32     zooms     = 0;

  for (;;) {
    if (!b_optimization_probe(search, step, &trial_slope)) {
      break;
    }

    if (search->trial_value > search->value + (B_OPTIMIZATION_DECREASE * step * slope) || (low > 0 && search->trial_value >= low_value)) {
      high       = step;
      high_value = search->trial_value;
      bracketed  = TRUE;
    } else {
      if (blaze_numerics_fabsf64(trial_slope) <= -B_OPTIMIZATION_CURVATURE * slope) {
        return TRUE;
      }

      if (bracketed ? trial_slope * (high - low) >= 0 : trial_slope >= 0) {
        high       = low;
        high_value = low_value;
        bracketed  = TRUE;
      }

      low       = step;
      low_value = search->trial_value;
      low_slope = trial_slope;
      nexus_memory_bytes_copy(search->trial_gradient, search->low_gradient, dimension * NEXUS_SIZEOF(real64));
    }

    if (!bracketed) {
      step *= 2;

      if (!blaze_numerics_is_finitef64(step)) {
        break;
      }

      continue;
    }

    if (++zooms > B_OPTIMIZATION_ZOOM_LIMIT) {
      break;
    }

    /* The minimum of the parabola through both ends and the low end's slope, kept off the ends. */
    {
      real64 width    = high - low;
      real64 bend     = high_value - low_value - (low_slope * width);
      real64 fraction = bend > 0 && blaze_numerics_is_finitef64(bend) ? -0.5 * low_slope * width / bend : 0.5;

      step = low + (blaze_numerics_clampf64(fraction, 0.1, 0.9) * width);
    }

    if (step == low || step == high) {
      break;
    }
  }

  if (search->status != BMS_SUCCESS || !(low > 0) || !(low_value < search->value)) {
    return FALSE;
  }

  {
    uint_large index;

    for (index = 0; index < dimension; index++) {
      search->trial[index] = search->parameters[index] + (low * search->direction[index]);
    }
  }

  nexus_memory_bytes_copy(search->low_gradient, search->trial_gradient, dimension * NEXUS_SIZEOF(real64));
  search->trial_value = low_value;

  return TRUE;
}

/* Cholesky of the symmetrized Hessian, shifted by a growing multiple of I until it succeeds. */
static boolean b_optimization_newton_direction(BOptimizationSearch *search, real64 *hessian, real64 *factor) {
  uint32            dimension = (uint32)search->problem->dimension;
  size_t            cells     = (size_t)dimension * dimension;
  real64            smallest  = BLAZE_NUMERICS_INFINITY_F64;
  real64            shift;
  BMatrixNdf64      matrix;
  BMatrixNdf64      right;
  BMatrixNdConstf64 factored;
  uint32            row;
  uint32            column;
  uint32            attempt;

  search->status = search->problem->hessian(search->parameters, dimension, hessian, search->problem->user_data);

  if (search->status != BMS_SUCCESS) {
    return FALSE;
  }

  if (!b_optimization_are_finite(hessian, cells)) {
    search->status = BMS_NONFINITE;
    return FALSE;
  }

  for (row = 0; row < dimension; row++) {
    for (column = 0; column < row; column++) {
      real64 mean = 0.5 * (hessian[((size_t)row * dimension) + column] + hessian[((size_t)column * dimension) + row]);

      hessian[((size_t)row * dimension) + column] = mean;
      hessian[((size_t)column * dimension) + row] = mean;
    }

    smallest = blaze_numerics_fminf64(smallest, hessian[((size_t)row * dimension) + row]);
  }

  shift = smallest > 0 ? 0 : B_OPTIMIZATION_SHIFT_FIRST - smallest;

  if (blaze_matrixndf64_view_make(factor, dimension, dimension, dimension, cells, &matrix) != BMS_SUCCESS ||
      blaze_matrixndf64_view_make(search->direction, dimension, 1U, 1U, dimension, &right) != BMS_SUCCESS) {
    search->status = BMS_INVALID_ARGUMENT;
    return FALSE;
  }

  for (attempt = 0; attempt < B_OPTIMIZATION_SHIFT_LIMIT; attempt++) {
    nexus_memory_bytes_copy(hessian, factor, cells * NEXUS_SIZEOF(real64));

    for (row = 0; row < dimension; row++) {
      factor[((size_t)row * dimension) + row] += shift;
    }

    if (blaze_matrixnd_cholesky_factorf64(&matrix, 0) == BMS_SUCCESS) {
      for (row = 0; row < dimension; row++) {
        search->direction[row] = -search->gradient[row];
      }

      blaze_matrixndf64_read_view_get(&matrix, &factored);

      return (boolean)(blaze_matrixnd_cholesky_solvef64(&factored, &right) == BMS_SUCCESS);
    }

    shift = blaze_numerics_fmaxf64(2 * shift, B_OPTIMIZATION_SHIFT_FIRST);
  }

  return FALSE;
}

/*
H becomes (I - r s y') H (I - r y s') + r s s' with r = 1 / y's, written as two updates
of each row. product receives H y.
*/
static void b_optimization_bfgs_update(real64 *inverse, const real64 *steps, const real64 *changes, real64 *product, uint32 dimension, real64 sy) {
  real64 rate = 1 / sy;
  real64 weight;
  uint32 row;

  blaze_kernel_matrix_vectorf64(inverse, dimension, changes, product, dimension, dimension);
  weight = rate * (1 + (rate * blaze_kernel_dotf64(changes, product, dimension)));

  for (row = 0; row < dimension; row++) {
    real64 *line = inverse + ((size_t)row * dimension);

    blaze_kernel_add_scaledf64(-rate * steps[row], product, line, dimension);
    blaze_kernel_add_scaledf64((weight * steps[row]) - (rate * product[row]), steps, line, dimension);
  }
}

/* The two-loop recursion: direction = -H g from the pairs kept, newest last. */
static void b_optimization_lbfgs_direction(BOptimizationSearch *search, const real64 *steps, const real64 *changes, const real64 *rates,
                                           real64 *alphas, uint32 memory, uint32 newest, uint32 kept) {
  size_t     dimension = (size_t)search->problem->dimension;
  real64    *direction = search->direction;
  uint32     age;
  uint_large index;

  for (index = 0; index < dimension; index++) {
    direction[index] = -search->gradient[index];
  }

  for (age = 0; age < kept; age++) {
    uint32 slot = (newest + memory - age) % memory;

    alphas[slot] = rates[slot] * blaze_kernel_dotf64(steps + (slot * dimension), direction, dimension);
    blaze_kernel_add_scaledf64(-alphas[slot], changes + (slot * dimension), direction, dimension);
  }

  if (kept > 0) {
    const real64 *last  = changes + (newest * dimension);
    real64        scale = 1 / (rates[newest] * blaze_kernel_dotf64(last, last, dimension));

    for (index = 0; index < dimension; index++) {
      direction[index] *= scale;
    }
  }

  for (age = kept; age > 0; age--) {
    uint32 slot = (newest + memory - (age - 1U)) % memory;
    real64 beta = rates[slot] * blaze_kernel_dotf64(changes + (slot * dimension), direction, dimension);

    blaze_kernel_add_scaledf64(alphas[slot] - beta, steps + (slot * dimension), direction, dimension);
  }
}

static BMathStatus b_optimization_finish(BOptimizationResult *result, const BOptimizationSearch *search, BOptimizationStop reason,
                                         BMathStatus status) {
  result->value         = search->value;
  result->gradient_norm = search->gradient == NULL ? BLAZE_NUMERICS_NAN_F64 : b_optimization_largest(search->gradient, search->problem->dimension);
  result->evaluations   = search->evaluations;
  result->reason        = reason;

  return status;
}

static BMathStatus b_optimization_descend(BOptimizationSearch *search, real64 *extra, BOptimizationResult *result) {
  const BOptimizationOptions *options        = search->options;
  uint_large                  dimension      = search->problem->dimension;
  real64                     *hessian        = extra;
  real64                     *factor         = extra;
  real64                     *inverse        = extra;
  real64                     *steps          = extra;
  real64                     *changes        = extra;
  real64                     *product        = NULL;
  real64                     *rates          = NULL;
  real64                     *alphas         = NULL;
  real64                      previous_step  = 0;
  real64                      previous_slope = 0;
  uint32                      memory         = options->memory;
  uint32                      newest         = 0;
  uint32                      kept           = 0;
  uint_large                  index;

  if (options->method == BOM_NEWTON) {
    factor = hessian + (dimension * dimension);
  } else if (options->method == BOM_BFGS) {
    steps   = inverse + (dimension * dimension);
    changes = steps + dimension;
    product = changes + dimension;
  } else if (options->method == BOM_LBFGS) {
    changes = steps + (memory * dimension);
    rates   = changes + (memory * dimension);
    alphas  = rates + memory;
  }

  for (result->iterations = 0;; result->iterations++) {
    real64 slope;
    real64 first_step;
    real64 moved;

    if (b_optimization_largest(search->gradient, dimension) <= options->gradient_tolerance) {
      return b_optimization_finish(result, search, BOS_GRADIENT, BMS_SUCCESS);
    }

    if (result->iterations >= options->max_iterations) {
      return b_optimization_finish(result, search, BOS_ITERATIONS, BMS_LIMIT);
    }

    if (options->method == BOM_NEWTON) {
      if (!b_optimization_newton_direction(search, hessian, factor)) {
        return b_optimization_finish(result, search, search->status != BMS_SUCCESS ? BOS_CALLBACK : BOS_LINE_SEARCH,
                                     search->status != BMS_SUCCESS ? search->status : BMS_ROUNDOFF);
      }
    } else if (options->method == BOM_BFGS && kept > 0) {
      blaze_kernel_matrix_vectorf64(inverse, dimension, search->gradient, search->direction, (uint32)dimension, (uint32)dimension);

      for (index = 0; index < dimension; index++) {
        search->direction[index] = -search->direction[index];
      }
    } else if (options->method == BOM_LBFGS) {
      b_optimization_lbfgs_direction(search, steps, changes, rates, alphas, memory, newest, kept);
    } else {
      for (index = 0; index < dimension; index++) {
        search->direction[index] = -search->gradient[index];
      }
    }

    slope = blaze_kernel_dotf64(search->gradient, search->direction, (size_t)dimension);

    /* A direction that does not go down means the curvature estimate is spent: start it over. */
    if (!(slope < 0)) {
      kept = 0;

      for (index = 0; index < dimension; index++) {
        search->direction[index] = -search->gradient[index];
      }

      slope = blaze_kernel_dotf64(search->gradient, search->direction, (size_t)dimension);
    }

    if (options->method == BOM_NEWTON || kept > 0) {
      first_step = 1;
    } else if (previous_step > 0) {
      first_step = previous_step * previous_slope / slope;
    } else {
      first_step = options->initial_step / blaze_numerics_sqrtf64(-slope);
    }

    if (!blaze_numerics_is_finitef64(first_step) || !(first_step > 0)) {
      first_step = 1;
    }

    if (!b_optimization_line_search(search, slope, first_step)) {
      if (search->status != BMS_SUCCESS) {
        return b_optimization_finish(result, search, BOS_CALLBACK, search->status);
      }

      if (search->evaluations >= options->max_evaluations) {
        return b_optimization_finish(result, search, BOS_EVALUATIONS, BMS_LIMIT);
      }

      return b_optimization_finish(result, search, BOS_LINE_SEARCH, BMS_ROUNDOFF);
    }

    moved = 0;

    for (index = 0; index < dimension; index++) {
      moved = blaze_numerics_fmaxf64(moved, blaze_numerics_fabsf64(search->trial[index] - search->parameters[index]));
    }

    previous_slope = slope;
    previous_step  = moved / blaze_numerics_fmaxf64(b_optimization_largest(search->direction, dimension), REAL64_MIN_VAL);

    if (options->method == BOM_BFGS || options->method == BOM_LBFGS) {
      uint32  slot = kept == 0 ? 0 : (newest + 1U) % memory;
      real64 *new_s;
      real64 *new_y;
      real64  sy;

      new_s = options->method == BOM_BFGS ? steps : steps + (slot * dimension);
      new_y = options->method == BOM_BFGS ? changes : changes + (slot * dimension);

      for (index = 0; index < dimension; index++) {
        new_s[index] = search->trial[index] - search->parameters[index];
        new_y[index] = search->trial_gradient[index] - search->gradient[index];
      }

      sy = blaze_kernel_dotf64(new_s, new_y, (size_t)dimension);

      /* Without positive curvature along the step the estimate would stop being positive definite. */
      if (sy > 0 && blaze_numerics_is_finitef64(1 / sy)) {
        if (options->method == BOM_BFGS) {
          if (kept == 0) {
            real64 scale = sy / blaze_kernel_dotf64(new_y, new_y, (size_t)dimension);

            for (index = 0; index < dimension * dimension; index++) {
              inverse[index] = 0;
            }

            for (index = 0; index < dimension; index++) {
              inverse[(index * dimension) + index] = scale;
            }
          }

          b_optimization_bfgs_update(inverse, new_s, new_y, product, (uint32)dimension, sy);
          kept = 1;
        } else {
          rates[slot] = 1 / sy;
          newest      = slot;
          kept        = kept < memory ? kept + 1U : memory;
        }
      }
    }

    nexus_memory_bytes_copy(search->trial, search->parameters, dimension * NEXUS_SIZEOF(real64));
    nexus_memory_bytes_copy(search->trial_gradient, search->gradient, dimension * NEXUS_SIZEOF(real64));
    search->value = search->trial_value;

    if (moved <= options->step_tolerance * blaze_numerics_fmaxf64(1, b_optimization_largest(search->parameters, dimension))) {
      if (options->step_tolerance > 0) {
        result->iterations++;
        return b_optimization_finish(result, search, BOS_STEP, BMS_SUCCESS);
      }
    }
  }
}

/* The value at point, infinitely high where it is not finite. FALSE ends the search. */
static boolean b_optimization_value(BOptimizationSearch *search, const real64 *point, real64 *out_value) {
  if (search->evaluations >= search->options->max_evaluations) {
    return FALSE;
  }

  search->evaluations++;
  search->status = search->problem->objective(point, search->problem->dimension, out_value, NULL, search->problem->user_data);

  if (search->status != BMS_SUCCESS) {
    return FALSE;
  }

  if (!blaze_numerics_is_finitef64(*out_value)) {
    *out_value = BLAZE_NUMERICS_INFINITY_F64;
  }

  return TRUE;
}

/*
Nelder and Mead's simplex with the dimension-dependent coefficients of Gao and Han
(2012). vertices holds dimension + 1 points row by row.
*/
static BMathStatus b_optimization_simplex(BOptimizationSearch *search, real64 *vertices, BOptimizationResult *result) {
  const BOptimizationOptions *options   = search->options;
  size_t                      dimension = (size_t)search->problem->dimension;
  size_t                      points    = dimension + 1U;
  real64                     *values    = vertices + (points * dimension);
  real64                     *centroid  = values + points;
  real64                     *reflected = centroid + dimension;
  real64                     *probe     = reflected + dimension;
  real64                      size      = dimension > 1U ? (real64)dimension : 2.0;
  real64                      grow      = 1 + (2 / size);
  real64                      contract  = 0.75 - (1 / (2 * size));
  real64                      shrink    = 1 - (1 / size);
  size_t                      best      = 0;
  BOptimizationStop           reason    = BOS_SIMPLEX;
  BMathStatus                 status    = BMS_SUCCESS;
  size_t                      point;
  size_t                      index;

  values[0] = search->value;

  for (point = 0; point < points; point++) {
    real64 *vertex = vertices + (point * dimension);

    nexus_memory_bytes_copy(search->parameters, vertex, dimension * NEXUS_SIZEOF(real64));

    if (point > 0) {
      vertex[point - 1U] += options->initial_step;

      if (!b_optimization_value(search, vertex, &values[point])) {
        /* The simplex is incomplete: keep the best of what was built. */
        points = point;
        goto stopped;
      }
    }
  }

  for (result->iterations = 0;; result->iterations++) {
    size_t  worst  = 0;
    size_t  second = 0;
    real64  spread = 0;
    real64  width  = 0;
    real64  reflected_value;
    real64  probe_value;
    real64 *far;

    best = 0;

    for (point = 1; point < points; point++) {
      if (values[point] < values[best]) {
        best = point;
      }

      if (values[point] >= values[worst]) {
        worst = point;
      }
    }

    second = best;

    for (point = 0; point < points; point++) {
      if (point != worst && values[point] >= values[second]) {
        second = point;
      }

      spread = blaze_numerics_fmaxf64(spread, blaze_numerics_fabsf64(values[point] - values[best]));

      for (index = 0; index < dimension; index++) {
        width = blaze_numerics_fmaxf64(width, blaze_numerics_fabsf64(vertices[(point * dimension) + index] - vertices[(best * dimension) + index]));
      }
    }

    if (spread <= options->value_tolerance &&
        width <= options->step_tolerance * blaze_numerics_fmaxf64(1, b_optimization_largest(vertices + (best * dimension), dimension))) {
      break;
    }

    if (result->iterations >= options->max_iterations) {
      reason = BOS_ITERATIONS;
      status = BMS_LIMIT;
      break;
    }

    far = vertices + (worst * dimension);

    for (index = 0; index < dimension; index++) {
      real64 sum = 0;

      for (point = 0; point < points; point++) {
        sum += vertices[(point * dimension) + index];
      }

      centroid[index]  = (sum - far[index]) / (real64)dimension;
      reflected[index] = centroid[index] + (centroid[index] - far[index]);
    }

    if (!b_optimization_value(search, reflected, &reflected_value)) {
      goto stopped;
    }

    if (reflected_value < values[best]) {
      for (index = 0; index < dimension; index++) {
        probe[index] = centroid[index] + (grow * (reflected[index] - centroid[index]));
      }

      if (!b_optimization_value(search, probe, &probe_value)) {
        goto stopped;
      }

      nexus_memory_bytes_copy(probe_value < reflected_value ? probe : reflected, far, dimension * NEXUS_SIZEOF(real64));
      values[worst] = probe_value < reflected_value ? probe_value : reflected_value;
    } else if (reflected_value < values[second]) {
      nexus_memory_bytes_copy(reflected, far, dimension * NEXUS_SIZEOF(real64));
      values[worst] = reflected_value;
    } else {
      /* Contract towards the reflected point when it improved on the worst, else towards the worst. */
      const real64 *towards = reflected_value < values[worst] ? reflected : far;

      for (index = 0; index < dimension; index++) {
        probe[index] = centroid[index] + (contract * (towards[index] - centroid[index]));
      }

      if (!b_optimization_value(search, probe, &probe_value)) {
        goto stopped;
      }

      if (probe_value < blaze_numerics_fminf64(reflected_value, values[worst])) {
        nexus_memory_bytes_copy(probe, far, dimension * NEXUS_SIZEOF(real64));
        values[worst] = probe_value;
      } else {
        for (point = 0; point < points; point++) {
          real64 *vertex = vertices + (point * dimension);

          if (point == best) {
            continue;
          }

          for (index = 0; index < dimension; index++) {
            vertex[index] = vertices[(best * dimension) + index] + (shrink * (vertex[index] - vertices[(best * dimension) + index]));
          }

          if (!b_optimization_value(search, vertex, &values[point])) {
            /* This vertex moved without a value: it must not be picked. */
            values[point] = BLAZE_NUMERICS_INFINITY_F64;
            goto stopped;
          }
        }
      }
    }
  }

  goto finished;

stopped:
  reason = search->status != BMS_SUCCESS ? BOS_CALLBACK : BOS_EVALUATIONS;
  status = search->status != BMS_SUCCESS ? search->status : BMS_LIMIT;

finished:
  best = 0;

  for (point = 1; point < points; point++) {
    if (values[point] < values[best]) {
      best = point;
    }
  }

  nexus_memory_bytes_copy(vertices + (best * dimension), search->parameters, dimension * NEXUS_SIZEOF(real64));
  search->value = values[best];

  return b_optimization_finish(result, search, reason, status);
}

BMathStatus blaze_optimization_minimize_workspace_count_get(uint_large dimension, const BOptimizationOptions *options, uint_large *out_count) {
  uint_large base;
  uint_large squares = 0;
  uint_large extra   = 0;

  NEXUS_PROGRAM_PRECONDITION(options != NULL && out_count != NULL, "%s", "options and count output must not be NULL");

  /* Dense methods hold dimension squared elements; 2^31 keeps every size below within 64 bits. */
  if (dimension == 0 || dimension > (uint_large)1U << 31U) {
    return BMS_INVALID_ARGUMENT;
  }

  switch (options->method) {
  case BOM_GRADIENT_DESCENT:
    base = 5U;
    break;
  case BOM_NEWTON:
    base    = 5U;
    squares = 2U;
    break;
  case BOM_BFGS:
    base    = 8U;
    squares = 1U;
    break;
  case BOM_LBFGS:
    if (options->memory == 0 || options->memory > 1U << 16U || dimension > (uint_large)1U << 31U) {
      return BMS_INVALID_ARGUMENT;
    }

    base  = 5U + (2U * (uint_large)options->memory);
    extra = 2U * (uint_large)options->memory;
    break;
  case BOM_NELDER_MEAD:
    base    = 5U;
    squares = 1U;
    extra   = 1U;
    break;
  default:
    return BMS_INVALID_ARGUMENT;
  }

  *out_count = (base * dimension) + (squares * dimension * dimension) + extra;

  return BMS_SUCCESS;
}

BMathStatus blaze_optimization_minimize(const BOptimizationProblem *problem, const BOptimizationOptions *options, real64 *parameters,
                                        real64 *workspace, uint_large workspace_capacity, BOptimizationResult *out_result) {
  BOptimizationSearch search;
  uint_large          required;
  uint_large          dimension;
  size_t              parameter_span;
  size_t              workspace_span;
  boolean             simplex;
  BMathStatus         status;

  NEXUS_PROGRAM_PRECONDITION(problem != NULL && problem->objective != NULL && options != NULL && parameters != NULL && workspace != NULL &&
                                 out_result != NULL,
                             "%s", "minimization arguments must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(options->method != BOM_NEWTON || problem->hessian != NULL, "%s", "Newton needs a Hessian");

  dimension = problem->dimension;
  status    = blaze_optimization_minimize_workspace_count_get(dimension, options, &required);

  if (status != BMS_SUCCESS) {
    return status;
  }

  simplex = (boolean)(options->method == BOM_NELDER_MEAD);

  if (!(options->step_tolerance >= 0) || !(options->initial_step > 0) || !blaze_numerics_is_finitef64(options->initial_step) ||
      options->max_iterations == 0 || options->max_evaluations == 0 ||
      (simplex ? !(options->value_tolerance >= 0) : !(options->gradient_tolerance >= 0))) {
    return BMS_INVALID_ARGUMENT;
  }

  if (workspace_capacity < required) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  if (!nexus_memory_span_validate(parameters, dimension, NEXUS_SIZEOF(real64), &parameter_span) ||
      !nexus_memory_span_validate(workspace, required, NEXUS_SIZEOF(real64), &workspace_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (nexus_memory_ranges_overlap(parameters, parameter_span, workspace, workspace_span)) {
    return BMS_OVERLAP;
  }

  search.problem        = problem;
  search.options        = options;
  search.parameters     = parameters;
  search.gradient       = simplex ? NULL : workspace;
  search.direction      = workspace + dimension;
  search.trial          = workspace + (2U * dimension);
  search.trial_gradient = workspace + (3U * dimension);
  search.low_gradient   = workspace + (4U * dimension);
  search.value          = BLAZE_NUMERICS_NAN_F64;
  search.evaluations    = 1;
  search.status         = BMS_SUCCESS;

  out_result->iterations = 0;
  search.status          = problem->objective(parameters, dimension, &search.value, search.gradient, problem->user_data);

  if (search.status != BMS_SUCCESS) {
    search.gradient = NULL;
    return b_optimization_finish(out_result, &search, BOS_CALLBACK, search.status);
  }

  if (!blaze_numerics_is_finitef64(search.value) || (!simplex && !b_optimization_are_finite(search.gradient, dimension))) {
    return b_optimization_finish(out_result, &search, BOS_CALLBACK, BMS_NONFINITE);
  }

  return simplex ? b_optimization_simplex(&search, workspace, out_result) : b_optimization_descend(&search, workspace + (5U * dimension), out_result);
}

/* Damping beyond which a step no longer moves the parameters at all. */
#define B_OPTIMIZATION_DAMPING_LIMIT 1.0e32

/* Below this the damping rows stop separating columns that repeat each other. */
#define B_OPTIMIZATION_DAMPING_FLOOR 1.0e-20

/* A diagonal of R this small against the largest is rounding noise, not rank. */
#define B_OPTIMIZATION_RANK_CUTOFF 1.0e-12

/* The shortest Gauss-Newton step tried, as a fraction of the full one. */
#define B_OPTIMIZATION_SHORTEST_STEP 1.0e-10

BMathStatus blaze_optimization_least_squares_workspace_count_get(uint_large dimension, uint_large residual_count, uint_large *out_count) {
  uint_large rows;

  NEXUS_PROGRAM_PRECONDITION(out_count != NULL, "%s", "count output must not be NULL");

  if (dimension == 0 || residual_count < dimension || residual_count > (uint_large)1U << 30U) {
    return BMS_INVALID_ARGUMENT;
  }

  rows = residual_count + dimension;

  /* Two Jacobians, the augmented matrix and right side, and QR scratch; then the vectors. */
  *out_count = (2U * residual_count * dimension) + (rows * dimension) + (2U * rows) + (2U * residual_count) + (7U * dimension);

  return BMS_SUCCESS;
}

BMathStatus blaze_optimization_least_squares_solve(const BOptimizationLeastSquaresProblem *problem, const BOptimizationLeastSquaresOptions *options,
                                                   real64 *parameters, real64 *workspace, uint_large workspace_capacity,
                                                   BOptimizationResult *out_result) {
  uint_large        dimension;
  uint_large        residual_count;
  uint_large        required;
  uint_large        rows;
  size_t            parameter_span;
  size_t            workspace_span;
  real64           *jacobian;
  real64           *trial_jacobian;
  real64           *augmented;
  real64           *right;
  real64           *scratch;
  real64           *residuals;
  real64           *trial_residuals;
  real64           *gradient;
  real64           *scale;
  real64           *step;
  real64           *trial;
  real64           *tau;
  uint32           *permutation;
  BMatrixNdf64      matrix;
  BMatrixNdf64      column;
  BMatrixNdf64      solution;
  BMatrixNdConstf64 factored;
  BMatrixNdConstf64 column_view;
  real64            damping;
  real64            cutoff;
  real64            growth = 2;
  real64            cost;
  uint_large        evaluations = 0;
  boolean           gauss_newton;
  BMathStatus       status;
  uint_large        row;
  uint_large        index;

  NEXUS_PROGRAM_PRECONDITION(problem != NULL && problem->residuals != NULL && options != NULL && parameters != NULL && workspace != NULL &&
                                 out_result != NULL,
                             "%s", "least squares arguments must not be NULL");

  dimension      = problem->dimension;
  residual_count = problem->residual_count;
  status         = blaze_optimization_least_squares_workspace_count_get(dimension, residual_count, &required);

  if (status != BMS_SUCCESS) {
    return status;
  }

  gauss_newton = (boolean)(options->method == BOL_GAUSS_NEWTON);

  if ((!gauss_newton && options->method != BOL_LEVENBERG_MARQUARDT) || !(options->gradient_tolerance >= 0) || !(options->step_tolerance >= 0) ||
      (!gauss_newton && (!(options->initial_damping > 0) || !blaze_numerics_is_finitef64(options->initial_damping))) ||
      options->max_iterations == 0 || options->max_evaluations == 0) {
    return BMS_INVALID_ARGUMENT;
  }

  if (workspace_capacity < required) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  if (!nexus_memory_span_validate(parameters, dimension, NEXUS_SIZEOF(real64), &parameter_span) ||
      !nexus_memory_span_validate(workspace, required, NEXUS_SIZEOF(real64), &workspace_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (nexus_memory_ranges_overlap(parameters, parameter_span, workspace, workspace_span)) {
    return BMS_OVERLAP;
  }

  rows            = residual_count + dimension;
  jacobian        = workspace;
  trial_jacobian  = jacobian + (residual_count * dimension);
  augmented       = trial_jacobian + (residual_count * dimension);
  right           = augmented + (rows * dimension);
  scratch         = right + rows; /* rows + dimension entries */
  residuals       = scratch + rows + dimension;
  trial_residuals = residuals + residual_count;
  gradient        = trial_residuals + residual_count;
  scale           = gradient + dimension;
  step            = scale + dimension;
  trial           = step + dimension;
  tau             = trial + dimension;
  permutation     = (uint32 *)(void *)(tau + dimension);
  damping         = gauss_newton ? 0 : options->initial_damping;
  cutoff          = gauss_newton ? B_OPTIMIZATION_RANK_CUTOFF : 0;

  if (blaze_matrixndf64_view_make(augmented, (uint32)rows, (uint32)dimension, (size_t)dimension, (size_t)rows * dimension, &matrix) != BMS_SUCCESS ||
      blaze_matrixndf64_view_make(right, (uint32)rows, 1U, 1U, (size_t)rows, &column) != BMS_SUCCESS ||
      blaze_matrixndf64_view_make(step, (uint32)dimension, 1U, 1U, (size_t)dimension, &solution) != BMS_SUCCESS) {
    return BMS_INVALID_ARGUMENT;
  }

  out_result->iterations    = 0;
  out_result->evaluations   = 1;
  out_result->value         = BLAZE_NUMERICS_NAN_F64;
  out_result->gradient_norm = BLAZE_NUMERICS_NAN_F64;
  out_result->reason        = BOS_CALLBACK;
  status                    = problem->residuals(parameters, dimension, residuals, jacobian, residual_count, problem->user_data);

  if (status != BMS_SUCCESS) {
    return status;
  }

  if (!b_optimization_are_finite(residuals, residual_count) || !b_optimization_are_finite(jacobian, residual_count * dimension)) {
    return BMS_NONFINITE;
  }

  evaluations = 1;
  cost        = 0.5 * blaze_kernel_dotf64(residuals, residuals, (size_t)residual_count);

  for (index = 0; index < dimension; index++) {
    scale[index] = 0;
  }

  for (;;) {
    real64 *column_norms = trial; /* free until the step is taken */
    real64  predicted;
    real64  trial_cost;
    real64  fraction = 1;
    real64  descent;
    uint32  rank;

    for (index = 0; index < dimension; index++) {
      gradient[index]     = 0;
      column_norms[index] = 0;
    }

    for (row = 0; row < residual_count; row++) {
      const real64 *line = jacobian + (row * dimension);

      blaze_kernel_add_scaledf64(residuals[row], line, gradient, (size_t)dimension);

      for (index = 0; index < dimension; index++) {
        column_norms[index] += line[index] * line[index];
      }
    }

    for (index = 0; index < dimension; index++) {
      scale[index] = blaze_numerics_fmaxf64(scale[index], blaze_numerics_sqrtf64(column_norms[index]));
    }

    out_result->value         = cost;
    out_result->gradient_norm = b_optimization_largest(gradient, dimension);
    out_result->evaluations   = evaluations;

    if (out_result->gradient_norm <= options->gradient_tolerance) {
      out_result->reason = BOS_GRADIENT;
      return BMS_SUCCESS;
    }

    if (out_result->iterations >= options->max_iterations) {
      out_result->reason = BOS_ITERATIONS;
      return BMS_LIMIT;
    }

    /* Damping is raised until a step lowers the cost. */
    for (;;) {
      real64 root = blaze_numerics_sqrtf64(damping);

      nexus_memory_bytes_copy(jacobian, augmented, residual_count * dimension * NEXUS_SIZEOF(real64));
      nexus_memory_bytes_clear(augmented + (residual_count * dimension), dimension * dimension * NEXUS_SIZEOF(real64));

      for (index = 0; index < dimension; index++) {
        augmented[((residual_count + index) * dimension) + index] = root * (scale[index] > 0 ? scale[index] : 1);
      }

      for (row = 0; row < rows; row++) {
        right[row] = row < residual_count ? -residuals[row] : 0;
      }

      status = blaze_matrixnd_qr_factorf64(&matrix, tau, (size_t)dimension, permutation, (size_t)dimension, cutoff, &rank);

      if (status == BMS_SUCCESS) {
        blaze_matrixndf64_read_view_get(&matrix, &factored);
        blaze_matrixndf64_read_view_get(&column, &column_view);
        status = blaze_matrixnd_qr_solvef64(&factored, tau, (size_t)dimension, permutation, (size_t)dimension, cutoff, &column_view, &solution,
                                            scratch, (size_t)(rows + dimension));
      }

      /* More damping makes the system full rank; Gauss-Newton has none to add. */
      if (status == BMS_SINGULAR && !gauss_newton && damping < B_OPTIMIZATION_DAMPING_LIMIT) {
        damping *= growth;
        growth *= 2;
        continue;
      }

      if (status != BMS_SUCCESS) {
        out_result->reason = BOS_LINE_SEARCH;
        return status;
      }

      if (options->step_tolerance > 0 && b_optimization_largest(step, dimension) <=
                                             options->step_tolerance * blaze_numerics_fmaxf64(1, b_optimization_largest(parameters, dimension))) {
        out_result->reason = BOS_STEP;
        return BMS_SUCCESS;
      }

      descent = blaze_kernel_dotf64(gradient, step, (size_t)dimension);

      if (evaluations >= options->max_evaluations) {
        out_result->reason = BOS_EVALUATIONS;
        return BMS_LIMIT;
      }

      for (index = 0; index < dimension; index++) {
        trial[index] = parameters[index] + (fraction * step[index]);
      }

      out_result->evaluations = ++evaluations;
      status                  = problem->residuals(trial, dimension, trial_residuals, trial_jacobian, residual_count, problem->user_data);

      if (status != BMS_SUCCESS) {
        out_result->reason = BOS_CALLBACK;
        return status;
      }

      trial_cost = b_optimization_are_finite(trial_residuals, residual_count) && b_optimization_are_finite(trial_jacobian, residual_count * dimension)
                       ? 0.5 * blaze_kernel_dotf64(trial_residuals, trial_residuals, (size_t)residual_count)
                       : BLAZE_NUMERICS_INFINITY_F64;

      if (gauss_newton) {
        /* The same step shortened: retry without factoring again. */
        while (!(trial_cost <= cost + (B_OPTIMIZATION_DECREASE * fraction * descent)) || !(trial_cost < cost)) {
          fraction *= 0.5;

          if (fraction < B_OPTIMIZATION_SHORTEST_STEP) {
            out_result->reason = BOS_LINE_SEARCH;
            return BMS_ROUNDOFF;
          }

          if (evaluations >= options->max_evaluations) {
            out_result->reason = BOS_EVALUATIONS;
            return BMS_LIMIT;
          }

          for (index = 0; index < dimension; index++) {
            trial[index] = parameters[index] + (fraction * step[index]);
          }

          out_result->evaluations = ++evaluations;
          status                  = problem->residuals(trial, dimension, trial_residuals, trial_jacobian, residual_count, problem->user_data);

          if (status != BMS_SUCCESS) {
            out_result->reason = BOS_CALLBACK;
            return status;
          }

          trial_cost =
              b_optimization_are_finite(trial_residuals, residual_count) && b_optimization_are_finite(trial_jacobian, residual_count * dimension)
                  ? 0.5 * blaze_kernel_dotf64(trial_residuals, trial_residuals, (size_t)residual_count)
                  : BLAZE_NUMERICS_INFINITY_F64;
        }

        break;
      }

      /* What the linear model promised: half of step' (damping D^2 step - gradient). */
      predicted = -descent;

      for (index = 0; index < dimension; index++) {
        real64 width = scale[index] > 0 ? scale[index] : 1;

        predicted += damping * width * width * step[index] * step[index];
      }

      predicted *= 0.5;

      if (trial_cost < cost && predicted > 0) {
        real64 gain  = (cost - trial_cost) / predicted;
        real64 shape = (2 * gain) - 1;

        damping *= blaze_numerics_fmaxf64(1.0 / 3.0, 1 - (shape * shape * shape));
        damping = blaze_numerics_fmaxf64(damping, B_OPTIMIZATION_DAMPING_FLOOR);
        growth  = 2;
        break;
      }

      damping *= growth;
      growth *= 2;

      if (!(damping < B_OPTIMIZATION_DAMPING_LIMIT)) {
        out_result->reason = BOS_LINE_SEARCH;
        return BMS_ROUNDOFF;
      }
    }

    nexus_memory_bytes_copy(trial, parameters, dimension * NEXUS_SIZEOF(real64));
    nexus_memory_bytes_copy(trial_residuals, residuals, residual_count * NEXUS_SIZEOF(real64));
    nexus_memory_bytes_copy(trial_jacobian, jacobian, residual_count * dimension * NEXUS_SIZEOF(real64));
    cost = trial_cost;
    out_result->iterations++;
  }
}
