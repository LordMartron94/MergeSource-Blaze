#include <nexus.h>

#include <blaze.h>

#include "../blaze_learning.h"

/* Extents beyond these keep no sense in memory; within them every count fits 64 bits. */
#define B_TREE_ROW_LIMIT    ((uint32)1U << 30U)
#define B_TREE_COLUMN_LIMIT ((uint32)1U << 20U)
#define B_TREE_OUTPUT_LIMIT ((uint32)1U << 16U)
#define B_TREE_WORKER_LIMIT ((uint32)1U << 10U)
#define B_TREE_CELL_LIMIT   ((size_t)1U << 40U)

/* A gain this far below zero, relative to the node's score, is rounding. */
#define B_TREE_GAIN_SLACK 1.0e-12

/* The data every tree of a fit shares: each column contiguous, and its rows in order of value. */
typedef struct BTreePrepared {
  real64 *values;
  uint32 *order;
  uint32  rows;
  uint32  columns;
} BTreePrepared;

/* One participant's scratch. */
typedef struct BTreeScratch {
  uint32 *lists;     /* columns by rows: the sample, sorted by each column */
  uint32 *spare;     /* rows */
  uint32 *goes_left; /* rows */
  uint32 *counts;    /* rows: times each row was sampled */
  uint32 *begins;    /* per node, its range in every list */
  uint32 *ends;
  uint32 *depths;
  uint32 *features; /* columns */
  real64 *total;    /* outputs */
  real64 *left;     /* outputs */
} BTreeScratch;

/* What one tree is grown from and into. */
typedef struct BTreeGrowth {
  const BTreePrepared *prepared;
  const BTreeOptions  *options;
  const uint32        *labels;    /* class targets, or NULL */
  const real64        *gradients; /* otherwise the target or negative gradient */
  const real64        *hessians;  /* NULL for weights of 1 */
  BTreeScratch         scratch;
  BTreeNode           *nodes;
  real64              *values;
  real64               regularization;
  uint32               capacity;
  uint32               outputs;
  boolean              entropy;
} BTreeGrowth;

/* One forest fit, shared with the pool. */
typedef struct BTreeForest {
  BTreeGrowth growth; /* without scratch and storage */
  BTreeModel *model;
  real64     *scratch; /* one block per participant */
  size_t      scratch_count;
  boolean     bootstrap;
} BTreeForest;

static boolean b_tree_matrix_is_valid(const BMatrixNdConstf64 *matrix) {
  size_t span;

  return blaze_matrixnd_layout_validate(matrix->elements, matrix->rows, matrix->columns, matrix->row_stride, matrix->capacity, NEXUS_SIZEOF(real64),
                                        &span);
}

/* The real64 elements that hold count 32-bit words. */
static size_t b_tree_words(size_t count) {
  return (count + 1U) / 2U;
}

static size_t b_tree_scratch_count(uint32 rows, uint32 columns, uint32 outputs, uint32 capacity) {
  return b_tree_words(((size_t)columns * rows) + ((size_t)3 * rows) + ((size_t)3 * capacity) + columns) + ((size_t)2 * outputs);
}

/* The prepared data, then three vectors: the sort's scratch first, boosting's after. */
static size_t b_tree_shared_count(uint32 rows, uint32 columns) {
  return ((size_t)columns * rows) + b_tree_words((size_t)columns * rows) + ((size_t)3 * rows);
}

BMathStatus blaze_tree_node_capacity_get(uint32 rows, uint32 maximum_depth, uint32 minimum_leaf, uint32 *out_count) {
  uint32 leaves;
  uint32 count;

  NEXUS_PROGRAM_PRECONDITION(out_count != NULL, "%s", "count output must not be NULL");

  if (rows == 0 || rows > B_TREE_ROW_LIMIT || minimum_leaf == 0) {
    return BMS_INVALID_ARGUMENT;
  }

  leaves = rows / minimum_leaf;
  count  = leaves > 1U ? (2U * leaves) - 1U : 1U;

  if (maximum_depth > 0 && maximum_depth < 30U && ((uint32)2U << maximum_depth) - 1U < count) {
    count = ((uint32)2U << maximum_depth) - 1U;
  }

  *out_count = count;

  return BMS_SUCCESS;
}

