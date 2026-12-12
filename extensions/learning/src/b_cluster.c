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

/* Grows the cluster of a core point over everything density reaches from it. */
static void b_cluster_density_grow(const BMatrixNdConstf64 *observations, real64 limit, const real64 *within, uint32 minimum_points, uint32 seed,
                                   uint32 cluster, uint32 *labels, real64 *queue) {
  uint32 head = 0;
  uint32 tail = 0;
  uint32 other;

  labels[seed]  = cluster;
  queue[tail++] = (real64)seed;

  while (head < tail) {
    uint32        point  = (uint32)queue[head++];
    const real64 *source = observations->elements + ((size_t)point * observations->row_stride);

    for (other = 0; other < observations->rows; other++) {
      if (labels[other] != BLAZE_CLUSTER_NOISE ||
          blaze_kernel_squared_distancef64(source, observations->elements + ((size_t)other * observations->row_stride), observations->columns) >
              limit) {
        continue;
      }

      labels[other] = cluster;

      /* Border points join but do not spread the cluster further. */
      if (within[other] >= (real64)minimum_points) {
        queue[tail++] = (real64)other;
      }
    }
  }
}

BMathStatus blaze_cluster_dbscan_fit(const BMatrixNdConstf64 *observations, real64 radius, uint32 minimum_points, uint32 *out_labels,
                                     real64 *workspace, size_t workspace_count, uint32 *out_cluster_count) {
  real64 *within;
  real64 *queue;
  real64  limit;
  uint32  rows;
  uint32  row;
  uint32  other;
  uint32  clusters = 0;

  NEXUS_PROGRAM_PRECONDITION(observations != NULL && out_labels != NULL && workspace != NULL && out_cluster_count != NULL, "%s",
                             "density clustering arguments must not be NULL");

  rows = observations->rows;

  if (!b_cluster_matrix_is_valid(observations) || !(radius >= 0) || minimum_points == 0) {
    return BMS_INVALID_ARGUMENT;
  }

  if (workspace_count < (size_t)2 * rows) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  if (!b_cluster_data_is_finite(observations)) {
    return BMS_NONFINITE;
  }

  within = workspace;
  queue  = workspace + rows;
  limit  = radius * radius;

  /* Each pair is measured once and counted for both ends. */
  for (row = 0; row < rows; row++) {
    within[row]     = 1;
    out_labels[row] = BLAZE_CLUSTER_NOISE;
  }

  for (row = 0; row < rows; row++) {
    const real64 *source = observations->elements + ((size_t)row * observations->row_stride);

    for (other = row + 1U; other < rows; other++) {
      if (blaze_kernel_squared_distancef64(source, observations->elements + ((size_t)other * observations->row_stride), observations->columns) <=
          limit) {
        within[row] += 1;
        within[other] += 1;
      }
    }
  }

  for (row = 0; row < rows; row++) {
    if (out_labels[row] == BLAZE_CLUSTER_NOISE && within[row] >= (real64)minimum_points) {
      b_cluster_density_grow(observations, limit, within, minimum_points, row, clusters++, out_labels, queue);
    }
  }

  *out_cluster_count = clusters;

  return BMS_SUCCESS;
}

/* The place of the pair (low, high), low < high, in the packed upper triangle. */
static size_t b_cluster_pair_index(size_t low, size_t high, size_t rows) {
  return (low * ((2U * rows) - low - 1U) / 2U) + (high - low - 1U);
}

static int32 b_cluster_merge_compare(const void *left, const void *right, void *context) {
  const BClusterMerge *first  = (const BClusterMerge *)left;
  const BClusterMerge *second = (const BClusterMerge *)right;

  (void)context;

  if (first->distance != second->distance) {
    return first->distance < second->distance ? -1 : 1;
  }

  /* Equal heights keep the order they were found in, held in size until relabelling. */
  return (int32)(first->size > second->size) - (int32)(first->size < second->size);
}

static uint32 b_cluster_root_find(uint32 *parents, uint32 node) {
  while (parents[node] != node) {
    parents[node] = parents[parents[node]];
    node          = parents[node];
  }

  return node;
}

