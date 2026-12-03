# 0001. Unified color value

## Status
Proposed — implementation draft for Mr. Hoorn to finalize.

## Context and Problem Statement

Blaze exposed separate sRGB, Lab and Oklab structs and one-way conversions.
Callers had to select and carry a representation through intermediate work,
manually chain conversions, and keep alpha separately. Mr. Hoorn requested
one `BColor` with constructors and representation converters.

## Decision Drivers

- One caller-owned color value, with no allocation or destruction.
- Preserve floating-point components, transparency and out-of-gamut colors.
- Keep representation choices at input and output boundaries.
- Avoid a format tag and conversion dispatch on every color operation.
- Retain the established packed sRGB metrics at application boundaries.

## Considered Options

1. A fixed extended sRGB value with straight alpha and explicit conversions.
2. A tagged union retaining each color's original representation.

## Decision Outcome

Use four fixed `real64` components in `BColor`: extended encoded sRGB and
straight alpha. Underscored fields are private by convention. Constructors
initialize caller-owned storage; converters write components followed by
alpha into a four-element caller-owned array. Packed RGBA conversion uses
`0xRRGGBBAA` and performs gamut clipping and nearest-byte rounding.

Lab and LCH constructors/converters select D50 or D65 explicitly. Bradford
adaptation resolves the white at the boundary, rather than storing it in
`BColor`. HSL, HSV and HWB outputs require in-gamut RGB; the library asserts
rather than silently clipping an out-of-gamut color. Hue uses radians.

Color operations consume `BColor` directly and avoid byte quantization.
Source-over compositing remains in encoded sRGB, matching the existing
packed operation, and supports translucent backgrounds. Luminance and
contrast require opaque in-gamut inputs. Existing packed operations remain
available. The raw Lab CIEDE2000 boundary takes two three-element arrays;
this retains the published Lab reference vectors without a round trip
through RGB, including the discontinuous 180-degree hue cases.

### Pros and Cons of the Options

The fixed value gives every caller one contract, makes sRGB UI conversions
cheap and keeps alpha attached to the color. It consumes 32 bytes per value
and conversion to perceptual spaces requires arithmetic. Repeated round
trips can accumulate floating-point error; conversions are not lossless
serialization of the original representation.

A tagged union would retain original components and avoid an initial
conversion. It would also require a tag, larger storage or padding, and
representation dispatch in each operation. It would preserve multiple
internal contracts and complicate value manipulation, so it was rejected.

## Consequences

`BColorSrgb`, `BColorLab`, `BColorOklab` and the old pairwise conversions are
removed. Persona now constructs one color for every syntax and packs only
at its output boundary. Ruleforge's Lab list output uses a converter, while
its raw Lab comparison passes arrays directly. This is a source and ABI
change for users of the removed structs and conversion entry points.

Alpha stays in 0..1. Floating Lab and Oklab lightness can extend beyond
their nominal ranges so out-of-gamut round trips remain possible.
Constructors assert invalid numeric inputs and unrepresentable RGB results;
application parsers normalize user-facing bounded coordinates. RGB values
outside 0..1 survive floating conversions; packing explicitly clips them.
The representation is ABI-stable across `f_real` precision configurations.

Conversion mechanics follow [CSS Color 4, color conversion code](https://www.w3.org/TR/css-color-4/#color-conversion-code),
with Blaze's existing D65 matrix and white retained for metric continuity.
The reverse matrix and Bradford adaptation use matching numerical inverses.
Oklab uses [Bjorn Ottosson's published matrices](https://bottosson.github.io/posts/oklab/).
