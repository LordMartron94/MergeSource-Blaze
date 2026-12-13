#include <nexus.h>

#include <blaze.h>

#include "../blaze_statistics.h"

/* Observations the bulk moment update reads at a time. */
#define B_STATISTICS_MOMENTS_BLOCK 256U

struct BStatisticsMoments {
  BStatisticsMomentsDescriptor state;
};

/* Shared by streaming updates and typed buffer means; commits atomically. */
static BMathStatus b_statistics_moments_append(BStatisticsMomentsDescriptor *state, real64 value) {
  real64 count;
  real64 previous_count;
  real64 delta;
  real64 step;
  real64 step_squared;
  real64 term;
  real64 mean;
  real64 second;
  real64 third;
  real64 fourth;
  if (!blaze_numerics_is_finitef64(value)) {
    return BMS_NONFINITE;
  }
  if (state->count == UINT64_MAX_VAL) {
    return BMS_LIMIT;
  }
  if (state->count == 0) {
    state->count   = 1U;
    state->mean    = value;
    state->minimum = value;
    state->maximum = value;
    return BMS_SUCCESS;
  }
  previous_count = (real64)state->count;
  count          = (real64)(state->count + 1U);
  delta          = value - state->mean;
  step           = delta / count;
  mean           = state->mean + step;
  if (!blaze_numerics_is_finitef64(delta)) {
    if (state->maximum_order > 1U) {
      return BMS_NONFINITE;
    }
    mean = blaze_numerics_fmaf64(previous_count / count, state->mean, value / count);
  }
  second = state->second;
  third  = state->third;
  fourth = state->fourth;
  if (state->maximum_order >= 2U) {
    term = delta * (step * previous_count);
    second += term;
    if (state->maximum_order >= 3U) {
      third += (term * (step * (count - 2))) - (3 * step * state->second);
    }
    if (state->maximum_order >= 4U) {
      step_squared = step * step;
      fourth += (term * (step_squared * ((count * count) - (3 * count) + 3))) + (6 * step_squared * state->second) - (4 * step * state->third);
    }
  }
  if (!blaze_numerics_is_finitef64(mean) || !blaze_numerics_is_finitef64(second) || !blaze_numerics_is_finitef64(third) ||
      !blaze_numerics_is_finitef64(fourth)) {
    return BMS_NONFINITE;
  }
  if (second < 0 || fourth < 0) {
    return BMS_ROUNDOFF;
  }
  state->count++;
  state->mean    = mean;
  state->second  = second;
  state->third   = third;
  state->fourth  = fourth;
  state->minimum = blaze_numerics_fminf64(state->minimum, value);
  state->maximum = blaze_numerics_fmaxf64(state->maximum, value);
  return BMS_SUCCESS;
}

BStatisticsMoments *blaze_statistics_moments_create(uint32 maximum_order) {
  BStatisticsMoments *moments;
  NEXUS_PROGRAM_PRECONDITION(maximum_order >= 1U && maximum_order <= 4U, "%s", "moment order must be between one and four");
  moments = (BStatisticsMoments *)nexus_memory_allocate(NEXUS_SIZEOF(*moments));
  nexus_memory_bytes_clear(moments, NEXUS_SIZEOF(*moments));
  moments->state.maximum_order = maximum_order;
  return moments;
}

void blaze_statistics_moments_destroy(BStatisticsMoments *moments) {
  NEXUS_PROGRAM_PRECONDITION(moments != NULL, "%s", "moment accumulator must not be NULL");
  nexus_memory_deallocate(moments);
}

void blaze_statistics_moments_reset(BStatisticsMoments *moments) {
  uint32 order;
  NEXUS_PROGRAM_PRECONDITION(moments != NULL, "%s", "moment accumulator must not be NULL");
  order = moments->state.maximum_order;
  nexus_memory_bytes_clear(&moments->state, NEXUS_SIZEOF(moments->state));
  moments->state.maximum_order = order;
}

void blaze_statistics_moments_state_get(const BStatisticsMoments *moments, BStatisticsMomentsDescriptor *out) {
  NEXUS_PROGRAM_PRECONDITION(moments != NULL && out != NULL, "%s", "moment descriptors must not be NULL");
  *out = moments->state;
}

BMathStatus blaze_statistics_moments_add(BStatisticsMoments *moments, real64 value) {
  NEXUS_PROGRAM_PRECONDITION(moments != NULL, "%s", "moment accumulator must not be NULL");
  return b_statistics_moments_append(&moments->state, value);
}

