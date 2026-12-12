#include <nexus.h>

#include <blaze.h>

#include "../blaze_learning.h"

#define POINTS     500U
#define QUERIES    100U
#define COLUMNS    3U
#define NEIGHBOURS 7U

#define CHECK(condition) NEXUS_PROGRAM_ASSERT_ALWAYS((condition), "%s", #condition)

static real64 b_test_points[(size_t)POINTS * COLUMNS];
static real64 b_test_queries[(size_t)QUERIES * COLUMNS];
static uint32 b_test_indices[2][QUERIES * NEIGHBOURS];
static real64 b_test_distances[2][QUERIES * NEIGHBOURS];
static real64 b_test_scratch[8U * NEIGHBOURS];

/* Coordinates on a small grid, so that equal distances are common. */
static void b_test_fill(real64 *values, size_t count, uint64 *state) {
  size_t index;

  for (index = 0; index < count; index++) {
    values[index] = (real64)(nexus_random_splitmix64_next(state) % 6U);
  }
}

static void b_test_search(NexusThreadsPool *pool) {
  BMatrixNdConstf64 points;
  BMatrixNdConstf64 queries;
  uint64            state = 11U;
  uint32            query;
  uint32            slot;
  uint32            point;

  b_test_fill(b_test_points, (size_t)POINTS * COLUMNS, &state);
  b_test_fill(b_test_queries, (size_t)QUERIES * COLUMNS, &state);
  CHECK(blaze_matrixndf64_const_view_make(b_test_points, POINTS, COLUMNS, COLUMNS, (size_t)POINTS * COLUMNS, &points) == BMS_SUCCESS);
  CHECK(blaze_matrixndf64_const_view_make(b_test_queries, QUERIES, COLUMNS, COLUMNS, (size_t)QUERIES * COLUMNS, &queries) == BMS_SUCCESS);

  CHECK(blaze_neighbors_search(&points, &queries, NEIGHBOURS, b_test_indices[0], b_test_distances[0], b_test_scratch, NEIGHBOURS, NULL) ==
        BMS_SUCCESS);
  CHECK(blaze_neighbors_search(&points, &queries, NEIGHBOURS, b_test_indices[1], b_test_distances[1], b_test_scratch, (size_t)4 * NEIGHBOURS, pool) ==
        BMS_SUCCESS);
  CHECK(nexus_memory_bytes_equal(b_test_indices[0], b_test_indices[1], NEXUS_SIZEOF(b_test_indices[0])));

  /* Every point not kept is no nearer than the last kept one, and ties go to the lower index. */
  for (query = 0; query < QUERIES; query++) {
    const uint32 *kept = b_test_indices[0] + ((size_t)query * NEIGHBOURS);
    real64        last = b_test_distances[0][((size_t)query * NEIGHBOURS) + NEIGHBOURS - 1U];

    for (point = 0; point < POINTS; point++) {
      real64 distance = blaze_numerics_sqrtf64(
          blaze_kernel_squared_distancef64(b_test_queries + ((size_t)query * COLUMNS), b_test_points + ((size_t)point * COLUMNS), COLUMNS));

      for (slot = 0; slot < NEIGHBOURS && kept[slot] != point; slot++) {
      }

      if (slot == NEIGHBOURS) {
        CHECK(distance > last || (distance == last && point > kept[NEIGHBOURS - 1U]));
      }
    }

    for (slot = 1; slot < NEIGHBOURS; slot++) {
      real64 before = b_test_distances[0][((size_t)query * NEIGHBOURS) + slot - 1U];
      real64 after  = b_test_distances[0][((size_t)query * NEIGHBOURS) + slot];

      CHECK(before < after || (before == after && kept[slot - 1U] < kept[slot]));
    }
  }

  CHECK(blaze_neighbors_search(&points, &queries, POINTS + 1U, b_test_indices[0], NULL, b_test_scratch, NEIGHBOURS, NULL) == BMS_INVALID_ARGUMENT);
  CHECK(blaze_neighbors_search(&points, &queries, NEIGHBOURS, b_test_indices[0], NULL, b_test_scratch, 1U, NULL) == BMS_WORKSPACE_TOO_SMALL);
  b_test_queries[0] = BLAZE_NUMERICS_NAN_F64;
  CHECK(blaze_neighbors_search(&points, &queries, NEIGHBOURS, b_test_indices[0], NULL, b_test_scratch, NEIGHBOURS, NULL) == BMS_NONFINITE);
}

static void b_test_votes(void) {
  static const uint32 indices[6]   = {0, 1, 2, 2, 1, 0};
  static const uint32 labels[3]    = {1, 0, 0};
  static const real64 targets[3]   = {10, 20, 30};
  static const real64 distances[6] = {0, 1, 2, 1, 2, 4};
  real64              votes[4];
  real64              values[2];

  CHECK(blaze_neighbors_classify(indices, NULL, 2U, 3U, labels, 2U, votes) == BMS_SUCCESS);
  CHECK(blaze_numerics_fabsf64(votes[0] - (2.0 / 3)) < 1e-15 && blaze_numerics_fabsf64(votes[1] - (1.0 / 3)) < 1e-15);
  CHECK(blaze_neighbors_classify(indices, distances, 2U, 3U, labels, 2U, votes) == BMS_SUCCESS);
  CHECK(votes[0] == 0 && votes[1] == 1);
  CHECK(blaze_numerics_fabsf64(votes[2] - (1.5 / 1.75)) < 1e-15);
  CHECK(blaze_neighbors_regress(indices, NULL, 2U, 3U, targets, values) == BMS_SUCCESS);
  CHECK(values[0] == 20 && values[1] == 20);
  CHECK(blaze_neighbors_regress(indices, distances, 2U, 3U, targets, values) == BMS_SUCCESS);
  CHECK(values[0] == 10 && blaze_numerics_fabsf64(values[1] - (42.5 / 1.75)) < 1e-12);
  CHECK(blaze_neighbors_classify(indices, NULL, 2U, 3U, labels, 1U, votes) == BMS_INVALID_ARGUMENT);
}

int main(void) {
  NexusThreadsPool *pool  = NULL;
  NexusError       *error = nexus_threads_pool_create(3U, &pool);

  CHECK(error->code == GLOBAL_NEXUS_ERROR_SUCCESS);
  b_test_search(pool);
  nexus_threads_pool_destroy(pool);
  b_test_votes();

  return 0;
}
