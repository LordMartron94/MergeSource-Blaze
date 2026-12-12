#include <nexus.h>

#include <blaze.h>

#include "../blaze_tensor.h"

typedef enum BTapeKind {
  BTK_LEAF,
  BTK_BINARY,
  BTK_UNARY,
  BTK_MATMUL,
  BTK_REDUCE,
  BTK_RESHAPE,
  BTK_SOFTMAX,
  BTK_CROSS_ENTROPY,
  BTK_CONVOLUTION,
  BTK_POOLING,
  BTK_NORMALIZE
} BTapeKind;

typedef struct BTapeNode {
  BTensorf64    value;
  real64       *gradient; /* NULL until a backward run reaches the node */
  const uint32 *labels;
  real64        epsilon;
  size_t        mark; /* arena use before this node's value */
  BTapeValue    inputs[2];
  BTapeKind     kind;
  uint32        operation; /* of the kind's operation enum, or a flag */
  uint32        parameter; /* stride, or window */
  uint32        secondary; /* padding, or pooling stride */
  boolean       differentiable;
  boolean       reached;
} BTapeNode;

struct BTape {
  BTapeNode        *nodes;
  NexusThreadsPool *pool;
  real64           *arena;
  size_t            capacity; /* of the arena, in elements */
  size_t            used;     /* by values; gradients follow */
  uint32            maximum;
  uint32            count;
  BMathStatus       status;
};

BMathStatus blaze_tape_create(void *memory, size_t bytes, uint32 maximum_values, BTape **out) {
  BTape *tape;
  size_t header;

  NEXUS_PROGRAM_PRECONDITION(memory != NULL && out != NULL, "%s", "tape arguments must not be NULL");

  if (maximum_values == 0 || maximum_values >= BLAZE_TAPE_INVALID || (size_t)memory % NEXUS_SIZEOF(real64) != 0) {
    return BMS_INVALID_ARGUMENT;
  }

  header = NEXUS_SIZEOF(BTape) + ((size_t)maximum_values * NEXUS_SIZEOF(BTapeNode));
  header = (header + NEXUS_SIZEOF(real64) - 1U) / NEXUS_SIZEOF(real64) * NEXUS_SIZEOF(real64);

  if (bytes < header) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  tape           = (BTape *)memory;
  tape->nodes    = (BTapeNode *)(void *)((uint8 *)memory + NEXUS_SIZEOF(BTape));
  tape->arena    = (real64 *)(void *)((uint8 *)memory + header);
  tape->capacity = (bytes - header) / NEXUS_SIZEOF(real64);
  tape->used     = 0;
  tape->maximum  = maximum_values;
  tape->count    = 0;
  tape->status   = BMS_SUCCESS;
  tape->pool     = NULL;
  *out           = tape;

  return BMS_SUCCESS;
}

/* Gradients live past the values, so anything that moves the values discards them. */
static void b_tape_gradients_discard(BTape *tape) {
  uint32 index;

  for (index = 0; index < tape->count; index++) {
    tape->nodes[index].gradient = NULL;
  }
}

void blaze_tape_rewind(BTape *tape, uint32 count) {
  NEXUS_PROGRAM_PRECONDITION(tape != NULL, "%s", "tape must not be NULL");

  if (count < tape->count) {
    tape->used  = tape->nodes[count].mark;
    tape->count = count;
  }

  b_tape_gradients_discard(tape);
  tape->status = BMS_SUCCESS;
}

void blaze_tape_pool_set(BTape *tape, NexusThreadsPool *pool) {
  NEXUS_PROGRAM_PRECONDITION(tape != NULL, "%s", "tape must not be NULL");

  tape->pool = pool;
}

uint32 blaze_tape_count_get(const BTape *tape) {
  NEXUS_PROGRAM_PRECONDITION(tape != NULL, "%s", "tape must not be NULL");

  return tape->count;
}

BMathStatus blaze_tape_status_get(const BTape *tape) {
  NEXUS_PROGRAM_PRECONDITION(tape != NULL, "%s", "tape must not be NULL");

  return tape->status;
}

static BTapeValue b_tape_fail(BTape *tape, BMathStatus status) {
  if (tape->status == BMS_SUCCESS) {
    tape->status = status;
  }

  return BLAZE_TAPE_INVALID;
}

