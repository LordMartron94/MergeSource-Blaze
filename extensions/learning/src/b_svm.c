#include <nexus.h>

#include <blaze.h>

#include "../blaze_learning.h"

#define B_SVM_ROW_LIMIT ((uint32)1U << 24U)

/* Stands in for a curvature that is zero or negative (a kernel that is not positive definite). */
#define B_SVM_CURVATURE_FLOOR 1.0e-12

/* A row not in the cache, or a slot not in use. */
#define B_SVM_NONE 0xFFFFFFFFU

/* Kernel rows kept, discarding the least recently used. */
typedef struct BSvmCache {
  const BMatrixNdConstf64 *observations;
  const BSvmOptions       *options;
  real64                  *rows;     /* slots by observations */
  real64                  *stamps;   /* per slot: when last used */
  uint32                  *slot_of;  /* per observation */
  uint32                  *owner_of; /* per slot */
  real64                   clock;
  uint32                   slots;
} BSvmCache;

/* The dual: minimize a'Qa / 2 + p'a, 0 <= a <= C, y'a constant, with Q[s][t] = y_s y_t K. */
typedef struct BSvmDual {
  BSvmCache cache;
  real64   *alphas;
  real64   *gradient;
  real64   *signs;    /* y */
  real64   *diagonal; /* K[i][i] per observation */
  uint32    variables;
  uint32    observations;
} BSvmDual;

static boolean b_svm_matrix_is_valid(const BMatrixNdConstf64 *matrix) {
  size_t span;

  return blaze_matrixnd_layout_validate(matrix->elements, matrix->rows, matrix->columns, matrix->row_stride, matrix->capacity, NEXUS_SIZEOF(real64),
                                        &span);
}