/*
A batch's mean from its sum, then its central sums a block at a time, corrected for what rounding left in
that mean; the batch is then merged, which commits it whole. A sum that is not finite goes one at a time,
which tells a bad value from an overflow.
*/
BMathStatus blaze_statistics_moments_add_many(BStatisticsMoments *moments, const real64 *values, size_t count) {
  BStatisticsMoments batch;
  real64             deviations[B_STATISTICS_MOMENTS_BLOCK];
  real64             squares[B_STATISTICS_MOMENTS_BLOCK];
  real64             sums[4] = {0, 0, 0, 0};
  real64             lowest[4];
  real64             highest[4];
  real64             mean;
  real64             error;
  size_t             start;
  uint32             order;
  uint32             lane;
  BMathStatus        status;

  NEXUS_PROGRAM_PRECONDITION(moments != NULL && (values != NULL || count == 0), "%s", "moment accumulator and values must not be NULL");

  if (count == 0) {
    return BMS_SUCCESS;
  }

  if (count > UINT64_MAX_VAL - moments->state.count) {
    return BMS_LIMIT;
  }

  order = moments->state.maximum_order;
  mean  = blaze_kernel_sumf64(values, count) / (real64)count;

  if (!blaze_numerics_is_finitef64(mean)) {
    batch = *moments;

    for (start = 0; start < count; start++) {
      status = b_statistics_moments_append(&batch.state, values[start]);

      if (status != BMS_SUCCESS) {
        return status;
      }
    }

    *moments = batch;
    return BMS_SUCCESS;
  }

  for (lane = 0; lane < 4U; lane++) {
    lowest[lane]  = values[0];
    highest[lane] = values[0];
  }

  error = 0;

  for (start = 0; start < count; start += B_STATISTICS_MOMENTS_BLOCK) {
    size_t        length = count - start < B_STATISTICS_MOMENTS_BLOCK ? count - start : B_STATISTICS_MOMENTS_BLOCK;
    const real64 *run    = values + start;
    size_t        index;

    for (index = 0; index < length; index++) {
      deviations[index] = run[index] - mean;
    }

    /* Four lanes, which the compiler turns into vector minima and maxima. */
    for (index = 0; index + 4U <= length; index += 4U) {
      for (lane = 0; lane < 4U; lane++) {
        lowest[lane]  = run[index + lane] < lowest[lane] ? run[index + lane] : lowest[lane];
        highest[lane] = run[index + lane] > highest[lane] ? run[index + lane] : highest[lane];
      }
    }

    for (; index < length; index++) {
      lowest[0]  = run[index] < lowest[0] ? run[index] : lowest[0];
      highest[0] = run[index] > highest[0] ? run[index] : highest[0];
    }

    error += blaze_kernel_sumf64(deviations, length);

    if (order >= 2U) {
      sums[1] += blaze_kernel_dotf64(deviations, deviations, length);
    }

    if (order >= 3U) {
      for (index = 0; index < length; index++) {
        squares[index] = deviations[index] * deviations[index];
      }

      sums[2] += blaze_kernel_dotf64(squares, deviations, length);

      if (order >= 4U) {
        sums[3] += blaze_kernel_dotf64(squares, squares, length);
      }
    }
  }

  error /= (real64)count;
  batch.state         = moments->state;
  batch.state.count   = count;
  batch.state.mean    = mean + error;
  batch.state.minimum = blaze_numerics_fminf64(blaze_numerics_fminf64(lowest[0], lowest[1]), blaze_numerics_fminf64(lowest[2], lowest[3]));
  batch.state.maximum = blaze_numerics_fmaxf64(blaze_numerics_fmaxf64(highest[0], highest[1]), blaze_numerics_fmaxf64(highest[2], highest[3]));
  batch.state.second  = 0;
  batch.state.third   = 0;
  batch.state.fourth  = 0;

  if (order >= 2U) {
    batch.state.second = blaze_numerics_fmaxf64(0, sums[1] - ((real64)count * error * error));
  }

  if (order >= 3U) {
    batch.state.third = sums[2] - (3 * error * sums[1]) + (2 * (real64)count * error * error * error);
  }

  if (order >= 4U) {
    batch.state.fourth = blaze_numerics_fmaxf64(0, sums[3] - (4 * error * sums[2]) + (6 * error * error * sums[1]) -
                                                       (3 * (real64)count * error * error * error * error));
  }

  if (!blaze_numerics_is_finitef64(batch.state.mean) || !blaze_numerics_is_finitef64(batch.state.second) ||
      !blaze_numerics_is_finitef64(batch.state.third) || !blaze_numerics_is_finitef64(batch.state.fourth)) {
    return BMS_NONFINITE;
  }

  return blaze_statistics_moments_merge(moments, &batch);
}

BMathStatus blaze_statistics_moments_merge(BStatisticsMoments *moments, const BStatisticsMoments *other) {
  BStatisticsMomentsDescriptor merged;
  real64                       count;
  real64                       first_weight;
  real64                       second_weight;
  real64                       mass;
  real64                       delta;
  real64                       inner;
  real64                       term;
  NEXUS_PROGRAM_PRECONDITION(moments != NULL && other != NULL, "%s", "moment accumulators must not be NULL");
  if (moments->state.maximum_order != other->state.maximum_order) {
    return BMS_INVALID_ARGUMENT;
  }
  if (other->state.count == 0) {
    return BMS_SUCCESS;
  }
  if (moments->state.count == 0) {
    moments->state = other->state;
    return BMS_SUCCESS;
  }
  if (other->state.count > UINT64_MAX_VAL - moments->state.count) {
    return BMS_LIMIT;
  }
  merged = moments->state;
  merged.count += other->state.count;
  count         = (real64)merged.count;
  first_weight  = (real64)moments->state.count / count;
  second_weight = (real64)other->state.count / count;
  mass          = (real64)moments->state.count * second_weight;
  delta         = other->state.mean - moments->state.mean;
  merged.mean   = blaze_numerics_fmaf64(delta, second_weight, moments->state.mean);
  if (!blaze_numerics_is_finitef64(delta)) {
    if (merged.maximum_order > 1U) {
      return BMS_NONFINITE;
    }
    merged.mean = blaze_numerics_fmaf64(first_weight, moments->state.mean, second_weight * other->state.mean);
  }
  if (merged.maximum_order >= 2U) {
    merged.second = moments->state.second + other->state.second + (delta * (delta * mass));
  }
  if (merged.maximum_order >= 3U) {
    inner        = (first_weight * other->state.second) - (second_weight * moments->state.second);
    term         = delta * (delta * (delta * (mass * (first_weight - second_weight))));
    merged.third = moments->state.third + other->state.third + term + (3 * delta * inner);
  }
  if (merged.maximum_order >= 4U) {
    inner         = (first_weight * first_weight * other->state.second) + (second_weight * second_weight * moments->state.second);
    term          = mass * ((first_weight * first_weight) - (first_weight * second_weight) + (second_weight * second_weight));
    term          = delta * (delta * (delta * (delta * term)));
    merged.fourth = moments->state.fourth + other->state.fourth + term + (6 * delta * (delta * inner)) +
                    (4 * delta * ((first_weight * other->state.third) - (second_weight * moments->state.third)));
  }
  if (!blaze_numerics_is_finitef64(merged.mean) || !blaze_numerics_is_finitef64(merged.second) || !blaze_numerics_is_finitef64(merged.third) ||
      !blaze_numerics_is_finitef64(merged.fourth)) {
    return BMS_NONFINITE;
  }
  if (merged.second < 0 || merged.fourth < 0) {
    return BMS_ROUNDOFF;
  }
  merged.minimum = blaze_numerics_fminf64(moments->state.minimum, other->state.minimum);
  merged.maximum = blaze_numerics_fmaxf64(moments->state.maximum, other->state.maximum);
  moments->state = merged;
  return BMS_SUCCESS;
}