/* Whether a record may go on: no earlier failure and every handle it names exists. */
static boolean b_tape_accepts(BTape *tape, BTapeValue first, BTapeValue second) {
  NEXUS_PROGRAM_PRECONDITION(tape != NULL, "%s", "tape must not be NULL");

  if (tape->status != BMS_SUCCESS) {
    return FALSE;
  }

  if (first >= tape->count || second >= tape->count) {
    (void)b_tape_fail(tape, BMS_INVALID_ARGUMENT);
    return FALSE;
  }

  return TRUE;
}

/*
Appends a node whose value has the shape of *shape, with arena memory unless
borrowed names elements to reuse. The node is not counted until committed.
*/
static BTapeNode *b_tape_node_make(BTape *tape, BTapeKind kind, const BTensorf64 *shape, real64 *borrowed) {
  BTapeNode *node;
  size_t     elements = 1;
  uint32     axis;

  if (tape->count == tape->maximum) {
    (void)b_tape_fail(tape, BMS_WORKSPACE_TOO_SMALL);
    return NULL;
  }

  for (axis = shape->rank; axis > 0; axis--) {
    if (elements > (tape->capacity / shape->shape[axis - 1U]) && borrowed == NULL) {
      (void)b_tape_fail(tape, BMS_WORKSPACE_TOO_SMALL);
      return NULL;
    }

    elements *= shape->shape[axis - 1U];
  }

  if (borrowed == NULL && elements > tape->capacity - tape->used) {
    (void)b_tape_fail(tape, BMS_WORKSPACE_TOO_SMALL);
    return NULL;
  }

  b_tape_gradients_discard(tape);
  node = tape->nodes + tape->count;
  nexus_memory_bytes_clear(node, NEXUS_SIZEOF(*node));
  node->kind       = kind;
  node->mark       = tape->used;
  node->value.rank = shape->rank;
  node->inputs[0]  = BLAZE_TAPE_INVALID;
  node->inputs[1]  = BLAZE_TAPE_INVALID;
  elements         = 1;

  for (axis = shape->rank; axis > 0; axis--) {
    node->value.shape[axis - 1U]  = shape->shape[axis - 1U];
    node->value.stride[axis - 1U] = elements;
    elements *= shape->shape[axis - 1U];
  }

  node->value.elements = borrowed != NULL ? borrowed : tape->arena + tape->used;

  return node;
}

/* Counts the node made last, if the operation that filled it succeeded. */
static BTapeValue b_tape_commit(BTape *tape, BTapeNode *node, BMathStatus status) {
  if (status != BMS_SUCCESS) {
    return b_tape_fail(tape, status);
  }

  if (node->inputs[0] != BLAZE_TAPE_INVALID) {
    node->differentiable = tape->nodes[node->inputs[0]].differentiable;
  }

  if (node->inputs[1] != BLAZE_TAPE_INVALID && tape->nodes[node->inputs[1]].differentiable) {
    node->differentiable = TRUE;
  }

  if (node->value.elements == tape->arena + tape->used) {
    tape->used += blaze_tensor_element_count_get(&node->value);
  }

  return tape->count++;
}

BTapeValue blaze_tape_leaf_record(BTape *tape, const BTensorf64 *tensor, boolean trainable) {
  BTapeNode *node;
  size_t     stride = 1;
  uint32     axis;

  NEXUS_PROGRAM_PRECONDITION(tape != NULL && tensor != NULL, "%s", "leaf arguments must not be NULL");

  if (tape->status != BMS_SUCCESS) {
    return BLAZE_TAPE_INVALID;
  }

  if (tensor->elements == NULL || tensor->rank > BLAZE_TENSOR_RANK_LIMIT) {
    return b_tape_fail(tape, BMS_INVALID_ARGUMENT);
  }

  for (axis = tensor->rank; axis > 0; axis--) {
    if (tensor->shape[axis - 1U] == 0 || (tensor->shape[axis - 1U] != 1U && tensor->stride[axis - 1U] != stride)) {
      return b_tape_fail(tape, BMS_INVALID_ARGUMENT);
    }

    stride *= tensor->shape[axis - 1U];
  }

  node = b_tape_node_make(tape, BTK_LEAF, tensor, tensor->elements);

  if (node == NULL) {
    return BLAZE_TAPE_INVALID;
  }

  node->differentiable = trainable;

  return b_tape_commit(tape, node, BMS_SUCCESS);
}

