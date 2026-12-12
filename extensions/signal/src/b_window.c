#include <nexus.h>

#include <blaze.h>

#include "../blaze_signal.h"

/* The cosine sum a0 - a1 cos t + a2 cos 2t - a3 cos 3t of each cosine window. */
static real64 b_window_cosine_sum(const real64 *weights, real64 angle) {
  return weights[0] - (weights[1] * blaze_numerics_cosf64(angle)) + (weights[2] * blaze_numerics_cosf64(2 * angle)) -
         (weights[3] * blaze_numerics_cosf64(3 * angle));
}

BMathStatus blaze_window_values_compute(BWindowKind kind, real64 parameter, size_t count, boolean periodic, real64 *out) {
  static const real64 hann[4]     = {0.5, 0.5, 0, 0};
  static const real64 hamming[4]  = {0.54, 0.46, 0, 0};
  static const real64 blackman[4] = {0.42, 0.5, 0.08, 0};
  static const real64 harris[4]   = {0.35875, 0.48829, 0.14128, 0.01168};
  const real64       *weights     = NULL;
  real64              span;
  real64              peak = 1;
  size_t              index;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "%s", "window output must not be NULL");

  if (count == 0 || kind < BWK_RECTANGULAR || kind > BWK_KAISER || (kind == BWK_KAISER && !(parameter >= 0))) {
    return BMS_INVALID_ARGUMENT;
  }

  if (count == 1U) {
    out[0] = 1;
    return BMS_SUCCESS;
  }

  span = (real64)(periodic ? count : count - 1U);

  if (kind == BWK_HANN) {
    weights = hann;
  } else if (kind == BWK_HAMMING) {
    weights = hamming;
  } else if (kind == BWK_BLACKMAN) {
    weights = blackman;
  } else if (kind == BWK_BLACKMAN_HARRIS) {
    weights = harris;
  } else if (kind == BWK_KAISER) {
    peak = blaze_numerics_bessel_i0f64(parameter);
  }

  for (index = 0; index < count; index++) {
    real64 position = (real64)index / span;

    if (weights != NULL) {
      out[index] = b_window_cosine_sum(weights, BLAZE_NUMERICS_TAU_F64 * position);
    } else if (kind == BWK_BARTLETT) {
      out[index] = 1 - blaze_numerics_fabsf64((2 * position) - 1);
    } else if (kind == BWK_KAISER) {
      real64 offset = (2 * position) - 1;

      out[index] = blaze_numerics_bessel_i0f64(parameter * blaze_numerics_sqrtf64(blaze_numerics_fmaxf64(0, 1 - (offset * offset)))) / peak;
    } else {
      out[index] = 1;
    }
  }

  return BMS_SUCCESS;
}
