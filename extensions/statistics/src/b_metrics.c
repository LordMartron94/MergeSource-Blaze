#include <nexus.h>

#include <blaze.h>

#include "../blaze_statistics.h"

/* Probabilities are kept this far from 0 so that log loss stays finite. */
#define B_METRICS_PROBABILITY_FLOOR 2.220446049250313e-16

#define B_METRICS_CLASS_LIMIT ((uint32)1U << 20U)

static boolean b_metrics_matrix_is_valid(const BMatrixNdConstf64 *matrix) {
  size_t span;

  return blaze_matrixnd_layout_validate(matrix->elements, matrix->rows, matrix->columns, matrix->row_stride, matrix->capacity, NEXUS_SIZEOF(real64),
                                        &span);
}

/* 1 - residual / total, with the usual answers when the targets do not vary. */
static real64 b_metrics_share_explained(real64 residual, real64 total) {
  if (total > 0) {
    return 1 - (residual / total);
  }

  return residual > 0 ? 0 : 1;
}

BMathStatus blaze_metrics_regression_compute(const real64 *targets, const real64 *predictions, const real64 *weights, size_t count,
                                             BMetricsRegression *out) {
  real64 total    = 0;
  real64 target   = 0;
  real64 residual = 0;
  real64 squared  = 0;
  real64 absolute = 0;
  real64 relative = 0;
  real64 spread   = 0;
  real64 scatter  = 0;
  real64 largest  = 0;
  size_t index;

  NEXUS_PROGRAM_PRECONDITION(targets != NULL && predictions != NULL && out != NULL, "%s", "metric arguments must not be NULL");

  if (count == 0) {
    return BMS_INVALID_ARGUMENT;
  }

  for (index = 0; index < count; index++) {
    real64 weight = weights != NULL ? weights[index] : 1;
    real64 error  = targets[index] - predictions[index];

    if (!blaze_numerics_is_finitef64(error)) {
      return BMS_NONFINITE;
    }

    if (!(weight >= 0) || !blaze_numerics_is_finitef64(weight)) {
      return BMS_INVALID_ARGUMENT;
    }

    total += weight;
    target += weight * targets[index];
    residual += weight * error;
    squared += weight * error * error;
    absolute += weight * blaze_numerics_fabsf64(error);
    relative +=
        weight * (blaze_numerics_fabsf64(error) / blaze_numerics_fmaxf64(B_METRICS_PROBABILITY_FLOOR, blaze_numerics_fabsf64(targets[index])));
    largest = blaze_numerics_fmaxf64(largest, blaze_numerics_fabsf64(error));
  }

  if (!(total > 0)) {
    return BMS_INVALID_ARGUMENT;
  }

  target /= total;
  residual /= total;

  for (index = 0; index < count; index++) {
    real64 weight    = weights != NULL ? weights[index] : 1;
    real64 deviation = targets[index] - target;
    real64 offset    = (targets[index] - predictions[index]) - residual;

    spread += weight * deviation * deviation;
    scatter += weight * offset * offset;
  }

  out->mean_squared_error             = squared / total;
  out->root_mean_squared_error        = blaze_numerics_sqrtf64(squared / total);
  out->mean_absolute_error            = absolute / total;
  out->maximum_error                  = largest;
  out->mean_absolute_percentage_error = relative / total;
  out->r_squared                      = b_metrics_share_explained(squared, spread);
  out->explained_variance             = b_metrics_share_explained(scatter, spread);

  return BMS_SUCCESS;
}

