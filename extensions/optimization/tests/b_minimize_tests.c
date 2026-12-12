#include <nexus.h>

#include <blaze.h>

#include "../blaze_optimization.h"

#define DIMENSIONS 10U
#define SCRATCH    1024U

#define CHECK(condition) NEXUS_PROGRAM_ASSERT_ALWAYS((condition), "%s", #condition)

/* What the callbacks count and how they can be told to misbehave. */
typedef struct BTestProblem {
  uint_large calls;
  uint_large fail_at; /* the call that reports an error; 0 for never */
  real64     sign;    /* -1 makes the gradient point uphill */
} BTestProblem;

/* The chained Rosenbrock function; its minimum is 0 at all ones. */
static BMathStatus b_test_rosenbrock(const real64 *x, uint_large count, real64 *out_value, real64 *out_gradient, void *user_data) {
  BTestProblem *problem = (BTestProblem *)user_data;
  real64        value   = 0;
  uint_large    i;

  if (++problem->calls == problem->fail_at) {
    return BMS_SINGULAR;
  }

  if (out_gradient != NULL) {
    for (i = 0; i < count; i++) {
      out_gradient[i] = 0;
    }
  }

  for (i = 0; i + 1U < count; i++) {
    real64 valley = x[i + 1U] - (x[i] * x[i]);
    real64 along  = 1 - x[i];

    value += (100 * valley * valley) + (along * along);

    if (out_gradient != NULL) {
      out_gradient[i] += problem->sign * ((-400 * x[i] * valley) - (2 * along));
      out_gradient[i + 1U] += problem->sign * (200 * valley);
    }
  }

  *out_value = value;

  return BMS_SUCCESS;
}

static BMathStatus b_test_rosenbrock_hessian(const real64 *x, uint_large count, real64 *out_hessian, void *user_data) {
  uint_large i;

  (void)user_data;

  for (i = 0; i < count * count; i++) {
    out_hessian[i] = 0;
  }

  for (i = 0; i + 1U < count; i++) {
    out_hessian[(i * count) + i] += (1200 * x[i] * x[i]) - (400 * x[i + 1U]) + 2;
    out_hessian[((i + 1U) * count) + i + 1U] += 200;
    out_hessian[(i * count) + i + 1U] += -400 * x[i];
    out_hessian[((i + 1U) * count) + i] += -400 * x[i];
  }

  return BMS_SUCCESS;
}

/* x - log x, minimum at 1, undefined left of 0. */
static BMathStatus b_test_barrier(const real64 *x, uint_large count, real64 *out_value, real64 *out_gradient, void *user_data) {
  (void)count;
  (void)user_data;
  *out_value = x[0] - blaze_numerics_logf64(x[0]);

  if (out_gradient != NULL) {
    out_gradient[0] = 1 - (1 / x[0]);
  }

  return BMS_SUCCESS;
}

/* A ridge-shaped function with no gradient at its minimum (1, -2). */
static BMathStatus b_test_absolute(const real64 *x, uint_large count, real64 *out_value, real64 *out_gradient, /* NOLINT: the callback's signature */
                                   void *user_data) {
  (void)count;
  (void)user_data;
  CHECK(out_gradient == NULL);
  *out_value = blaze_numerics_fabsf64(x[0] - 1) + (2 * blaze_numerics_fabsf64(x[1] + 2));

  return BMS_SUCCESS;
}

static BOptimizationOptions b_test_options(BOptimizationMethod method) {
  BOptimizationOptions options;

  options.method             = method;
  options.gradient_tolerance = 1e-8;
  options.step_tolerance     = method == BOM_NELDER_MEAD ? 1e-9 : 0;
  options.value_tolerance    = 1e-12;
  options.initial_step       = 0.5;
  options.max_iterations     = 200000U;
  options.max_evaluations    = 1000000U;
  options.memory             = 8U;

  return options;
}

static BMathStatus b_test_minimize(const BOptimizationProblem *problem, const BOptimizationOptions *options, real64 *parameters,
                                   BOptimizationResult *result) {
  static real64 scratch[SCRATCH];
  uint_large    required = 0;

  CHECK(blaze_optimization_minimize_workspace_count_get(problem->dimension, options, &required) == BMS_SUCCESS && required <= SCRATCH);

  return blaze_optimization_minimize(problem, options, parameters, scratch, required, result);
}

static void b_test_rosenbrock_methods(void) {
  static const BOptimizationMethod methods[] = {BOM_GRADIENT_DESCENT, BOM_NEWTON, BOM_BFGS, BOM_LBFGS, BOM_NELDER_MEAD};
  uint32                           which;
  uint_large                       dimension;

  for (which = 0; which < 5U; which++) {
    for (dimension = 2; dimension <= DIMENSIONS; dimension += 4U) {
      BTestProblem         state   = {0, 0, 1};
      BOptimizationProblem problem = {b_test_rosenbrock, b_test_rosenbrock_hessian, NULL, 0};
      BOptimizationOptions options = b_test_options(methods[which]);
      BOptimizationResult  result;
      real64               parameters[DIMENSIONS];
      BMathStatus          status;
      uint_large           i;

      /* The simplex is a low-dimensional method, and steepest descent crawls along a long valley. */
      if (dimension > 2U && (methods[which] == BOM_NELDER_MEAD || methods[which] == BOM_GRADIENT_DESCENT)) {
        continue;
      }

      problem.user_data = &state;
      problem.dimension = dimension;

      /* In four or more dimensions the usual start can end in the second, local minimum. */
      for (i = 0; i < dimension; i++) {
        parameters[i] = 0.5;

        if (dimension == 2U) {
          parameters[i] = i == 1U ? 1 : -1.2;
        }
      }

      if (methods[which] == BOM_GRADIENT_DESCENT) {
        options.gradient_tolerance = 1e-6;
      }

      status = b_test_minimize(&problem, &options, parameters, &result);

      NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS && result.value < 1e-9, "method %u dimension %u status %d reason %d value %g",
                                  (uint32)methods[which], (uint32)dimension, (int)status, (int)result.reason, result.value);
      CHECK(result.evaluations == state.calls);

      for (i = 0; i < dimension; i++) {
        CHECK(blaze_numerics_fabsf64(parameters[i] - 1) < 1e-4);
      }
    }
  }
}