BTapeValue blaze_tape_binary_record(BTape *tape, BTensorBinary operation, BTapeValue first, BTapeValue second) {
  const BTensorf64 *left;
  const BTensorf64 *right;
  BTensorf64        shape;
  BTapeNode        *node;
  uint32            axis;

  if (!b_tape_accepts(tape, first, second)) {
    return BLAZE_TAPE_INVALID;
  }

  left  = &tape->nodes[first].value;
  right = &tape->nodes[second].value;
  nexus_memory_bytes_clear(&shape, NEXUS_SIZEOF(shape));
  shape.rank = left->rank > right->rank ? left->rank : right->rank;

  for (axis = 0; axis < shape.rank; axis++) {
    uint32 one = axis < shape.rank - left->rank ? 1U : left->shape[axis - (shape.rank - left->rank)];
    uint32 two = axis < shape.rank - right->rank ? 1U : right->shape[axis - (shape.rank - right->rank)];

    shape.shape[axis] = one > two ? one : two;
  }

  node = b_tape_node_make(tape, BTK_BINARY, &shape, NULL);

  if (node == NULL) {
    return BLAZE_TAPE_INVALID;
  }

  node->operation = (uint32)operation;
  node->inputs[0] = first;
  node->inputs[1] = second;

  return b_tape_commit(tape, node, blaze_tensor_binary_compute(operation, left, right, &node->value));
}

BTapeValue blaze_tape_unary_record(BTape *tape, BTensorUnary operation, BTapeValue value) {
  BTapeNode *node;

  if (!b_tape_accepts(tape, value, value)) {
    return BLAZE_TAPE_INVALID;
  }

  node = b_tape_node_make(tape, BTK_UNARY, &tape->nodes[value].value, NULL);

  if (node == NULL) {
    return BLAZE_TAPE_INVALID;
  }

  node->operation = (uint32)operation;
  node->inputs[0] = value;

  return b_tape_commit(tape, node, blaze_tensor_unary_compute(operation, &tape->nodes[value].value, &node->value));
}

BTapeValue blaze_tape_matmul_record(BTape *tape, BTapeValue first, BTapeValue second) {
  const BTensorf64 *left;
  const BTensorf64 *right;
  BTensorf64        shape;
  BTapeNode        *node;

  if (!b_tape_accepts(tape, first, second)) {
    return BLAZE_TAPE_INVALID;
  }

  left  = &tape->nodes[first].value;
  right = &tape->nodes[second].value;

  if (left->rank < 2U || right->rank != left->rank) {
    return b_tape_fail(tape, BMS_SHAPE_MISMATCH);
  }

  shape                        = *left;
  shape.shape[shape.rank - 1U] = right->shape[right->rank - 1U];
  node                         = b_tape_node_make(tape, BTK_MATMUL, &shape, NULL);

  if (node == NULL) {
    return BLAZE_TAPE_INVALID;
  }

  node->inputs[0] = first;
  node->inputs[1] = second;

  return b_tape_commit(tape, node, blaze_tensor_matmul_compute(left, right, &node->value, tape->pool));
}

BTapeValue blaze_tape_reduce_record(BTape *tape, BTensorReduction operation, BTapeValue value, uint32 axis_mask) {
  BTensorf64 shape;
  BTapeNode *node;
  uint32     axis;

  if (!b_tape_accepts(tape, value, value)) {
    return BLAZE_TAPE_INVALID;
  }

  shape = tape->nodes[value].value;

  if ((axis_mask >> shape.rank) != 0) {
    return b_tape_fail(tape, BMS_INVALID_ARGUMENT);
  }

  for (axis = 0; axis < shape.rank; axis++) {
    if ((axis_mask & (1U << axis)) != 0) {
      shape.shape[axis] = 1;
    }
  }

  node = b_tape_node_make(tape, BTK_REDUCE, &shape, NULL);

  if (node == NULL) {
    return BLAZE_TAPE_INVALID;
  }

  node->operation = (uint32)operation;
  node->inputs[0] = value;

  return b_tape_commit(tape, node, blaze_tensor_reduce_compute(operation, &tape->nodes[value].value, &node->value));
}

