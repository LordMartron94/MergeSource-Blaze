#include <nexus.h>

#include <blaze.h>

#include "../blaze_tensor.h"

#define B_TENSOR_ELEMENT_LIMIT ((size_t)1U << 40U)

/* The most operands one traversal walks together. */
#define B_TENSOR_OPERANDS 4U

/*
A traversal of several operands over one shape: a stride of 0 repeats an element
(broadcasting on reading, reduction on accumulating). Axes that every operand
crosses contiguously are merged, so the inner loop is as long as possible.
*/
typedef struct BTensorWalk {
  size_t  shape[BLAZE_TENSOR_RANK_LIMIT];
  size_t  stride[B_TENSOR_OPERANDS][BLAZE_TENSOR_RANK_LIMIT];
  size_t  index[BLAZE_TENSOR_RANK_LIMIT];
  real64 *at[B_TENSOR_OPERANDS]; /* the start of the current run */
  uint32  rank;
  uint32  operands;
} BTensorWalk;

static boolean b_tensor_is_valid(const BTensorf64 *tensor) {
  uint32 axis;
  size_t count = 1;

  if (tensor->elements == NULL || tensor->rank > BLAZE_TENSOR_RANK_LIMIT) {
    return FALSE;
  }

  for (axis = 0; axis < tensor->rank; axis++) {
    if (tensor->shape[axis] == 0 || count > B_TENSOR_ELEMENT_LIMIT / tensor->shape[axis]) {
      return FALSE;
    }

    count *= tensor->shape[axis];
  }

  return TRUE;
}

