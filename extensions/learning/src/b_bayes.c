#include <nexus.h>

#include <blaze.h>

#include "../blaze_learning.h"

static boolean b_bayes_matrix_is_valid(const BMatrixNdConstf64 *matrix) {
  size_t span;

  return blaze_matrixnd_layout_validate(matrix->elements, matrix->rows, matrix->columns, matrix->row_stride, matrix->capacity, NEXUS_SIZEOF(real64),
                                        &span);
}

/* Counts the observations of each class into out_priors and checks the labels. */
static BMathStatus b_bayes_classes_count(const uint32 *labels, uint32 rows, uint32 classes, real64 *out_priors) {
  uint32 row;
  uint32 label;

  if (classes == 0) {
    return BMS_INVALID_ARGUMENT;
  }

  nexus_memory_bytes_clear(out_priors, classes * NEXUS_SIZEOF(real64));

  for (row = 0; row < rows; row++) {
    if (labels[row] >= classes) {
      return BMS_INVALID_ARGUMENT;
    }

    out_priors[labels[row]] += 1;
  }

  for (label = 0; label < classes; label++) {
    if (out_priors[label] == 0) {
      return BMS_INVALID_ARGUMENT;
    }
  }

  return BMS_SUCCESS;
}

/* Turns each row of joint log probabilities into probabilities. */
static BMathStatus b_bayes_rows_normalize(BMatrixNdf64 *scores) {
  uint32 row;
  uint32 column;

  for (row = 0; row < scores->rows; row++) {
    real64     *line = scores->elements + ((size_t)row * scores->row_stride);
    real64      total;
    BMathStatus status = blaze_numerics_log_sum_expf64(line, scores->columns, &total);

    if (status != BMS_SUCCESS) {
      return status;
    }

    if (!blaze_numerics_is_finitef64(total)) {
      return BMS_NONFINITE;
    }

    for (column = 0; column < scores->columns; column++) {
      line[column] = blaze_numerics_expf64(line[column] - total);
    }
  }

  return BMS_SUCCESS;
}

