#include <nexus.h>

#include <blaze.h>

#include "../blaze_tensor.h"

#define CHECK(condition) NEXUS_PROGRAM_ASSERT_ALWAYS((condition), "%s", #condition)

static boolean b_test_near(real64 value, real64 expected) {
  return (boolean)(blaze_numerics_fabsf64(value - expected) <= 1.0e-12);
}

static void b_test_softmax(void) {
  real64       logits[4] = {0, 0, 1000, 1000};
  real64       shares[4];
  real64       slope[4]   = {0};
  real64       loss       = 0;
  const uint32 shape[2]   = {2U, 2U};
  const uint32 labels[2]  = {0, 1U};
  const uint32 invalid[2] = {0, 2U};
  BTensorf64   input;
  BTensorf64   out;
  BTensorf64   gradient;

  CHECK(blaze_tensor_view_make(logits, 2U, shape, &input) == BMS_SUCCESS);
  CHECK(blaze_tensor_view_make(shares, 2U, shape, &out) == BMS_SUCCESS);
  CHECK(blaze_tensor_view_make(slope, 2U, shape, &gradient) == BMS_SUCCESS);
  CHECK(blaze_network_softmax_compute(&input, FALSE, &out) == BMS_SUCCESS && shares[0] == 0.5 && shares[3] == 0.5);
  CHECK(blaze_network_softmax_compute(&input, TRUE, &out) == BMS_SUCCESS && b_test_near(shares[2], -blaze_numerics_logf64(2)));
  CHECK(blaze_network_cross_entropy_compute(&input, labels, 1, &gradient, &loss) == BMS_SUCCESS);
  CHECK(b_test_near(loss, blaze_numerics_logf64(2)) && b_test_near(slope[0], -0.25) && b_test_near(slope[3], -0.25));
  CHECK(blaze_network_cross_entropy_compute(&input, invalid, 1, NULL, &loss) == BMS_INVALID_ARGUMENT);
}

static void b_test_convolution_and_pooling(void) {
  real64       image[9]  = {1, 2, 3, 4, 5, 6, 7, 8, 9};
  real64       filter[4] = {1, 0, 0, 1};
  real64       out[4];
  real64       pooled[4];
  real64       slope[9]    = {0};
  real64       upstream[4] = {1, 1, 1, 1};
  const uint32 plane[4]    = {1U, 1U, 3U, 3U};
  const uint32 kernel[4]   = {1U, 1U, 2U, 2U};
  const uint32 small[4]    = {1U, 1U, 2U, 2U};
  BTensorf64   input;
  BTensorf64   weights;
  BTensorf64   output;
  BTensorf64   incoming;
  BTensorf64   gradient;

  CHECK(blaze_tensor_view_make(image, 4U, plane, &input) == BMS_SUCCESS);
  CHECK(blaze_tensor_view_make(filter, 4U, kernel, &weights) == BMS_SUCCESS);
  CHECK(blaze_tensor_view_make(out, 4U, small, &output) == BMS_SUCCESS);
  CHECK(blaze_network_convolution_compute(&input, &weights, 1U, 0, &output, NULL) == BMS_SUCCESS);
  CHECK(out[0] == 6 && out[1] == 8 && out[2] == 12 && out[3] == 14);
  CHECK(blaze_network_convolution_compute(&input, &weights, 2U, 1U, &output, NULL) == BMS_SUCCESS);
  CHECK(out[0] == 1 && out[1] == 3 && out[2] == 7 && out[3] == 14);

  CHECK(blaze_tensor_view_make(pooled, 4U, small, &output) == BMS_SUCCESS);
  CHECK(blaze_network_pooling_compute(BTR_MAXIMUM, &input, 2U, 1U, &output) == BMS_SUCCESS && pooled[0] == 5 && pooled[3] == 9);
  CHECK(blaze_network_pooling_compute(BTR_MEAN, &input, 2U, 1U, &output) == BMS_SUCCESS && pooled[0] == 3 && pooled[3] == 7);
  CHECK(blaze_tensor_view_make(upstream, 4U, small, &incoming) == BMS_SUCCESS);
  CHECK(blaze_tensor_view_make(slope, 4U, plane, &gradient) == BMS_SUCCESS);
  CHECK(blaze_network_pooling_gradient_compute(BTR_MEAN, &input, 2U, 1U, &incoming, &gradient) == BMS_SUCCESS);
  CHECK(slope[0] == 0.25 && slope[1] == 0.5 && slope[4] == 1);
  CHECK(blaze_network_pooling_compute(BTR_SUM, &input, 2U, 1U, &output) == BMS_INVALID_ARGUMENT);
}

static void b_test_normalize(void) {
  real64       values[4] = {1, 2, 3, 4};
  real64       out[4];
  const uint32 shape[1] = {4U};
  BTensorf64   input;
  BTensorf64   output;

  CHECK(blaze_tensor_view_make(values, 1U, shape, &input) == BMS_SUCCESS);
  CHECK(blaze_tensor_view_make(out, 1U, shape, &output) == BMS_SUCCESS);
  CHECK(blaze_network_normalize_compute(&input, 0, &output) == BMS_SUCCESS);
  CHECK(b_test_near(out[0], -1.5 / blaze_numerics_sqrtf64(1.25)) && b_test_near(out[0] + out[1] + out[2] + out[3], 0));
}

