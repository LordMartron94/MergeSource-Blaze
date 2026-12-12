#include <nexus.h>
#include <blaze.h>

#include "../blaze_color.h"

/* Standards and reference vectors: W3C WCAG 2.2 relative luminance; Myndex APCA 0.0.98G-4g;
   Sharma, Wu and Dalal (2005), https://hajim.rochester.edu/ece/sites/gsharma/ciede2000/ . */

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
  BColor value;

  blaze_color_from_rgba8(color, &value);

  return blaze_color_luminance_get(&value);
}

real64 blaze_color_srgb_wcag_contrast_get(uint32 first, uint32 second) {
  BColor a;
  BColor b;

  blaze_color_from_rgba8(first, &a);
  blaze_color_from_rgba8(second, &b);

  return blaze_color_wcag_contrast_get(&a, &b);
}

real64 blaze_color_srgb_apca_contrast_get(uint32 text, uint32 background) {
  BColor foreground;
  BColor backdrop;

  blaze_color_from_rgba8(text, &foreground);
  blaze_color_from_rgba8(background, &backdrop);

  return blaze_color_apca_contrast_get(&foreground, &backdrop);
}

/* The CIE constants of the Lab conversions. */
#define B_COLOR_LAB_EPSILON (216.0 / 24389.0)
#define B_COLOR_LAB_KAPPA   (24389.0 / 27.0)

static real64 b_color_lab_f(real64 value) {
  return value > B_COLOR_LAB_EPSILON ? blaze_numerics_powf64(value, 1.0 / 3.0) : ((B_COLOR_LAB_KAPPA * value) + 16.0) / 116.0;
}

real64 blaze_color_lab_delta_e_2000_get(const real64 first[3], const real64 second[3]) {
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
  NEXUS_PROGRAM_PRECONDITION(first[0] >= 0.0 && first[0] <= 100.0 && second[0] >= 0.0 && second[0] <= 100.0 && first[1] >= -200.0 &&
                                 first[1] <= 200.0 && first[2] >= -200.0 && first[2] <= 200.0 && second[1] >= -200.0 && second[1] <= 200.0 &&
                                 second[2] >= -200.0 && second[2] <= 200.0,
                             "Lab inputs must be finite and within the documented ranges");

  c1         = blaze_numerics_sqrtf64((first[1] * first[1]) + (first[2] * first[2]));
  c2         = blaze_numerics_sqrtf64((second[1] * second[1]) + (second[2] * second[2]));
  cm7        = blaze_numerics_powf64((c1 + c2) / 2.0, 7.0);
  adjustment = (1.0 - blaze_numerics_sqrtf64(cm7 / (cm7 + 6103515625.0))) / 2.0;
  a1         = (1.0 + adjustment) * first[1];
  a2         = (1.0 + adjustment) * second[1];
  cp1        = blaze_numerics_sqrtf64((a1 * a1) + (first[2] * first[2]));
  cp2        = blaze_numerics_sqrtf64((a2 * a2) + (second[2] * second[2]));
  hue_first  = cp1 == 0.0 ? 0.0 : blaze_numerics_atan2f64(first[2], a1) / radians;
  hue_second = cp2 == 0.0 ? 0.0 : blaze_numerics_atan2f64(second[2], a2) / radians;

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

  lm         = (first[0] + second[0]) / 2.0;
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
  lightness_delta = (second[0] - first[0]) / lightness_scale;
  cv              = (cp2 - cp1) / sc;
  hue_distance    = (2.0 * blaze_numerics_sqrtf64(cp1 * cp2) * blaze_numerics_sinf64(hue_delta * radians / 2.0)) / hue_scale;
  sum             = (lightness_delta * lightness_delta) + (cv * cv) + (hue_distance * hue_distance) + (rotation * cv * hue_distance);

  return blaze_numerics_sqrtf64(sum < 0.0 ? 0.0 : sum);
}

real64 blaze_color_srgb_delta_e_2000_get(uint32 first, uint32 second) {
  BColor a;
  BColor b;

  NEXUS_PROGRAM_PRECONDITION((first & 255U) == 255U && (second & 255U) == 255U, "Colours must be opaque");

  blaze_color_from_rgba8(first, &a);
  blaze_color_from_rgba8(second, &b);

  return blaze_color_delta_e_2000_get(&a, &b);
}

