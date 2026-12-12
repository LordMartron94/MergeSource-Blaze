/*
Summary: strided N-dimensional arrays, neural network kernels and reverse mode
  differentiation over them.
Layer: an optional extension over Blaze core.
*/
#pragma once

#include <nexus.h>
#include <blaze.h>

/* -------------------------------------------------------------------------- */
/* TENSORS                                                                    */
/* -------------------------------------------------------------------------- */

/* The most axes a tensor may have. */
#define BLAZE_TENSOR_RANK_LIMIT 6U

/*
Summary: a borrowed view of elements as an N-dimensional array.
Description:
  Element (i0, i1, ...) is elements[i0 stride[0] + i1 stride[1] + ...]. A rank of
  0 is a single value.
Ownership: elements belong to the caller; a view never allocates.
*/
typedef struct BTensorf64 {
  real64 *elements;
  uint32  rank;
  uint32  shape[BLAZE_TENSOR_RANK_LIMIT];
  size_t  stride[BLAZE_TENSOR_RANK_LIMIT];
} BTensorf64;

typedef enum BTensorBinary {
  BTB_ADD,
  BTB_SUBTRACT,
  BTB_MULTIPLY,
  BTB_DIVIDE,
  BTB_MAXIMUM,
  BTB_MINIMUM,
  BTB_POWER
} BTensorBinary;

typedef enum BTensorUnary {
  BTU_NEGATE,
  BTU_ABSOLUTE,
  BTU_EXPONENTIAL,
  BTU_LOGARITHM,
  BTU_SQUARE_ROOT,
  BTU_SQUARE,
  BTU_SINE,
  BTU_COSINE,
  BTU_TANH,
  BTU_SIGMOID,
  BTU_RELU,
  BTU_GELU,    /* the exact form, x (1 + erf(x / sqrt 2)) / 2 */
  BTU_SOFTPLUS /* log(1 + exp x) */
} BTensorUnary;

typedef enum BTensorReduction {
  BTR_SUM,
  BTR_MEAN,
  BTR_MAXIMUM,
  BTR_MINIMUM
} BTensorReduction;

/*
Summary: view contiguous row-major elements with a shape.
Returns: BMS_SUCCESS, or BMS_INVALID_ARGUMENT for too many axes, an empty axis
  or a size beyond memory.
Errors: NULL out, elements, or shape with a non-zero rank assert.
*/
extern NEXUS_NODISCARD BMathStatus blaze_tensor_view_make(real64 *elements, uint32 rank, const uint32 *shape, BTensorf64 *out);

/* Summary: the number of elements a view covers. Errors: NULL asserts. */
extern NEXUS_NODISCARD size_t blaze_tensor_element_count_get(const BTensorf64 *tensor);

/*
Summary: the same elements with the axes reordered; nothing is copied.
Params: axes  rank entries, a permutation: axis i of out is axis axes[i] of tensor
Returns: BMS_SUCCESS or BMS_INVALID_ARGUMENT.
Errors: NULL pointers assert.
*/
extern NEXUS_NODISCARD BMathStatus blaze_tensor_permute_view_make(const BTensorf64 *tensor, const uint32 *axes, BTensorf64 *out);

/*
Summary: out = a (operation) b, element by element with broadcasting.
Description:
  Shapes are aligned at the last axis; an axis of 1, or a missing one, repeats to
  match the other operand (NumPy's rule). out has the broadcast shape and may be
  a or b itself when their shape equals it.
Returns: BMS_SUCCESS, BMS_INVALID_ARGUMENT or BMS_SHAPE_MISMATCH. Values follow
  IEEE rules (division by 0 gives infinity).
Errors: NULL pointers assert.
*/
extern NEXUS_NODISCARD BMathStatus blaze_tensor_binary_compute(BTensorBinary operation, const BTensorf64 *first, const BTensorf64 *second,
                                                               BTensorf64 *out);

/*
Summary: add to each operand the gradient that reaches it through a binary operation.
Description:
  For out = a (operation) b and the derivative of some result with respect to
  out, adds that result's derivative with respect to a and b, summed over the
  axes broadcasting repeated. At a tie, maximum and minimum pass it to a.
Params:
  first_gradient, second_gradient  NULL to skip; the operand's shape
Returns: as blaze_tensor_binary_compute.
Errors: NULL operands or output_gradient assert.
*/
extern NEXUS_NODISCARD BMathStatus blaze_tensor_binary_gradient_compute(BTensorBinary operation, const BTensorf64 *first, const BTensorf64 *second,
                                                                        const BTensorf64 *output_gradient, BTensorf64 *first_gradient,
                                                                        BTensorf64 *second_gradient);

