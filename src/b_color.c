#include <nexus.h>
#include "../blaze.h"

/* Standards and reference vectors: W3C WCAG 2.2 relative luminance; Myndex APCA 0.0.98G-4g;
   Sharma, Wu and Dalal (2005), https://hajim.rochester.edu/ece/sites/gsharma/ciede2000/ . */

static real64 b_color_linear(uint32 channel) {
  real64 unit;

  unit = (real64)channel / 255.0;

  if (unit <= 0.04045) {
    return unit / 12.92;
  }

  return blaze_numerics_powf64((unit + 0.055) / 1.055, 2.4);
}

uint32 blaze_color_srgb_composite(uint32 foreground, uint32 background) {
  uint32 alpha;
  uint32 result;
  uint32 shift;
  uint32 channel;

  NEXUS_PROGRAM_PRECONDITION((background & 255U) == 255U, "Background must be opaque");

  alpha  = foreground & 255U;
  result = 255U;

  for (shift = 8; shift <= 24; shift += 8) {
    channel = ((((foreground >> shift) & 255U) * alpha) + (((background >> shift) & 255U) * (255U - alpha)) + 127U) / 255U;
    result |= channel << shift;
  }

  return result;
}

real64 blaze_color_srgb_luminance_get(uint32 color) {
  NEXUS_PROGRAM_PRECONDITION((color & 255U) == 255U, "Colour must be opaque");

  return (0.2126 * b_color_linear(color >> 24)) + (0.7152 * b_color_linear((color >> 16) & 255U)) + (0.0722 * b_color_linear((color >> 8) & 255U));
}

real64 blaze_color_srgb_wcag_contrast_get(uint32 first, uint32 second) {
  real64 a;
  real64 b;

  NEXUS_PROGRAM_PRECONDITION((first & 255U) == 255U && (second & 255U) == 255U, "Colours must be opaque");

  a = blaze_color_srgb_luminance_get(first);
  b = blaze_color_srgb_luminance_get(second);

  return a >= b ? (a + 0.05) / (b + 0.05) : (b + 0.05) / (a + 0.05);
}

static real64 b_color_apca_y(uint32 color) {
  real64 y;

  y = (0.2126729 * blaze_numerics_powf64((real64)(color >> 24) / 255.0, 2.4)) +
      (0.7151522 * blaze_numerics_powf64((real64)((color >> 16) & 255U) / 255.0, 2.4)) +
      (0.0721750 * blaze_numerics_powf64((real64)((color >> 8) & 255U) / 255.0, 2.4));

  if (y < 0.022) {
    y += blaze_numerics_powf64(0.022 - y, 1.414);
  }

  return y;
}

real64 blaze_color_srgb_apca_contrast_get(uint32 text, uint32 background) {
  real64 txt;
  real64 bg;
  real64 contrast;

  NEXUS_PROGRAM_PRECONDITION((text & 255U) == 255U && (background & 255U) == 255U, "Colours must be opaque");

  txt = b_color_apca_y(text);
  bg  = b_color_apca_y(background);

  if (blaze_numerics_fabsf64(bg - txt) < 0.0005) {
    return 0.0;
  }

  if (bg > txt) {
    contrast = (blaze_numerics_powf64(bg, 0.56) - blaze_numerics_powf64(txt, 0.57)) * 1.14;

    return contrast < 0.1 ? 0.0 : (contrast - 0.027) * 100.0;
  }

  contrast = (blaze_numerics_powf64(bg, 0.65) - blaze_numerics_powf64(txt, 0.62)) * 1.14;

  return contrast > -0.1 ? 0.0 : (contrast + 0.027) * 100.0;
}

/* The CIE constants of the Lab conversions. */
#define B_COLOR_LAB_EPSILON (216.0 / 24389.0)
#define B_COLOR_LAB_KAPPA   (24389.0 / 27.0)

