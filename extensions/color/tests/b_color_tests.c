#include <nexus.h>
#include <blaze.h>

#include "../blaze_color.h"

/* Sharma, Wu and Dalal's full 34-pair supplementary dataset, including hue wrap and zero chroma.
   Source: https://hajim.rochester.edu/ece/sites/gsharma/ciede2000/dataNprograms/ciede2000testdata.txt */
static const real64 b_color_vectors[][7] = {
    {50.0000, 2.6772, -79.7751, 50.0000, 0.0000, -82.7485, 2.0425},   {50.0000, 3.1571, -77.2803, 50.0000, 0.0000, -82.7485, 2.8615},
    {50.0000, 2.8361, -74.0200, 50.0000, 0.0000, -82.7485, 3.4412},   {50.0000, -1.3802, -84.2814, 50.0000, 0.0000, -82.7485, 1.0000},
    {50.0000, -1.1848, -84.8006, 50.0000, 0.0000, -82.7485, 1.0000},  {50.0000, -0.9009, -85.5211, 50.0000, 0.0000, -82.7485, 1.0000},
    {50.0000, 0.0000, 0.0000, 50.0000, -1.0000, 2.0000, 2.3669},      {50.0000, -1.0000, 2.0000, 50.0000, 0.0000, 0.0000, 2.3669},
    {50.0000, 2.4900, -0.0010, 50.0000, -2.4900, 0.0009, 7.1792},     {50.0000, 2.4900, -0.0010, 50.0000, -2.4900, 0.0010, 7.1792},
    {50.0000, 2.4900, -0.0010, 50.0000, -2.4900, 0.0011, 7.2195},     {50.0000, 2.4900, -0.0010, 50.0000, -2.4900, 0.0012, 7.2195},
    {50.0000, -0.0010, 2.4900, 50.0000, 0.0009, -2.4900, 4.8045},     {50.0000, -0.0010, 2.4900, 50.0000, 0.0010, -2.4900, 4.8045},
    {50.0000, -0.0010, 2.4900, 50.0000, 0.0011, -2.4900, 4.7461},     {50.0000, 2.5000, 0.0000, 50.0000, 0.0000, -2.5000, 4.3065},
    {50.0000, 2.5000, 0.0000, 73.0000, 25.0000, -18.0000, 27.1492},   {50.0000, 2.5000, 0.0000, 61.0000, -5.0000, 29.0000, 22.8977},
    {50.0000, 2.5000, 0.0000, 56.0000, -27.0000, -3.0000, 31.9030},   {50.0000, 2.5000, 0.0000, 58.0000, 24.0000, 15.0000, 19.4535},
    {50.0000, 2.5000, 0.0000, 50.0000, 3.1736, 0.5854, 1.0000},       {50.0000, 2.5000, 0.0000, 50.0000, 3.2972, 0.0000, 1.0000},
    {50.0000, 2.5000, 0.0000, 50.0000, 1.8634, 0.5757, 1.0000},       {50.0000, 2.5000, 0.0000, 50.0000, 3.2592, 0.3350, 1.0000},
    {60.2574, -34.0099, 36.2677, 60.4626, -34.1751, 39.4387, 1.2644}, {63.0109, -31.0961, -5.8663, 62.8187, -29.7946, -4.0864, 1.2630},
    {61.2901, 3.7196, -5.3901, 61.4292, 2.2480, -4.9620, 1.8731},     {35.0831, -44.1164, 3.7933, 35.0232, -40.0716, 1.5901, 1.8645},
    {22.7233, 20.0904, -46.6940, 23.0331, 14.9730, -42.5619, 2.0373}, {36.4612, 47.8580, 18.3852, 36.2715, 50.5065, 21.2231, 1.4146},
    {90.8027, -2.0831, 1.4410, 91.1528, -1.6435, 0.0447, 1.4441},     {90.9257, -0.5406, -0.9208, 88.6381, -0.8985, -0.7239, 1.5381},
    {6.7747, -0.2908, -2.4247, 5.8714, -0.0985, -2.2286, 0.6377},     {2.0776, 0.0795, -1.1350, 0.9033, -0.0636, -0.5514, 0.9082}};

