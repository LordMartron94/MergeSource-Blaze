#include <nexus.h>

#include <blaze.h>

#include "../blaze_statistics.h"

#define CHECK(condition) NEXUS_PROGRAM_ASSERT_ALWAYS((condition), "%s", #condition)

static boolean b_test_near(real64 value, real64 expected) {
  return (boolean)(blaze_numerics_fabsf64(value - expected) <= 1.0e-12);
}

static void b_test_regression(void) {
  static const real64 targets[4]     = {3, -0.5, 2, 7};
  static const real64 predictions[4] = {2.5, 0, 2, 8};
  static const real64 level[4]       = {5, 5, 5, 5};
  static const real64 weights[4]     = {1, 0, 0, 1};
  BMetricsRegression  scores;

  CHECK(blaze_metrics_regression_compute(targets, predictions, NULL, 4U, &scores) == BMS_SUCCESS);
  CHECK(b_test_near(scores.mean_squared_error, 0.375) && b_test_near(scores.mean_absolute_error, 0.5) && scores.maximum_error == 1);
  CHECK(b_test_near(scores.r_squared, 1 - (1.5 / 29.1875)));
  CHECK(blaze_metrics_regression_compute(targets, predictions, weights, 4U, &scores) == BMS_SUCCESS);
  CHECK(b_test_near(scores.mean_squared_error, 0.625));
  CHECK(blaze_metrics_regression_compute(level, level, NULL, 4U, &scores) == BMS_SUCCESS && scores.r_squared == 1);
  /* Constant targets that are missed explain nothing. NOLINTNEXTLINE(readability-suspicious-call-argument) */
  CHECK(blaze_metrics_regression_compute(level, targets, NULL, 4U, &scores) == BMS_SUCCESS && scores.r_squared == 0);
  CHECK(blaze_metrics_regression_compute(targets, predictions, NULL, 0, &scores) == BMS_INVALID_ARGUMENT);
}

static void b_test_classification(void) {
  static const uint32    truth[6]     = {0, 1, 2, 0, 1, 2};
  static const uint32    predicted[6] = {0, 2, 1, 0, 0, 1};
  uint64                 confusion[9];
  BMetricsClass          per_class[3];
  BMetricsClassification scores;

  CHECK(blaze_metrics_confusion_compute(truth, predicted, 6U, 3U, confusion) == BMS_SUCCESS);
  CHECK(confusion[0] == 2 && confusion[3] == 1 && confusion[5] == 1 && confusion[7] == 2);
  CHECK(blaze_metrics_classification_compute(confusion, 3U, per_class, &scores) == BMS_SUCCESS);
  CHECK(b_test_near(scores.accuracy, 1.0 / 3) && b_test_near(per_class[0].precision, 2.0 / 3) && per_class[0].recall == 1);
  CHECK(per_class[1].support == 2 && per_class[2].f1 == 0);
  CHECK(blaze_metrics_confusion_compute(truth, predicted, 6U, 2U, confusion) == BMS_INVALID_ARGUMENT);
}

static void b_test_ranking(void) {
  static const real64 scores[4] = {0.1, 0.4, 0.35, 0.8};
  static const uint32 labels[4] = {0, 0, 1, 1};
  static const real64 tied[4]   = {1, 1, 1, 1};
  static const uint32 same[4]   = {1, 1, 1, 1};
  real64              workspace[12];
  BMetricsRanking     ranking;

  CHECK(blaze_metrics_ranking_compute(scores, labels, 4U, workspace, 12U, &ranking) == BMS_SUCCESS);
  CHECK(b_test_near(ranking.roc_auc, 0.75) && b_test_near(ranking.average_precision, 0.5 + (0.5 * 2.0 / 3)));
  CHECK(blaze_metrics_ranking_compute(tied, labels, 4U, workspace, 12U, &ranking) == BMS_SUCCESS);
  CHECK(ranking.roc_auc == 0.5 && ranking.average_precision == 0.5);
  CHECK(blaze_metrics_ranking_compute(scores, same, 4U, workspace, 12U, &ranking) == BMS_INVALID_ARGUMENT);
  CHECK(blaze_metrics_ranking_compute(scores, labels, 4U, workspace, 11U, &ranking) == BMS_WORKSPACE_TOO_SMALL);
}