BMathStatus blaze_statistics_moments_mean_get(const BStatisticsMoments *moments, real64 *out) {
  NEXUS_PROGRAM_PRECONDITION(moments != NULL && out != NULL, "%s", "moment mean storage must not be NULL");
  if (moments->state.count == 0) {
    return BMS_INVALID_ARGUMENT;
  }
  *out = moments->state.mean;
  return BMS_SUCCESS;
}

BMathStatus blaze_statistics_moments_variance_get(const BStatisticsMoments *moments, uint64 degrees_of_freedom, real64 *out) {
  real64 value;
  NEXUS_PROGRAM_PRECONDITION(moments != NULL && out != NULL, "%s", "moment variance storage must not be NULL");
  if (moments->state.maximum_order < 2U || moments->state.count <= degrees_of_freedom) {
    return BMS_INVALID_ARGUMENT;
  }
  value = moments->state.second / (real64)(moments->state.count - degrees_of_freedom);
  if (!blaze_numerics_is_finitef64(value)) {
    return BMS_NONFINITE;
  }
  if (value < 0) {
    return BMS_ROUNDOFF;
  }
  *out = value;
  return BMS_SUCCESS;
}

BMathStatus blaze_statistics_moments_standard_deviation_get(const BStatisticsMoments *moments, uint64 degrees_of_freedom, real64 *out) {
  BMathStatus status;
  real64      variance;
  NEXUS_PROGRAM_PRECONDITION(moments != NULL && out != NULL, "%s", "moment deviation storage must not be NULL");
  status = blaze_statistics_moments_variance_get(moments, degrees_of_freedom, &variance);
  if (status != BMS_SUCCESS) {
    return status;
  }
  *out = blaze_numerics_sqrtf64(variance);
  return BMS_SUCCESS;
}

BMathStatus blaze_statistics_moments_skewness_get(const BStatisticsMoments *moments, boolean bias_corrected, real64 *out) {
  real64 count;
  real64 value;
  NEXUS_PROGRAM_PRECONDITION(moments != NULL && out != NULL, "%s", "moment skewness storage must not be NULL");
  if (moments->state.maximum_order < 3U || moments->state.count == 0 || moments->state.second <= 0 || (bias_corrected && moments->state.count < 3U)) {
    return BMS_INVALID_ARGUMENT;
  }
  count = (real64)moments->state.count;
  value = ((moments->state.third / moments->state.second) / blaze_numerics_sqrtf64(moments->state.second)) * blaze_numerics_sqrtf64(count);
  if (bias_corrected) {
    value *= blaze_numerics_sqrtf64(count * (count - 1)) / (count - 2);
  }
  if (!blaze_numerics_is_finitef64(value)) {
    return BMS_NONFINITE;
  }
  *out = value;
  return BMS_SUCCESS;
}

BMathStatus blaze_statistics_moments_kurtosis_get(const BStatisticsMoments *moments, boolean bias_corrected, boolean excess, real64 *out) {
  real64 count;
  real64 value;
  NEXUS_PROGRAM_PRECONDITION(moments != NULL && out != NULL, "%s", "moment kurtosis storage must not be NULL");
  if (moments->state.maximum_order < 4U || moments->state.count == 0 || moments->state.second <= 0 || (bias_corrected && moments->state.count < 4U)) {
    return BMS_INVALID_ARGUMENT;
  }
  if (moments->state.fourth == 0) {
    return BMS_ROUNDOFF;
  }
  count = (real64)moments->state.count;
  value = blaze_numerics_fmaf64(count, (moments->state.fourth / moments->state.second) / moments->state.second, -3);
  if (bias_corrected) {
    value = ((count - 1) / ((count - 2) * (count - 3))) * (((count + 1) * value) + 6);
  }
  if (!excess) {
    value += 3;
  }
  if (!blaze_numerics_is_finitef64(value)) {
    return BMS_NONFINITE;
  }
  *out = value;
  return BMS_SUCCESS;
}

BMathStatus blaze_statistics_covariance_workspace_count_get(uint32 dimension, size_t *out_count) {
  size_t first;
  size_t second;
  size_t packed;
  NEXUS_PROGRAM_PRECONDITION(out_count != NULL, "%s", "covariance workspace count must not be NULL");
  if (dimension == 0 || ((uint64)dimension + 1U) > (uint64)((size_t)-1)) {
    return BMS_INVALID_ARGUMENT;
  }
  first  = dimension;
  second = (size_t)dimension + 1U;
  if (first % 2U == 0) {
    first /= 2U;
  } else {
    second /= 2U;
  }
  if (first > (size_t)-1 / second) {
    return BMS_INVALID_ARGUMENT;
  }
  packed = first * second;
  if ((size_t)dimension > ((size_t)-1 - packed) / 2U) {
    return BMS_INVALID_ARGUMENT;
  }
  *out_count = packed + ((size_t)dimension * 2U);
  return BMS_SUCCESS;
}

static int32 b_statistics_scalar_compare(const void *left, const void *right, void *context) {
  real64 first;
  real64 second;
  (void)context;
  first  = *(const real64 *)left;
  second = *(const real64 *)right;
  if (first < second) {
    return -1;
  }
  return first > second ? 1 : 0;
}

/* Columns of one covariance run, few enough to keep centred values on the stack. */
#define B_STATISTICS_CHUNK 128U
/* Up to this many quantiles are selected one by one; beyond it, sorting once is cheaper. */
#define B_STATISTICS_SELECTIONS 16U
/* Runs this short are sorted outright. */
#define B_STATISTICS_SHORT_RUN 16U

static void b_statistics_sort(real64 *values, size_t count) {
  NexusDataArray array = nexus_data_array_view_create(values, NEXUS_SIZEOF(real64), count);

  nexus_data_array_sort(&array, b_statistics_scalar_compare, NULL);
}

static void b_statistics_swap(real64 *values, size_t first, size_t second) {
  real64 value = values[first];

  values[first]  = values[second];
  values[second] = value;
}

