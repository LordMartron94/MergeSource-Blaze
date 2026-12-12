/*
Summary: Blaze colour: values in named colour spaces, converted and compared without losing what the space means.
Layer: extension of Blaze above Nexus and Blaze.
See: ../../ALGORITHMS.md, ../../adr/0011-core-with-optional-domain-extensions.md
*/
#pragma once

#include <nexus.h>
#include <blaze.h>

/* -------------------------------------------------------------------------- */
/* COLOR                                                                      */
/* -------------------------------------------------------------------------- */

/*
Summary: a colour value independent of its input or output representation.
Description:
  Stores unquantized extended sRGB and straight (unassociated) alpha in
  fixed real64 precision, independent of f_real. Construct through
  blaze_color_from_* and convert through blaze_color_to_*; callers must
  not modify the underscored storage. No allocation or lifetime management.
  Alpha is 0..1. Out-of-gamut RGB components are retained until packing.
  Hue angles use radians. Array converters write three named components
  followed by alpha into four caller-owned real64 elements.
Ownership: a copyable value owned by the caller.
See: adr/0001-unified-color-value
*/
typedef struct BColor {
  real64 _red;
  real64 _green;
  real64 _blue;

  real64 _alpha;
} BColor;

/*
Summary: the reference white at a Lab or LCH representation boundary.
Values:
  BCW_D65  daylight, used by sRGB and the packed colour metrics
  BCW_D50  the reference white used by CSS lab() and lch()
*/
typedef enum BColorWhite {
  BCW_D65,
  BCW_D50,

  BCW_COUNT
} BColorWhite;

/* Summary: initializes a BColor from finite extended sRGB and alpha in 0..1. */
static NEXUS_MAYBE_UNUSED void blaze_color_from_srgb(real64 red, real64 green, real64 blue, real64 alpha, BColor *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Output must be non-NULL");
  NEXUS_PROGRAM_PRECONDITION(red >= -REAL64_MAX_VAL && red <= REAL64_MAX_VAL && green >= -REAL64_MAX_VAL && green <= REAL64_MAX_VAL &&
                                 blue >= -REAL64_MAX_VAL && blue <= REAL64_MAX_VAL && alpha >= 0.0 && alpha <= 1.0,
                             "Components must be finite and alpha in 0..1");

  out->_red   = red;
  out->_green = green;
  out->_blue  = blue;
  out->_alpha = alpha;
}

/* Summary: initializes a BColor from packed 0xRRGGBBAA, including alpha. */
static NEXUS_MAYBE_UNUSED void blaze_color_from_rgba8(uint32 rgba, BColor *out) {
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Output must be non-NULL");

  out->_red   = (real64)(rgba >> 24U) / 255.0;
  out->_green = (real64)((rgba >> 16U) & 255U) / 255.0;
  out->_blue  = (real64)((rgba >> 8U) & 255U) / 255.0;
  out->_alpha = (real64)(rgba & 255U) / 255.0;
}

/* Summary: writes extended sRGB red, green, blue and alpha; pointers must be non-NULL. */
static NEXUS_MAYBE_UNUSED void blaze_color_to_srgb(const BColor *color, real64 out[4]) {
  NEXUS_PROGRAM_PRECONDITION(color != NULL && out != NULL, "Arguments must be non-NULL");

  out[0] = color->_red;
  out[1] = color->_green;
  out[2] = color->_blue;
  out[3] = color->_alpha;
}

/*
Summary: initializes a BColor from linear-light sRGB.
Description: linear-light sRGB; finite RGB may lie outside 0..1.
Params: out  receives the colour, with alpha in 0..1
Ownership: out is borrowed for the call; no pointers are retained.
Errors: NULL out, non-finite or out-of-range inputs assert.
*/
extern void blaze_color_from_linear_rgb(real64 red, real64 green, real64 blue, real64 alpha, BColor *out);

/*
Summary: initializes a BColor from HSL.
Description: HSL; finite hue in radians, saturation/lightness in 0..1.
Params: out  receives the colour, with alpha in 0..1
Ownership: out is borrowed for the call; no pointers are retained.
Errors: NULL out, non-finite or out-of-range inputs assert.
*/
extern void blaze_color_from_hsl(real64 hue, real64 saturation, real64 lightness, real64 alpha, BColor *out);