/*
Summary: out = operation(tensor), element by element; out may be tensor itself.
Returns: BMS_SUCCESS, BMS_INVALID_ARGUMENT or BMS_SHAPE_MISMATCH.
Errors: NULL pointers assert.
*/
extern NEXUS_NODISCARD BMathStatus blaze_tensor_unary_compute(BTensorUnary operation, const BTensorf64 *tensor, BTensorf64 *out);

/*
Summary: add to gradient the derivative that reaches the input of a unary operation.
Params: output  the operation's result
Returns: as blaze_tensor_unary_compute.
Errors: NULL pointers assert.
*/
extern NEXUS_NODISCARD BMathStatus blaze_tensor_unary_gradient_compute(BTensorUnary operation, const BTensorf64 *tensor, const BTensorf64 *output,
                                                                       const BTensorf64 *output_gradient, BTensorf64 *gradient);

/*
Summary: reduce the axes whose size is 1 in out and larger in tensor.
Description:
  out has tensor's rank; each of its axes is either tensor's size or 1. A mean
  divides by the number of elements combined.
Returns: BMS_SUCCESS, BMS_INVALID_ARGUMENT or BMS_SHAPE_MISMATCH.
Errors: NULL pointers assert.
*/
extern NEXUS_NODISCARD BMathStatus blaze_tensor_reduce_compute(BTensorReduction operation, const BTensorf64 *tensor, BTensorf64 *out);

/*
Summary: add to gradient the derivative that reaches the input of a reduction.
Description: maximum and minimum share it equally among the tying elements.
Returns: as blaze_tensor_reduce_compute.
Errors: NULL pointers assert.
*/
extern NEXUS_NODISCARD BMathStatus blaze_tensor_reduce_gradient_compute(BTensorReduction operation, const BTensorf64 *tensor,
                                                                        const BTensorf64 *output, const BTensorf64 *output_gradient,
                                                                        BTensorf64 *gradient);

/*
Summary: matrix products over the last two axes: (..., m, k) times (..., k, n).
Description:
  Leading axes are batches and must be equal. The operands and out must be
  contiguous in their last axis; out must not overlap them.
Params: pool  NULL for one core; the result does not depend on it
Returns: BMS_SUCCESS, BMS_INVALID_ARGUMENT or BMS_SHAPE_MISMATCH.
Errors: NULL pointers assert.
*/
extern NEXUS_NODISCARD BMathStatus blaze_tensor_matmul_compute(const BTensorf64 *first, const BTensorf64 *second, BTensorf64 *out,
                                                               NexusThreadsPool *pool);

/*
Summary: add to each operand the gradient that reaches it through a matrix product.
Params: first_gradient, second_gradient  NULL to skip
Returns: as blaze_tensor_matmul_compute.
Errors: NULL operands or output_gradient assert.
*/
extern NEXUS_NODISCARD BMathStatus blaze_tensor_matmul_gradient_compute(const BTensorf64 *first, const BTensorf64 *second,
                                                                        const BTensorf64 *output_gradient, BTensorf64 *first_gradient,
                                                                        BTensorf64 *second_gradient, NexusThreadsPool *pool);

/* -------------------------------------------------------------------------- */
/* NEURAL NETWORK KERNELS                                                     */
/* -------------------------------------------------------------------------- */

/*
Summary: softmax over the last axis, or its logarithm; out may be logits itself.
Returns: BMS_SUCCESS, BMS_INVALID_ARGUMENT or BMS_SHAPE_MISMATCH. The tensors
  must be contiguous in their last axis.
Errors: NULL pointers assert.
*/
extern NEXUS_NODISCARD BMathStatus blaze_network_softmax_compute(const BTensorf64 *logits, boolean logarithm, BTensorf64 *out);

/* Summary: add to gradient what reaches the logits; output is what the softmax returned. */
extern NEXUS_NODISCARD BMathStatus blaze_network_softmax_gradient_compute(boolean logarithm, const BTensorf64 *output,
                                                                          const BTensorf64 *output_gradient, BTensorf64 *gradient);