static real64 b_color_lab_f(real64 value) {
  return value > B_COLOR_LAB_EPSILON ? blaze_numerics_powf64(value, 1.0 / 3.0) : ((B_COLOR_LAB_KAPPA * value) + 16.0) / 116.0;
}

void blaze_color_srgb_lab_get(uint32 color, BColorLab *out) {
  real64 red;
  real64 green;
  real64 blue;
  real64 x;
  real64 y;
  real64 z;

  NEXUS_PROGRAM_PRECONDITION(out != NULL && (color & 255U) == 255U, "Output must be non-NULL and colour opaque");

  red    = b_color_linear(color >> 24);
  green  = b_color_linear((color >> 16) & 255U);
  blue   = b_color_linear((color >> 8) & 255U);
  x      = b_color_lab_f(((0.4124564 * red) + (0.3575761 * green) + (0.1804375 * blue)) / 0.95047);
  y      = b_color_lab_f((0.2126729 * red) + (0.7151522 * green) + (0.0721750 * blue));
  z      = b_color_lab_f(((0.0193339 * red) + (0.1191920 * green) + (0.9503041 * blue)) / 1.08883);
  out->l = (116.0 * y) - 16.0;
  if (out->l > 100.0) {
    out->l = 100.0;
  }

  out->a = 500.0 * (x - y);
  out->b = 200.0 * (y - z);
}

real64 blaze_color_lab_delta_e_2000_get(const BColorLab *first, const BColorLab *second) {
  real64       c1;
  real64       c2;
  real64       cm7;
  real64       adjustment;
  real64       a1;
  real64       a2;
  real64       cp1;
  real64       cp2;
  real64       hue_first;
  real64       hue_second;
  real64       hue_delta;
  real64       hm;
  real64       lm;
  real64       cm;
  real64       hue_weight;
  real64       ldiff;
  real64       lightness_scale;
  real64       sc;
  real64       hue_scale;
  real64       theta;
  real64       rotation;
  real64       lightness_delta;
  real64       cv;
  real64       hue_distance;
  real64       sum;
  const real64 radians = BLAZE_NUMERICS_RADIANS_PER_DEGREE_F64;

  NEXUS_PROGRAM_PRECONDITION(first != NULL && second != NULL, "Lab inputs must be non-NULL");
  NEXUS_PROGRAM_PRECONDITION(first->l >= 0.0 && first->l <= 100.0 && second->l >= 0.0 && second->l <= 100.0 && first->a >= -200.0 &&
                                 first->a <= 200.0 && first->b >= -200.0 && first->b <= 200.0 && second->a >= -200.0 && second->a <= 200.0 &&
                                 second->b >= -200.0 && second->b <= 200.0,
                             "Lab inputs must be finite and within the documented ranges");

  c1         = blaze_numerics_sqrtf64((first->a * first->a) + (first->b * first->b));
  c2         = blaze_numerics_sqrtf64((second->a * second->a) + (second->b * second->b));
  cm7        = blaze_numerics_powf64((c1 + c2) / 2.0, 7.0);
  adjustment = (1.0 - blaze_numerics_sqrtf64(cm7 / (cm7 + 6103515625.0))) / 2.0;
  a1         = (1.0 + adjustment) * first->a;
  a2         = (1.0 + adjustment) * second->a;
  cp1        = blaze_numerics_sqrtf64((a1 * a1) + (first->b * first->b));
  cp2        = blaze_numerics_sqrtf64((a2 * a2) + (second->b * second->b));
  hue_first  = cp1 == 0.0 ? 0.0 : blaze_numerics_atan2f64(first->b, a1) / radians;
  hue_second = cp2 == 0.0 ? 0.0 : blaze_numerics_atan2f64(second->b, a2) / radians;

  if (hue_first < 0.0) {
    hue_first += 360.0;
  }
  if (hue_second < 0.0) {
    hue_second += 360.0;
  }

  hue_delta = hue_second - hue_first;
  hm        = (hue_first + hue_second) / 2.0;

  if (cp1 * cp2 == 0.0) {
    hue_delta = 0.0;
    hm        = hue_first + hue_second;
  } else {
    if (hue_delta > 180.0) {
      hue_delta -= 360.0;
    }
    if (hue_delta < -180.0) {
      hue_delta += 360.0;
    }

    if (blaze_numerics_fabsf64(hue_first - hue_second) > 180.0) {
      hm += hue_first + hue_second < 360.0 ? 180.0 : -180.0;
    }
  }

  lm         = (first->l + second->l) / 2.0;
  cm         = (cp1 + cp2) / 2.0;
  hue_weight = 1.0 - (0.17 * blaze_numerics_cosf64((hm - 30.0) * radians)) + (0.24 * blaze_numerics_cosf64(2.0 * hm * radians)) +
               (0.32 * blaze_numerics_cosf64(((3.0 * hm) + 6.0) * radians)) - (0.20 * blaze_numerics_cosf64(((4.0 * hm) - 63.0) * radians));
  ldiff           = (lm - 50.0) * (lm - 50.0);
  lightness_scale = 1.0 + ((0.015 * ldiff) / blaze_numerics_sqrtf64(20.0 + ldiff));
  sc              = 1.0 + (0.045 * cm);
  hue_scale       = 1.0 + (0.015 * cm * hue_weight);
  cm7             = blaze_numerics_powf64(cm, 7.0);
  theta           = 30.0 * blaze_numerics_expf64(-((hm - 275.0) * (hm - 275.0)) / 625.0);
  rotation        = -2.0 * blaze_numerics_sqrtf64(cm7 / (cm7 + 6103515625.0)) * blaze_numerics_sinf64(2.0 * theta * radians);
  lightness_delta = (second->l - first->l) / lightness_scale;
  cv              = (cp2 - cp1) / sc;
  hue_distance    = (2.0 * blaze_numerics_sqrtf64(cp1 * cp2) * blaze_numerics_sinf64(hue_delta * radians / 2.0)) / hue_scale;
  sum             = (lightness_delta * lightness_delta) + (cv * cv) + (hue_distance * hue_distance) + (rotation * cv * hue_distance);

  return blaze_numerics_sqrtf64(sum < 0.0 ? 0.0 : sum);
}