static void b_test_limits(void) {
  BTestProblem         state   = {0, 0, 1};
  BOptimizationProblem problem = {b_test_rosenbrock, b_test_rosenbrock_hessian, NULL, 2U};
  BOptimizationOptions options = b_test_options(BOM_BFGS);
  BOptimizationResult  result;
  real64               parameters[2] = {-1.2, 1};
  real64               scratch[64];

  problem.user_data      = &state;
  options.max_iterations = 2U;
  CHECK(b_test_minimize(&problem, &options, parameters, &result) == BMS_LIMIT && result.reason == BOS_ITERATIONS && result.iterations == 2U);
  CHECK(result.value < 24.2);

  options                 = b_test_options(BOM_LBFGS);
  options.max_evaluations = 3U;
  state.calls             = 0;
  CHECK(b_test_minimize(&problem, &options, parameters, &result) == BMS_LIMIT && result.reason == BOS_EVALUATIONS && result.evaluations <= 3U);

  options       = b_test_options(BOM_NELDER_MEAD);
  state.calls   = 0;
  state.fail_at = 7U;
  CHECK(b_test_minimize(&problem, &options, parameters, &result) == BMS_SINGULAR && result.reason == BOS_CALLBACK);

  options       = b_test_options(BOM_BFGS);
  state.calls   = 0;
  state.fail_at = 4U;
  CHECK(b_test_minimize(&problem, &options, parameters, &result) == BMS_SINGULAR && result.reason == BOS_CALLBACK);

  /* A gradient that points uphill leaves no acceptable step, and the start untouched. */
  state.fail_at = 0;
  state.sign    = -1;
  parameters[0] = -1.2;
  parameters[1] = 1;
  CHECK(b_test_minimize(&problem, &options, parameters, &result) == BMS_ROUNDOFF && result.reason == BOS_LINE_SEARCH);
  CHECK(parameters[0] == -1.2 && parameters[1] == 1);

  state.sign = 1;
  CHECK(blaze_optimization_minimize(&problem, &options, parameters, scratch, 3U, &result) == BMS_WORKSPACE_TOO_SMALL);
  CHECK(blaze_optimization_minimize(&problem, &options, scratch, scratch, 64U, &result) == BMS_OVERLAP);
  options.initial_step = 0;
  CHECK(blaze_optimization_minimize(&problem, &options, parameters, scratch, 64U, &result) == BMS_INVALID_ARGUMENT);
  options        = b_test_options(BOM_LBFGS);
  options.memory = 0;
  CHECK(blaze_optimization_minimize(&problem, &options, parameters, scratch, 64U, &result) == BMS_INVALID_ARGUMENT);
  options       = b_test_options(BOM_BFGS);
  parameters[0] = BLAZE_NUMERICS_NAN_F64;
  CHECK(blaze_optimization_minimize(&problem, &options, parameters, scratch, 64U, &result) == BMS_NONFINITE);
}

static void b_test_undefined_regions(void) {
  static const BOptimizationMethod methods[] = {BOM_GRADIENT_DESCENT, BOM_BFGS, BOM_LBFGS, BOM_NELDER_MEAD};
  uint32                           which;

  for (which = 0; which < 4U; which++) {
    BOptimizationProblem problem = {b_test_barrier, NULL, NULL, 1U};
    BOptimizationOptions options = b_test_options(methods[which]);
    BOptimizationResult  result;
    real64               parameters[1] = {5};

    /* A first step long enough to land where the function is undefined. */
    options.initial_step = 40;
    CHECK(b_test_minimize(&problem, &options, parameters, &result) == BMS_SUCCESS);
    CHECK(blaze_numerics_fabsf64(parameters[0] - 1) < 1e-5 && blaze_numerics_fabsf64(result.value - 1) < 1e-9);
  }
}

static void b_test_nonsmooth(void) {
  BOptimizationProblem problem = {b_test_absolute, NULL, NULL, 2U};
  BOptimizationOptions options = b_test_options(BOM_NELDER_MEAD);
  BOptimizationResult  result;
  real64               parameters[2] = {7, 7};

  CHECK(b_test_minimize(&problem, &options, parameters, &result) == BMS_SUCCESS && result.reason == BOS_SIMPLEX);
  CHECK(blaze_numerics_fabsf64(parameters[0] - 1) < 1e-6 && blaze_numerics_fabsf64(parameters[1] + 2) < 1e-6);
  CHECK(blaze_numerics_is_nanf64(result.gradient_norm));
}

int main(void) {
  b_test_rosenbrock_methods();
  b_test_limits();
  b_test_undefined_regions();
  b_test_nonsmooth();

  return 0;
}
