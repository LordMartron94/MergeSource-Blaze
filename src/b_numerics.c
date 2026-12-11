#include <nexus.h>

#include "../blaze.h"
#include "./b_internal.h"

/* Bernoulli/Stirling correction, evaluated for inverse argument <= 1/8. */
static real32 b_numerics_stirling_correctionf32(real32 inverse) {
  real32 square;
  real32 value;
  square = inverse * inverse;
  value  = (real32)43867 / 244188;
  value  = blaze_numerics_fmaf32(value, square, -(real32)3617 / 122400);
  value  = blaze_numerics_fmaf32(value, square, (real32)1 / 156);
  value  = blaze_numerics_fmaf32(value, square, -(real32)691 / 360360);
  value  = blaze_numerics_fmaf32(value, square, (real32)1 / 1188);
  value  = blaze_numerics_fmaf32(value, square, -(real32)1 / 1680);
  value  = blaze_numerics_fmaf32(value, square, (real32)1 / 1260);
  value  = blaze_numerics_fmaf32(value, square, -(real32)1 / 360);
  value  = blaze_numerics_fmaf32(value, square, (real32)1 / 12);
  return inverse * value;
}

BMathStatus blaze_numerics_log_betaf32(real32 first_shape, real32 second_shape, real32 *out) {
  real32 first;
  real32 second;
  real32 maximum;
  real32 minimum;
  real32 ratio;
  real32 log_sum;
  real32 correction;
  real32 first_log_ratio;
  real32 second_log_ratio;
  real32 value;
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "%s", "log beta output must not be NULL");
  if (!blaze_numerics_is_finitef32(first_shape) || !blaze_numerics_is_finitef32(second_shape) || first_shape <= 0 || second_shape <= 0) {
    return BMS_INVALID_ARGUMENT;
  }
  first      = first_shape;
  second     = second_shape;
  correction = 0;
  while (first < 8) {
    maximum = blaze_numerics_fmaxf32(first, second);
    minimum = blaze_numerics_fminf32(first, second);
    correction += blaze_numerics_logf32(maximum) + blaze_numerics_log1pf32(minimum / maximum) - blaze_numerics_logf32(first);
    first += 1;
  }
  while (second < 8) {
    maximum = blaze_numerics_fmaxf32(first, second);
    minimum = blaze_numerics_fminf32(first, second);
    correction += blaze_numerics_logf32(maximum) + blaze_numerics_log1pf32(minimum / maximum) - blaze_numerics_logf32(second);
    second += 1;
  }
  maximum = blaze_numerics_fmaxf32(first, second);
  minimum = blaze_numerics_fminf32(first, second);
  ratio   = minimum / maximum;
  log_sum = blaze_numerics_logf32(maximum) + blaze_numerics_log1pf32(ratio);
  if (first >= second) {
    first_log_ratio  = blaze_numerics_log1pf32(-ratio / (1 + ratio));
    second_log_ratio = blaze_numerics_logf32(ratio) - blaze_numerics_log1pf32(ratio);
  } else {
    second_log_ratio = blaze_numerics_log1pf32(-ratio / (1 + ratio));
    first_log_ratio  = blaze_numerics_logf32(ratio) - blaze_numerics_log1pf32(ratio);
  }
  value = ((first - (real32)0.5) * first_log_ratio) + ((second - (real32)0.5) * second_log_ratio) - ((real32)0.5 * log_sum) +
          ((real32)0.5 * blaze_numerics_logf32(BLAZE_NUMERICS_TAU_F32));
  value += b_numerics_stirling_correctionf32(1 / first) + b_numerics_stirling_correctionf32(1 / second) -
           b_numerics_stirling_correctionf32((1 / maximum) / (1 + ratio)) + correction;
  if (!blaze_numerics_is_finitef32(value)) {
    return BMS_NONFINITE;
  }
  *out = value;
  return BMS_SUCCESS;
}

BMathStatus blaze_numerics_log1p_minus_xf32(real32 value, real32 tolerance, uint32 maximum_iterations, real32 *out, BSpecialFunctionResult *result) {
  real32 term;
  real32 sum;
  real32 increment;
  real32 relative;
  uint32 iteration;
  NEXUS_PROGRAM_PRECONDITION(out != NULL && result != NULL, "%s", "log1pmx storage must not be NULL");
  if (!blaze_numerics_is_finitef32(value) || value <= -1 || !blaze_numerics_is_finitef32(tolerance) || tolerance <= 0 || tolerance >= 1) {
    return BMS_INVALID_ARGUMENT;
  }
  if (b_matrixnd_ranges_overlap(out, NEXUS_SIZEOF(*out), result, NEXUS_SIZEOF(*result))) {
    return BMS_OVERLAP;
  }
  result->iterations      = 0;
  result->relative_update = 0;
  if (value == 0) {
    *out = 0;
    return BMS_SUCCESS;
  }
  if (blaze_numerics_fabsf32(value) > (real32)0.25) {
    *out = blaze_numerics_log1pf32(value) - value;
    return BMS_SUCCESS;
  }
  term = value * value;
  sum  = -term / 2;
  if (term == 0) {
    *out = 0;
    return BMS_SUCCESS;
  }
  for (iteration = 0; iteration < maximum_iterations; iteration++) {
    term *= -value;
    increment = -term / ((real32)iteration + 3);
    sum += increment;
    relative                = blaze_numerics_fabsf32(increment / sum);
    result->iterations      = iteration + 1U;
    result->relative_update = relative;
    if (relative <= tolerance) {
      *out = sum;
      return BMS_SUCCESS;
    }
  }
  return BMS_LIMIT;
}

/* Stable log(x^a*exp(-x)/Gamma(a)) near x=a, with an explicit sub-budget. */
static BMathStatus b_numerics_gamma_log_prefactorf32(real32 shape, real32 value, real32 tolerance, uint32 maximum_iterations, real32 *out) {
  BSpecialFunctionResult result;
  BMathStatus            status;
  real32                 relative;
  real32                 deviation;
  real32                 logarithm;
  if (shape < 8) {
    *out = (shape * blaze_numerics_logf32(value)) - value - blaze_numerics_lgammaf32(shape);
  } else {
    relative = (value - shape) / shape;
    if (blaze_numerics_fabsf32(relative) <= (real32)0.25) {
      status = blaze_numerics_log1p_minus_xf32(relative, tolerance, maximum_iterations, &deviation, &result);
      if (status != BMS_SUCCESS) {
        return status;
      }
      logarithm = shape * deviation;
    } else {
      logarithm = (shape * (blaze_numerics_logf32(value) - blaze_numerics_logf32(shape))) + shape - value;
    }
    *out = logarithm + ((real32)0.5 * (blaze_numerics_logf32(shape) - blaze_numerics_logf32(BLAZE_NUMERICS_TAU_F32))) -
           b_numerics_stirling_correctionf32(1 / shape);
  }
  return blaze_numerics_is_finitef32(*out) ? BMS_SUCCESS : BMS_NONFINITE;
}