static real64 b_statistics_median_of_three(real64 first, real64 second, real64 third) {
  if (first < second) {
    return second < third ? second : blaze_numerics_fmaxf64(first, third);
  }
  return first < third ? first : blaze_numerics_fmaxf64(second, third);
}

/*
Rearranges values[low, high) so that values[rank] is what sorting would put there,
with nothing larger before it and nothing smaller after. Splitting three ways keeps
a run of equal values from costing a pass each, and after twice the expected number
of passes what is left is sorted instead.
*/
static void b_statistics_select(real64 *values, size_t low, size_t high, size_t rank) {
  uint32 budget = 0;
  size_t length;

  for (length = high - low; length > 1U; length /= 2U) {
    budget += 2U;
  }

  while (high - low > B_STATISTICS_SHORT_RUN && budget > 0U) {
    size_t step   = (high - low) / 8U;
    size_t middle = low + ((high - low) / 2U);
    real64 pivot =
        b_statistics_median_of_three(b_statistics_median_of_three(values[low], values[low + step], values[low + (2U * step)]),
                                     b_statistics_median_of_three(values[middle - step], values[middle], values[middle + step]),
                                     b_statistics_median_of_three(values[high - 1U - (2U * step)], values[high - 1U - step], values[high - 1U]));
    size_t below = low;
    size_t index = low;
    size_t above = high;

    while (index < above) {
      real64 value = values[index];

      if (value < pivot) {
        values[index] = values[below];
        values[below] = value;
        below++;
        index++;
      } else if (value > pivot) {
        above--;
        values[index] = values[above];
        values[above] = value;
      } else {
        index++;
      }
    }

    if (rank < below) {
      high = below;
    } else if (rank >= above) {
      low = above;
    } else {
      return;
    }
    budget--;
  }

  b_statistics_sort(values + low, high - low);
}

/* Puts the value of one rank in its place, searching only between the places already settled. */
static void b_statistics_place(real64 *values, size_t count, size_t rank, size_t *placed, uint32 *placed_count) {
  size_t low  = 0;
  size_t high = count;
  size_t best;
  size_t index;
  uint32 entry;

  for (entry = 0; entry < *placed_count; entry++) {
    if (placed[entry] == rank) {
      return;
    }
    if (placed[entry] < rank && placed[entry] >= low) {
      low = placed[entry] + 1U;
    }
    if (placed[entry] > rank && placed[entry] < high) {
      high = placed[entry];
    }
  }

  if (rank == low) {
    /* The neighbour of a settled place is the smallest of what follows it. */
    best = low;
    for (index = low + 1U; index < high; index++) {
      if (values[index] < values[best]) {
        best = index;
      }
    }
    b_statistics_swap(values, low, best);
  } else {
    b_statistics_select(values, low, high, rank);
  }

  placed[*placed_count] = rank;
  (*placed_count)++;
}

BMathStatus blaze_statistics_meanf32(const real32 *values, size_t count, real64 *out) {
  BStatisticsMomentsDescriptor state;
  BMathStatus                  status;
  size_t                       span;
  size_t                       index;
  NEXUS_PROGRAM_PRECONDITION(values != NULL && out != NULL, "%s", "mean storage must not be NULL");
  if (count == 0 || !nexus_memory_span_validate(values, count, NEXUS_SIZEOF(real32), &span)) {
    return BMS_INVALID_ARGUMENT;
  }
  if (nexus_memory_ranges_overlap(values, span, out, NEXUS_SIZEOF(*out))) {
    return BMS_OVERLAP;
  }
  nexus_memory_bytes_clear(&state, NEXUS_SIZEOF(state));
  state.maximum_order = 1U;
  for (index = 0; index < count; index++) {
    status = b_statistics_moments_append(&state, values[index]);
    if (status != BMS_SUCCESS) {
      return status;
    }
  }
  *out = state.mean;
  return BMS_SUCCESS;
}

/* Shared typed preparation: finite input is copied into real64 sorting scratch. */
static BMathStatus b_statistics_order_preparef32(const real32 *values, size_t count, real64 *workspace, size_t workspace_count, size_t *input_span,
                                                 size_t *work_span) {
  size_t index;
  if (count == 0 || !nexus_memory_span_validate(values, count, NEXUS_SIZEOF(real32), input_span) ||
      !nexus_memory_span_validate(workspace, count, NEXUS_SIZEOF(real64), work_span)) {
    return BMS_INVALID_ARGUMENT;
  }
  if (workspace_count < count) {
    return BMS_WORKSPACE_TOO_SMALL;
  }
  if (nexus_memory_ranges_overlap(values, *input_span, workspace, *work_span)) {
    return BMS_OVERLAP;
  }
  for (index = 0; index < count; index++) {
    if (!blaze_numerics_is_finitef64(values[index])) {
      return BMS_NONFINITE;
    }
  }
  for (index = 0; index < count; index++) {
    workspace[index] = values[index];
  }
  return BMS_SUCCESS;
}

