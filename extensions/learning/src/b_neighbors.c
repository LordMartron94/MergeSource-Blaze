#include <nexus.h>

#include <blaze.h>

#include "../blaze_learning.h"

/* Queries handed to a pool at once. */
#define B_NEIGHBORS_GRAIN 16U

typedef struct BNeighborsSearch {
  const BMatrixNdConstf64 *points;
  const BMatrixNdConstf64 *queries;
  uint32                  *indices;
  real64                  *distances; /* nullable */
  real64                  *workspace;
  uint32                   neighbours;
} BNeighborsSearch;

static boolean b_neighbors_matrix_is_finite(const BMatrixNdConstf64 *matrix) {
  size_t span;
  uint32 row;
  uint32 column;

  if (!blaze_matrixnd_layout_validate(matrix->elements, matrix->rows, matrix->columns, matrix->row_stride, matrix->capacity, NEXUS_SIZEOF(real64),
                                      &span)) {
    return FALSE;
  }

  for (row = 0; row < matrix->rows; row++) {
    for (column = 0; column < matrix->columns; column++) {
      if (!blaze_numerics_is_finitef64(matrix->elements[((size_t)row * matrix->row_stride) + column])) {
        return FALSE;
      }
    }
  }

  return TRUE;
}

/* Ordered by distance, then index, so that ties come out the same every time. */
static boolean b_neighbors_is_farther(real64 distance, uint32 index, real64 other_distance, uint32 other_index) {
  return (boolean)(distance > other_distance || (distance == other_distance && index > other_index));
}

/* Restores the max-heap below root: the farthest of the kept neighbours is on top. */
static void b_neighbors_sift(real64 *distances, uint32 *indices, uint32 count, uint32 root) {
  real64 distance = distances[root];
  uint32 index    = indices[root];

  for (;;) {
    uint32 child = (2U * root) + 1U;

    if (child >= count) {
      break;
    }

    if (child + 1U < count && b_neighbors_is_farther(distances[child + 1U], indices[child + 1U], distances[child], indices[child])) {
      child++;
    }

    if (!b_neighbors_is_farther(distances[child], indices[child], distance, index)) {
      break;
    }

    distances[root] = distances[child];
    indices[root]   = indices[child];
    root            = child;
  }

  distances[root] = distance;
  indices[root]   = index;
}

static void b_neighbors_range(uint_large begin, uint_large end, uint32 participant, void *user_data) {
  const BNeighborsSearch  *search     = (const BNeighborsSearch *)user_data;
  const BMatrixNdConstf64 *points     = search->points;
  uint32                   neighbours = search->neighbours;
  real64                  *heap       = search->workspace + ((size_t)participant * neighbours);
  uint_large               query;

  for (query = begin; query < end; query++) {
    const real64 *source  = search->queries->elements + (query * search->queries->row_stride);
    uint32       *indices = search->indices + (query * neighbours);
    uint32        point;
    uint32        slot;

    for (point = 0; point < neighbours; point++) {
      heap[point]    = blaze_kernel_squared_distancef64(source, points->elements + ((size_t)point * points->row_stride), points->columns);
      indices[point] = point;
    }

    for (slot = neighbours / 2U; slot > 0; slot--) {
      b_neighbors_sift(heap, indices, neighbours, slot - 1U);
    }

    for (point = neighbours; point < points->rows; point++) {
      real64 distance = blaze_kernel_squared_distancef64(source, points->elements + ((size_t)point * points->row_stride), points->columns);

      /* A later index never wins a tie, so only a strictly smaller distance enters. */
      if (distance < heap[0]) {
        heap[0]    = distance;
        indices[0] = point;
        b_neighbors_sift(heap, indices, neighbours, 0);
      }
    }

    /* Heap sort leaves the nearest first. */
    for (slot = neighbours - 1U; slot > 0; slot--) {
      real64 distance = heap[0];
      uint32 index    = indices[0];

      heap[0]       = heap[slot];
      indices[0]    = indices[slot];
      heap[slot]    = distance;
      indices[slot] = index;
      b_neighbors_sift(heap, indices, slot, 0);
    }

    if (search->distances != NULL) {
      for (slot = 0; slot < neighbours; slot++) {
        search->distances[(query * neighbours) + slot] = blaze_numerics_sqrtf64(heap[slot]);
      }
    }
  }
}