BMathStatus blaze_numerics_gamma_regularizedf32(real32 shape, real32 value, real32 tolerance, uint32 maximum_iterations, real32 *out_lower,
                                                real32 *out_upper, BSpecialFunctionResult *result) {
  BMathStatus status;
  real32      log_prefactor;
  real32      log_probability;
  real32      denominator;
  real32      term;
  real32      sum;
  real32      fraction;
  real32      coefficient;
  real32      forward;
  real32      backward;
  real32      change;
  real32      tiny;
  real32      lower;
  real32      upper;
  uint32      iteration;
  NEXUS_PROGRAM_PRECONDITION(out_lower != NULL && out_upper != NULL && result != NULL, "%s", "regularized gamma storage must not be NULL");
  if (!blaze_numerics_is_finitef32(shape) || shape <= 0 || !blaze_numerics_is_finitef32(value) || value < 0 ||
      !blaze_numerics_is_finitef32(tolerance) || tolerance <= 0 || tolerance >= 1) {
    return BMS_INVALID_ARGUMENT;
  }
  if (b_matrixnd_ranges_overlap(out_lower, NEXUS_SIZEOF(*out_lower), out_upper, NEXUS_SIZEOF(*out_upper)) ||
      b_matrixnd_ranges_overlap(result, NEXUS_SIZEOF(*result), out_lower, NEXUS_SIZEOF(*out_lower)) ||
      b_matrixnd_ranges_overlap(result, NEXUS_SIZEOF(*result), out_upper, NEXUS_SIZEOF(*out_upper))) {
    return BMS_OVERLAP;
  }
  result->iterations      = 0;
  result->relative_update = 0;
  if (value == 0) {
    *out_lower = 0;
    *out_upper = 1;
    return BMS_SUCCESS;
  }
  status = b_numerics_gamma_log_prefactorf32(shape, value, tolerance, maximum_iterations, &log_prefactor);
  if (status != BMS_SUCCESS) {
    return status;
  }
  if ((value - shape) < 1) {
    denominator = shape;
    term        = 1;
    sum         = 1;
    for (iteration = 0; iteration < maximum_iterations; iteration++) {
      denominator += 1;
      term *= value / denominator;
      sum += term;
      if (!blaze_numerics_is_finitef32(sum)) {
        return BMS_NONFINITE;
      }
      result->iterations      = iteration + 1U;
      result->relative_update = term / sum;
      if (term <= tolerance * sum) {
        if (shape < 8) {
          log_probability = (shape * blaze_numerics_logf32(value)) - value - blaze_numerics_lgammaf32(shape + 1) + blaze_numerics_logf32(sum);
        } else {
          log_probability = log_prefactor - blaze_numerics_logf32(shape) + blaze_numerics_logf32(sum);
        }
        lower = blaze_numerics_expf32(log_probability);
        if (!blaze_numerics_is_finitef32(lower)) {
          return BMS_NONFINITE;
        }
        if (lower > 1 + (64 * REAL32_EPSILON)) {
          return BMS_ROUNDOFF;
        }
        lower      = blaze_numerics_clampf32(lower, 0, 1);
        *out_lower = lower;
        *out_upper = 1 - lower;
        return BMS_SUCCESS;
      }
    }
  } else {
    tiny        = REAL32_MIN_VAL / REAL32_EPSILON;
    denominator = (value - shape) + 1;
    forward     = 1 / tiny;
    backward    = 1 / denominator;
    fraction    = backward;
    for (iteration = 0; iteration < maximum_iterations; iteration++) {
      coefficient = -((real32)iteration + 1) * (((real32)iteration + 1) - shape);
      denominator += 2;
      backward = blaze_numerics_fmaf32(coefficient, backward, denominator);
      if (blaze_numerics_fabsf32(backward) < tiny) {
        backward = blaze_numerics_copysignf32(tiny, backward);
      }
      forward = denominator + (coefficient / forward);
      if (blaze_numerics_fabsf32(forward) < tiny) {
        forward = blaze_numerics_copysignf32(tiny, forward);
      }
      backward = 1 / backward;
      change   = backward * forward;
      fraction *= change;
      if (!blaze_numerics_is_finitef32(fraction) || fraction <= 0) {
        return BMS_NONFINITE;
      }
      result->iterations      = iteration + 1U;
      result->relative_update = blaze_numerics_fabsf32(change - 1);
      if (result->relative_update <= tolerance) {
        upper = blaze_numerics_expf32(log_prefactor + blaze_numerics_logf32(fraction));
        if (!blaze_numerics_is_finitef32(upper)) {
          return BMS_NONFINITE;
        }
        if (upper > 1 + (64 * REAL32_EPSILON)) {
          return BMS_ROUNDOFF;
        }
        upper      = blaze_numerics_clampf32(upper, 0, 1);
        *out_upper = upper;
        *out_lower = 1 - upper;
        return BMS_SUCCESS;
      }
    }
  }
  return BMS_LIMIT;
}