BMathStatus blaze_statistics_quantilesf32(const real32 *values, size_t count, const real64 *quantiles, size_t quantile_count, real64 *out,
                                          size_t out_capacity, real64 *workspace, size_t workspace_count) {
  BMathStatus status;
  size_t      input_span;
  size_t      work_span;
  size_t      query_span;
  size_t      index;
  size_t      lower;
  real64      position;
  real64      fraction;
  size_t      placed[2U * B_STATISTICS_SELECTIONS];
  uint32      placed_count = 0;
  NEXUS_PROGRAM_PRECONDITION(values != NULL && quantiles != NULL && out != NULL && workspace != NULL, "%s", "quantile storage must not be NULL");
  if (count == 0 || (real64)count > 1 / REAL64_EPSILON || quantile_count == 0 ||
      !nexus_memory_span_validate(values, count, NEXUS_SIZEOF(real32), &input_span) ||
      !nexus_memory_span_validate(workspace, count, NEXUS_SIZEOF(real64), &work_span) ||
      !nexus_memory_span_validate(quantiles, quantile_count, NEXUS_SIZEOF(real64), &query_span)) {
    return BMS_INVALID_ARGUMENT;
  }
  if (out_capacity < quantile_count || workspace_count < count) {
    return BMS_WORKSPACE_TOO_SMALL;
  }
  if (!nexus_memory_span_validate(out, quantile_count, NEXUS_SIZEOF(real64), &query_span)) {
    return BMS_INVALID_ARGUMENT;
  }
  if (nexus_memory_ranges_overlap(out, query_span, values, input_span) || nexus_memory_ranges_overlap(out, query_span, quantiles, query_span) ||
      nexus_memory_ranges_overlap(out, query_span, workspace, work_span) ||
      nexus_memory_ranges_overlap(workspace, work_span, quantiles, query_span)) {
    return BMS_OVERLAP;
  }
  for (index = 0; index < quantile_count; index++) {
    if (!blaze_numerics_is_finitef64(quantiles[index]) || quantiles[index] < 0 || quantiles[index] > 1) {
      return BMS_INVALID_ARGUMENT;
    }
  }
  status = b_statistics_order_preparef32(values, count, workspace, workspace_count, &input_span, &work_span);
  if (status != BMS_SUCCESS) {
    return status;
  }
  if (quantile_count > B_STATISTICS_SELECTIONS) {
    b_statistics_sort(workspace, count);
  }
  for (index = 0; index < quantile_count; index++) {
    boolean between;

    position = (real64)(count - 1U) * quantiles[index];
    lower    = (size_t)position;
    fraction = position - (real64)lower;
    between  = (boolean)(lower != count - 1U && fraction != 0);
    if (quantile_count <= B_STATISTICS_SELECTIONS) {
      b_statistics_place(workspace, count, lower, placed, &placed_count);
      if (between) {
        b_statistics_place(workspace, count, lower + 1U, placed, &placed_count);
      }
    }
    out[index] = between ? blaze_numerics_lerpf64(workspace[lower], workspace[lower + 1U], fraction) : workspace[lower];
  }
  return BMS_SUCCESS;
}

BMathStatus blaze_statistics_medianf32(const real32 *values, size_t count, real64 *out, real64 *workspace, size_t workspace_count) {
  real64 quantile;
  quantile = 0.5;
  return blaze_statistics_quantilesf32(values, count, &quantile, 1U, out, 1U, workspace, workspace_count);
}

BMathStatus blaze_statistics_modef32(const real32 *values, size_t count, real64 *out_value, uint64 *out_frequency, real64 *workspace,
                                     size_t workspace_count) {
  BMathStatus status;
  size_t      input_span;
  size_t      work_span;
  size_t      index;
  size_t      run;
  size_t      best;
  real64      value;
  NEXUS_PROGRAM_PRECONDITION(values != NULL && out_value != NULL && out_frequency != NULL && workspace != NULL, "%s",
                             "mode storage must not be NULL");
  if (count == 0 || !nexus_memory_span_validate(values, count, NEXUS_SIZEOF(real32), &input_span) ||
      !nexus_memory_span_validate(workspace, count, NEXUS_SIZEOF(real64), &work_span)) {
    return BMS_INVALID_ARGUMENT;
  }
  if (workspace_count < count) {
    return BMS_WORKSPACE_TOO_SMALL;
  }
  if (nexus_memory_ranges_overlap(out_value, NEXUS_SIZEOF(*out_value), out_frequency, NEXUS_SIZEOF(*out_frequency)) ||
      nexus_memory_ranges_overlap(out_value, NEXUS_SIZEOF(*out_value), values, input_span) ||
      nexus_memory_ranges_overlap(out_frequency, NEXUS_SIZEOF(*out_frequency), values, input_span) ||
      nexus_memory_ranges_overlap(out_value, NEXUS_SIZEOF(*out_value), workspace, work_span) ||
      nexus_memory_ranges_overlap(out_frequency, NEXUS_SIZEOF(*out_frequency), workspace, work_span)) {
    return BMS_OVERLAP;
  }
  status = b_statistics_order_preparef32(values, count, workspace, workspace_count, &input_span, &work_span);
  if (status != BMS_SUCCESS) {
    return status;
  }
  b_statistics_sort(workspace, count);
  best  = 1U;
  run   = 1U;
  value = workspace[0];
  for (index = 1U; index < count; index++) {
    run = workspace[index] == workspace[index - 1U] ? run + 1U : 1U;
    if (run > best) {
      best  = run;
      value = workspace[index];
    }
  }
  *out_value     = value;
  *out_frequency = (uint64)best;
  return BMS_SUCCESS;
}

