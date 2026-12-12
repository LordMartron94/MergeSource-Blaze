#include <nexus.h>

#include <blaze.h>

#include "../blaze_statistics.h"

/* Update tolerance and budget of the incomplete gamma and beta recurrences. */
#define B_INFERENCE_TOLERANCE  1.7763568394002505e-15
#define B_INFERENCE_ITERATIONS 100000U

/* Root tolerance and budget of the quantiles behind confidence intervals. */
#define B_INFERENCE_QUANTILE_TOLERANCE   1.0e-14
#define B_INFERENCE_QUANTILE_EVALUATIONS 200U

static int32 b_inference_value_compare(const void *left, const void *right, void *context) {
  real64 first  = *(const real64 *)left;
  real64 second = *(const real64 *)right;

  (void)context;

  return (int32)(first > second) - (int32)(first < second);
}

static boolean b_inference_are_finite(const real64 *values, size_t count) {
  size_t index;

  for (index = 0; index < count; index++) {
    if (!blaze_numerics_is_finitef64(values[index])) {
      return FALSE;
    }
  }

  return TRUE;
}

/* Mean and summed squared deviations, the second corrected for the rounding of the first. */
static void b_inference_spread(const real64 *values, size_t count, real64 *out_mean, real64 *out_squares) {
  real64 mean     = blaze_kernel_sumf64(values, count) / (real64)count;
  real64 squares  = 0;
  real64 leftover = 0;
  size_t index;

  for (index = 0; index < count; index++) {
    real64 away = values[index] - mean;

    squares += away * away;
    leftover += away;
  }

  *out_mean    = mean;
  *out_squares = squares - (leftover * leftover / (real64)count);
}

/* I_x(a, b), the tail every t and F p-value comes from. */
static BMathStatus b_inference_beta_tail(real64 first_shape, real64 second_shape, real64 value, real64 *out) {
  BSpecialFunctionResult result;
  real64                 upper;

  return blaze_numerics_beta_regularizedf64(first_shape, second_shape, value, B_INFERENCE_TOLERANCE, B_INFERENCE_ITERATIONS, out, &upper, &result);
}

static BMathStatus b_inference_t_finish(real64 statistic, real64 degrees, BInferenceTest *out) {
  real64      tail;
  BMathStatus status;

  if (!blaze_numerics_is_finitef64(statistic) || !(degrees > 0)) {
    return BMS_NONFINITE;
  }

  status = b_inference_beta_tail(0.5 * degrees, 0.5, degrees / (degrees + (statistic * statistic)), &tail);

  if (status != BMS_SUCCESS) {
    return status;
  }

  out->statistic           = statistic;
  out->degrees_of_freedom  = degrees;
  out->denominator_degrees = 0;
  out->p_value             = tail;

  return BMS_SUCCESS;
}

static BMathStatus b_inference_chi_square_finish(real64 statistic, real64 degrees, BInferenceTest *out) {
  BSpecialFunctionResult result;
  real64                 lower;
  real64                 upper;
  BMathStatus            status;

  if (!blaze_numerics_is_finitef64(statistic)) {
    return BMS_NONFINITE;
  }

  status =
      blaze_numerics_gamma_regularizedf64(0.5 * degrees, 0.5 * statistic, B_INFERENCE_TOLERANCE, B_INFERENCE_ITERATIONS, &lower, &upper, &result);

  if (status != BMS_SUCCESS) {
    return status;
  }

  out->statistic           = statistic;
  out->degrees_of_freedom  = degrees;
  out->denominator_degrees = 0;
  out->p_value             = upper;

  return BMS_SUCCESS;
}

BMathStatus blaze_inference_t_one_sample_test(const real64 *values, size_t count, real64 expected_mean, BInferenceTest *out) {
  real64 mean;
  real64 squares;

  NEXUS_PROGRAM_PRECONDITION(values != NULL && out != NULL, "%s", "t test arguments must not be NULL");

  if (count < 2U) {
    return BMS_INVALID_ARGUMENT;
  }

  b_inference_spread(values, count, &mean, &squares);

  if (!(squares > 0)) {
    return BMS_NONFINITE;
  }

  return b_inference_t_finish((mean - expected_mean) / blaze_numerics_sqrtf64(squares / (real64)(count - 1U) / (real64)count), (real64)(count - 1U),
                              out);
}

