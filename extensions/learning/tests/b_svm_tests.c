#include <nexus.h>

#include <blaze.h>

#include "../blaze_learning.h"

#define ROWS    200U
#define SCRATCH 90000U

#define CHECK(condition) NEXUS_PROGRAM_ASSERT_ALWAYS((condition), "%s", #condition)

static real64 b_test_data[(size_t)2 * ROWS];
static real64 b_test_targets[ROWS];
static uint32 b_test_labels[ROWS];
static real64 b_test_coefficients[2U][ROWS];
static real64 b_test_values[ROWS];
static real64 b_test_scratch[SCRATCH];

/* Points in a square; the class is whether the coordinates agree in sign (XOR). */
static void b_test_fill(void) {
  uint64 state = 31U;
  size_t row;

  for (row = 0; row < ROWS; row++) {
    real64 first  = (2 * nexus_random_real64_from_uint64(nexus_random_splitmix64_next(&state))) - 1;
    real64 second = (2 * nexus_random_real64_from_uint64(nexus_random_splitmix64_next(&state))) - 1;

    b_test_data[2U * row]        = first;
    b_test_data[(2U * row) + 1U] = second;
    b_test_labels[row]           = first * second > 0 ? 1U : 0U;
    b_test_targets[row]          = blaze_numerics_sinf64(3 * first) + (0.5 * second);
  }
}

/* The optimality conditions of the classifier, checked from its decision values. */
static void b_test_conditions(const real64 *coefficients, real64 penalty) {
  real64 balance = 0;
  size_t row;

  for (row = 0; row < ROWS; row++) {
    real64 sign   = b_test_labels[row] != 0 ? 1 : -1;
    real64 alpha  = sign * coefficients[row];
    real64 margin = sign * b_test_values[row];

    CHECK(alpha >= 0 && alpha <= penalty);
    CHECK(alpha <= 0 || margin < 1 + 1e-5);
    CHECK(alpha >= penalty || margin > 1 - 1e-5);
    balance += coefficients[row];
  }

  CHECK(blaze_numerics_fabsf64(balance) < 1e-9);
}

int main(void) {
  BMatrixNdConstf64 view;
  BSvmOptions       options;
  BSvmResult        result;
  BSvmResult        small;
  size_t            required;
  size_t            row;
  uint32            hits  = 0;
  real64            error = 0;

  b_test_fill();
  CHECK(blaze_matrixndf64_const_view_make(b_test_data, ROWS, 2U, 2U, (size_t)2 * ROWS, &view) == BMS_SUCCESS);
  nexus_memory_bytes_clear(&options, NEXUS_SIZEOF(options));
  options.kernel             = BSK_RBF;
  options.gamma              = 2;
  options.penalty            = 10;
  options.tolerance          = 1e-6;
  options.maximum_iterations = 100000U;
  CHECK(blaze_svm_workspace_count_get(ROWS, FALSE, ROWS, &required) == BMS_SUCCESS && required <= SCRATCH);

  CHECK(blaze_svm_classifier_fit(&view, b_test_labels, &options, b_test_coefficients[0], b_test_scratch, required, &result) == BMS_SUCCESS);
  CHECK(blaze_svm_decision_compute(&view, b_test_coefficients[0], result.bias, &options, &view, b_test_values) == BMS_SUCCESS);
  b_test_conditions(b_test_coefficients[0], options.penalty);

  for (row = 0; row < ROWS; row++) {
    hits += (uint32)((b_test_values[row] > 0) == (b_test_labels[row] == 1U));
  }

  CHECK(hits > 195U && result.support_count < ROWS / 2U && result.objective < 0);

  /* The same answer with a cache of two rows. */
  CHECK(blaze_svm_workspace_count_get(ROWS, FALSE, 2U, &required) == BMS_SUCCESS);
  CHECK(blaze_svm_classifier_fit(&view, b_test_labels, &options, b_test_coefficients[1], b_test_scratch, required, &small) == BMS_SUCCESS);
  CHECK(small.iterations == result.iterations && small.bias == result.bias);
  CHECK(nexus_memory_bytes_equal(b_test_coefficients[0], b_test_coefficients[1], NEXUS_SIZEOF(b_test_coefficients[0])));
  CHECK(blaze_svm_classifier_fit(&view, b_test_labels, &options, b_test_coefficients[1], b_test_scratch, required - 1U, &small) ==
        BMS_WORKSPACE_TOO_SMALL);
  options.maximum_iterations = 3U;
  CHECK(blaze_svm_classifier_fit(&view, b_test_labels, &options, b_test_coefficients[1], b_test_scratch, SCRATCH, &small) == BMS_LIMIT);
  CHECK(small.iterations == 3U);

  /* Regression stays within the tube except at the penalty's cost. */
  options.maximum_iterations = 100000U;
  options.epsilon            = 0.05;
  CHECK(blaze_svm_workspace_count_get(ROWS, TRUE, ROWS, &required) == BMS_SUCCESS && required <= SCRATCH);
  CHECK(blaze_svm_regression_fit(&view, b_test_targets, &options, b_test_coefficients[0], b_test_scratch, required, &result) == BMS_SUCCESS);
  CHECK(blaze_svm_decision_compute(&view, b_test_coefficients[0], result.bias, &options, &view, b_test_values) == BMS_SUCCESS);

  for (row = 0; row < ROWS; row++) {
    real64 miss = blaze_numerics_fabsf64(b_test_values[row] - b_test_targets[row]);

    CHECK(blaze_numerics_fabsf64(b_test_coefficients[0][row]) <= options.penalty + 1e-12);
    CHECK(miss < options.epsilon + 1e-4 || blaze_numerics_fabsf64(b_test_coefficients[0][row]) >= options.penalty - 1e-9);
    error += miss;
  }

  CHECK(error / ROWS < 0.06);

  options.kernel = BSK_LINEAR;
  CHECK(blaze_svm_classifier_fit(&view, b_test_labels, &options, b_test_coefficients[0], b_test_scratch, SCRATCH, &result) != BMS_NONFINITE);
  options.gamma  = 0;
  options.kernel = BSK_RBF;
  CHECK(blaze_svm_classifier_fit(&view, b_test_labels, &options, b_test_coefficients[0], b_test_scratch, SCRATCH, &result) == BMS_INVALID_ARGUMENT);

  return 0;
}