BMathStatus blaze_statistics_covariancef32(const BMatrixNdConstf32 *observations, uint64 degrees_of_freedom, boolean correlation, BMatrixNdf64 *out,
                                           real64 *out_mean, size_t mean_capacity, real64 *workspace, size_t workspace_count) {
  BMathStatus status;
  size_t      input_span;
  size_t      output_span;
  size_t      mean_span;
  size_t      work_span;
  size_t      needed;
  size_t      packed;
  size_t      offset;
  uint32      row;
  uint32      first;
  uint32      second;
  uint32      dimension;
  real64     *means;
  real64     *delta;
  real64      count;
  real64      value;
  NEXUS_PROGRAM_PRECONDITION(observations != NULL && out != NULL && out_mean != NULL && workspace != NULL, "%s",
                             "covariance descriptors and storage must not be NULL");
  dimension = observations->columns;
  status    = blaze_statistics_covariance_workspace_count_get(dimension, &needed);
  if (status != BMS_SUCCESS) {
    return status;
  }
  if (out->rows != dimension || out->columns != dimension) {
    return BMS_SHAPE_MISMATCH;
  }
  if ((uint64)observations->rows <= degrees_of_freedom) {
    return BMS_INVALID_ARGUMENT;
  }
  if (workspace_count < needed || mean_capacity < dimension) {
    return BMS_WORKSPACE_TOO_SMALL;
  }
  if (!blaze_matrixnd_layout_validate(observations->elements, observations->rows, dimension, observations->row_stride, observations->capacity,
                                      NEXUS_SIZEOF(real32), &input_span) ||
      !blaze_matrixnd_layout_validate(out->elements, dimension, dimension, out->row_stride, out->capacity, NEXUS_SIZEOF(real64), &output_span) ||
      !nexus_memory_span_validate(out_mean, dimension, NEXUS_SIZEOF(real64), &mean_span) ||
      !nexus_memory_span_validate(workspace, needed, NEXUS_SIZEOF(real64), &work_span)) {
    return BMS_INVALID_ARGUMENT;
  }
  if (nexus_memory_ranges_overlap(out->elements, output_span, observations->elements, input_span) ||
      nexus_memory_ranges_overlap(out_mean, mean_span, observations->elements, input_span) ||
      nexus_memory_ranges_overlap(workspace, work_span, observations->elements, input_span) ||
      nexus_memory_ranges_overlap(out->elements, output_span, out_mean, mean_span) ||
      nexus_memory_ranges_overlap(workspace, work_span, out->elements, output_span) ||
      nexus_memory_ranges_overlap(workspace, work_span, out_mean, mean_span)) {
    return BMS_OVERLAP;
  }
  for (row = 0; row < observations->rows; row++) {
    for (first = 0; first < dimension; first++) {
      if (!blaze_numerics_is_finitef64(observations->elements[((size_t)row * observations->row_stride) + first])) {
        return BMS_NONFINITE;
      }
    }
  }
  packed = needed - ((size_t)dimension * 2U);
  means  = workspace + packed;
  delta  = means + dimension;
  for (offset = 0; offset < needed; offset++) {
    workspace[offset] = 0;
  }
  for (row = 0; row < observations->rows; row++) {
    const real32 *line = observations->elements + ((size_t)row * observations->row_stride);
    real64        centred[B_STATISTICS_CHUNK];
    uint32        begin;
    uint32        width;

    count = (real64)row + 1;
    for (first = 0; first < dimension; first++) {
      delta[first] = (real64)line[first] - means[first];
      means[first] += delta[first] / count;
    }
    /* A chunk of columns at a time, each row of the triangle takes its products in one fused run. */
    for (begin = 0; begin < dimension; begin += width) {
      width = dimension - begin < B_STATISTICS_CHUNK ? dimension - begin : B_STATISTICS_CHUNK;
      for (second = 0; second < width; second++) {
        centred[second] = (real64)line[begin + second] - means[begin + second];
      }
      offset = ((size_t)begin * ((size_t)begin + 1U)) / 2U;
      for (first = begin; first < dimension; first++) {
        blaze_kernel_add_scaled_fusedf64(delta[first], centred, workspace + offset + begin, first - begin < width ? first - begin + 1U : width);
        offset += (size_t)first + 1U;
      }
    }
  }
  /* An overflow along the way leaves its trace in the sums or the means. */
  for (offset = 0; offset < packed; offset++) {
    if (!blaze_numerics_is_finitef64(workspace[offset])) {
      return BMS_NONFINITE;
    }
  }
  for (first = 0; first < dimension; first++) {
    if (!blaze_numerics_is_finitef64(means[first])) {
      return BMS_NONFINITE;
    }
  }
  offset = 0;
  for (first = 0; first < dimension; first++) {
    value = workspace[offset + first];
    if (value < 0) {
      return BMS_ROUNDOFF;
    }
    if (correlation && value == 0) {
      return BMS_INVALID_ARGUMENT;
    }
    delta[first] = blaze_numerics_sqrtf64(value);
    offset += (size_t)first + 1U;
  }
  offset = 0;
  count  = (real64)((uint64)observations->rows - degrees_of_freedom);
  for (first = 0; first < dimension; first++) {
    for (second = 0; second <= first; second++) {
      value = correlation ? (workspace[offset + second] / delta[first]) / delta[second] : workspace[offset + second] / count;
      if (!blaze_numerics_is_finitef64(value)) {
        return BMS_NONFINITE;
      }
      if (correlation) {
        value = first == second ? 1 : blaze_numerics_clampf64(value, -1, 1);
      }
      workspace[offset + second] = value;
    }
    offset += (size_t)first + 1U;
  }
  offset = 0;
  for (first = 0; first < dimension; first++) {
    out_mean[first] = means[first];
    for (second = 0; second <= first; second++) {
      value                                                     = workspace[offset + second];
      out->elements[((size_t)first * out->row_stride) + second] = value;
      out->elements[((size_t)second * out->row_stride) + first] = value;
    }
    offset += (size_t)first + 1U;
  }
  return BMS_SUCCESS;
}

BMathStatus blaze_statistics_meanf64(const real64 *values, size_t count, real64 *out) {
  BStatisticsMomentsDescriptor state;
  BMathStatus                  status;
  size_t                       span;
  size_t                       index;
  NEXUS_PROGRAM_PRECONDITION(values != NULL && out != NULL, "%s", "mean storage must not be NULL");
  if (count == 0 || !nexus_memory_span_validate(values, count, NEXUS_SIZEOF(real64), &span)) {
    return BMS_INVALID_ARGUMENT;
  }
  if (nexus_memory_ranges_overlap(values, span, out, NEXUS_SIZEOF(*out))) {
    return BMS_OVERLAP;
  }
  nexus_memory_bytes_clear(&state, NEXUS_SIZEOF(state));
  state.maximum_order = 1U;
  for (index = 0; index < count; index++) {
    status = b_statistics_moments_append(&state, values[index]);
    if (status != BMS_SUCCESS) {
      return status;
    }
  }
  *out = state.mean;
  return BMS_SUCCESS;
}

/* Shared typed preparation: finite input is copied into real64 sorting scratch. */
static BMathStatus b_statistics_order_preparef64(const real64 *values, size_t count, real64 *workspace, size_t workspace_count, size_t *input_span,
                                                 size_t *work_span) {
  size_t index;
  if (count == 0 || !nexus_memory_span_validate(values, count, NEXUS_SIZEOF(real64), input_span) ||
      !nexus_memory_span_validate(workspace, count, NEXUS_SIZEOF(real64), work_span)) {
    return BMS_INVALID_ARGUMENT;
  }
  if (workspace_count < count) {
    return BMS_WORKSPACE_TOO_SMALL;
  }
  if (nexus_memory_ranges_overlap(values, *input_span, workspace, *work_span)) {
    return BMS_OVERLAP;
  }
  for (index = 0; index < count; index++) {
    if (!blaze_numerics_is_finitef64(values[index])) {
      return BMS_NONFINITE;
    }
  }
  for (index = 0; index < count; index++) {
    workspace[index] = values[index];
  }
  return BMS_SUCCESS;
}

