#include <nexus.h>

#include <blaze.h>

#include "../blaze_tensor.h"

#define CHECK(condition) NEXUS_PROGRAM_ASSERT_ALWAYS((condition), "%s", #condition)

static boolean b_test_near(real64 value, real64 expected) {
  return (boolean)(blaze_numerics_fabsf64(value - expected) <= 1.0e-12);
}

static void b_test_broadcast(void) {
  real64       rows[2]    = {10, 20};
  real64       columns[3] = {1, 2, 3};
  real64       sums[6];
  real64       ones[6]         = {1, 1, 1, 1, 1, 1};
  real64       row_slope[2]    = {0, 0};
  real64       column_slope[3] = {0, 0, 0};
  const uint32 tall[2]         = {2U, 1U};
  const uint32 wide[1]         = {3U};
  const uint32 both[2]         = {2U, 3U};
  BTensorf64   first;
  BTensorf64   second;
  BTensorf64   out;
  BTensorf64   slope;
  BTensorf64   first_gradient;
  BTensorf64   second_gradient;

  CHECK(blaze_tensor_view_make(rows, 2U, tall, &first) == BMS_SUCCESS);
  CHECK(blaze_tensor_view_make(columns, 1U, wide, &second) == BMS_SUCCESS);
  CHECK(blaze_tensor_view_make(sums, 2U, both, &out) == BMS_SUCCESS);
  CHECK(blaze_tensor_binary_compute(BTB_ADD, &first, &second, &out) == BMS_SUCCESS);
  CHECK(sums[0] == 11 && sums[2] == 13 && sums[3] == 21 && sums[5] == 23);
  CHECK(blaze_tensor_binary_compute(BTB_MULTIPLY, &second, &first, &out) == BMS_SUCCESS && sums[5] == 60);
  CHECK(blaze_tensor_binary_compute(BTB_ADD, &first, &second, &first) == BMS_SHAPE_MISMATCH);

  CHECK(blaze_tensor_view_make(ones, 2U, both, &slope) == BMS_SUCCESS);
  CHECK(blaze_tensor_view_make(row_slope, 2U, tall, &first_gradient) == BMS_SUCCESS);
  CHECK(blaze_tensor_view_make(column_slope, 1U, wide, &second_gradient) == BMS_SUCCESS);
  CHECK(blaze_tensor_binary_gradient_compute(BTB_MULTIPLY, &first, &second, &slope, &first_gradient, &second_gradient) == BMS_SUCCESS);
  CHECK(row_slope[0] == 6 && row_slope[1] == 6 && column_slope[0] == 30 && column_slope[2] == 30);
}

static void b_test_reduce_and_permute(void) {
  real64       values[6] = {1, 5, 3, 4, 5, 6};
  real64       totals[3];
  real64       peaks[2];
  real64       slope[6]    = {0};
  real64       upstream[2] = {1, 2};
  const uint32 both[2]     = {2U, 3U};
  const uint32 columns[2]  = {1U, 3U};
  const uint32 rows[2]     = {2U, 1U};
  const uint32 swapped[2]  = {1U, 0};
  BTensorf64   tensor;
  BTensorf64   turned;
  BTensorf64   out;
  BTensorf64   incoming;
  BTensorf64   gradient;

  CHECK(blaze_tensor_view_make(values, 2U, both, &tensor) == BMS_SUCCESS);
  CHECK(blaze_tensor_view_make(totals, 2U, columns, &out) == BMS_SUCCESS);
  CHECK(blaze_tensor_reduce_compute(BTR_MEAN, &tensor, &out) == BMS_SUCCESS);
  CHECK(totals[0] == 2.5 && totals[1] == 5 && totals[2] == 4.5);
  CHECK(blaze_tensor_view_make(peaks, 2U, rows, &out) == BMS_SUCCESS);
  CHECK(blaze_tensor_reduce_compute(BTR_MAXIMUM, &tensor, &out) == BMS_SUCCESS && peaks[0] == 5 && peaks[1] == 6);
  CHECK(blaze_tensor_view_make(upstream, 2U, rows, &incoming) == BMS_SUCCESS);
  CHECK(blaze_tensor_view_make(slope, 2U, both, &gradient) == BMS_SUCCESS);
  CHECK(blaze_tensor_reduce_gradient_compute(BTR_MAXIMUM, &tensor, &out, &incoming, &gradient) == BMS_SUCCESS);
  CHECK(slope[1] == 1 && slope[5] == 2 && slope[0] == 0 && slope[4] == 0);

  CHECK(blaze_tensor_permute_view_make(&tensor, swapped, &turned) == BMS_SUCCESS);
  CHECK(turned.shape[0] == 3U && turned.shape[1] == 2U && blaze_tensor_element_count_get(&turned) == 6U);
  CHECK(blaze_tensor_unary_compute(BTU_NEGATE, &turned, &turned) == BMS_SUCCESS && values[5] == -6);
}

static void b_test_matmul(void) {
  real64       left[4]  = {1, 2, 3, 4};
  real64       right[4] = {5, 6, 7, 8};
  real64       out[4];
  real64       slope[4]      = {1, 1, 1, 1};
  real64       left_slope[4] = {0};
  const uint32 shape[2]      = {2U, 2U};
  BTensorf64   first;
  BTensorf64   second;
  BTensorf64   product;
  BTensorf64   incoming;
  BTensorf64   gradient;

  CHECK(blaze_tensor_view_make(left, 2U, shape, &first) == BMS_SUCCESS);
  CHECK(blaze_tensor_view_make(right, 2U, shape, &second) == BMS_SUCCESS);
  CHECK(blaze_tensor_view_make(out, 2U, shape, &product) == BMS_SUCCESS);
  CHECK(blaze_tensor_matmul_compute(&first, &second, &product, NULL) == BMS_SUCCESS);
  CHECK(out[0] == 19 && out[1] == 22 && out[2] == 43 && out[3] == 50);
  CHECK(blaze_tensor_view_make(slope, 2U, shape, &incoming) == BMS_SUCCESS);
  CHECK(blaze_tensor_view_make(left_slope, 2U, shape, &gradient) == BMS_SUCCESS);
  CHECK(blaze_tensor_matmul_gradient_compute(&first, &second, &incoming, &gradient, NULL, NULL) == BMS_SUCCESS);
  CHECK(b_test_near(left_slope[0], 11) && b_test_near(left_slope[1], 15) && b_test_near(left_slope[2], 11));
}

int main(void) {
  b_test_broadcast();
  b_test_reduce_and_permute();
  b_test_matmul();

  return 0;
}