BMathStatus blaze_numerics_beta_regularizedf32(real32 first_shape, real32 second_shape, real32 value, real32 tolerance, uint32 maximum_iterations,
                                               real32 *out_lower, real32 *out_upper, BSpecialFunctionResult *result) {
  BMathStatus status;
  real32      first;
  real32      second;
  real32      argument;
  real32      scale;
  real32      threshold;
  real32      log_kernel;
  real32      total;
  real32      plus;
  real32      minus;
  real32      forward;
  real32      backward;
  real32      fraction;
  real32      coefficient;
  real32      change;
  real32      step;
  real32      twice;
  real32      tiny;
  real32      probability;
  boolean     complement;
  uint32      iteration;
  NEXUS_PROGRAM_PRECONDITION(out_lower != NULL && out_upper != NULL && result != NULL, "%s", "regularized beta storage must not be NULL");
  if (!blaze_numerics_is_finitef32(first_shape) || first_shape <= 0 || !blaze_numerics_is_finitef32(second_shape) || second_shape <= 0 ||
      !blaze_numerics_is_finitef32(value) || value < 0 || value > 1 || !blaze_numerics_is_finitef32(tolerance) || tolerance <= 0 || tolerance >= 1) {
    return BMS_INVALID_ARGUMENT;
  }
  if (b_matrixnd_ranges_overlap(out_lower, NEXUS_SIZEOF(*out_lower), out_upper, NEXUS_SIZEOF(*out_upper)) ||
      b_matrixnd_ranges_overlap(result, NEXUS_SIZEOF(*result), out_lower, NEXUS_SIZEOF(*out_lower)) ||
      b_matrixnd_ranges_overlap(result, NEXUS_SIZEOF(*result), out_upper, NEXUS_SIZEOF(*out_upper))) {
    return BMS_OVERLAP;
  }
  result->iterations      = 0;
  result->relative_update = 0;
  if (value == 0 || value == 1) {
    *out_lower = value;
    *out_upper = 1 - value;
    return BMS_SUCCESS;
  }
  if (first_shape == second_shape && value == 0.5) {
    *out_lower = (real32)0.5;
    *out_upper = (real32)0.5;
    return BMS_SUCCESS;
  }
  if (first_shape == 1 || second_shape == 1) {
    probability = first_shape == 1 ? second_shape * blaze_numerics_log1pf32(-value) : first_shape * blaze_numerics_logf32(value);
    *out_lower  = first_shape == 1 ? -blaze_numerics_expm1f32(probability) : blaze_numerics_expf32(probability);
    *out_upper  = first_shape == 1 ? blaze_numerics_expf32(probability) : -blaze_numerics_expm1f32(probability);
    return BMS_SUCCESS;
  }
  if (first_shape >= 2 / REAL32_EPSILON && second_shape >= 2 / REAL32_EPSILON) {
    return BMS_ROUNDOFF;
  }
  status = blaze_numerics_beta_log_kernelf32(first_shape, second_shape, value, tolerance, maximum_iterations, &log_kernel);
  if (status != BMS_SUCCESS) {
    return status;
  }
  scale      = blaze_numerics_fmaxf32(1, blaze_numerics_fmaxf32(first_shape, second_shape));
  threshold  = ((first_shape / scale) + (1 / scale)) / ((first_shape / scale) + (second_shape / scale) + (2 / scale));
  complement = value > threshold;
  first      = complement ? second_shape : first_shape;
  second     = complement ? first_shape : second_shape;
  argument   = complement ? 1 - value : value;
  if (complement && value < 0.5 && blaze_numerics_fabsf32((1 - argument) - value) > tolerance * value) {
    return BMS_ROUNDOFF;
  }
  total = first + second;
  plus  = first + 1;
  minus = first - 1;
  if (!blaze_numerics_is_finitef32(total)) {
    return BMS_NONFINITE;
  }
  tiny    = REAL32_MIN_VAL / REAL32_EPSILON;
  forward = 1;
  /* Preserve the original small complement instead of subtracting its
     rounded reflection from one in the first continued-fraction denominator. */
  backward = blaze_numerics_fmaf32(-((second - 1) / plus), argument, complement ? value : 1 - value);
  if (blaze_numerics_fabsf32(backward) < tiny) {
    backward = blaze_numerics_copysignf32(tiny, backward);
  }
  backward = 1 / backward;
  fraction = backward;
  for (iteration = 0; iteration < maximum_iterations; iteration++) {
    step        = (real32)iteration + 1;
    twice       = 2 * step;
    coefficient = (step / (minus + twice)) * ((second - step) / (first + twice)) * argument;
    backward    = 1 + (coefficient * backward);
    if (blaze_numerics_fabsf32(backward) < tiny) {
      backward = blaze_numerics_copysignf32(tiny, backward);
    }
    forward = 1 + (coefficient / forward);
    if (blaze_numerics_fabsf32(forward) < tiny) {
      forward = blaze_numerics_copysignf32(tiny, forward);
    }
    backward = 1 / backward;
    fraction *= backward * forward;
    coefficient = -((first + step) / (first + twice)) * ((total + step) / (plus + twice)) * argument;
    backward    = 1 + (coefficient * backward);
    if (blaze_numerics_fabsf32(backward) < tiny) {
      backward = blaze_numerics_copysignf32(tiny, backward);
    }
    forward = 1 + (coefficient / forward);
    if (blaze_numerics_fabsf32(forward) < tiny) {
      forward = blaze_numerics_copysignf32(tiny, forward);
    }
    backward = 1 / backward;
    change   = backward * forward;
    fraction *= change;
    if (!blaze_numerics_is_finitef32(fraction) || fraction <= 0) {
      return BMS_NONFINITE;
    }
    result->iterations      = iteration + 1U;
    result->relative_update = blaze_numerics_fabsf32(change - 1);
    if (result->relative_update <= tolerance) {
      probability = blaze_numerics_expf32(log_kernel + blaze_numerics_logf32(fraction) - blaze_numerics_logf32(first));
      if (!blaze_numerics_is_finitef32(probability)) {
        return BMS_NONFINITE;
      }
      if (probability > 1 + (64 * REAL32_EPSILON)) {
        return BMS_ROUNDOFF;
      }
      probability = blaze_numerics_clampf32(probability, 0, 1);
      *out_lower  = complement ? 1 - probability : probability;
      *out_upper  = complement ? probability : 1 - probability;
      return BMS_SUCCESS;
    }
  }
  return BMS_LIMIT;
}

BMathStatus blaze_numerics_log_sum_expf32(const real32 *values, size_t count, real32 *out) {
  size_t  span;
  size_t  index;
  size_t  maximum_index;
  real32  maximum;
  real32  sum;
  real32  correction;
  real32  term;
  real32  next;
  real32  combined;
  boolean positive_infinity;
  NEXUS_PROGRAM_PRECONDITION(out != NULL && (values != NULL || count == 0), "%s", "log-sum-exp storage must not be NULL");
  if (!b_matrixnd_array_span_validate(values, count, NEXUS_SIZEOF(real32), &span)) {
    return BMS_INVALID_ARGUMENT;
  }
  if (b_matrixnd_ranges_overlap(values, span, out, NEXUS_SIZEOF(*out))) {
    return BMS_OVERLAP;
  }
  maximum           = -BLAZE_NUMERICS_INFINITY_F32;
  maximum_index     = 0;
  positive_infinity = FALSE;
  for (index = 0; index < count; index++) {
    if (blaze_numerics_is_nanf32(values[index])) {
      return BMS_NONFINITE;
    }
    if (values[index] > REAL32_MAX_VAL) {
      positive_infinity = TRUE;
    }
    if (values[index] > maximum) {
      maximum       = values[index];
      maximum_index = index;
    }
  }
  if (positive_infinity || maximum < -REAL32_MAX_VAL) {
    *out = maximum;
    return BMS_SUCCESS;
  }
  sum        = 0;
  correction = 0;
  for (index = 0; index < count; index++) {
    if (index == maximum_index) {
      continue;
    }
    term = blaze_numerics_expf32(values[index] - maximum);
    next = sum + term;
    if (sum >= term) {
      correction += (sum - next) + term;
    } else {
      correction += (term - next) + sum;
    }
    combined = next + correction;
    correction -= combined - next;
    sum = combined;
  }
  /* One maximum term is implicit. Preserve both the small sum and its low part. */
  next = maximum + blaze_numerics_log1pf32(sum) + blaze_numerics_log1pf32(correction / (1 + sum));
  if (!blaze_numerics_is_finitef32(next)) {
    return BMS_NONFINITE;
  }
  *out = next;
  return BMS_SUCCESS;
}

