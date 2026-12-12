#include <nexus.h>

#include <blaze.h>

#include "../blaze_learning.h"

#define ROWS    400U
#define COLUMNS 2U
#define PARTS   2U
#define SCRATCH 2048U

#define CHECK(condition) NEXUS_PROGRAM_ASSERT_ALWAYS((condition), "%s", #condition)

static real64 b_test_data[(size_t)ROWS * COLUMNS];
static real64 b_test_scratch[SCRATCH];

int main(void) {
  static uint32     labels[ROWS];
  static real64     density[ROWS];
  static real64     shares[(size_t)ROWS * PARTS];
  real64            weights[PARTS];
  real64            means[PARTS * COLUMNS];
  real64            covariances[PARTS * COLUMNS * COLUMNS];
  BMatrixNdConstf64 observations;
  BMatrixNdConstf64 fitted;
  BMatrixNdf64      centers;
  BMatrixNdf64      responsibilities;
  BMixtureResult    result;
  uint64            state = 11U;
  real64            first_likelihood;
  size_t            required;
  size_t            row;

  /* A quarter of the points around (10, 0), the rest, wider, around (0, 0). */
  for (row = 0; row < ROWS; row++) {
    real64 first  = nexus_random_real64_from_uint64(nexus_random_splitmix64_next(&state)) - 0.5;
    real64 second = nexus_random_real64_from_uint64(nexus_random_splitmix64_next(&state)) - 0.5;

    labels[row]                  = row % 4U == 0U ? 1U : 0U;
    b_test_data[row * 2U]        = labels[row] == 1U ? 10 + first : 4 * first;
    b_test_data[(row * 2U) + 1U] = labels[row] == 1U ? second : 2 * second;
  }

  CHECK(blaze_matrixndf64_const_view_make(b_test_data, ROWS, COLUMNS, COLUMNS, (size_t)ROWS * COLUMNS, &observations) == BMS_SUCCESS);
  CHECK(blaze_matrixndf64_view_make(means, PARTS, COLUMNS, COLUMNS, (size_t)PARTS * COLUMNS, &centers) == BMS_SUCCESS);
  CHECK(blaze_mixture_initialize(&observations, labels, 1e-6, weights, &centers, covariances) == BMS_SUCCESS);
  CHECK(blaze_numerics_fabsf64(weights[0] - 0.75) < 1e-12 && blaze_numerics_fabsf64(means[2] - 10) < 0.1);

  CHECK(blaze_mixture_workspace_count_get(ROWS, COLUMNS, PARTS, &required) == BMS_SUCCESS && required <= SCRATCH);
  CHECK(blaze_mixture_fit(&observations, 1e-6, 1e-10, 200U, weights, &centers, covariances, b_test_scratch, required, &result) == BMS_SUCCESS);
  CHECK(blaze_numerics_fabsf64(weights[0] - 0.75) < 1e-6 && blaze_numerics_fabsf64(weights[0] + weights[1] - 1) < 1e-12);
  CHECK(covariances[1] == covariances[2] && covariances[0] > covariances[4]);
  first_likelihood = result.mean_log_likelihood;

  blaze_matrixndf64_read_view_get(&centers, &fitted);
  CHECK(blaze_matrixndf64_view_make(shares, ROWS, PARTS, PARTS, (size_t)ROWS * PARTS, &responsibilities) == BMS_SUCCESS);
  CHECK(blaze_mixture_log_density(&observations, weights, &fitted, covariances, density, &responsibilities, b_test_scratch, required) == BMS_SUCCESS);
  CHECK(blaze_numerics_fabsf64((blaze_kernel_sumf64(density, ROWS) / ROWS) - first_likelihood) < 1e-12);

  for (row = 0; row < ROWS; row++) {
    CHECK(shares[(row * 2U) + labels[row]] > 0.999999);
    CHECK(blaze_numerics_fabsf64(shares[row * 2U] + shares[(row * 2U) + 1U] - 1) < 1e-12);
  }

  /* Identical points give a covariance with no volume. */
  for (row = 0; row < ROWS; row++) {
    b_test_data[row * 2U]        = labels[row];
    b_test_data[(row * 2U) + 1U] = labels[row];
  }

  CHECK(blaze_mixture_initialize(&observations, labels, 0, weights, &centers, covariances) == BMS_SUCCESS);
  CHECK(blaze_mixture_fit(&observations, 0, 1e-10, 20U, weights, &centers, covariances, b_test_scratch, required, &result) ==
        BMS_NOT_POSITIVE_DEFINITE);

  labels[0] = PARTS;
  CHECK(blaze_mixture_initialize(&observations, labels, 0, weights, &centers, covariances) == BMS_INVALID_ARGUMENT);

  return 0;
}
