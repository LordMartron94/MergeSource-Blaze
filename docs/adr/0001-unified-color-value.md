# Keep one floating-point color value

Separate color structs forced callers to chain conversions and carry alpha
separately. Blaze stores extended encoded sRGB and straight alpha together
in four caller-owned `real64` components so operations need no format dispatch
and floating conversions preserve out-of-gamut colors.

## Considered Options

A tagged union could preserve the original components exactly, at the cost
of a tag, padding and a representation branch in each operation.

## Consequences

Replacing the pairwise APIs breaks source and binary compatibility. Conversion
round trips can accumulate error. Packing clips to gamut, while HSL, HSV and
HWB output require in-gamut RGB. Source-over stays in encoded sRGB for
compatibility. Raw Lab comparisons bypass conversion to preserve reference
results at the 180-degree hue discontinuity.

Conversions use [CSS Color 4](https://www.w3.org/TR/css-color-4/#color-conversion-code)
and [Ottosson’s Oklab matrices](https://bottosson.github.io/posts/oklab/).
Blaze keeps its D65 matrix and white for metric continuity and adapts D50
and D65 at the Lab and LCH boundaries.