BMathStatus blaze_neighbors_search(const BMatrixNdConstf64 *points, const BMatrixNdConstf64 *queries, uint32 neighbours, uint32 *out_indices,
                                   real64 *out_distances, real64 *workspace, size_t workspace_count, NexusThreadsPool *pool) {
  BNeighborsSearch search;
  size_t           participants = 1;

  NEXUS_PROGRAM_PRECONDITION(points != NULL && queries != NULL && out_indices != NULL && workspace != NULL, "%s",
                             "search arguments must not be NULL");

  if (neighbours == 0 || neighbours > points->rows || !b_neighbors_matrix_is_finite(points) || !b_neighbors_matrix_is_finite(queries)) {
    return neighbours == 0 || neighbours > points->rows ? BMS_INVALID_ARGUMENT : BMS_NONFINITE;
  }

  if (points->columns != queries->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  if (pool != NULL && queries->rows > B_NEIGHBORS_GRAIN) {
    participants = (size_t)nexus_threads_pool_worker_count_get(pool) + 1U;
  } else {
    pool = NULL;
  }

  if (workspace_count < participants * neighbours) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  search.points     = points;
  search.queries    = queries;
  search.indices    = out_indices;
  search.distances  = out_distances;
  search.workspace  = workspace;
  search.neighbours = neighbours;

  if (pool != NULL) {
    nexus_threads_pool_range_run(pool, queries->rows, B_NEIGHBORS_GRAIN, b_neighbors_range, &search);
  } else {
    b_neighbors_range(0, queries->rows, 0, &search);
  }

  return BMS_SUCCESS;
}

/* The weight of one neighbour, given whether any neighbour matches the query exactly. */
static real64 b_neighbors_weight(const real64 *distances, uint32 slot, boolean exact) {
  if (distances == NULL) {
    return 1;
  }

  if (exact) {
    return distances[slot] == 0 ? 1 : 0;
  }

  return 1 / distances[slot];
}

/* Whether a query row of sorted distances has an exact match: the nearest comes first. */
static boolean b_neighbors_has_exact(const real64 *distances) {
  return (boolean)(distances != NULL && distances[0] == 0);
}

BMathStatus blaze_neighbors_classify(const uint32 *indices, const real64 *distances, size_t queries, uint32 neighbours, const uint32 *labels,
                                     uint32 classes, real64 *out_votes) {
  size_t query;
  uint32 slot;
  uint32 label;

  NEXUS_PROGRAM_PRECONDITION(indices != NULL && labels != NULL && out_votes != NULL, "%s", "vote arguments must not be NULL");

  if (queries == 0 || neighbours == 0 || classes == 0) {
    return BMS_INVALID_ARGUMENT;
  }

  for (query = 0; query < queries; query++) {
    const real64 *row   = distances != NULL ? distances + (query * neighbours) : NULL;
    real64       *votes = out_votes + (query * classes);
    boolean       exact = b_neighbors_has_exact(row);
    real64        total = 0;

    nexus_memory_bytes_clear(votes, classes * NEXUS_SIZEOF(real64));

    for (slot = 0; slot < neighbours; slot++) {
      real64 weight = b_neighbors_weight(row, slot, exact);

      label = labels[indices[(query * neighbours) + slot]];

      if (label >= classes) {
        return BMS_INVALID_ARGUMENT;
      }

      votes[label] += weight;
      total += weight;
    }

    for (label = 0; label < classes; label++) {
      votes[label] /= total;
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_neighbors_regress(const uint32 *indices, const real64 *distances, size_t queries, uint32 neighbours, const real64 *targets,
                                    real64 *out) {
  size_t query;
  uint32 slot;

  NEXUS_PROGRAM_PRECONDITION(indices != NULL && targets != NULL && out != NULL, "%s", "regression arguments must not be NULL");

  if (queries == 0 || neighbours == 0) {
    return BMS_INVALID_ARGUMENT;
  }

  for (query = 0; query < queries; query++) {
    const real64 *row   = distances != NULL ? distances + (query * neighbours) : NULL;
    boolean       exact = b_neighbors_has_exact(row);
    real64        total = 0;
    real64        sum   = 0;

    for (slot = 0; slot < neighbours; slot++) {
      real64 weight = b_neighbors_weight(row, slot, exact);

      sum += weight * targets[indices[(query * neighbours) + slot]];
      total += weight;
    }

    out[query] = sum / total;
  }

  return BMS_SUCCESS;
}
