#include <nexus.h>
#include <blaze.h>

#include "../blaze_learning.h"

/* Extents above this make no sense in memory and keep every count within 64 bits. */
#define B_CLUSTER_EXTENT_LIMIT ((uint32)1U << 30U)

/* Rows handed to a pool at once. */
#define B_CLUSTER_GRAIN 256U

/* One assignment pass, shared with the pool. */
typedef struct BClusterAssignment {
  const real64 *observations;
  const real64 *centers;
  uint32       *labels;
  real64       *distances; /* to the chosen center; nullable */
  size_t        row_stride;
  size_t        center_stride;
  uint32        columns;
  uint32        clusters;
} BClusterAssignment;

static boolean b_cluster_matrix_is_valid(const BMatrixNdConstf64 *matrix) {
  size_t span;

  return blaze_matrixnd_layout_validate(matrix->elements, matrix->rows, matrix->columns, matrix->row_stride, matrix->capacity, NEXUS_SIZEOF(real64),
                                        &span);
}

static void b_cluster_assign_range(uint_large begin, uint_large end, uint32 participant, void *user_data) {
  const BClusterAssignment *pass = (const BClusterAssignment *)user_data;
  uint_large                row;

  (void)participant;

  for (row = begin; row < end; row++) {
    const real64 *observation = pass->observations + (row * pass->row_stride);
    real64        nearest     = BLAZE_NUMERICS_INFINITY_F64;
    uint32        label       = 0;
    uint32        cluster;

    for (cluster = 0; cluster < pass->clusters; cluster++) {
      real64 distance = blaze_kernel_squared_distancef64(observation, pass->centers + ((size_t)cluster * pass->center_stride), pass->columns);

      if (distance < nearest) {
        nearest = distance;
        label   = cluster;
      }
    }

    pass->labels[row] = label;

    if (pass->distances != NULL) {
      pass->distances[row] = nearest;
    }
  }
}

static void b_cluster_assign_run(BClusterAssignment *pass, uint32 rows, NexusThreadsPool *pool) {
  if (pool != NULL && rows > B_CLUSTER_GRAIN) {
    nexus_threads_pool_range_run(pool, rows, B_CLUSTER_GRAIN, b_cluster_assign_range, pass);
  } else {
    b_cluster_assign_range(0, rows, 0, pass);
  }
}

static boolean b_cluster_data_is_finite(const BMatrixNdConstf64 *matrix) {
  uint32 row;
  uint32 column;

  for (row = 0; row < matrix->rows; row++) {
    for (column = 0; column < matrix->columns; column++) {
      if (!blaze_numerics_is_finitef64(matrix->elements[((size_t)row * matrix->row_stride) + column])) {
        return FALSE;
      }
    }
  }

  return TRUE;
}