/* Bernoulli/Stirling correction, evaluated for inverse argument <= 1/8. */
static real64 b_numerics_stirling_correctionf64(real64 inverse) {
  real64 square;
  real64 value;
  square = inverse * inverse;
  value  = (real64)43867 / 244188;
  value  = blaze_numerics_fmaf64(value, square, -(real64)3617 / 122400);
  value  = blaze_numerics_fmaf64(value, square, (real64)1 / 156);
  value  = blaze_numerics_fmaf64(value, square, -(real64)691 / 360360);
  value  = blaze_numerics_fmaf64(value, square, (real64)1 / 1188);
  value  = blaze_numerics_fmaf64(value, square, -(real64)1 / 1680);
  value  = blaze_numerics_fmaf64(value, square, (real64)1 / 1260);
  value  = blaze_numerics_fmaf64(value, square, -(real64)1 / 360);
  value  = blaze_numerics_fmaf64(value, square, (real64)1 / 12);
  return inverse * value;
}

BMathStatus blaze_numerics_log_betaf64(real64 first_shape, real64 second_shape, real64 *out) {
  real64 first;
  real64 second;
  real64 maximum;
  real64 minimum;
  real64 ratio;
  real64 log_sum;
  real64 correction;
  real64 first_log_ratio;
  real64 second_log_ratio;
  real64 value;
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "%s", "log beta output must not be NULL");
  if (!blaze_numerics_is_finitef64(first_shape) || !blaze_numerics_is_finitef64(second_shape) || first_shape <= 0 || second_shape <= 0) {
    return BMS_INVALID_ARGUMENT;
  }
  first      = first_shape;
  second     = second_shape;
  correction = 0;
  while (first < 8) {
    maximum = blaze_numerics_fmaxf64(first, second);
    minimum = blaze_numerics_fminf64(first, second);
    correction += blaze_numerics_logf64(maximum) + blaze_numerics_log1pf64(minimum / maximum) - blaze_numerics_logf64(first);
    first += 1;
  }
  while (second < 8) {
    maximum = blaze_numerics_fmaxf64(first, second);
    minimum = blaze_numerics_fminf64(first, second);
    correction += blaze_numerics_logf64(maximum) + blaze_numerics_log1pf64(minimum / maximum) - blaze_numerics_logf64(second);
    second += 1;
  }
  maximum = blaze_numerics_fmaxf64(first, second);
  minimum = blaze_numerics_fminf64(first, second);
  ratio   = minimum / maximum;
  log_sum = blaze_numerics_logf64(maximum) + blaze_numerics_log1pf64(ratio);
  if (first >= second) {
    first_log_ratio  = blaze_numerics_log1pf64(-ratio / (1 + ratio));
    second_log_ratio = blaze_numerics_logf64(ratio) - blaze_numerics_log1pf64(ratio);
  } else {
    second_log_ratio = blaze_numerics_log1pf64(-ratio / (1 + ratio));
    first_log_ratio  = blaze_numerics_logf64(ratio) - blaze_numerics_log1pf64(ratio);
  }
  value = ((first - (real64)0.5) * first_log_ratio) + ((second - (real64)0.5) * second_log_ratio) - ((real64)0.5 * log_sum) +
          ((real64)0.5 * blaze_numerics_logf64(BLAZE_NUMERICS_TAU_F64));
  value += b_numerics_stirling_correctionf64(1 / first) + b_numerics_stirling_correctionf64(1 / second) -
           b_numerics_stirling_correctionf64((1 / maximum) / (1 + ratio)) + correction;
  if (!blaze_numerics_is_finitef64(value)) {
    return BMS_NONFINITE;
  }
  *out = value;
  return BMS_SUCCESS;
}

BMathStatus blaze_numerics_log1p_minus_xf64(real64 value, real64 tolerance, uint32 maximum_iterations, real64 *out, BSpecialFunctionResult *result) {
  real64 term;
  real64 sum;
  real64 increment;
  real64 relative;
  uint32 iteration;
  NEXUS_PROGRAM_PRECONDITION(out != NULL && result != NULL, "%s", "log1pmx storage must not be NULL");
  if (!blaze_numerics_is_finitef64(value) || value <= -1 || !blaze_numerics_is_finitef64(tolerance) || tolerance <= 0 || tolerance >= 1) {
    return BMS_INVALID_ARGUMENT;
  }
  if (b_matrixnd_ranges_overlap(out, NEXUS_SIZEOF(*out), result, NEXUS_SIZEOF(*result))) {
    return BMS_OVERLAP;
  }
  result->iterations      = 0;
  result->relative_update = 0;
  if (value == 0) {
    *out = 0;
    return BMS_SUCCESS;
  }
  if (blaze_numerics_fabsf64(value) > (real64)0.25) {
    *out = blaze_numerics_log1pf64(value) - value;
    return BMS_SUCCESS;
  }
  term = value * value;
  sum  = -term / 2;
  if (term == 0) {
    *out = 0;
    return BMS_SUCCESS;
  }
  for (iteration = 0; iteration < maximum_iterations; iteration++) {
    term *= -value;
    increment = -term / ((real64)iteration + 3);
    sum += increment;
    relative                = blaze_numerics_fabsf64(increment / sum);
    result->iterations      = iteration + 1U;
    result->relative_update = relative;
    if (relative <= tolerance) {
      *out = sum;
      return BMS_SUCCESS;
    }
  }
  return BMS_LIMIT;
}

