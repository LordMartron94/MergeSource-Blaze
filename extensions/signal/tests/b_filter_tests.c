#include <nexus.h>

#include <blaze.h>

#include "../blaze_signal.h"

#define CHECK(condition) NEXUS_PROGRAM_ASSERT_ALWAYS((condition), "%s", #condition)

static boolean b_test_near(real64 value, real64 expected) {
  return (boolean)(blaze_numerics_fabsf64(value - expected) <= 1.0e-12);
}

static void b_test_windows(void) {
  real64 window[5];

  CHECK(blaze_window_values_compute(BWK_HANN, 0, 5U, FALSE, window) == BMS_SUCCESS && window[0] == 0 && window[2] == 1);
  CHECK(blaze_window_values_compute(BWK_HANN, 0, 4U, TRUE, window) == BMS_SUCCESS && b_test_near(window[1], 0.5) && window[2] == 1);
  CHECK(blaze_window_values_compute(BWK_KAISER, 0, 5U, FALSE, window) == BMS_SUCCESS && window[0] == 1 && window[3] == 1);
  CHECK(blaze_window_values_compute(BWK_HAMMING, 0, 1U, FALSE, window) == BMS_SUCCESS && window[0] == 1);
  CHECK(blaze_window_values_compute(BWK_KAISER, -1, 5U, FALSE, window) == BMS_INVALID_ARGUMENT);
}

static void b_test_fir(void) {
  static const real64 in[6] = {1, 2, 3, 4, 5, 6};
  real64              window[31];
  real64              taps[31];
  real64              whole[6];
  real64              pieces[6];
  real64              history[2] = {0, 0};
  real64              total      = 0;
  size_t              index;

  CHECK(blaze_window_values_compute(BWK_HAMMING, 0, 31U, FALSE, window) == BMS_SUCCESS);
  CHECK(blaze_filter_fir_design(BFB_LOWPASS, 0.25, 0, window, 31U, taps) == BMS_SUCCESS);

  for (index = 0; index < 31U; index++) {
    total += taps[index];
    CHECK(b_test_near(taps[index], taps[30U - index]));
  }

  CHECK(b_test_near(total, 1));
  CHECK(blaze_filter_fir_design(BFB_HIGHPASS, 0.25, 0, window, 30U, taps) == BMS_INVALID_ARGUMENT);

  /* Filtering in blocks of 1, 4 and 1 matches filtering at once. */
  CHECK(blaze_filter_fir_apply(taps, 3U, NULL, in, 6U, whole) == BMS_SUCCESS);
  CHECK(blaze_filter_fir_apply(taps, 3U, history, in, 1U, pieces) == BMS_SUCCESS);
  CHECK(blaze_filter_fir_apply(taps, 3U, history, in + 1, 4U, pieces + 1) == BMS_SUCCESS);
  CHECK(blaze_filter_fir_apply(taps, 3U, history, in + 5, 1U, pieces + 5) == BMS_SUCCESS);

  for (index = 0; index < 6U; index++) {
    CHECK(b_test_near(whole[index], pieces[index]));
  }

  CHECK(history[0] == 5 && history[1] == 6);
}

static void b_test_butterworth(void) {
  BFilterSection sections[4];
  real64         state[8] = {0};
  real64         step[400];
  size_t         count;
  size_t         index;

  CHECK(blaze_filter_butterworth_design(BFB_LOWPASS, 5U, 0.2, 0, sections, 2U, &count) == BMS_WORKSPACE_TOO_SMALL);
  CHECK(blaze_filter_butterworth_design(BFB_LOWPASS, 5U, 0.2, 0, sections, 4U, &count) == BMS_SUCCESS && count == 3U);

  for (index = 0; index < 400U; index++) {
    step[index] = 1;
  }

  /* A lowpass passes a constant unchanged once it has settled; a highpass removes it. */
  CHECK(blaze_filter_sections_apply(sections, count, state, step, 400U, step) == BMS_SUCCESS);
  CHECK(blaze_numerics_fabsf64(step[399] - 1) < 1.0e-9);
  CHECK(blaze_filter_butterworth_design(BFB_HIGHPASS, 4U, 0.3, 0, sections, 4U, &count) == BMS_SUCCESS && count == 2U);

  for (index = 0; index < 400U; index++) {
    step[index] = 1;
  }

  nexus_memory_bytes_clear(state, NEXUS_SIZEOF(state));
  CHECK(blaze_filter_sections_apply(sections, count, state, step, 400U, step) == BMS_SUCCESS);
  CHECK(blaze_numerics_fabsf64(step[399]) < 1.0e-9);
  CHECK(blaze_filter_butterworth_design(BFB_BANDPASS, 3U, 0.3, 0.2, sections, 4U, &count) == BMS_INVALID_ARGUMENT);
}

int main(void) {
  b_test_windows();
  b_test_fir();
  b_test_butterworth();

  return 0;
}
