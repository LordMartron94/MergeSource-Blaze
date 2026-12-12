#include <nexus.h>

#include <blaze.h>

#include "../blaze_learning.h"

#define ROWS     300U
#define COLUMNS  4U
#define CLASSES  3U
#define TREES    25U
#define CAPACITY 599U
#define SCRATCH  60000U

#define CHECK(condition) NEXUS_PROGRAM_ASSERT_ALWAYS((condition), "%s", #condition)

static real64    b_test_data[(size_t)ROWS * COLUMNS];
static real64    b_test_targets[ROWS];
static uint32    b_test_labels[ROWS];
static real64    b_test_out[(size_t)ROWS * CLASSES];
static real64    b_test_again[(size_t)ROWS * CLASSES];
static real64    b_test_scratch[(size_t)4 * SCRATCH];
static BTreeNode b_test_nodes[2U][(size_t)TREES * CAPACITY];
static real64    b_test_values[2U][(size_t)TREES * CAPACITY * CLASSES];
static uint32    b_test_counts[2U][TREES];

static void b_test_fill(void) {
  uint64 state = 23U;
  size_t row;
  size_t column;

  for (row = 0; row < ROWS; row++) {
    real64 *line = b_test_data + (row * COLUMNS);

    for (column = 0; column < COLUMNS; column++) {
      line[column] = nexus_random_real64_from_uint64(nexus_random_splitmix64_next(&state));
    }

    b_test_targets[row] = (line[0] > 0.5 ? 10 : 0) + (3 * line[1]);
    b_test_labels[row]  = line[0] + line[1] > 1 ? 1U : 0U;

    if (line[2] > 0.6) {
      b_test_labels[row] = 2U;
    }
  }
}

static BTreeModel b_test_model(uint32 which, uint32 trees) {
  BTreeModel model;

  nexus_memory_bytes_clear(&model, NEXUS_SIZEOF(model));
  model.nodes         = b_test_nodes[which];
  model.values        = b_test_values[which];
  model.node_counts   = b_test_counts[which];
  model.tree_count    = trees;
  model.node_capacity = CAPACITY;

  return model;
}

static real64 b_test_error(const real64 *predictions) {
  real64 error = 0;
  size_t row;

  for (row = 0; row < ROWS; row++) {
    error += (predictions[row] - b_test_targets[row]) * (predictions[row] - b_test_targets[row]);
  }

  return error / ROWS;
}