/*
Summary: initializes a BColor from HSV.
Description: HSV; finite hue in radians, saturation/value in 0..1.
Params: out  receives the colour, with alpha in 0..1
Ownership: out is borrowed for the call; no pointers are retained.
Errors: NULL out, non-finite or out-of-range inputs assert.
*/
extern void blaze_color_from_hsv(real64 hue, real64 saturation, real64 value, real64 alpha, BColor *out);

/*
Summary: initializes a BColor from HWB.
Description: HWB; finite hue in radians, whiteness/blackness in 0..1.
  If whiteness plus blackness is at least one, normalizes to grey.
Params: out  receives the colour, with alpha in 0..1
Ownership: out is borrowed for the call; no pointers are retained.
Errors: NULL out, non-finite or out-of-range inputs assert.
*/
extern void blaze_color_from_hwb(real64 hue, real64 whiteness, real64 blackness, real64 alpha, BColor *out);

/*
Summary: initializes a BColor from Lab.
Description: Lab; finite L/a/b and explicit reference white. Nominal L is 0..100.
  D50 is adapted to D65 with Bradford; RGB is not gamut-clipped.
Params: out  receives the colour, with alpha in 0..1
Ownership: out is borrowed for the call; no pointers are retained.
Errors:
  NULL out, non-finite inputs, unrepresentable RGB, alpha outside 0..1 or
  an unknown white assert.
*/
extern void blaze_color_from_lab(real64 lightness, real64 a, real64 b, BColorWhite white, real64 alpha, BColor *out);

/*
Summary: initializes a BColor from LCH.
Description: LCH; finite L and radian hue, finite nonnegative chroma.
  D50 is adapted to D65 with Bradford; RGB is not gamut-clipped.
Params: out  receives the colour, with alpha in 0..1
Ownership: out is borrowed for the call; no pointers are retained.
Errors:
  NULL out, non-finite inputs, unrepresentable RGB or alpha outside 0..1 assert;
  negative chroma or an unknown white asserts.
*/
extern void blaze_color_from_lch(real64 lightness, real64 chroma, real64 hue, BColorWhite white, real64 alpha, BColor *out);

/*
Summary: initializes a BColor from Oklab.
Description: Oklab; finite L/a/b. Nominal L is 0..1.
Params: out  receives the colour, with alpha in 0..1
Ownership: out is borrowed for the call; no pointers are retained.
Errors:
  NULL out, non-finite inputs, unrepresentable RGB or alpha outside 0..1 assert.
*/
extern void blaze_color_from_oklab(real64 lightness, real64 a, real64 b, real64 alpha, BColor *out);

/*
Summary: initializes a BColor from Oklch.
Description: Oklch; finite L and radian hue, finite nonnegative chroma.
Params: out  receives the colour, with alpha in 0..1
Ownership: out is borrowed for the call; no pointers are retained.
Errors:
  NULL out, non-finite inputs, unrepresentable RGB or alpha outside 0..1 assert;
  negative chroma asserts.
*/
extern void blaze_color_from_oklch(real64 lightness, real64 chroma, real64 hue, real64 alpha, BColor *out);

/*
Summary: converts a BColor to linear-light sRGB.
Description: writes linear-light sRGB red, green, blue, then alpha.
Params: out  writes four elements; must not overlap color
Ownership: color and out are borrowed for the call.
Errors: NULL pointers assert.
*/
extern void blaze_color_to_linear_rgb(const BColor *color, real64 out[4]);

/*
Summary: converts a BColor to HSL.
Description: writes hue, saturation, lightness, then alpha.
  Requires in-gamut sRGB; hue is 0..tau (exclusive), zero for grey.
Params: out  writes four elements; must not overlap color
Ownership: color and out are borrowed for the call.
Errors: NULL pointers, out-of-gamut RGB assert.
*/
extern void blaze_color_to_hsl(const BColor *color, real64 out[4]);

