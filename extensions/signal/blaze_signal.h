/*
Summary: Fourier transforms, convolution, windows, digital filters and power
  spectra over arrays of real64.
Layer: an optional extension over Blaze core.
*/
#pragma once

#include <nexus.h>
#include <blaze.h>

/* -------------------------------------------------------------------------- */
/* FOURIER TRANSFORMS                                                         */
/* -------------------------------------------------------------------------- */

/*
Summary: the precomputed factors of transforms of one length.
Description:
  A plan lives in caller memory and is not changed by transforming, so threads
  may share it, each with its own scratch.
*/
typedef struct BFourierPlan BFourierPlan;

typedef enum BFourierKind {
  BFK_COMPLEX, /* complex to complex */
  BFK_REAL     /* length reals to length / 2 + 1 complex values and back */
} BFourierKind;

/* Summary: the bytes a plan needs, or 0 when the length is 0 or too large. */
extern NEXUS_NODISCARD size_t blaze_fourier_plan_bytes_get(BFourierKind kind, size_t length);

/*
Summary: build a plan in the caller's memory.
Params: memory  aligned for a real64
Returns: BMS_SUCCESS, BMS_INVALID_ARGUMENT or BMS_WORKSPACE_TOO_SMALL.
Errors: NULL pointers assert.
Complexity: O(length) sines and cosines. Lengths made of the primes up to 13 are
  transformed directly; others go through a convolution of a longer length.
*/
extern NEXUS_NODISCARD BMathStatus blaze_fourier_plan_create(void *memory, size_t bytes, BFourierKind kind, size_t length, BFourierPlan **out);

/* Summary: the complex scratch elements every transform of this plan needs. */
extern NEXUS_NODISCARD size_t blaze_fourier_scratch_count_get(const BFourierPlan *plan);

/*
Summary: the discrete Fourier transform, or its inverse.
Description:
  out[k] = sum over n of in[n] exp(-2 pi i k n / length). The inverse uses +i and
  divides by length, so it undoes the transform (NumPy's convention).
Params:
  plan     of kind BFK_COMPLEX
  out      length values; may be in
  scratch  blaze_fourier_scratch_count_get values, apart from in and out
Returns: BMS_SUCCESS or BMS_INVALID_ARGUMENT (the wrong kind of plan).
Errors: NULL pointers assert.
Complexity: O(length log length).
*/
extern NEXUS_NODISCARD BMathStatus blaze_fourier_complex_transform(const BFourierPlan *plan, const BComplexf64 *in, BComplexf64 *out,
                                                                   BComplexf64 *scratch, boolean inverse);

/*
Summary: the transform of real values: the first length / 2 + 1 outputs, the rest
  being their conjugates.
Params: plan  of kind BFK_REAL
Returns: as blaze_fourier_complex_transform.
*/
extern NEXUS_NODISCARD BMathStatus blaze_fourier_real_transform(const BFourierPlan *plan, const real64 *in, BComplexf64 *out, BComplexf64 *scratch);

/*
Summary: the real values with the given first half of a transform.
Description:
  The imaginary parts of the first value and, for an even length, of the last are
  taken as 0, as they are for any transform of reals.
Returns: as blaze_fourier_complex_transform.
*/
extern NEXUS_NODISCARD BMathStatus blaze_fourier_real_invert(const BFourierPlan *plan, const BComplexf64 *in, real64 *out, BComplexf64 *scratch);

/* -------------------------------------------------------------------------- */
/* CONVOLUTION                                                                */
/* -------------------------------------------------------------------------- */

typedef enum BConvolutionMode {
  BCM_FULL, /* every overlap: first + second - 1 values */
  BCM_SAME, /* the middle first_count values of the full result */
  BCM_VALID /* only complete overlaps: larger - smaller + 1 values */
} BConvolutionMode;