BMathStatus blaze_statistics_quantilesf64(const real64 *values, size_t count, const real64 *quantiles, size_t quantile_count, real64 *out,
                                          size_t out_capacity, real64 *workspace, size_t workspace_count) {
  BMathStatus status;
  size_t      input_span;
  size_t      work_span;
  size_t      query_span;
  size_t      index;
  size_t      lower;
  real64      position;
  real64      fraction;
  size_t      placed[2U * B_STATISTICS_SELECTIONS];
  uint32      placed_count = 0;
  NEXUS_PROGRAM_PRECONDITION(values != NULL && quantiles != NULL && out != NULL && workspace != NULL, "%s", "quantile storage must not be NULL");
  if (count == 0 || (real64)count > 1 / REAL64_EPSILON || quantile_count == 0 ||
      !nexus_memory_span_validate(values, count, NEXUS_SIZEOF(real64), &input_span) ||
      !nexus_memory_span_validate(workspace, count, NEXUS_SIZEOF(real64), &work_span) ||
      !nexus_memory_span_validate(quantiles, quantile_count, NEXUS_SIZEOF(real64), &query_span)) {
    return BMS_INVALID_ARGUMENT;
  }
  if (out_capacity < quantile_count || workspace_count < count) {
    return BMS_WORKSPACE_TOO_SMALL;
  }
  if (!nexus_memory_span_validate(out, quantile_count, NEXUS_SIZEOF(real64), &query_span)) {
    return BMS_INVALID_ARGUMENT;
  }
  if (nexus_memory_ranges_overlap(out, query_span, values, input_span) || nexus_memory_ranges_overlap(out, query_span, quantiles, query_span) ||
      nexus_memory_ranges_overlap(out, query_span, workspace, work_span) ||
      nexus_memory_ranges_overlap(workspace, work_span, quantiles, query_span)) {
    return BMS_OVERLAP;
  }
  for (index = 0; index < quantile_count; index++) {
    if (!blaze_numerics_is_finitef64(quantiles[index]) || quantiles[index] < 0 || quantiles[index] > 1) {
      return BMS_INVALID_ARGUMENT;
    }
  }
  status = b_statistics_order_preparef64(values, count, workspace, workspace_count, &input_span, &work_span);
  if (status != BMS_SUCCESS) {
    return status;
  }
  if (quantile_count > B_STATISTICS_SELECTIONS) {
    b_statistics_sort(workspace, count);
  }
  for (index = 0; index < quantile_count; index++) {
    boolean between;

    position = (real64)(count - 1U) * quantiles[index];
    lower    = (size_t)position;
    fraction = position - (real64)lower;
    between  = (boolean)(lower != count - 1U && fraction != 0);
    if (quantile_count <= B_STATISTICS_SELECTIONS) {
      b_statistics_place(workspace, count, lower, placed, &placed_count);
      if (between) {
        b_statistics_place(workspace, count, lower + 1U, placed, &placed_count);
      }
    }
    out[index] = between ? blaze_numerics_lerpf64(workspace[lower], workspace[lower + 1U], fraction) : workspace[lower];
  }
  return BMS_SUCCESS;
}

BMathStatus blaze_statistics_medianf64(const real64 *values, size_t count, real64 *out, real64 *workspace, size_t workspace_count) {
  real64 quantile;
  quantile = 0.5;
  return blaze_statistics_quantilesf64(values, count, &quantile, 1U, out, 1U, workspace, workspace_count);
}

BMathStatus blaze_statistics_modef64(const real64 *values, size_t count, real64 *out_value, uint64 *out_frequency, real64 *workspace,
                                     size_t workspace_count) {
  BMathStatus status;
  size_t      input_span;
  size_t      work_span;
  size_t      index;
  size_t      run;
  size_t      best;
  real64      value;
  NEXUS_PROGRAM_PRECONDITION(values != NULL && out_value != NULL && out_frequency != NULL && workspace != NULL, "%s",
                             "mode storage must not be NULL");
  if (count == 0 || !nexus_memory_span_validate(values, count, NEXUS_SIZEOF(real64), &input_span) ||
      !nexus_memory_span_validate(workspace, count, NEXUS_SIZEOF(real64), &work_span)) {
    return BMS_INVALID_ARGUMENT;
  }
  if (workspace_count < count) {
    return BMS_WORKSPACE_TOO_SMALL;
  }
  if (nexus_memory_ranges_overlap(out_value, NEXUS_SIZEOF(*out_value), out_frequency, NEXUS_SIZEOF(*out_frequency)) ||
      nexus_memory_ranges_overlap(out_value, NEXUS_SIZEOF(*out_value), values, input_span) ||
      nexus_memory_ranges_overlap(out_frequency, NEXUS_SIZEOF(*out_frequency), values, input_span) ||
      nexus_memory_ranges_overlap(out_value, NEXUS_SIZEOF(*out_value), workspace, work_span) ||
      nexus_memory_ranges_overlap(out_frequency, NEXUS_SIZEOF(*out_frequency), workspace, work_span)) {
    return BMS_OVERLAP;
  }
  status = b_statistics_order_preparef64(values, count, workspace, workspace_count, &input_span, &work_span);
  if (status != BMS_SUCCESS) {
    return status;
  }
  b_statistics_sort(workspace, count);
  best  = 1U;
  run   = 1U;
  value = workspace[0];
  for (index = 1U; index < count; index++) {
    run = workspace[index] == workspace[index - 1U] ? run + 1U : 1U;
    if (run > best) {
      best  = run;
      value = workspace[index];
    }
  }
  *out_value     = value;
  *out_frequency = (uint64)best;
  return BMS_SUCCESS;
}