BMathStatus blaze_inference_t_two_sample_test(const real64 *first, size_t first_count, const real64 *second, size_t second_count,
                                              boolean equal_variances, BInferenceTest *out) {
  real64 first_mean;
  real64 second_mean;
  real64 first_squares;
  real64 second_squares;
  real64 error_square;
  real64 degrees;

  NEXUS_PROGRAM_PRECONDITION(first != NULL && second != NULL && out != NULL, "%s", "t test arguments must not be NULL");

  if (first_count < 2U || second_count < 2U) {
    return BMS_INVALID_ARGUMENT;
  }

  b_inference_spread(first, first_count, &first_mean, &first_squares);
  b_inference_spread(second, second_count, &second_mean, &second_squares);

  if (equal_variances) {
    real64 pooled;

    degrees      = (real64)first_count + (real64)second_count - 2;
    pooled       = (first_squares + second_squares) / degrees;
    error_square = pooled * ((1 / (real64)first_count) + (1 / (real64)second_count));
  } else {
    real64 first_share  = first_squares / (real64)(first_count - 1U) / (real64)first_count;
    real64 second_share = second_squares / (real64)(second_count - 1U) / (real64)second_count;

    error_square = first_share + second_share;
    degrees      = error_square * error_square /
              ((first_share * first_share / (real64)(first_count - 1U)) + (second_share * second_share / (real64)(second_count - 1U)));
  }

  if (!(error_square > 0)) {
    return BMS_NONFINITE;
  }

  return b_inference_t_finish((first_mean - second_mean) / blaze_numerics_sqrtf64(error_square), degrees, out);
}

BMathStatus blaze_inference_chi_square_fit_test(const real64 *observed, const real64 *expected, size_t categories, size_t fitted_parameters,
                                                BInferenceTest *out) {
  real64 statistic      = 0;
  real64 observed_total = 0;
  real64 expected_total = 0;
  size_t index;

  NEXUS_PROGRAM_PRECONDITION(observed != NULL && expected != NULL && out != NULL, "%s", "chi square arguments must not be NULL");

  if (categories < 2U || fitted_parameters >= categories - 1U) {
    return BMS_INVALID_ARGUMENT;
  }

  for (index = 0; index < categories; index++) {
    real64 away = observed[index] - expected[index];

    if (!(observed[index] >= 0) || !(expected[index] > 0)) {
      return BMS_INVALID_ARGUMENT;
    }

    statistic += away * away / expected[index];
    observed_total += observed[index];
    expected_total += expected[index];
  }

  if (!(blaze_numerics_fabsf64(observed_total - expected_total) <= 1.0e-8 * expected_total)) {
    return BMS_INVALID_ARGUMENT;
  }

  return b_inference_chi_square_finish(statistic, (real64)(categories - 1U - fitted_parameters), out);
}

