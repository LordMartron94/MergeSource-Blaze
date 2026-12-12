#include <nexus.h>
#include <blaze.h>

#include "../blaze_learning.h"

#define B_MIXTURE_EXTENT_LIMIT ((uint32)1U << 20U)

/* Keeps a component that lost all its weight from dividing by zero. */
#define B_MIXTURE_WEIGHT_FLOOR 2.220446049250313e-15

/* Where the parts of the workspace are. */
typedef struct BMixtureScratch {
  real64 *factors;          /* components Cholesky factors, columns by columns */
  real64 *constants;        /* log weight plus log normalization per component */
  real64 *terms;            /* one log term per component */
  real64 *difference;       /* columns */
  real64 *solved;           /* columns */
  real64 *responsibilities; /* rows by components */
} BMixtureScratch;

static boolean b_mixture_matrix_is_valid(const real64 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity) {
  size_t span;

  return blaze_matrixnd_layout_validate(elements, rows, columns, row_stride, capacity, NEXUS_SIZEOF(real64), &span);
}

static void b_mixture_scratch_carve(real64 *workspace, uint32 columns, uint32 components, BMixtureScratch *out) {
  out->factors          = workspace;
  out->constants        = out->factors + ((size_t)components * columns * columns);
  out->terms            = out->constants + components;
  out->difference       = out->terms + components;
  out->solved           = out->difference + columns;
  out->responsibilities = out->solved + columns;
}

/* Factors every covariance and records the parts of each log density that do not depend on the observation. */
static BMathStatus b_mixture_prepare(const real64 *weights, const real64 *covariances, uint32 columns, uint32 components,
                                     const BMixtureScratch *scratch) {
  size_t cells = (size_t)columns * columns;
  uint32 component;

  for (component = 0; component < components; component++) {
    real64      *factor = scratch->factors + (component * cells);
    BMatrixNdf64 matrix;
    real64       log_determinant = 0;
    BMathStatus  status;
    uint32       column;

    if (!(weights[component] >= 0) || !blaze_numerics_is_finitef64(weights[component])) {
      return BMS_INVALID_ARGUMENT;
    }

    nexus_memory_bytes_copy(covariances + (component * cells), factor, cells * NEXUS_SIZEOF(real64));
    status = blaze_matrixndf64_view_make(factor, columns, columns, columns, cells, &matrix);

    if (status == BMS_SUCCESS) {
      status = blaze_matrixnd_cholesky_factorf64(&matrix, 1.0e-10);
    }

    if (status != BMS_SUCCESS) {
      return status;
    }

    for (column = 0; column < columns; column++) {
      log_determinant += blaze_numerics_logf64(factor[((size_t)column * columns) + column]);
    }

    scratch->constants[component] =
        blaze_numerics_logf64(weights[component]) - log_determinant - (0.5 * (real64)columns * blaze_numerics_logf64(BLAZE_NUMERICS_TAU_F64));
  }

  return BMS_SUCCESS;
}

/*
Fills scratch->terms with each component's log weighted density at one observation and
returns their log sum; responsibilities (nullable) receives the shares.
*/
static BMathStatus b_mixture_observation_weigh(const real64 *observation, const real64 *means, size_t mean_stride, uint32 columns, uint32 components,
                                               const BMixtureScratch *scratch, real64 *out_log_density, real64 *out_shares) {
  size_t      cells = (size_t)columns * columns;
  BMathStatus status;
  uint32      component;
  uint32      row;

  for (component = 0; component < components; component++) {
    const real64 *factor = scratch->factors + (component * cells);
    const real64 *mean   = means + (component * mean_stride);
    real64       *solved = scratch->solved;

    for (row = 0; row < columns; row++) {
      scratch->difference[row] = observation[row] - mean[row];
    }

    /* Forward substitution: L z = x - mean, so that z'z is the Mahalanobis distance. */
    for (row = 0; row < columns; row++) {
      const real64 *line = factor + ((size_t)row * columns);

      solved[row] = (scratch->difference[row] - blaze_kernel_dotf64(line, solved, row)) / line[row];
    }

    scratch->terms[component] = scratch->constants[component] - (0.5 * blaze_kernel_dotf64(solved, solved, columns));
  }

  status = blaze_numerics_log_sum_expf64(scratch->terms, components, out_log_density);

  if (status == BMS_SUCCESS && out_shares != NULL) {
    for (component = 0; component < components; component++) {
      out_shares[component] = blaze_numerics_expf64(scratch->terms[component] - *out_log_density);
    }
  }

  return status;
}