/* ---------------------------------------------------------------------------- */
/* CONSTRUCTORS                                                                      */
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

  turns = blaze_numerics_fmodf64(hue, BLAZE_NUMERICS_TAU_F64) / BLAZE_NUMERICS_TAU_F64;

  return turns - blaze_numerics_floorf64(turns);
}

/* One channel of HSL, n being 0, 8 and 4 for red, green and blue, as the CSS Color 4 sample code has it. */
static real64 b_color_hsl_channel(real64 offset, real64 hue, real64 spread, real64 lightness) {
  real64 sector;

  sector = blaze_numerics_fmodf64(offset + (hue * 12.0), 12.0);

  return lightness - (spread * blaze_numerics_maxf64(-1.0, blaze_numerics_minf64(sector - 3.0, blaze_numerics_minf64(9.0 - sector, 1.0))));
}

void blaze_color_from_hsl(real64 hue, real64 saturation, real64 lightness, real64 alpha, BColor *out) {
  real64 spread;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Output must be non-NULL");
  NEXUS_PROGRAM_PRECONDITION(hue >= -REAL64_MAX_VAL && hue <= REAL64_MAX_VAL && saturation >= 0.0 && saturation <= 1.0 && lightness >= 0.0 &&
                                 lightness <= 1.0 && alpha >= 0.0 && alpha <= 1.0,
                             "Hue must be finite and fractions in 0..1");

  hue         = b_color_hue_turns(hue);
  spread      = saturation * blaze_numerics_minf64(lightness, 1.0 - lightness);
  out->_alpha = alpha;
  out->_red   = b_color_hsl_channel(0.0, hue, spread, lightness);
  out->_green = b_color_hsl_channel(8.0, hue, spread, lightness);
  out->_blue  = b_color_hsl_channel(4.0, hue, spread, lightness);
}

static real64 b_color_hsv_channel(real64 offset, real64 hue, real64 spread, real64 value) {
  real64 sector;

  sector = blaze_numerics_fmodf64(offset + (hue * 6.0), 6.0);

  return value - (spread * blaze_numerics_maxf64(0.0, blaze_numerics_minf64(sector, blaze_numerics_minf64(4.0 - sector, 1.0))));
}

void blaze_color_from_hsv(real64 hue, real64 saturation, real64 value, real64 alpha, BColor *out) {
  real64 spread;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Output must be non-NULL");
  NEXUS_PROGRAM_PRECONDITION(hue >= -REAL64_MAX_VAL && hue <= REAL64_MAX_VAL && saturation >= 0.0 && saturation <= 1.0 && value >= 0.0 &&
                                 value <= 1.0 && alpha >= 0.0 && alpha <= 1.0,
                             "Hue must be finite and fractions in 0..1");

  hue         = b_color_hue_turns(hue);
  spread      = value * saturation;
  out->_alpha = alpha;
  out->_red   = b_color_hsv_channel(5.0, hue, spread, value);
  out->_green = b_color_hsv_channel(3.0, hue, spread, value);
  out->_blue  = b_color_hsv_channel(1.0, hue, spread, value);
}

void blaze_color_from_hwb(real64 hue, real64 whiteness, real64 blackness, real64 alpha, BColor *out) {
  real64 share;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Output must be non-NULL");
  NEXUS_PROGRAM_PRECONDITION(hue >= -REAL64_MAX_VAL && hue <= REAL64_MAX_VAL && whiteness >= 0.0 && whiteness <= 1.0 && blackness >= 0.0 &&
                                 blackness <= 1.0 && alpha >= 0.0 && alpha <= 1.0,
                             "Hue must be finite and fractions in 0..1");

  out->_alpha = alpha;

  if (whiteness + blackness >= 1.0) {
    out->_red   = whiteness / (whiteness + blackness);
    out->_green = out->_red;
    out->_blue  = out->_red;

    return;
  }

  share = 1.0 - whiteness - blackness;
  blaze_color_from_hsl(hue, 1.0, 0.5, alpha, out);
  out->_red   = (out->_red * share) + whiteness;
  out->_green = (out->_green * share) + whiteness;
  out->_blue  = (out->_blue * share) + whiteness;
}

/* XYZ relative to D65 as sRGB. */
static void b_color_xyz_srgb(const real64 *xyz, BColor *out) {
  blaze_color_from_linear_rgb((3.2404548360214087 * xyz[0]) - (1.5371388501025751 * xyz[1]) - (0.498531546868481 * xyz[2]),
                              (-0.9692663898756538 * xyz[0]) + (1.876010928842491 * xyz[1]) + (0.041556082346673545 * xyz[2]),
                              (0.05564341960421367 * xyz[0]) - (0.20402585426769818 * xyz[1]) + (1.057225162457929 * xyz[2]), out->_alpha, out);
}