real64 blaze_color_srgb_delta_e_2000_get(uint32 first, uint32 second) {
  BColorLab a;
  BColorLab b;

  NEXUS_PROGRAM_PRECONDITION((first & 255U) == 255U && (second & 255U) == 255U, "Colours must be opaque");

  blaze_color_srgb_lab_get(first, &a);
  blaze_color_srgb_lab_get(second, &b);

  return blaze_color_lab_delta_e_2000_get(&a, &b);
}

/* ---------------------------------------------------------------------------- */
/* TO sRGB                                                                      */
/* ---------------------------------------------------------------------------- */

#define B_COLOR_ENCODE_KNEE 0.0031308

real64 blaze_color_srgb_encode_get(real64 linear) {
  real64 magnitude;
  real64 encoded;

  magnitude = blaze_numerics_fabsf64(linear);
  encoded   = magnitude <= B_COLOR_ENCODE_KNEE ? magnitude * 12.92 : (1.055 * blaze_numerics_powf64(magnitude, 1.0 / 2.4)) - 0.055;

  return linear < 0.0 ? -encoded : encoded;
}

/* A hue as a turn from 0 up to 1. */
static real64 b_color_hue_turns(real64 hue) {
  real64 turns;

  turns = hue / BLAZE_NUMERICS_TAU_F64;

  return turns - blaze_numerics_floorf64(turns);
}

