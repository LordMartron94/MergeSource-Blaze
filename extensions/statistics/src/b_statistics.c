#include <nexus.h>

#include <blaze.h>

#include "../blaze_statistics.h"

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
  size_t         index;
  NexusDataArray array;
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
  array = nexus_data_array_view_create(workspace, NEXUS_SIZEOF(real64), count);
  nexus_data_array_sort(&array, b_statistics_scalar_compare, NULL);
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
  for (index = 0; index < quantile_count; index++) {
    position   = (real64)(count - 1U) * quantiles[index];
    lower      = (size_t)position;
    fraction   = position - (real64)lower;
    out[index] = lower == count - 1U || fraction == 0 ? workspace[lower] : blaze_numerics_lerpf64(workspace[lower], workspace[lower + 1U], fraction);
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
    count = (real64)row + 1;
    for (first = 0; first < dimension; first++) {
      value        = observations->elements[((size_t)row * observations->row_stride) + first];
      delta[first] = value - means[first];
      means[first] += delta[first] / count;
      if (!blaze_numerics_is_finitef64(delta[first]) || !blaze_numerics_is_finitef64(means[first])) {
        return BMS_NONFINITE;
      }
    }
    offset = 0;
    for (first = 0; first < dimension; first++) {
      for (second = 0; second <= first; second++) {
        value = (real64)observations->elements[((size_t)row * observations->row_stride) + second] - means[second];
        value = blaze_numerics_fmaf64(delta[first], value, workspace[offset + second]);
        if (!blaze_numerics_is_finitef64(value)) {
          return BMS_NONFINITE;
        }
        workspace[offset + second] = value;
      }
      offset += (size_t)first + 1U;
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
  size_t         index;
  NexusDataArray array;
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
  array = nexus_data_array_view_create(workspace, NEXUS_SIZEOF(real64), count);
  nexus_data_array_sort(&array, b_statistics_scalar_compare, NULL);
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
  for (index = 0; index < quantile_count; index++) {
    position   = (real64)(count - 1U) * quantiles[index];
    lower      = (size_t)position;
    fraction   = position - (real64)lower;
    out[index] = lower == count - 1U || fraction == 0 ? workspace[lower] : blaze_numerics_lerpf64(workspace[lower], workspace[lower + 1U], fraction);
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
    count = (real64)row + 1;
    for (first = 0; first < dimension; first++) {
      value        = observations->elements[((size_t)row * observations->row_stride) + first];
      delta[first] = value - means[first];
      means[first] += delta[first] / count;
      if (!blaze_numerics_is_finitef64(delta[first]) || !blaze_numerics_is_finitef64(means[first])) {
        return BMS_NONFINITE;
      }
    }
    offset = 0;
    for (first = 0; first < dimension; first++) {
      for (second = 0; second <= first; second++) {
        value = (real64)observations->elements[((size_t)row * observations->row_stride) + second] - means[second];
        value = blaze_numerics_fmaf64(delta[first], value, workspace[offset + second]);
        if (!blaze_numerics_is_finitef64(value)) {
          return BMS_NONFINITE;
        }
        workspace[offset + second] = value;
      }
      offset += (size_t)first + 1U;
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