static BMathStatus b_bayes_predict_validate(const BMatrixNdConstf64 *observations, uint32 classes, const BMatrixNdf64 *out_probabilities) {
  size_t span;

  if (classes == 0 || !b_bayes_matrix_is_valid(observations) || out_probabilities->rows != observations->rows ||
      out_probabilities->columns != classes ||
      !blaze_matrixnd_layout_validate(out_probabilities->elements, out_probabilities->rows, out_probabilities->columns, out_probabilities->row_stride,
                                      out_probabilities->capacity, NEXUS_SIZEOF(real64), &span)) {
    return BMS_INVALID_ARGUMENT;
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_bayes_gaussian_fit(const BMatrixNdConstf64 *observations, const uint32 *labels, uint32 classes, real64 smoothing,
                                     real64 *out_priors, real64 *out_means, real64 *out_variances) {
  uint32      rows;
  uint32      columns;
  uint32      row;
  uint32      column;
  uint32      label;
  real64      largest = 0;
  BMathStatus status;

  NEXUS_PROGRAM_PRECONDITION(observations != NULL && labels != NULL && out_priors != NULL && out_means != NULL && out_variances != NULL, "%s",
                             "naive Bayes arguments must not be NULL");

  rows    = observations->rows;
  columns = observations->columns;

  if (!b_bayes_matrix_is_valid(observations) || !(smoothing >= 0)) {
    return BMS_INVALID_ARGUMENT;
  }

  status = b_bayes_classes_count(labels, rows, classes, out_priors);

  if (status != BMS_SUCCESS) {
    return status;
  }

  nexus_memory_bytes_clear(out_means, (size_t)classes * columns * NEXUS_SIZEOF(real64));
  nexus_memory_bytes_clear(out_variances, (size_t)classes * columns * NEXUS_SIZEOF(real64));

  for (row = 0; row < rows; row++) {
    blaze_kernel_add_scaledf64(1, observations->elements + ((size_t)row * observations->row_stride), out_means + ((size_t)labels[row] * columns),
                               columns);
  }

  for (label = 0; label < classes; label++) {
    for (column = 0; column < columns; column++) {
      out_means[((size_t)label * columns) + column] /= out_priors[label];
    }
  }

  for (row = 0; row < rows; row++) {
    const real64 *line = observations->elements + ((size_t)row * observations->row_stride);
    const real64 *mean = out_means + ((size_t)labels[row] * columns);
    real64       *sum  = out_variances + ((size_t)labels[row] * columns);

    for (column = 0; column < columns; column++) {
      real64 delta = line[column] - mean[column];

      sum[column] += delta * delta;
    }
  }

  /* A feature's overall variance is the spread within the classes plus that of their means. */
  for (column = 0; column < columns; column++) {
    real64 overall = 0;
    real64 spread  = 0;

    for (label = 0; label < classes; label++) {
      overall += out_priors[label] * out_means[((size_t)label * columns) + column];
    }

    overall /= (real64)rows;

    for (label = 0; label < classes; label++) {
      real64 delta = out_means[((size_t)label * columns) + column] - overall;

      spread += out_variances[((size_t)label * columns) + column] + (out_priors[label] * delta * delta);
    }

    largest = blaze_numerics_fmaxf64(largest, spread / (real64)rows);
  }

  for (label = 0; label < classes; label++) {
    for (column = 0; column < columns; column++) {
      real64 *variance = out_variances + ((size_t)label * columns) + column;

      *variance = (*variance / out_priors[label]) + (smoothing * largest);

      if (!(*variance > 0) || !blaze_numerics_is_finitef64(*variance)) {
        return BMS_NONFINITE;
      }
    }

    out_priors[label] /= (real64)rows;
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_bayes_gaussian_predict(const BMatrixNdConstf64 *observations, uint32 classes, const real64 *priors, const real64 *means,
                                         const real64 *variances, BMatrixNdf64 *out_probabilities) {
  uint32      columns;
  uint32      row;
  uint32      column;
  uint32      label;
  BMathStatus status;

  NEXUS_PROGRAM_PRECONDITION(observations != NULL && priors != NULL && means != NULL && variances != NULL && out_probabilities != NULL, "%s",
                             "naive Bayes arguments must not be NULL");

  status = b_bayes_predict_validate(observations, classes, out_probabilities);

  if (status != BMS_SUCCESS) {
    return status;
  }

  columns = observations->columns;

  for (label = 0; label < classes; label++) {
    const real64 *mean     = means + ((size_t)label * columns);
    const real64 *variance = variances + ((size_t)label * columns);
    real64        constant = blaze_numerics_logf64(priors[label]);

    for (column = 0; column < columns; column++) {
      constant -= 0.5 * blaze_numerics_logf64(BLAZE_NUMERICS_TAU_F64 * variance[column]);
    }

    for (row = 0; row < observations->rows; row++) {
      const real64 *line     = observations->elements + ((size_t)row * observations->row_stride);
      real64        distance = 0;

      for (column = 0; column < columns; column++) {
        real64 delta = line[column] - mean[column];

        distance += delta * delta / variance[column];
      }

      out_probabilities->elements[((size_t)row * out_probabilities->row_stride) + label] = constant - (0.5 * distance);
    }
  }

  return b_bayes_rows_normalize(out_probabilities);
}

BMathStatus blaze_bayes_multinomial_fit(const BMatrixNdConstf64 *observations, const uint32 *labels, uint32 classes, real64 smoothing,
                                        real64 *out_priors, real64 *out_log_probabilities) {
  uint32      columns;
  uint32      row;
  uint32      column;
  uint32      label;
  BMathStatus status;

  NEXUS_PROGRAM_PRECONDITION(observations != NULL && labels != NULL && out_priors != NULL && out_log_probabilities != NULL, "%s",
                             "naive Bayes arguments must not be NULL");

  columns = observations->columns;

  if (!b_bayes_matrix_is_valid(observations) || !(smoothing > 0) || !blaze_numerics_is_finitef64(smoothing)) {
    return BMS_INVALID_ARGUMENT;
  }

  status = b_bayes_classes_count(labels, observations->rows, classes, out_priors);

  if (status != BMS_SUCCESS) {
    return status;
  }

  nexus_memory_bytes_clear(out_log_probabilities, (size_t)classes * columns * NEXUS_SIZEOF(real64));

  for (row = 0; row < observations->rows; row++) {
    const real64 *line = observations->elements + ((size_t)row * observations->row_stride);
    real64       *sum  = out_log_probabilities + ((size_t)labels[row] * columns);

    for (column = 0; column < columns; column++) {
      if (!(line[column] >= 0) || !blaze_numerics_is_finitef64(line[column])) {
        return BMS_INVALID_ARGUMENT;
      }

      sum[column] += line[column];
    }
  }

  for (label = 0; label < classes; label++) {
    real64 *sum   = out_log_probabilities + ((size_t)label * columns);
    real64  total = blaze_numerics_logf64(blaze_kernel_sumf64(sum, columns) + (smoothing * (real64)columns));

    for (column = 0; column < columns; column++) {
      sum[column] = blaze_numerics_logf64(sum[column] + smoothing) - total;
    }

    out_priors[label] /= (real64)observations->rows;
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_bayes_multinomial_predict(const BMatrixNdConstf64 *observations, uint32 classes, const real64 *priors,
                                            const real64 *log_probabilities, BMatrixNdf64 *out_probabilities) {
  uint32      row;
  uint32      label;
  BMathStatus status;

  NEXUS_PROGRAM_PRECONDITION(observations != NULL && priors != NULL && log_probabilities != NULL && out_probabilities != NULL, "%s",
                             "naive Bayes arguments must not be NULL");

  status = b_bayes_predict_validate(observations, classes, out_probabilities);

  if (status != BMS_SUCCESS) {
    return status;
  }

  for (row = 0; row < observations->rows; row++) {
    const real64 *line = observations->elements + ((size_t)row * observations->row_stride);
    real64       *out  = out_probabilities->elements + ((size_t)row * out_probabilities->row_stride);

    for (label = 0; label < classes; label++) {
      out[label] = blaze_numerics_logf64(priors[label]) +
                   blaze_kernel_dotf64(line, log_probabilities + ((size_t)label * observations->columns), observations->columns);
    }
  }

  return b_bayes_rows_normalize(out_probabilities);
}