/* Stable log(x^a*exp(-x)/Gamma(a)) near x=a, with an explicit sub-budget. */
static BMathStatus b_numerics_gamma_log_prefactorf64(real64 shape, real64 value, real64 tolerance, uint32 maximum_iterations, real64 *out) {
  BSpecialFunctionResult result;
  BMathStatus            status;
  real64                 relative;
  real64                 deviation;
  real64                 logarithm;
  if (shape < 8) {
    *out = (shape * blaze_numerics_logf64(value)) - value - blaze_numerics_lgammaf64(shape);
  } else {
    relative = (value - shape) / shape;
    if (blaze_numerics_fabsf64(relative) <= (real64)0.25) {
      status = blaze_numerics_log1p_minus_xf64(relative, tolerance, maximum_iterations, &deviation, &result);
      if (status != BMS_SUCCESS) {
        return status;
      }
      logarithm = shape * deviation;
    } else {
      logarithm = (shape * (blaze_numerics_logf64(value) - blaze_numerics_logf64(shape))) + shape - value;
    }
    *out = logarithm + ((real64)0.5 * (blaze_numerics_logf64(shape) - blaze_numerics_logf64(BLAZE_NUMERICS_TAU_F64))) -
           b_numerics_stirling_correctionf64(1 / shape);
  }
  return blaze_numerics_is_finitef64(*out) ? BMS_SUCCESS : BMS_NONFINITE;
}

BMathStatus blaze_numerics_gamma_regularizedf64(real64 shape, real64 value, real64 tolerance, uint32 maximum_iterations, real64 *out_lower,
                                                real64 *out_upper, BSpecialFunctionResult *result) {
  BMathStatus status;
  real64      log_prefactor;
  real64      log_probability;
  real64      denominator;
  real64      term;
  real64      sum;
  real64      fraction;
  real64      coefficient;
  real64      forward;
  real64      backward;
  real64      change;
  real64      tiny;
  real64      lower;
  real64      upper;
  uint32      iteration;
  NEXUS_PROGRAM_PRECONDITION(out_lower != NULL && out_upper != NULL && result != NULL, "%s", "regularized gamma storage must not be NULL");
  if (!blaze_numerics_is_finitef64(shape) || shape <= 0 || !blaze_numerics_is_finitef64(value) || value < 0 ||
      !blaze_numerics_is_finitef64(tolerance) || tolerance <= 0 || tolerance >= 1) {
    return BMS_INVALID_ARGUMENT;
  }
  if (b_matrixnd_ranges_overlap(out_lower, NEXUS_SIZEOF(*out_lower), out_upper, NEXUS_SIZEOF(*out_upper)) ||
      b_matrixnd_ranges_overlap(result, NEXUS_SIZEOF(*result), out_lower, NEXUS_SIZEOF(*out_lower)) ||
      b_matrixnd_ranges_overlap(result, NEXUS_SIZEOF(*result), out_upper, NEXUS_SIZEOF(*out_upper))) {
    return BMS_OVERLAP;
  }
  result->iterations      = 0;
  result->relative_update = 0;
  if (value == 0) {
    *out_lower = 0;
    *out_upper = 1;
    return BMS_SUCCESS;
  }
  status = b_numerics_gamma_log_prefactorf64(shape, value, tolerance, maximum_iterations, &log_prefactor);
  if (status != BMS_SUCCESS) {
    return status;
  }
  if ((value - shape) < 1) {
    denominator = shape;
    term        = 1;
    sum         = 1;
    for (iteration = 0; iteration < maximum_iterations; iteration++) {
      denominator += 1;
      term *= value / denominator;
      sum += term;
      if (!blaze_numerics_is_finitef64(sum)) {
        return BMS_NONFINITE;
      }
      result->iterations      = iteration + 1U;
      result->relative_update = term / sum;
      if (term <= tolerance * sum) {
        if (shape < 8) {
          log_probability = (shape * blaze_numerics_logf64(value)) - value - blaze_numerics_lgammaf64(shape + 1) + blaze_numerics_logf64(sum);
        } else {
          log_probability = log_prefactor - blaze_numerics_logf64(shape) + blaze_numerics_logf64(sum);
        }
        lower = blaze_numerics_expf64(log_probability);
        if (!blaze_numerics_is_finitef64(lower)) {
          return BMS_NONFINITE;
        }
        if (lower > 1 + (64 * REAL64_EPSILON)) {
          return BMS_ROUNDOFF;
        }
        lower      = blaze_numerics_clampf64(lower, 0, 1);
        *out_lower = lower;
        *out_upper = 1 - lower;
        return BMS_SUCCESS;
      }
    }
  } else {
    tiny        = REAL64_MIN_VAL / REAL64_EPSILON;
    denominator = (value - shape) + 1;
    forward     = 1 / tiny;
    backward    = 1 / denominator;
    fraction    = backward;
    for (iteration = 0; iteration < maximum_iterations; iteration++) {
      coefficient = -((real64)iteration + 1) * (((real64)iteration + 1) - shape);
      denominator += 2;
      backward = blaze_numerics_fmaf64(coefficient, backward, denominator);
      if (blaze_numerics_fabsf64(backward) < tiny) {
        backward = blaze_numerics_copysignf64(tiny, backward);
      }
      forward = denominator + (coefficient / forward);
      if (blaze_numerics_fabsf64(forward) < tiny) {
        forward = blaze_numerics_copysignf64(tiny, forward);
      }
      backward = 1 / backward;
      change   = backward * forward;
      fraction *= change;
      if (!blaze_numerics_is_finitef64(fraction) || fraction <= 0) {
        return BMS_NONFINITE;
      }
      result->iterations      = iteration + 1U;
      result->relative_update = blaze_numerics_fabsf64(change - 1);
      if (result->relative_update <= tolerance) {
        upper = blaze_numerics_expf64(log_prefactor + blaze_numerics_logf64(fraction));
        if (!blaze_numerics_is_finitef64(upper)) {
          return BMS_NONFINITE;
        }
        if (upper > 1 + (64 * REAL64_EPSILON)) {
          return BMS_ROUNDOFF;
        }
        upper      = blaze_numerics_clampf64(upper, 0, 1);
        *out_upper = upper;
        *out_lower = 1 - upper;
        return BMS_SUCCESS;
      }
    }
  }
  return BMS_LIMIT;
}