/*
Summary: mean cross entropy of logits (rows by classes) against true classes.
Params:
  gradient  NULL, or rows by classes: scale times the loss's derivative is added
Returns: BMS_SUCCESS, BMS_INVALID_ARGUMENT (also a label out of range) or
  BMS_SHAPE_MISMATCH.
Errors: NULL pointers (other than gradient) assert.
*/
extern NEXUS_NODISCARD BMathStatus blaze_network_cross_entropy_compute(const BTensorf64 *logits, const uint32 *labels, real64 scale,
                                                                       BTensorf64 *gradient, real64 *out_loss);

/*
Summary: 2D convolution (cross-correlation, as in deep learning libraries).
Params:
  input    batch, channels, height, width
  weights  out channels, channels, kernel height, kernel width
  stride   step of the window in both directions, at least 1
  padding  zeros around the input
  out      batch, out channels, (height + 2 padding - kernel) / stride + 1, ...
  pool     NULL for one core; the result does not depend on it
Returns: BMS_SUCCESS, BMS_INVALID_ARGUMENT or BMS_SHAPE_MISMATCH. Tensors must
  be contiguous.
Errors: NULL pointers assert.
*/
extern NEXUS_NODISCARD BMathStatus blaze_network_convolution_compute(const BTensorf64 *input, const BTensorf64 *weights, uint32 stride,
                                                                     uint32 padding, BTensorf64 *out, NexusThreadsPool *pool);

/* Summary: add to the input and weight gradients (either NULL to skip) what reaches them through a convolution. */
extern NEXUS_NODISCARD BMathStatus blaze_network_convolution_gradient_compute(const BTensorf64 *input, const BTensorf64 *weights, uint32 stride,
                                                                              uint32 padding, const BTensorf64 *output_gradient,
                                                                              BTensorf64 *input_gradient, BTensorf64 *weights_gradient,
                                                                              NexusThreadsPool *pool);

/*
Summary: maximum or average over windows of each channel.
Params:
  operation  BTR_MAXIMUM or BTR_MEAN
  out        batch, channels, (height - window) / stride + 1, ...
Returns: as blaze_network_convolution_compute.
Errors: NULL pointers assert.
*/
extern NEXUS_NODISCARD BMathStatus blaze_network_pooling_compute(BTensorReduction operation, const BTensorf64 *input, uint32 window, uint32 stride,
                                                                 BTensorf64 *out);

/* Summary: add to gradient what reaches the input of a pooling; a tied maximum takes the first. */
extern NEXUS_NODISCARD BMathStatus blaze_network_pooling_gradient_compute(BTensorReduction operation, const BTensorf64 *input, uint32 window,
                                                                          uint32 stride, const BTensorf64 *output_gradient, BTensorf64 *gradient);

/*
Summary: layer normalization: each run of the last axis shifted to mean 0 and
  scaled by 1 / sqrt(variance + epsilon). Multiply and add your gain and bias
  afterwards.
Returns: BMS_SUCCESS, BMS_INVALID_ARGUMENT or BMS_SHAPE_MISMATCH.
Errors: NULL pointers assert.
*/
extern NEXUS_NODISCARD BMathStatus blaze_network_normalize_compute(const BTensorf64 *input, real64 epsilon, BTensorf64 *out);

/* Summary: add to gradient what reaches the input of a layer normalization; out must not overlap the input. */
extern NEXUS_NODISCARD BMathStatus blaze_network_normalize_gradient_compute(const BTensorf64 *input, real64 epsilon,
                                                                            const BTensorf64 *output_gradient, BTensorf64 *gradient);

/* -------------------------------------------------------------------------- */
/* REVERSE MODE DIFFERENTIATION                                               */
/* -------------------------------------------------------------------------- */

/*
Summary: a record of operations from which gradients are computed backwards.
Description:
  The tape lives entirely in memory the caller provides: nodes, values and
  gradients. Each record call computes its value at once and returns a handle.
  The first failure is remembered; later calls return BLAZE_TAPE_INVALID and do
  nothing, so a whole model can be written without checking each step, and
  blaze_tape_status_get or blaze_tape_backward_run reports what happened.
Thread-safety: one thread per tape.
*/
typedef struct BTape BTape;