#define B_COLOR_REQUIRE(condition)                                                                                                                   \
  do {                                                                                                                                               \
    if (!(condition)) {                                                                                                                              \
      (void)nexus_stdio_stderr_write_formatted("Blaze colour test failed at line %d: %s\n", __LINE__, #condition);                                   \
      return 1;                                                                                                                                      \
    }                                                                                                                                                \
  } while (0)

int main(void) {
  uint32 index;
  uint32 channel;
  uint32 white;
  real64 sample_a[3];
  real64 sample_b[3];
  real64 forward;
  real64 reverse;
  real64 components[4];
  real64 original[4];
  real64 restored[4];
  BColor color;
  BColor other;
  BColor result;

  for (index = 0; index < 34; index++) {
    for (channel = 0; channel < 3; channel++) {
      sample_a[channel] = b_color_vectors[index][channel];
      sample_b[channel] = b_color_vectors[index][channel + 3];
    }

    forward = blaze_color_lab_delta_e_2000_get(sample_a, sample_b);
    reverse = blaze_color_lab_delta_e_2000_get(sample_b, sample_a);
    B_COLOR_REQUIRE(blaze_numerics_fabsf64(forward - b_color_vectors[index][6]) < 0.00005);
    B_COLOR_REQUIRE(blaze_numerics_fabsf64(forward - reverse) < 1e-12);
  }

  B_COLOR_REQUIRE(blaze_color_srgb_luminance_get(0x000000FFU) == 0.0);
  B_COLOR_REQUIRE(blaze_numerics_fabsf64(blaze_color_srgb_luminance_get(0xFFFFFFFFU) - 1.0) < 1e-12);
  B_COLOR_REQUIRE(blaze_numerics_fabsf64(blaze_color_srgb_wcag_contrast_get(0x000000FFU, 0xFFFFFFFFU) - 21.0) < 1e-12);
  B_COLOR_REQUIRE(blaze_color_srgb_wcag_contrast_get(0x123456FFU, 0x123456FFU) == 1.0);
  B_COLOR_REQUIRE(blaze_numerics_fabsf64(blaze_color_srgb_apca_contrast_get(0x000000FFU, 0xFFFFFFFFU) - 106.04067321268862) < 1e-10);
  B_COLOR_REQUIRE(blaze_numerics_fabsf64(blaze_color_srgb_apca_contrast_get(0xFFFFFFFFU, 0x000000FFU) + 107.88473318309848) < 1e-10);
  B_COLOR_REQUIRE(blaze_color_srgb_apca_contrast_get(0x050505FFU, 0x050505FFU) == 0.0);
  B_COLOR_REQUIRE(blaze_color_srgb_composite(0xFF000080U, 0x0000FFFFU) == 0x80007FFFU);
  B_COLOR_REQUIRE(blaze_color_srgb_composite(0xABCDEF00U, 0x123456FFU) == 0x123456FFU);
  B_COLOR_REQUIRE(blaze_color_srgb_delta_e_2000_get(0xFFFFFFFFU, 0xFFFFFFFFU) == 0.0);
  B_COLOR_REQUIRE(blaze_color_srgb_delta_e_2000_get(0x000000FFU, 0x000000FFU) == 0.0);

  /* Every byte value, including transparent colours, survives the common value. */
  for (index = 0; index < 256; index++) {
    uint32 packed;

    packed = (index << 24U) | ((255U - index) << 16U) | (index << 8U) | index;
    blaze_color_from_rgba8(packed, &color);
    B_COLOR_REQUIRE(blaze_color_to_rgba8(&color) == packed);
  }

  blaze_color_from_hsl(210.0 * BLAZE_NUMERICS_RADIANS_PER_DEGREE_F64, 0.5, 0.4, 1.0, &color);
  B_COLOR_REQUIRE(blaze_color_to_rgba8(&color) == 0x336699FFU);
  blaze_color_from_hsl(-240.0 * BLAZE_NUMERICS_RADIANS_PER_DEGREE_F64, 1.0, 0.5, 0.5, &color);
  B_COLOR_REQUIRE(blaze_color_to_rgba8(&color) == 0x00FF0080U);
  blaze_color_from_hsv(240.0 * BLAZE_NUMERICS_RADIANS_PER_DEGREE_F64, 1.0, 1.0, 1.0, &color);
  B_COLOR_REQUIRE(blaze_color_to_rgba8(&color) == 0x0000FFFFU);
  blaze_color_from_hsv(0.0, 0.0, 0.5, 1.0, &color);
  B_COLOR_REQUIRE(blaze_color_to_rgba8(&color) == 0x808080FFU);
  blaze_color_from_hwb(0.0, 0.0, 0.0, 1.0, &color);
  B_COLOR_REQUIRE(blaze_color_to_rgba8(&color) == 0xFF0000FFU);
  blaze_color_from_hwb(0.0, 0.6, 0.6, 1.0, &color);
  B_COLOR_REQUIRE(blaze_color_to_rgba8(&color) == 0x808080FFU);
  blaze_color_from_rgba8(0xFF0000FFU, &color);
  blaze_color_to_lab(&color, BCW_D65, components);
  B_COLOR_REQUIRE(blaze_numerics_fabsf64(components[0] - 53.2408) < 0.001);
  B_COLOR_REQUIRE(blaze_numerics_fabsf64(components[1] - 80.0925) < 0.001);
  B_COLOR_REQUIRE(blaze_numerics_fabsf64(components[2] - 67.2032) < 0.001);
  blaze_color_from_lab(54.29, 80.8, 69.89, BCW_D50, 1.0, &color);
  B_COLOR_REQUIRE(blaze_color_to_rgba8(&color) == 0xFF0000FFU);
  blaze_color_from_lch(54.29, 106.84, 40.85 * BLAZE_NUMERICS_RADIANS_PER_DEGREE_F64, BCW_D50, 1.0, &color);
  B_COLOR_REQUIRE(blaze_color_to_rgba8(&color) == 0xFF0000FFU);
  blaze_color_from_oklab(0.62796, 0.22486, 0.12585, 1.0, &color);
  B_COLOR_REQUIRE(blaze_color_to_rgba8(&color) == 0xFF0000FFU);
  blaze_color_from_oklch(0.62796, 0.25768, 29.23 * BLAZE_NUMERICS_RADIANS_PER_DEGREE_F64, 1.0, &color);
  B_COLOR_REQUIRE(blaze_color_to_rgba8(&color) == 0xFF0000FFU);

  /* Non-byte components and alpha survive all representation boundaries. */
  for (index = 0; index < 125; index++) {
    uint32 blue_index;

    blue_index = index / 25U;
    blaze_color_from_srgb((real64)(index % 5) / 4.0, (real64)((index / 5) % 5) / 4.0, (real64)blue_index / 4.0, 0.371, &color);
    blaze_color_to_srgb(&color, original);
    blaze_color_to_srgb(&color, components);
    blaze_color_from_srgb(components[0], components[1], components[2], components[3], &other);
    blaze_color_to_srgb(&other, restored);

    for (channel = 0; channel < 4; channel++) {
      B_COLOR_REQUIRE(blaze_numerics_fabsf64(restored[channel] - original[channel]) < 0.00002);
    }

    blaze_color_to_linear_rgb(&color, components);
    blaze_color_from_linear_rgb(components[0], components[1], components[2], components[3], &other);
    blaze_color_to_srgb(&other, restored);

    for (channel = 0; channel < 4; channel++) {
      B_COLOR_REQUIRE(blaze_numerics_fabsf64(restored[channel] - original[channel]) < 0.00002);
    }

    blaze_color_to_hsl(&color, components);
    blaze_color_from_hsl(components[0], components[1], components[2], components[3], &other);
    blaze_color_to_srgb(&other, restored);

    for (channel = 0; channel < 4; channel++) {
      B_COLOR_REQUIRE(blaze_numerics_fabsf64(restored[channel] - original[channel]) < 0.00002);
    }

    blaze_color_to_hsv(&color, components);
    blaze_color_from_hsv(components[0], components[1], components[2], components[3], &other);
    blaze_color_to_srgb(&other, restored);

    for (channel = 0; channel < 4; channel++) {
      B_COLOR_REQUIRE(blaze_numerics_fabsf64(restored[channel] - original[channel]) < 0.00002);
    }

    blaze_color_to_hwb(&color, components);
    blaze_color_from_hwb(components[0], components[1], components[2], components[3], &other);
    blaze_color_to_srgb(&other, restored);

    for (channel = 0; channel < 4; channel++) {
      B_COLOR_REQUIRE(blaze_numerics_fabsf64(restored[channel] - original[channel]) < 0.00002);
    }

    blaze_color_to_lab(&color, BCW_D65, components);
    blaze_color_from_lab(components[0], components[1], components[2], BCW_D65, components[3], &other);
    blaze_color_to_srgb(&other, restored);

    for (channel = 0; channel < 4; channel++) {
      B_COLOR_REQUIRE(blaze_numerics_fabsf64(restored[channel] - original[channel]) < 0.00002);
    }

    blaze_color_to_lab(&color, BCW_D50, components);
    blaze_color_from_lab(components[0], components[1], components[2], BCW_D50, components[3], &other);
    blaze_color_to_srgb(&other, restored);

    for (channel = 0; channel < 4; channel++) {
      B_COLOR_REQUIRE(blaze_numerics_fabsf64(restored[channel] - original[channel]) < 0.00002);
    }

    blaze_color_to_lch(&color, BCW_D65, components);
    blaze_color_from_lch(components[0], components[1], components[2], BCW_D65, components[3], &other);
    blaze_color_to_srgb(&other, restored);

    for (channel = 0; channel < 4; channel++) {
      B_COLOR_REQUIRE(blaze_numerics_fabsf64(restored[channel] - original[channel]) < 0.00002);
    }

    blaze_color_to_lch(&color, BCW_D50, components);
    blaze_color_from_lch(components[0], components[1], components[2], BCW_D50, components[3], &other);
    blaze_color_to_srgb(&other, restored);

    for (channel = 0; channel < 4; channel++) {
      B_COLOR_REQUIRE(blaze_numerics_fabsf64(restored[channel] - original[channel]) < 0.00002);
    }

    blaze_color_to_oklab(&color, components);
    blaze_color_from_oklab(components[0], components[1], components[2], components[3], &other);
    blaze_color_to_srgb(&other, restored);

    for (channel = 0; channel < 4; channel++) {
      B_COLOR_REQUIRE(blaze_numerics_fabsf64(restored[channel] - original[channel]) < 0.00002);
    }

    blaze_color_to_oklch(&color, components);
    blaze_color_from_oklch(components[0], components[1], components[2], components[3], &other);
    blaze_color_to_srgb(&other, restored);

    for (channel = 0; channel < 4; channel++) {
      B_COLOR_REQUIRE(blaze_numerics_fabsf64(restored[channel] - original[channel]) < 0.00002);
    }
  }

  blaze_color_from_rgba8(0x33669980U, &color);
  blaze_color_to_hsl(&color, components);
  B_COLOR_REQUIRE(blaze_numerics_fabsf64(components[0] - (210.0 * BLAZE_NUMERICS_RADIANS_PER_DEGREE_F64)) < 1e-12);
  B_COLOR_REQUIRE(blaze_numerics_fabsf64(components[1] - 0.5) < 1e-12);
  B_COLOR_REQUIRE(blaze_numerics_fabsf64(components[2] - 0.4) < 1e-12);
  B_COLOR_REQUIRE(components[3] == 128.0 / 255.0);
  blaze_color_to_hsv(&color, components);
  B_COLOR_REQUIRE(blaze_numerics_fabsf64(components[1] - (2.0 / 3.0)) < 1e-12);
  B_COLOR_REQUIRE(blaze_numerics_fabsf64(components[2] - 0.6) < 1e-12);
  blaze_color_to_hwb(&color, components);
  B_COLOR_REQUIRE(blaze_numerics_fabsf64(components[1] - 0.2) < 1e-12);
  B_COLOR_REQUIRE(blaze_numerics_fabsf64(components[2] - 0.4) < 1e-12);

  /* Saturation near black must not divide by a cancellation-rounded zero. */
  blaze_color_from_srgb(1e-20, 2e-20, 4e-20, 0.0, &color);
  blaze_color_to_hsl(&color, components);
  B_COLOR_REQUIRE(blaze_numerics_fabsf64(components[1] - 0.6) < 1e-12);
  blaze_color_from_hsl(components[0], components[1], components[2], components[3], &other);
  blaze_color_to_srgb(&other, restored);
  B_COLOR_REQUIRE(blaze_numerics_fabsf64(restored[0] - 1e-20) < 1e-32);
  B_COLOR_REQUIRE(blaze_numerics_fabsf64(restored[2] - 4e-20) < 1e-32);

  /* Negative RGB uses sign-preserving transfer functions, without clipping. */
  blaze_color_from_srgb(1.7, -0.4, 0.50001, 0.37, &color);
  blaze_color_to_linear_rgb(&color, components);
  blaze_color_from_linear_rgb(components[0], components[1], components[2], components[3], &other);
  blaze_color_to_srgb(&other, restored);
  B_COLOR_REQUIRE(blaze_numerics_fabsf64(restored[0] - 1.7) < 1e-12);
  B_COLOR_REQUIRE(blaze_numerics_fabsf64(restored[1] + 0.4) < 1e-12);
  B_COLOR_REQUIRE(restored[3] == 0.37);
  B_COLOR_REQUIRE(blaze_color_to_rgba8(&color) == 0xFF00805EU);
  B_COLOR_REQUIRE(blaze_numerics_fabsf64(blaze_color_srgb_encode_get(0.2140411404) - 0.5) < 1e-6);
  B_COLOR_REQUIRE(blaze_color_srgb_encode_get(-0.001) < 0.0);

  for (white = 0; white < (uint32)BCW_COUNT; white++) {
    blaze_color_from_lab(60.0, 100.0, -90.0, (BColorWhite)white, 0.23, &color);
    blaze_color_to_lab(&color, (BColorWhite)white, components);
    B_COLOR_REQUIRE(blaze_numerics_fabsf64(components[0] - 60.0) < 0.0001);
    B_COLOR_REQUIRE(blaze_numerics_fabsf64(components[1] - 100.0) < 0.0001);
    B_COLOR_REQUIRE(blaze_numerics_fabsf64(components[2] + 90.0) < 0.0001);
    B_COLOR_REQUIRE(components[3] == 0.23);
  }

  blaze_color_from_lab(120.0, 0.0, 0.0, BCW_D65, 0.23, &color);
  blaze_color_to_lab(&color, BCW_D65, components);
  B_COLOR_REQUIRE(blaze_numerics_fabsf64(components[0] - 120.0) < 1e-8);
  blaze_color_from_oklab(-0.2, 0.1, -0.1, 0.23, &color);
  blaze_color_to_oklab(&color, components);
  B_COLOR_REQUIRE(blaze_numerics_fabsf64(components[0] + 0.2) < 1e-7);
  B_COLOR_REQUIRE(blaze_numerics_fabsf64(components[1] - 0.1) < 1e-7);
  B_COLOR_REQUIRE(blaze_numerics_fabsf64(components[2] + 0.1) < 1e-7);

  /* Floating metrics agree at byte boundaries and preserve finer differences. */
  blaze_color_from_rgba8(0x000000FFU, &color);
  blaze_color_from_rgba8(0xFFFFFFFFU, &other);
  B_COLOR_REQUIRE(blaze_color_luminance_get(&color) == 0.0);
  B_COLOR_REQUIRE(blaze_numerics_fabsf64(blaze_color_wcag_contrast_get(&color, &other) - 21.0) < 1e-12);
  B_COLOR_REQUIRE(blaze_numerics_fabsf64(blaze_color_apca_contrast_get(&color, &other) - 106.04067321268862) < 1e-10);
  B_COLOR_REQUIRE(blaze_numerics_fabsf64(blaze_color_apca_contrast_get(&other, &color) + 107.88473318309848) < 1e-10);
  B_COLOR_REQUIRE(blaze_color_delta_e_2000_get(&other, &other) == 0.0);
  blaze_color_from_srgb(0.5, 0.5, 0.5, 1.0, &color);
  blaze_color_from_srgb(0.50001, 0.5, 0.5, 1.0, &other);
  B_COLOR_REQUIRE(blaze_color_to_rgba8(&color) == blaze_color_to_rgba8(&other));
  B_COLOR_REQUIRE(blaze_color_delta_e_2000_get(&color, &other) > 0.0);
  B_COLOR_REQUIRE(blaze_color_luminance_get(&other) > blaze_color_luminance_get(&color));

  /* Source-over supports translucent backdrops and output aliasing. */
  blaze_color_from_srgb(1.0, 0.0, 0.0, 0.5, &color);
  blaze_color_from_srgb(0.0, 0.0, 1.0, 0.5, &other);
  blaze_color_composite(&color, &other, &result);
  blaze_color_to_srgb(&result, components);
  B_COLOR_REQUIRE(blaze_numerics_fabsf64(components[0] - (2.0 / 3.0)) < 1e-12);
  B_COLOR_REQUIRE(blaze_numerics_fabsf64(components[2] - (1.0 / 3.0)) < 1e-12);
  B_COLOR_REQUIRE(components[3] == 0.75);
  blaze_color_composite(&color, &other, &color);
  B_COLOR_REQUIRE(blaze_color_to_rgba8(&color) == blaze_color_to_rgba8(&result));
  blaze_color_from_rgba8(0xABCDEF00U, &color);
  blaze_color_composite(&color, &color, &color);
  B_COLOR_REQUIRE(blaze_color_to_rgba8(&color) == 0U);

  (void)nexus_stdio_stdout_write_cstring("Unified colour conversions, alpha, gamut, metrics and 34 CIEDE2000 vectors passed\n");

  return 0;
}