BMathStatus blaze_numerics_beta_regularizedf64(real64 first_shape, real64 second_shape, real64 value, real64 tolerance, uint32 maximum_iterations,
                                               real64 *out_lower, real64 *out_upper, BSpecialFunctionResult *result) {
  BMathStatus status;
  real64      first;
  real64      second;
  real64      argument;
  real64      scale;
  real64      threshold;
  real64      log_kernel;
  real64      total;
  real64      plus;
  real64      minus;
  real64      forward;
  real64      backward;
  real64      fraction;
  real64      coefficient;
  real64      change;
  real64      step;
  real64      twice;
  real64      tiny;
  real64      probability;
  boolean     complement;
  uint32      iteration;
  NEXUS_PROGRAM_PRECONDITION(out_lower != NULL && out_upper != NULL && result != NULL, "%s", "regularized beta storage must not be NULL");
  if (!blaze_numerics_is_finitef64(first_shape) || first_shape <= 0 || !blaze_numerics_is_finitef64(second_shape) || second_shape <= 0 ||
      !blaze_numerics_is_finitef64(value) || value < 0 || value > 1 || !blaze_numerics_is_finitef64(tolerance) || tolerance <= 0 || tolerance >= 1) {
    return BMS_INVALID_ARGUMENT;
  }
  if (b_matrixnd_ranges_overlap(out_lower, NEXUS_SIZEOF(*out_lower), out_upper, NEXUS_SIZEOF(*out_upper)) ||
      b_matrixnd_ranges_overlap(result, NEXUS_SIZEOF(*result), out_lower, NEXUS_SIZEOF(*out_lower)) ||
      b_matrixnd_ranges_overlap(result, NEXUS_SIZEOF(*result), out_upper, NEXUS_SIZEOF(*out_upper))) {
    return BMS_OVERLAP;
  }
  result->iterations      = 0;
  result->relative_update = 0;
  if (value == 0 || value == 1) {
    *out_lower = value;
    *out_upper = 1 - value;
    return BMS_SUCCESS;
  }
  if (first_shape == second_shape && value == 0.5) {
    *out_lower = 0.5;
    *out_upper = 0.5;
    return BMS_SUCCESS;
  }
  if (first_shape == 1 || second_shape == 1) {
    probability = first_shape == 1 ? second_shape * blaze_numerics_log1pf64(-value) : first_shape * blaze_numerics_logf64(value);
    *out_lower  = first_shape == 1 ? -blaze_numerics_expm1f64(probability) : blaze_numerics_expf64(probability);
    *out_upper  = first_shape == 1 ? blaze_numerics_expf64(probability) : -blaze_numerics_expm1f64(probability);
    return BMS_SUCCESS;
  }
  if (first_shape >= 2 / REAL64_EPSILON && second_shape >= 2 / REAL64_EPSILON) {
    return BMS_ROUNDOFF;
  }
  status = blaze_numerics_beta_log_kernelf64(first_shape, second_shape, value, tolerance, maximum_iterations, &log_kernel);
  if (status != BMS_SUCCESS) {
    return status;
  }
  scale      = blaze_numerics_fmaxf64(1, blaze_numerics_fmaxf64(first_shape, second_shape));
  threshold  = ((first_shape / scale) + (1 / scale)) / ((first_shape / scale) + (second_shape / scale) + (2 / scale));
  complement = value > threshold;
  first      = complement ? second_shape : first_shape;
  second     = complement ? first_shape : second_shape;
  argument   = complement ? 1 - value : value;
  if (complement && value < 0.5 && blaze_numerics_fabsf64((1 - argument) - value) > tolerance * value) {
    return BMS_ROUNDOFF;
  }
  total = first + second;
  plus  = first + 1;
  minus = first - 1;
  if (!blaze_numerics_is_finitef64(total)) {
    return BMS_NONFINITE;
  }
  tiny    = REAL64_MIN_VAL / REAL64_EPSILON;
  forward = 1;
  /* Preserve the original small complement instead of subtracting its
     rounded reflection from one in the first continued-fraction denominator. */
  backward = blaze_numerics_fmaf64(-((second - 1) / plus), argument, complement ? value : 1 - value);
  if (blaze_numerics_fabsf64(backward) < tiny) {
    backward = blaze_numerics_copysignf64(tiny, backward);
  }
  backward = 1 / backward;
  fraction = backward;
  for (iteration = 0; iteration < maximum_iterations; iteration++) {
    step        = (real64)iteration + 1;
    twice       = 2 * step;
    coefficient = (step / (minus + twice)) * ((second - step) / (first + twice)) * argument;
    backward    = 1 + (coefficient * backward);
    if (blaze_numerics_fabsf64(backward) < tiny) {
      backward = blaze_numerics_copysignf64(tiny, backward);
    }
    forward = 1 + (coefficient / forward);
    if (blaze_numerics_fabsf64(forward) < tiny) {
      forward = blaze_numerics_copysignf64(tiny, forward);
    }
    backward = 1 / backward;
    fraction *= backward * forward;
    coefficient = -((first + step) / (first + twice)) * ((total + step) / (plus + twice)) * argument;
    backward    = 1 + (coefficient * backward);
    if (blaze_numerics_fabsf64(backward) < tiny) {
      backward = blaze_numerics_copysignf64(tiny, backward);
    }
    forward = 1 + (coefficient / forward);
    if (blaze_numerics_fabsf64(forward) < tiny) {
      forward = blaze_numerics_copysignf64(tiny, forward);
    }
    backward = 1 / backward;
    change   = backward * forward;
    fraction *= change;
    if (!blaze_numerics_is_finitef64(fraction) || fraction <= 0) {
      return BMS_NONFINITE;
    }
    result->iterations      = iteration + 1U;
    result->relative_update = blaze_numerics_fabsf64(change - 1);
    if (result->relative_update <= tolerance) {
      probability = blaze_numerics_expf64(log_kernel + blaze_numerics_logf64(fraction) - blaze_numerics_logf64(first));
      if (!blaze_numerics_is_finitef64(probability)) {
        return BMS_NONFINITE;
      }
      if (probability > 1 + (64 * REAL64_EPSILON)) {
        return BMS_ROUNDOFF;
      }
      probability = blaze_numerics_clampf64(probability, 0, 1);
      *out_lower  = complement ? 1 - probability : probability;
      *out_upper  = complement ? probability : 1 - probability;
      return BMS_SUCCESS;
    }
  }
  return BMS_LIMIT;
}

