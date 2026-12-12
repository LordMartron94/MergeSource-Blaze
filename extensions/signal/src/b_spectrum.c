#include <nexus.h>

#include <blaze.h>

#include "../blaze_signal.h"
#include "./b_internal.h"

size_t blaze_spectrum_workspace_count_get(const BFourierPlan *plan) {
  BFourierKind kind;
  size_t       length;

  NEXUS_PROGRAM_PRECONDITION(plan != NULL, "%s", "plan must not be NULL");

  length = blaze_fourier_plan_length_get(plan, &kind);

  /* A windowed segment, its spectrum and the transform's scratch. */
  return length + (2U * ((length / 2U) + 1U)) + (2U * blaze_fourier_scratch_count_get(plan));
}

BMathStatus blaze_spectrum_power_estimate(const BFourierPlan *plan, const real64 *signal, size_t count, const real64 *window, size_t overlap,
                                          real64 sample_rate, real64 *workspace, size_t workspace_count, real64 *out) {
  BFourierKind kind;
  BComplexf64 *spectrum;
  BComplexf64 *scratch;
  size_t       length;
  size_t       bins;
  size_t       step;
  size_t       segments = 0;
  size_t       start;
  size_t       index;
  real64       power = 0;
  real64       scale;

  NEXUS_PROGRAM_PRECONDITION(plan != NULL && signal != NULL && window != NULL && workspace != NULL && out != NULL, "%s",
                             "spectrum arguments must not be NULL");

  length = blaze_fourier_plan_length_get(plan, &kind);

  if (kind != BFK_REAL || overlap >= length || count < length || !(sample_rate > 0)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (workspace_count < blaze_spectrum_workspace_count_get(plan)) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  for (index = 0; index < length; index++) {
    power += window[index] * window[index];
  }

  if (!(power > 0)) {
    return BMS_INVALID_ARGUMENT;
  }

  bins     = (length / 2U) + 1U;
  step     = length - overlap;
  spectrum = (BComplexf64 *)(void *)(workspace + length);
  scratch  = spectrum + bins;
  nexus_memory_bytes_clear(out, bins * NEXUS_SIZEOF(real64));

  for (start = 0; start + length <= count; start += step) {
    real64      mean = blaze_kernel_sumf64(signal + start, length) / (real64)length;
    BMathStatus status;

    for (index = 0; index < length; index++) {
      workspace[index] = (signal[start + index] - mean) * window[index];
    }

    status = blaze_fourier_real_transform(plan, workspace, spectrum, scratch);

    if (status != BMS_SUCCESS) {
      return status;
    }

    for (index = 0; index < bins; index++) {
      out[index] += blaze_complexf64_abs_squared(spectrum[index]);
    }

    segments++;
  }

  scale = 1 / (sample_rate * power * (real64)segments);

  /* One sided: every bin but 0 and the Nyquist frequency stands for two. */
  for (index = 0; index < bins; index++) {
    boolean single = (boolean)(index == 0 || (length % 2U == 0 && index == bins - 1U));

    out[index] *= single ? scale : 2 * scale;
  }

  return BMS_SUCCESS;
}