BMathStatus blaze_tree_workspace_count_get(uint32 rows, uint32 columns, uint32 outputs, uint32 node_capacity, uint32 participants,
                                           size_t *out_count) {
  NEXUS_PROGRAM_PRECONDITION(out_count != NULL, "%s", "count output must not be NULL");

  if (rows == 0 || rows > B_TREE_ROW_LIMIT || columns == 0 || columns > B_TREE_COLUMN_LIMIT || (size_t)rows * columns > B_TREE_CELL_LIMIT ||
      outputs == 0 || outputs > B_TREE_OUTPUT_LIMIT || node_capacity == 0 || participants == 0 || participants > B_TREE_WORKER_LIMIT) {
    return BMS_INVALID_ARGUMENT;
  }

  *out_count = b_tree_shared_count(rows, columns) + (participants * b_tree_scratch_count(rows, columns, outputs, node_capacity));

  return BMS_SUCCESS;
}

/* The bits of a finite real as an unsigned key that sorts the same way. */
static uint64 b_tree_key(real64 value) {
  uint64 bits;

  nexus_memory_bytes_copy(&value, &bits, NEXUS_SIZEOF(bits));

  return (bits >> 63U) != 0 ? ~bits : bits | ((uint64)1U << 63U);
}

/* Copies the columns out and sorts each once; returns BMS_NONFINITE on a NaN or infinity. */
static BMathStatus b_tree_data_prepare(const BMatrixNdConstf64 *observations, real64 *workspace, BTreePrepared *prepared) {
  uint32  rows    = observations->rows;
  uint32  columns = observations->columns;
  uint32  row;
  uint32  column;
  uint64 *keys;
  uint64 *spare_keys;
  uint32 *spare_order;

  prepared->rows    = rows;
  prepared->columns = columns;
  prepared->values  = workspace;
  prepared->order   = (uint32 *)(void *)(workspace + ((size_t)columns * rows));
  keys              = (uint64 *)(void *)(workspace + ((size_t)columns * rows) + b_tree_words((size_t)columns * rows));
  spare_keys        = keys + rows;
  spare_order       = (uint32 *)(void *)(spare_keys + rows);

  for (column = 0; column < columns; column++) {
    real64 *values = prepared->values + ((size_t)column * rows);
    uint32 *order  = prepared->order + ((size_t)column * rows);

    for (row = 0; row < rows; row++) {
      real64 value = observations->elements[((size_t)row * observations->row_stride) + column];

      if (!blaze_numerics_is_finitef64(value)) {
        return BMS_NONFINITE;
      }

      values[row] = value;
      keys[row]   = b_tree_key(value);
      order[row]  = row;
    }

    nexus_data_keys_radix_sort(keys, order, rows, spare_keys, spare_order);
  }

  return BMS_SUCCESS;
}

static void b_tree_scratch_bind(real64 *memory, uint32 rows, uint32 columns, uint32 outputs, uint32 capacity, BTreeScratch *scratch) {
  uint32 *words = (uint32 *)(void *)memory;

  scratch->lists     = words;
  scratch->spare     = scratch->lists + ((size_t)columns * rows);
  scratch->goes_left = scratch->spare + rows;
  scratch->counts    = scratch->goes_left + rows;
  scratch->begins    = scratch->counts + rows;
  scratch->ends      = scratch->begins + capacity;
  scratch->depths    = scratch->ends + capacity;
  scratch->features  = scratch->depths + capacity;
  scratch->total     = memory + b_tree_words(((size_t)columns * rows) + ((size_t)3 * rows) + ((size_t)3 * capacity) + columns);
  scratch->left      = scratch->total + outputs;
}

/* A node's or side's share of the objective, from its gradient sums and weight. */
static real64 b_tree_score(const BTreeGrowth *growth, const real64 *sums, const real64 *less, real64 weight) {
  real64 score = 0;
  uint32 output;

  for (output = 0; output < growth->outputs; output++) {
    real64 sum = less != NULL ? sums[output] - less[output] : sums[output];

    if (!growth->entropy) {
      score += sum * sum;
    } else if (sum > 0) {
      score += sum * blaze_numerics_logf64(sum / weight);
    }
  }

  if (growth->entropy) {
    return score;
  }

  return weight + growth->regularization > 0 ? score / (weight + growth->regularization) : 0;
}

