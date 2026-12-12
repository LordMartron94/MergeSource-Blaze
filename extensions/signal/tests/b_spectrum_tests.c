#include <nexus.h>

#include <blaze.h>

#include "../blaze_signal.h"

#define CHECK(condition) NEXUS_PROGRAM_ASSERT_ALWAYS((condition), "%s", #condition)

/* A sinusoid of amplitude 2 has mean square 2; the density integrates to it. */
int main(void) {
  static real64 memory[1024];
  static real64 signal[4096];
  static real64 window[256];
  static real64 workspace[2048];
  static real64 density[129];
  BFourierPlan *plan;
  real64        total = 0;
  size_t        index;
  size_t        peak = 0;

  for (index = 0; index < 4096U; index++) {
    signal[index] = 2 * blaze_numerics_sinf64(BLAZE_NUMERICS_TAU_F64 * 32 * (real64)index / 256);
  }

  CHECK(blaze_window_values_compute(BWK_HANN, 0, 256U, TRUE, window) == BMS_SUCCESS);
  CHECK(blaze_fourier_plan_create(memory, NEXUS_SIZEOF(memory), BFK_REAL, 256U, &plan) == BMS_SUCCESS);
  CHECK(blaze_spectrum_workspace_count_get(plan) <= 2048U);
  CHECK(blaze_spectrum_power_estimate(plan, signal, 4096U, window, 128U, 1000, workspace, 2048U, density) == BMS_SUCCESS);

  for (index = 0; index < 129U; index++) {
    total += density[index] * 1000.0 / 256;
    peak = density[index] > density[peak] ? index : peak;
  }

  CHECK(peak == 32U && blaze_numerics_fabsf64(total - 2) < 1.0e-9);
  CHECK(blaze_spectrum_power_estimate(plan, signal, 255U, window, 128U, 1000, workspace, 2048U, density) == BMS_INVALID_ARGUMENT);
  CHECK(blaze_spectrum_power_estimate(plan, signal, 4096U, window, 256U, 1000, workspace, 2048U, density) == BMS_INVALID_ARGUMENT);

  return 0;
}
