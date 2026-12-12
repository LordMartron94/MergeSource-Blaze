#include <nexus.h>
#include <blaze.h>
#include <blaze_optimization.h>

#include "../blaze_learning.h"

/* A diagonal of R this small against the largest is rounding noise, not rank. */
#define B_REGRESSION_RANK_CUTOFF 1.0e-12

/* Extents above this make no sense in memory and keep every count within 64 bits. */
#define B_REGRESSION_EXTENT_LIMIT ((uint32)1U << 30U)

/* What the logistic callbacks share. */
typedef struct BRegressionLogistic {
  const BMatrixNdConstf64 *observations;
  const real64            *labels;
  real64                   penalty;
} BRegressionLogistic;

static boolean b_regression_extent_is_valid(uint32 rows, uint32 columns) {
  return (boolean)(rows > 0 && columns > 0 && rows <= B_REGRESSION_EXTENT_LIMIT && columns <= B_REGRESSION_EXTENT_LIMIT);
}

static boolean b_regression_matrix_is_valid(const BMatrixNdConstf64 *matrix) {
  size_t span;

  return blaze_matrixnd_layout_validate(matrix->elements, matrix->rows, matrix->columns, matrix->row_stride, matrix->capacity, NEXUS_SIZEOF(real64),
                                        &span);
}

static boolean b_regression_are_finite(const real64 *values, size_t count) {
  size_t index;

  for (index = 0; index < count; index++) {
    if (!blaze_numerics_is_finitef64(values[index])) {
      return FALSE;
    }
  }

  return TRUE;
}

static boolean b_regression_data_is_finite(const BMatrixNdConstf64 *observations, const real64 *targets) {
  uint32 row;

  for (row = 0; row < observations->rows; row++) {
    if (!b_regression_are_finite(observations->elements + ((size_t)row * observations->row_stride), observations->columns)) {
      return FALSE;
    }
  }

  return b_regression_are_finite(targets, observations->rows);
}

/* Column means of the observations and the mean target; zeros without an intercept. */
static void b_regression_means(const BMatrixNdConstf64 *observations, const real64 *targets, boolean with_intercept, real64 *means,
                               real64 *out_target_mean) {
  uint32 row;
  uint32 column;

  nexus_memory_bytes_clear(means, observations->columns * NEXUS_SIZEOF(real64));
  *out_target_mean = 0;

  if (!with_intercept) {
    return;
  }

  for (row = 0; row < observations->rows; row++) {
    blaze_kernel_add_scaledf64(1, observations->elements + ((size_t)row * observations->row_stride), means, observations->columns);
  }

  for (column = 0; column < observations->columns; column++) {
    means[column] /= (real64)observations->rows;
  }

  *out_target_mean = blaze_kernel_sumf64(targets, observations->rows) / (real64)observations->rows;
}

BMathStatus blaze_regression_linear_workspace_count_get(uint32 rows, uint32 columns, size_t *out_count) {
  size_t augmented;

  NEXUS_PROGRAM_PRECONDITION(out_count != NULL, "%s", "count output must not be NULL");

  if (!b_regression_extent_is_valid(rows, columns)) {
    return BMS_INVALID_ARGUMENT;
  }

  augmented = (size_t)rows + columns;

  /* The augmented matrix and right side, QR's scratch, and four column vectors. */
  *out_count = (augmented * columns) + (3U * augmented) + (5U * (size_t)columns);

  return BMS_SUCCESS;
}