static void b_tree_row_add(const BTreeGrowth *growth, uint32 row, real64 *sums, real64 *weight) {
  if (growth->labels != NULL) {
    sums[growth->labels[row]] += 1;
    *weight += 1;
  } else {
    sums[0] += growth->gradients[row];
    *weight += growth->hessians != NULL ? growth->hessians[row] : 1;
  }
}

static boolean b_tree_rows_differ(const BTreeGrowth *growth, uint32 first, uint32 second) {
  if (growth->labels != NULL) {
    return (boolean)(growth->labels[first] != growth->labels[second]);
  }

  return (boolean)(growth->gradients[first] != growth->gradients[second] ||
                   (growth->hessians != NULL && growth->hessians[first] != growth->hessians[second]));
}

/* The best split of one node on one column; improves *gain, *position and *threshold. */
static boolean b_tree_column_scan(const BTreeGrowth *growth, uint32 column, uint32 begin, uint32 end, real64 weight, real64 parent, real64 *gain,
                                  uint32 *position, real64 *threshold) {
  const uint32 *list    = growth->scratch.lists + ((size_t)column * growth->prepared->rows);
  const real64 *values  = growth->prepared->values + ((size_t)column * growth->prepared->rows);
  real64       *left    = growth->scratch.left;
  uint32        minimum = growth->options->minimum_leaf;
  real64        behind  = 0;
  boolean       found   = FALSE;
  uint32        index;

  nexus_memory_bytes_clear(left, growth->outputs * NEXUS_SIZEOF(real64));

  for (index = begin; index + 1U < end; index++) {
    real64 value;
    real64 next;
    real64 candidate;

    b_tree_row_add(growth, list[index], left, &behind);

    if (index + 1U - begin < minimum) {
      continue;
    }

    if (end - index - 1U < minimum) {
      break;
    }

    value = values[list[index]];
    next  = values[list[index + 1U]];

    if (!(next > value)) {
      continue;
    }

    candidate = b_tree_score(growth, left, NULL, behind) + b_tree_score(growth, growth->scratch.total, left, weight - behind) - parent;

    if (candidate > *gain) {
      real64 middle = (0.5 * value) + (0.5 * next);

      *gain      = candidate;
      *position  = index + 1U - begin;
      *threshold = middle < next ? middle : value;
      found      = TRUE;
    }
  }

  return found;
}

/*
The scan above for one real target, written out flat: this is the inner loop of
regression trees and of boosting.
*/
static boolean b_tree_column_scan_single(const BTreeGrowth *growth, uint32 column, uint32 begin, uint32 end, real64 weight, real64 parent,
                                         real64 *gain, uint32 *position, real64 *threshold) {
  const uint32 *list      = growth->scratch.lists + ((size_t)column * growth->prepared->rows);
  const real64 *values    = growth->prepared->values + ((size_t)column * growth->prepared->rows);
  const real64 *gradients = growth->gradients;
  const real64 *hessians  = growth->hessians;
  real64        total     = growth->scratch.total[0];
  real64        penalty   = growth->regularization;
  uint32        first     = begin + growth->options->minimum_leaf - 1U; /* the first position with a full left side */
  uint32        stop      = end - growth->options->minimum_leaf;        /* and the one past the last with a full right side */
  real64        sum       = 0;
  real64        behind    = 0;
  boolean       found     = FALSE;
  uint32        index;

  for (index = begin; index < first; index++) {
    sum += gradients[list[index]];
    behind += hessians != NULL ? hessians[list[index]] : 1;
  }

  for (index = first; index < stop; index++) {
    uint32 row   = list[index];
    real64 value = values[row];
    real64 next  = values[list[index + 1U]];
    real64 rest;
    real64 ahead;
    real64 candidate;

    sum += gradients[row];
    behind += hessians != NULL ? hessians[row] : 1;

    if (!(next > value)) {
      continue;
    }

    rest      = total - sum;
    ahead     = weight - behind;
    candidate = (behind + penalty > 0 ? sum * sum / (behind + penalty) : 0) + (ahead + penalty > 0 ? rest * rest / (ahead + penalty) : 0) - parent;

    if (candidate > *gain) {
      real64 middle = (0.5 * value) + (0.5 * next);

      *gain      = candidate;
      *position  = index + 1U - begin;
      *threshold = middle < next ? middle : value;
      found      = TRUE;
    }
  }

  return found;
}