BTapeValue blaze_tape_reshape_record(BTape *tape, BTapeValue value, uint32 rank, const uint32 *shape) {
  BTensorf64 wanted;
  BTapeNode *node;
  size_t     elements;
  size_t     remaining;
  uint32     axis;

  NEXUS_PROGRAM_PRECONDITION(rank == 0 || shape != NULL, "%s", "shape must not be NULL");

  if (!b_tape_accepts(tape, value, value)) {
    return BLAZE_TAPE_INVALID;
  }

  if (rank > BLAZE_TENSOR_RANK_LIMIT) {
    return b_tape_fail(tape, BMS_INVALID_ARGUMENT);
  }

  nexus_memory_bytes_clear(&wanted, NEXUS_SIZEOF(wanted));
  wanted.rank = rank;
  elements    = blaze_tensor_element_count_get(&tape->nodes[value].value);
  remaining   = elements;

  for (axis = 0; axis < rank; axis++) {
    if (shape[axis] == 0 || remaining % shape[axis] != 0) {
      return b_tape_fail(tape, BMS_SHAPE_MISMATCH);
    }

    remaining /= shape[axis];
    wanted.shape[axis] = shape[axis];
  }

  if (remaining != 1U) {
    return b_tape_fail(tape, BMS_SHAPE_MISMATCH);
  }

  node = b_tape_node_make(tape, BTK_RESHAPE, &wanted, tape->nodes[value].value.elements);

  if (node == NULL) {
    return BLAZE_TAPE_INVALID;
  }

  node->inputs[0] = value;

  return b_tape_commit(tape, node, BMS_SUCCESS);
}

BTapeValue blaze_tape_softmax_record(BTape *tape, BTapeValue logits, boolean logarithm) {
  BTapeNode *node;

  if (!b_tape_accepts(tape, logits, logits)) {
    return BLAZE_TAPE_INVALID;
  }

  node = b_tape_node_make(tape, BTK_SOFTMAX, &tape->nodes[logits].value, NULL);

  if (node == NULL) {
    return BLAZE_TAPE_INVALID;
  }

  node->operation = logarithm ? 1U : 0U;
  node->inputs[0] = logits;

  return b_tape_commit(tape, node, blaze_network_softmax_compute(&tape->nodes[logits].value, logarithm, &node->value));
}

BTapeValue blaze_tape_cross_entropy_record(BTape *tape, BTapeValue logits, const uint32 *labels) {
  BTensorf64 scalar;
  BTapeNode *node;

  NEXUS_PROGRAM_PRECONDITION(labels != NULL, "%s", "labels must not be NULL");

  if (!b_tape_accepts(tape, logits, logits)) {
    return BLAZE_TAPE_INVALID;
  }

  nexus_memory_bytes_clear(&scalar, NEXUS_SIZEOF(scalar));
  node = b_tape_node_make(tape, BTK_CROSS_ENTROPY, &scalar, NULL);

  if (node == NULL) {
    return BLAZE_TAPE_INVALID;
  }

  node->labels    = labels;
  node->inputs[0] = logits;

  return b_tape_commit(tape, node, blaze_network_cross_entropy_compute(&tape->nodes[logits].value, labels, 1, NULL, node->value.elements));
}

BTapeValue blaze_tape_convolution_record(BTape *tape, BTapeValue input, BTapeValue weights, uint32 stride, uint32 padding) {
  const BTensorf64 *image;
  const BTensorf64 *filters;
  BTensorf64        shape;
  BTapeNode        *node;

  if (!b_tape_accepts(tape, input, weights)) {
    return BLAZE_TAPE_INVALID;
  }

  image   = &tape->nodes[input].value;
  filters = &tape->nodes[weights].value;

  if (image->rank != 4U || filters->rank != 4U || stride == 0 || (size_t)filters->shape[2] > image->shape[2] + ((size_t)2 * padding) ||
      (size_t)filters->shape[3] > image->shape[3] + ((size_t)2 * padding)) {
    return b_tape_fail(tape, BMS_SHAPE_MISMATCH);
  }

  shape          = *image;
  shape.shape[1] = filters->shape[0];
  shape.shape[2] = (uint32)(((image->shape[2] + ((size_t)2 * padding) - filters->shape[2]) / stride) + 1U);
  shape.shape[3] = (uint32)(((image->shape[3] + ((size_t)2 * padding) - filters->shape[3]) / stride) + 1U);
  node           = b_tape_node_make(tape, BTK_CONVOLUTION, &shape, NULL);

  if (node == NULL) {
    return BLAZE_TAPE_INVALID;
  }

  node->parameter = stride;
  node->secondary = padding;
  node->inputs[0] = input;
  node->inputs[1] = weights;

  return b_tape_commit(tape, node, blaze_network_convolution_compute(image, filters, stride, padding, &node->value, tape->pool));
}

