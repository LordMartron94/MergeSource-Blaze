#include <nexus.h>

#include <blaze.h>

#include "../blaze_learning.h"

#define ROWS    6U
#define SCRATCH 512U

#define CHECK(condition) NEXUS_PROGRAM_ASSERT_ALWAYS((condition), "%s", #condition)

int main(void) {
  /* Points spread along (3, 4) with a little across it, centred on (10, -5). */
  static const real64 along[ROWS]  = {-2, -1, -0.5, 0.5, 1, 2};
  static const real64 across[ROWS] = {0.1, -0.1, 0.1, -0.1, 0.1, -0.1};
  real64              data[ROWS * 2U];
  real64              mean[2];
  real64              axes[4];
  real64              variance[2];
  real64              coordinates[ROWS * 2U];
  real64              workspace[SCRATCH];
  real64              spare[2];
  BMatrixNdConstf64   observations;
  BMatrixNdConstf64   fitted;
  BMatrixNdf64        components;
  BMatrixNdf64        out;
  size_t              required;
  size_t              row;

  for (row = 0; row < ROWS; row++) {
    data[row * 2U]        = 10 + (0.6 * along[row]) - (0.8 * across[row]);
    data[(row * 2U) + 1U] = -5 + (0.8 * along[row]) + (0.6 * across[row]);
  }

  CHECK(blaze_matrixndf64_const_view_make(data, ROWS, 2U, 2U, (size_t)ROWS * 2U, &observations) == BMS_SUCCESS);
  CHECK(blaze_matrixndf64_view_make(axes, 2U, 2U, 2U, 4U, &components) == BMS_SUCCESS);
  CHECK(blaze_pca_workspace_count_get(ROWS, 2U, &required) == BMS_SUCCESS && required <= SCRATCH);
  CHECK(blaze_pca_fit(&observations, mean, &components, variance, workspace, required) == BMS_SUCCESS);

  CHECK(blaze_numerics_fabsf64(mean[0] - 10) < 1e-12 && blaze_numerics_fabsf64(mean[1] + 5) < 1e-12);
  CHECK(variance[0] > variance[1] && variance[1] > 0);
  /* The two variances add up to those of the columns. */
  CHECK(blaze_numerics_fabsf64(variance[0] + variance[1] - ((10.5 + 0.06) / 5)) < 1e-12);
  CHECK(blaze_numerics_fabsf64((axes[0] * axes[0]) + (axes[1] * axes[1]) - 1) < 1e-12);
  CHECK(blaze_numerics_fabsf64((axes[0] * axes[2]) + (axes[1] * axes[3])) < 1e-12);
  CHECK(axes[1] > 0.77 && axes[1] < 0.81);

  blaze_matrixndf64_read_view_get(&components, &fitted);
  CHECK(blaze_matrixndf64_view_make(coordinates, ROWS, 2U, 2U, (size_t)ROWS * 2U, &out) == BMS_SUCCESS);
  CHECK(blaze_pca_transform(&observations, mean, &fitted, &out, spare) == BMS_SUCCESS);

  /* Coordinates and components give the points back. */
  for (row = 0; row < ROWS; row++) {
    real64 x = mean[0] + (coordinates[row * 2U] * axes[0]) + (coordinates[(row * 2U) + 1U] * axes[2]);
    real64 y = mean[1] + (coordinates[row * 2U] * axes[1]) + (coordinates[(row * 2U) + 1U] * axes[3]);

    CHECK(blaze_numerics_fabsf64(x - data[row * 2U]) < 1e-12 && blaze_numerics_fabsf64(y - data[(row * 2U) + 1U]) < 1e-12);
  }

  CHECK(blaze_pca_fit(&observations, mean, &components, variance, workspace, required - 1U) == BMS_WORKSPACE_TOO_SMALL);
  components.rows = 0;
  CHECK(blaze_pca_fit(&observations, mean, &components, variance, workspace, SCRATCH) == BMS_SHAPE_MISMATCH);
  data[0]         = BLAZE_NUMERICS_NAN_F64;
  components.rows = 2U;
  CHECK(blaze_pca_fit(&observations, mean, &components, variance, workspace, SCRATCH) == BMS_NONFINITE);

  return 0;
}