/* Splits every column's range so that the rows going left come first, keeping the order within. */
static void b_tree_lists_partition(const BTreeGrowth *growth, uint32 begin, uint32 end) {
  uint32 rows = growth->prepared->rows;
  uint32 column;
  uint32 index;

  for (column = 0; column < growth->prepared->columns; column++) {
    uint32 *list  = growth->scratch.lists + ((size_t)column * rows);
    uint32  kept  = begin;
    uint32  moved = 0;

    for (index = begin; index < end; index++) {
      uint32 row = list[index];

      if (growth->scratch.goes_left[row] != 0) {
        list[kept++] = row;
      } else {
        growth->scratch.spare[moved++] = row;
      }
    }

    nexus_memory_bytes_copy(growth->scratch.spare, list + kept, moved * NEXUS_SIZEOF(uint32));
  }
}

/* Grows a tree breadth first from the lists' first samples entries; returns the node count. */
static uint32 b_tree_nodes_grow(const BTreeGrowth *growth, uint32 samples, uint64 random) {
  const BTreeScratch *scratch = &growth->scratch;
  uint32              columns = growth->prepared->columns;
  uint32              wanted  = growth->options->features_per_split;
  uint32              count   = 1;
  uint32              node;
  uint32              index;

  if (wanted == 0 || wanted > columns) {
    wanted = columns;
  }

  for (index = 0; index < columns; index++) {
    scratch->features[index] = index;
  }

  scratch->begins[0] = 0;
  scratch->ends[0]   = samples;
  scratch->depths[0] = 0;

  for (node = 0; node < count; node++) {
    uint32  begin  = scratch->begins[node];
    uint32  end    = scratch->ends[node];
    real64  weight = 0;
    real64  parent;
    real64  gain;
    boolean mixed     = FALSE;
    uint32  chosen    = BLAZE_TREE_LEAF;
    uint32  position  = 0;
    real64  threshold = 0;
    uint32  tried;
    uint32  output;

    nexus_memory_bytes_clear(scratch->total, growth->outputs * NEXUS_SIZEOF(real64));

    for (index = begin; index < end; index++) {
      uint32 row = scratch->lists[index];

      b_tree_row_add(growth, row, scratch->total, &weight);
      mixed = (boolean)(mixed || b_tree_rows_differ(growth, scratch->lists[begin], row));
    }

    for (output = 0; output < growth->outputs; output++) {
      real64 divisor = weight + growth->regularization;

      growth->values[((size_t)node * growth->outputs) + output] = divisor > 0 ? scratch->total[output] / divisor : 0;
    }

    growth->nodes[node].feature   = BLAZE_TREE_LEAF;
    growth->nodes[node].left      = 0;
    growth->nodes[node].threshold = 0;

    if (!mixed || (growth->options->maximum_depth > 0 && scratch->depths[node] >= growth->options->maximum_depth) ||
        (end - begin) / 2U < growth->options->minimum_leaf || growth->capacity - count < 2U) {
      continue;
    }

    parent = b_tree_score(growth, scratch->total, NULL, weight);
    gain   = -B_TREE_GAIN_SLACK * blaze_numerics_fmaxf64(1, blaze_numerics_fabsf64(parent));

    /* Draw columns without replacement; go on past the wanted number while none can split. */
    for (tried = 0; tried < columns && (tried < wanted || chosen == BLAZE_TREE_LEAF); tried++) {
      uint32 column;

      if (wanted < columns) {
        uint32 drawn = tried + (uint32)(nexus_random_real64_from_uint64(nexus_random_splitmix64_next(&random)) * (real64)(columns - tried));
        uint32 held  = scratch->features[tried];

        scratch->features[tried] = scratch->features[drawn];
        scratch->features[drawn] = held;
      }

      column = scratch->features[tried];

      if (growth->labels == NULL ? b_tree_column_scan_single(growth, column, begin, end, weight, parent, &gain, &position, &threshold)
                                 : b_tree_column_scan(growth, column, begin, end, weight, parent, &gain, &position, &threshold)) {
        chosen = column;
      }
    }

    if (chosen == BLAZE_TREE_LEAF) {
      continue;
    }

    for (index = begin; index < end; index++) {
      scratch->goes_left[scratch->lists[((size_t)chosen * growth->prepared->rows) + index]] = index < begin + position ? 1U : 0U;
    }

    b_tree_lists_partition(growth, begin, end);

    growth->nodes[node].feature   = chosen;
    growth->nodes[node].left      = count;
    growth->nodes[node].threshold = threshold;
    scratch->begins[count]        = begin;
    scratch->ends[count]          = begin + position;
    scratch->begins[count + 1U]   = begin + position;
    scratch->ends[count + 1U]     = end;
    scratch->depths[count]        = scratch->depths[node] + 1U;
    scratch->depths[count + 1U]   = scratch->depths[node] + 1U;
    count += 2U;
  }

  return count;
}