/* One channel of HSL, n being 0, 8 and 4 for red, green and blue, as the CSS Color 4 sample code has it. */
static real64 b_color_hsl_channel(real64 offset, real64 hue, real64 saturation, real64 lightness) {
  real64 sector;
  real64 spread;

  sector = blaze_numerics_fmodf64(offset + (b_color_hue_turns(hue) * 12.0), 12.0);
  spread = saturation * blaze_numerics_minf64(lightness, 1.0 - lightness);

  return lightness - (spread * blaze_numerics_maxf64(-1.0, blaze_numerics_minf64(sector - 3.0, blaze_numerics_minf64(9.0 - sector, 1.0))));
}

void blaze_color_hsl_srgb_get(real64 hue, real64 saturation, real64 lightness, BColorSrgb *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Output must be non-NULL");

  out->red   = b_color_hsl_channel(0.0, hue, saturation, lightness);
  out->green = b_color_hsl_channel(8.0, hue, saturation, lightness);
  out->blue  = b_color_hsl_channel(4.0, hue, saturation, lightness);
}

static real64 b_color_hsv_channel(real64 offset, real64 hue, real64 saturation, real64 value) {
  real64 sector;

  sector = blaze_numerics_fmodf64(offset + (b_color_hue_turns(hue) * 6.0), 6.0);

  return value - (value * saturation * blaze_numerics_maxf64(0.0, blaze_numerics_minf64(sector, blaze_numerics_minf64(4.0 - sector, 1.0))));
}

void blaze_color_hsv_srgb_get(real64 hue, real64 saturation, real64 value, BColorSrgb *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Output must be non-NULL");

  out->red   = b_color_hsv_channel(5.0, hue, saturation, value);
  out->green = b_color_hsv_channel(3.0, hue, saturation, value);
  out->blue  = b_color_hsv_channel(1.0, hue, saturation, value);
}

void blaze_color_hwb_srgb_get(real64 hue, real64 whiteness, real64 blackness, BColorSrgb *out) {
  real64 share;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Output must be non-NULL");

  if (whiteness + blackness >= 1.0) {
    out->red   = whiteness / (whiteness + blackness);
    out->green = out->red;
    out->blue  = out->red;

    return;
  }

  share = 1.0 - whiteness - blackness;
  blaze_color_hsl_srgb_get(hue, 1.0, 0.5, out);
  out->red   = (out->red * share) + whiteness;
  out->green = (out->green * share) + whiteness;
  out->blue  = (out->blue * share) + whiteness;
}

/* XYZ relative to D65 as sRGB. */
static void b_color_xyz_srgb(const real64 *xyz, BColorSrgb *out) {
  out->red   = blaze_color_srgb_encode_get((3.2404542 * xyz[0]) - (1.5371385 * xyz[1]) - (0.4985314 * xyz[2]));
  out->green = blaze_color_srgb_encode_get((-0.9692660 * xyz[0]) + (1.8760108 * xyz[1]) + (0.0415560 * xyz[2]));
  out->blue  = blaze_color_srgb_encode_get((0.0556434 * xyz[0]) - (0.2040259 * xyz[1]) + (1.0572252 * xyz[2]));
}