BMathStatus blaze_regression_linear_fit(const BMatrixNdConstf64 *observations, const real64 *targets, real64 penalty, boolean with_intercept,
                                        real64 *out_coefficients, real64 *out_intercept, real64 *workspace, size_t workspace_count) {
  size_t            required;
  uint32            rows;
  uint32            columns;
  uint32            total;
  real64           *design;
  real64           *right;
  real64           *scratch;
  real64           *means;
  real64           *solution;
  real64           *tau;
  uint32           *permutation;
  real64            target_mean;
  real64            intercept;
  BMatrixNdf64      matrix;
  BMatrixNdf64      column_right;
  BMatrixNdf64      column_solution;
  BMatrixNdConstf64 factored;
  BMatrixNdConstf64 right_view;
  BMathStatus       status;
  uint32            rank;
  uint32            row;
  uint32            column;

  NEXUS_PROGRAM_PRECONDITION(observations != NULL && targets != NULL && out_coefficients != NULL && out_intercept != NULL && workspace != NULL, "%s",
                             "linear fit arguments must not be NULL");

  rows    = observations->rows;
  columns = observations->columns;
  status  = blaze_regression_linear_workspace_count_get(rows, columns, &required);

  if (status != BMS_SUCCESS || !b_regression_matrix_is_valid(observations) || !(penalty >= 0) || !blaze_numerics_is_finitef64(penalty)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (workspace_count < required) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  if (!b_regression_data_is_finite(observations, targets)) {
    return BMS_NONFINITE;
  }

  /* A penalty adds one row per column: sqrt(penalty) on the diagonal, 0 on the right. */
  total = penalty > 0 ? rows + columns : rows;

  if (total < columns) {
    return BMS_SINGULAR;
  }

  design      = workspace;
  right       = design + ((size_t)total * columns);
  scratch     = right + total; /* total + columns entries */
  means       = scratch + total + columns;
  solution    = means + columns;
  tau         = solution + columns;
  permutation = (uint32 *)(void *)(tau + columns);

  b_regression_means(observations, targets, with_intercept, means, &target_mean);

  for (row = 0; row < rows; row++) {
    const real64 *source = observations->elements + ((size_t)row * observations->row_stride);
    real64       *target = design + ((size_t)row * columns);

    for (column = 0; column < columns; column++) {
      target[column] = source[column] - means[column];
    }

    right[row] = targets[row] - target_mean;
  }

  if (total > rows) {
    real64 root = blaze_numerics_sqrtf64(penalty);

    nexus_memory_bytes_clear(design + ((size_t)rows * columns), (size_t)columns * columns * NEXUS_SIZEOF(real64));
    nexus_memory_bytes_clear(right + rows, columns * NEXUS_SIZEOF(real64));

    for (column = 0; column < columns; column++) {
      design[((size_t)(rows + column) * columns) + column] = root;
    }
  }

  if (blaze_matrixndf64_view_make(design, total, columns, columns, (size_t)total * columns, &matrix) != BMS_SUCCESS ||
      blaze_matrixndf64_view_make(right, total, 1U, 1U, total, &column_right) != BMS_SUCCESS ||
      blaze_matrixndf64_view_make(solution, columns, 1U, 1U, columns, &column_solution) != BMS_SUCCESS) {
    return BMS_INVALID_ARGUMENT;
  }

  status = blaze_matrixnd_qr_factorf64(&matrix, tau, columns, permutation, columns, penalty > 0 ? 0 : B_REGRESSION_RANK_CUTOFF, &rank);

  if (status != BMS_SUCCESS) {
    return status;
  }

  blaze_matrixndf64_read_view_get(&matrix, &factored);
  blaze_matrixndf64_read_view_get(&column_right, &right_view);
  status = blaze_matrixnd_qr_solvef64(&factored, tau, columns, permutation, columns, penalty > 0 ? 0 : B_REGRESSION_RANK_CUTOFF, &right_view,
                                      &column_solution, scratch, (size_t)total + columns);

  if (status != BMS_SUCCESS) {
    return status;
  }

  intercept = with_intercept ? target_mean - blaze_kernel_dotf64(means, solution, columns) : 0;

  nexus_memory_bytes_copy(solution, out_coefficients, columns * NEXUS_SIZEOF(real64));
  *out_intercept = intercept;

  return BMS_SUCCESS;
}

BMathStatus blaze_regression_linear_predict(const BMatrixNdConstf64 *observations, const real64 *coefficients, real64 intercept, real64 *out) {
  uint32 row;

  NEXUS_PROGRAM_PRECONDITION(observations != NULL && coefficients != NULL && out != NULL, "%s", "prediction arguments must not be NULL");

  if (!b_regression_matrix_is_valid(observations)) {
    return BMS_INVALID_ARGUMENT;
  }

  blaze_kernel_matrix_vectorf64(observations->elements, observations->row_stride, coefficients, out, observations->rows, observations->columns);

  for (row = 0; row < observations->rows; row++) {
    out[row] += intercept;
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_regression_lasso_workspace_count_get(uint32 rows, uint32 columns, size_t *out_count) {
  NEXUS_PROGRAM_PRECONDITION(out_count != NULL, "%s", "count output must not be NULL");

  if (!b_regression_extent_is_valid(rows, columns)) {
    return BMS_INVALID_ARGUMENT;
  }

  /* The centred columns, the residual, and three vectors over the columns. */
  *out_count = ((size_t)rows * columns) + rows + (3U * (size_t)columns);

  return BMS_SUCCESS;
}

BMathStatus blaze_regression_lasso_fit(const BMatrixNdConstf64 *observations, const real64 *targets, real64 penalty, real64 tolerance,
                                       uint32 maximum_sweeps, boolean with_intercept, real64 *coefficients, real64 *out_intercept, real64 *workspace,
                                       size_t workspace_count, BRegressionLassoResult *out_result) {
  size_t      required;
  uint32      rows;
  uint32      columns;
  real64     *data; /* column by column */
  real64     *residual;
  real64     *means;
  real64     *norms;
  real64      target_mean;
  real64      threshold;
  real64      target_square;
  BMathStatus status;
  uint32      row;
  uint32      column;

  NEXUS_PROGRAM_PRECONDITION(observations != NULL && targets != NULL && coefficients != NULL && out_intercept != NULL && workspace != NULL &&
                                 out_result != NULL,
                             "%s", "lasso arguments must not be NULL");

  rows    = observations->rows;
  columns = observations->columns;
  status  = blaze_regression_lasso_workspace_count_get(rows, columns, &required);

  if (status != BMS_SUCCESS || !b_regression_matrix_is_valid(observations) || !(penalty >= 0) || !blaze_numerics_is_finitef64(penalty) ||
      !(tolerance > 0) || maximum_sweeps == 0) {
    return BMS_INVALID_ARGUMENT;
  }

  if (workspace_count < required) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  if (!b_regression_data_is_finite(observations, targets) || !b_regression_are_finite(coefficients, columns)) {
    return BMS_NONFINITE;
  }

  data     = workspace;
  residual = data + ((size_t)rows * columns);
  means    = residual + rows;
  norms    = means + columns;

  b_regression_means(observations, targets, with_intercept, means, &target_mean);

  for (row = 0; row < rows; row++) {
    const real64 *source = observations->elements + ((size_t)row * observations->row_stride);

    for (column = 0; column < columns; column++) {
      data[((size_t)column * rows) + row] = source[column] - means[column];
    }

    residual[row] = targets[row] - target_mean;
  }

  target_square = blaze_kernel_dotf64(residual, residual, rows);
  threshold     = penalty * (real64)rows; /* the objective times rows */

  for (column = 0; column < columns; column++) {
    const real64 *values = data + ((size_t)column * rows);

    norms[column] = blaze_kernel_dotf64(values, values, rows);

    if (coefficients[column] != 0) {
      blaze_kernel_add_scaledf64(-coefficients[column], values, residual, rows);
    }
  }

  for (out_result->sweeps = 1;; out_result->sweeps++) {
    real64 largest_change      = 0;
    real64 largest_coefficient = 0;

    for (column = 0; column < columns; column++) {
      const real64 *values = data + ((size_t)column * rows);
      real64        before = coefficients[column];
      real64        pull;
      real64        after = 0;

      if (norms[column] > 0) {
        pull = blaze_kernel_dotf64(values, residual, rows) + (norms[column] * before);

        /* Soft threshold: the penalty takes its share first. */
        if (pull > threshold) {
          after = (pull - threshold) / norms[column];
        } else if (pull < -threshold) {
          after = (pull + threshold) / norms[column];
        }
      }

      if (after != before) {
        blaze_kernel_add_scaledf64(before - after, values, residual, rows);
        coefficients[column] = after;
      }

      largest_change      = blaze_numerics_fmaxf64(largest_change, blaze_numerics_fabsf64(after - before));
      largest_coefficient = blaze_numerics_fmaxf64(largest_coefficient, blaze_numerics_fabsf64(after));
    }

    /* The gap costs about a sweep, so it is only worth taking once the steps are small. */
    if (largest_change <= tolerance * largest_coefficient || out_result->sweeps % 16U == 0 || out_result->sweeps >= maximum_sweeps) {
      real64 residual_square = blaze_kernel_dotf64(residual, residual, rows);
      real64 alignment       = 0; /* residual . (y - mean), through r = y - X b */
      real64 dual_norm       = 0;
      real64 absolute        = 0;
      real64 shrink;
      real64 gap;

      for (column = 0; column < columns; column++) {
        real64 correlation = blaze_kernel_dotf64(data + ((size_t)column * rows), residual, rows);

        dual_norm = blaze_numerics_fmaxf64(dual_norm, blaze_numerics_fabsf64(correlation));
        alignment += coefficients[column] * correlation;
        absolute += blaze_numerics_fabsf64(coefficients[column]);
      }

      alignment += residual_square;
      shrink = dual_norm > threshold ? threshold / dual_norm : 1;
      gap    = (0.5 * residual_square * (1 + (shrink * shrink))) - (shrink * alignment) + (threshold * absolute);

      out_result->duality_gap = gap / (real64)rows;

      if (gap <= tolerance * target_square) {
        status = BMS_SUCCESS;
        break;
      }

      if (out_result->sweeps >= maximum_sweeps) {
        status = BMS_LIMIT;
        break;
      }
    }
  }

  *out_intercept = with_intercept ? target_mean - blaze_kernel_dotf64(means, coefficients, columns) : 0;

  return status;
}

/* 1 / (1 + exp(-z)), computed from the side that does not overflow. */
static real64 b_regression_probability(real64 score) {
  real64 scale;

  if (score >= 0) {
    return 1 / (1 + blaze_numerics_expf64(-score));
  }

  scale = blaze_numerics_expf64(score);

  return scale / (1 + scale);
}

static BMathStatus b_regression_logistic_value(const real64 *parameters, uint_large dimension, real64 *out_value, real64 *out_gradient,
                                               void *user_data) {
  const BRegressionLogistic *model     = (const BRegressionLogistic *)user_data;
  const BMatrixNdConstf64   *data      = model->observations;
  uint32                     columns   = data->columns;
  boolean                    intercept = (boolean)(dimension > columns);
  real64                     loss      = 0;
  uint32                     row;
  uint32                     column;

  if (out_gradient != NULL) {
    nexus_memory_bytes_clear(out_gradient, dimension * NEXUS_SIZEOF(real64));
  }

  for (row = 0; row < data->rows; row++) {
    const real64 *features = data->elements + ((size_t)row * data->row_stride);
    real64        score    = blaze_kernel_dotf64(features, parameters, columns) + (intercept ? parameters[columns] : 0);

    /* log(1 + exp(score)) - label * score, without overflow. */
    loss += blaze_numerics_fmaxf64(score, 0) + blaze_numerics_log1pf64(blaze_numerics_expf64(-blaze_numerics_fabsf64(score))) -
            (model->labels[row] * score);

    if (out_gradient != NULL) {
      real64 error = b_regression_probability(score) - model->labels[row];

      blaze_kernel_add_scaledf64(error, features, out_gradient, columns);

      if (intercept) {
        out_gradient[columns] += error;
      }
    }
  }

  for (column = 0; column < columns; column++) {
    loss += 0.5 * model->penalty * parameters[column] * parameters[column];

    if (out_gradient != NULL) {
      out_gradient[column] += model->penalty * parameters[column];
    }
  }

  *out_value = loss;

  return BMS_SUCCESS;
}

/* X' W X plus the penalty, the upper triangle accumulated and then mirrored. */
static BMathStatus b_regression_logistic_hessian(const real64 *parameters, uint_large dimension, real64 *out_hessian, void *user_data) {
  const BRegressionLogistic *model     = (const BRegressionLogistic *)user_data;
  const BMatrixNdConstf64   *data      = model->observations;
  uint32                     columns   = data->columns;
  boolean                    intercept = (boolean)(dimension > columns);
  uint32                     row;
  uint32                     column;
  uint32                     other;

  nexus_memory_bytes_clear(out_hessian, dimension * dimension * NEXUS_SIZEOF(real64));

  for (row = 0; row < data->rows; row++) {
    const real64 *features    = data->elements + ((size_t)row * data->row_stride);
    real64        score       = blaze_kernel_dotf64(features, parameters, columns) + (intercept ? parameters[columns] : 0);
    real64        probability = b_regression_probability(score);
    real64        weight      = probability * (1 - probability);

    for (column = 0; column < columns; column++) {
      real64 *line = out_hessian + (column * dimension);

      blaze_kernel_add_scaledf64(weight * features[column], features + column, line + column, columns - column);

      if (intercept) {
        line[columns] += weight * features[column];
      }
    }

    if (intercept) {
      out_hessian[(columns * dimension) + columns] += weight;
    }
  }

  for (column = 0; column < columns; column++) {
    out_hessian[(column * dimension) + column] += model->penalty;
  }

  for (column = 0; column < dimension; column++) {
    for (other = 0; other < column; other++) {
      out_hessian[(column * dimension) + other] = out_hessian[(other * dimension) + column];
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_regression_logistic_workspace_count_get(uint32 rows, uint32 columns, size_t *out_count) {
  BOptimizationOptions options;
  uint_large           solver;
  uint_large           dimension;
  BMathStatus          status;

  NEXUS_PROGRAM_PRECONDITION(out_count != NULL, "%s", "count output must not be NULL");

  if (!b_regression_extent_is_valid(rows, columns)) {
    return BMS_INVALID_ARGUMENT;
  }

  nexus_memory_bytes_clear(&options, NEXUS_SIZEOF(options));
  options.method = BOM_NEWTON;
  dimension      = (uint_large)columns + 1U;
  status         = blaze_optimization_minimize_workspace_count_get(dimension, &options, &solver);

  if (status != BMS_SUCCESS) {
    return status;
  }

  *out_count = (size_t)(solver + dimension);

  return BMS_SUCCESS;
}

BMathStatus blaze_regression_logistic_fit(const BMatrixNdConstf64 *observations, const real64 *labels, real64 penalty, real64 tolerance,
                                          uint32 maximum_iterations, boolean with_intercept, real64 *coefficients, real64 *intercept,
                                          real64 *workspace, size_t workspace_count, BOptimizationResult *out_result) {
  BRegressionLogistic  model;
  BOptimizationProblem problem;
  BOptimizationOptions options;
  real64              *parameters;
  size_t               required;
  uint32               columns;
  uint32               row;
  BMathStatus          status;

  NEXUS_PROGRAM_PRECONDITION(observations != NULL && labels != NULL && coefficients != NULL && intercept != NULL && workspace != NULL &&
                                 out_result != NULL,
                             "%s", "logistic arguments must not be NULL");

  columns = observations->columns;
  status  = blaze_regression_logistic_workspace_count_get(observations->rows, columns, &required);

  if (status != BMS_SUCCESS || !b_regression_matrix_is_valid(observations) || !(penalty >= 0) || !blaze_numerics_is_finitef64(penalty) ||
      !(tolerance > 0) || maximum_iterations == 0) {
    return BMS_INVALID_ARGUMENT;
  }

  if (workspace_count < required) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  for (row = 0; row < observations->rows; row++) {
    if (labels[row] != 0 && labels[row] != 1) {
      return BMS_INVALID_ARGUMENT;
    }
  }

  if (!b_regression_data_is_finite(observations, labels)) {
    return BMS_NONFINITE;
  }

  parameters = workspace;
  nexus_memory_bytes_copy(coefficients, parameters, columns * NEXUS_SIZEOF(real64));
  parameters[columns] = *intercept;

  model.observations = observations;
  model.labels       = labels;
  model.penalty      = penalty;

  problem.objective = b_regression_logistic_value;
  problem.hessian   = b_regression_logistic_hessian;
  problem.user_data = &model;
  problem.dimension = with_intercept ? (uint_large)columns + 1U : columns;

  nexus_memory_bytes_clear(&options, NEXUS_SIZEOF(options));
  options.method             = BOM_NEWTON;
  options.gradient_tolerance = tolerance * (real64)observations->rows;
  options.initial_step       = 1;
  options.max_iterations     = maximum_iterations;
  options.max_evaluations    = UINT_LARGE_MAX_VAL;

  status = blaze_optimization_minimize(&problem, &options, parameters, parameters + columns + 1U, required - (columns + 1U), out_result);

  if (status == BMS_SUCCESS || status == BMS_LIMIT || status == BMS_ROUNDOFF) {
    nexus_memory_bytes_copy(parameters, coefficients, columns * NEXUS_SIZEOF(real64));

    if (with_intercept) {
      *intercept = parameters[columns];
    }
  }

  return status;
}

BMathStatus blaze_regression_logistic_predict(const BMatrixNdConstf64 *observations, const real64 *coefficients, real64 intercept, real64 *out) {
  BMathStatus status;
  uint32      row;

  status = blaze_regression_linear_predict(observations, coefficients, intercept, out);

  if (status == BMS_SUCCESS) {
    for (row = 0; row < observations->rows; row++) {
      out[row] = b_regression_probability(out[row]);
    }
  }

  return status;
}

BMathStatus blaze_regression_polynomial_workspace_count_get(uint32 count, uint32 degree, size_t *out_count) {
  size_t      linear;
  BMathStatus status;

  NEXUS_PROGRAM_PRECONDITION(out_count != NULL, "%s", "count output must not be NULL");

  status = blaze_regression_linear_workspace_count_get(count, degree, &linear);

  if (status != BMS_SUCCESS) {
    return status;
  }

  *out_count = linear + ((size_t)count * degree);

  return BMS_SUCCESS;
}

BMathStatus blaze_regression_polynomial_fit(const real64 *x, const real64 *y, uint32 count, uint32 degree, real64 *out_coefficients,
                                            real64 *out_center, real64 *out_half_width, real64 *workspace, size_t workspace_count) {
  BMatrixNdConstf64 design;
  size_t            required;
  real64            smallest;
  real64            largest;
  real64            center;
  real64            half_width;
  BMathStatus       status;
  uint32            row;
  uint32            power;

  NEXUS_PROGRAM_PRECONDITION(x != NULL && y != NULL && out_coefficients != NULL && out_center != NULL && out_half_width != NULL && workspace != NULL,
                             "%s", "polynomial fit arguments must not be NULL");

  status = blaze_regression_polynomial_workspace_count_get(count, degree, &required);

  if (status != BMS_SUCCESS) {
    return status;
  }

  if (workspace_count < required) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  if (!b_regression_are_finite(x, count) || !b_regression_are_finite(y, count)) {
    return BMS_NONFINITE;
  }

  smallest = x[0];
  largest  = x[0];

  for (row = 1; row < count; row++) {
    smallest = blaze_numerics_fminf64(smallest, x[row]);
    largest  = blaze_numerics_fmaxf64(largest, x[row]);
  }

  center     = (0.5 * smallest) + (0.5 * largest);
  half_width = (0.5 * largest) - (0.5 * smallest);

  if (!(half_width > 0)) {
    return BMS_SINGULAR;
  }

  /* The powers 1..degree; the constant term is the linear fit's intercept. */
  for (row = 0; row < count; row++) {
    real64 *line  = workspace + ((size_t)row * degree);
    real64  moved = (x[row] - center) / half_width;
    real64  value = 1;

    for (power = 0; power < degree; power++) {
      value *= moved;
      line[power] = value;
    }
  }

  status = blaze_matrixndf64_const_view_make(workspace, count, degree, degree, (size_t)count * degree, &design);

  if (status != BMS_SUCCESS) {
    return status;
  }

  status = blaze_regression_linear_fit(&design, y, 0, TRUE, out_coefficients + 1, out_coefficients, workspace + ((size_t)count * degree),
                                       workspace_count - ((size_t)count * degree));

  if (status == BMS_SUCCESS) {
    *out_center     = center;
    *out_half_width = half_width;
  }

  return status;
}