/* The maximization step from the responsibilities: weights, means, covariances. */
static void b_mixture_maximize(const BMatrixNdConstf64 *observations, const real64 *shares, uint32 components, real64 regularization, real64 *weights,
                               BMatrixNdf64 *means, real64 *covariances, real64 *difference) {
  uint32 rows    = observations->rows;
  uint32 columns = observations->columns;
  size_t cells   = (size_t)columns * columns;
  uint32 component;
  uint32 row;
  uint32 column;
  uint32 other;

  for (component = 0; component < components; component++) {
    real64 *mean       = means->elements + ((size_t)component * means->row_stride);
    real64 *covariance = covariances + (component * cells);
    real64  total      = B_MIXTURE_WEIGHT_FLOOR;

    nexus_memory_bytes_clear(mean, columns * NEXUS_SIZEOF(real64));
    nexus_memory_bytes_clear(covariance, cells * NEXUS_SIZEOF(real64));

    for (row = 0; row < rows; row++) {
      real64 share = shares[((size_t)row * components) + component];

      total += share;
      blaze_kernel_add_scaledf64(share, observations->elements + ((size_t)row * observations->row_stride), mean, columns);
    }

    for (column = 0; column < columns; column++) {
      mean[column] /= total;
    }

    for (row = 0; row < rows; row++) {
      const real64 *observation = observations->elements + ((size_t)row * observations->row_stride);
      real64        share       = shares[((size_t)row * components) + component];

      for (column = 0; column < columns; column++) {
        difference[column] = observation[column] - mean[column];
      }

      for (column = 0; column < columns; column++) {
        blaze_kernel_add_scaledf64(share * difference[column], difference + column, covariance + ((size_t)column * columns) + column,
                                   columns - column);
      }
    }

    for (column = 0; column < columns; column++) {
      for (other = column; other < columns; other++) {
        real64 value = covariance[((size_t)column * columns) + other] / total;

        covariance[((size_t)column * columns) + other] = value;
        covariance[((size_t)other * columns) + column] = value;
      }

      covariance[((size_t)column * columns) + column] += regularization;
    }

    weights[component] = total / (real64)rows;
  }
}

BMathStatus blaze_mixture_workspace_count_get(uint32 rows, uint32 columns, uint32 components, size_t *out_count) {
  NEXUS_PROGRAM_PRECONDITION(out_count != NULL, "%s", "count output must not be NULL");

  if (rows == 0 || columns == 0 || components == 0 || rows > (uint32)1U << 30U || columns > B_MIXTURE_EXTENT_LIMIT ||
      components > B_MIXTURE_EXTENT_LIMIT) {
    return BMS_INVALID_ARGUMENT;
  }

  *out_count = ((size_t)components * columns * columns) + ((size_t)2 * components) + ((size_t)2 * columns) + ((size_t)rows * components);

  return BMS_SUCCESS;
}