void blaze_color_from_lab(real64 lightness, real64 a, real64 b, BColorWhite white, real64 alpha, BColor *out) {
  static const real64 whites[BCW_COUNT][3] = {{0.95047, 1.0, 1.08883}, {0.96429567643, 1.0, 0.82510460251}};
  real64              fraction[3];
  real64              xyz[3];
  uint32              index;

  NEXUS_PROGRAM_PRECONDITION(out != NULL && (uint32)white < (uint32)BCW_COUNT, "Arguments must be valid");

  NEXUS_PROGRAM_PRECONDITION(lightness >= -REAL64_MAX_VAL && lightness <= REAL64_MAX_VAL && a >= -REAL64_MAX_VAL && a <= REAL64_MAX_VAL &&
                                 b >= -REAL64_MAX_VAL && b <= REAL64_MAX_VAL && alpha >= 0.0 && alpha <= 1.0,
                             "Lab must be finite with alpha in 0..1");

  out->_alpha = alpha;
  fraction[1] = (lightness + 16.0) / 116.0;
  fraction[0] = fraction[1] + (a / 500.0);
  fraction[2] = fraction[1] - (b / 200.0);

  for (index = 0; index < 3U; index++) {
    real64 cube;

    cube = fraction[index] * fraction[index] * fraction[index];

    if (index == 1U) {
      xyz[index] = lightness > B_COLOR_LAB_KAPPA * B_COLOR_LAB_EPSILON ? cube : lightness / B_COLOR_LAB_KAPPA;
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

void blaze_color_from_lch(real64 lightness, real64 chroma, real64 hue, BColorWhite white, real64 alpha, BColor *out) {
  NEXUS_PROGRAM_PRECONDITION(chroma >= 0.0 && chroma <= REAL64_MAX_VAL && hue >= -REAL64_MAX_VAL && hue <= REAL64_MAX_VAL,
                             "Chroma must be finite and nonnegative; hue finite");

  blaze_color_from_lab(lightness, chroma * blaze_numerics_cosf64(hue), chroma * blaze_numerics_sinf64(hue), white, alpha, out);
}

void blaze_color_from_oklab(real64 lightness, real64 a, real64 b, real64 alpha, BColor *out) {
  real64 long_cone;
  real64 medium_cone;
  real64 short_cone;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Output must be non-NULL");
  NEXUS_PROGRAM_PRECONDITION(lightness >= -REAL64_MAX_VAL && lightness <= REAL64_MAX_VAL && a >= -REAL64_MAX_VAL && a <= REAL64_MAX_VAL &&
                                 b >= -REAL64_MAX_VAL && b <= REAL64_MAX_VAL && alpha >= 0.0 && alpha <= 1.0,
                             "Oklab must be finite with alpha in 0..1");

  out->_alpha = alpha;

  long_cone   = lightness + (0.3963377774 * a) + (0.2158037573 * b);
  medium_cone = lightness - (0.1055613458 * a) - (0.0638541728 * b);
  short_cone  = lightness - (0.0894841775 * a) - (1.2914855480 * b);
  long_cone   = long_cone * long_cone * long_cone;
  medium_cone = medium_cone * medium_cone * medium_cone;
  short_cone  = short_cone * short_cone * short_cone;

  blaze_color_from_linear_rgb((4.0767416621 * long_cone) - (3.3077115913 * medium_cone) + (0.2309699292 * short_cone),
                              (-1.2684380046 * long_cone) + (2.6097574011 * medium_cone) - (0.3413193965 * short_cone),
                              (-0.0041960863 * long_cone) - (0.7034186147 * medium_cone) + (1.7076147010 * short_cone), alpha, out);
}

void blaze_color_from_oklch(real64 lightness, real64 chroma, real64 hue, real64 alpha, BColor *out) {
  NEXUS_PROGRAM_PRECONDITION(chroma >= 0.0 && chroma <= REAL64_MAX_VAL && hue >= -REAL64_MAX_VAL && hue <= REAL64_MAX_VAL,
                             "Chroma must be finite and nonnegative; hue finite");

  blaze_color_from_oklab(lightness, chroma * blaze_numerics_cosf64(hue), chroma * blaze_numerics_sinf64(hue), alpha, out);
}

real64 blaze_color_srgb_decode_get(real64 encoded) {
  real64 magnitude;
  real64 linear;

  magnitude = blaze_numerics_fabsf64(encoded);
  linear    = magnitude <= 0.04045 ? magnitude / 12.92 : blaze_numerics_powf64((magnitude + 0.055) / 1.055, 2.4);

  return encoded < 0.0 ? -linear : linear;
}

void blaze_color_from_linear_rgb(real64 red, real64 green, real64 blue, real64 alpha, BColor *out) {
  blaze_color_from_srgb(blaze_color_srgb_encode_get(red), blaze_color_srgb_encode_get(green), blaze_color_srgb_encode_get(blue), alpha, out);
}

/* ---------------------------------------------------------------------------- */
/* REPRESENTATIONS                                                              */
/* ---------------------------------------------------------------------------- */

void blaze_color_to_linear_rgb(const BColor *color, real64 out[4]) {
  NEXUS_PROGRAM_PRECONDITION(color != NULL && out != NULL, "Arguments must be non-NULL");

  out[0] = blaze_color_srgb_decode_get(color->_red);
  out[1] = blaze_color_srgb_decode_get(color->_green);
  out[2] = blaze_color_srgb_decode_get(color->_blue);
  out[3] = color->_alpha;
}

void blaze_color_to_hsv(const BColor *color, real64 out[4]) {
  real64 maximum;
  real64 minimum;
  real64 spread;
  real64 hue;

  NEXUS_PROGRAM_PRECONDITION(color != NULL && out != NULL, "Arguments must be non-NULL");
  NEXUS_PROGRAM_PRECONDITION(color->_red >= 0.0 && color->_red <= 1.0 && color->_green >= 0.0 && color->_green <= 1.0 && color->_blue >= 0.0 &&
                                 color->_blue <= 1.0,
                             "RGB must be in gamut");

  maximum = blaze_numerics_maxf64(color->_red, blaze_numerics_maxf64(color->_green, color->_blue));
  minimum = blaze_numerics_minf64(color->_red, blaze_numerics_minf64(color->_green, color->_blue));
  spread  = maximum - minimum;
  hue     = 0.0;

  if (spread > 0.0) {
    if (maximum == color->_red) {
      hue = (color->_green - color->_blue) / spread;
    } else if (maximum == color->_green) {
      hue = ((color->_blue - color->_red) / spread) + 2.0;
    } else {
      hue = ((color->_red - color->_green) / spread) + 4.0;
    }

    hue *= BLAZE_NUMERICS_TAU_F64 / 6.0;

    if (hue < 0.0) {
      hue += BLAZE_NUMERICS_TAU_F64;
    }
  }

  if (hue >= BLAZE_NUMERICS_TAU_F64) {
    hue = 0.0;
  }

  out[0] = hue;
  out[1] = maximum == 0.0 ? 0.0 : spread / maximum;
  out[2] = maximum;
  out[3] = color->_alpha;
}

void blaze_color_to_hsl(const BColor *color, real64 out[4]) {
  real64 minimum;
  real64 maximum;
  real64 spread;
  real64 lightness;

  blaze_color_to_hsv(color, out);
  minimum   = blaze_numerics_minf64(color->_red, blaze_numerics_minf64(color->_green, color->_blue));
  maximum   = out[2];
  spread    = maximum - minimum;
  lightness = (maximum + minimum) / 2.0;
  out[1]    = spread == 0.0 ? 0.0 : spread / (lightness <= 0.5 ? maximum + minimum : (1.0 - maximum) + (1.0 - minimum));
  out[2]    = lightness;
}

void blaze_color_to_hwb(const BColor *color, real64 out[4]) {
  real64 maximum;

  blaze_color_to_hsv(color, out);
  maximum = out[2];
  out[1]  = blaze_numerics_minf64(color->_red, blaze_numerics_minf64(color->_green, color->_blue));
  out[2]  = 1.0 - maximum;
}

void blaze_color_to_lab(const BColor *color, BColorWhite white, real64 out[4]) {
  real64 rgb[4];
  real64 xyz[3];
  real64 adapted[3];
  real64 x;
  real64 y;
  real64 z;

  NEXUS_PROGRAM_PRECONDITION(color != NULL && out != NULL && (uint32)white < (uint32)BCW_COUNT, "Arguments must be valid");

  blaze_color_to_linear_rgb(color, rgb);
  xyz[0] = (0.4124564 * rgb[0]) + (0.3575761 * rgb[1]) + (0.1804375 * rgb[2]);
  xyz[1] = (0.2126729 * rgb[0]) + (0.7151522 * rgb[1]) + (0.0721750 * rgb[2]);
  xyz[2] = (0.0193339 * rgb[0]) + (0.1191920 * rgb[1]) + (0.9503041 * rgb[2]);

  if (white == BCW_D50) {
    /* Inverse Bradford adaptation of the D50 constructor. CSS Color 4, section 19. */
    adapted[0] = (1.047929760567796 * xyz[0]) + (0.0229469501500514 * xyz[1]) - (0.050192316470654 * xyz[2]);
    adapted[1] = (0.02962780302395421 * xyz[0]) + (0.9904343701001199 * xyz[1]) - (0.01707376778317304 * xyz[2]);
    adapted[2] = (-0.009243028938201793 * xyz[0]) + (0.01505522508150865 * xyz[1]) + (0.7518742754143181 * xyz[2]);
    x          = b_color_lab_f(adapted[0] / 0.96429567643);
    y          = b_color_lab_f(adapted[1]);
    z          = b_color_lab_f(adapted[2] / 0.82510460251);
  } else {
    x = b_color_lab_f(xyz[0] / 0.95047);
    y = b_color_lab_f(xyz[1]);
    z = b_color_lab_f(xyz[2] / 1.08883);
  }

  out[0] = (116.0 * y) - 16.0;
  out[1] = 500.0 * (x - y);
  out[2] = 200.0 * (y - z);
  out[3] = color->_alpha;
}

void blaze_color_to_lch(const BColor *color, BColorWhite white, real64 out[4]) {
  real64 a;
  real64 b;

  blaze_color_to_lab(color, white, out);
  a      = out[1];
  b      = out[2];
  out[1] = blaze_numerics_hypotf64(a, b);
  out[2] = out[1] < 1e-12 ? 0.0 : blaze_numerics_atan2f64(b, a);

  if (out[2] < 0.0) {
    out[2] += BLAZE_NUMERICS_TAU_F64;
  }
}

void blaze_color_to_oklab(const BColor *color, real64 out[4]) {
  real64 rgb[4];
  real64 long_cone;
  real64 medium_cone;
  real64 short_cone;

  NEXUS_PROGRAM_PRECONDITION(color != NULL && out != NULL, "Arguments must be non-NULL");

  blaze_color_to_linear_rgb(color, rgb);
  /* Signed cube roots also cover out-of-gamut negative cone responses. */
  long_cone   = blaze_numerics_cbrtf64((0.4122214708 * rgb[0]) + (0.5363325363 * rgb[1]) + (0.0514459929 * rgb[2]));
  medium_cone = blaze_numerics_cbrtf64((0.2119034982 * rgb[0]) + (0.6806995451 * rgb[1]) + (0.1073969566 * rgb[2]));
  short_cone  = blaze_numerics_cbrtf64((0.0883024619 * rgb[0]) + (0.2817188376 * rgb[1]) + (0.6299787005 * rgb[2]));
  out[0]      = (0.2104542553 * long_cone) + (0.7936177850 * medium_cone) - (0.0040720468 * short_cone);
  out[1]      = (1.9779984951 * long_cone) - (2.4285922050 * medium_cone) + (0.4505937099 * short_cone);
  out[2]      = (0.0259040371 * long_cone) + (0.7827717662 * medium_cone) - (0.8086757660 * short_cone);
  out[3]      = color->_alpha;
}

void blaze_color_to_oklch(const BColor *color, real64 out[4]) {
  real64 a;
  real64 b;

  blaze_color_to_oklab(color, out);
  a      = out[1];
  b      = out[2];
  out[1] = blaze_numerics_hypotf64(a, b);
  out[2] = out[1] < 1e-12 ? 0.0 : blaze_numerics_atan2f64(b, a);

  if (out[2] < 0.0) {
    out[2] += BLAZE_NUMERICS_TAU_F64;
  }
}

/* ---------------------------------------------------------------------------- */
/* COLOUR OPERATIONS                                                            */
/* ---------------------------------------------------------------------------- */

void blaze_color_composite(const BColor *foreground, const BColor *background, BColor *out) {
  real64 background_share;
  real64 alpha;
  real64 red;
  real64 green;
  real64 blue;

  NEXUS_PROGRAM_PRECONDITION(foreground != NULL && background != NULL && out != NULL, "Arguments must be non-NULL");

  background_share = background->_alpha * (1.0 - foreground->_alpha);
  alpha            = foreground->_alpha + background_share;
  red              = 0.0;
  green            = 0.0;
  blue             = 0.0;

  if (alpha > 0.0) {
    red   = ((foreground->_red * foreground->_alpha) + (background->_red * background_share)) / alpha;
    green = ((foreground->_green * foreground->_alpha) + (background->_green * background_share)) / alpha;
    blue  = ((foreground->_blue * foreground->_alpha) + (background->_blue * background_share)) / alpha;
  }

  blaze_color_from_srgb(red, green, blue, alpha, out);
}

real64 blaze_color_luminance_get(const BColor *color) {
  NEXUS_PROGRAM_PRECONDITION(color != NULL, "Colour must be non-NULL");
  NEXUS_PROGRAM_PRECONDITION(color->_alpha == 1.0 && color->_red >= 0.0 && color->_red <= 1.0 && color->_green >= 0.0 && color->_green <= 1.0 &&
                                 color->_blue >= 0.0 && color->_blue <= 1.0,
                             "Colour must be opaque and in gamut");

  return (0.2126 * blaze_color_srgb_decode_get(color->_red)) + (0.7152 * blaze_color_srgb_decode_get(color->_green)) +
         (0.0722 * blaze_color_srgb_decode_get(color->_blue));
}

real64 blaze_color_wcag_contrast_get(const BColor *first, const BColor *second) {
  real64 a;
  real64 b;

  a = blaze_color_luminance_get(first);
  b = blaze_color_luminance_get(second);

  return a >= b ? (a + 0.05) / (b + 0.05) : (b + 0.05) / (a + 0.05);
}

real64 blaze_color_apca_contrast_get(const BColor *text, const BColor *background) {
  real64 txt;
  real64 bg;
  real64 contrast;

  NEXUS_PROGRAM_PRECONDITION(text != NULL && background != NULL, "Arguments must be non-NULL");
  NEXUS_PROGRAM_PRECONDITION(text->_alpha == 1.0 && text->_red >= 0.0 && text->_red <= 1.0 && text->_green >= 0.0 && text->_green <= 1.0 &&
                                 text->_blue >= 0.0 && text->_blue <= 1.0 && background->_alpha == 1.0 && background->_red >= 0.0 &&
                                 background->_red <= 1.0 && background->_green >= 0.0 && background->_green <= 1.0 && background->_blue >= 0.0 &&
                                 background->_blue <= 1.0,
                             "Colours must be opaque and in gamut");

  txt = (0.2126729 * blaze_numerics_powf64(text->_red, 2.4)) + (0.7151522 * blaze_numerics_powf64(text->_green, 2.4)) +
        (0.0721750 * blaze_numerics_powf64(text->_blue, 2.4));
  bg = (0.2126729 * blaze_numerics_powf64(background->_red, 2.4)) + (0.7151522 * blaze_numerics_powf64(background->_green, 2.4)) +
       (0.0721750 * blaze_numerics_powf64(background->_blue, 2.4));

  if (txt < 0.022) {
    txt += blaze_numerics_powf64(0.022 - txt, 1.414);
  }

  if (bg < 0.022) {
    bg += blaze_numerics_powf64(0.022 - bg, 1.414);
  }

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

real64 blaze_color_delta_e_2000_get(const BColor *first, const BColor *second) {
  real64 a[4];
  real64 b[4];

  NEXUS_PROGRAM_PRECONDITION(first != NULL && second != NULL, "Arguments must be non-NULL");
  NEXUS_PROGRAM_PRECONDITION(first->_alpha == 1.0 && second->_alpha == 1.0, "Colours must be opaque");

  blaze_color_to_lab(first, BCW_D65, a);
  blaze_color_to_lab(second, BCW_D65, b);

  /* Rounded XYZ coefficients can put sRGB white a few millionths over L=100. */
  if (first->_red >= 0.0 && first->_red <= 1.0 && first->_green >= 0.0 && first->_green <= 1.0 && first->_blue >= 0.0 && first->_blue <= 1.0) {
    a[0] = blaze_numerics_clampf64(a[0], 0.0, 100.0);
  }

  if (second->_red >= 0.0 && second->_red <= 1.0 && second->_green >= 0.0 && second->_green <= 1.0 && second->_blue >= 0.0 && second->_blue <= 1.0) {
    b[0] = blaze_numerics_clampf64(b[0], 0.0, 100.0);
  }

  return blaze_color_lab_delta_e_2000_get(a, b);
}