/* The random stream of one tree, independent of which thread grows it. */
static uint64 b_tree_stream_start(uint64 seed, uint32 tree) {
  uint64 state = seed ^ (0xD1B54A32D192ED03ULL * ((uint64)tree + 1U));

  return nexus_random_splitmix64_next(&state);
}

/* Times each row is drawn into one tree's bootstrap sample. */
static void b_tree_sample_draw(uint64 *random, uint32 rows, uint32 *counts) {
  uint32 draw;

  nexus_memory_bytes_clear(counts, rows * NEXUS_SIZEOF(uint32));

  for (draw = 0; draw < rows; draw++) {
    counts[(uint32)(nexus_random_real64_from_uint64(nexus_random_splitmix64_next(random)) * (real64)rows)]++;
  }
}

static void b_tree_forest_range(uint_large begin, uint_large end, uint32 participant, void *user_data) {
  const BTreeForest   *forest   = (const BTreeForest *)user_data;
  const BTreePrepared *prepared = forest->growth.prepared;
  BTreeModel          *model    = forest->model;
  uint32               rows     = prepared->rows;
  BTreeGrowth          growth   = forest->growth;
  uint_large           tree;

  b_tree_scratch_bind(forest->scratch + (participant * forest->scratch_count), rows, prepared->columns, growth.outputs, growth.capacity,
                      &growth.scratch);

  for (tree = begin; tree < end; tree++) {
    uint64 random = b_tree_stream_start(growth.options->seed, (uint32)tree);
    uint32 column;
    uint32 row;

    if (forest->bootstrap) {
      b_tree_sample_draw(&random, rows, growth.scratch.counts);

      /* Walking the sorted order and repeating each row keeps the sample sorted without sorting. */
      for (column = 0; column < prepared->columns; column++) {
        const uint32 *order = prepared->order + ((size_t)column * rows);
        uint32       *list  = growth.scratch.lists + ((size_t)column * rows);
        uint32        next  = 0;

        for (row = 0; row < rows; row++) {
          uint32 times = growth.scratch.counts[order[row]];

          for (; times > 0; times--) {
            list[next++] = order[row];
          }
        }
      }
    } else {
      nexus_memory_bytes_copy(prepared->order, growth.scratch.lists, (size_t)prepared->columns * rows * NEXUS_SIZEOF(uint32));
    }

    growth.nodes             = model->nodes + (tree * model->node_capacity);
    growth.values            = model->values + (tree * model->node_capacity * growth.outputs);
    model->node_counts[tree] = b_tree_nodes_grow(&growth, rows, random);
  }
}

