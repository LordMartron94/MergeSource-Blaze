#include <nexus.h>

#include <blaze.h>
#include <blaze_optimization.h>

#include "../blaze_learning.h"

#define ROWS    50U
#define COLUMNS 3U
#define SCRATCH 4096U

#define CHECK(condition) NEXUS_PROGRAM_ASSERT_ALWAYS((condition), "%s", #condition)

static real64 b_test_scratch[SCRATCH];

/* Deterministic features in [-1, 1], unrelated columns. */
static void b_test_features(real64 *observations) {
  uint32 state = 1U;
  uint32 index;

  for (index = 0; index < ROWS * COLUMNS; index++) {
    state               = (state * 1103515245U) + 12345U;
    observations[index] = ((real64)(state >> 16U) / 32767.5) - 1;
  }
}

static BMatrixNdConstf64 b_test_view(const real64 *elements, uint32 rows, uint32 columns) {
  BMatrixNdConstf64 view;

  CHECK(blaze_matrixndf64_const_view_make(elements, rows, columns, columns, (size_t)rows * columns, &view) == BMS_SUCCESS);

  return view;
}

static void b_test_linear(void) {
  static const real64 truth[COLUMNS] = {2, -3, 0.5};
  real64              features[ROWS * COLUMNS];
  real64              targets[ROWS];
  real64              fitted[ROWS];
  real64              coefficients[COLUMNS];
  real64              intercept;
  BMatrixNdConstf64   view;
  uint32              row;
  uint32              column;

  b_test_features(features);
  view = b_test_view(features, ROWS, COLUMNS);

  CHECK(blaze_regression_linear_predict(&view, truth, 4, targets) == BMS_SUCCESS);
  CHECK(blaze_regression_linear_fit(&view, targets, 0, TRUE, coefficients, &intercept, b_test_scratch, SCRATCH) == BMS_SUCCESS);
  CHECK(blaze_numerics_fabsf64(intercept - 4) < 1e-10);

  for (column = 0; column < COLUMNS; column++) {
    CHECK(blaze_numerics_fabsf64(coefficients[column] - truth[column]) < 1e-10);
  }

  /* Ridge: at its minimum, X'r equals penalty times the coefficients. */
  CHECK(blaze_regression_linear_fit(&view, targets, 7, TRUE, coefficients, &intercept, b_test_scratch, SCRATCH) == BMS_SUCCESS);
  CHECK(blaze_regression_linear_predict(&view, coefficients, intercept, fitted) == BMS_SUCCESS);

  for (column = 0; column < COLUMNS; column++) {
    real64 correlation = 0;

    for (row = 0; row < ROWS; row++) {
      correlation += features[(row * COLUMNS) + column] * (targets[row] - fitted[row]);
    }

    CHECK(blaze_numerics_fabsf64(correlation - (7 * coefficients[column])) < 1e-9);
    CHECK(blaze_numerics_fabsf64(coefficients[column]) < blaze_numerics_fabsf64(truth[column]));
  }

  /* A repeated column has no unique plain fit, but a ridge one. */
  for (row = 0; row < ROWS; row++) {
    features[((size_t)row * COLUMNS) + 2U] = features[(size_t)row * COLUMNS];
  }

  coefficients[0] = 99;
  CHECK(blaze_regression_linear_fit(&view, targets, 0, TRUE, coefficients, &intercept, b_test_scratch, SCRATCH) == BMS_SINGULAR);
  CHECK(coefficients[0] == 99);
  CHECK(blaze_regression_linear_fit(&view, targets, 1e-3, TRUE, coefficients, &intercept, b_test_scratch, SCRATCH) == BMS_SUCCESS);
  CHECK(blaze_numerics_fabsf64(coefficients[0] - coefficients[2]) < 1e-9);

  CHECK(blaze_regression_linear_fit(&view, targets, -1, TRUE, coefficients, &intercept, b_test_scratch, SCRATCH) == BMS_INVALID_ARGUMENT);
  CHECK(blaze_regression_linear_fit(&view, targets, 0, TRUE, coefficients, &intercept, b_test_scratch, 8U) == BMS_WORKSPACE_TOO_SMALL);
  targets[3] = BLAZE_NUMERICS_NAN_F64;
  CHECK(blaze_regression_linear_fit(&view, targets, 0, TRUE, coefficients, &intercept, b_test_scratch, SCRATCH) == BMS_NONFINITE);
}