static boolean b_svm_matrix_is_finite(const BMatrixNdConstf64 *matrix) {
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

static boolean b_svm_kernel_is_valid(const BSvmOptions *options) {
  if (options->kernel == BSK_LINEAR) {
    return TRUE;
  }

  if (!(options->gamma > 0) || !blaze_numerics_is_finitef64(options->gamma)) {
    return FALSE;
  }

  return (boolean)(options->kernel == BSK_RBF ||
                   (options->kernel == BSK_POLYNOMIAL && options->degree > 0 && blaze_numerics_is_finitef64(options->coefficient)));
}

/* The kernel of one vector against every observation. */
static void b_svm_kernel_row_fill(const BMatrixNdConstf64 *observations, const BSvmOptions *options, const real64 *vector, real64 *out) {
  uint32 columns = observations->columns;
  uint32 row;

  for (row = 0; row < observations->rows; row++) {
    const real64 *other = observations->elements + ((size_t)row * observations->row_stride);

    if (options->kernel == BSK_RBF) {
      out[row] = blaze_numerics_expf64(-options->gamma * blaze_kernel_squared_distancef64(vector, other, columns));
    } else if (options->kernel == BSK_LINEAR) {
      out[row] = blaze_kernel_dotf64(vector, other, columns);
    } else {
      out[row] =
          blaze_numerics_powf64((options->gamma * blaze_kernel_dotf64(vector, other, columns)) + options->coefficient, (real64)options->degree);
    }
  }
}

static real64 b_svm_kernel_value(const BSvmOptions *options, const real64 *first, const real64 *second, uint32 columns) {
  if (options->kernel == BSK_RBF) {
    return blaze_numerics_expf64(-options->gamma * blaze_kernel_squared_distancef64(first, second, columns));
  }

  if (options->kernel == BSK_LINEAR) {
    return blaze_kernel_dotf64(first, second, columns);
  }

  return blaze_numerics_powf64((options->gamma * blaze_kernel_dotf64(first, second, columns)) + options->coefficient, (real64)options->degree);
}

static const real64 *b_svm_cache_row_get(BSvmCache *cache, uint32 observation) {
  uint32  count = cache->observations->rows;
  uint32  slot  = cache->slot_of[observation];
  uint32  candidate;
  real64 *row;

  cache->clock += 1;

  if (slot == B_SVM_NONE) {
    slot = 0;

    for (candidate = 1; candidate < cache->slots; candidate++) {
      if (cache->stamps[candidate] < cache->stamps[slot]) {
        slot = candidate;
      }
    }

    if (cache->owner_of[slot] != B_SVM_NONE) {
      cache->slot_of[cache->owner_of[slot]] = B_SVM_NONE;
    }

    cache->owner_of[slot]       = observation;
    cache->slot_of[observation] = slot;
    b_svm_kernel_row_fill(cache->observations, cache->options,
                          cache->observations->elements + ((size_t)observation * cache->observations->row_stride),
                          cache->rows + ((size_t)slot * count));
  }

  cache->stamps[slot] = cache->clock;
  row                 = cache->rows + ((size_t)slot * count);

  return row;
}

/* Everything but the cached rows: three vectors over the variables, the diagonal and the two index maps. */
static size_t b_svm_fixed_count(uint32 rows, boolean regression) {
  size_t variables = regression ? (size_t)2 * rows : rows;

  return (3U * variables) + ((size_t)3 * rows);
}

BMathStatus blaze_svm_workspace_count_get(uint32 rows, boolean regression, uint32 cache_rows, size_t *out_count) {
  NEXUS_PROGRAM_PRECONDITION(out_count != NULL, "%s", "count output must not be NULL");

  if (rows < 2U || rows > B_SVM_ROW_LIMIT || cache_rows < 2U) {
    return BMS_INVALID_ARGUMENT;
  }

  cache_rows = cache_rows > rows ? rows : cache_rows;

  /* A cached row also needs its stamp. */
  *out_count = b_svm_fixed_count(rows, regression) + ((size_t)cache_rows * ((size_t)rows + 1U));

  return BMS_SUCCESS;
}

/* Whether a variable may still rise (up) or fall along y'a = constant. */
static boolean b_svm_is_up(const BSvmDual *dual, uint32 variable, real64 penalty) {
  return (boolean)(dual->signs[variable] > 0 ? dual->alphas[variable] < penalty : dual->alphas[variable] > 0);
}

static boolean b_svm_is_low(const BSvmDual *dual, uint32 variable, real64 penalty) {
  return (boolean)(dual->signs[variable] > 0 ? dual->alphas[variable] > 0 : dual->alphas[variable] < penalty);
}

/*
The second order working set rule of Fan, Chen and Lin: the worst violator, and
the partner promising the largest gain with it. Returns FALSE at optimality.
*/
static boolean b_svm_pair_select(BSvmDual *dual, real64 penalty, real64 tolerance, uint32 *first, uint32 *second, const real64 **first_row) {
  uint32        observations = dual->observations;
  real64        highest      = -BLAZE_NUMERICS_INFINITY_F64;
  real64        opposite     = -BLAZE_NUMERICS_INFINITY_F64;
  real64        best         = 0;
  const real64 *row;
  uint32        variable;
  uint32        index;

  *first  = B_SVM_NONE;
  *second = B_SVM_NONE;

  for (variable = 0; variable < dual->variables; variable++) {
    real64 value = -dual->signs[variable] * dual->gradient[variable];

    if (value > highest && b_svm_is_up(dual, variable, penalty)) {
      highest = value;
      *first  = variable;
    }
  }

  if (*first == B_SVM_NONE) {
    return FALSE;
  }

  index      = *first % observations;
  row        = b_svm_cache_row_get(&dual->cache, index);
  *first_row = row;

  for (variable = 0; variable < dual->variables; variable++) {
    uint32 other = variable < observations ? variable : variable - observations;
    real64 value = dual->signs[variable] * dual->gradient[variable];
    real64 excess;

    if (!b_svm_is_low(dual, variable, penalty)) {
      continue;
    }

    opposite = value > opposite ? value : opposite;
    excess   = highest + value;

    if (excess > 0) {
      real64 curvature = dual->diagonal[index] + dual->diagonal[other] - (2 * row[other]);
      real64 gain      = (excess * excess) / (curvature > 0 ? curvature : B_SVM_CURVATURE_FLOOR);

      if (gain > best) {
        best    = gain;
        *second = variable;
      }
    }
  }

  return (boolean)(*second != B_SVM_NONE && highest + opposite >= tolerance);
}

/* Minimizes over the pair analytically, clipping to the box. */
static void b_svm_pair_update(BSvmDual *dual, real64 penalty, uint32 first, uint32 second, real64 curvature) {
  real64 alpha = dual->alphas[first];
  real64 other = dual->alphas[second];

  curvature = curvature > 0 ? curvature : B_SVM_CURVATURE_FLOOR;

  if (dual->signs[first] != dual->signs[second]) {
    real64 delta      = (-dual->gradient[first] - dual->gradient[second]) / curvature;
    real64 difference = alpha - other;

    alpha += delta;
    other += delta;

    if (difference > 0 && other < 0) {
      other = 0;
      alpha = difference;
    } else if (difference <= 0 && alpha < 0) {
      alpha = 0;
      other = -difference;
    }

    if (difference > 0 && alpha > penalty) {
      alpha = penalty;
      other = penalty - difference;
    } else if (difference <= 0 && other > penalty) {
      other = penalty;
      alpha = penalty + difference;
    }
  } else {
    real64 delta = (dual->gradient[first] - dual->gradient[second]) / curvature;
    real64 sum   = alpha + other;

    alpha -= delta;
    other += delta;

    if (sum > penalty && alpha > penalty) {
      alpha = penalty;
      other = sum - penalty;
    } else if (sum <= penalty && other < 0) {
      other = 0;
      alpha = sum;
    }

    if (sum > penalty && other > penalty) {
      other = penalty;
      alpha = sum - penalty;
    } else if (sum <= penalty && alpha < 0) {
      alpha = 0;
      other = sum;
    }
  }

  dual->alphas[first]  = alpha;
  dual->alphas[second] = other;
}

/* The offset that satisfies the optimality conditions, averaged over the free variables. */
static real64 b_svm_bias_get(const BSvmDual *dual, real64 penalty) {
  real64 upper   = BLAZE_NUMERICS_INFINITY_F64;
  real64 lower   = -BLAZE_NUMERICS_INFINITY_F64;
  real64 sum     = 0;
  uint32 unbound = 0;
  uint32 variable;

  for (variable = 0; variable < dual->variables; variable++) {
    real64  value    = dual->signs[variable] * dual->gradient[variable];
    real64  alpha    = dual->alphas[variable];
    boolean positive = (boolean)(dual->signs[variable] > 0);

    if (alpha > 0 && alpha < penalty) {
      sum += value;
      unbound++;
    } else if ((alpha >= penalty) != positive) {
      upper = blaze_numerics_fminf64(upper, value);
    } else {
      lower = blaze_numerics_fmaxf64(lower, value);
    }
  }

  return -(unbound > 0 ? sum / (real64)unbound : 0.5 * (upper + lower));
}

/*
Solves the dual. Exactly one of labels and targets is given; the arguments have
been checked.
*/
static BMathStatus b_svm_dual_solve(const BMatrixNdConstf64 *observations, const uint32 *labels, const real64 *targets, const BSvmOptions *options,
                                    real64 *out_coefficients, real64 *workspace, size_t workspace_count, BSvmResult *out_result) {
  BSvmDual    dual;
  uint32      rows       = observations->rows;
  boolean     regression = (boolean)(targets != NULL);
  real64      penalty    = options->penalty;
  size_t      fixed      = b_svm_fixed_count(rows, regression);
  size_t      slots      = (workspace_count - fixed) / ((size_t)rows + 1U);
  uint32      variable;
  uint32      row;
  BMathStatus status = BMS_SUCCESS;

  slots             = slots > rows ? rows : slots;
  dual.observations = rows;
  dual.variables    = regression ? 2U * rows : rows;
  dual.alphas       = workspace;
  dual.gradient     = dual.alphas + dual.variables;
  dual.signs        = dual.gradient + dual.variables;
  dual.diagonal     = dual.signs + dual.variables;

  dual.cache.observations = observations;
  dual.cache.options      = options;
  dual.cache.slot_of      = (uint32 *)(void *)(dual.diagonal + rows);
  dual.cache.owner_of     = (uint32 *)(void *)(dual.diagonal + (2U * (size_t)rows));
  dual.cache.stamps       = workspace + fixed;
  dual.cache.rows         = dual.cache.stamps + slots;
  dual.cache.clock        = 0;
  dual.cache.slots        = (uint32)slots;

  for (row = 0; row < rows; row++) {
    const real64 *vector = observations->elements + ((size_t)row * observations->row_stride);

    dual.cache.slot_of[row] = B_SVM_NONE;
    dual.diagonal[row]      = b_svm_kernel_value(options, vector, vector, observations->columns);

    if (!blaze_numerics_is_finitef64(dual.diagonal[row])) {
      return BMS_NONFINITE;
    }
  }

  for (row = 0; row < dual.cache.slots; row++) {
    dual.cache.owner_of[row] = B_SVM_NONE;
    dual.cache.stamps[row]   = 0;
  }

  /* With all alphas zero the gradient is p. */
  for (variable = 0; variable < dual.variables; variable++) {
    dual.alphas[variable] = 0;

    if (regression) {
      dual.signs[variable]    = variable < rows ? 1 : -1;
      dual.gradient[variable] = variable < rows ? options->epsilon - targets[variable] : options->epsilon + targets[variable - rows];
    } else {
      dual.signs[variable]    = labels[variable] != 0 ? 1 : -1;
      dual.gradient[variable] = -1;
    }
  }

  for (out_result->iterations = 0;; out_result->iterations++) {
    const real64 *first_row;
    const real64 *second_row;
    uint32        first;
    uint32        second;
    uint32        first_index;
    uint32        second_index;
    real64        first_before;
    real64        second_before;
    real64        first_step;
    real64        second_step;

    if (!b_svm_pair_select(&dual, penalty, options->tolerance, &first, &second, &first_row)) {
      break;
    }

    if (out_result->iterations >= options->maximum_iterations) {
      status = BMS_LIMIT;
      break;
    }

    first_index   = first % rows;
    second_index  = second % rows;
    second_row    = b_svm_cache_row_get(&dual.cache, second_index);
    first_before  = dual.alphas[first];
    second_before = dual.alphas[second];
    b_svm_pair_update(&dual, penalty, first, second, dual.diagonal[first_index] + dual.diagonal[second_index] - (2 * first_row[second_index]));

    first_step  = dual.signs[first] * (dual.alphas[first] - first_before);
    second_step = dual.signs[second] * (dual.alphas[second] - second_before);

    for (variable = 0; variable < dual.variables; variable++) {
      uint32 other = variable < rows ? variable : variable - rows;

      dual.gradient[variable] += dual.signs[variable] * ((first_step * first_row[other]) + (second_step * second_row[other]));
    }
  }

  out_result->bias          = b_svm_bias_get(&dual, penalty);
  out_result->objective     = 0;
  out_result->support_count = 0;

  for (variable = 0; variable < dual.variables; variable++) {
    real64 offset;

    if (regression) {
      offset = variable < rows ? options->epsilon - targets[variable] : options->epsilon + targets[variable - rows];
    } else {
      offset = -1;
    }

    out_result->objective += 0.5 * dual.alphas[variable] * (dual.gradient[variable] + offset);
  }

  for (row = 0; row < rows; row++) {
    out_coefficients[row] = dual.signs[row] * dual.alphas[row];

    if (regression) {
      out_coefficients[row] -= dual.alphas[rows + row];
    }

    out_result->support_count += out_coefficients[row] != 0 ? 1U : 0U;
  }

  return status;
}

static BMathStatus b_svm_fit_validate(const BMatrixNdConstf64 *observations, const BSvmOptions *options, boolean regression, size_t workspace_count) {
  size_t      required;
  BMathStatus status = blaze_svm_workspace_count_get(observations->rows, regression, 2U, &required);

  if (status != BMS_SUCCESS || !b_svm_matrix_is_valid(observations) || !b_svm_kernel_is_valid(options) || !(options->penalty > 0) ||
      !blaze_numerics_is_finitef64(options->penalty) || !(options->tolerance > 0) || (regression && !(options->epsilon >= 0))) {
    return BMS_INVALID_ARGUMENT;
  }

  if (workspace_count < required) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  return b_svm_matrix_is_finite(observations) ? BMS_SUCCESS : BMS_NONFINITE;
}

BMathStatus blaze_svm_classifier_fit(const BMatrixNdConstf64 *observations, const uint32 *labels, const BSvmOptions *options,
                                     real64 *out_coefficients, real64 *workspace, size_t workspace_count, BSvmResult *out_result) {
  uint32      ones = 0;
  uint32      row;
  BMathStatus status;

  NEXUS_PROGRAM_PRECONDITION(observations != NULL && labels != NULL && options != NULL && out_coefficients != NULL && workspace != NULL &&
                                 out_result != NULL,
                             "%s", "classifier arguments must not be NULL");

  status = b_svm_fit_validate(observations, options, FALSE, workspace_count);

  if (status != BMS_SUCCESS) {
    return status;
  }

  for (row = 0; row < observations->rows; row++) {
    if (labels[row] > 1U) {
      return BMS_INVALID_ARGUMENT;
    }

    ones += labels[row];
  }

  if (ones == 0 || ones == observations->rows) {
    return BMS_INVALID_ARGUMENT;
  }

  return b_svm_dual_solve(observations, labels, NULL, options, out_coefficients, workspace, workspace_count, out_result);
}

BMathStatus blaze_svm_regression_fit(const BMatrixNdConstf64 *observations, const real64 *targets, const BSvmOptions *options,
                                     real64 *out_coefficients, real64 *workspace, size_t workspace_count, BSvmResult *out_result) {
  uint32      row;
  BMathStatus status;

  NEXUS_PROGRAM_PRECONDITION(observations != NULL && targets != NULL && options != NULL && out_coefficients != NULL && workspace != NULL &&
                                 out_result != NULL,
                             "%s", "regression arguments must not be NULL");

  status = b_svm_fit_validate(observations, options, TRUE, workspace_count);

  if (status != BMS_SUCCESS) {
    return status;
  }

  for (row = 0; row < observations->rows; row++) {
    if (!blaze_numerics_is_finitef64(targets[row])) {
      return BMS_NONFINITE;
    }
  }

  return b_svm_dual_solve(observations, NULL, targets, options, out_coefficients, workspace, workspace_count, out_result);
}

BMathStatus blaze_svm_decision_compute(const BMatrixNdConstf64 *observations, const real64 *coefficients, real64 bias, const BSvmOptions *options,
                                       const BMatrixNdConstf64 *queries, real64 *out) {
  uint32 row;
  uint32 query;

  NEXUS_PROGRAM_PRECONDITION(observations != NULL && coefficients != NULL && options != NULL && queries != NULL && out != NULL, "%s",
                             "decision arguments must not be NULL");

  if (!b_svm_matrix_is_valid(observations) || !b_svm_matrix_is_valid(queries) || !b_svm_kernel_is_valid(options)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (queries->columns != observations->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  for (query = 0; query < queries->rows; query++) {
    out[query] = bias;
  }

  /* One support vector against all queries at a time; the others cost nothing. */
  for (row = 0; row < observations->rows; row++) {
    const real64 *vector = observations->elements + ((size_t)row * observations->row_stride);

    if (coefficients[row] == 0) {
      continue;
    }

    for (query = 0; query < queries->rows; query++) {
      out[query] +=
          coefficients[row] * b_svm_kernel_value(options, vector, queries->elements + ((size_t)query * queries->row_stride), observations->columns);
    }
  }

  return BMS_SUCCESS;
}