/* The checks both fitting calls share; class_count is 0 for real targets. */
static BMathStatus b_tree_fit_validate(const BTreeData *data, uint32 class_count, const BTreeOptions *options, const BTreeModel *model) {
  uint32 row;

  if (!b_tree_matrix_is_valid(data->observations) || options->minimum_leaf == 0 || model->tree_count == 0 || model->node_capacity == 0) {
    return BMS_INVALID_ARGUMENT;
  }

  NEXUS_PROGRAM_PRECONDITION(model->nodes != NULL && model->values != NULL && model->node_counts != NULL, "%s", "model storage must not be NULL");

  if (class_count == 0) {
    NEXUS_PROGRAM_PRECONDITION(data->targets != NULL, "%s", "targets must not be NULL");

    for (row = 0; row < data->observations->rows; row++) {
      if (!blaze_numerics_is_finitef64(data->targets[row])) {
        return BMS_NONFINITE;
      }
    }
  } else {
    NEXUS_PROGRAM_PRECONDITION(data->labels != NULL, "%s", "labels must not be NULL");

    for (row = 0; row < data->observations->rows; row++) {
      if (data->labels[row] >= class_count) {
        return BMS_INVALID_ARGUMENT;
      }
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_tree_forest_fit(const BTreeData *data, BTreeCriterion criterion, const BTreeOptions *options, boolean bootstrap, BTreeModel *model,
                                  real64 *workspace, size_t workspace_count, NexusThreadsPool *pool) {
  BTreePrepared prepared;
  BTreeForest   forest;
  uint32        participants = 1;
  uint32        classes;
  size_t        required;
  BMathStatus   status;

  NEXUS_PROGRAM_PRECONDITION(data != NULL && data->observations != NULL && options != NULL && model != NULL && workspace != NULL, "%s",
                             "fitting arguments must not be NULL");

  if (criterion < BTC_SQUARED_ERROR || criterion > BTC_ENTROPY || (criterion != BTC_SQUARED_ERROR && data->classes == 0)) {
    return BMS_INVALID_ARGUMENT;
  }

  classes = criterion == BTC_SQUARED_ERROR ? 0 : data->classes;
  status  = b_tree_fit_validate(data, classes, options, model);

  if (status != BMS_SUCCESS) {
    return status;
  }

  if (pool != NULL && model->tree_count > 1U) {
    participants = nexus_threads_pool_worker_count_get(pool) + 1U;
  } else {
    pool = NULL;
  }

  model->outputs = classes == 0 ? 1U : classes;
  status = blaze_tree_workspace_count_get(data->observations->rows, data->observations->columns, model->outputs, model->node_capacity, participants,
                                          &required);

  if (status != BMS_SUCCESS) {
    return status;
  }

  if (workspace_count < required) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  status = b_tree_data_prepare(data->observations, workspace, &prepared);

  if (status != BMS_SUCCESS) {
    return status;
  }

  nexus_memory_bytes_clear(&forest, NEXUS_SIZEOF(forest));
  forest.growth.prepared  = &prepared;
  forest.growth.options   = options;
  forest.growth.labels    = classes == 0 ? NULL : data->labels;
  forest.growth.gradients = data->targets;
  forest.growth.capacity  = model->node_capacity;
  forest.growth.outputs   = model->outputs;
  forest.growth.entropy   = (boolean)(criterion == BTC_ENTROPY);
  forest.model            = model;
  forest.scratch          = workspace + b_tree_shared_count(prepared.rows, prepared.columns);
  forest.scratch_count    = b_tree_scratch_count(prepared.rows, prepared.columns, model->outputs, model->node_capacity);
  forest.bootstrap        = bootstrap;
  model->base             = 0;
  model->scale            = 1.0 / (real64)model->tree_count;

  if (pool != NULL) {
    nexus_threads_pool_range_run(pool, model->tree_count, 1U, b_tree_forest_range, &forest);
  } else {
    b_tree_forest_range(0, model->tree_count, 0, &forest);
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_tree_boost_fit(const BTreeData *data, BTreeLoss loss, real64 learning_rate, real64 regularization, const BTreeOptions *options,
                                 BTreeModel *model, real64 *workspace, size_t workspace_count) {
  BTreePrepared prepared;
  BTreeGrowth   growth;
  size_t        required;
  real64       *scores;
  real64       *gradients;
  real64       *hessians;
  real64        mean = 0;
  uint32        rows;
  uint32        row;
  uint32        tree;
  BMathStatus   status;

  NEXUS_PROGRAM_PRECONDITION(data != NULL && data->observations != NULL && options != NULL && model != NULL && workspace != NULL, "%s",
                             "boosting arguments must not be NULL");

  if ((loss != BTL_SQUARED && loss != BTL_LOGISTIC) || !(learning_rate > 0 && learning_rate <= 1) || !(regularization >= 0) ||
      (loss == BTL_LOGISTIC && data->classes != 2U)) {
    return BMS_INVALID_ARGUMENT;
  }

  status = b_tree_fit_validate(data, loss == BTL_LOGISTIC ? 2U : 0, options, model);

  if (status != BMS_SUCCESS) {
    return status;
  }

  status = blaze_tree_workspace_count_get(data->observations->rows, data->observations->columns, 1U, model->node_capacity, 1U, &required);

  if (status != BMS_SUCCESS) {
    return status;
  }

  if (workspace_count < required) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  status = b_tree_data_prepare(data->observations, workspace, &prepared);

  if (status != BMS_SUCCESS) {
    return status;
  }

  rows      = prepared.rows;
  scores    = workspace + b_tree_shared_count(rows, prepared.columns) - ((size_t)3 * rows);
  gradients = scores + rows;
  hessians  = gradients + rows;

  for (row = 0; row < rows; row++) {
    mean += loss == BTL_SQUARED ? data->targets[row] : (real64)data->labels[row];
  }

  mean /= (real64)rows;

  if (loss == BTL_LOGISTIC) {
    if (mean <= 0 || mean >= 1) {
      return BMS_INVALID_ARGUMENT;
    }

    mean = blaze_numerics_logf64(mean / (1 - mean));
  }

  model->outputs = 1;
  model->base    = mean;
  model->scale   = 1;

  nexus_memory_bytes_clear(&growth, NEXUS_SIZEOF(growth));
  growth.prepared       = &prepared;
  growth.options        = options;
  growth.gradients      = gradients;
  growth.hessians       = loss == BTL_LOGISTIC ? hessians : NULL;
  growth.regularization = regularization;
  growth.capacity       = model->node_capacity;
  growth.outputs        = 1;
  b_tree_scratch_bind(workspace + b_tree_shared_count(rows, prepared.columns), rows, prepared.columns, 1U, model->node_capacity, &growth.scratch);

  for (row = 0; row < rows; row++) {
    scores[row] = mean;
  }

  for (tree = 0; tree < model->tree_count; tree++) {
    uint32 count;
    uint32 node;

    for (row = 0; row < rows; row++) {
      if (loss == BTL_SQUARED) {
        gradients[row] = data->targets[row] - scores[row];
      } else {
        real64 chance = 1 / (1 + blaze_numerics_expf64(-scores[row]));

        gradients[row] = (real64)data->labels[row] - chance;
        hessians[row]  = chance * (1 - chance);
      }
    }

    nexus_memory_bytes_copy(prepared.order, growth.scratch.lists, (size_t)prepared.columns * rows * NEXUS_SIZEOF(uint32));
    growth.nodes  = model->nodes + ((size_t)tree * model->node_capacity);
    growth.values = model->values + ((size_t)tree * model->node_capacity);
    count         = b_tree_nodes_grow(&growth, rows, b_tree_stream_start(options->seed, tree));

    model->node_counts[tree] = count;

    /* Each leaf's range names its rows, so no row has to walk the tree. */
    for (node = 0; node < count; node++) {
      uint32 index;

      growth.values[node] *= learning_rate;

      if (growth.nodes[node].feature != BLAZE_TREE_LEAF) {
        continue;
      }

      for (index = growth.scratch.begins[node]; index < growth.scratch.ends[node]; index++) {
        scores[growth.scratch.lists[index]] += growth.values[node];
      }
    }
  }

  return BMS_SUCCESS;
}

/* Whether every split points forward inside its tree and names a column that exists. */
static BMathStatus b_tree_model_validate(const BTreeModel *model, const BMatrixNdConstf64 *observations, const BMatrixNdf64 *out) {
  size_t span;
  uint32 tree;
  uint32 node;

  if (!b_tree_matrix_is_valid(observations) || model->tree_count == 0 || model->outputs == 0 || model->nodes == NULL || model->values == NULL ||
      model->node_counts == NULL) {
    return BMS_INVALID_ARGUMENT;
  }

  if (out->rows != observations->rows || out->columns != model->outputs ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, NEXUS_SIZEOF(real64), &span)) {
    return BMS_SHAPE_MISMATCH;
  }

  for (tree = 0; tree < model->tree_count; tree++) {
    const BTreeNode *nodes = model->nodes + ((size_t)tree * model->node_capacity);
    uint32           count = model->node_counts[tree];

    if (count == 0 || count > model->node_capacity) {
      return BMS_INVALID_ARGUMENT;
    }

    for (node = 0; node < count; node++) {
      if (nodes[node].feature != BLAZE_TREE_LEAF &&
          (nodes[node].feature >= observations->columns || nodes[node].left <= node || nodes[node].left >= count - 1U)) {
        return BMS_INVALID_ARGUMENT;
      }
    }
  }

  return BMS_SUCCESS;
}

/* Adds the values of the leaf one observation reaches to its output row. */
static void b_tree_leaf_add(const BTreeModel *model, uint32 tree, const real64 *observation, real64 *out) {
  const BTreeNode *nodes = model->nodes + ((size_t)tree * model->node_capacity);
  const real64    *values;
  uint32           node = 0;
  uint32           output;

  while (nodes[node].feature != BLAZE_TREE_LEAF) {
    node = nodes[node].left + (observation[nodes[node].feature] <= nodes[node].threshold ? 0U : 1U);
  }

  values = model->values + ((((size_t)tree * model->node_capacity) + node) * model->outputs);

  for (output = 0; output < model->outputs; output++) {
    out[output] += values[output];
  }
}

BMathStatus blaze_tree_model_predict(const BTreeModel *model, const BMatrixNdConstf64 *observations, BMatrixNdf64 *out) {
  uint32      tree;
  uint32      row;
  uint32      output;
  BMathStatus status;

  NEXUS_PROGRAM_PRECONDITION(model != NULL && observations != NULL && out != NULL, "%s", "prediction arguments must not be NULL");

  status = b_tree_model_validate(model, observations, out);

  if (status != BMS_SUCCESS) {
    return status;
  }

  for (row = 0; row < out->rows; row++) {
    nexus_memory_bytes_clear(out->elements + ((size_t)row * out->row_stride), out->columns * NEXUS_SIZEOF(real64));
  }

  /* One tree over all rows at a time keeps that tree in cache. */
  for (tree = 0; tree < model->tree_count; tree++) {
    for (row = 0; row < observations->rows; row++) {
      b_tree_leaf_add(model, tree, observations->elements + ((size_t)row * observations->row_stride),
                      out->elements + ((size_t)row * out->row_stride));
    }
  }

  for (row = 0; row < out->rows; row++) {
    for (output = 0; output < out->columns; output++) {
      real64 *value = out->elements + ((size_t)row * out->row_stride) + output;

      *value = model->base + (model->scale * *value);
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_tree_out_of_bag_predict(const BTreeModel *model, const BMatrixNdConstf64 *observations, const BTreeOptions *options,
                                          BMatrixNdf64 *out, real64 *workspace, size_t workspace_count) {
  uint32      rows;
  uint32      tree;
  uint32      row;
  uint32      output;
  uint32     *counts;
  real64     *voters;
  BMathStatus status;

  NEXUS_PROGRAM_PRECONDITION(model != NULL && observations != NULL && options != NULL && out != NULL && workspace != NULL, "%s",
                             "out of bag arguments must not be NULL");

  status = b_tree_model_validate(model, observations, out);

  if (status != BMS_SUCCESS) {
    return status;
  }

  rows = observations->rows;

  if (workspace_count < (size_t)2 * rows) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  voters = workspace;
  counts = (uint32 *)(void *)(workspace + rows);
  nexus_memory_bytes_clear(voters, rows * NEXUS_SIZEOF(real64));

  for (row = 0; row < rows; row++) {
    nexus_memory_bytes_clear(out->elements + ((size_t)row * out->row_stride), out->columns * NEXUS_SIZEOF(real64));
  }

  for (tree = 0; tree < model->tree_count; tree++) {
    uint64 random = b_tree_stream_start(options->seed, tree);

    b_tree_sample_draw(&random, rows, counts);

    for (row = 0; row < rows; row++) {
      if (counts[row] == 0) {
        b_tree_leaf_add(model, tree, observations->elements + ((size_t)row * observations->row_stride),
                        out->elements + ((size_t)row * out->row_stride));
        voters[row] += 1;
      }
    }
  }

  for (row = 0; row < rows; row++) {
    for (output = 0; output < out->columns; output++) {
      real64 *value = out->elements + ((size_t)row * out->row_stride) + output;

      *value = voters[row] > 0 ? *value / voters[row] : BLAZE_NUMERICS_NAN_F64;
    }
  }

  return BMS_SUCCESS;
}