BMathStatus blaze_cluster_linkage_workspace_count_get(uint32 rows, size_t *out_count) {
  NEXUS_PROGRAM_PRECONDITION(out_count != NULL, "%s", "count output must not be NULL");

  if (rows < 2U || rows > (uint32)1U << 20U) {
    return BMS_INVALID_ARGUMENT;
  }

  /* The packed distances, and per observation a size, a chain slot and two words of union-find. */
  *out_count = ((size_t)rows * (rows - 1U) / 2U) + ((size_t)4 * rows);

  return BMS_SUCCESS;
}

BMathStatus blaze_cluster_linkage_compute(const BMatrixNdConstf64 *observations, BClusterLinkage linkage, BClusterMerge *out_merges,
                                          real64 *workspace, size_t workspace_count) {
  NexusDataArray array;
  size_t         required;
  size_t         rows;
  real64        *distances;
  real64        *sizes; /* 0 once a group has been merged away */
  real64        *chain;
  uint32        *parents;
  uint32        *members;
  size_t         row;
  size_t         other;
  size_t         length = 0;
  uint32         merge;
  BMathStatus    status;

  NEXUS_PROGRAM_PRECONDITION(observations != NULL && out_merges != NULL && workspace != NULL, "%s", "linkage arguments must not be NULL");

  status = blaze_cluster_linkage_workspace_count_get(observations->rows, &required);

  if (status != BMS_SUCCESS || !b_cluster_matrix_is_valid(observations) || linkage < BCL_SINGLE || linkage > BCL_WARD) {
    return BMS_INVALID_ARGUMENT;
  }

  if (workspace_count < required) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  if (!b_cluster_data_is_finite(observations)) {
    return BMS_NONFINITE;
  }

  rows      = observations->rows;
  distances = workspace;
  sizes     = distances + (rows * (rows - 1U) / 2U);
  chain     = sizes + rows;
  parents   = (uint32 *)(void *)(chain + rows);
  members   = (uint32 *)(void *)(chain + (2U * rows));

  /* Ward's update is exact on squared distances. */
  for (row = 0; row < rows; row++) {
    const real64 *source = observations->elements + (row * observations->row_stride);

    sizes[row] = 1;

    for (other = row + 1U; other < rows; other++) {
      real64 square = blaze_kernel_squared_distancef64(source, observations->elements + (other * observations->row_stride), observations->columns);

      if (!blaze_numerics_is_finitef64(square)) {
        return BMS_NONFINITE;
      }

      distances[b_cluster_pair_index(row, other, rows)] = linkage == BCL_WARD ? square : blaze_numerics_sqrtf64(square);
    }
  }

  /* Follow nearest neighbours until two groups are each other's: those can merge at once. */
  for (merge = 0; merge < rows - 1U; merge++) {
    size_t first;
    size_t second;
    real64 height;
    real64 first_size;
    real64 second_size;

    if (length == 0) {
      for (row = 0; sizes[row] == 0; row++) {
      }

      chain[length++] = (real64)row;
    }

    for (;;) {
      size_t top     = (size_t)chain[length - 1U];
      size_t nearest = rows;
      real64 closest = BLAZE_NUMERICS_INFINITY_F64;

      /* Prefer the previous link on a tie, so that the chain cannot circle. */
      if (length > 1U) {
        nearest = (size_t)chain[length - 2U];
        closest = distances[b_cluster_pair_index(top < nearest ? top : nearest, top < nearest ? nearest : top, rows)];
      }

      for (other = 0; other < rows; other++) {
        real64 distance;

        if (other == top || sizes[other] == 0) {
          continue;
        }

        distance = distances[b_cluster_pair_index(top < other ? top : other, top < other ? other : top, rows)];

        if (distance < closest) {
          closest = distance;
          nearest = other;
        }
      }

      if (length > 1U && nearest == (size_t)chain[length - 2U]) {
        first  = top < nearest ? top : nearest;
        second = top < nearest ? nearest : top;
        height = closest;
        length -= 2U;
        break;
      }

      chain[length++] = (real64)nearest;
    }

    first_size  = sizes[first];
    second_size = sizes[second];

    /* The merged group takes the higher slot; its distances follow Lance and Williams. */
    for (other = 0; other < rows; other++) {
      size_t near_index;
      size_t far_index;
      real64 near;
      real64 far;

      if (other == first || other == second || sizes[other] == 0) {
        continue;
      }

      near_index = b_cluster_pair_index(first < other ? first : other, first < other ? other : first, rows);
      far_index  = b_cluster_pair_index(second < other ? second : other, second < other ? other : second, rows);
      near       = distances[near_index];
      far        = distances[far_index];

      switch (linkage) {
      case BCL_SINGLE:
        far = blaze_numerics_fminf64(near, far);
        break;
      case BCL_COMPLETE:
        far = blaze_numerics_fmaxf64(near, far);
        break;
      case BCL_AVERAGE:
        far = ((first_size * near) + (second_size * far)) / (first_size + second_size);
        break;
      default:
        far = (((first_size + sizes[other]) * near) + ((second_size + sizes[other]) * far) - (sizes[other] * height)) /
              (first_size + second_size + sizes[other]);
        break;
      }

      distances[far_index] = far;
    }

    sizes[first]  = 0;
    sizes[second] = first_size + second_size;

    out_merges[merge].first    = (uint32)first;
    out_merges[merge].second   = (uint32)second;
    out_merges[merge].distance = linkage == BCL_WARD ? blaze_numerics_sqrtf64(height) : height;
    out_merges[merge].size     = merge; /* the order found, until relabelled below */
  }

  /* The chain finds merges out of height order: sort them, then name the groups. */
  array = nexus_data_array_view_create(out_merges, NEXUS_SIZEOF(BClusterMerge), rows - 1U);
  nexus_data_array_sort(&array, b_cluster_merge_compare, NULL);

  for (row = 0; row < rows; row++) {
    parents[row] = (uint32)row;
    members[row] = 1;
  }

  for (merge = 0; merge < rows - 1U; merge++) {
    uint32 first  = b_cluster_root_find(parents, out_merges[merge].first);
    uint32 second = b_cluster_root_find(parents, out_merges[merge].second);
    uint32 size   = members[first] + members[second];

    /* The group's name lives in chain, indexed by its union-find root. */
    uint32 first_name  = members[first] == 1U ? first : (uint32)chain[first];
    uint32 second_name = members[second] == 1U ? second : (uint32)chain[second];

    out_merges[merge].first  = first_name < second_name ? first_name : second_name;
    out_merges[merge].second = first_name < second_name ? second_name : first_name;
    out_merges[merge].size   = size;

    parents[first]  = second;
    members[second] = size;
    chain[second]   = (real64)(rows + merge);
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_cluster_linkage_cut(const BClusterMerge *merges, uint32 rows, uint32 clusters, uint32 *out_labels, uint32 *workspace,
                                      size_t workspace_count) {
  uint32 *parents;
  uint32 *leaves; /* one observation inside each merged group */
  uint32  row;
  uint32  merge;
  uint32  count = 0;

  NEXUS_PROGRAM_PRECONDITION(merges != NULL && out_labels != NULL && workspace != NULL, "%s", "cut arguments must not be NULL");

  if (rows < 2U || clusters == 0 || clusters > rows) {
    return BMS_INVALID_ARGUMENT;
  }

  if (workspace_count < (size_t)2 * rows) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  parents = workspace;
  leaves  = workspace + rows;

  for (row = 0; row < rows; row++) {
    parents[row] = row;
  }

  /* Applying all but the last clusters - 1 merges leaves that many groups. */
  for (merge = 0; merge < rows - clusters; merge++) {
    uint32 first  = merges[merge].first;
    uint32 second = merges[merge].second;

    if (first >= rows + merge || second >= rows + merge) {
      return BMS_INVALID_ARGUMENT;
    }

    first  = first < rows ? first : leaves[first - rows];
    second = second < rows ? second : leaves[second - rows];

    leaves[merge]                                = first;
    parents[b_cluster_root_find(parents, first)] = b_cluster_root_find(parents, second);
  }

  for (row = 0; row < rows; row++) {
    leaves[row] = BLAZE_CLUSTER_NOISE;
  }

  /* leaves now maps each root to its cluster number. */
  for (row = 0; row < rows; row++) {
    uint32 root = b_cluster_root_find(parents, row);

    if (leaves[root] == BLAZE_CLUSTER_NOISE) {
      leaves[root] = count++;
    }

    out_labels[row] = leaves[root];
  }

  return BMS_SUCCESS;
}