/* Large enough to be split over the pool: the same bits must come out. */
static void b_test_pool_changes_nothing(void) {
  static real64     image[4U * 3U * 40U * 40U];
  static real64     filter[8U * 3U * 5U * 5U];
  static real64     first[4U * 8U * 36U * 36U];
  static real64     second[4U * 8U * 36U * 36U];
  static real64     image_slopes[2][4U * 3U * 40U * 40U];
  static real64     filter_slopes[2][8U * 3U * 5U * 5U];
  static real64     products[2][160U * 150U];
  static real64     product_slopes[2][(160U * 170U) + (170U * 150U)];
  static real64     matrix_left[160U * 170U];
  static real64     matrix_right[170U * 150U];
  const uint32      images[4]  = {4U, 3U, 40U, 40U};
  const uint32      filters[4] = {8U, 3U, 5U, 5U};
  const uint32      maps[4]    = {4U, 8U, 36U, 36U};
  const uint32      left[2]    = {160U, 170U};
  const uint32      right[2]   = {170U, 150U};
  const uint32      result[2]  = {160U, 150U};
  BTensorf64        input;
  BTensorf64        weights;
  BTensorf64        output[2];
  BTensorf64        a;
  BTensorf64        b;
  BTensorf64        c[2];
  BTensorf64        gradients[4];
  NexusThreadsPool *pool = NULL;
  NexusError       *error;
  uint64            state = 7U;
  size_t            index;
  uint32            side;

  for (index = 0; index < NEXUS_SIZEOF(image) / NEXUS_SIZEOF(real64); index++) {
    image[index] = nexus_random_real64_from_uint64(nexus_random_splitmix64_next(&state)) - 0.5;
  }

  for (index = 0; index < NEXUS_SIZEOF(filter) / NEXUS_SIZEOF(real64); index++) {
    filter[index] = nexus_random_real64_from_uint64(nexus_random_splitmix64_next(&state)) - 0.5;
  }

  error = nexus_threads_pool_create(3U, &pool);
  CHECK(error->code == GLOBAL_NEXUS_ERROR_SUCCESS);
  CHECK(blaze_tensor_view_make(image, 4U, images, &input) == BMS_SUCCESS);
  CHECK(blaze_tensor_view_make(filter, 4U, filters, &weights) == BMS_SUCCESS);
  for (index = 0; index < NEXUS_SIZEOF(matrix_left) / NEXUS_SIZEOF(real64); index++) {
    matrix_left[index] = nexus_random_real64_from_uint64(nexus_random_splitmix64_next(&state)) - 0.5;
  }

  for (index = 0; index < NEXUS_SIZEOF(matrix_right) / NEXUS_SIZEOF(real64); index++) {
    matrix_right[index] = nexus_random_real64_from_uint64(nexus_random_splitmix64_next(&state)) - 0.5;
  }

  CHECK(blaze_tensor_view_make(matrix_left, 2U, left, &a) == BMS_SUCCESS);
  CHECK(blaze_tensor_view_make(matrix_right, 2U, right, &b) == BMS_SUCCESS);

  for (side = 0; side < 2U; side++) {
    NexusThreadsPool *used = side == 0 ? NULL : pool;

    CHECK(blaze_tensor_view_make(side == 0 ? first : second, 4U, maps, &output[side]) == BMS_SUCCESS);
    CHECK(blaze_network_convolution_compute(&input, &weights, 1U, 0, &output[side], used) == BMS_SUCCESS);
    CHECK(blaze_tensor_view_make(image_slopes[side], 4U, images, &gradients[0]) == BMS_SUCCESS);
    CHECK(blaze_tensor_view_make(filter_slopes[side], 4U, filters, &gradients[1]) == BMS_SUCCESS);
    CHECK(blaze_network_convolution_gradient_compute(&input, &weights, 1U, 0, &output[0], &gradients[0], &gradients[1], used) == BMS_SUCCESS);
    CHECK(blaze_tensor_view_make(products[side], 2U, result, &c[side]) == BMS_SUCCESS);
    CHECK(blaze_tensor_matmul_compute(&a, &b, &c[side], used) == BMS_SUCCESS);
    CHECK(blaze_tensor_view_make(product_slopes[side], 2U, left, &gradients[2]) == BMS_SUCCESS);
    CHECK(blaze_tensor_view_make(product_slopes[side] + ((size_t)160U * 170U), 2U, right, &gradients[3]) == BMS_SUCCESS);
    CHECK(blaze_tensor_matmul_gradient_compute(&a, &b, &c[0], &gradients[2], &gradients[3], used) == BMS_SUCCESS);
  }

  CHECK(nexus_memory_bytes_equal(first, second, NEXUS_SIZEOF(first)));
  CHECK(nexus_memory_bytes_equal(image_slopes[0], image_slopes[1], NEXUS_SIZEOF(image_slopes[0])));
  CHECK(nexus_memory_bytes_equal(filter_slopes[0], filter_slopes[1], NEXUS_SIZEOF(filter_slopes[0])));
  CHECK(nexus_memory_bytes_equal(products[0], products[1], NEXUS_SIZEOF(products[0])));
  CHECK(nexus_memory_bytes_equal(product_slopes[0], product_slopes[1], NEXUS_SIZEOF(product_slopes[0])));
  nexus_threads_pool_destroy(pool);
}

int main(void) {
  b_test_softmax();
  b_test_convolution_and_pooling();
  b_test_normalize();
  b_test_pool_changes_nothing();

  return 0;
}
