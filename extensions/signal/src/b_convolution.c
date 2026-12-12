#include <nexus.h>

#include <blaze.h>

#include "../blaze_signal.h"

#define B_CONVOLUTION_LENGTH_LIMIT ((size_t)1U << 28U)

/*
How many multiply-adds of the direct sum cost about as much as one unit of
length * log2(length) of the transforms.
*/
#define B_CONVOLUTION_TRANSFORM_COST 12U

/* The smallest even length at least the given one that factors into 2, 3 and 5. */
static size_t b_convolution_length_find(size_t minimum) {
  size_t length = minimum + (minimum % 2U);

  for (;; length += 2U) {
    size_t rest = length;

    while (rest % 2U == 0) {
      rest /= 2U;
    }

    while (rest % 3U == 0) {
      rest /= 3U;
    }

    while (rest % 5U == 0) {
      rest /= 5U;
    }

    if (rest == 1U) {
      return length;
    }
  }
}

/* The transform length to use, or 0 when summing directly is cheaper. */
static size_t b_convolution_transform_length_get(size_t first_count, size_t second_count) {
  size_t length;
  size_t bits = 0;
  size_t rest;

  if (first_count == 0 || second_count == 0) {
    return 0;
  }

  length = b_convolution_length_find(first_count + second_count - 1U);

  for (rest = length; rest > 1U; rest /= 2U) {
    bits++;
  }

  return first_count * second_count > B_CONVOLUTION_TRANSFORM_COST * length * bits ? length : 0;
}

size_t blaze_convolution_size_get(size_t first_count, size_t second_count, BConvolutionMode mode) {
  if (first_count == 0 || second_count == 0) {
    return 0;
  }

  if (mode == BCM_SAME) {
    return first_count;
  }

  if (mode == BCM_VALID) {
    return (first_count > second_count ? first_count - second_count : second_count - first_count) + 1U;
  }

  return first_count + second_count - 1U;
}

size_t blaze_convolution_workspace_count_get(size_t first_count, size_t second_count) {
  size_t length;

  if (first_count > B_CONVOLUTION_LENGTH_LIMIT || second_count > B_CONVOLUTION_LENGTH_LIMIT) {
    return 0;
  }

  length = b_convolution_transform_length_get(first_count, second_count);

  if (length == 0) {
    return 0;
  }

  /* Two padded inputs, two spectra, the scratch of the transforms and the plan. */
  return (2U * length) + (4U * ((length / 2U) + 1U)) + (2U * length) + (blaze_fourier_plan_bytes_get(BFK_REAL, length) / NEXUS_SIZEOF(real64));
}

/* The part [start, start + count) of the full convolution, summed directly. */
static void b_convolution_direct_run(const real64 *first, size_t first_count, const real64 *second, size_t second_count, size_t start, size_t count,
                                     real64 *out) {
  size_t shift;

  /* Loop over the shorter sequence so that the vectorized runs are long. */
  if (second_count > first_count) {
    const real64 *swap  = first;
    size_t        other = first_count;

    first        = second;
    first_count  = second_count;
    second       = swap;
    second_count = other;
  }

  nexus_memory_bytes_clear(out, count * NEXUS_SIZEOF(real64));

  for (shift = 0; shift < second_count; shift++) {
    size_t begin = start > shift ? start - shift : 0;
    size_t end   = start + count > shift ? start + count - shift : 0;

    end = end < first_count ? end : first_count;

    if (begin < end) {
      blaze_kernel_add_scaledf64(second[shift], first + begin, out + (begin + shift - start), end - begin);
    }
  }
}

static BMathStatus b_convolution_transform_run(const real64 *first, size_t first_count, const real64 *second, size_t second_count, size_t length,
                                               size_t start, size_t count, real64 *out, real64 *workspace) {
  real64       *left           = workspace;
  real64       *right          = left + length;
  size_t        bins           = (length / 2U) + 1U;
  BComplexf64  *left_spectrum  = (BComplexf64 *)(void *)(right + length);
  BComplexf64  *right_spectrum = left_spectrum + bins;
  BComplexf64  *scratch        = right_spectrum + bins;
  BFourierPlan *plan;
  void         *memory = scratch + length;
  size_t        index;
  BMathStatus   status;

  status = blaze_fourier_plan_create(memory, blaze_fourier_plan_bytes_get(BFK_REAL, length), BFK_REAL, length, &plan);

  if (status != BMS_SUCCESS) {
    return status;
  }

  nexus_memory_bytes_clear(workspace, 2U * length * NEXUS_SIZEOF(real64));
  nexus_memory_bytes_copy(first, left, first_count * NEXUS_SIZEOF(real64));
  nexus_memory_bytes_copy(second, right, second_count * NEXUS_SIZEOF(real64));
  status = blaze_fourier_real_transform(plan, left, left_spectrum, scratch);

  if (status == BMS_SUCCESS) {
    status = blaze_fourier_real_transform(plan, right, right_spectrum, scratch);
  }

  if (status != BMS_SUCCESS) {
    return status;
  }

  for (index = 0; index < bins; index++) {
    left_spectrum[index] = blaze_complexf64_mul(left_spectrum[index], right_spectrum[index]);
  }

  status = blaze_fourier_real_invert(plan, left_spectrum, left, scratch);

  if (status == BMS_SUCCESS) {
    nexus_memory_bytes_copy(left + start, out, count * NEXUS_SIZEOF(real64));
  }

  return status;
}

BMathStatus blaze_convolution_sequence_compute(const real64 *first, size_t first_count, const real64 *second, size_t second_count,
                                               BConvolutionMode mode, real64 *out, real64 *workspace, size_t workspace_count) {
  size_t smaller;
  size_t start = 0;
  size_t count;
  size_t length;

  NEXUS_PROGRAM_PRECONDITION(first != NULL && second != NULL && out != NULL, "%s", "convolution arguments must not be NULL");

  if (first_count == 0 || second_count == 0 || first_count > B_CONVOLUTION_LENGTH_LIMIT || second_count > B_CONVOLUTION_LENGTH_LIMIT ||
      mode < BCM_FULL || mode > BCM_VALID) {
    return BMS_INVALID_ARGUMENT;
  }

  smaller = first_count < second_count ? first_count : second_count;
  count   = blaze_convolution_size_get(first_count, second_count, mode);

  if (mode == BCM_SAME) {
    start = (second_count - 1U) / 2U;
  } else if (mode == BCM_VALID) {
    start = smaller - 1U;
  }

  length = b_convolution_transform_length_get(first_count, second_count);

  if (length == 0) {
    b_convolution_direct_run(first, first_count, second, second_count, start, count, out);
    return BMS_SUCCESS;
  }

  if (workspace == NULL || workspace_count < blaze_convolution_workspace_count_get(first_count, second_count)) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  return b_convolution_transform_run(first, first_count, second, second_count, length, start, count, out, workspace);
}

BMathStatus blaze_convolution_sequence_correlate(const real64 *first, size_t first_count, const real64 *second, size_t second_count,
                                                 BConvolutionMode mode, real64 *out, real64 *reversed, real64 *workspace, size_t workspace_count) {
  size_t index;

  NEXUS_PROGRAM_PRECONDITION(first != NULL && second != NULL && out != NULL && reversed != NULL, "%s", "correlation arguments must not be NULL");

  for (index = 0; index < second_count; index++) {
    reversed[index] = second[second_count - 1U - index];
  }

  return blaze_convolution_sequence_compute(first, first_count, reversed, second_count, mode, out, workspace, workspace_count);
}