void blaze_color_lab_srgb_get(const BColorLab *color, BColorWhite white, BColorSrgb *out) {
  static const real64 whites[BCW_COUNT][3] = {{0.95047, 1.0, 1.08883}, {0.96429567643, 1.0, 0.82510460251}};
  real64              fraction[3];
  real64              xyz[3];
  uint32              index;

  NEXUS_PROGRAM_PRECONDITION(color != NULL && out != NULL && (uint32)white < (uint32)BCW_COUNT, "Arguments must be valid");

  fraction[1] = (color->l + 16.0) / 116.0;
  fraction[0] = fraction[1] + (color->a / 500.0);
  fraction[2] = fraction[1] - (color->b / 200.0);

  for (index = 0; index < 3U; index++) {
    real64 cube;

    cube = fraction[index] * fraction[index] * fraction[index];

    if (index == 1U) {
      xyz[index] = color->l > B_COLOR_LAB_KAPPA * B_COLOR_LAB_EPSILON ? cube : color->l / B_COLOR_LAB_KAPPA;
    } else {
      xyz[index] = cube > B_COLOR_LAB_EPSILON ? cube : ((116.0 * fraction[index]) - 16.0) / B_COLOR_LAB_KAPPA;
    }

    xyz[index] *= whites[white][index];
  }

  if (white == BCW_D50) {
    real64 adapted[3];

    /* Bradford adaptation from D50 to D65. */
    adapted[0] = (0.9554734527042182 * xyz[0]) - (0.023098536874261423 * xyz[1]) + (0.0632593086610217 * xyz[2]);
    adapted[1] = (-0.028369706963208136 * xyz[0]) + (1.0099954580058226 * xyz[1]) + (0.021041398966943008 * xyz[2]);
    adapted[2] = (0.012314001688319899 * xyz[0]) - (0.020507696433477912 * xyz[1]) + (1.3303659366080753 * xyz[2]);
    b_color_xyz_srgb(adapted, out);

    return;
  }

  b_color_xyz_srgb(xyz, out);
}

void blaze_color_lch_lab_get(real64 lightness, real64 chroma, real64 hue, BColorLab *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Output must be non-NULL");

  out->l = lightness;
  out->a = chroma * blaze_numerics_cosf64(hue);
  out->b = chroma * blaze_numerics_sinf64(hue);
}

void blaze_color_oklab_srgb_get(const BColorOklab *color, BColorSrgb *out) {
  real64 long_cone;
  real64 medium_cone;
  real64 short_cone;

  NEXUS_PROGRAM_PRECONDITION(color != NULL && out != NULL, "Arguments must be non-NULL");

  long_cone   = color->l + (0.3963377774 * color->a) + (0.2158037573 * color->b);
  medium_cone = color->l - (0.1055613458 * color->a) - (0.0638541728 * color->b);
  short_cone  = color->l - (0.0894841775 * color->a) - (1.2914855480 * color->b);
  long_cone   = long_cone * long_cone * long_cone;
  medium_cone = medium_cone * medium_cone * medium_cone;
  short_cone  = short_cone * short_cone * short_cone;

  out->red   = blaze_color_srgb_encode_get((4.0767416621 * long_cone) - (3.3077115913 * medium_cone) + (0.2309699292 * short_cone));
  out->green = blaze_color_srgb_encode_get((-1.2684380046 * long_cone) + (2.6097574011 * medium_cone) - (0.3413193965 * short_cone));
  out->blue  = blaze_color_srgb_encode_get((-0.0041960863 * long_cone) - (0.7034186147 * medium_cone) + (1.7076147010 * short_cone));
}

void blaze_color_oklch_oklab_get(real64 lightness, real64 chroma, real64 hue, BColorOklab *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Output must be non-NULL");

  out->l = lightness;
  out->a = chroma * blaze_numerics_cosf64(hue);
  out->b = chroma * blaze_numerics_sinf64(hue);
}

uint32 blaze_color_srgb_pack_get(const BColorSrgb *color, real64 alpha) {
  uint32 red;
  uint32 green;
  uint32 blue;
  uint32 opacity;

  NEXUS_PROGRAM_PRECONDITION(color != NULL, "Colour must be non-NULL");

  red     = (uint32)((blaze_numerics_clampf64(color->red, 0.0, 1.0) * 255.0) + 0.5);
  green   = (uint32)((blaze_numerics_clampf64(color->green, 0.0, 1.0) * 255.0) + 0.5);
  blue    = (uint32)((blaze_numerics_clampf64(color->blue, 0.0, 1.0) * 255.0) + 0.5);
  opacity = (uint32)((blaze_numerics_clampf64(alpha, 0.0, 1.0) * 255.0) + 0.5);

  return (red << 24U) | (green << 16U) | (blue << 8U) | opacity;
}
