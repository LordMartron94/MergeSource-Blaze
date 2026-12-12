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

/* Rosenbrock's function as two residuals. */
static BMathStatus b_test_valley(const real64 *x, uint_large dimension, real64 *out_residuals, real64 *out_jacobian, uint_large residual_count,
                                 void *user_data) {
  BTestProblem *problem = (BTestProblem *)user_data;

  CHECK(dimension == 2U && residual_count == 2U);

  if (++problem->calls == problem->fail_at) {
    return BMS_SINGULAR;
  }

  out_residuals[0] = 10 * (x[1] - (x[0] * x[0]));
  out_residuals[1] = 1 - x[0];

  if (out_jacobian != NULL) {
    out_jacobian[0] = -20 * x[0];
    out_jacobian[1] = 10;
    out_jacobian[2] = -1;
    out_jacobian[3] = 0;
  }

  return BMS_SUCCESS;
}

#define SAMPLES 40U

/* y = 2.5 exp(-1.3 t) + 0.5 at forty times, with a small fixed disturbance. */
static BMathStatus b_test_decay(const real64 *x, uint_large dimension, real64 *out_residuals, real64 *out_jacobian, uint_large residual_count,
                                void *user_data) {
  uint_large i;

  (void)user_data;
  CHECK(dimension == 3U && residual_count == SAMPLES);

  for (i = 0; i < residual_count; i++) {
    real64 time     = (real64)i * 0.1;
    real64 observed = (2.5 * blaze_numerics_expf64(-1.3 * time)) + 0.5 + (((i % 3U) == 0U ? 0.002 : -0.001));
    real64 decayed  = blaze_numerics_expf64(x[1] * time);

    out_residuals[i] = (x[0] * decayed) + x[2] - observed;

    if (out_jacobian != NULL) {
      out_jacobian[i * 3U]        = decayed;
      out_jacobian[(i * 3U) + 1U] = x[0] * time * decayed;
      out_jacobian[(i * 3U) + 2U] = 1;
    }
  }

  return BMS_SUCCESS;
}

/* A fit where two parameters do the same thing, so the Jacobian has rank 1. */
static BMathStatus b_test_redundant(const real64 *x, uint_large dimension, real64 *out_residuals, real64 *out_jacobian, uint_large residual_count,
                                    void *user_data) {
  uint_large i;

  (void)user_data;
  (void)dimension;

  for (i = 0; i < residual_count; i++) {
    out_residuals[i] = x[0] + x[1] - (real64)i;

    if (out_jacobian != NULL) {
      out_jacobian[i * 2U]        = 1;
      out_jacobian[(i * 2U) + 1U] = 1;
    }
  }

  return BMS_SUCCESS;
}

static void b_test_least_squares(void) {
  static real64                    scratch[SCRATCH];
  BTestProblem                     state = {0, 0, 1};
  BOptimizationLeastSquaresProblem problem;
  BOptimizationLeastSquaresOptions options = {BOL_LEVENBERG_MARQUARDT, 1e-10, 0, 1e-3, 200U, 1000U};
  BOptimizationResult              result;
  uint_large                       required = 0;
  uint32                           method;

  for (method = 0; method < 2U; method++) {
    real64 valley[2] = {-1.2, 1};
    real64 decay[3]  = {1, -1, 0};

    options.method         = method == 0U ? BOL_GAUSS_NEWTON : BOL_LEVENBERG_MARQUARDT;
    problem.residuals      = b_test_valley;
    problem.user_data      = &state;
    problem.dimension      = 2U;
    problem.residual_count = 2U;
    state.calls            = 0;
    CHECK(blaze_optimization_least_squares_solve(&problem, &options, valley, scratch, SCRATCH, &result) == BMS_SUCCESS);
    CHECK(blaze_numerics_fabsf64(valley[0] - 1) < 1e-8 && blaze_numerics_fabsf64(valley[1] - 1) < 1e-8 && result.value < 1e-16);
    CHECK(result.evaluations == state.calls);

    problem.residuals      = b_test_decay;
    problem.dimension      = 3U;
    problem.residual_count = SAMPLES;
    CHECK(blaze_optimization_least_squares_workspace_count_get(3U, SAMPLES, &required) == BMS_SUCCESS && required <= SCRATCH);
    options.gradient_tolerance = 1e-9;
    CHECK(blaze_optimization_least_squares_solve(&problem, &options, decay, scratch, required, &result) == BMS_SUCCESS);
    CHECK(blaze_numerics_fabsf64(decay[0] - 2.5) < 0.01 && blaze_numerics_fabsf64(decay[1] + 1.3) < 0.01 &&
          blaze_numerics_fabsf64(decay[2] - 0.5) < 0.01);
  }

  /* Damping carries Levenberg-Marquardt through a rank-deficient fit; Gauss-Newton says so. */
  {
    real64 pair[2] = {0, 0};

    problem.residuals      = b_test_redundant;
    problem.dimension      = 2U;
    problem.residual_count = 5U;
    options.method         = BOL_LEVENBERG_MARQUARDT;
    CHECK(blaze_optimization_least_squares_solve(&problem, &options, pair, scratch, SCRATCH, &result) == BMS_SUCCESS);
    CHECK(blaze_numerics_fabsf64(pair[0] + pair[1] - 2) < 1e-6 && blaze_numerics_fabsf64(result.value - 5) < 1e-9);

    options.method = BOL_GAUSS_NEWTON;
    pair[0]        = 0;
    pair[1]        = 0;
    CHECK(blaze_optimization_least_squares_solve(&problem, &options, pair, scratch, SCRATCH, &result) == BMS_SINGULAR);
  }

  {
    real64 valley[2] = {-1.2, 1};

    problem.residuals       = b_test_valley;
    problem.dimension       = 2U;
    problem.residual_count  = 2U;
    options.method          = BOL_LEVENBERG_MARQUARDT;
    options.max_evaluations = 3U;
    state.calls             = 0;
    CHECK(blaze_optimization_least_squares_solve(&problem, &options, valley, scratch, SCRATCH, &result) == BMS_LIMIT &&
          result.reason == BOS_EVALUATIONS);
    options.max_evaluations = 1000U;
    state.calls             = 0;
    state.fail_at           = 3U;
    CHECK(blaze_optimization_least_squares_solve(&problem, &options, valley, scratch, SCRATCH, &result) == BMS_SINGULAR &&
          result.reason == BOS_CALLBACK);
    state.fail_at = 0;
    CHECK(blaze_optimization_least_squares_solve(&problem, &options, valley, scratch, 4U, &result) == BMS_WORKSPACE_TOO_SMALL);
    CHECK(blaze_optimization_least_squares_solve(&problem, &options, scratch, scratch, SCRATCH, &result) == BMS_OVERLAP);
    problem.residual_count = 1U;
    CHECK(blaze_optimization_least_squares_solve(&problem, &options, valley, scratch, SCRATCH, &result) == BMS_INVALID_ARGUMENT);
  }
}

int main(void) {
  b_test_rosenbrock_methods();
  b_test_limits();
  b_test_undefined_regions();
  b_test_nonsmooth();
  b_test_least_squares();

  return 0;
}