BMathStatus blaze_inference_chi_square_independence_test(const BMatrixNdConstf64 *table, real64 *workspace, size_t workspace_count,
                                                         BInferenceTest *out) {
  real64 *row_totals;
  real64 *column_totals;
  real64  total     = 0;
  real64  statistic = 0;
  size_t  span;
  uint32  row;
  uint32  column;

  NEXUS_PROGRAM_PRECONDITION(table != NULL && workspace != NULL && out != NULL, "%s", "chi square arguments must not be NULL");

  if (table->rows < 2U || table->columns < 2U ||
      !blaze_matrixnd_layout_validate(table->elements, table->rows, table->columns, table->row_stride, table->capacity, NEXUS_SIZEOF(real64),
                                      &span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (workspace_count < (size_t)table->rows + table->columns) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  row_totals    = workspace;
  column_totals = workspace + table->rows;
  nexus_memory_bytes_clear(workspace, ((size_t)table->rows + table->columns) * NEXUS_SIZEOF(real64));

  for (row = 0; row < table->rows; row++) {
    for (column = 0; column < table->columns; column++) {
      real64 value = table->elements[((size_t)row * table->row_stride) + column];

      if (!(value >= 0) || !blaze_numerics_is_finitef64(value)) {
        return BMS_INVALID_ARGUMENT;
      }

      row_totals[row] += value;
      column_totals[column] += value;
      total += value;
    }
  }

  for (row = 0; row < table->rows; row++) {
    for (column = 0; column < table->columns; column++) {
      real64 expected = row_totals[row] * column_totals[column] / total;
      real64 away     = table->elements[((size_t)row * table->row_stride) + column] - expected;

      if (!(expected > 0)) {
        return BMS_INVALID_ARGUMENT;
      }

      statistic += away * away / expected;
    }
  }

  return b_inference_chi_square_finish(statistic, (real64)(table->rows - 1U) * (real64)(table->columns - 1U), out);
}

BMathStatus blaze_inference_anova_test(const real64 *values, const size_t *group_sizes, size_t group_count, BInferenceTest *out) {
  const real64 *group;
  real64        grand_mean;
  real64        grand_squares;
  real64        between = 0;
  real64        within  = 0;
  real64        between_degrees;
  real64        within_degrees;
  real64        statistic;
  real64        tail;
  size_t        total = 0;
  size_t        index;
  BMathStatus   status;

  NEXUS_PROGRAM_PRECONDITION(values != NULL && group_sizes != NULL && out != NULL, "%s", "variance analysis arguments must not be NULL");

  if (group_count < 2U) {
    return BMS_INVALID_ARGUMENT;
  }

  for (index = 0; index < group_count; index++) {
    if (group_sizes[index] == 0) {
      return BMS_INVALID_ARGUMENT;
    }

    total += group_sizes[index];
  }

  if (total <= group_count) {
    return BMS_INVALID_ARGUMENT;
  }

  b_inference_spread(values, total, &grand_mean, &grand_squares);

  for (index = 0, group = values; index < group_count; group += group_sizes[index], index++) {
    real64 mean;
    real64 squares;
    real64 away;

    b_inference_spread(group, group_sizes[index], &mean, &squares);
    away = mean - grand_mean;
    between += (real64)group_sizes[index] * away * away;
    within += squares;
  }

  if (!(within > 0)) {
    return BMS_NONFINITE;
  }

  between_degrees = (real64)(group_count - 1U);
  within_degrees  = (real64)(total - group_count);
  statistic       = (between / between_degrees) / (within / within_degrees);

  if (!blaze_numerics_is_finitef64(statistic)) {
    return BMS_NONFINITE;
  }

  status =
      b_inference_beta_tail(0.5 * within_degrees, 0.5 * between_degrees, within_degrees / (within_degrees + (between_degrees * statistic)), &tail);

  if (status != BMS_SUCCESS) {
    return status;
  }

  out->statistic           = statistic;
  out->degrees_of_freedom  = between_degrees;
  out->denominator_degrees = within_degrees;
  out->p_value             = tail;

  return BMS_SUCCESS;
}

BMathStatus blaze_inference_mann_whitney_test(const real64 *first, size_t first_count, const real64 *second, size_t second_count, real64 *workspace,
                                              size_t workspace_count, BInferenceTest *out) {
  NexusDataArray array;
  real64        *low;
  real64        *high;
  real64         total;
  real64         rank_sum = 0;
  real64         ties     = 0;
  real64         product;
  real64         statistic;
  real64         variance;
  real64         score;
  size_t         used_first  = 0;
  size_t         used_second = 0;

  NEXUS_PROGRAM_PRECONDITION(first != NULL && second != NULL && workspace != NULL && out != NULL, "%s", "rank test arguments must not be NULL");

  if (first_count == 0 || second_count == 0) {
    return BMS_INVALID_ARGUMENT;
  }

  if (workspace_count < first_count + second_count) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  if (!b_inference_are_finite(first, first_count) || !b_inference_are_finite(second, second_count)) {
    return BMS_NONFINITE;
  }

  low  = workspace;
  high = workspace + first_count;
  nexus_memory_bytes_copy(first, low, first_count * NEXUS_SIZEOF(real64));
  nexus_memory_bytes_copy(second, high, second_count * NEXUS_SIZEOF(real64));
  array = nexus_data_array_view_create(low, NEXUS_SIZEOF(real64), first_count);
  nexus_data_array_sort(&array, b_inference_value_compare, NULL);
  array = nexus_data_array_view_create(high, NEXUS_SIZEOF(real64), second_count);
  nexus_data_array_sort(&array, b_inference_value_compare, NULL);

  /* Walk both sorted samples one tied block at a time; a block shares the mean of its ranks. */
  while (used_first < first_count || used_second < second_count) {
    real64 value;
    size_t taken_first  = 0;
    size_t taken_second = 0;
    real64 block;

    if (used_second >= second_count || (used_first < first_count && low[used_first] <= high[used_second])) {
      value = low[used_first];
    } else {
      value = high[used_second];
    }

    while (used_first + taken_first < first_count && low[used_first + taken_first] == value) {
      taken_first++;
    }

    while (used_second + taken_second < second_count && high[used_second + taken_second] == value) {
      taken_second++;
    }

    block = (real64)(taken_first + taken_second);
    rank_sum += (real64)taken_first * ((real64)(used_first + used_second) + (0.5 * (block + 1)));
    ties += (block * block * block) - block;
    used_first += taken_first;
    used_second += taken_second;
  }

  total     = (real64)first_count + (real64)second_count;
  product   = (real64)first_count * (real64)second_count;
  statistic = rank_sum - (0.5 * (real64)first_count * ((real64)first_count + 1));
  variance  = product / 12 * ((total + 1) - (ties / (total * (total - 1))));

  if (!(variance > 0)) {
    return BMS_NONFINITE;
  }

  score = (blaze_numerics_fmaxf64(statistic, product - statistic) - (0.5 * product) - 0.5) / blaze_numerics_sqrtf64(variance);

  out->statistic           = statistic;
  out->degrees_of_freedom  = 0;
  out->denominator_degrees = 0;
  out->p_value             = blaze_numerics_fminf64(1, blaze_numerics_erfcf64(score * BLAZE_NUMERICS_SQRT_ONE_HALF_F64));

  return BMS_SUCCESS;
}

/* The point of a distribution below which the given probability lies. */
static BMathStatus b_inference_quantile(const BProbabilityDistributionDescriptor *descriptor, real64 probability, real64 *out) {
  BProbabilityDistribution *model;
  BCalculusResultf64        result;
  BMathStatus               status;

  status = blaze_probability_distribution_create(descriptor, &model);

  if (status != BMS_SUCCESS) {
    return status;
  }

  status = blaze_probability_distribution_quantile(model, probability, B_INFERENCE_QUANTILE_TOLERANCE, B_INFERENCE_QUANTILE_TOLERANCE,
                                                   B_INFERENCE_QUANTILE_EVALUATIONS, B_INFERENCE_ITERATIONS, &result);
  blaze_probability_distribution_destroy(model);

  if (status == BMS_SUCCESS) {
    *out = result.value;
  }

  return status;
}

BMathStatus blaze_inference_mean_interval_compute(const real64 *values, size_t count, real64 confidence, real64 *out_lower, real64 *out_upper) {
  BProbabilityDistributionDescriptor student;
  real64                             mean;
  real64                             squares;
  real64                             point;
  real64                             half;
  BMathStatus                        status;

  NEXUS_PROGRAM_PRECONDITION(values != NULL && out_lower != NULL && out_upper != NULL, "%s", "interval arguments must not be NULL");

  if (count < 2U || !(confidence > 0 && confidence < 1)) {
    return BMS_INVALID_ARGUMENT;
  }

  b_inference_spread(values, count, &mean, &squares);

  if (!blaze_numerics_is_finitef64(mean) || !blaze_numerics_is_finitef64(squares)) {
    return BMS_NONFINITE;
  }

  student.kind                                    = BPD_STUDENT_T;
  student.parameters.student_t.degrees_of_freedom = (real64)(count - 1U);
  student.parameters.student_t.location           = 0;
  student.parameters.student_t.scale              = 1;
  status                                          = b_inference_quantile(&student, 0.5 + (0.5 * confidence), &point);

  if (status != BMS_SUCCESS) {
    return status;
  }

  half       = point * blaze_numerics_sqrtf64(squares / (real64)(count - 1U) / (real64)count);
  *out_lower = mean - half;
  *out_upper = mean + half;

  return BMS_SUCCESS;
}

BMathStatus blaze_inference_proportion_interval_compute(uint64 successes, uint64 trials, real64 confidence, real64 *out_lower, real64 *out_upper) {
  BProbabilityDistributionDescriptor normal;
  real64                             point;
  real64                             share;
  real64                             size;
  real64                             inflation;
  real64                             center;
  real64                             half;
  BMathStatus                        status;

  NEXUS_PROGRAM_PRECONDITION(out_lower != NULL && out_upper != NULL, "%s", "interval outputs must not be NULL");

  if (trials == 0 || successes > trials || !(confidence > 0 && confidence < 1)) {
    return BMS_INVALID_ARGUMENT;
  }

  normal.kind                                 = BPD_NORMAL;
  normal.parameters.normal.mean               = 0;
  normal.parameters.normal.standard_deviation = 1;
  status                                      = b_inference_quantile(&normal, 0.5 + (0.5 * confidence), &point);

  if (status != BMS_SUCCESS) {
    return status;
  }

  size      = (real64)trials;
  share     = (real64)successes / size;
  inflation = 1 + (point * point / size);
  center    = (share + (point * point / (2 * size))) / inflation;
  half      = point * blaze_numerics_sqrtf64((share * (1 - share) / size) + (point * point / (4 * size * size))) / inflation;

  /* At the extremes the bound is exactly 0 or 1; rounding must not push it past. */
  *out_lower = successes == 0 ? 0 : center - half;
  *out_upper = successes == trials ? 1 : center + half;

  return BMS_SUCCESS;
}

BMathStatus blaze_inference_jackknife_estimate(const real64 *values, size_t count, BInferenceStatisticFunc statistic, void *user_data,
                                               real64 *workspace, size_t workspace_count, real64 *out_estimate, real64 *out_bias,
                                               real64 *out_standard_error) {
  real64 estimate;
  real64 mean    = 0;
  real64 squares = 0;
  size_t omitted;

  NEXUS_PROGRAM_PRECONDITION(values != NULL && statistic != NULL && workspace != NULL && out_estimate != NULL && out_bias != NULL &&
                                 out_standard_error != NULL,
                             "%s", "jackknife arguments must not be NULL");

  if (count < 2U) {
    return BMS_INVALID_ARGUMENT;
  }

  if (workspace_count < count - 1U) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  estimate = statistic(values, count, user_data);
  nexus_memory_bytes_copy(values + 1, workspace, (count - 1U) * NEXUS_SIZEOF(real64));

  for (omitted = 0; omitted < count; omitted++) {
    real64 partial = statistic(workspace, count - 1U, user_data);
    real64 away    = partial - mean;

    mean += away / (real64)(omitted + 1U);
    squares += away * (partial - mean);

    /* Leaving out the next value instead only changes one slot. */
    if (omitted < count - 1U) {
      workspace[omitted] = values[omitted];
    }
  }

  if (!blaze_numerics_is_finitef64(estimate) || !blaze_numerics_is_finitef64(mean) || !blaze_numerics_is_finitef64(squares)) {
    return BMS_NONFINITE;
  }

  *out_estimate       = estimate;
  *out_bias           = (real64)(count - 1U) * (mean - estimate);
  *out_standard_error = blaze_numerics_sqrtf64((real64)(count - 1U) / (real64)count * squares);

  return BMS_SUCCESS;
}

BMathStatus blaze_inference_bootstrap_resample(const real64 *values, size_t count, BInferenceStatisticFunc statistic, void *user_data, uint64 seed,
                                               size_t replicates, real64 *out_replicates, real64 *workspace, size_t workspace_count) {
  uint64 state = seed;
  uint64 rejected;
  size_t replicate;
  size_t index;

  NEXUS_PROGRAM_PRECONDITION(values != NULL && statistic != NULL && out_replicates != NULL && workspace != NULL, "%s",
                             "bootstrap arguments must not be NULL");

  if (count == 0 || replicates == 0) {
    return BMS_INVALID_ARGUMENT;
  }

  if (workspace_count < count) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  /* Words below 2^64 mod count are redrawn, so that every value is equally likely. */
  rejected = (0U - (uint64)count) % (uint64)count;

  for (replicate = 0; replicate < replicates; replicate++) {
    for (index = 0; index < count; index++) {
      uint64 word;

      do {
        word = nexus_random_splitmix64_next(&state);
      } while (word < rejected);

      workspace[index] = values[word % (uint64)count];
    }

    out_replicates[replicate] = statistic(workspace, count, user_data);

    if (!blaze_numerics_is_finitef64(out_replicates[replicate])) {
      return BMS_NONFINITE;
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_inference_kde_bandwidth_get(const real64 *values, size_t count, BInferenceBandwidth rule, real64 *workspace, size_t workspace_count,
                                              real64 *out) {
  static const real64 quartiles[2] = {0.25, 0.75};
  real64              bounds[2];
  real64              mean;
  real64              squares;
  real64              width;
  BMathStatus         status;

  NEXUS_PROGRAM_PRECONDITION(values != NULL && workspace != NULL && out != NULL, "%s", "bandwidth arguments must not be NULL");

  if (count < 2U || (rule != BIB_ROBUST && rule != BIB_NORMAL)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (workspace_count < count) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  status = blaze_statistics_quantilesf64(values, count, quartiles, 2U, bounds, 2U, workspace, workspace_count);

  if (status != BMS_SUCCESS) {
    return status;
  }

  b_inference_spread(values, count, &mean, &squares);
  width = blaze_numerics_sqrtf64(squares / (real64)(count - 1U));

  /* More than half the values equal leaves no interquartile range: then the deviation alone. */
  if (rule == BIB_ROBUST && bounds[1] > bounds[0]) {
    width = blaze_numerics_fminf64(width, (bounds[1] - bounds[0]) / 1.34);
  }

  width *= (rule == BIB_ROBUST ? 0.9 : 1.0592238410488122) * blaze_numerics_powf64((real64)count, -0.2);

  if (!(width > 0) || !blaze_numerics_is_finitef64(width)) {
    return BMS_NONFINITE;
  }

  *out = width;

  return BMS_SUCCESS;
}

BMathStatus blaze_inference_kde_evaluate(const real64 *values, size_t count, real64 bandwidth, const real64 *points, size_t point_count,
                                         real64 *out_density) {
  real64 inverse;
  real64 scale;
  size_t point;
  size_t index;

  NEXUS_PROGRAM_PRECONDITION(values != NULL && points != NULL && out_density != NULL, "%s", "density arguments must not be NULL");

  if (count == 0 || !(bandwidth > 0) || !blaze_numerics_is_finitef64(bandwidth)) {
    return BMS_INVALID_ARGUMENT;
  }

  inverse = 1 / bandwidth;
  scale   = inverse / ((real64)count * blaze_numerics_sqrtf64(BLAZE_NUMERICS_TAU_F64));

  for (point = 0; point < point_count; point++) {
    real64 total = 0;

    for (index = 0; index < count; index++) {
      real64 away = (points[point] - values[index]) * inverse;

      total += blaze_numerics_expf64(-0.5 * away * away);
    }

    out_density[point] = total * scale;
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_inference_distribution_fit(BProbabilityDistributionKind kind, const real64 *values, size_t count,
                                             BProbabilityDistributionDescriptor *out) {
  real64 total   = 0;
  real64 squares = 0;
  real64 mean    = 0;
  real64 smallest;
  real64 largest;
  size_t index;

  NEXUS_PROGRAM_PRECONDITION(values != NULL && out != NULL, "%s", "fit arguments must not be NULL");

  if (count == 0 || !b_inference_are_finite(values, count)) {
    return BMS_INVALID_ARGUMENT;
  }

  smallest = values[0];
  largest  = values[0];

  for (index = 0; index < count; index++) {
    real64  value   = values[index];
    boolean counted = (boolean)(value >= 0 && value == blaze_numerics_floorf64(value));

    if ((kind == BPD_LOGNORMAL && !(value > 0)) || (kind == BPD_EXPONENTIAL && value < 0) ||
        ((kind == BPD_POISSON || kind == BPD_GEOMETRIC) && !counted) || (kind == BPD_BERNOULLI && value != 0 && value != 1)) {
      return BMS_INVALID_ARGUMENT;
    }

    if (kind == BPD_LOGNORMAL) {
      value = blaze_numerics_logf64(value);
    }

    total += value;
    smallest = blaze_numerics_fminf64(smallest, value);
    largest  = blaze_numerics_fmaxf64(largest, value);
  }

  mean = total / (real64)count;

  if (kind == BPD_NORMAL || kind == BPD_LOGNORMAL) {
    for (index = 0; index < count; index++) {
      real64 away = (kind == BPD_LOGNORMAL ? blaze_numerics_logf64(values[index]) : values[index]) - mean;

      squares += away * away;
    }

    if (!(squares > 0)) {
      return BMS_INVALID_ARGUMENT;
    }
  }

  nexus_memory_bytes_clear(out, NEXUS_SIZEOF(*out));
  out->kind = kind;

  switch (kind) {
  case BPD_NORMAL:
    out->parameters.normal.mean               = mean;
    out->parameters.normal.standard_deviation = blaze_numerics_sqrtf64(squares / (real64)count);
    break;
  case BPD_LOGNORMAL:
    out->parameters.lognormal.mean_log               = mean;
    out->parameters.lognormal.standard_deviation_log = blaze_numerics_sqrtf64(squares / (real64)count);
    break;
  case BPD_EXPONENTIAL:
    if (!(mean > 0)) {
      return BMS_INVALID_ARGUMENT;
    }

    out->parameters.exponential.rate = 1 / mean;
    break;
  case BPD_UNIFORM:
    if (!(largest > smallest)) {
      return BMS_INVALID_ARGUMENT;
    }

    out->parameters.uniform.minimum = smallest;
    out->parameters.uniform.maximum = largest;
    break;
  case BPD_POISSON:
    out->parameters.poisson.rate = mean;
    break;
  case BPD_BERNOULLI:
    out->parameters.bernoulli.probability = mean;
    break;
  case BPD_GEOMETRIC:
    out->parameters.geometric.probability = 1 / (1 + mean);
    break;
  default:
    return BMS_INVALID_ARGUMENT;
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_inference_beta_posterior_compute(const BProbabilityDistributionDescriptor *prior, uint64 successes, uint64 trials,
                                                   BProbabilityDistributionDescriptor *out) {
  real64 alpha;
  real64 beta;

  NEXUS_PROGRAM_PRECONDITION(prior != NULL && out != NULL, "%s", "posterior arguments must not be NULL");

  if (prior->kind != BPD_BETA || successes > trials) {
    return BMS_INVALID_ARGUMENT;
  }

  alpha = prior->parameters.beta.alpha;
  beta  = prior->parameters.beta.beta;

  if (!(alpha > 0) || !(beta > 0)) {
    return BMS_INVALID_ARGUMENT;
  }

  *out                       = *prior;
  out->parameters.beta.alpha = alpha + (real64)successes;
  out->parameters.beta.beta  = beta + (real64)(trials - successes);

  return BMS_SUCCESS;
}

BMathStatus blaze_inference_gamma_posterior_compute(const BProbabilityDistributionDescriptor *prior, const real64 *counts, size_t count,
                                                    BProbabilityDistributionDescriptor *out) {
  real64 shape;
  real64 scale;
  size_t index;

  NEXUS_PROGRAM_PRECONDITION(prior != NULL && out != NULL && (count == 0 || counts != NULL), "%s", "posterior arguments must not be NULL");

  if (prior->kind != BPD_GAMMA) {
    return BMS_INVALID_ARGUMENT;
  }

  shape = prior->parameters.gamma.shape;
  scale = prior->parameters.gamma.scale;

  if (!(shape > 0) || !(scale > 0)) {
    return BMS_INVALID_ARGUMENT;
  }

  for (index = 0; index < count; index++) {
    if (!(counts[index] >= 0) || counts[index] != blaze_numerics_floorf64(counts[index]) || !blaze_numerics_is_finitef64(counts[index])) {
      return BMS_INVALID_ARGUMENT;
    }

    shape += counts[index];
  }

  *out                        = *prior;
  out->parameters.gamma.shape = shape;
  out->parameters.gamma.scale = scale / (1 + ((real64)count * scale));

  return BMS_SUCCESS;
}

BMathStatus blaze_inference_normal_posterior_compute(const BProbabilityDistributionDescriptor *prior, const real64 *values, size_t count,
                                                     real64 known_deviation, BProbabilityDistributionDescriptor *out) {
  real64 mean;
  real64 deviation;
  real64 prior_precision;
  real64 data_precision;
  real64 total = 0;
  size_t index;

  NEXUS_PROGRAM_PRECONDITION(prior != NULL && out != NULL && (count == 0 || values != NULL), "%s", "posterior arguments must not be NULL");

  if (prior->kind != BPD_NORMAL || !(known_deviation > 0)) {
    return BMS_INVALID_ARGUMENT;
  }

  mean      = prior->parameters.normal.mean;
  deviation = prior->parameters.normal.standard_deviation;

  if (!(deviation > 0) || !b_inference_are_finite(values, count)) {
    return BMS_INVALID_ARGUMENT;
  }

  for (index = 0; index < count; index++) {
    total += values[index];
  }

  prior_precision = 1 / (deviation * deviation);
  data_precision  = 1 / (known_deviation * known_deviation);

  *out                        = *prior;
  out->parameters.normal.mean = ((mean * prior_precision) + (total * data_precision)) / (prior_precision + ((real64)count * data_precision));
  out->parameters.normal.standard_deviation = blaze_numerics_sqrtf64(1 / (prior_precision + ((real64)count * data_precision)));

  return BMS_SUCCESS;
}