/* Summary: the output length, or 0 for an empty input. */
extern NEXUS_NODISCARD size_t blaze_convolution_size_get(size_t first_count, size_t second_count, BConvolutionMode mode);

/*
Summary: the real64 workspace a convolution of these sizes needs.
Description:
  0 when summing directly is cheaper; otherwise it is done by Fourier
  transforms. Which of the two depends only on the sizes.
*/
extern NEXUS_NODISCARD size_t blaze_convolution_workspace_count_get(size_t first_count, size_t second_count);

/*
Summary: out[k] = sum over i of first[i] second[k - i] (SciPy's convolve).
Params:
  out        blaze_convolution_size_get values, apart from both inputs
  workspace  blaze_convolution_workspace_count_get values; NULL when that is 0
Returns: BMS_SUCCESS, BMS_INVALID_ARGUMENT or BMS_WORKSPACE_TOO_SMALL.
Errors: NULL inputs or out assert.
*/
extern NEXUS_NODISCARD BMathStatus blaze_convolution_sequence_compute(const real64 *first, size_t first_count, const real64 *second,
                                                                      size_t second_count, BConvolutionMode mode, real64 *out, real64 *workspace,
                                                                      size_t workspace_count);

/*
Summary: how well second matches first at every shift (SciPy's correlate): the
  convolution of first with second reversed.
Params: reversed  second_count values of scratch
Returns: as blaze_convolution_sequence_compute.
*/
extern NEXUS_NODISCARD BMathStatus blaze_convolution_sequence_correlate(const real64 *first, size_t first_count, const real64 *second,
                                                                        size_t second_count, BConvolutionMode mode, real64 *out, real64 *reversed,
                                                                        real64 *workspace, size_t workspace_count);

/* -------------------------------------------------------------------------- */
/* WINDOWS                                                                    */
/* -------------------------------------------------------------------------- */

typedef enum BWindowKind {
  BWK_RECTANGULAR,
  BWK_BARTLETT,
  BWK_HANN,
  BWK_HAMMING,
  BWK_BLACKMAN,
  BWK_BLACKMAN_HARRIS,
  BWK_KAISER /* parameter is beta */
} BWindowKind;

/*
Summary: the values of a window function.
Params:
  parameter  of the Kaiser window; ignored by the others
  periodic   TRUE for spectral analysis (one period of length count), FALSE for
             filter design (symmetric, both ends alike)
Returns: BMS_SUCCESS or BMS_INVALID_ARGUMENT.
Errors: a NULL out asserts.
*/
extern NEXUS_NODISCARD BMathStatus blaze_window_values_compute(BWindowKind kind, real64 parameter, size_t count, boolean periodic, real64 *out);

/* -------------------------------------------------------------------------- */
/* DIGITAL FILTERS                                                            */
/* -------------------------------------------------------------------------- */

/* Which frequencies a filter keeps. */
typedef enum BFilterBand {
  BFB_LOWPASS,
  BFB_HIGHPASS,
  BFB_BANDPASS,
  BFB_BANDSTOP
} BFilterBand;

/* The highest order blaze_filter_butterworth_design takes. */
#define BLAZE_FILTER_ORDER_LIMIT 32U

/*
Summary: a second order filter section,
  (b0 + b1 z^-1 + b2 z^-2) / (1 + a1 z^-1 + a2 z^-2).
Description: the layout of one row of SciPy's sos arrays, whose a0 is 1.
*/
typedef struct BFilterSection {
  real64 b0;
  real64 b1;
  real64 b2;
  real64 a0; /* must be 1 */
  real64 a1;
  real64 a2;
} BFilterSection;

/*
Summary: design a finite impulse response filter by windowing the ideal one
  (SciPy's firwin), with gain 1 in the middle of the passband.
Params:
  low, high  cutoffs as fractions of half the sampling rate, in (0, 1); high is
             used by the band filters only and must exceed low
  window     count symmetric window values
  taps       the count coefficients; highpass and bandstop need an odd count
Returns: BMS_SUCCESS or BMS_INVALID_ARGUMENT.
Errors: NULL pointers assert.
*/
extern NEXUS_NODISCARD BMathStatus blaze_filter_fir_design(BFilterBand band, real64 low, real64 high, const real64 *window, size_t count,
                                                           real64 *taps);

