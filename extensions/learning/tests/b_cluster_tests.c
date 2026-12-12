#include <nexus.h>

#include <blaze.h>

#include "../blaze_learning.h"

#define PER_GROUP 200U
#define GROUPS    3U
#define ROWS      ((size_t)PER_GROUP * GROUPS)
#define COLUMNS   5U
#define SCRATCH   8192U

#define CHECK(condition) NEXUS_PROGRAM_ASSERT_ALWAYS((condition), "%s", #condition)

static real64 b_test_data[(size_t)ROWS * COLUMNS];
static real64 b_test_scratch[SCRATCH];

/* Three well separated blobs, one after another. */
static void b_test_blobs(BMatrixNdConstf64 *view) {
  uint64 state = 7U;
  size_t row;
  size_t column;

  for (row = 0; row < ROWS; row++) {
    size_t group = row / PER_GROUP;

    for (column = 0; column < COLUMNS; column++) {
      real64 noise = nexus_random_real64_from_uint64(nexus_random_splitmix64_next(&state)) - 0.5;

      b_test_data[(row * COLUMNS) + column] = ((column % GROUPS) == group ? 8 : 0) + noise;
    }
  }

  CHECK(blaze_matrixndf64_const_view_make(b_test_data, ROWS, COLUMNS, COLUMNS, ROWS * COLUMNS, view) == BMS_SUCCESS);
}

/* Every blob carries one label, and the three labels differ. */
static void b_test_labels_check(const uint32 *labels) {
  uint32 row;

  for (row = 0; row < ROWS; row++) {
    CHECK(labels[row] == labels[(size_t)(row / PER_GROUP) * PER_GROUP]);
  }

  CHECK(labels[0] != labels[PER_GROUP] && labels[0] != labels[(size_t)2 * PER_GROUP] && labels[PER_GROUP] != labels[(size_t)2 * PER_GROUP]);
}

static void b_test_kmeans(NexusThreadsPool *pool) {
  static const real64  uniforms[GROUPS] = {0.1, 0.5, 0.9};
  static uint32        labels[ROWS];
  static uint32        assigned[ROWS];
  real64               centers[(size_t)GROUPS * COLUMNS];
  real64               pooled[(size_t)GROUPS * COLUMNS];
  BMatrixNdConstf64    observations;
  BMatrixNdConstf64    fitted;
  BMatrixNdf64         view;
  BClusterKmeansResult result;
  BClusterKmeansResult again;
  size_t               required;
  uint32               row;

  b_test_blobs(&observations);
  CHECK(blaze_matrixndf64_view_make(centers, GROUPS, COLUMNS, COLUMNS, (size_t)GROUPS * COLUMNS, &view) == BMS_SUCCESS);
  CHECK(blaze_cluster_kmeans_workspace_count_get(ROWS, COLUMNS, GROUPS, &required) == BMS_SUCCESS && required <= SCRATCH);
  CHECK(blaze_cluster_kmeans_seed(&observations, uniforms, &view, b_test_scratch, required) == BMS_SUCCESS);
  CHECK(blaze_cluster_kmeans_fit(&observations, 1e-6, 100U, &view, labels, b_test_scratch, required, NULL, &result) == BMS_SUCCESS);
  b_test_labels_check(labels);
  CHECK(result.inertia > 0 && result.inertia < (real64)ROWS * COLUMNS * 0.1);

  blaze_matrixndf64_read_view_get(&view, &fitted);
  CHECK(blaze_cluster_kmeans_assign(&observations, &fitted, assigned) == BMS_SUCCESS);

  for (row = 0; row < ROWS; row++) {
    CHECK(assigned[row] == labels[row]);
  }

  /* A pool changes nothing. */
  CHECK(blaze_matrixndf64_view_make(pooled, GROUPS, COLUMNS, COLUMNS, (size_t)GROUPS * COLUMNS, &view) == BMS_SUCCESS);
  CHECK(blaze_cluster_kmeans_seed(&observations, uniforms, &view, b_test_scratch, required) == BMS_SUCCESS);
  CHECK(blaze_cluster_kmeans_fit(&observations, 1e-6, 100U, &view, assigned, b_test_scratch, required, pool, &again) == BMS_SUCCESS);
  CHECK(again.inertia == result.inertia && again.iterations == result.iterations);
  CHECK(nexus_memory_bytes_equal(centers, pooled, NEXUS_SIZEOF(centers)));

  /* Three starts on one point: two centers lose everything and are moved to where they help. */
  {
    uint32 column;

    for (row = 0; row < GROUPS; row++) {
      for (column = 0; column < COLUMNS; column++) {
        pooled[((size_t)row * COLUMNS) + column] = b_test_data[column];
      }
    }
  }

  CHECK(blaze_cluster_kmeans_fit(&observations, 0, 100U, &view, assigned, b_test_scratch, required, NULL, &again) == BMS_SUCCESS);

  for (row = 1; row < GROUPS; row++) {
    CHECK(again.inertia < (real64)ROWS * 64);
  }

  CHECK(blaze_cluster_kmeans_fit(&observations, 0, 0U, &view, assigned, b_test_scratch, required, NULL, &again) == BMS_INVALID_ARGUMENT);
  CHECK(blaze_cluster_kmeans_fit(&observations, 0, 5U, &view, assigned, b_test_scratch, 3U, NULL, &again) == BMS_WORKSPACE_TOO_SMALL);
}

int main(void) {
  NexusThreadsPool *pool  = NULL;
  NexusError       *error = nexus_threads_pool_create(3U, &pool);

  CHECK(error->code == GLOBAL_NEXUS_ERROR_SUCCESS);
  b_test_kmeans(pool);
  nexus_threads_pool_destroy(pool);

  return 0;
}