BMathStatus blaze_mixture_initialize(const BMatrixNdConstf64 *observations, const uint32 *labels, real64 regularization, real64 *out_weights,
                                     BMatrixNdf64 *out_means, real64 *out_covariances) {
  uint32 components;
  uint32 columns;
  uint32 component;
  uint32 row;
  uint32 column;
  uint32 other;
  size_t cells;

  NEXUS_PROGRAM_PRECONDITION(observations != NULL && labels != NULL && out_weights != NULL && out_means != NULL && out_covariances != NULL, "%s",
                             "mixture initialization arguments must not be NULL");

  components = out_means->rows;
  columns    = observations->columns;
  cells      = (size_t)columns * columns;

  if (!b_mixture_matrix_is_valid(observations->elements, observations->rows, columns, observations->row_stride, observations->capacity) ||
      !b_mixture_matrix_is_valid(out_means->elements, components, out_means->columns, out_means->row_stride, out_means->capacity) ||
      !(regularization >= 0)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (out_means->columns != columns) {
    return BMS_SHAPE_MISMATCH;
  }

  nexus_memory_bytes_clear(out_weights, components * NEXUS_SIZEOF(real64));

  for (row = 0; row < observations->rows; row++) {
    if (labels[row] >= components) {
      return BMS_INVALID_ARGUMENT;
    }

    out_weights[labels[row]] += 1;
  }

  for (component = 0; component < components; component++) {
    if (!(out_weights[component] > 0)) {
      return BMS_INVALID_ARGUMENT;
    }

    nexus_memory_bytes_clear(out_means->elements + ((size_t)component * out_means->row_stride), columns * NEXUS_SIZEOF(real64));
  }

  nexus_memory_bytes_clear(out_covariances, components * cells * NEXUS_SIZEOF(real64));

  for (row = 0; row < observations->rows; row++) {
    blaze_kernel_add_scaledf64(1, observations->elements + ((size_t)row * observations->row_stride),
                               out_means->elements + ((size_t)labels[row] * out_means->row_stride), columns);
  }

  for (component = 0; component < components; component++) {
    for (column = 0; column < columns; column++) {
      out_means->elements[((size_t)component * out_means->row_stride) + column] /= out_weights[component];
    }
  }

  for (row = 0; row < observations->rows; row++) {
    const real64 *observation = observations->elements + ((size_t)row * observations->row_stride);
    const real64 *mean        = out_means->elements + ((size_t)labels[row] * out_means->row_stride);
    real64       *covariance  = out_covariances + (labels[row] * cells);

    for (column = 0; column < columns; column++) {
      for (other = column; other < columns; other++) {
        covariance[((size_t)column * columns) + other] += (observation[column] - mean[column]) * (observation[other] - mean[other]);
      }
    }
  }

  for (component = 0; component < components; component++) {
    real64 *covariance = out_covariances + (component * cells);

    for (column = 0; column < columns; column++) {
      for (other = column; other < columns; other++) {
        real64 value = covariance[((size_t)column * columns) + other] / out_weights[component];

        covariance[((size_t)column * columns) + other] = value;
        covariance[((size_t)other * columns) + column] = value;
      }

      covariance[((size_t)column * columns) + column] += regularization;
    }

    out_weights[component] /= (real64)observations->rows;
  }

  return BMS_SUCCESS;
}

/* Argument checks shared by fitting and evaluating. */
static BMathStatus b_mixture_arguments_validate(const BMatrixNdConstf64 *observations, uint32 components, uint32 mean_columns,
                                                size_t workspace_count) {
  size_t      required;
  BMathStatus status;

  status = blaze_mixture_workspace_count_get(observations->rows, observations->columns, components, &required);

  if (status != BMS_SUCCESS || !b_mixture_matrix_is_valid(observations->elements, observations->rows, observations->columns, observations->row_stride,
                                                          observations->capacity)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (mean_columns != observations->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  return workspace_count < required ? BMS_WORKSPACE_TOO_SMALL : BMS_SUCCESS;
}

BMathStatus blaze_mixture_fit(const BMatrixNdConstf64 *observations, real64 regularization, real64 tolerance, uint32 maximum_iterations,
                              real64 *weights, BMatrixNdf64 *means, real64 *covariances, real64 *workspace, size_t workspace_count,
                              BMixtureResult *out_result) {
  BMixtureScratch scratch;
  real64          previous = -BLAZE_NUMERICS_INFINITY_F64;
  uint32          components;
  uint32          columns;
  uint32          row;
  BMathStatus     status;

  NEXUS_PROGRAM_PRECONDITION(observations != NULL && weights != NULL && means != NULL && covariances != NULL && workspace != NULL &&
                                 out_result != NULL,
                             "%s", "mixture fit arguments must not be NULL");

  components = means->rows;
  columns    = observations->columns;
  status     = b_mixture_arguments_validate(observations, components, means->columns, workspace_count);

  if (status != BMS_SUCCESS) {
    return status;
  }

  if (!b_mixture_matrix_is_valid(means->elements, components, columns, means->row_stride, means->capacity) || !(regularization >= 0) ||
      !(tolerance >= 0) || maximum_iterations == 0) {
    return BMS_INVALID_ARGUMENT;
  }

  b_mixture_scratch_carve(workspace, columns, components, &scratch);

  for (out_result->iterations = 0;; out_result->iterations++) {
    real64 total = 0;

    status = b_mixture_prepare(weights, covariances, columns, components, &scratch);

    if (status != BMS_SUCCESS) {
      return status;
    }

    for (row = 0; row < observations->rows; row++) {
      real64 log_density;

      status = b_mixture_observation_weigh(observations->elements + ((size_t)row * observations->row_stride), means->elements, means->row_stride,
                                           columns, components, &scratch, &log_density, scratch.responsibilities + ((size_t)row * components));

      if (status != BMS_SUCCESS) {
        return status;
      }

      total += log_density;
    }

    out_result->mean_log_likelihood = total / (real64)observations->rows;

    if (!blaze_numerics_is_finitef64(out_result->mean_log_likelihood)) {
      return BMS_NONFINITE;
    }

    if (blaze_numerics_fabsf64(out_result->mean_log_likelihood - previous) <= tolerance) {
      return BMS_SUCCESS;
    }

    if (out_result->iterations >= maximum_iterations) {
      return BMS_LIMIT;
    }

    previous = out_result->mean_log_likelihood;
    b_mixture_maximize(observations, scratch.responsibilities, components, regularization, weights, means, covariances, scratch.difference);
  }
}

BMathStatus blaze_mixture_log_density(const BMatrixNdConstf64 *observations, const real64 *weights, const BMatrixNdConstf64 *means,
                                      const real64 *covariances, real64 *out_log_density, BMatrixNdf64 *out_responsibilities, real64 *workspace,
                                      size_t workspace_count) {
  BMixtureScratch scratch;
  uint32          components;
  uint32          columns;
  uint32          row;
  BMathStatus     status;

  NEXUS_PROGRAM_PRECONDITION(observations != NULL && weights != NULL && means != NULL && covariances != NULL && out_log_density != NULL &&
                                 workspace != NULL,
                             "%s", "mixture density arguments must not be NULL");

  components = means->rows;
  columns    = observations->columns;
  status     = b_mixture_arguments_validate(observations, components, means->columns, workspace_count);

  if (status != BMS_SUCCESS) {
    return status;
  }

  if (!b_mixture_matrix_is_valid(means->elements, components, columns, means->row_stride, means->capacity)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (out_responsibilities != NULL && (out_responsibilities->rows != observations->rows || out_responsibilities->columns != components ||
                                       !b_mixture_matrix_is_valid(out_responsibilities->elements, observations->rows, components,
                                                                  out_responsibilities->row_stride, out_responsibilities->capacity))) {
    return BMS_SHAPE_MISMATCH;
  }

  b_mixture_scratch_carve(workspace, columns, components, &scratch);
  status = b_mixture_prepare(weights, covariances, columns, components, &scratch);

  for (row = 0; status == BMS_SUCCESS && row < observations->rows; row++) {
    status = b_mixture_observation_weigh(
        observations->elements + ((size_t)row * observations->row_stride), means->elements, means->row_stride, columns, components, &scratch,
        &out_log_density[row],
        out_responsibilities == NULL ? NULL : out_responsibilities->elements + ((size_t)row * out_responsibilities->row_stride));
  }

  return status;
}
