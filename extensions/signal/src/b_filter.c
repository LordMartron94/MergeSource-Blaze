#include <nexus.h>

#include <blaze.h>

#include "../blaze_signal.h"

static boolean b_filter_band_is_valid(BFilterBand band, real64 low, real64 high) {
  if (band < BFB_LOWPASS || band > BFB_BANDSTOP || !(low > 0 && low < 1)) {
    return FALSE;
  }

  return (boolean)(band == BFB_LOWPASS || band == BFB_HIGHPASS || (high > low && high < 1));
}

BMathStatus blaze_filter_fir_design(BFilterBand band, real64 low, real64 high, const real64 *window, size_t count, real64 *taps) {
  real64 center;
  real64 reference = 0; /* the frequency whose gain is made 1 */
  real64 gain      = 0;
  size_t index;

  NEXUS_PROGRAM_PRECONDITION(window != NULL && taps != NULL, "%s", "filter arguments must not be NULL");

  if (count == 0 || !b_filter_band_is_valid(band, low, high) || ((band == BFB_HIGHPASS || band == BFB_BANDSTOP) && count % 2U == 0)) {
    return BMS_INVALID_ARGUMENT;
  }

  center = 0.5 * (real64)(count - 1U);

  if (band == BFB_HIGHPASS) {
    reference = 1;
  } else if (band == BFB_BANDPASS) {
    reference = 0.5 * (low + high);
  }

  for (index = 0; index < count; index++) {
    real64 offset = (real64)index - center;
    real64 lower  = low * blaze_numerics_sincf64(low * offset);
    real64 value  = lower;

    if (band == BFB_HIGHPASS) {
      value = blaze_numerics_sincf64(offset) - lower;
    } else if (band != BFB_LOWPASS) {
      value = (high * blaze_numerics_sincf64(high * offset)) - lower;

      if (band == BFB_BANDSTOP) {
        value = blaze_numerics_sincf64(offset) - value;
      }
    }

    taps[index] = value * window[index];
    gain += taps[index] * blaze_numerics_cosf64(BLAZE_NUMERICS_PI_F64 * offset * reference);
  }

  if (!(blaze_numerics_fabsf64(gain) > 0)) {
    return BMS_INVALID_ARGUMENT;
  }

  for (index = 0; index < count; index++) {
    taps[index] /= gain;
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_filter_fir_apply(const real64 *taps, size_t tap_count, real64 *history, const real64 *in, size_t count, real64 *out) {
  size_t past;
  size_t tap;

  NEXUS_PROGRAM_PRECONDITION(taps != NULL && in != NULL && out != NULL, "%s", "filter arguments must not be NULL");

  if (tap_count == 0 || in == out) {
    return BMS_INVALID_ARGUMENT;
  }

  past = tap_count - 1U;
  nexus_memory_bytes_clear(out, count * NEXUS_SIZEOF(real64));

  for (tap = 0; tap < tap_count && tap < count; tap++) {
    blaze_kernel_add_scaledf64(taps[tap], in, out + tap, count - tap);
  }

  if (history == NULL) {
    return BMS_SUCCESS;
  }

  /* The first outputs also reach back before the block: history[past + n - tap] is in[n - tap]. */
  for (tap = 1; tap < tap_count; tap++) {
    size_t reach = tap < count ? tap : count;

    blaze_kernel_add_scaledf64(taps[tap], history + (past - tap), out, reach);
  }

  if (count >= past) {
    nexus_memory_bytes_copy(in + (count - past), history, past * NEXUS_SIZEOF(real64));
  } else {
    size_t index;

    for (index = 0; index + count < past; index++) {
      history[index] = history[index + count];
    }

    nexus_memory_bytes_copy(in, history + (past - count), count * NEXUS_SIZEOF(real64));
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_filter_sections_apply(const BFilterSection *sections, size_t section_count, real64 *state, const real64 *in, size_t count,
                                        real64 *out) {
  size_t section;
  size_t index;

  NEXUS_PROGRAM_PRECONDITION(sections != NULL && state != NULL && in != NULL && out != NULL, "%s", "filter arguments must not be NULL");

  for (section = 0; section < section_count; section++) {
    if (sections[section].a0 != 1) {
      return BMS_INVALID_ARGUMENT;
    }
  }

  if (in != out) {
    nexus_memory_bytes_copy(in, out, count * NEXUS_SIZEOF(real64));
  }

  /* Each section runs over the whole block, its two state values in registers. */
  for (section = 0; section < section_count; section++) {
    BFilterSection filter = sections[section];
    real64         first  = state[2U * section];
    real64         second = state[(2U * section) + 1U];

    for (index = 0; index < count; index++) {
      real64 value  = out[index];
      real64 result = (filter.b0 * value) + first;

      first      = (filter.b1 * value) - (filter.a1 * result) + second;
      second     = (filter.b2 * value) - (filter.a2 * result);
      out[index] = result;
    }

    state[2U * section]        = first;
    state[(2U * section) + 1U] = second;
  }

  return BMS_SUCCESS;
}

/* A section's denominator for one conjugate pair of poles, or for up to two real ones. */
typedef struct BFilterPoles {
  real64 a1;
  real64 a2;
  real64 radius; /* of the pole nearest the unit circle */
  uint32 count;
} BFilterPoles;

/* Bilinear transform with the sampling rate the cutoffs are warped for. */
static BComplexf64 b_filter_pole_map(BComplexf64 pole) {
  return blaze_complexf64_div(blaze_complexf64_make(4 + pole.real, pole.imaginary), blaze_complexf64_make(4 - pole.real, -pole.imaginary));
}

BMathStatus blaze_filter_butterworth_design(BFilterBand band, uint32 order, real64 low, real64 high, BFilterSection *sections, size_t capacity,
                                            size_t *out_count) {
  BFilterPoles pairs[BLAZE_FILTER_ORDER_LIMIT];
  real64       reals[2U * BLAZE_FILTER_ORDER_LIMIT];
  BComplexf64  gain;
  real64       warped;
  real64       upper      = 0;
  real64       width      = 0;
  real64       middle     = 0;
  real64       zero_b1    = 0;
  real64       zero_b2    = 0;
  uint32       pair_count = 0;
  uint32       real_count = 0;
  uint32       needed;
  uint32       index;
  boolean      banded;

  NEXUS_PROGRAM_PRECONDITION(sections != NULL && out_count != NULL, "%s", "filter arguments must not be NULL");

  if (order == 0 || order > BLAZE_FILTER_ORDER_LIMIT || !b_filter_band_is_valid(band, low, high)) {
    return BMS_INVALID_ARGUMENT;
  }

  banded = (boolean)(band == BFB_BANDPASS || band == BFB_BANDSTOP);
  needed = banded ? order : (order + 1U) / 2U;

  if (capacity < needed) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  /* Cutoffs are warped so that the bilinear transform puts them back where asked. */
  warped = 4 * blaze_numerics_tanf64(0.5 * BLAZE_NUMERICS_PI_F64 * low);

  if (banded) {
    upper  = 4 * blaze_numerics_tanf64(0.5 * BLAZE_NUMERICS_PI_F64 * high);
    width  = upper - warped;
    middle = blaze_numerics_sqrtf64(warped * upper);
  }

  gain = blaze_complexf64_make(1, 0);

  for (index = 0; index < order; index++) {
    /* The prototype's poles are spread evenly over the left half of the unit circle. */
    int64       turn  = (2 * (int64)index) + 1 - (int64)order;
    BComplexf64 basis = blaze_complexf64_polar(-1, BLAZE_NUMERICS_PI_F64 * (real64)turn / (2 * (real64)order));
    BComplexf64 analog[2];
    uint32      found = 1;
    uint32      which;

    if (turn == 0) {
      basis = blaze_complexf64_make(-1, 0);
    }

    if (band == BFB_LOWPASS) {
      analog[0] = blaze_complexf64_scale(basis, warped);
    } else if (band == BFB_HIGHPASS) {
      analog[0] = blaze_complexf64_div(blaze_complexf64_make(warped, 0), basis);
    } else {
      BComplexf64 half =
          band == BFB_BANDPASS ? blaze_complexf64_scale(basis, 0.5 * width) : blaze_complexf64_div(blaze_complexf64_make(0.5 * width, 0), basis);
      BComplexf64 root = blaze_complexf64_sqrt(blaze_complexf64_sub(blaze_complexf64_mul(half, half), blaze_complexf64_make(middle * middle, 0)));

      analog[0] = blaze_complexf64_add(half, root);
      analog[1] = blaze_complexf64_sub(half, root);
      found     = 2;
    }

    /* The gain's factor for this prototype pole, kept near 1 so that nothing overflows. */
    if (band == BFB_LOWPASS) {
      gain = blaze_complexf64_scale(gain, warped);
    } else if (band == BFB_HIGHPASS) {
      gain = blaze_complexf64_scale(gain, 4);
    } else if (band == BFB_BANDPASS) {
      gain = blaze_complexf64_scale(gain, width * 4);
    } else {
      gain = blaze_complexf64_scale(gain, 16 + (middle * middle));
    }

    for (which = 0; which < found; which++) {
      BComplexf64 pole = b_filter_pole_map(analog[which]);

      gain = blaze_complexf64_div(gain, blaze_complexf64_make(4 - analog[which].real, -analog[which].imaginary));

      if (blaze_numerics_fabsf64(pole.imaginary) <= 1.0e-14) {
        reals[real_count] = pole.real;
        real_count++;
      } else if (pole.imaginary > 0) {
        /* Its conjugate is another of the poles and belongs to the same section. */
        pairs[pair_count].a1     = -2 * pole.real;
        pairs[pair_count].a2     = blaze_complexf64_abs_squared(pole);
        pairs[pair_count].radius = blaze_complexf64_abs(pole);
        pairs[pair_count].count  = 2;
        pair_count++;
      }
    }
  }

  for (index = 0; index < real_count && pair_count < needed; index += 2U) {
    BFilterPoles *pair = &pairs[pair_count];

    pair->count  = index + 1U < real_count ? 2U : 1U;
    pair->a1     = pair->count == 2U ? -(reals[index] + reals[index + 1U]) : -reals[index];
    pair->a2     = pair->count == 2U ? reals[index] * reals[index + 1U] : 0;
    pair->radius = blaze_numerics_fabsf64(reals[index]);

    if (pair->count == 2U) {
      pair->radius = blaze_numerics_fmaxf64(pair->radius, blaze_numerics_fabsf64(reals[index + 1U]));
    }

    pair_count++;
  }

  if (pair_count != needed) {
    return BMS_ROUNDOFF;
  }

  /* Sharpest poles last, so that no section amplifies what a later one removes. */
  for (index = 1; index < pair_count; index++) {
    BFilterPoles moved = pairs[index];
    uint32       at    = index;

    for (; at > 0 && pairs[at - 1U].radius > moved.radius; at--) {
      pairs[at] = pairs[at - 1U];
    }

    pairs[at] = moved;
  }

  if (band == BFB_LOWPASS) {
    zero_b1 = 2;
    zero_b2 = 1;
  } else if (band == BFB_HIGHPASS) {
    zero_b1 = -2;
    zero_b2 = 1;
  } else if (band == BFB_BANDPASS) {
    zero_b1 = 0;
    zero_b2 = -1;
  } else {
    zero_b1 = -2 * (16 - (middle * middle)) / (16 + (middle * middle));
    zero_b2 = 1;
  }

  for (index = 0; index < pair_count; index++) {
    BFilterSection *section = &sections[index];

    section->b0 = 1;
    section->b1 = zero_b1;
    section->b2 = zero_b2;
    section->a0 = 1;
    section->a1 = pairs[index].a1;
    section->a2 = pairs[index].a2;

    /* A lone pole takes a lone zero. */
    if (pairs[index].count == 1U) {
      section->b1 = band == BFB_LOWPASS ? 1 : -1;
      section->b2 = 0;
    }
  }

  sections[0].b0 *= gain.real;
  sections[0].b1 *= gain.real;
  sections[0].b2 *= gain.real;
  *out_count = pair_count;

  return BMS_SUCCESS;
}
