#include <nexus.h>

#include <blaze.h>

#include "../blaze_tensor.h"

/* Contiguous row-major, ignoring the strides of axes of size 1. */
static boolean b_network_is_packed(const BTensorf64 *tensor) {
  size_t stride = 1;
  uint32 axis;

  if (tensor->elements == NULL || tensor->rank > BLAZE_TENSOR_RANK_LIMIT) {
    return FALSE;
  }

  for (axis = tensor->rank; axis > 0; axis--) {
    if (tensor->shape[axis - 1U] == 0 || (tensor->shape[axis - 1U] != 1U && tensor->stride[axis - 1U] != stride)) {
      return FALSE;
    }

    stride *= tensor->shape[axis - 1U];
  }

  return TRUE;
}

static boolean b_network_shapes_equal(const BTensorf64 *one, const BTensorf64 *other) {
  uint32 axis;

  if (one->rank != other->rank) {
    return FALSE;
  }

  for (axis = 0; axis < one->rank; axis++) {
    if (one->shape[axis] != other->shape[axis]) {
      return FALSE;
    }
  }

  return TRUE;
}

/* Every tensor present must be packed and shaped like the first. */
static BMathStatus b_network_alike_validate(const BTensorf64 *first, const BTensorf64 *second, const BTensorf64 *third) {
  if (!b_network_is_packed(first) || !b_network_is_packed(second) || (third != NULL && !b_network_is_packed(third)) || first->rank == 0) {
    return BMS_INVALID_ARGUMENT;
  }

  if (!b_network_shapes_equal(first, second) || (third != NULL && !b_network_shapes_equal(first, third))) {
    return BMS_SHAPE_MISMATCH;
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_network_softmax_compute(const BTensorf64 *logits, boolean logarithm, BTensorf64 *out) {
  size_t      count;
  size_t      length;
  size_t      start;
  BMathStatus status;

  NEXUS_PROGRAM_PRECONDITION(logits != NULL && out != NULL, "%s", "tensors must not be NULL");

  status = b_network_alike_validate(logits, out, NULL);

  if (status != BMS_SUCCESS) {
    return status;
  }

  count  = blaze_tensor_element_count_get(logits);
  length = logits->shape[logits->rank - 1U];

  for (start = 0; start < count; start += length) {
    const real64 *source = logits->elements + start;
    real64       *target = out->elements + start;
    real64        most   = source[0];
    real64        total  = 0;
    size_t        index;

    for (index = 1; index < length; index++) {
      most = source[index] > most ? source[index] : most;
    }

    for (index = 0; index < length; index++) {
      real64 shifted = source[index] - most;
      real64 weight  = blaze_numerics_expf64(shifted);

      total += weight;
      target[index] = logarithm ? shifted : weight;
    }

    if (logarithm) {
      real64 offset = blaze_numerics_logf64(total);

      for (index = 0; index < length; index++) {
        target[index] -= offset;
      }
    } else {
      for (index = 0; index < length; index++) {
        target[index] /= total;
      }
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_network_softmax_gradient_compute(boolean logarithm, const BTensorf64 *output, const BTensorf64 *output_gradient,
                                                   BTensorf64 *gradient) {
  size_t      count;
  size_t      length;
  size_t      start;
  BMathStatus status;

  NEXUS_PROGRAM_PRECONDITION(output != NULL && output_gradient != NULL && gradient != NULL, "%s", "tensors must not be NULL");

  status = b_network_alike_validate(output, output_gradient, gradient);

  if (status != BMS_SUCCESS) {
    return status;
  }

  count  = blaze_tensor_element_count_get(output);
  length = output->shape[output->rank - 1U];

  for (start = 0; start < count; start += length) {
    const real64 *value    = output->elements + start;
    const real64 *incoming = output_gradient->elements + start;
    real64       *target   = gradient->elements + start;
    size_t        index;

    if (logarithm) {
      real64 total = blaze_kernel_sumf64(incoming, length);

      for (index = 0; index < length; index++) {
        target[index] += incoming[index] - (blaze_numerics_expf64(value[index]) * total);
      }
    } else {
      real64 total = blaze_kernel_dotf64(value, incoming, length);

      for (index = 0; index < length; index++) {
        target[index] += value[index] * (incoming[index] - total);
      }
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_network_cross_entropy_compute(const BTensorf64 *logits, const uint32 *labels, real64 scale, BTensorf64 *gradient,
                                                real64 *out_loss) {
  uint32      rows;
  uint32      classes;
  uint32      row;
  real64      total = 0;
  BMathStatus status;

  NEXUS_PROGRAM_PRECONDITION(logits != NULL && labels != NULL && out_loss != NULL, "%s", "cross entropy arguments must not be NULL");

  status = b_network_alike_validate(logits, gradient != NULL ? gradient : logits, NULL);

  if (status != BMS_SUCCESS || logits->rank != 2U) {
    return status != BMS_SUCCESS ? status : BMS_SHAPE_MISMATCH;
  }

  rows    = logits->shape[0];
  classes = logits->shape[1];

  for (row = 0; row < rows; row++) {
    if (labels[row] >= classes) {
      return BMS_INVALID_ARGUMENT;
    }
  }

  for (row = 0; row < rows; row++) {
    const real64 *line = logits->elements + ((size_t)row * classes);
    real64        normalizer;

    status = blaze_numerics_log_sum_expf64(line, classes, &normalizer);

    if (status != BMS_SUCCESS) {
      return status;
    }

    total += normalizer - line[labels[row]];

    if (gradient != NULL) {
      real64 *target = gradient->elements + ((size_t)row * classes);
      real64  weight = scale / (real64)rows;
      uint32  column;

      for (column = 0; column < classes; column++) {
        target[column] += weight * blaze_numerics_expf64(line[column] - normalizer);
      }

      target[labels[row]] -= weight;
    }
  }

  *out_loss = total / (real64)rows;

  return BMS_SUCCESS;
}

/* The sizes of one convolution. */
typedef struct BNetworkWindow {
  size_t batches;
  size_t channels;
  size_t height;
  size_t width;
  size_t filters;
  size_t kernel_height;
  size_t kernel_width;
  size_t out_height;
  size_t out_width;
  size_t stride;
  size_t padding;
} BNetworkWindow;

static BMathStatus b_network_convolution_validate(const BTensorf64 *input, const BTensorf64 *weights, uint32 stride, uint32 padding,
                                                  const BTensorf64 *output, BNetworkWindow *window) {
  if (!b_network_is_packed(input) || !b_network_is_packed(weights) || !b_network_is_packed(output) || stride == 0 || input->rank != 4U ||
      weights->rank != 4U || output->rank != 4U) {
    return BMS_INVALID_ARGUMENT;
  }

  window->batches       = input->shape[0];
  window->channels      = input->shape[1];
  window->height        = input->shape[2];
  window->width         = input->shape[3];
  window->filters       = weights->shape[0];
  window->kernel_height = weights->shape[2];
  window->kernel_width  = weights->shape[3];
  window->stride        = stride;
  window->padding       = padding;

  if (weights->shape[1] != window->channels || window->kernel_height > window->height + (2U * window->padding) ||
      window->kernel_width > window->width + (2U * window->padding)) {
    return BMS_SHAPE_MISMATCH;
  }

  window->out_height = ((window->height + (2U * window->padding) - window->kernel_height) / window->stride) + 1U;
  window->out_width  = ((window->width + (2U * window->padding) - window->kernel_width) / window->stride) + 1U;

  if (output->shape[0] != window->batches || output->shape[1] != window->filters || output->shape[2] != window->out_height ||
      output->shape[3] != window->out_width) {
    return BMS_SHAPE_MISMATCH;
  }

  return BMS_SUCCESS;
}

/* The output positions [*first, *end) whose sample at offset lies inside an input of the given extent. */
static void b_network_range_get(const BNetworkWindow *window, size_t offset, size_t extent, size_t outputs, size_t *first, size_t *end) {
  size_t stride = window->stride;

  *first = window->padding > offset ? (window->padding - offset + stride - 1U) / stride : 0;
  *end   = extent + window->padding > offset ? (extent + window->padding - offset + stride - 1U) / stride : 0;
  *end   = *end < outputs ? *end : outputs;
}

/* What a traversal of a convolution does with each run of matching positions. */
typedef enum BNetworkPass {
  BNP_FORWARD,
  BNP_INPUT_GRADIENT,
  BNP_WEIGHT_GRADIENT
} BNetworkPass;

/*
Visits, for one (image, filter, channel, kernel element), every pair of output
position and input sample. source and target depend on the pass: forward reads
the input and writes the output, the input gradient reads the output gradient and
writes the input gradient, the weight gradient reads both and returns their dot.
*/
static real64 b_network_plane_run(const BNetworkWindow *window, BNetworkPass pass, const real64 *input, const real64 *output, real64 *target,
                                  real64 weight, size_t kernel_row, size_t kernel_column) {
  size_t stride = window->stride;
  real64 total  = 0;
  size_t top;
  size_t bottom;
  size_t left;
  size_t right;
  size_t row;

  b_network_range_get(window, kernel_row, window->height, window->out_height, &top, &bottom);
  b_network_range_get(window, kernel_column, window->width, window->out_width, &left, &right);

  if (left >= right) {
    return 0;
  }

  for (row = top; row < bottom; row++) {
    size_t sample = (((row * stride) + kernel_row - window->padding) * window->width) + (left * stride) + kernel_column - window->padding;
    size_t place  = (row * window->out_width) + left;
    size_t count  = right - left;
    size_t index;

    if (pass == BNP_FORWARD) {
      if (stride == 1U) {
        blaze_kernel_add_scaledf64(weight, input + sample, target + place, count);
      } else {
        for (index = 0; index < count; index++) {
          target[place + index] += weight * input[sample + (index * stride)];
        }
      }
    } else if (pass == BNP_INPUT_GRADIENT) {
      if (stride == 1U) {
        blaze_kernel_add_scaledf64(weight, output + place, target + sample, count);
      } else {
        for (index = 0; index < count; index++) {
          target[sample + (index * stride)] += weight * output[place + index];
        }
      }
    } else if (stride == 1U) {
      total += blaze_kernel_dotf64(input + sample, output + place, count);
    } else {
      for (index = 0; index < count; index++) {
        total += input[sample + (index * stride)] * output[place + index];
      }
    }
  }

  return total;
}

/*
One convolution job. A unit is a part no other unit writes to: an output plane
(image, filter) going forward, an input plane (image, channel) or a weight plane
(filter, channel) coming back. Splitting units over threads changes no result.
*/
typedef struct BNetworkConvolution {
  BNetworkWindow window;
  BNetworkPass   pass;
  const real64  *input;
  const real64  *weights;
  const real64  *output;
  real64        *target;
} BNetworkConvolution;

static void b_network_convolution_range(uint_large begin, uint_large end, uint32 participant, void *user_data) {
  const BNetworkConvolution *job       = (const BNetworkConvolution *)user_data;
  const BNetworkWindow      *window    = &job->window;
  size_t                     plane     = window->height * window->width;
  size_t                     out_plane = window->out_height * window->out_width;
  size_t                     kernel    = window->kernel_height * window->kernel_width;
  size_t                     per_group = job->pass == BNP_FORWARD ? window->filters : window->channels;
  size_t                     others    = window->batches;
  size_t                     unit;
  size_t                     other;
  size_t                     row;
  size_t                     column;

  (void)participant;

  if (job->pass == BNP_FORWARD) {
    others = window->channels;
  } else if (job->pass == BNP_INPUT_GRADIENT) {
    others = window->filters;
  }

  for (unit = begin; unit < end; unit++) {
    size_t group  = unit / per_group; /* image, or filter for the weights */
    size_t member = unit % per_group; /* filter, or channel */

    for (other = 0; other < others; other++) {
      size_t batch   = job->pass == BNP_WEIGHT_GRADIENT ? other : group;
      size_t filter  = member;
      size_t channel = other;
      size_t sample;
      size_t place;
      size_t first_weight;

      if (job->pass == BNP_INPUT_GRADIENT) {
        filter  = other;
        channel = member;
      } else if (job->pass == BNP_WEIGHT_GRADIENT) {
        filter  = group;
        channel = member;
      }

      sample       = ((batch * window->channels) + channel) * plane;
      place        = ((batch * window->filters) + filter) * out_plane;
      first_weight = ((filter * window->channels) + channel) * kernel;

      for (row = 0; row < window->kernel_height; row++) {
        for (column = 0; column < window->kernel_width; column++) {
          size_t element = first_weight + (row * window->kernel_width) + column;

          if (job->pass == BNP_FORWARD) {
            (void)b_network_plane_run(window, job->pass, job->input + sample, NULL, job->target + place, job->weights[element], row, column);
          } else if (job->pass == BNP_INPUT_GRADIENT) {
            (void)b_network_plane_run(window, job->pass, NULL, job->output + place, job->target + sample, job->weights[element], row, column);
          } else {
            job->target[element] += b_network_plane_run(window, job->pass, job->input + sample, job->output + place, NULL, 0, row, column);
          }
        }
      }
    }
  }
}

/* Multiply-adds below which a pass is not worth handing to a pool. */
#define B_NETWORK_PARALLEL_MINIMUM 2000000.0

static void b_network_convolution_run(BNetworkConvolution *job, NexusThreadsPool *pool) {
  const BNetworkWindow *window = &job->window;
  size_t                units  = window->batches * window->filters;
  real64                work   = (real64)window->batches * (real64)window->filters * (real64)window->channels * (real64)window->out_height *
                (real64)window->out_width * (real64)window->kernel_height * (real64)window->kernel_width;

  if (job->pass == BNP_INPUT_GRADIENT) {
    units = window->batches * window->channels;
  } else if (job->pass == BNP_WEIGHT_GRADIENT) {
    units = window->filters * window->channels;
  }

  if (pool != NULL && work >= B_NETWORK_PARALLEL_MINIMUM) {
    size_t grain = (units / (4U * ((size_t)nexus_threads_pool_worker_count_get(pool) + 1U))) + 1U;

    nexus_threads_pool_range_run(pool, units, grain, b_network_convolution_range, job);
  } else {
    b_network_convolution_range(0, units, 0, job);
  }
}

BMathStatus blaze_network_convolution_compute(const BTensorf64 *input, const BTensorf64 *weights, uint32 stride, uint32 padding, BTensorf64 *out,
                                              NexusThreadsPool *pool) {
  BNetworkConvolution job;
  BMathStatus         status;

  NEXUS_PROGRAM_PRECONDITION(input != NULL && weights != NULL && out != NULL, "%s", "tensors must not be NULL");

  status = b_network_convolution_validate(input, weights, stride, padding, out, &job.window);

  if (status != BMS_SUCCESS) {
    return status;
  }

  nexus_memory_bytes_clear(out->elements, blaze_tensor_element_count_get(out) * NEXUS_SIZEOF(real64));
  job.pass    = BNP_FORWARD;
  job.input   = input->elements;
  job.weights = weights->elements;
  job.output  = NULL;
  job.target  = out->elements;
  b_network_convolution_run(&job, pool);

  return BMS_SUCCESS;
}

BMathStatus blaze_network_convolution_gradient_compute(const BTensorf64 *input, const BTensorf64 *weights, uint32 stride, uint32 padding,
                                                       const BTensorf64 *output_gradient, BTensorf64 *input_gradient, BTensorf64 *weights_gradient,
                                                       NexusThreadsPool *pool) {
  BNetworkConvolution job;
  BMathStatus         status;

  NEXUS_PROGRAM_PRECONDITION(input != NULL && weights != NULL && output_gradient != NULL, "%s", "tensors must not be NULL");

  status = b_network_convolution_validate(input, weights, stride, padding, output_gradient, &job.window);

  if (status != BMS_SUCCESS) {
    return status;
  }

  if ((input_gradient != NULL && (!b_network_is_packed(input_gradient) || !b_network_shapes_equal(input_gradient, input))) ||
      (weights_gradient != NULL && (!b_network_is_packed(weights_gradient) || !b_network_shapes_equal(weights_gradient, weights)))) {
    return BMS_SHAPE_MISMATCH;
  }

  job.input   = input->elements;
  job.weights = weights->elements;
  job.output  = output_gradient->elements;

  if (input_gradient != NULL) {
    job.pass   = BNP_INPUT_GRADIENT;
    job.target = input_gradient->elements;
    b_network_convolution_run(&job, pool);
  }

  if (weights_gradient != NULL) {
    job.pass   = BNP_WEIGHT_GRADIENT;
    job.target = weights_gradient->elements;
    b_network_convolution_run(&job, pool);
  }

  return BMS_SUCCESS;
}

static BMathStatus b_network_pooling_validate(BTensorReduction operation, const BTensorf64 *input, uint32 window, uint32 stride,
                                              const BTensorf64 *output) {
  if (!b_network_is_packed(input) || !b_network_is_packed(output) || input->rank != 4U || output->rank != 4U || window == 0 || stride == 0 ||
      (operation != BTR_MAXIMUM && operation != BTR_MEAN)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (window > input->shape[2] || window > input->shape[3] || output->shape[0] != input->shape[0] || output->shape[1] != input->shape[1] ||
      output->shape[2] != ((input->shape[2] - window) / stride) + 1U || output->shape[3] != ((input->shape[3] - window) / stride) + 1U) {
    return BMS_SHAPE_MISMATCH;
  }

  return BMS_SUCCESS;
}

/* The position of the first largest element of a window. */
static size_t b_network_window_maximum_find(const real64 *corner, size_t width, size_t window) {
  size_t best = 0;
  size_t row;
  size_t column;

  for (row = 0; row < window; row++) {
    for (column = 0; column < window; column++) {
      if (corner[(row * width) + column] > corner[best]) {
        best = (row * width) + column;
      }
    }
  }

  return best;
}

BMathStatus blaze_network_pooling_compute(BTensorReduction operation, const BTensorf64 *input, uint32 window, uint32 stride, BTensorf64 *out) {
  size_t      planes;
  size_t      plane;
  size_t      width;
  size_t      row;
  size_t      column;
  BMathStatus status;

  NEXUS_PROGRAM_PRECONDITION(input != NULL && out != NULL, "%s", "tensors must not be NULL");

  status = b_network_pooling_validate(operation, input, window, stride, out);

  if (status != BMS_SUCCESS) {
    return status;
  }

  planes = (size_t)input->shape[0] * input->shape[1];
  width  = input->shape[3];

  for (plane = 0; plane < planes; plane++) {
    const real64 *source = input->elements + (plane * input->shape[2] * width);
    real64       *target = out->elements + (plane * out->shape[2] * out->shape[3]);

    for (row = 0; row < out->shape[2]; row++) {
      for (column = 0; column < out->shape[3]; column++) {
        const real64 *corner = source + (row * stride * width) + (column * stride);
        real64        value  = 0;

        if (operation == BTR_MAXIMUM) {
          value = corner[b_network_window_maximum_find(corner, width, window)];
        } else {
          size_t line;

          for (line = 0; line < window; line++) {
            value += blaze_kernel_sumf64(corner + (line * width), window);
          }

          value /= (real64)window * (real64)window;
        }

        target[(row * out->shape[3]) + column] = value;
      }
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_network_pooling_gradient_compute(BTensorReduction operation, const BTensorf64 *input, uint32 window, uint32 stride,
                                                   const BTensorf64 *output_gradient, BTensorf64 *gradient) {
  size_t      planes;
  size_t      plane;
  size_t      width;
  size_t      row;
  size_t      column;
  BMathStatus status;

  NEXUS_PROGRAM_PRECONDITION(input != NULL && output_gradient != NULL && gradient != NULL, "%s", "tensors must not be NULL");

  status = b_network_pooling_validate(operation, input, window, stride, output_gradient);

  if (status != BMS_SUCCESS || !b_network_is_packed(gradient) || !b_network_shapes_equal(gradient, input)) {
    return status != BMS_SUCCESS ? status : BMS_SHAPE_MISMATCH;
  }

  planes = (size_t)input->shape[0] * input->shape[1];
  width  = input->shape[3];

  for (plane = 0; plane < planes; plane++) {
    const real64 *source   = input->elements + (plane * input->shape[2] * width);
    const real64 *incoming = output_gradient->elements + (plane * output_gradient->shape[2] * output_gradient->shape[3]);
    real64       *target   = gradient->elements + (plane * input->shape[2] * width);

    for (row = 0; row < output_gradient->shape[2]; row++) {
      for (column = 0; column < output_gradient->shape[3]; column++) {
        size_t corner = (row * stride * width) + (column * stride);
        real64 value  = incoming[(row * output_gradient->shape[3]) + column];

        if (operation == BTR_MAXIMUM) {
          target[corner + b_network_window_maximum_find(source + corner, width, window)] += value;
        } else {
          size_t line;
          size_t index;

          value /= (real64)window * (real64)window;

          for (line = 0; line < window; line++) {
            for (index = 0; index < window; index++) {
              target[corner + (line * width) + index] += value;
            }
          }
        }
      }
    }
  }

  return BMS_SUCCESS;
}

/* The mean and the reciprocal standard deviation of one run. */
static void b_network_moments_get(const real64 *values, size_t length, real64 epsilon, real64 *mean, real64 *scale) {
  real64 center = blaze_kernel_sumf64(values, length) / (real64)length;
  real64 spread = 0;
  size_t index;

  for (index = 0; index < length; index++) {
    spread += (values[index] - center) * (values[index] - center);
  }

  *mean  = center;
  *scale = 1 / blaze_numerics_sqrtf64((spread / (real64)length) + epsilon);
}

BMathStatus blaze_network_normalize_compute(const BTensorf64 *input, real64 epsilon, BTensorf64 *out) {
  size_t      count;
  size_t      length;
  size_t      start;
  BMathStatus status;

  NEXUS_PROGRAM_PRECONDITION(input != NULL && out != NULL, "%s", "tensors must not be NULL");

  status = b_network_alike_validate(input, out, NULL);

  if (status != BMS_SUCCESS || !(epsilon >= 0)) {
    return status != BMS_SUCCESS ? status : BMS_INVALID_ARGUMENT;
  }

  count  = blaze_tensor_element_count_get(input);
  length = input->shape[input->rank - 1U];

  for (start = 0; start < count; start += length) {
    const real64 *source = input->elements + start;
    real64       *target = out->elements + start;
    real64        mean;
    real64        scale;
    size_t        index;

    b_network_moments_get(source, length, epsilon, &mean, &scale);

    for (index = 0; index < length; index++) {
      target[index] = (source[index] - mean) * scale;
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_network_normalize_gradient_compute(const BTensorf64 *input, real64 epsilon, const BTensorf64 *output_gradient,
                                                     BTensorf64 *gradient) {
  size_t      count;
  size_t      length;
  size_t      start;
  BMathStatus status;

  NEXUS_PROGRAM_PRECONDITION(input != NULL && output_gradient != NULL && gradient != NULL, "%s", "tensors must not be NULL");

  status = b_network_alike_validate(input, output_gradient, gradient);

  if (status != BMS_SUCCESS || !(epsilon >= 0)) {
    return status != BMS_SUCCESS ? status : BMS_INVALID_ARGUMENT;
  }

  count  = blaze_tensor_element_count_get(input);
  length = input->shape[input->rank - 1U];

  for (start = 0; start < count; start += length) {
    const real64 *source   = input->elements + start;
    const real64 *incoming = output_gradient->elements + start;
    real64       *target   = gradient->elements + start;
    real64        mean;
    real64        scale;
    real64        total;
    real64        aligned = 0;
    size_t        index;

    b_network_moments_get(source, length, epsilon, &mean, &scale);
    total = blaze_kernel_sumf64(incoming, length) / (real64)length;

    for (index = 0; index < length; index++) {
      aligned += incoming[index] * ((source[index] - mean) * scale);
    }

    aligned /= (real64)length;

    for (index = 0; index < length; index++) {
      target[index] += (incoming[index] - total - ((source[index] - mean) * scale * aligned)) * scale;
    }
  }

  return BMS_SUCCESS;
}
