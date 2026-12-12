#include <nexus.h>

#include <blaze.h>

#include "../blaze_tensor.h"

#define CHECK(condition) NEXUS_PROGRAM_ASSERT_ALWAYS((condition), "%s", #condition)

#define B_TEST_MEMORY 4096U

static boolean b_test_near(real64 value, real64 expected) {
  return (boolean)(blaze_numerics_fabsf64(value - expected) <= 1.0e-12);
}

/* loss = sum((x w)^2), so d loss / d w = 2 x' x w. */
static void b_test_quadratic(void) {
  static real64 memory[B_TEST_MEMORY];
  real64        inputs[4]  = {2, 0, 1, 1};
  real64        weights[2] = {0.5, -1};
  const uint32  square[2]  = {2U, 2U};
  const uint32  column[2]  = {2U, 1U};
  BTensorf64    x;
  BTensorf64    w;
  BTensorf64    view;
  BTape        *tape;
  BTapeValue    weight;
  BTapeValue    product;
  BTapeValue    loss;
  BTapeValue    data;
  uint32        parameters;
  uint32        step;

  CHECK(blaze_tensor_view_make(inputs, 2U, square, &x) == BMS_SUCCESS);
  CHECK(blaze_tensor_view_make(weights, 2U, column, &w) == BMS_SUCCESS);
  CHECK(blaze_tape_create(memory, NEXUS_SIZEOF(memory), 32U, &tape) == BMS_SUCCESS);
  data       = blaze_tape_leaf_record(tape, &x, FALSE);
  weight     = blaze_tape_leaf_record(tape, &w, TRUE);
  parameters = blaze_tape_count_get(tape);

  for (step = 0; step < 400U; step++) {
    BTensorf64 gradient;

    blaze_tape_rewind(tape, parameters);
    product = blaze_tape_matmul_record(tape, data, weight);
    loss    = blaze_tape_reduce_record(tape, BTR_SUM, blaze_tape_unary_record(tape, BTU_SQUARE, product), 3U);
    CHECK(blaze_tape_backward_run(tape, loss) == BMS_SUCCESS);
    CHECK(blaze_tape_gradient_get(tape, weight, &gradient) == BMS_SUCCESS);
    CHECK(blaze_tape_gradient_get(tape, data, &view) == BMS_INVALID_ARGUMENT);

    if (step == 0) {
      CHECK(b_test_near(gradient.elements[0], 3) && b_test_near(gradient.elements[1], -1));
    }

    weights[0] -= 0.15 * gradient.elements[0];
    weights[1] -= 0.15 * gradient.elements[1];
  }

  CHECK(blaze_tape_value_get(tape, loss, &view) == BMS_SUCCESS && view.elements[0] < 1.0e-6);
}

/* A value used twice receives both contributions, and reshape passes gradients through. */
static void b_test_shared(void) {
  static real64 memory[B_TEST_MEMORY];
  real64        values[2] = {3, 5};
  const uint32  pair[1]   = {2U};
  const uint32  grid[2]   = {2U, 1U};
  BTensorf64    x;
  BTensorf64    gradient;
  BTape        *tape;
  BTapeValue    value;
  BTapeValue    square;
  BTapeValue    loss;

  CHECK(blaze_tensor_view_make(values, 1U, pair, &x) == BMS_SUCCESS);
  CHECK(blaze_tape_create(memory, NEXUS_SIZEOF(memory), 16U, &tape) == BMS_SUCCESS);
  value  = blaze_tape_leaf_record(tape, &x, TRUE);
  square = blaze_tape_binary_record(tape, BTB_MULTIPLY, value, value);
  square = blaze_tape_reshape_record(tape, square, 2U, grid);
  loss   = blaze_tape_reduce_record(tape, BTR_SUM, square, 3U);
  CHECK(blaze_tape_backward_run(tape, loss) == BMS_SUCCESS);
  CHECK(blaze_tape_gradient_get(tape, value, &gradient) == BMS_SUCCESS && gradient.elements[0] == 6 && gradient.elements[1] == 10);
  CHECK(blaze_tape_backward_run(tape, square) == BMS_INVALID_ARGUMENT);
}

static void b_test_failures(void) {
  static real64 memory[B_TEST_MEMORY];
  real64        values[6] = {1, 2, 3, 4, 5, 6};
  const uint32  shape[2]  = {2U, 3U};
  BTensorf64    x;
  BTape        *tape;
  BTapeValue    value;

  CHECK(blaze_tensor_view_make(values, 2U, shape, &x) == BMS_SUCCESS);
  CHECK(blaze_tape_create(memory, 8U, 16U, &tape) == BMS_WORKSPACE_TOO_SMALL);
  CHECK(blaze_tape_create(memory, NEXUS_SIZEOF(memory), 4U, &tape) == BMS_SUCCESS);
  value = blaze_tape_leaf_record(tape, &x, TRUE);
  CHECK(blaze_tape_matmul_record(tape, value, value) == BLAZE_TAPE_INVALID);
  CHECK(blaze_tape_unary_record(tape, BTU_NEGATE, value) == BLAZE_TAPE_INVALID);
  CHECK(blaze_tape_status_get(tape) == BMS_SHAPE_MISMATCH && blaze_tape_backward_run(tape, value) == BMS_SHAPE_MISMATCH);
  blaze_tape_rewind(tape, 1U);
  CHECK(blaze_tape_status_get(tape) == BMS_SUCCESS);
  value = blaze_tape_unary_record(tape, BTU_NEGATE, value);
  value = blaze_tape_unary_record(tape, BTU_NEGATE, value);
  value = blaze_tape_unary_record(tape, BTU_NEGATE, value);
  CHECK(value != BLAZE_TAPE_INVALID && blaze_tape_unary_record(tape, BTU_NEGATE, value) == BLAZE_TAPE_INVALID);
  CHECK(blaze_tape_status_get(tape) == BMS_WORKSPACE_TOO_SMALL);
}

int main(void) {
  b_test_quadratic();
  b_test_shared();
  b_test_failures();

  return 0;
}