/* Shared argument checks of seeding and fitting. */
static BMathStatus b_cluster_arguments_validate(const BMatrixNdConstf64 *observations, const BMatrixNdf64 *centers, size_t workspace_count) {
  size_t      required;
  size_t      span;
  BMathStatus status;

  status = blaze_cluster_kmeans_workspace_count_get(observations->rows, observations->columns, centers->rows, &required);

  if (status != BMS_SUCCESS || !b_cluster_matrix_is_valid(observations) ||
      !blaze_matrixnd_layout_validate(centers->elements, centers->rows, centers->columns, centers->row_stride, centers->capacity,
                                      NEXUS_SIZEOF(real64), &span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (centers->columns != observations->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  if (workspace_count < required) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  return b_cluster_data_is_finite(observations) ? BMS_SUCCESS : BMS_NONFINITE;
}

BMathStatus blaze_cluster_kmeans_workspace_count_get(uint32 rows, uint32 columns, uint32 clusters, size_t *out_count) {
  NEXUS_PROGRAM_PRECONDITION(out_count != NULL, "%s", "count output must not be NULL");

  if (rows == 0 || columns == 0 || clusters == 0 || clusters > rows || rows > B_CLUSTER_EXTENT_LIMIT || columns > B_CLUSTER_EXTENT_LIMIT) {
    return BMS_INVALID_ARGUMENT;
  }

  /* A distance and a previous label per row, the new centers, a count per cluster and two column scratches. */
  *out_count = ((size_t)2 * rows) + ((size_t)clusters * columns) + clusters + ((size_t)2 * columns);

  return BMS_SUCCESS;
}

BMathStatus blaze_cluster_kmeans_seed(const BMatrixNdConstf64 *observations, const real64 *uniforms, BMatrixNdf64 *out_centers, real64 *workspace,
                                      size_t workspace_count) {
  real64     *distances;
  uint32      rows;
  uint32      columns;
  uint32      cluster;
  uint32      chosen;
  uint32      row;
  BMathStatus status;

  NEXUS_PROGRAM_PRECONDITION(observations != NULL && uniforms != NULL && out_centers != NULL && workspace != NULL, "%s",
                             "seeding arguments must not be NULL");

  status = b_cluster_arguments_validate(observations, out_centers, workspace_count);

  if (status != BMS_SUCCESS) {
    return status;
  }

  rows      = observations->rows;
  columns   = observations->columns;
  distances = workspace;

  for (cluster = 0; cluster < out_centers->rows; cluster++) {
    if (!(uniforms[cluster] >= 0 && uniforms[cluster] < 1)) {
      return BMS_INVALID_ARGUMENT;
    }
  }

  for (row = 0; row < rows; row++) {
    distances[row] = BLAZE_NUMERICS_INFINITY_F64;
  }

  chosen = (uint32)(uniforms[0] * (real64)rows);

  for (cluster = 0;; cluster++) {
    real64       *center = out_centers->elements + ((size_t)cluster * out_centers->row_stride);
    const real64 *source = observations->elements + ((size_t)chosen * observations->row_stride);
    real64        total  = 0;
    real64        target;

    nexus_memory_bytes_copy(source, center, columns * NEXUS_SIZEOF(real64));

    if (cluster + 1U >= out_centers->rows) {
      return BMS_SUCCESS;
    }

    for (row = 0; row < rows; row++) {
      real64 distance = blaze_kernel_squared_distancef64(observations->elements + ((size_t)row * observations->row_stride), center, columns);

      distances[row] = blaze_numerics_fminf64(distances[row], distance);
      total += distances[row];
    }

    if (!blaze_numerics_is_finitef64(total)) {
      return BMS_NONFINITE;
    }

    if (total <= 0) {
      /* Every observation sits on a center already: any one will do. */
      chosen = (uint32)(uniforms[cluster + 1U] * (real64)rows);
      continue;
    }

    target = uniforms[cluster + 1U] * total;

    /* The first observation whose running share passes the target; zero shares are never picked. */
    for (row = 0, chosen = 0; row < rows; row++) {
      if (distances[row] > 0) {
        chosen = row;
        target -= distances[row];

        if (target < 0) {
          break;
        }
      }
    }
  }
}

BMathStatus blaze_cluster_kmeans_fit(const BMatrixNdConstf64 *observations, real64 tolerance, uint32 maximum_iterations, BMatrixNdf64 *centers,
                                     uint32 *out_labels, real64 *workspace, size_t workspace_count, NexusThreadsPool *pool,
                                     BClusterKmeansResult *out_result) {
  BClusterAssignment pass;
  real64            *distances;
  uint32            *previous;
  real64            *sums;
  real64            *counts;
  real64            *mean;
  real64            *spread;
  real64             variance = 0;
  real64             movement;
  uint32             rows;
  uint32             columns;
  uint32             clusters;
  uint32             cluster;
  uint32             row;
  uint32             column;
  boolean            settled = FALSE;
  BMathStatus        status;

  NEXUS_PROGRAM_PRECONDITION(observations != NULL && centers != NULL && out_labels != NULL && workspace != NULL && out_result != NULL, "%s",
                             "k-means arguments must not be NULL");

  status = b_cluster_arguments_validate(observations, centers, workspace_count);

  if (status != BMS_SUCCESS) {
    return status;
  }

  if (!(tolerance >= 0) || maximum_iterations == 0) {
    return BMS_INVALID_ARGUMENT;
  }

  rows      = observations->rows;
  columns   = observations->columns;
  clusters  = centers->rows;
  distances = workspace;
  previous  = (uint32 *)(void *)(distances + rows);
  sums      = distances + ((size_t)2 * rows);
  counts    = sums + ((size_t)clusters * columns);
  mean      = counts + clusters;
  spread    = mean + columns;

  for (cluster = 0; cluster < clusters; cluster++) {
    for (column = 0; column < columns; column++) {
      if (!blaze_numerics_is_finitef64(centers->elements[((size_t)cluster * centers->row_stride) + column])) {
        return BMS_NONFINITE;
      }
    }
  }

  /* The tolerance is relative to how spread out the data is. */
  nexus_memory_bytes_clear(mean, (size_t)2 * columns * NEXUS_SIZEOF(real64));

  for (row = 0; row < rows; row++) {
    blaze_kernel_add_scaledf64(1, observations->elements + ((size_t)row * observations->row_stride), mean, columns);
  }

  for (column = 0; column < columns; column++) {
    mean[column] /= (real64)rows;
  }

  for (row = 0; row < rows; row++) {
    for (column = 0; column < columns; column++) {
      real64 away = observations->elements[((size_t)row * observations->row_stride) + column] - mean[column];

      spread[column] += away * away;
    }
  }

  for (column = 0; column < columns; column++) {
    variance += spread[column] / (real64)rows;
  }

  variance /= (real64)columns;

  pass.observations  = observations->elements;
  pass.centers       = centers->elements;
  pass.labels        = out_labels;
  pass.distances     = distances;
  pass.row_stride    = observations->row_stride;
  pass.center_stride = centers->row_stride;
  pass.columns       = columns;
  pass.clusters      = clusters;

  b_cluster_assign_run(&pass, rows, pool);

  for (out_result->iterations = 0;;) {
    uint32  changed   = 0;
    boolean relocated = FALSE;

    nexus_memory_bytes_clear(sums, ((size_t)clusters * columns) * NEXUS_SIZEOF(real64));
    nexus_memory_bytes_clear(counts, clusters * NEXUS_SIZEOF(real64));

    for (row = 0; row < rows; row++) {
      uint32 label = out_labels[row];

      blaze_kernel_add_scaledf64(1, observations->elements + ((size_t)row * observations->row_stride), sums + ((size_t)label * columns), columns);
      counts[label] += 1;
    }

    /* An empty cluster takes the observation farthest from its center, from a cluster that can spare one. */
    for (cluster = 0; cluster < clusters; cluster++) {
      uint32        farthest = rows;
      const real64 *taken;

      if (counts[cluster] > 0) {
        continue;
      }

      for (row = 0; row < rows; row++) {
        if (counts[out_labels[row]] > 1 && (farthest == rows || distances[row] > distances[farthest])) {
          farthest = row;
        }
      }

      taken = observations->elements + ((size_t)farthest * observations->row_stride);
      blaze_kernel_add_scaledf64(-1, taken, sums + ((size_t)out_labels[farthest] * columns), columns);
      counts[out_labels[farthest]] -= 1;
      nexus_memory_bytes_copy(taken, sums + ((size_t)cluster * columns), columns * NEXUS_SIZEOF(real64));
      counts[cluster]      = 1;
      out_labels[farthest] = cluster;
      distances[farthest]  = 0;
      relocated            = TRUE;
    }

    movement = 0;

    for (cluster = 0; cluster < clusters; cluster++) {
      real64 *center = centers->elements + ((size_t)cluster * centers->row_stride);
      real64 *sum    = sums + ((size_t)cluster * columns);

      for (column = 0; column < columns; column++) {
        sum[column] /= counts[cluster];
      }

      movement += blaze_kernel_squared_distancef64(sum, center, columns);
      nexus_memory_bytes_copy(sum, center, columns * NEXUS_SIZEOF(real64));
    }

    out_result->iterations++;

    nexus_memory_bytes_copy(out_labels, previous, rows * NEXUS_SIZEOF(uint32));
    b_cluster_assign_run(&pass, rows, pool);

    for (row = 0; row < rows; row++) {
      changed += (uint32)(previous[row] != out_labels[row]);
    }

    settled = (boolean)(!relocated && (changed == 0 || movement <= tolerance * variance));

    if (settled || out_result->iterations >= maximum_iterations) {
      break;
    }
  }

  out_result->inertia = blaze_kernel_sumf64(distances, rows);

  if (!blaze_numerics_is_finitef64(out_result->inertia)) {
    return BMS_NONFINITE;
  }

  return settled ? BMS_SUCCESS : BMS_LIMIT;
}

BMathStatus blaze_cluster_kmeans_assign(const BMatrixNdConstf64 *observations, const BMatrixNdConstf64 *centers, uint32 *out_labels) {
  BClusterAssignment pass;

  NEXUS_PROGRAM_PRECONDITION(observations != NULL && centers != NULL && out_labels != NULL, "%s", "assignment arguments must not be NULL");

  if (!b_cluster_matrix_is_valid(observations) || !b_cluster_matrix_is_valid(centers)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (centers->columns != observations->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  pass.observations  = observations->elements;
  pass.centers       = centers->elements;
  pass.labels        = out_labels;
  pass.distances     = NULL;
  pass.row_stride    = observations->row_stride;
  pass.center_stride = centers->row_stride;
  pass.columns       = observations->columns;
  pass.clusters      = centers->rows;

  b_cluster_assign_range(0, observations->rows, 0, &pass);

  return BMS_SUCCESS;
}