/*
Summary: converts a BColor to HSV.
Description: writes hue, saturation, value, then alpha.
  Requires in-gamut sRGB; hue is 0..tau (exclusive), zero for grey.
Params: out  writes four elements; must not overlap color
Ownership: color and out are borrowed for the call.
Errors: NULL pointers, out-of-gamut RGB assert.
*/
extern void blaze_color_to_hsv(const BColor *color, real64 out[4]);

/*
Summary: converts a BColor to HWB.
Description: writes hue, whiteness, blackness, then alpha.
  Requires in-gamut sRGB; hue is 0..tau (exclusive), zero for grey.
Params: out  writes four elements; must not overlap color
Ownership: color and out are borrowed for the call.
Errors: NULL pointers, out-of-gamut RGB assert.
*/
extern void blaze_color_to_hwb(const BColor *color, real64 out[4]);

/*
Summary: converts a BColor to Lab.
Description: writes Lab L, a, b, then alpha.
  Adapts D65 to the requested reference white with Bradford.
Params: out  writes four elements; must not overlap color
Ownership: color and out are borrowed for the call.
Errors: NULL pointers or unknown white assert.
*/
extern void blaze_color_to_lab(const BColor *color, BColorWhite white, real64 out[4]);

/*
Summary: converts a BColor to LCH.
Description: writes LCH lightness, chroma, hue, then alpha.
  Hue is 0..tau (exclusive), zero when chroma is below 1e-12.
  Adapts D65 to the requested reference white with Bradford.
Params: out  writes four elements; must not overlap color
Ownership: color and out are borrowed for the call.
Errors: NULL pointers or unknown white assert.
*/
extern void blaze_color_to_lch(const BColor *color, BColorWhite white, real64 out[4]);

/*
Summary: converts a BColor to Oklab.
Description: writes Oklab L, a, b, then alpha.
Params: out  writes four elements; must not overlap color
Ownership: color and out are borrowed for the call.
Errors: NULL pointers assert.
*/
extern void blaze_color_to_oklab(const BColor *color, real64 out[4]);

/*
Summary: converts a BColor to Oklch.
Description: writes Oklch lightness, chroma, hue, then alpha.
  Hue is 0..tau (exclusive), zero when chroma is below 1e-12.
Params: out  writes four elements; must not overlap color
Ownership: color and out are borrowed for the call.
Errors: NULL pointers assert.
*/
extern void blaze_color_to_oklch(const BColor *color, real64 out[4]);

/* Summary: packs a BColor as 0xRRGGBBAA, clamping RGB and rounding to bytes. */
static NEXUS_MAYBE_UNUSED uint32 blaze_color_to_rgba8(const BColor *color) {
  uint32 red;
  uint32 green;
  uint32 blue;
  uint32 opacity;

  NEXUS_PROGRAM_PRECONDITION(color != NULL, "Colour must be non-NULL");

  red     = (uint32)((blaze_numerics_clampf64(color->_red, 0.0, 1.0) * 255.0) + 0.5);
  green   = (uint32)((blaze_numerics_clampf64(color->_green, 0.0, 1.0) * 255.0) + 0.5);
  blue    = (uint32)((blaze_numerics_clampf64(color->_blue, 0.0, 1.0) * 255.0) + 0.5);
  opacity = (uint32)((color->_alpha * 255.0) + 0.5);

  return (red << 24U) | (green << 16U) | (blue << 8U) | opacity;
}

/*
Summary: converts one finite linear-light sRGB channel to encoded sRGB.
Description: odd extension preserves the sign of negative channels.
Returns: the encoded component, without gamut clipping.
*/
extern real64 blaze_color_srgb_encode_get(real64 linear);

/*
Summary: converts one encoded sRGB channel to linear light.
Description: odd extension preserves the sign of negative channels.
Returns: the linear-light component, without gamut clipping.
*/
extern real64 blaze_color_srgb_decode_get(real64 encoded);

/*
Summary: composites a BColor foreground over a BColor background.
Description:
  Source-over in encoded sRGB with straight alpha, consistent with the
  packed sRGB operation. Supports translucent backgrounds. A fully
  transparent result has zero RGB. Output may alias either input.
Ownership: all pointers are borrowed for the call.
Errors: NULL pointers assert.
*/
extern void blaze_color_composite(const BColor *foreground, const BColor *background, BColor *out);