typedef uint32 BTapeValue;

/* The handle a failed record returns. */
#define BLAZE_TAPE_INVALID 0xFFFFFFFFU

/*
Summary: make an empty tape in the caller's memory.
Params:
  memory          aligned for a real64; the tape and everything on it live here
  maximum_values  records the tape can hold
Returns: BMS_SUCCESS, BMS_INVALID_ARGUMENT or BMS_WORKSPACE_TOO_SMALL.
Errors: NULL pointers assert.
*/
extern NEXUS_NODISCARD BMathStatus blaze_tape_create(void *memory, size_t bytes, uint32 maximum_values, BTape **out);

/*
Summary: discard everything recorded after the first count values, and their memory.
Description: record the parameters first and rewind to them between steps; the
  remembered failure is cleared.
*/
extern void blaze_tape_rewind(BTape *tape, uint32 count);

/*
Summary: run the matrix products and convolutions of later records and backward
  runs on a pool; NULL (the default) for one core. Results do not depend on it.
*/
extern void blaze_tape_pool_set(BTape *tape, NexusThreadsPool *pool);

/* Summary: the number of values recorded. */
extern NEXUS_NODISCARD uint32 blaze_tape_count_get(const BTape *tape);

/* Summary: the first failure since creation or rewind, or BMS_SUCCESS. */
extern NEXUS_NODISCARD BMathStatus blaze_tape_status_get(const BTape *tape);

/*
Summary: record an input.
Params:
  tensor     contiguous; referenced, not copied: keep it alive and unchanged
             until the gradients are read
  trainable  whether to compute its gradient
*/
extern BTapeValue blaze_tape_leaf_record(BTape *tape, const BTensorf64 *tensor, boolean trainable);

extern BTapeValue blaze_tape_binary_record(BTape *tape, BTensorBinary operation, BTapeValue first, BTapeValue second);
extern BTapeValue blaze_tape_unary_record(BTape *tape, BTensorUnary operation, BTapeValue value);
extern BTapeValue blaze_tape_matmul_record(BTape *tape, BTapeValue first, BTapeValue second);

/* Summary: reduce over the axes set in axis_mask (bit i for axis i), keeping them with size 1. */
extern BTapeValue blaze_tape_reduce_record(BTape *tape, BTensorReduction operation, BTapeValue value, uint32 axis_mask);

/* Summary: the same elements in another shape of equal size. */
extern BTapeValue blaze_tape_reshape_record(BTape *tape, BTapeValue value, uint32 rank, const uint32 *shape);

extern BTapeValue blaze_tape_softmax_record(BTape *tape, BTapeValue logits, boolean logarithm);

/* Summary: the mean cross entropy, a scalar. labels must stay alive until backward has run. */
extern BTapeValue blaze_tape_cross_entropy_record(BTape *tape, BTapeValue logits, const uint32 *labels);

extern BTapeValue blaze_tape_convolution_record(BTape *tape, BTapeValue input, BTapeValue weights, uint32 stride, uint32 padding);
extern BTapeValue blaze_tape_pooling_record(BTape *tape, BTensorReduction operation, BTapeValue input, uint32 window, uint32 stride);
extern BTapeValue blaze_tape_normalize_record(BTape *tape, BTapeValue input, real64 epsilon);

/*
Summary: compute the gradient of one scalar value with respect to everything that
  leads to it.
Returns: BMS_SUCCESS; the remembered failure; BMS_INVALID_ARGUMENT when the value
  is not a single element; or BMS_WORKSPACE_TOO_SMALL.
*/
extern NEXUS_NODISCARD BMathStatus blaze_tape_backward_run(BTape *tape, BTapeValue result);

/*
Summary: view a recorded value, or its gradient after blaze_tape_backward_run.
Returns: BMS_SUCCESS, or BMS_INVALID_ARGUMENT for a bad handle or a value that
  has no gradient (not trainable, or not leading to the result).
Ownership: a value view is valid until the tape is rewound past it; a gradient
  view only until the next record, rewind or backward run.
*/
extern NEXUS_NODISCARD BMathStatus blaze_tape_value_get(const BTape *tape, BTapeValue value, BTensorf64 *out);
extern NEXUS_NODISCARD BMathStatus blaze_tape_gradient_get(const BTape *tape, BTapeValue value, BTensorf64 *out);