BMathStatus blaze_numerics_log_sum_expf64(const real64 *values, size_t count, real64 *out) {
  size_t  span;
  size_t  index;
  size_t  maximum_index;
  real64  maximum;
  real64  sum;
  real64  correction;
  real64  term;
  real64  next;
  real64  combined;
  boolean positive_infinity;
  NEXUS_PROGRAM_PRECONDITION(out != NULL && (values != NULL || count == 0), "%s", "log-sum-exp storage must not be NULL");
  if (!b_matrixnd_array_span_validate(values, count, NEXUS_SIZEOF(real64), &span)) {
    return BMS_INVALID_ARGUMENT;
  }
  if (b_matrixnd_ranges_overlap(values, span, out, NEXUS_SIZEOF(*out))) {
    return BMS_OVERLAP;
  }
  maximum           = -BLAZE_NUMERICS_INFINITY_F64;
  maximum_index     = 0;
  positive_infinity = FALSE;
  for (index = 0; index < count; index++) {
    if (blaze_numerics_is_nanf64(values[index])) {
      return BMS_NONFINITE;
    }
    if (values[index] > REAL64_MAX_VAL) {
      positive_infinity = TRUE;
    }
    if (values[index] > maximum) {
      maximum       = values[index];
      maximum_index = index;
    }
  }
  if (positive_infinity || maximum < -REAL64_MAX_VAL) {
    *out = maximum;
    return BMS_SUCCESS;
  }
  sum        = 0;
  correction = 0;
  for (index = 0; index < count; index++) {
    if (index == maximum_index) {
      continue;
    }
    term = blaze_numerics_expf64(values[index] - maximum);
    next = sum + term;
    if (sum >= term) {
      correction += (sum - next) + term;
    } else {
      correction += (term - next) + sum;
    }
    combined = next + correction;
    correction -= combined - next;
    sum = combined;
  }
  /* One maximum term is implicit. Preserve both the small sum and its low part. */
  next = maximum + blaze_numerics_log1pf64(sum) + blaze_numerics_log1pf64(correction / (1 + sum));
  if (!blaze_numerics_is_finitef64(next)) {
    return BMS_NONFINITE;
  }
  *out = next;
  return BMS_SUCCESS;
}

BMathStatus blaze_numerics_gamma_log_kernelf32(real32 shape, real32 value, real32 tolerance, uint32 maximum_iterations, real32 *out) {
  BMathStatus status;
  real32      candidate;
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "%s", "gamma log kernel output must not be NULL");
  if (!blaze_numerics_is_finitef32(shape) || shape <= 0 || blaze_numerics_is_nanf32(value) || value < 0 || !blaze_numerics_is_finitef32(tolerance) ||
      tolerance <= 0 || tolerance >= 1) {
    return BMS_INVALID_ARGUMENT;
  }
  if (value == 0 || value > REAL32_MAX_VAL) {
    *out = -BLAZE_NUMERICS_INFINITY_F32;
    return BMS_SUCCESS;
  }
  status = b_numerics_gamma_log_prefactorf32(shape, value, tolerance, maximum_iterations, &candidate);
  if (status != BMS_SUCCESS) {
    return status;
  }
  *out = candidate;
  return BMS_SUCCESS;
}

BMathStatus blaze_numerics_beta_log_kernelf32(real32 first_shape, real32 second_shape, real32 value, real32 tolerance, uint32 maximum_iterations,
                                              real32 *out) {
  BSpecialFunctionResult diagnostics;
  BMathStatus            status;
  real32                 log_beta;
  real32                 total;
  real32                 total_low;
  real32                 log_total;
  real32                 log_first_ratio;
  real32                 log_second_ratio;
  real32                 first_ratio;
  real32                 second_ratio;
  real32                 delta;
  real32                 complement;
  real32                 first_deviance;
  real32                 second_deviance;
  real32                 candidate;
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "%s", "beta log kernel output must not be NULL");
  if (!blaze_numerics_is_finitef32(first_shape) || first_shape <= 0 || !blaze_numerics_is_finitef32(second_shape) || second_shape <= 0 ||
      !blaze_numerics_is_finitef32(value) || value < 0 || value > 1 || !blaze_numerics_is_finitef32(tolerance) || tolerance <= 0 || tolerance >= 1) {
    return BMS_INVALID_ARGUMENT;
  }
  if (value == 0 || value == 1) {
    *out = -BLAZE_NUMERICS_INFINITY_F32;
    return BMS_SUCCESS;
  }
  if (first_shape < 8 || second_shape < 8) {
    status = blaze_numerics_log_betaf32(first_shape, second_shape, &log_beta);
    if (status != BMS_SUCCESS) {
      return status;
    }
    candidate = (first_shape * blaze_numerics_logf32(value)) + (second_shape * blaze_numerics_log1pf32(-value)) - log_beta;
  } else {
    total = first_shape + second_shape;
    if (!blaze_numerics_is_finitef32(total)) {
      return BMS_NONFINITE;
    }
    total_low = first_shape >= second_shape ? (first_shape - total) + second_shape : (second_shape - total) + first_shape;
    log_total = blaze_numerics_logf32(total) + blaze_numerics_log1pf32(total_low / total);
    if (first_shape >= second_shape) {
      log_first_ratio  = blaze_numerics_log1pf32(-(second_shape / total) / (1 + (total_low / total)));
      log_second_ratio = blaze_numerics_logf32(second_shape) - log_total;
    } else {
      log_second_ratio = blaze_numerics_log1pf32(-(first_shape / total) / (1 + (total_low / total)));
      log_first_ratio  = blaze_numerics_logf32(first_shape) - log_total;
    }
    complement = 1 - value;
    if (value <= (real32)0.5) {
      delta = blaze_numerics_fmaf32(value, total, -first_shape) + (value * total_low);
    } else {
      delta = blaze_numerics_fmaf32(-complement, total, second_shape) - (complement * total_low);
    }
    first_ratio  = delta / first_shape;
    second_ratio = -delta / second_shape;
    if (blaze_numerics_fabsf32(first_ratio) <= (real32)0.25) {
      status = blaze_numerics_log1p_minus_xf32(first_ratio, tolerance, maximum_iterations, &first_deviance, &diagnostics);
      if (status != BMS_SUCCESS) {
        return status;
      }
    } else {
      first_deviance = blaze_numerics_logf32(value) - log_first_ratio - first_ratio;
    }
    if (blaze_numerics_fabsf32(second_ratio) <= (real32)0.25) {
      status = blaze_numerics_log1p_minus_xf32(second_ratio, tolerance, maximum_iterations, &second_deviance, &diagnostics);
      if (status != BMS_SUCCESS) {
        return status;
      }
    } else {
      second_deviance = blaze_numerics_log1pf32(-value) - log_second_ratio - second_ratio;
    }
    candidate = (first_shape * first_deviance) + (second_shape * second_deviance) +
                ((real32)0.5 * (log_first_ratio + log_second_ratio + log_total - blaze_numerics_logf32(BLAZE_NUMERICS_TAU_F32))) -
                b_numerics_stirling_correctionf32(1 / first_shape) - b_numerics_stirling_correctionf32(1 / second_shape) +
                b_numerics_stirling_correctionf32((1 / total) / (1 + (total_low / total)));
  }
  if (!blaze_numerics_is_finitef32(candidate)) {
    return BMS_NONFINITE;
  }
  *out = candidate;
  return BMS_SUCCESS;
}