/*
Summary: gets WCAG relative luminance from an opaque in-gamut BColor.
Returns: luminance in 0..1, without byte quantization.
Ownership: color is borrowed for the call.
Errors: NULL, translucent or out-of-gamut color asserts.
*/
extern real64 blaze_color_luminance_get(const BColor *color);

/*
Summary: gets the WCAG contrast ratio of two opaque in-gamut BColor values.
Returns: contrast in 1..21, independent of order.
Ownership: inputs are borrowed for the call.
Errors: NULL, translucent or out-of-gamut inputs assert.
*/
extern real64 blaze_color_wcag_contrast_get(const BColor *first, const BColor *second);

/*
Summary: gets signed APCA 0.0.98G-4g contrast of opaque in-gamut BColor values.
Returns: signed Lc; positive for dark text on a light background.
Ownership: inputs are borrowed for the call.
Errors: NULL, translucent or out-of-gamut inputs assert.
*/
extern real64 blaze_color_apca_contrast_get(const BColor *text, const BColor *background);

/*
Summary: gets the CIEDE2000 difference of two opaque BColor values under D65.
Returns: nonnegative difference without byte quantization.
Ownership: inputs are borrowed for the call.
Errors:
  NULL or translucent inputs assert. Converted Lab must have L in 0..100
  and a/b in -200..200, as required by blaze_color_lab_delta_e_2000_get.
*/
extern real64 blaze_color_delta_e_2000_get(const BColor *first, const BColor *second);

/* ---------------------------------------------------------------------------- */
/* PACKED sRGB AND RAW Lab BOUNDARIES                                            */
/* ---------------------------------------------------------------------------- */

/*
Summary: composites a packed 0xRRGGBBAA sRGB foreground over an opaque background.
Description: source-over in encoded sRGB, rounded to the nearest channel byte; the result is opaque.
Returns: the packed opaque result.
Errors: a non-opaque background asserts.
*/
extern uint32 blaze_color_srgb_composite(uint32 foreground, uint32 background);

/*
Summary: the WCAG relative luminance of packed opaque 0xRRGGBBAA sRGB, in 0..1.
Returns: relative luminance, with the WCAG 2.2 0.04045 transfer breakpoint.
Errors: a non-opaque colour asserts; composite it onto the intended backdrop first.
*/
extern real64 blaze_color_srgb_luminance_get(uint32 color);

/*
Summary: the WCAG contrast ratio of two packed opaque sRGB colours, in 1..21.
Returns: the luminance contrast ratio, independent of argument order.
Errors: a non-opaque colour asserts; composite it onto the intended backdrop first.
*/
extern real64 blaze_color_srgb_wcag_contrast_get(uint32 first, uint32 second);

/*
Summary: APCA 0.0.98G-4g contrast of opaque packed sRGB text over background.
Description: follows the Myndex soft-black clamp, polarity exponents, low clip and offsets. This is a contrast metric, not a font-size conformance test.
Returns: signed Lc, positive for dark text on light, negative for light text on dark.
Errors: a non-opaque colour asserts; composite it onto the intended backdrop first.
*/
extern real64 blaze_color_srgb_apca_contrast_get(uint32 text, uint32 background);

/*
Summary: CIEDE2000 difference of two CIELAB colours under the same reference white, kL=kC=kH=1.
Description: colour separation, not a measure of text legibility. Implements the zero-chroma and hue-wrap cases from Sharma, Wu and Dalal (2005).
Params: first, second  borrowed arrays of L, a, b under the same white
Returns: the nonnegative colour difference.
Ownership: inputs are borrowed for the call.
Errors: NULL inputs or non-finite or out-of-range components assert; L must be 0..100 and a/b -200..200.
*/
extern real64 blaze_color_lab_delta_e_2000_get(const real64 first[3], const real64 second[3]);

/*
Summary: CIEDE2000 difference of two opaque packed sRGB colours, using D65 and unit weighting factors.
Returns: nonnegative colour difference.
Errors: a non-opaque colour asserts.
*/
extern real64 blaze_color_srgb_delta_e_2000_get(uint32 first, uint32 second);
