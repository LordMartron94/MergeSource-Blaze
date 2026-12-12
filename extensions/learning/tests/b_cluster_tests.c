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

/* Two rings and a stray point: density clustering separates what a centre cannot. */
static void b_test_density(void) {
  static real64     points[2 * 121];
  static uint32     labels[121];
  static real64     scratch[242];
  BMatrixNdConstf64 view;
  uint32            clusters;
  uint32            index;

  for (index = 0; index < 120U; index++) {
    real64 angle  = BLAZE_NUMERICS_TAU_F64 * (real64)(index % 60U) / 60.0;
    real64 radius = index < 60U ? 1 : 5;

    points[(size_t)2 * index]        = radius * blaze_numerics_cosf64(angle);
    points[((size_t)2 * index) + 1U] = radius * blaze_numerics_sinf64(angle);
  }

  points[240] = 20;
  points[241] = 20;
  CHECK(blaze_matrixndf64_const_view_make(points, 121U, 2U, 2U, 242U, &view) == BMS_SUCCESS);
  CHECK(blaze_cluster_dbscan_fit(&view, 0.6, 3U, labels, scratch, 242U, &clusters) == BMS_SUCCESS);
  CHECK(clusters == 2U && labels[120] == BLAZE_CLUSTER_NOISE);

  for (index = 0; index < 120U; index++) {
    CHECK(labels[index] == (index < 60U ? 0U : 1U));
  }

  CHECK(blaze_cluster_dbscan_fit(&view, -1, 3U, labels, scratch, 242U, &clusters) == BMS_INVALID_ARGUMENT);
}

/* Points on a line, where every linkage has a hand-computable answer. */
static void b_test_hierarchy(void) {
  static const real64 points[5]     = {0, 1, 3, 10, 11.5};
  static const real64 heights[4][4] = {{1, 1.5, 2, 7}, {1, 1.5, 3, 11.5}, {1, 1.5, 2.5, 9.416666666666666}, {0}};
  real64              scratch[30];
  uint32              labels[5];
  uint32              cut[10];
  BClusterMerge       merges[4];
  BMatrixNdConstf64   view;
  size_t              required;
  uint32              kind;
  uint32              merge;

  CHECK(blaze_matrixndf64_const_view_make(points, 5U, 1U, 1U, 5U, &view) == BMS_SUCCESS);
  CHECK(blaze_cluster_linkage_workspace_count_get(5U, &required) == BMS_SUCCESS && required == 30U);

  for (kind = BCL_SINGLE; kind <= BCL_WARD; kind++) {
    CHECK(blaze_cluster_linkage_compute(&view, (BClusterLinkage)kind, merges, scratch, required) == BMS_SUCCESS);
    CHECK(merges[0].first == 0U && merges[0].second == 1U && merges[1].first == 3U && merges[1].second == 4U);
    CHECK(merges[2].first == 2U && merges[2].second == 5U && merges[2].size == 3U);
    CHECK(merges[3].first == 6U && merges[3].second == 7U && merges[3].size == 5U);

    for (merge = 0; kind != BCL_WARD && merge < 4U; merge++) {
      CHECK(blaze_numerics_fabsf64(merges[merge].distance - heights[kind][merge]) < 1e-12);
    }

    CHECK(blaze_cluster_linkage_cut(merges, 5U, 2U, labels, cut, 10U) == BMS_SUCCESS);
    CHECK(labels[0] == 0U && labels[1] == 0U && labels[2] == 0U && labels[3] == 1U && labels[4] == 1U);
    CHECK(blaze_cluster_linkage_cut(merges, 5U, 5U, labels, cut, 10U) == BMS_SUCCESS);
    CHECK(labels[0] == 0U && labels[4] == 4U);
  }

  CHECK(blaze_cluster_linkage_compute(&view, BCL_SINGLE, merges, scratch, 29U) == BMS_WORKSPACE_TOO_SMALL);
  CHECK(blaze_cluster_linkage_cut(merges, 5U, 6U, labels, cut, 10U) == BMS_INVALID_ARGUMENT);
}

int main(void) {
  NexusThreadsPool *pool  = NULL;
  NexusError       *error = nexus_threads_pool_create(3U, &pool);

  CHECK(error->code == GLOBAL_NEXUS_ERROR_SUCCESS);
  b_test_kmeans(pool);
  nexus_threads_pool_destroy(pool);
  b_test_density();
  b_test_hierarchy();

  return 0;
}