BMathStatus blaze_numerics_gamma_log_kernelf64(real64 shape, real64 value, real64 tolerance, uint32 maximum_iterations, real64 *out) {
  BMathStatus status;
  real64      candidate;
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "%s", "gamma log kernel output must not be NULL");
  if (!blaze_numerics_is_finitef64(shape) || shape <= 0 || blaze_numerics_is_nanf64(value) || value < 0 || !blaze_numerics_is_finitef64(tolerance) ||
      tolerance <= 0 || tolerance >= 1) {
    return BMS_INVALID_ARGUMENT;
  }
  if (value == 0 || value > REAL64_MAX_VAL) {
    *out = -BLAZE_NUMERICS_INFINITY_F64;
    return BMS_SUCCESS;
  }
  status = b_numerics_gamma_log_prefactorf64(shape, value, tolerance, maximum_iterations, &candidate);
  if (status != BMS_SUCCESS) {
    return status;
  }
  *out = candidate;
  return BMS_SUCCESS;
}

BMathStatus blaze_numerics_beta_log_kernelf64(real64 first_shape, real64 second_shape, real64 value, real64 tolerance, uint32 maximum_iterations,
                                              real64 *out) {
  BSpecialFunctionResult diagnostics;
  BMathStatus            status;
  real64                 log_beta;
  real64                 total;
  real64                 total_low;
  real64                 log_total;
  real64                 log_first_ratio;
  real64                 log_second_ratio;
  real64                 first_ratio;
  real64                 second_ratio;
  real64                 delta;
  real64                 complement;
  real64                 first_deviance;
  real64                 second_deviance;
  real64                 candidate;
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "%s", "beta log kernel output must not be NULL");
  if (!blaze_numerics_is_finitef64(first_shape) || first_shape <= 0 || !blaze_numerics_is_finitef64(second_shape) || second_shape <= 0 ||
      !blaze_numerics_is_finitef64(value) || value < 0 || value > 1 || !blaze_numerics_is_finitef64(tolerance) || tolerance <= 0 || tolerance >= 1) {
    return BMS_INVALID_ARGUMENT;
  }
  if (value == 0 || value == 1) {
    *out = -BLAZE_NUMERICS_INFINITY_F64;
    return BMS_SUCCESS;
  }
  if (first_shape < 8 || second_shape < 8) {
    status = blaze_numerics_log_betaf64(first_shape, second_shape, &log_beta);
    if (status != BMS_SUCCESS) {
      return status;
    }
    candidate = (first_shape * blaze_numerics_logf64(value)) + (second_shape * blaze_numerics_log1pf64(-value)) - log_beta;
  } else {
    total = first_shape + second_shape;
    if (!blaze_numerics_is_finitef64(total)) {
      return BMS_NONFINITE;
    }
    total_low = first_shape >= second_shape ? (first_shape - total) + second_shape : (second_shape - total) + first_shape;
    log_total = blaze_numerics_logf64(total) + blaze_numerics_log1pf64(total_low / total);
    if (first_shape >= second_shape) {
      log_first_ratio  = blaze_numerics_log1pf64(-(second_shape / total) / (1 + (total_low / total)));
      log_second_ratio = blaze_numerics_logf64(second_shape) - log_total;
    } else {
      log_second_ratio = blaze_numerics_log1pf64(-(first_shape / total) / (1 + (total_low / total)));
      log_first_ratio  = blaze_numerics_logf64(first_shape) - log_total;
    }
    complement = 1 - value;
    if (value <= (real64)0.5) {
      delta = blaze_numerics_fmaf64(value, total, -first_shape) + (value * total_low);
    } else {
      delta = blaze_numerics_fmaf64(-complement, total, second_shape) - (complement * total_low);
    }
    first_ratio  = delta / first_shape;
    second_ratio = -delta / second_shape;
    if (blaze_numerics_fabsf64(first_ratio) <= (real64)0.25) {
      status = blaze_numerics_log1p_minus_xf64(first_ratio, tolerance, maximum_iterations, &first_deviance, &diagnostics);
      if (status != BMS_SUCCESS) {
        return status;
      }
    } else {
      first_deviance = blaze_numerics_logf64(value) - log_first_ratio - first_ratio;
    }
    if (blaze_numerics_fabsf64(second_ratio) <= (real64)0.25) {
      status = blaze_numerics_log1p_minus_xf64(second_ratio, tolerance, maximum_iterations, &second_deviance, &diagnostics);
      if (status != BMS_SUCCESS) {
        return status;
      }
    } else {
      second_deviance = blaze_numerics_log1pf64(-value) - log_second_ratio - second_ratio;
    }
    candidate = (first_shape * first_deviance) + (second_shape * second_deviance) +
                ((real64)0.5 * (log_first_ratio + log_second_ratio + log_total - blaze_numerics_logf64(BLAZE_NUMERICS_TAU_F64))) -
                b_numerics_stirling_correctionf64(1 / first_shape) - b_numerics_stirling_correctionf64(1 / second_shape) +
                b_numerics_stirling_correctionf64((1 / total) / (1 + (total_low / total)));
  }
  if (!blaze_numerics_is_finitef64(candidate)) {
    return BMS_NONFINITE;
  }
  *out = candidate;
  return BMS_SUCCESS;
}

BMathStatus blaze_numerics_log_ratiof32(real32 numerator, real32 denominator, real32 *out) {
  real32 ratio;
  real32 value;
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "%s", "log ratio output must not be NULL");
  if (!blaze_numerics_is_finitef32(numerator) || numerator <= 0 || !blaze_numerics_is_finitef32(denominator) || denominator <= 0) {
    return BMS_INVALID_ARGUMENT;
  }
  ratio = numerator / denominator;
  if (ratio >= (real32)0.5 && ratio <= 2) {
    value = blaze_numerics_log1pf32((numerator - denominator) / denominator);
  } else {
    value = blaze_numerics_logf32(numerator) - blaze_numerics_logf32(denominator);
  }
  *out = value;
  return BMS_SUCCESS;
}

BMathStatus blaze_numerics_log_ratiof64(real64 numerator, real64 denominator, real64 *out) {
  real64 ratio;
  real64 value;
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "%s", "log ratio output must not be NULL");
  if (!blaze_numerics_is_finitef64(numerator) || numerator <= 0 || !blaze_numerics_is_finitef64(denominator) || denominator <= 0) {
    return BMS_INVALID_ARGUMENT;
  }
  ratio = numerator / denominator;
  if (ratio >= (real64)0.5 && ratio <= 2) {
    value = blaze_numerics_log1pf64((numerator - denominator) / denominator);
  } else {
    value = blaze_numerics_logf64(numerator) - blaze_numerics_logf64(denominator);
  }
  *out = value;
  return BMS_SUCCESS;
}