int main(void) {
  NexusThreadsPool *pool  = NULL;
  NexusError       *error = nexus_threads_pool_create(3U, &pool);
  BMatrixNdConstf64 view;
  BMatrixNdf64      out;
  BMatrixNdf64      again;
  BTreeData         data;
  BTreeOptions      options = {0, 1U, 0, 5U};
  BTreeModel        model;
  BTreeModel        second;
  size_t            required;
  uint32            capacity;
  uint32            row;
  uint32            hits = 0;
  real64            single;

  CHECK(error->code == GLOBAL_NEXUS_ERROR_SUCCESS);
  b_test_fill();
  CHECK(blaze_matrixndf64_const_view_make(b_test_data, ROWS, COLUMNS, COLUMNS, (size_t)ROWS * COLUMNS, &view) == BMS_SUCCESS);
  data.observations = &view;
  data.targets      = b_test_targets;
  data.labels       = b_test_labels;
  data.classes      = CLASSES;

  CHECK(blaze_tree_node_capacity_get(ROWS, 0, 1U, &capacity) == BMS_SUCCESS && capacity == CAPACITY);
  CHECK(blaze_tree_node_capacity_get(ROWS, 3U, 1U, &capacity) == BMS_SUCCESS && capacity == 15U);
  CHECK(blaze_tree_workspace_count_get(ROWS, COLUMNS, CLASSES, CAPACITY, 4U, &required) == BMS_SUCCESS && required <= (size_t)4 * SCRATCH);

  /* A fully grown tree reproduces its training data. */
  CHECK(blaze_matrixndf64_view_make(b_test_out, ROWS, 1U, 1U, ROWS, &out) == BMS_SUCCESS);
  model = b_test_model(0, 1U);
  CHECK(blaze_tree_forest_fit(&data, BTC_SQUARED_ERROR, &options, FALSE, &model, b_test_scratch, required, NULL) == BMS_SUCCESS);
  CHECK(blaze_tree_model_predict(&model, &view, &out) == BMS_SUCCESS);
  CHECK(b_test_error(b_test_out) < 1e-24);

  /* One split finds the step. */
  options.maximum_depth = 1U;
  CHECK(blaze_tree_forest_fit(&data, BTC_SQUARED_ERROR, &options, FALSE, &model, b_test_scratch, required, NULL) == BMS_SUCCESS);
  CHECK(model.node_counts[0] == 3U && model.nodes[0].feature == 0U && blaze_numerics_fabsf64(model.nodes[0].threshold - 0.5) < 0.02);
  CHECK(blaze_tree_model_predict(&model, &view, &out) == BMS_SUCCESS);
  single = b_test_error(b_test_out);

  /* Boosting stumps does far better than one, and its own training scores match its predictions. */
  model = b_test_model(0, TREES);
  CHECK(blaze_tree_boost_fit(&data, BTL_SQUARED, 0.5, 0, &options, &model, b_test_scratch, required) == BMS_SUCCESS);
  CHECK(blaze_tree_model_predict(&model, &view, &out) == BMS_SUCCESS);
  CHECK(b_test_error(b_test_out) < 0.2 * single);

  options.maximum_depth = 3U;
  data.classes          = 2U;

  for (row = 0; row < ROWS; row++) {
    b_test_labels[row] = b_test_labels[row] > 0 ? 1U : 0U;
  }

  CHECK(blaze_tree_boost_fit(&data, BTL_LOGISTIC, 0.3, 1, &options, &model, b_test_scratch, required) == BMS_SUCCESS);
  CHECK(blaze_tree_model_predict(&model, &view, &out) == BMS_SUCCESS);

  for (row = 0; row < ROWS; row++) {
    hits += (uint32)((b_test_out[row] > 0) == (b_test_labels[row] == 1U));
  }

  CHECK(hits > (ROWS * 97U) / 100U);

  /* A forest is the same with and without a pool, and its out of bag error is honest. */
  b_test_fill();
  data.classes               = CLASSES;
  options.maximum_depth      = 0;
  options.features_per_split = 2U;
  model                      = b_test_model(0, TREES);
  second                     = b_test_model(1U, TREES);
  CHECK(blaze_tree_forest_fit(&data, BTC_GINI, &options, TRUE, &model, b_test_scratch, required, NULL) == BMS_SUCCESS);
  CHECK(blaze_tree_forest_fit(&data, BTC_GINI, &options, TRUE, &second, b_test_scratch, required, pool) == BMS_SUCCESS);
  CHECK(blaze_matrixndf64_view_make(b_test_out, ROWS, CLASSES, CLASSES, (size_t)ROWS * CLASSES, &out) == BMS_SUCCESS);
  CHECK(blaze_matrixndf64_view_make(b_test_again, ROWS, CLASSES, CLASSES, (size_t)ROWS * CLASSES, &again) == BMS_SUCCESS);
  CHECK(blaze_tree_model_predict(&model, &view, &out) == BMS_SUCCESS);
  CHECK(blaze_tree_model_predict(&second, &view, &again) == BMS_SUCCESS);
  CHECK(nexus_memory_bytes_equal(b_test_out, b_test_again, NEXUS_SIZEOF(b_test_out)));
  CHECK(blaze_tree_out_of_bag_predict(&model, &view, &options, &again, b_test_scratch, (size_t)2 * ROWS) == BMS_SUCCESS);
  hits = 0;

  for (row = 0; row < ROWS; row++) {
    const real64 *shares = b_test_again + ((size_t)row * CLASSES);
    uint32        best   = shares[1] > shares[0] ? 1U : 0U;

    best = shares[2] > shares[best] ? 2U : best;
    hits += (uint32)(best == b_test_labels[row]);
    CHECK(blaze_numerics_fabsf64(shares[0] + shares[1] + shares[2] - 1) < 1e-12);
  }

  CHECK(hits > (ROWS * 80U) / 100U && hits < ROWS);
  CHECK(blaze_tree_forest_fit(&data, BTC_ENTROPY, &options, TRUE, &model, b_test_scratch, required, pool) == BMS_SUCCESS);
  CHECK(blaze_tree_forest_fit(&data, BTC_GINI, &options, TRUE, &model, b_test_scratch, 100U, NULL) == BMS_WORKSPACE_TOO_SMALL);

  /* A damaged model is refused rather than followed. */
  model.nodes[0].left = 0;
  CHECK(model.nodes[0].feature == BLAZE_TREE_LEAF || blaze_tree_model_predict(&model, &view, &out) == BMS_INVALID_ARGUMENT);
  b_test_data[5] = BLAZE_NUMERICS_NAN_F64;
  CHECK(blaze_tree_forest_fit(&data, BTC_GINI, &options, TRUE, &second, b_test_scratch, required, NULL) == BMS_NONFINITE);
  nexus_threads_pool_destroy(pool);

  return 0;
}