static void b_test_lasso(void) {
  static const real64    truth[COLUMNS] = {2, -3, 0};
  real64                 features[ROWS * COLUMNS];
  real64                 targets[ROWS];
  real64                 fitted[ROWS];
  real64                 coefficients[COLUMNS] = {0, 0, 0};
  real64                 intercept;
  BRegressionLassoResult result;
  BMatrixNdConstf64      view;
  uint32                 row;
  uint32                 column;

  b_test_features(features);
  view = b_test_view(features, ROWS, COLUMNS);
  CHECK(blaze_regression_linear_predict(&view, truth, 1, targets) == BMS_SUCCESS);

  CHECK(blaze_regression_lasso_fit(&view, targets, 0.1, 1e-12, 10000U, TRUE, coefficients, &intercept, b_test_scratch, SCRATCH, &result) ==
        BMS_SUCCESS);
  CHECK(coefficients[2] == 0 && coefficients[0] > 1 && coefficients[1] < -2);
  CHECK(blaze_regression_linear_predict(&view, coefficients, intercept, fitted) == BMS_SUCCESS);

  /* Optimality: the mean correlation with the residual is the penalty, or less where the coefficient is 0. */
  for (column = 0; column < COLUMNS; column++) {
    real64 correlation = 0;

    for (row = 0; row < ROWS; row++) {
      correlation += features[(row * COLUMNS) + column] * (targets[row] - fitted[row]) / (real64)ROWS;
    }

    if (coefficients[column] != 0) {
      real64 expected = coefficients[column] > 0 ? 0.1 : -0.1;

      CHECK(blaze_numerics_fabsf64(correlation - expected) < 1e-5);
    } else {
      CHECK(blaze_numerics_fabsf64(correlation) <= 0.1 + 1e-5);
    }
  }

  /* A penalty above every correlation leaves nothing but the mean. */
  CHECK(blaze_regression_lasso_fit(&view, targets, 100, 1e-10, 100U, TRUE, coefficients, &intercept, b_test_scratch, SCRATCH, &result) ==
        BMS_SUCCESS);
  CHECK(coefficients[0] == 0 && coefficients[1] == 0 && coefficients[2] == 0);

  CHECK(blaze_regression_lasso_fit(&view, targets, 1e-4, 1e-15, 1U, TRUE, coefficients, &intercept, b_test_scratch, SCRATCH, &result) == BMS_LIMIT);
  CHECK(result.sweeps == 1U && coefficients[0] != 0);
}

static void b_test_logistic(void) {
  static const real64 truth[COLUMNS] = {3, -2, 1};
  real64              features[ROWS * COLUMNS];
  real64              labels[ROWS];
  real64              probability[ROWS];
  real64              coefficients[COLUMNS] = {0, 0, 0};
  real64              intercept             = 0;
  BOptimizationResult result;
  BMatrixNdConstf64   view;
  size_t              required;
  uint32              row;
  uint32              column;

  b_test_features(features);
  view = b_test_view(features, ROWS, COLUMNS);
  CHECK(blaze_regression_linear_predict(&view, truth, 0.25, probability) == BMS_SUCCESS);

  for (row = 0; row < ROWS; row++) {
    /* Every seventh label is flipped, so the classes overlap. */
    labels[row] = (probability[row] > 0) != (row % 7U == 0U) ? 1 : 0;
  }

  CHECK(blaze_regression_logistic_workspace_count_get(ROWS, COLUMNS, &required) == BMS_SUCCESS && required <= SCRATCH);
  CHECK(blaze_regression_logistic_fit(&view, labels, 0.5, 1e-10, 100U, TRUE, coefficients, &intercept, b_test_scratch, required, &result) ==
        BMS_SUCCESS);
  CHECK(blaze_regression_logistic_predict(&view, coefficients, intercept, probability) == BMS_SUCCESS);

  for (column = 0; column < COLUMNS; column++) {
    real64 slope = 0.5 * coefficients[column];

    for (row = 0; row < ROWS; row++) {
      slope += features[(row * COLUMNS) + column] * (probability[row] - labels[row]);
    }

    CHECK(blaze_numerics_fabsf64(slope) < 1e-7);
  }

  CHECK(coefficients[0] > 0 && coefficients[1] < 0);

  labels[0] = 0.5;
  CHECK(blaze_regression_logistic_fit(&view, labels, 0.5, 1e-10, 100U, TRUE, coefficients, &intercept, b_test_scratch, required, &result) ==
        BMS_INVALID_ARGUMENT);
}

static void b_test_polynomial(void) {
  real64 x[ROWS];
  real64 y[ROWS];
  real64 coefficients[4];
  real64 center;
  real64 half_width;
  uint32 row;

  /* Far from the origin, where a fit in x itself would be badly conditioned. */
  for (row = 0; row < ROWS; row++) {
    real64 moved = (real64)row * 0.1;

    x[row] = 1000000 + moved;
    y[row] = 2 - (3 * moved) + (0.25 * moved * moved * moved);
  }

  CHECK(blaze_regression_polynomial_fit(x, y, ROWS, 3U, coefficients, &center, &half_width, b_test_scratch, SCRATCH) == BMS_SUCCESS);

  for (row = 0; row < ROWS; row++) {
    real64 value = blaze_polynomial_evaluatef64(coefficients, 4U, (x[row] - center) / half_width);

    CHECK(blaze_numerics_fabsf64(value - y[row]) < 1e-6);
  }

  CHECK(blaze_regression_polynomial_fit(x, y, 3U, 3U, coefficients, &center, &half_width, b_test_scratch, SCRATCH) == BMS_SINGULAR);
  CHECK(blaze_regression_polynomial_fit(x, y, ROWS, 0U, coefficients, &center, &half_width, b_test_scratch, SCRATCH) == BMS_INVALID_ARGUMENT);
}

int main(void) {
  b_test_linear();
  b_test_lasso();
  b_test_logistic();
  b_test_polynomial();

  return 0;
}