static void b_test_probability_and_criteria(void) {
  static const real64 chances[4] = {0.9, 0.1, 0.2, 0.8};
  static const uint32 labels[2]  = {0, 1};
  BMatrixNdConstf64   view;
  BMetricsProbability scores;
  BMetricsCriteria    criteria;

  CHECK(blaze_matrixndf64_const_view_make(chances, 2U, 2U, 2U, 4U, &view) == BMS_SUCCESS);
  CHECK(blaze_metrics_probability_compute(&view, labels, &scores) == BMS_SUCCESS);
  CHECK(b_test_near(scores.log_loss, -0.5 * (blaze_numerics_logf64(0.9) + blaze_numerics_logf64(0.8))));
  CHECK(b_test_near(scores.brier, 0.5 * (0.02 + 0.08)));
  CHECK(blaze_metrics_criteria_compute(-10, 2U, 20U, &criteria) == BMS_SUCCESS);
  CHECK(criteria.aic == 24 && b_test_near(criteria.aicc, 24 + (12.0 / 17)));
  CHECK(b_test_near(criteria.bic, 20 + (2 * blaze_numerics_logf64(20))));
  CHECK(blaze_metrics_criteria_compute(-10, 5U, 6U, &criteria) == BMS_SUCCESS && criteria.aicc == BLAZE_NUMERICS_INFINITY_F64);
}

static void b_test_clusters(void) {
  static const uint32 truth[6]   = {0, 0, 0, 1, 1, 1};
  static const uint32 renamed[6] = {1, 1, 1, 0, 0, 0};
  static const uint32 merged[6]  = {0, 0, 0, 0, 0, 0};
  static const real64 points[6]  = {0, 1, 2, 10, 11, 12};
  real64              workspace[64];
  real64              silhouettes[6];
  real64              mean;
  BMatrixNdConstf64   view;
  BMetricsAgreement   agreement;
  BMetricsDispersion  dispersion;

  CHECK(blaze_metrics_agreement_compute(truth, renamed, 6U, 2U, 2U, workspace, 64U, &agreement) == BMS_SUCCESS);
  CHECK(agreement.adjusted_rand_index == 1 && b_test_near(agreement.v_measure, 1) && b_test_near(agreement.fowlkes_mallows, 1));
  CHECK(blaze_metrics_agreement_compute(truth, merged, 6U, 2U, 1U, workspace, 64U, &agreement) == BMS_SUCCESS);
  CHECK(agreement.adjusted_rand_index == 0 && agreement.homogeneity == 0 && agreement.completeness == 1);

  CHECK(blaze_matrixndf64_const_view_make(points, 6U, 1U, 1U, 6U, &view) == BMS_SUCCESS);
  CHECK(blaze_metrics_silhouette_compute(&view, truth, 2U, silhouettes, workspace, 14U, &mean) == BMS_SUCCESS);
  CHECK(b_test_near(silhouettes[0], 1 - (1.5 / 11)) && b_test_near(silhouettes[1], 1 - (1.0 / 10)) && mean > 0.86);
  CHECK(blaze_metrics_dispersion_compute(&view, truth, 2U, workspace, 7U, &dispersion) == BMS_SUCCESS);
  CHECK(b_test_near(dispersion.davies_bouldin, (4.0 / 3) / 10) && b_test_near(dispersion.calinski_harabasz, 150));
  CHECK(blaze_metrics_silhouette_compute(&view, merged, 2U, NULL, workspace, 14U, &mean) == BMS_INVALID_ARGUMENT);
}

int main(void) {
  b_test_regression();
  b_test_classification();
  b_test_ranking();
  b_test_probability_and_criteria();
  b_test_clusters();

  return 0;
}