static boolean b_tensor_shapes_equal(const BTensorf64 *one, const BTensorf64 *other) {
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

/* The stride an operand takes along a result axis: 0 where it repeats. */
static size_t b_tensor_broadcast_stride(const BTensorf64 *operand, uint32 rank, uint32 axis) {
  uint32 missing = rank - operand->rank;

  if (axis < missing || operand->shape[axis - missing] == 1U) {
    return 0;
  }

  return operand->stride[axis - missing];
}

/* Whether operand's shape broadcasts to shape's. */
static boolean b_tensor_broadcasts_to(const BTensorf64 *operand, const BTensorf64 *shape) {
  uint32 axis;

  if (operand->rank > shape->rank) {
    return FALSE;
  }

  for (axis = 0; axis < operand->rank; axis++) {
    uint32 size = shape->shape[shape->rank - operand->rank + axis];

    if (operand->shape[axis] != size && operand->shape[axis] != 1U) {
      return FALSE;
    }
  }

  return TRUE;
}

/* Whether shape is exactly what broadcasting first with second gives. */
static BMathStatus b_tensor_broadcast_validate(const BTensorf64 *first, const BTensorf64 *second, const BTensorf64 *shape) {
  uint32 rank = first->rank > second->rank ? first->rank : second->rank;
  uint32 axis;

  if (!b_tensor_is_valid(first) || !b_tensor_is_valid(second) || !b_tensor_is_valid(shape)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (shape->rank != rank || !b_tensor_broadcasts_to(first, shape) || !b_tensor_broadcasts_to(second, shape)) {
    return BMS_SHAPE_MISMATCH;
  }

  for (axis = 0; axis < rank; axis++) {
    uint32 left  = axis < rank - first->rank ? 1U : first->shape[axis - (rank - first->rank)];
    uint32 right = axis < rank - second->rank ? 1U : second->shape[axis - (rank - second->rank)];

    if (shape->shape[axis] != (left > right ? left : right) || (left != right && left != 1U && right != 1U)) {
      return BMS_SHAPE_MISMATCH;
    }
  }

  return BMS_SUCCESS;
}

/* Walks shape's elements with each operand broadcast to it. */
static void b_tensor_walk_start(BTensorWalk *walk, const BTensorf64 *shape, const BTensorf64 *const *operands, uint32 count) {
  uint32 axis;
  uint32 operand;

  walk->rank     = 0;
  walk->operands = count;

  for (operand = 0; operand < count; operand++) {
    walk->at[operand] = operands[operand]->elements;
  }

  for (axis = 0; axis < shape->rank; axis++) {
    size_t  size  = shape->shape[axis];
    boolean merge = (boolean)(walk->rank > 0);

    if (size == 1U) {
      continue;
    }

    /* This axis merges into the previous one if every operand's outer step is its inner step times the size. */
    for (operand = 0; operand < count && merge; operand++) {
      merge = (boolean)(walk->stride[operand][walk->rank - 1U] == b_tensor_broadcast_stride(operands[operand], shape->rank, axis) * size);
    }

    if (merge) {
      walk->shape[walk->rank - 1U] *= size;
    } else {
      walk->shape[walk->rank] = size;
      walk->rank++;
    }

    for (operand = 0; operand < count; operand++) {
      walk->stride[operand][walk->rank - 1U] = b_tensor_broadcast_stride(operands[operand], shape->rank, axis);
    }
  }

  if (walk->rank == 0) {
    walk->rank     = 1;
    walk->shape[0] = 1;

    for (operand = 0; operand < count; operand++) {
      walk->stride[operand][0] = 0;
    }
  }

  nexus_memory_bytes_clear(walk->index, NEXUS_SIZEOF(walk->index));
}

/* Moves to the next inner run; FALSE when all have been visited. */
static boolean b_tensor_walk_next(BTensorWalk *walk) {
  uint32 axis;
  uint32 operand;

  for (axis = walk->rank - 1U; axis > 0; axis--) {
    walk->index[axis - 1U]++;

    for (operand = 0; operand < walk->operands; operand++) {
      walk->at[operand] += walk->stride[operand][axis - 1U];
    }

    if (walk->index[axis - 1U] < walk->shape[axis - 1U]) {
      return TRUE;
    }

    walk->index[axis - 1U] = 0;

    for (operand = 0; operand < walk->operands; operand++) {
      walk->at[operand] -= walk->stride[operand][axis - 1U] * walk->shape[axis - 1U];
    }
  }

  return FALSE;
}

BMathStatus blaze_tensor_view_make(real64 *elements, uint32 rank, const uint32 *shape, BTensorf64 *out) {
  size_t stride = 1;
  uint32 axis;

  NEXUS_PROGRAM_PRECONDITION(out != NULL && elements != NULL && (rank == 0 || shape != NULL), "%s", "view arguments must not be NULL");

  if (rank > BLAZE_TENSOR_RANK_LIMIT) {
    return BMS_INVALID_ARGUMENT;
  }

  nexus_memory_bytes_clear(out, NEXUS_SIZEOF(*out));
  out->elements = elements;
  out->rank     = rank;

  for (axis = rank; axis > 0; axis--) {
    if (shape[axis - 1U] == 0 || stride > B_TENSOR_ELEMENT_LIMIT / shape[axis - 1U]) {
      return BMS_INVALID_ARGUMENT;
    }

    out->shape[axis - 1U]  = shape[axis - 1U];
    out->stride[axis - 1U] = stride;
    stride *= shape[axis - 1U];
  }

  return BMS_SUCCESS;
}

size_t blaze_tensor_element_count_get(const BTensorf64 *tensor) {
  size_t count = 1;
  uint32 axis;

  NEXUS_PROGRAM_PRECONDITION(tensor != NULL, "%s", "tensor must not be NULL");

  for (axis = 0; axis < tensor->rank; axis++) {
    count *= tensor->shape[axis];
  }

  return count;
}

BMathStatus blaze_tensor_permute_view_make(const BTensorf64 *tensor, const uint32 *axes, BTensorf64 *out) {
  BTensorf64 result;
  uint32     used = 0;
  uint32     axis;

  NEXUS_PROGRAM_PRECONDITION(tensor != NULL && axes != NULL && out != NULL, "%s", "permutation arguments must not be NULL");

  if (!b_tensor_is_valid(tensor)) {
    return BMS_INVALID_ARGUMENT;
  }

  result = *tensor;

  for (axis = 0; axis < tensor->rank; axis++) {
    if (axes[axis] >= tensor->rank || (used & (1U << axes[axis])) != 0) {
      return BMS_INVALID_ARGUMENT;
    }

    used |= 1U << axes[axis];
    result.shape[axis]  = tensor->shape[axes[axis]];
    result.stride[axis] = tensor->stride[axes[axis]];
  }

  *out = result;

  return BMS_SUCCESS;
}

/* One inner run of a binary operation; the contiguous and repeated cases get loops the compiler vectorizes. */
#define B_TENSOR_BINARY_RUN(expression)                                                                                                              \
  do {                                                                                                                                               \
    if (step_first == 1U && step_second == 1U && step_out == 1U) {                                                                                   \
      for (index = 0; index < count; index++) {                                                                                                      \
        real64 left  = first[index];                                                                                                                 \
        real64 right = second[index];                                                                                                                \
        out[index]   = (expression);                                                                                                                 \
      }                                                                                                                                              \
    } else if (step_first == 1U && step_second == 0 && step_out == 1U) {                                                                             \
      real64 right = second[0];                                                                                                                      \
      for (index = 0; index < count; index++) {                                                                                                      \
        real64 left = first[index];                                                                                                                  \
        out[index]  = (expression);                                                                                                                  \
      }                                                                                                                                              \
    } else {                                                                                                                                         \
      for (index = 0; index < count; index++) {                                                                                                      \
        real64 left           = first[index * step_first];                                                                                           \
        real64 right          = second[index * step_second];                                                                                         \
        out[index * step_out] = (expression);                                                                                                        \
      }                                                                                                                                              \
    }                                                                                                                                                \
  } while (0)

static void b_tensor_binary_run(BTensorBinary operation, const real64 *first, size_t step_first, const real64 *second, size_t step_second,
                                real64 *out, size_t step_out, size_t count) {
  size_t index;

  switch (operation) {
  case BTB_ADD:
    B_TENSOR_BINARY_RUN(left + right);
    break;
  case BTB_SUBTRACT:
    B_TENSOR_BINARY_RUN(left - right);
    break;
  case BTB_MULTIPLY:
    B_TENSOR_BINARY_RUN(left * right);
    break;
  case BTB_DIVIDE:
    B_TENSOR_BINARY_RUN(left / right);
    break;
  case BTB_MAXIMUM:
    B_TENSOR_BINARY_RUN(left >= right ? left : right);
    break;
  case BTB_MINIMUM:
    B_TENSOR_BINARY_RUN(left <= right ? left : right);
    break;
  default:
    B_TENSOR_BINARY_RUN(blaze_numerics_powf64(left, right));
    break;
  }
}

BMathStatus blaze_tensor_binary_compute(BTensorBinary operation, const BTensorf64 *first, const BTensorf64 *second, BTensorf64 *out) {
  const BTensorf64 *operands[3];
  BTensorWalk       walk;
  BMathStatus       status;

  NEXUS_PROGRAM_PRECONDITION(first != NULL && second != NULL && out != NULL, "%s", "tensors must not be NULL");

  status = b_tensor_broadcast_validate(first, second, out);

  if (status != BMS_SUCCESS || operation < BTB_ADD || operation > BTB_POWER) {
    return status != BMS_SUCCESS ? status : BMS_INVALID_ARGUMENT;
  }

  operands[0] = first;
  operands[1] = second;
  operands[2] = out;
  b_tensor_walk_start(&walk, out, operands, 3U);

  do {
    b_tensor_binary_run(operation, walk.at[0], walk.stride[0][walk.rank - 1U], walk.at[1], walk.stride[1][walk.rank - 1U], walk.at[2],
                        walk.stride[2][walk.rank - 1U], walk.shape[walk.rank - 1U]);
  } while (b_tensor_walk_next(&walk));

  return BMS_SUCCESS;
}

/* The partial derivatives of a binary operation at one pair of values. */
static void b_tensor_binary_partials(BTensorBinary operation, real64 left, real64 right, real64 *first, real64 *second) {
  switch (operation) {
  case BTB_ADD:
    *first  = 1;
    *second = 1;
    break;
  case BTB_SUBTRACT:
    *first  = 1;
    *second = -1;
    break;
  case BTB_MULTIPLY:
    *first  = right;
    *second = left;
    break;
  case BTB_DIVIDE:
    *first  = 1 / right;
    *second = -left / (right * right);
    break;
  case BTB_MAXIMUM:
    *first  = left >= right ? 1 : 0;
    *second = left >= right ? 0 : 1;
    break;
  case BTB_MINIMUM:
    *first  = left <= right ? 1 : 0;
    *second = left <= right ? 0 : 1;
    break;
  default:
    *first  = right * blaze_numerics_powf64(left, right - 1);
    *second = left > 0 ? blaze_numerics_powf64(left, right) * blaze_numerics_logf64(left) : 0;
    break;
  }
}

/* Accumulates one operand's gradient: the walk repeats the operand, so repeated elements sum. */
static void b_tensor_binary_side_accumulate(BTensorBinary operation, const BTensorf64 *first, const BTensorf64 *second,
                                            const BTensorf64 *output_gradient, const BTensorf64 *target, uint32 side) {
  const BTensorf64 *operands[B_TENSOR_OPERANDS];
  BTensorWalk       walk;
  uint32            inner;

  operands[0] = first;
  operands[1] = second;
  operands[2] = output_gradient;
  operands[3] = target;
  b_tensor_walk_start(&walk, output_gradient, operands, B_TENSOR_OPERANDS);
  inner = walk.rank - 1U;

  do {
    size_t index;

    for (index = 0; index < walk.shape[inner]; index++) {
      real64 partial[2];

      b_tensor_binary_partials(operation, walk.at[0][index * walk.stride[0][inner]], walk.at[1][index * walk.stride[1][inner]], &partial[0],
                               &partial[1]);
      walk.at[3][index * walk.stride[3][inner]] += walk.at[2][index * walk.stride[2][inner]] * partial[side];
    }
  } while (b_tensor_walk_next(&walk));
}

BMathStatus blaze_tensor_binary_gradient_compute(BTensorBinary operation, const BTensorf64 *first, const BTensorf64 *second,
                                                 const BTensorf64 *output_gradient, BTensorf64 *first_gradient, BTensorf64 *second_gradient) {
  BMathStatus status;

  NEXUS_PROGRAM_PRECONDITION(first != NULL && second != NULL && output_gradient != NULL, "%s", "tensors must not be NULL");

  status = b_tensor_broadcast_validate(first, second, output_gradient);

  if (status != BMS_SUCCESS || operation < BTB_ADD || operation > BTB_POWER) {
    return status != BMS_SUCCESS ? status : BMS_INVALID_ARGUMENT;
  }

  if ((first_gradient != NULL && !b_tensor_shapes_equal(first_gradient, first)) ||
      (second_gradient != NULL && !b_tensor_shapes_equal(second_gradient, second))) {
    return BMS_SHAPE_MISMATCH;
  }

  if (first_gradient != NULL) {
    b_tensor_binary_side_accumulate(operation, first, second, output_gradient, first_gradient, 0);
  }

  if (second_gradient != NULL) {
    b_tensor_binary_side_accumulate(operation, first, second, output_gradient, second_gradient, 1U);
  }

  return BMS_SUCCESS;
}

#define B_TENSOR_UNARY_RUN(expression)                                                                                                               \
  do {                                                                                                                                               \
    for (index = 0; index < count; index++) {                                                                                                        \
      real64 value          = source[index * step_source];                                                                                           \
      out[index * step_out] = (expression);                                                                                                          \
    }                                                                                                                                                \
  } while (0)

static real64 b_tensor_sigmoid(real64 value) {
  if (value >= 0) {
    return 1 / (1 + blaze_numerics_expf64(-value));
  }

  return blaze_numerics_expf64(value) / (1 + blaze_numerics_expf64(value));
}

static real64 b_tensor_gelu(real64 value) {
  return 0.5 * value * (1 + blaze_numerics_erff64(value * BLAZE_NUMERICS_SQRT_ONE_HALF_F64));
}

static real64 b_tensor_softplus(real64 value) {
  return blaze_numerics_log1pf64(blaze_numerics_expf64(-blaze_numerics_fabsf64(value))) + (value > 0 ? value : 0);
}

static void b_tensor_unary_run(BTensorUnary operation, const real64 *source, size_t step_source, real64 *out, size_t step_out, size_t count) {
  size_t index;

  switch (operation) {
  case BTU_NEGATE:
    B_TENSOR_UNARY_RUN(-value);
    break;
  case BTU_ABSOLUTE:
    B_TENSOR_UNARY_RUN(blaze_numerics_fabsf64(value));
    break;
  case BTU_EXPONENTIAL:
    B_TENSOR_UNARY_RUN(blaze_numerics_expf64(value));
    break;
  case BTU_LOGARITHM:
    B_TENSOR_UNARY_RUN(blaze_numerics_logf64(value));
    break;
  case BTU_SQUARE_ROOT:
    B_TENSOR_UNARY_RUN(blaze_numerics_sqrtf64(value));
    break;
  case BTU_SQUARE:
    B_TENSOR_UNARY_RUN(value * value);
    break;
  case BTU_SINE:
    B_TENSOR_UNARY_RUN(blaze_numerics_sinf64(value));
    break;
  case BTU_COSINE:
    B_TENSOR_UNARY_RUN(blaze_numerics_cosf64(value));
    break;
  case BTU_TANH:
    B_TENSOR_UNARY_RUN(blaze_numerics_tanhf64(value));
    break;
  case BTU_SIGMOID:
    B_TENSOR_UNARY_RUN(b_tensor_sigmoid(value));
    break;
  case BTU_RELU:
    B_TENSOR_UNARY_RUN(value > 0 ? value : 0);
    break;
  case BTU_GELU:
    B_TENSOR_UNARY_RUN(b_tensor_gelu(value));
    break;
  default:
    B_TENSOR_UNARY_RUN(b_tensor_softplus(value));
    break;
  }
}

/* The derivative of a unary operation, from its input and output. */
static real64 b_tensor_unary_slope(BTensorUnary operation, real64 value, real64 result) {
  switch (operation) {
  case BTU_NEGATE:
    return -1;
  case BTU_ABSOLUTE:
    return (real64)(value > 0) - (real64)(value < 0);
  case BTU_EXPONENTIAL:
    return result;
  case BTU_LOGARITHM:
    return 1 / value;
  case BTU_SQUARE_ROOT:
    return 0.5 / result;
  case BTU_SQUARE:
    return 2 * value;
  case BTU_SINE:
    return blaze_numerics_cosf64(value);
  case BTU_COSINE:
    return -blaze_numerics_sinf64(value);
  case BTU_TANH:
    return 1 - (result * result);
  case BTU_SIGMOID:
    return result * (1 - result);
  case BTU_RELU:
    return value > 0 ? 1 : 0;
  case BTU_GELU:
    return (0.5 * (1 + blaze_numerics_erff64(value * BLAZE_NUMERICS_SQRT_ONE_HALF_F64))) +
           (value * blaze_numerics_expf64(-0.5 * value * value) / blaze_numerics_sqrtf64(BLAZE_NUMERICS_TAU_F64));
  default:
    return b_tensor_sigmoid(value);
  }
}

static BMathStatus b_tensor_pair_validate(const BTensorf64 *first, const BTensorf64 *second) {
  if (!b_tensor_is_valid(first) || !b_tensor_is_valid(second)) {
    return BMS_INVALID_ARGUMENT;
  }

  return b_tensor_shapes_equal(first, second) ? BMS_SUCCESS : BMS_SHAPE_MISMATCH;
}

BMathStatus blaze_tensor_unary_compute(BTensorUnary operation, const BTensorf64 *tensor, BTensorf64 *out) {
  const BTensorf64 *operands[2];
  BTensorWalk       walk;
  BMathStatus       status;

  NEXUS_PROGRAM_PRECONDITION(tensor != NULL && out != NULL, "%s", "tensors must not be NULL");

  status = b_tensor_pair_validate(tensor, out);

  if (status != BMS_SUCCESS || operation < BTU_NEGATE || operation > BTU_SOFTPLUS) {
    return status != BMS_SUCCESS ? status : BMS_INVALID_ARGUMENT;
  }

  operands[0] = tensor;
  operands[1] = out;
  b_tensor_walk_start(&walk, out, operands, 2U);

  do {
    b_tensor_unary_run(operation, walk.at[0], walk.stride[0][walk.rank - 1U], walk.at[1], walk.stride[1][walk.rank - 1U], walk.shape[walk.rank - 1U]);
  } while (b_tensor_walk_next(&walk));

  return BMS_SUCCESS;
}

BMathStatus blaze_tensor_unary_gradient_compute(BTensorUnary operation, const BTensorf64 *tensor, const BTensorf64 *output,
                                                const BTensorf64 *output_gradient, BTensorf64 *gradient) {
  const BTensorf64 *operands[B_TENSOR_OPERANDS];
  BTensorWalk       walk;

  NEXUS_PROGRAM_PRECONDITION(tensor != NULL && output != NULL && output_gradient != NULL && gradient != NULL, "%s", "tensors must not be NULL");

  if (b_tensor_pair_validate(tensor, output) != BMS_SUCCESS || b_tensor_pair_validate(tensor, output_gradient) != BMS_SUCCESS ||
      b_tensor_pair_validate(tensor, gradient) != BMS_SUCCESS) {
    return BMS_SHAPE_MISMATCH;
  }

  if (operation < BTU_NEGATE || operation > BTU_SOFTPLUS) {
    return BMS_INVALID_ARGUMENT;
  }

  operands[0] = tensor;
  operands[1] = output;
  operands[2] = output_gradient;
  operands[3] = gradient;
  b_tensor_walk_start(&walk, tensor, operands, B_TENSOR_OPERANDS);

  do {
    size_t count = walk.shape[walk.rank - 1U];
    size_t index;

    for (index = 0; index < count; index++) {
      walk.at[3][index * walk.stride[3][walk.rank - 1U]] +=
          walk.at[2][index * walk.stride[2][walk.rank - 1U]] *
          b_tensor_unary_slope(operation, walk.at[0][index * walk.stride[0][walk.rank - 1U]], walk.at[1][index * walk.stride[1][walk.rank - 1U]]);
    }
  } while (b_tensor_walk_next(&walk));

  return BMS_SUCCESS;
}

static BMathStatus b_tensor_reduction_validate(const BTensorf64 *tensor, const BTensorf64 *out) {
  if (!b_tensor_is_valid(tensor) || !b_tensor_is_valid(out)) {
    return BMS_INVALID_ARGUMENT;
  }

  return out->rank == tensor->rank && b_tensor_broadcasts_to(out, tensor) ? BMS_SUCCESS : BMS_SHAPE_MISMATCH;
}

/* Sets every element of a view. */
static void b_tensor_fill(BTensorf64 *tensor, real64 value) {
  const BTensorf64 *operands[1];
  BTensorWalk       walk;

  operands[0] = tensor;
  b_tensor_walk_start(&walk, tensor, operands, 1U);

  do {
    size_t index;

    for (index = 0; index < walk.shape[walk.rank - 1U]; index++) {
      walk.at[0][index * walk.stride[0][walk.rank - 1U]] = value;
    }
  } while (b_tensor_walk_next(&walk));
}

BMathStatus blaze_tensor_reduce_compute(BTensorReduction operation, const BTensorf64 *tensor, BTensorf64 *out) {
  const BTensorf64 *operands[2];
  BTensorWalk       walk;
  BMathStatus       status;
  real64            initial = 0;

  NEXUS_PROGRAM_PRECONDITION(tensor != NULL && out != NULL, "%s", "tensors must not be NULL");

  status = b_tensor_reduction_validate(tensor, out);

  if (status != BMS_SUCCESS || operation < BTR_SUM || operation > BTR_MINIMUM) {
    return status != BMS_SUCCESS ? status : BMS_INVALID_ARGUMENT;
  }

  if (operation == BTR_MAXIMUM) {
    initial = -BLAZE_NUMERICS_INFINITY_F64;
  } else if (operation == BTR_MINIMUM) {
    initial = BLAZE_NUMERICS_INFINITY_F64;
  }

  b_tensor_fill(out, initial);
  operands[0] = tensor;
  operands[1] = out;
  b_tensor_walk_start(&walk, tensor, operands, 2U);

  do {
    const real64 *source = walk.at[0];
    real64       *target = walk.at[1];
    size_t        count  = walk.shape[walk.rank - 1U];
    size_t        from   = walk.stride[0][walk.rank - 1U];
    size_t        into   = walk.stride[1][walk.rank - 1U];
    size_t        index;

    if (operation == BTR_MAXIMUM) {
      for (index = 0; index < count; index++) {
        target[index * into] = blaze_numerics_fmaxf64(target[index * into], source[index * from]);
      }
    } else if (operation == BTR_MINIMUM) {
      for (index = 0; index < count; index++) {
        target[index * into] = blaze_numerics_fminf64(target[index * into], source[index * from]);
      }
    } else if (into == 0 && from == 1U) {
      *target += blaze_kernel_sumf64(source, count);
    } else {
      for (index = 0; index < count; index++) {
        target[index * into] += source[index * from];
      }
    }
  } while (b_tensor_walk_next(&walk));

  if (operation == BTR_MEAN) {
    real64 scale = (real64)blaze_tensor_element_count_get(out) / (real64)blaze_tensor_element_count_get(tensor);

    operands[0] = out;
    b_tensor_walk_start(&walk, out, operands, 1U);

    do {
      size_t index;

      for (index = 0; index < walk.shape[walk.rank - 1U]; index++) {
        walk.at[0][index * walk.stride[0][walk.rank - 1U]] *= scale;
      }
    } while (b_tensor_walk_next(&walk));
  }

  return BMS_SUCCESS;
}

/* Ties of an extremum share its gradient: one pass counts them, one hands it out. */
static void b_tensor_extremum_gradient(const BTensorf64 *tensor, const BTensorf64 *output, const BTensorf64 *output_gradient, BTensorf64 *gradient) {
  size_t outputs = blaze_tensor_element_count_get(output);
  size_t target;

  /* Each reduced element's group is visited on its own. */
  for (target = 0; target < outputs; target++) {
    BTensorf64        group = *tensor;
    BTensorf64        slice = *gradient;
    const BTensorf64 *operands[2];
    BTensorWalk       walk;
    size_t            rest            = target;
    size_t            output_offset   = 0;
    size_t            gradient_offset = 0;
    size_t            ties            = 0;
    real64            best;
    real64            share;
    uint32            axis;

    for (axis = tensor->rank; axis > 0; axis--) {
      uint32 size  = output->shape[axis - 1U];
      size_t index = rest % size;

      rest /= size;
      output_offset += index * output->stride[axis - 1U];
      gradient_offset += index * output_gradient->stride[axis - 1U];

      if (size == tensor->shape[axis - 1U]) {
        group.elements += index * tensor->stride[axis - 1U];
        slice.elements += index * gradient->stride[axis - 1U];
        group.shape[axis - 1U] = 1;
        slice.shape[axis - 1U] = 1;
      }
    }

    best        = output->elements[output_offset];
    operands[0] = &group;
    operands[1] = &slice;
    b_tensor_walk_start(&walk, &group, operands, 2U);

    do {
      size_t index;

      for (index = 0; index < walk.shape[walk.rank - 1U]; index++) {
        ties += walk.at[0][index * walk.stride[0][walk.rank - 1U]] == best ? 1U : 0U;
      }
    } while (b_tensor_walk_next(&walk));

    if (ties == 0) {
      continue;
    }

    share = output_gradient->elements[gradient_offset] / (real64)ties;
    b_tensor_walk_start(&walk, &group, operands, 2U);

    do {
      size_t index;

      for (index = 0; index < walk.shape[walk.rank - 1U]; index++) {
        if (walk.at[0][index * walk.stride[0][walk.rank - 1U]] == best) {
          walk.at[1][index * walk.stride[1][walk.rank - 1U]] += share;
        }
      }
    } while (b_tensor_walk_next(&walk));
  }
}

BMathStatus blaze_tensor_reduce_gradient_compute(BTensorReduction operation, const BTensorf64 *tensor, const BTensorf64 *output,
                                                 const BTensorf64 *output_gradient, BTensorf64 *gradient) {
  const BTensorf64 *operands[2];
  BTensorWalk       walk;
  real64            scale = 1;

  NEXUS_PROGRAM_PRECONDITION(tensor != NULL && output != NULL && output_gradient != NULL && gradient != NULL, "%s", "tensors must not be NULL");

  if (b_tensor_reduction_validate(tensor, output) != BMS_SUCCESS || b_tensor_pair_validate(output, output_gradient) != BMS_SUCCESS ||
      b_tensor_pair_validate(tensor, gradient) != BMS_SUCCESS) {
    return BMS_SHAPE_MISMATCH;
  }

  if (operation < BTR_SUM || operation > BTR_MINIMUM) {
    return BMS_INVALID_ARGUMENT;
  }

  if (operation == BTR_MAXIMUM || operation == BTR_MINIMUM) {
    b_tensor_extremum_gradient(tensor, output, output_gradient, gradient);
    return BMS_SUCCESS;
  }

  if (operation == BTR_MEAN) {
    scale = (real64)blaze_tensor_element_count_get(output) / (real64)blaze_tensor_element_count_get(tensor);
  }

  /* The output gradient repeats over the reduced axes. */
  operands[0] = output_gradient;
  operands[1] = gradient;
  b_tensor_walk_start(&walk, tensor, operands, 2U);

  do {
    size_t index;

    for (index = 0; index < walk.shape[walk.rank - 1U]; index++) {
      walk.at[1][index * walk.stride[1][walk.rank - 1U]] += scale * walk.at[0][index * walk.stride[0][walk.rank - 1U]];
    }
  } while (b_tensor_walk_next(&walk));

  return BMS_SUCCESS;
}

/* The shape checks of a matrix product; *batches counts the leading matrices. */
static BMathStatus b_tensor_matmul_validate(const BTensorf64 *first, const BTensorf64 *second, const BTensorf64 *out, size_t *batches) {
  uint32 rank = first->rank;
  uint32 axis;

  if (!b_tensor_is_valid(first) || !b_tensor_is_valid(second) || !b_tensor_is_valid(out) || rank < 2U) {
    return BMS_INVALID_ARGUMENT;
  }

  if (second->rank != rank || out->rank != rank || first->shape[rank - 1U] != second->shape[rank - 2U] ||
      out->shape[rank - 2U] != first->shape[rank - 2U] || out->shape[rank - 1U] != second->shape[rank - 1U]) {
    return BMS_SHAPE_MISMATCH;
  }

  *batches = 1;

  for (axis = 0; axis < rank - 2U; axis++) {
    if (first->shape[axis] != second->shape[axis] || first->shape[axis] != out->shape[axis]) {
      return BMS_SHAPE_MISMATCH;
    }

    *batches *= first->shape[axis];
  }

  if (first->stride[rank - 1U] != 1U || second->stride[rank - 1U] != 1U || out->stride[rank - 1U] != 1U) {
    return BMS_INVALID_ARGUMENT;
  }

  return BMS_SUCCESS;
}

/* The offset of one batch's matrix. */
static size_t b_tensor_batch_offset(const BTensorf64 *tensor, size_t batch) {
  size_t offset = 0;
  uint32 axis;

  for (axis = tensor->rank - 2U; axis > 0; axis--) {
    offset += (batch % tensor->shape[axis - 1U]) * tensor->stride[axis - 1U];
    batch /= tensor->shape[axis - 1U];
  }

  return offset;
}

BMathStatus blaze_tensor_matmul_compute(const BTensorf64 *first, const BTensorf64 *second, BTensorf64 *out, NexusThreadsPool *pool) {
  size_t      batches;
  size_t      batch;
  uint32      rank;
  BMathStatus status;

  NEXUS_PROGRAM_PRECONDITION(first != NULL && second != NULL && out != NULL, "%s", "tensors must not be NULL");

  status = b_tensor_matmul_validate(first, second, out, &batches);

  if (status != BMS_SUCCESS) {
    return status;
  }

  rank = first->rank;

  for (batch = 0; batch < batches; batch++) {
    blaze_kernel_matrix_multiplyf64(first->elements + b_tensor_batch_offset(first, batch), first->stride[rank - 2U],
                                    second->elements + b_tensor_batch_offset(second, batch), second->stride[rank - 2U],
                                    out->elements + b_tensor_batch_offset(out, batch), out->stride[rank - 2U], first->shape[rank - 2U],
                                    first->shape[rank - 1U], second->shape[rank - 1U], pool);
  }

  return BMS_SUCCESS;
}

/* One batch of the gradient of a matrix product; target is dA or dB. */
typedef struct BTensorProductGradient {
  const real64 *left;
  const real64 *right;
  const real64 *source; /* the output gradient */
  real64       *target;
  size_t        left_stride;
  size_t        right_stride;
  size_t        source_stride;
  size_t        target_stride;
  uint32        rows;
  uint32        inner;
  uint32        columns;
} BTensorProductGradient;

/* dA += G B' for rows [begin, end): each entry is a row of G against a row of B. */
static void b_tensor_first_gradient_range(uint_large begin, uint_large end, uint32 participant, void *user_data) {
  const BTensorProductGradient *job = (const BTensorProductGradient *)user_data;
  size_t                        row;
  size_t                        middle;

  (void)participant;

  for (row = begin; row < end; row++) {
    for (middle = 0; middle < job->inner; middle++) {
      job->target[(row * job->target_stride) + middle] +=
          blaze_kernel_dotf64(job->source + (row * job->source_stride), job->right + (middle * job->right_stride), job->columns);
    }
  }
}

/* dB += A' G for the rows [begin, end) of dB: rows of G, weighted by entries of A, added in order. */
static void b_tensor_second_gradient_range(uint_large begin, uint_large end, uint32 participant, void *user_data) {
  const BTensorProductGradient *job = (const BTensorProductGradient *)user_data;
  size_t                        row;
  size_t                        middle;

  (void)participant;

  for (row = 0; row < job->rows; row++) {
    for (middle = begin; middle < end; middle++) {
      blaze_kernel_add_scaledf64(job->left[(row * job->left_stride) + middle], job->source + (row * job->source_stride),
                                 job->target + (middle * job->target_stride), job->columns);
    }
  }
}

/* Multiply-adds below which a gradient is not worth handing to a pool. */
#define B_TENSOR_PARALLEL_MINIMUM 2000000.0

static void b_tensor_range_run(NexusThreadsPool *pool, size_t count, real64 work, NexusThreadsPoolRangeFunc function, void *job) {
  if (pool != NULL && work >= B_TENSOR_PARALLEL_MINIMUM) {
    size_t grain = (count / (4U * ((size_t)nexus_threads_pool_worker_count_get(pool) + 1U))) + 1U;

    nexus_threads_pool_range_run(pool, count, grain, function, job);
  } else {
    function(0, count, 0, job);
  }
}

BMathStatus blaze_tensor_matmul_gradient_compute(const BTensorf64 *first, const BTensorf64 *second, const BTensorf64 *output_gradient,
                                                 BTensorf64 *first_gradient, BTensorf64 *second_gradient, NexusThreadsPool *pool) {
  BTensorProductGradient job;
  size_t                 batches;
  size_t                 batch;
  uint32                 rank;
  real64                 work;
  BMathStatus            status;

  NEXUS_PROGRAM_PRECONDITION(first != NULL && second != NULL && output_gradient != NULL, "%s", "tensors must not be NULL");

  status = b_tensor_matmul_validate(first, second, output_gradient, &batches);

  if (status != BMS_SUCCESS) {
    return status;
  }

  rank = first->rank;

  if ((first_gradient != NULL && (!b_tensor_shapes_equal(first_gradient, first) || first_gradient->stride[rank - 1U] != 1U)) ||
      (second_gradient != NULL && (!b_tensor_shapes_equal(second_gradient, second) || second_gradient->stride[rank - 1U] != 1U))) {
    return BMS_SHAPE_MISMATCH;
  }

  job.rows          = first->shape[rank - 2U];
  job.inner         = first->shape[rank - 1U];
  job.columns       = second->shape[rank - 1U];
  job.left_stride   = first->stride[rank - 2U];
  job.right_stride  = second->stride[rank - 2U];
  job.source_stride = output_gradient->stride[rank - 2U];
  work              = (real64)job.rows * (real64)job.inner * (real64)job.columns;

  for (batch = 0; batch < batches; batch++) {
    job.left   = first->elements + b_tensor_batch_offset(first, batch);
    job.right  = second->elements + b_tensor_batch_offset(second, batch);
    job.source = output_gradient->elements + b_tensor_batch_offset(output_gradient, batch);

    if (first_gradient != NULL) {
      job.target        = first_gradient->elements + b_tensor_batch_offset(first_gradient, batch);
      job.target_stride = first_gradient->stride[rank - 2U];
      b_tensor_range_run(pool, job.rows, work, b_tensor_first_gradient_range, &job);
    }

    if (second_gradient != NULL) {
      job.target        = second_gradient->elements + b_tensor_batch_offset(second_gradient, batch);
      job.target_stride = second_gradient->stride[rank - 2U];
      b_tensor_range_run(pool, job.inner, work, b_tensor_second_gradient_range, &job);
    }
  }

  return BMS_SUCCESS;
}