BMathStatus blaze_metrics_confusion_compute(const uint32 *truth, const uint32 *predicted, size_t count, uint32 classes, uint64 *out) {
  size_t index;

  NEXUS_PROGRAM_PRECONDITION(truth != NULL && predicted != NULL && out != NULL, "%s", "metric arguments must not be NULL");

  if (count == 0 || classes == 0 || classes > B_METRICS_CLASS_LIMIT) {
    return BMS_INVALID_ARGUMENT;
  }

  nexus_memory_bytes_clear(out, (size_t)classes * classes * NEXUS_SIZEOF(uint64));

  for (index = 0; index < count; index++) {
    if (truth[index] >= classes || predicted[index] >= classes) {
      return BMS_INVALID_ARGUMENT;
    }

    out[((size_t)truth[index] * classes) + predicted[index]]++;
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_metrics_classification_compute(const uint64 *confusion, uint32 classes, BMetricsClass *per_class, BMetricsClassification *out) {
  real64 total    = 0;
  real64 correct  = 0;
  real64 cross    = 0; /* sum of predicted count times true count */
  real64 truths   = 0; /* sum of squared true counts */
  real64 guesses  = 0; /* sum of squared predicted counts */
  real64 recalls  = 0;
  uint32 present  = 0;
  uint32 occurred = 0;
  uint32 label;
  uint32 other;

  NEXUS_PROGRAM_PRECONDITION(confusion != NULL && out != NULL, "%s", "metric arguments must not be NULL");

  if (classes == 0 || classes > B_METRICS_CLASS_LIMIT) {
    return BMS_INVALID_ARGUMENT;
  }

  nexus_memory_bytes_clear(out, NEXUS_SIZEOF(*out));

  for (label = 0; label < classes; label++) {
    uint64 support = 0;
    uint64 guessed = 0;
    uint64 hits    = confusion[((size_t)label * classes) + label];
    real64 precision;
    real64 recall;
    real64 harmonic;

    for (other = 0; other < classes; other++) {
      support += confusion[((size_t)label * classes) + other];
      guessed += confusion[((size_t)other * classes) + label];
    }

    precision = guessed > 0 ? (real64)hits / (real64)guessed : 0;
    recall    = support > 0 ? (real64)hits / (real64)support : 0;
    harmonic  = support + guessed > 0 ? 2 * (real64)hits / ((real64)support + (real64)guessed) : 0;

    if (per_class != NULL) {
      per_class[label].precision = precision;
      per_class[label].recall    = recall;
      per_class[label].f1        = harmonic;
      per_class[label].support   = support;
    }

    total += (real64)support;
    correct += (real64)hits;
    cross += (real64)support * (real64)guessed;
    truths += (real64)support * (real64)support;
    guesses += (real64)guessed * (real64)guessed;

    if (support + guessed > 0) {
      present++;
      out->macro_precision += precision;
      out->macro_recall += recall;
      out->macro_f1 += harmonic;
      out->weighted_f1 += harmonic * (real64)support;
    }

    if (support > 0) {
      occurred++;
      recalls += recall;
    }
  }

  if (!(total > 0)) {
    return BMS_INVALID_ARGUMENT;
  }

  out->accuracy          = correct / total;
  out->balanced_accuracy = recalls / (real64)occurred;
  out->macro_precision /= (real64)present;
  out->macro_recall /= (real64)present;
  out->macro_f1 /= (real64)present;
  out->weighted_f1 /= total;
  out->matthews = ((total * total) - guesses) * ((total * total) - truths) > 0
                      ? ((correct * total) - cross) / blaze_numerics_sqrtf64(((total * total) - guesses) * ((total * total) - truths))
                      : 0;
  out->kappa    = (total * total) - cross > 0 ? ((correct * total) - cross) / ((total * total) - cross) : BLAZE_NUMERICS_NAN_F64;

  return BMS_SUCCESS;
}

BMathStatus blaze_metrics_ranking_compute(const real64 *scores, const uint32 *labels, size_t count, real64 *workspace, size_t workspace_count,
                                          BMetricsRanking *out) {
  uint64 *keys;
  uint64 *spare_keys;
  uint32 *order;
  uint32 *spare_order;
  real64  positives = 0;
  real64  found     = 0; /* positives ranked so far, from the top */
  real64  wrong     = 0; /* negatives ranked so far */
  real64  area      = 0;
  real64  precision = 0;
  size_t  index;

  NEXUS_PROGRAM_PRECONDITION(scores != NULL && labels != NULL && workspace != NULL && out != NULL, "%s", "metric arguments must not be NULL");

  if (count < 2U || count > (size_t)0xFFFFFFFFU) {
    return BMS_INVALID_ARGUMENT;
  }

  if (workspace_count / 3U < count) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  keys        = (uint64 *)(void *)workspace;
  spare_keys  = keys + count;
  order       = (uint32 *)(void *)(spare_keys + count);
  spare_order = order + count;

  for (index = 0; index < count; index++) {
    if (blaze_numerics_is_nanf64(scores[index])) {
      return BMS_NONFINITE;
    }

    if (labels[index] > 1U) {
      return BMS_INVALID_ARGUMENT;
    }

    positives += (real64)labels[index];
    keys[index]  = nexus_data_keys_real64_get(scores[index]);
    order[index] = (uint32)index;
  }

  if (positives == 0 || positives == (real64)count) {
    return BMS_INVALID_ARGUMENT;
  }

  nexus_data_keys_radix_sort(keys, order, count, spare_keys, spare_order);

  /* Walk from the highest score down, one group of equal scores at a time. */
  for (index = count; index > 0;) {
    real64 score = scores[order[index - 1U]];
    real64 ones  = 0;
    real64 zeros = 0;

    for (; index > 0 && scores[order[index - 1U]] == score; index--) {
      if (labels[order[index - 1U]] != 0) {
        ones += 1;
      } else {
        zeros += 1;
      }
    }

    area += zeros * (found + (0.5 * ones));
    found += ones;
    wrong += zeros;
    precision += ones * (found / (found + wrong));
  }

  out->roc_auc           = area / (positives * ((real64)count - positives));
  out->average_precision = precision / positives;

  return BMS_SUCCESS;
}

BMathStatus blaze_metrics_probability_compute(const BMatrixNdConstf64 *probabilities, const uint32 *labels, BMetricsProbability *out) {
  real64 loss  = 0;
  real64 brier = 0;
  uint32 row;
  uint32 column;

  NEXUS_PROGRAM_PRECONDITION(probabilities != NULL && labels != NULL && out != NULL, "%s", "metric arguments must not be NULL");

  if (!b_metrics_matrix_is_valid(probabilities)) {
    return BMS_INVALID_ARGUMENT;
  }

  for (row = 0; row < probabilities->rows; row++) {
    const real64 *line = probabilities->elements + ((size_t)row * probabilities->row_stride);
    real64        chance;

    if (labels[row] >= probabilities->columns) {
      return BMS_INVALID_ARGUMENT;
    }

    for (column = 0; column < probabilities->columns; column++) {
      real64 miss;

      if (!(line[column] >= 0 && line[column] <= 1)) {
        return BMS_INVALID_ARGUMENT;
      }

      miss = line[column] - (column == labels[row] ? 1 : 0);
      brier += miss * miss;
    }

    chance = blaze_numerics_fmaxf64(line[labels[row]], B_METRICS_PROBABILITY_FLOOR);
    chance = blaze_numerics_fminf64(chance, 1 - B_METRICS_PROBABILITY_FLOOR);
    loss -= blaze_numerics_logf64(chance);
  }

  out->log_loss = loss / (real64)probabilities->rows;
  out->brier    = brier / (real64)probabilities->rows;

  return BMS_SUCCESS;
}

BMathStatus blaze_metrics_criteria_compute(real64 log_likelihood, size_t parameters, size_t observations, BMetricsCriteria *out) {
  real64 count  = (real64)observations;
  real64 fitted = (real64)parameters;
  real64 fit    = -2 * log_likelihood;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "%s", "criteria output must not be NULL");

  if (observations < 2U || !blaze_numerics_is_finitef64(log_likelihood)) {
    return BMS_INVALID_ARGUMENT;
  }

  out->aic  = fit + (2 * fitted);
  out->aicc = count - fitted - 1 > 0 ? out->aic + (2 * fitted * (fitted + 1) / (count - fitted - 1)) : BLAZE_NUMERICS_INFINITY_F64;
  out->bic  = fit + (fitted * blaze_numerics_logf64(count));
  out->hqic = fit + (2 * fitted * blaze_numerics_logf64(blaze_numerics_logf64(count)));

  return BMS_SUCCESS;
}

/* The number of unordered pairs among count things. */
static real64 b_metrics_pairs(real64 count) {
  return 0.5 * count * (count - 1);
}

BMathStatus blaze_metrics_agreement_compute(const uint32 *truth, const uint32 *found, size_t count, uint32 truth_classes, uint32 found_classes,
                                            real64 *workspace, size_t workspace_count, BMetricsAgreement *out) {
  BMatrixNdConstf64 joint;
  real64           *cells;
  real64           *rows;
  real64           *columns;
  real64           *scratch;
  size_t            cell_count;
  size_t            index;
  real64            together = 0;
  real64            first    = 0;
  real64            second   = 0;
  real64            mutual;
  real64            truth_entropy;
  real64            found_entropy;
  real64            expected;
  real64            most;
  BMathStatus       status;

  NEXUS_PROGRAM_PRECONDITION(truth != NULL && found != NULL && workspace != NULL && out != NULL, "%s", "metric arguments must not be NULL");

  if (count < 2U || truth_classes == 0 || found_classes == 0 || truth_classes > B_METRICS_CLASS_LIMIT || found_classes > B_METRICS_CLASS_LIMIT) {
    return BMS_INVALID_ARGUMENT;
  }

  cell_count = (size_t)truth_classes * found_classes;

  if (workspace_count < cell_count + ((size_t)2 * ((size_t)truth_classes + found_classes))) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  cells   = workspace;
  rows    = cells + cell_count;
  columns = rows + truth_classes;
  scratch = columns + found_classes;
  nexus_memory_bytes_clear(workspace, (cell_count + truth_classes + found_classes) * NEXUS_SIZEOF(real64));

  for (index = 0; index < count; index++) {
    if (truth[index] >= truth_classes || found[index] >= found_classes) {
      return BMS_INVALID_ARGUMENT;
    }

    cells[((size_t)truth[index] * found_classes) + found[index]] += 1;
    rows[truth[index]] += 1;
    columns[found[index]] += 1;
  }

  for (index = 0; index < cell_count; index++) {
    together += b_metrics_pairs(cells[index]);
  }

  for (index = 0; index < truth_classes; index++) {
    first += b_metrics_pairs(rows[index]);
  }

  for (index = 0; index < found_classes; index++) {
    second += b_metrics_pairs(columns[index]);
  }

  status = blaze_matrixndf64_const_view_make(cells, truth_classes, found_classes, found_classes, cell_count, &joint);

  if (status == BMS_SUCCESS) {
    status = blaze_information_mutual_compute(&joint, scratch, (size_t)truth_classes + found_classes, &mutual);
  }

  if (status == BMS_SUCCESS) {
    status = blaze_information_entropy_compute(rows, truth_classes, &truth_entropy);
  }

  if (status == BMS_SUCCESS) {
    status = blaze_information_entropy_compute(columns, found_classes, &found_entropy);
  }

  if (status != BMS_SUCCESS) {
    return status;
  }

  expected = first * second / b_metrics_pairs((real64)count);
  most     = 0.5 * (first + second);

  out->adjusted_rand_index = most - expected != 0 ? (together - expected) / (most - expected) : 1;
  out->homogeneity         = truth_entropy > 0 ? mutual / truth_entropy : 1;
  out->completeness        = found_entropy > 0 ? mutual / found_entropy : 1;
  out->v_measure = out->homogeneity + out->completeness > 0 ? 2 * out->homogeneity * out->completeness / (out->homogeneity + out->completeness) : 0;
  out->normalized_mutual_information = truth_entropy + found_entropy > 0 ? mutual / (0.5 * (truth_entropy + found_entropy)) : 1;
  out->fowlkes_mallows               = together > 0 ? together / blaze_numerics_sqrtf64(first * second) : 0;

  return BMS_SUCCESS;
}

/* Checks data and labels and counts each cluster's members into sizes. */
static BMathStatus b_metrics_clusters_count(const BMatrixNdConstf64 *observations, const uint32 *labels, uint32 clusters, real64 *sizes) {
  uint32 row;
  uint32 column;
  uint32 cluster;

  nexus_memory_bytes_clear(sizes, clusters * NEXUS_SIZEOF(real64));

  for (row = 0; row < observations->rows; row++) {
    if (labels[row] >= clusters) {
      return BMS_INVALID_ARGUMENT;
    }

    sizes[labels[row]] += 1;

    for (column = 0; column < observations->columns; column++) {
      if (!blaze_numerics_is_finitef64(observations->elements[((size_t)row * observations->row_stride) + column])) {
        return BMS_NONFINITE;
      }
    }
  }

  for (cluster = 0; cluster < clusters; cluster++) {
    if (sizes[cluster] == 0) {
      return BMS_INVALID_ARGUMENT;
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_metrics_silhouette_compute(const BMatrixNdConstf64 *observations, const uint32 *labels, uint32 clusters, real64 *silhouettes,
                                             real64 *workspace, size_t workspace_count, real64 *out_mean) {
  real64     *sizes;
  real64     *sums; /* per observation, its summed distance to every cluster */
  real64      total = 0;
  uint32      rows;
  uint32      row;
  uint32      other;
  uint32      cluster;
  BMathStatus status;

  NEXUS_PROGRAM_PRECONDITION(observations != NULL && labels != NULL && workspace != NULL && out_mean != NULL, "%s",
                             "metric arguments must not be NULL");

  rows = observations->rows;

  if (!b_metrics_matrix_is_valid(observations) || clusters < 2U || clusters >= rows) {
    return BMS_INVALID_ARGUMENT;
  }

  if (workspace_count < ((size_t)rows * clusters) + clusters) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  sizes  = workspace;
  sums   = sizes + clusters;
  status = b_metrics_clusters_count(observations, labels, clusters, sizes);

  if (status != BMS_SUCCESS) {
    return status;
  }

  nexus_memory_bytes_clear(sums, (size_t)rows * clusters * NEXUS_SIZEOF(real64));

  /* Each distance is measured once and credited to both ends. */
  for (row = 0; row < rows; row++) {
    const real64 *source = observations->elements + ((size_t)row * observations->row_stride);

    for (other = row + 1U; other < rows; other++) {
      real64 distance = blaze_numerics_sqrtf64(
          blaze_kernel_squared_distancef64(source, observations->elements + ((size_t)other * observations->row_stride), observations->columns));

      sums[((size_t)row * clusters) + labels[other]] += distance;
      sums[((size_t)other * clusters) + labels[row]] += distance;
    }
  }

  for (row = 0; row < rows; row++) {
    const real64 *line    = sums + ((size_t)row * clusters);
    uint32        own     = labels[row];
    real64        nearest = BLAZE_NUMERICS_INFINITY_F64;
    real64        score   = 0;

    for (cluster = 0; cluster < clusters; cluster++) {
      if (cluster != own) {
        nearest = blaze_numerics_fminf64(nearest, line[cluster] / sizes[cluster]);
      }
    }

    /* A cluster of one has no inner distance to compare; its score is 0. */
    if (sizes[own] > 1) {
      real64 inner = line[own] / (sizes[own] - 1);
      real64 scale = blaze_numerics_fmaxf64(inner, nearest);

      score = scale > 0 ? (nearest - inner) / scale : 0;
    }

    if (silhouettes != NULL) {
      silhouettes[row] = score;
    }

    total += score;
  }

  *out_mean = total / (real64)rows;

  return BMS_SUCCESS;
}

BMathStatus blaze_metrics_dispersion_compute(const BMatrixNdConstf64 *observations, const uint32 *labels, uint32 clusters, real64 *workspace,
                                             size_t workspace_count, BMetricsDispersion *out) {
  real64     *sizes;
  real64     *scatter; /* mean distance to the centroid */
  real64     *centres;
  real64     *mean;
  real64      within  = 0;
  real64      between = 0;
  real64      worst   = 0;
  uint32      rows;
  uint32      columns;
  uint32      row;
  uint32      cluster;
  uint32      other;
  BMathStatus status;

  NEXUS_PROGRAM_PRECONDITION(observations != NULL && labels != NULL && workspace != NULL && out != NULL, "%s", "metric arguments must not be NULL");

  rows    = observations->rows;
  columns = observations->columns;

  if (!b_metrics_matrix_is_valid(observations) || clusters < 2U || clusters >= rows) {
    return BMS_INVALID_ARGUMENT;
  }

  if (workspace_count < ((size_t)clusters * columns) + ((size_t)2 * clusters) + columns) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  sizes   = workspace;
  scatter = sizes + clusters;
  centres = scatter + clusters;
  mean    = centres + ((size_t)clusters * columns);
  status  = b_metrics_clusters_count(observations, labels, clusters, sizes);

  if (status != BMS_SUCCESS) {
    return status;
  }

  nexus_memory_bytes_clear(scatter, ((size_t)clusters + ((size_t)clusters * columns) + columns) * NEXUS_SIZEOF(real64));

  for (row = 0; row < rows; row++) {
    const real64 *line = observations->elements + ((size_t)row * observations->row_stride);

    blaze_kernel_add_scaledf64(1, line, centres + ((size_t)labels[row] * columns), columns);
    blaze_kernel_add_scaledf64(1 / (real64)rows, line, mean, columns);
  }

  for (cluster = 0; cluster < clusters; cluster++) {
    real64 *centre = centres + ((size_t)cluster * columns);
    uint32  column;

    for (column = 0; column < columns; column++) {
      centre[column] /= sizes[cluster];
    }

    between += sizes[cluster] * blaze_kernel_squared_distancef64(centre, mean, columns);
  }

  for (row = 0; row < rows; row++) {
    real64 square = blaze_kernel_squared_distancef64(observations->elements + ((size_t)row * observations->row_stride),
                                                     centres + ((size_t)labels[row] * columns), columns);

    within += square;
    scatter[labels[row]] += blaze_numerics_sqrtf64(square);
  }

  for (cluster = 0; cluster < clusters; cluster++) {
    scatter[cluster] /= sizes[cluster];
  }

  for (cluster = 0; cluster < clusters; cluster++) {
    real64 ratio = 0;

    for (other = 0; other < clusters; other++) {
      real64 apart;

      if (other == cluster) {
        continue;
      }

      apart = blaze_numerics_sqrtf64(
          blaze_kernel_squared_distancef64(centres + ((size_t)cluster * columns), centres + ((size_t)other * columns), columns));

      if (apart > 0) {
        ratio = blaze_numerics_fmaxf64(ratio, (scatter[cluster] + scatter[other]) / apart);
      }
    }

    worst += ratio;
  }

  out->davies_bouldin    = worst / (real64)clusters;
  out->calinski_harabasz = within > 0 ? (between / (real64)(clusters - 1U)) / (within / (real64)(rows - clusters)) : 1;

  return BMS_SUCCESS;
}