/*
Summary: filter with a finite impulse response: out[n] = sum of taps[j] in[n - j].
Params:
  history  NULL to take the past as silence; else tap_count - 1 past inputs, the
           latest last, updated so that the next block continues seamlessly
  out      count values, apart from in
Returns: BMS_SUCCESS or BMS_INVALID_ARGUMENT.
Errors: NULL taps, in or out assert.
Complexity: O(count tap_count).
*/
extern NEXUS_NODISCARD BMathStatus blaze_filter_fir_apply(const real64 *taps, size_t tap_count, real64 *history, const real64 *in, size_t count,
                                                          real64 *out);

/*
Summary: run a cascade of second order sections (SciPy's sosfilt).
Description: a state that decays while the input is silent passes into
  subnormal numbers, which on x86 cost about 170 times as much. Blaze keeps the
  caller's floating-point setting; where time matters, flush around the block
  loop with nexus_platform_denormal_policy_push(NDP_FLUSH).
Params:
  state  2 * section_count values, zeros to start from rest; updated
  out    count values; may be in
Returns: BMS_SUCCESS or BMS_INVALID_ARGUMENT (a0 other than 1).
Errors: NULL pointers assert.
Complexity: O(count section_count).
*/
extern NEXUS_NODISCARD BMathStatus blaze_filter_sections_apply(const BFilterSection *sections, size_t section_count, real64 *state, const real64 *in,
                                                               size_t count, real64 *out);

/*
Summary: design a Butterworth filter as second order sections: maximally flat,
  down 3 dB at the cutoffs.
Params:
  order     1 to BLAZE_FILTER_ORDER_LIMIT; band filters have twice this order
  low, high  as for blaze_filter_fir_design
  sections   capacity entries; (order + 1) / 2 are needed, or order for bands
Returns: BMS_SUCCESS, BMS_INVALID_ARGUMENT or BMS_WORKSPACE_TOO_SMALL.
Errors: NULL pointers assert.
*/
extern NEXUS_NODISCARD BMathStatus blaze_filter_butterworth_design(BFilterBand band, uint32 order, real64 low, real64 high, BFilterSection *sections,
                                                                   size_t capacity, size_t *out_count);

/* -------------------------------------------------------------------------- */
/* POWER SPECTRA                                                              */
/* -------------------------------------------------------------------------- */

/*
Summary: the real64 workspace of blaze_spectrum_power_estimate for segments of
  the plan's length.
*/
extern NEXUS_NODISCARD size_t blaze_spectrum_workspace_count_get(const BFourierPlan *plan);

/*
Summary: estimate the power spectral density by Welch's method: windowed,
  overlapping segments, their means removed, their power averaged.
Description:
  One sided, so that the sum times the bin width is the mean square. Bin k is at
  k * sample_rate / segment. Matches SciPy's welch with density scaling.
Params:
  plan     of kind BFK_REAL; its length is the segment length
  window   one value per segment element, not all zero
  overlap  elements shared by neighbouring segments, below the segment length
  out      segment / 2 + 1 values
Returns: BMS_SUCCESS, BMS_INVALID_ARGUMENT (also a signal shorter than a
  segment) or BMS_WORKSPACE_TOO_SMALL.
Errors: NULL pointers assert.
*/
extern NEXUS_NODISCARD BMathStatus blaze_spectrum_power_estimate(const BFourierPlan *plan, const real64 *signal, size_t count, const real64 *window,
                                                                 size_t overlap, real64 sample_rate, real64 *workspace, size_t workspace_count,
                                                                 real64 *out);