BTapeValue blaze_tape_pooling_record(BTape *tape, BTensorReduction operation, BTapeValue input, uint32 window, uint32 stride) {
  const BTensorf64 *image;
  BTensorf64        shape;
  BTapeNode        *node;

  if (!b_tape_accepts(tape, input, input)) {
    return BLAZE_TAPE_INVALID;
  }

  image = &tape->nodes[input].value;

  if (image->rank != 4U || stride == 0 || window == 0 || window > image->shape[2] || window > image->shape[3]) {
    return b_tape_fail(tape, BMS_SHAPE_MISMATCH);
  }

  shape          = *image;
  shape.shape[2] = ((image->shape[2] - window) / stride) + 1U;
  shape.shape[3] = ((image->shape[3] - window) / stride) + 1U;
  node           = b_tape_node_make(tape, BTK_POOLING, &shape, NULL);

  if (node == NULL) {
    return BLAZE_TAPE_INVALID;
  }

  node->operation = (uint32)operation;
  node->parameter = window;
  node->secondary = stride;
  node->inputs[0] = input;

  return b_tape_commit(tape, node, blaze_network_pooling_compute(operation, image, window, stride, &node->value));
}

BTapeValue blaze_tape_normalize_record(BTape *tape, BTapeValue input, real64 epsilon) {
  BTapeNode *node;

  if (!b_tape_accepts(tape, input, input)) {
    return BLAZE_TAPE_INVALID;
  }

  node = b_tape_node_make(tape, BTK_NORMALIZE, &tape->nodes[input].value, NULL);

  if (node == NULL) {
    return BLAZE_TAPE_INVALID;
  }

  node->epsilon   = epsilon;
  node->inputs[0] = input;

  return b_tape_commit(tape, node, blaze_network_normalize_compute(&tape->nodes[input].value, epsilon, &node->value));
}

/* The gradient of a node as a view of its value's shape, or NULL when it has none. */
static BTensorf64 *b_tape_gradient_view(const BTape *tape, BTapeValue value, BTensorf64 *view) {
  if (value == BLAZE_TAPE_INVALID || tape->nodes[value].gradient == NULL) {
    return NULL;
  }

  *view          = tape->nodes[value].value;
  view->elements = tape->nodes[value].gradient;

  return view;
}

/* Passes one node's gradient on to its inputs. */
static BMathStatus b_tape_node_propagate(const BTape *tape, BTapeValue at) {
  const BTapeNode  *node = tape->nodes + at;
  const BTensorf64 *left;
  const BTensorf64 *right = NULL;
  BTensorf64        incoming;
  BTensorf64        first_view;
  BTensorf64        second_view;
  BTensorf64       *first;
  BTensorf64       *second;
  real64            unused;

  left              = &tape->nodes[node->inputs[0]].value;
  first             = b_tape_gradient_view(tape, node->inputs[0], &first_view);
  second            = b_tape_gradient_view(tape, node->inputs[1], &second_view);
  incoming          = node->value;
  incoming.elements = node->gradient;

  if (node->inputs[1] != BLAZE_TAPE_INVALID) {
    right = &tape->nodes[node->inputs[1]].value;
  }

  switch (node->kind) {
  case BTK_BINARY:
    return blaze_tensor_binary_gradient_compute((BTensorBinary)node->operation, left, right, &incoming, first, second);
  case BTK_MATMUL:
    return blaze_tensor_matmul_gradient_compute(left, right, &incoming, first, second, tape->pool);
  case BTK_CONVOLUTION:
    return blaze_network_convolution_gradient_compute(left, right, node->parameter, node->secondary, &incoming, first, second, tape->pool);
  case BTK_UNARY:
    return blaze_tensor_unary_gradient_compute((BTensorUnary)node->operation, left, &node->value, &incoming, first);
  case BTK_REDUCE:
    return blaze_tensor_reduce_gradient_compute((BTensorReduction)node->operation, left, &node->value, &incoming, first);
  case BTK_RESHAPE:
    blaze_kernel_add_scaledf64(1, incoming.elements, first->elements, blaze_tensor_element_count_get(left));
    return BMS_SUCCESS;
  case BTK_SOFTMAX:
    return blaze_network_softmax_gradient_compute((boolean)(node->operation != 0), &node->value, &incoming, first);
  case BTK_CROSS_ENTROPY:
    return blaze_network_cross_entropy_compute(left, node->labels, incoming.elements[0], first, &unused);
  case BTK_POOLING:
    return blaze_network_pooling_gradient_compute((BTensorReduction)node->operation, left, node->parameter, node->secondary, &incoming, first);
  default:
    return blaze_network_normalize_gradient_compute(left, node->epsilon, &incoming, first);
  }
}

