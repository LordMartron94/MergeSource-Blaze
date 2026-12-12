#include <nexus.h>

#include <blaze.h>

#include "../blaze_processes.h"

/* Adds a term to a sum, keeping what rounding would drop. */
static void b_series_accumulate(real64 *sum, real64 *lost, real64 term) {
  real64 next = *sum + term;

  if (blaze_numerics_fabsf64(*sum) >= blaze_numerics_fabsf64(term)) {
    *lost += (*sum - next) + term;
  } else {
    *lost += (term - next) + *sum;
  }

  *sum = next;
}

BMathStatus blaze_series_moving_average(const real64 *values, size_t count, size_t window, real64 *out) {
  real64 sum  = 0;
  real64 lost = 0;
  size_t index;

  NEXUS_PROGRAM_PRECONDITION(values != NULL && out != NULL, "%s", "average arguments must not be NULL");

  if (window == 0 || window > count) {
    return BMS_INVALID_ARGUMENT;
  }

  for (index = 0; index < window; index++) {
    b_series_accumulate(&sum, &lost, values[index]);
  }

  out[0] = (sum + lost) / (real64)window;

  /* One value enters and one leaves; the compensation stops the running sum drifting. */
  for (index = window; index < count; index++) {
    b_series_accumulate(&sum, &lost, values[index]);
    b_series_accumulate(&sum, &lost, -values[index - window]);
    out[index - window + 1U] = (sum + lost) / (real64)window;
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_series_exponential_average(const real64 *values, size_t count, real64 weight, real64 *out) {
  real64 average;
  size_t index;

  NEXUS_PROGRAM_PRECONDITION(values != NULL && out != NULL, "%s", "average arguments must not be NULL");

  if (count == 0 || !(weight > 0 && weight <= 1)) {
    return BMS_INVALID_ARGUMENT;
  }

  average = values[0];
  out[0]  = average;

  for (index = 1; index < count; index++) {
    average += weight * (values[index] - average);
    out[index] = average;
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_series_difference(const real64 *values, size_t count, size_t lag, real64 *out) {
  size_t index;

  NEXUS_PROGRAM_PRECONDITION(values != NULL && out != NULL, "%s", "difference arguments must not be NULL");

  if (lag == 0 || lag >= count) {
    return BMS_INVALID_ARGUMENT;
  }

  for (index = 0; index < count - lag; index++) {
    out[index] = values[index + lag] - values[index];
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_series_autocorrelation(const real64 *values, size_t count, size_t maximum_lag, real64 *out, real64 *workspace) {
  real64 mean;
  real64 variance;
  size_t lag;
  size_t index;

  NEXUS_PROGRAM_PRECONDITION(values != NULL && out != NULL && workspace != NULL, "%s", "correlation arguments must not be NULL");

  if (count == 0 || maximum_lag >= count) {
    return BMS_INVALID_ARGUMENT;
  }

  mean = blaze_kernel_sumf64(values, count) / (real64)count;

  for (index = 0; index < count; index++) {
    workspace[index] = values[index] - mean;
  }

  variance = blaze_kernel_dotf64(workspace, workspace, count);

  if (!(variance > 0) || !blaze_numerics_is_finitef64(variance)) {
    return BMS_NONFINITE;
  }

  out[0] = 1;

  for (lag = 1; lag <= maximum_lag; lag++) {
    out[lag] = blaze_kernel_dotf64(workspace, workspace + lag, count - lag) / variance;
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_series_autoregression_fit(const real64 *autocorrelations, size_t order, real64 *out_coefficients, real64 *out_partial,
                                            real64 *out_noise_share) {
  real64 share = 1;
  size_t length;

  NEXUS_PROGRAM_PRECONDITION(autocorrelations != NULL && out_coefficients != NULL && out_noise_share != NULL, "%s",
                             "autoregression arguments must not be NULL");

  if (order == 0) {
    return BMS_INVALID_ARGUMENT;
  }

  if (!(autocorrelations[0] > 0)) {
    return BMS_NOT_POSITIVE_DEFINITE;
  }

  for (length = 1; length <= order; length++) {
    real64 remainder = autocorrelations[length];
    real64 reflection;
    size_t index;

    for (index = 1; index < length; index++) {
      remainder -= out_coefficients[index - 1U] * autocorrelations[length - index];
    }

    reflection = remainder / (share * autocorrelations[0]);

    if (!(blaze_numerics_fabsf64(reflection) < 1)) {
      return BMS_NOT_POSITIVE_DEFINITE;
    }

    /* The coefficients are updated from both ends at once, in place. */
    for (index = 0; index < (length - 1U) / 2U; index++) {
      real64 low  = out_coefficients[index];
      real64 high = out_coefficients[length - 2U - index];

      out_coefficients[index]               = low - (reflection * high);
      out_coefficients[length - 2U - index] = high - (reflection * low);
    }

    if ((length - 1U) % 2U == 1U) {
      out_coefficients[(length - 2U) / 2U] *= 1 - reflection;
    }

    out_coefficients[length - 1U] = reflection;
    share *= 1 - (reflection * reflection);

    if (out_partial != NULL) {
      out_partial[length - 1U] = reflection;
    }
  }

  *out_noise_share = share;

  return BMS_SUCCESS;
}