BMathStatus blaze_statistics_covariancef64(const BMatrixNdConstf64 *observations, uint64 degrees_of_freedom, boolean correlation, BMatrixNdf64 *out,
                                           real64 *out_mean, size_t mean_capacity, real64 *workspace, size_t workspace_count) {
  BMathStatus status;
  size_t      input_span;
  size_t      output_span;
  size_t      mean_span;
  size_t      work_span;
  size_t      needed;
  size_t      packed;
  size_t      offset;
  uint32      row;
  uint32      first;
  uint32      second;
  uint32      dimension;
  real64     *means;
  real64     *delta;
  real64      count;
  real64      value;
  NEXUS_PROGRAM_PRECONDITION(observations != NULL && out != NULL && out_mean != NULL && workspace != NULL, "%s",
                             "covariance descriptors and storage must not be NULL");
  dimension = observations->columns;
  status    = blaze_statistics_covariance_workspace_count_get(dimension, &needed);
  if (status != BMS_SUCCESS) {
    return status;
  }
  if (out->rows != dimension || out->columns != dimension) {
    return BMS_SHAPE_MISMATCH;
  }
  if ((uint64)observations->rows <= degrees_of_freedom) {
    return BMS_INVALID_ARGUMENT;
  }
  if (workspace_count < needed || mean_capacity < dimension) {
    return BMS_WORKSPACE_TOO_SMALL;
  }
  if (!blaze_matrixnd_layout_validate(observations->elements, observations->rows, dimension, observations->row_stride, observations->capacity,
                                      NEXUS_SIZEOF(real64), &input_span) ||
      !blaze_matrixnd_layout_validate(out->elements, dimension, dimension, out->row_stride, out->capacity, NEXUS_SIZEOF(real64), &output_span) ||
      !nexus_memory_span_validate(out_mean, dimension, NEXUS_SIZEOF(real64), &mean_span) ||
      !nexus_memory_span_validate(workspace, needed, NEXUS_SIZEOF(real64), &work_span)) {
    return BMS_INVALID_ARGUMENT;
  }
  if (nexus_memory_ranges_overlap(out->elements, output_span, observations->elements, input_span) ||
      nexus_memory_ranges_overlap(out_mean, mean_span, observations->elements, input_span) ||
      nexus_memory_ranges_overlap(workspace, work_span, observations->elements, input_span) ||
      nexus_memory_ranges_overlap(out->elements, output_span, out_mean, mean_span) ||
      nexus_memory_ranges_overlap(workspace, work_span, out->elements, output_span) ||
      nexus_memory_ranges_overlap(workspace, work_span, out_mean, mean_span)) {
    return BMS_OVERLAP;
  }
  for (row = 0; row < observations->rows; row++) {
    for (first = 0; first < dimension; first++) {
      if (!blaze_numerics_is_finitef64(observations->elements[((size_t)row * observations->row_stride) + first])) {
        return BMS_NONFINITE;
      }
    }
  }
  packed = needed - ((size_t)dimension * 2U);
  means  = workspace + packed;
  delta  = means + dimension;
  for (offset = 0; offset < needed; offset++) {
    workspace[offset] = 0;
  }
  for (row = 0; row < observations->rows; row++) {
    const real64 *line = observations->elements + ((size_t)row * observations->row_stride);
    real64        centred[B_STATISTICS_CHUNK];
    uint32        begin;
    uint32        width;

    count = (real64)row + 1;
    for (first = 0; first < dimension; first++) {
      delta[first] = (real64)line[first] - means[first];
      means[first] += delta[first] / count;
    }
    /* A chunk of columns at a time, each row of the triangle takes its products in one fused run. */
    for (begin = 0; begin < dimension; begin += width) {
      width = dimension - begin < B_STATISTICS_CHUNK ? dimension - begin : B_STATISTICS_CHUNK;
      for (second = 0; second < width; second++) {
        centred[second] = (real64)line[begin + second] - means[begin + second];
      }
      offset = ((size_t)begin * ((size_t)begin + 1U)) / 2U;
      for (first = begin; first < dimension; first++) {
        blaze_kernel_add_scaled_fusedf64(delta[first], centred, workspace + offset + begin, first - begin < width ? first - begin + 1U : width);
        offset += (size_t)first + 1U;
      }
    }
  }
  /* An overflow along the way leaves its trace in the sums or the means. */
  for (offset = 0; offset < packed; offset++) {
    if (!blaze_numerics_is_finitef64(workspace[offset])) {
      return BMS_NONFINITE;
    }
  }
  for (first = 0; first < dimension; first++) {
    if (!blaze_numerics_is_finitef64(means[first])) {
      return BMS_NONFINITE;
    }
  }
  offset = 0;
  for (first = 0; first < dimension; first++) {
    value = workspace[offset + first];
    if (value < 0) {
      return BMS_ROUNDOFF;
    }
    if (correlation && value == 0) {
      return BMS_INVALID_ARGUMENT;
    }
    delta[first] = blaze_numerics_sqrtf64(value);
    offset += (size_t)first + 1U;
  }
  offset = 0;
  count  = (real64)((uint64)observations->rows - degrees_of_freedom);
  for (first = 0; first < dimension; first++) {
    for (second = 0; second <= first; second++) {
      value = correlation ? (workspace[offset + second] / delta[first]) / delta[second] : workspace[offset + second] / count;
      if (!blaze_numerics_is_finitef64(value)) {
        return BMS_NONFINITE;
      }
      if (correlation) {
        value = first == second ? 1 : blaze_numerics_clampf64(value, -1, 1);
      }
      workspace[offset + second] = value;
    }
    offset += (size_t)first + 1U;
  }
  offset = 0;
  for (first = 0; first < dimension; first++) {
    out_mean[first] = means[first];
    for (second = 0; second <= first; second++) {
      value                                                     = workspace[offset + second];
      out->elements[((size_t)first * out->row_stride) + second] = value;
      out->elements[((size_t)second * out->row_stride) + first] = value;
    }
    offset += (size_t)first + 1U;
  }
  return BMS_SUCCESS;
}