BMathStatus blaze_tape_backward_run(BTape *tape, BTapeValue result) {
  size_t end;
  uint32 index;

  NEXUS_PROGRAM_PRECONDITION(tape != NULL, "%s", "tape must not be NULL");

  if (tape->status != BMS_SUCCESS) {
    return tape->status;
  }

  if (result >= tape->count || blaze_tensor_element_count_get(&tape->nodes[result].value) != 1U) {
    return BMS_INVALID_ARGUMENT;
  }

  b_tape_gradients_discard(tape);

  for (index = 0; index < tape->count; index++) {
    tape->nodes[index].reached = FALSE;
  }

  tape->nodes[result].reached = TRUE;

  for (index = result + 1U; index > 0; index--) {
    const BTapeNode *node = tape->nodes + index - 1U;
    uint32           side;

    if (!node->reached || !node->differentiable) {
      continue;
    }

    for (side = 0; side < 2U; side++) {
      if (node->inputs[side] != BLAZE_TAPE_INVALID) {
        tape->nodes[node->inputs[side]].reached = TRUE;
      }
    }
  }

  end = tape->used;

  for (index = 0; index <= result; index++) {
    BTapeNode *node = tape->nodes + index;
    size_t     elements;

    if (!node->reached || !node->differentiable) {
      continue;
    }

    elements = blaze_tensor_element_count_get(&node->value);

    if (elements > tape->capacity - end) {
      b_tape_gradients_discard(tape);
      return BMS_WORKSPACE_TOO_SMALL;
    }

    node->gradient = tape->arena + end;
    nexus_memory_bytes_clear(node->gradient, elements * NEXUS_SIZEOF(real64));
    end += elements;
  }

  if (tape->nodes[result].gradient == NULL) {
    return BMS_SUCCESS;
  }

  tape->nodes[result].gradient[0] = 1;

  for (index = result + 1U; index > 0; index--) {
    BMathStatus status;

    if (tape->nodes[index - 1U].gradient == NULL || tape->nodes[index - 1U].kind == BTK_LEAF) {
      continue;
    }

    status = b_tape_node_propagate(tape, index - 1U);

    if (status != BMS_SUCCESS) {
      b_tape_gradients_discard(tape);
      return status;
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_tape_value_get(const BTape *tape, BTapeValue value, BTensorf64 *out) {
  NEXUS_PROGRAM_PRECONDITION(tape != NULL && out != NULL, "%s", "value arguments must not be NULL");

  if (value >= tape->count) {
    return BMS_INVALID_ARGUMENT;
  }

  *out = tape->nodes[value].value;

  return BMS_SUCCESS;
}

BMathStatus blaze_tape_gradient_get(const BTape *tape, BTapeValue value, BTensorf64 *out) {
  NEXUS_PROGRAM_PRECONDITION(tape != NULL && out != NULL, "%s", "gradient arguments must not be NULL");

  if (value >= tape->count || b_tape_gradient_view(tape, value, out) == NULL) {
    return BMS_INVALID_ARGUMENT;
  }

  return BMS_SUCCESS;
}
