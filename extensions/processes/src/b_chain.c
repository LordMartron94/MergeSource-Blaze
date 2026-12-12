#include <nexus.h>

#include <blaze.h>

#include "../blaze_processes.h"

#define B_CHAIN_STATE_LIMIT 100000U

#define B_CHAIN_ROW_TOLERANCE 1.0e-9

/* Marks a state not yet visited by the class search. */
#define B_CHAIN_UNSEEN 0xFFFFFFFFU

static boolean b_chain_transition_is_valid(const BMatrixNdConstf64 *transition) {
  size_t span;
  uint32 row;
  uint32 column;

  if (transition->rows == 0 || transition->rows != transition->columns || transition->rows > B_CHAIN_STATE_LIMIT ||
      !blaze_matrixnd_layout_validate(transition->elements, transition->rows, transition->columns, transition->row_stride, transition->capacity,
                                      NEXUS_SIZEOF(real64), &span)) {
    return FALSE;
  }

  for (row = 0; row < transition->rows; row++) {
    const real64 *line  = transition->elements + ((size_t)row * transition->row_stride);
    real64        total = 0;

    for (column = 0; column < transition->columns; column++) {
      if (!(line[column] >= 0)) {
        return FALSE;
      }

      total += line[column];
    }

    if (!(blaze_numerics_fabsf64(total - 1) <= B_CHAIN_ROW_TOLERANCE)) {
      return FALSE;
    }
  }

  return TRUE;
}

static real64 b_chain_entry_get(const BMatrixNdConstf64 *matrix, uint32 row, uint32 column) {
  return matrix->elements[((size_t)row * matrix->row_stride) + column];
}

BMathStatus blaze_chain_workspace_count_get(uint32 states, size_t *out_count) {
  size_t      solver;
  BMathStatus status;

  NEXUS_PROGRAM_PRECONDITION(out_count != NULL, "%s", "count output must not be NULL");

  if (states == 0 || states > B_CHAIN_STATE_LIMIT) {
    return BMS_INVALID_ARGUMENT;
  }

  status = blaze_matrixndf64_workspace_count_get(states, states + 1U, &solver);

  if (status != BMS_SUCCESS) {
    return status;
  }

  /* A system and its right sides, the solver's scratch, and per state arrays. */
  *out_count = solver + (3U * (size_t)states * states) + (12U * (size_t)states);

  return BMS_SUCCESS;
}

/* Checks the matrix and the workspace together. */
static BMathStatus b_chain_inputs_validate(const BMatrixNdConstf64 *transition, size_t workspace_count) {
  size_t      needed;
  BMathStatus status;

  if (!b_chain_transition_is_valid(transition)) {
    return BMS_INVALID_ARGUMENT;
  }

  status = blaze_chain_workspace_count_get(transition->rows, &needed);

  if (status != BMS_SUCCESS) {
    return status;
  }

  return workspace_count < needed ? BMS_WORKSPACE_TOO_SMALL : BMS_SUCCESS;
}

/*
Tarjan's strongly connected components over the positive entries, without
recursion. scratch holds 5 * states values. Returns the number of classes,
numbered by their lowest state.
*/
static uint32 b_chain_components_find(const BMatrixNdConstf64 *transition, uint32 *scratch, uint32 *classes) {
  uint32  states  = transition->rows;
  uint32 *order   = scratch;
  uint32 *low     = order + states;
  uint32 *stack   = low + states;
  uint32 *path    = stack + states;
  uint32 *cursor  = path + states;
  uint32  visited = 0;
  uint32  height  = 0;
  uint32  found   = 0;
  uint32  root;
  uint32  state;

  for (state = 0; state < states; state++) {
    order[state]   = B_CHAIN_UNSEEN;
    classes[state] = B_CHAIN_UNSEEN;
  }

  for (root = 0; root < states; root++) {
    uint32 depth = 0;

    if (order[root] != B_CHAIN_UNSEEN) {
      continue;
    }

    path[0]      = root;
    cursor[root] = 0;
    order[root]  = visited;
    low[root]    = visited;
    visited++;
    stack[height] = root;
    height++;

    for (;;) {
      uint32 at = path[depth];

      if (cursor[at] < states) {
        uint32 next = cursor[at];

        cursor[at]++;

        if (!(b_chain_entry_get(transition, at, next) > 0)) {
          continue;
        }

        if (order[next] == B_CHAIN_UNSEEN) {
          order[next]  = visited;
          low[next]    = visited;
          cursor[next] = 0;
          visited++;
          stack[height] = next;
          height++;
          depth++;
          path[depth] = next;
        } else if (classes[next] == B_CHAIN_UNSEEN && order[next] < low[at]) {
          low[at] = order[next];
        }

        continue;
      }

      if (low[at] == order[at]) {
        do {
          height--;
          classes[stack[height]] = found;
        } while (stack[height] != at);

        found++;
      }

      if (depth == 0) {
        break;
      }

      depth--;

      if (low[at] < low[path[depth]]) {
        low[path[depth]] = low[at];
      }
    }
  }

  /* Renumber by the lowest state of each class. */
  for (state = 0; state < found; state++) {
    order[state] = B_CHAIN_UNSEEN;
  }

  visited = 0;

  for (state = 0; state < states; state++) {
    if (order[classes[state]] == B_CHAIN_UNSEEN) {
      order[classes[state]] = visited;
      visited++;
    }

    classes[state] = order[classes[state]];
  }

  return found;
}

static uint32 b_chain_divisor_get(uint32 first, uint32 second) {
  while (second != 0) {
    uint32 rest = first % second;

    first  = second;
    second = rest;
  }

  return first;
}

/* The period of the class of root: the common divisor of level differences over a breadth first search. */
static uint32 b_chain_period_find(const BMatrixNdConstf64 *transition, const uint32 *classes, uint32 root, uint32 *levels, uint32 *queue) {
  uint32 states = transition->rows;
  uint32 period = 0;
  uint32 head   = 0;
  uint32 tail   = 1;
  uint32 next;

  queue[0]     = root;
  levels[root] = 0;

  while (head < tail) {
    uint32 at = queue[head];

    head++;

    for (next = 0; next < states; next++) {
      if (classes[next] != classes[root] || !(b_chain_entry_get(transition, at, next) > 0)) {
        continue;
      }

      if (levels[next] == B_CHAIN_UNSEEN) {
        levels[next] = levels[at] + 1U;
        queue[tail]  = next;
        tail++;
      } else {
        uint32 ahead = levels[at] + 1U;

        period = b_chain_divisor_get(period, ahead > levels[next] ? ahead - levels[next] : levels[next] - ahead);
      }
    }
  }

  return period;
}

BMathStatus blaze_chain_classes_compute(const BMatrixNdConstf64 *transition, real64 *workspace, size_t workspace_count, uint32 *classes,
                                        boolean *closed, uint32 *periods, uint32 *class_count) {
  uint32     *scratch;
  uint32     *levels;
  uint32     *queue;
  uint32      states;
  uint32      state;
  uint32      next;
  uint32      found;
  uint32      described = 0;
  BMathStatus status;

  NEXUS_PROGRAM_PRECONDITION(transition != NULL && workspace != NULL && classes != NULL && closed != NULL && periods != NULL && class_count != NULL,
                             "%s", "chain arguments must not be NULL");

  status = b_chain_inputs_validate(transition, workspace_count);

  if (status != BMS_SUCCESS) {
    return status;
  }

  states  = transition->rows;
  scratch = (uint32 *)(void *)workspace;
  found   = b_chain_components_find(transition, scratch, classes);
  levels  = scratch;
  queue   = scratch + states;

  for (state = 0; state < found; state++) {
    closed[state] = TRUE;
  }

  for (state = 0; state < states; state++) {
    levels[state] = B_CHAIN_UNSEEN;

    for (next = 0; next < states; next++) {
      if (classes[next] != classes[state] && b_chain_entry_get(transition, state, next) > 0) {
        closed[classes[state]] = FALSE;
      }
    }
  }

  /* Classes are numbered in the order of their first state. */
  for (state = 0; state < states; state++) {
    if (classes[state] == described) {
      periods[described] = b_chain_period_find(transition, classes, state, levels, queue);
      described++;
    }
  }

  *class_count = found;

  return BMS_SUCCESS;
}

/*
Grassmann-Taksar-Heyman elimination of the chain restricted to the count member
states, on matrix (count by count). Writes the member probabilities to weights.
*/
static BMathStatus b_chain_gth_solve(const BMatrixNdConstf64 *transition, const uint32 *members, uint32 count, real64 *matrix, real64 *weights) {
  real64 total = 1;
  uint32 row;
  uint32 column;
  uint32 pivot;

  for (row = 0; row < count; row++) {
    for (column = 0; column < count; column++) {
      matrix[((size_t)row * count) + column] = b_chain_entry_get(transition, members[row], members[column]);
    }
  }

  for (pivot = count - 1U; pivot > 0; pivot--) {
    real64 *line   = matrix + ((size_t)pivot * count);
    real64  escape = blaze_kernel_sumf64(line, pivot);

    if (!(escape > 0)) {
      return BMS_SINGULAR;
    }

    for (row = 0; row < pivot; row++) {
      real64 *target = matrix + ((size_t)row * count);

      target[pivot] /= escape;
      blaze_kernel_add_scaledf64(target[pivot], line, target, pivot);
    }
  }

  weights[0] = 1;

  for (pivot = 1; pivot < count; pivot++) {
    real64 weight = 0;

    for (row = 0; row < pivot; row++) {
      weight += weights[row] * matrix[((size_t)row * count) + pivot];
    }

    weights[pivot] = weight;
    total += weight;
  }

  for (row = 0; row < count; row++) {
    weights[row] /= total;
  }

  return BMS_SUCCESS;
}

/* The stationary distribution into out; workspace as for the public functions. */
static BMathStatus b_chain_stationary_find(const BMatrixNdConstf64 *transition, real64 *workspace, real64 *out) {
  uint32      states  = transition->rows;
  uint32     *scratch = (uint32 *)(void *)workspace;
  uint32     *classes = scratch + ((size_t)5U * states);
  uint32     *members = classes + states;
  real64     *weights = workspace + ((size_t)4U * states);
  real64     *matrix  = weights + states;
  uint32      found   = b_chain_components_find(transition, scratch, classes);
  uint32      closed  = 0;
  uint32      choice  = 0;
  uint32      count   = 0;
  uint32      state;
  uint32      next;
  BMathStatus status;

  for (state = 0; state < found; state++) {
    scratch[state] = 1;
  }

  for (state = 0; state < states; state++) {
    for (next = 0; next < states; next++) {
      if (classes[next] != classes[state] && b_chain_entry_get(transition, state, next) > 0) {
        scratch[classes[state]] = 0;
      }
    }
  }

  for (state = 0; state < found; state++) {
    if (scratch[state] != 0) {
      choice = state;
      closed++;
    }
  }

  if (closed != 1U) {
    return BMS_SINGULAR;
  }

  for (state = 0; state < states; state++) {
    if (classes[state] == choice) {
      members[count] = state;
      count++;
    }
  }

  status = b_chain_gth_solve(transition, members, count, matrix, weights);

  if (status != BMS_SUCCESS) {
    return status;
  }

  nexus_memory_bytes_clear(out, states * NEXUS_SIZEOF(real64));

  for (state = 0; state < count; state++) {
    out[members[state]] = weights[state];
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_chain_stationary_compute(const BMatrixNdConstf64 *transition, real64 *workspace, size_t workspace_count, real64 *out) {
  BMathStatus status;

  NEXUS_PROGRAM_PRECONDITION(transition != NULL && workspace != NULL && out != NULL, "%s", "chain arguments must not be NULL");

  status = b_chain_inputs_validate(transition, workspace_count);

  return status != BMS_SUCCESS ? status : b_chain_stationary_find(transition, workspace, out);
}

/*
Solves (I - Q) x = right for the chain restricted to the count members, with
right holding columns values per member; x replaces right.
*/
static BMathStatus b_chain_restricted_solve(const BMatrixNdConstf64 *transition, const uint32 *members, uint32 count, real64 *system, real64 *right,
                                            uint32 columns, real64 *solver, size_t solver_count) {
  BMatrixNdConstf64 matrix;
  BMatrixNdConstf64 source;
  BMatrixNdf64      solution;
  uint32            row;
  uint32            column;
  BMathStatus       status;

  if (count == 0) {
    return BMS_SUCCESS;
  }

  for (row = 0; row < count; row++) {
    for (column = 0; column < count; column++) {
      system[((size_t)row * count) + column] = (row == column ? 1 : 0) - b_chain_entry_get(transition, members[row], members[column]);
    }
  }

  status = blaze_matrixndf64_const_view_make(system, count, count, count, (size_t)count * count, &matrix);

  if (status == BMS_SUCCESS) {
    status = blaze_matrixndf64_const_view_make(right, count, columns, columns, (size_t)count * columns, &source);
  }

  if (status == BMS_SUCCESS) {
    status = blaze_matrixndf64_view_make(right, count, columns, columns, (size_t)count * columns, &solution);
  }

  if (status == BMS_SUCCESS) {
    status = blaze_matrixndf64_solve(&matrix, &source, &solution, solver, solver_count);
  }

  return status;
}

/* Marks, in reaches, every state outside avoid that can get to a marked state without passing through avoid. */
static void b_chain_backward_mark(const BMatrixNdConstf64 *transition, const boolean *avoid, boolean *reaches, uint32 *queue) {
  uint32 states = transition->rows;
  uint32 head   = 0;
  uint32 tail   = 0;
  uint32 state;

  for (state = 0; state < states; state++) {
    if (reaches[state]) {
      queue[tail] = state;
      tail++;
    }
  }

  while (head < tail) {
    uint32 at = queue[head];

    head++;

    for (state = 0; state < states; state++) {
      if (!reaches[state] && (avoid == NULL || !avoid[state]) && b_chain_entry_get(transition, state, at) > 0) {
        reaches[state] = TRUE;
        queue[tail]    = state;
        tail++;
      }
    }
  }
}

BMathStatus blaze_chain_hitting_compute(const BMatrixNdConstf64 *transition, const boolean *targets, real64 *workspace, size_t workspace_count,
                                        real64 *probabilities, real64 *times) {
  uint32     *members;
  uint32     *queue;
  boolean    *reaches;
  boolean    *escapes;
  real64     *system;
  real64     *right;
  real64     *solver;
  size_t      solver_count;
  uint32      states;
  uint32      state;
  uint32      next;
  uint32      count  = 0;
  uint32      wanted = 0;
  BMathStatus status;

  NEXUS_PROGRAM_PRECONDITION(transition != NULL && targets != NULL && workspace != NULL && probabilities != NULL && times != NULL, "%s",
                             "chain arguments must not be NULL");

  status = b_chain_inputs_validate(transition, workspace_count);

  if (status != BMS_SUCCESS) {
    return status;
  }

  states  = transition->rows;
  members = (uint32 *)(void *)workspace;
  queue   = members + states;
  reaches = (boolean *)(queue + states);
  escapes = reaches + states;
  system  = workspace + ((size_t)4U * states);
  right   = system + ((size_t)states * states);
  solver  = right + states;

  status = blaze_matrixndf64_workspace_count_get(states, 1U, &solver_count);

  if (status != BMS_SUCCESS) {
    return status;
  }

  for (state = 0; state < states; state++) {
    reaches[state] = (boolean)(targets[state] != 0);
    wanted += targets[state] ? 1U : 0U;
  }

  if (wanted == 0) {
    return BMS_INVALID_ARGUMENT;
  }

  b_chain_backward_mark(transition, NULL, reaches, queue);

  /* States that can wander, without meeting a target, to where the target is out of reach. */
  for (state = 0; state < states; state++) {
    escapes[state] = (boolean)!reaches[state];
  }

  b_chain_backward_mark(transition, targets, escapes, queue);

  for (state = 0; state < states; state++) {
    probabilities[state] = !escapes[state] || targets[state] ? 1 : 0;
    times[state]         = !escapes[state] || targets[state] ? 0 : BLAZE_NUMERICS_INFINITY_F64;
  }

  /* Probabilities strictly between 0 and 1: states that reach both the target and the dead region. */
  for (state = 0; state < states; state++) {
    if (!targets[state] && reaches[state] && escapes[state]) {
      members[count] = state;
      count++;
    }
  }

  for (state = 0; state < count; state++) {
    real64 direct = 0;

    for (next = 0; next < states; next++) {
      if (targets[next] || !escapes[next]) {
        direct += b_chain_entry_get(transition, members[state], next);
      }
    }

    right[state] = direct;
  }

  status = b_chain_restricted_solve(transition, members, count, system, right, 1U, solver, solver_count);

  if (status != BMS_SUCCESS) {
    return status;
  }

  for (state = 0; state < count; state++) {
    probabilities[members[state]] = right[state];
  }

  /* Expected times exist where the target is certain; such states only lead to each other or the target. */
  count = 0;

  for (state = 0; state < states; state++) {
    if (!targets[state] && !escapes[state]) {
      members[count] = state;
      right[count]   = 1;
      count++;
    }
  }

  status = b_chain_restricted_solve(transition, members, count, system, right, 1U, solver, solver_count);

  if (status != BMS_SUCCESS) {
    return status;
  }

  for (state = 0; state < count; state++) {
    times[members[state]] = right[state];
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_chain_absorption_compute(const BMatrixNdConstf64 *transition, const uint32 *classes, const boolean *closed, uint32 class_count,
                                           real64 *workspace, size_t workspace_count, BMatrixNdf64 *probabilities, real64 *steps) {
  uint32     *members;
  real64     *system;
  real64     *right;
  real64     *solver;
  size_t      solver_count;
  uint32      states;
  uint32      state;
  uint32      next;
  uint32      column;
  uint32      count = 0;
  uint32      width;
  BMathStatus status;

  NEXUS_PROGRAM_PRECONDITION(transition != NULL && classes != NULL && closed != NULL && workspace != NULL && probabilities != NULL && steps != NULL,
                             "%s", "chain arguments must not be NULL");

  status = b_chain_inputs_validate(transition, workspace_count);

  if (status != BMS_SUCCESS) {
    return status;
  }

  states = transition->rows;

  if (class_count == 0 || class_count > states || probabilities->rows != states || probabilities->columns != class_count ||
      probabilities->row_stride < class_count || probabilities->elements == NULL) {
    return BMS_INVALID_ARGUMENT;
  }

  for (state = 0; state < states; state++) {
    if (classes[state] >= class_count) {
      return BMS_INVALID_ARGUMENT;
    }
  }

  /* One column per class plus one for the expected steps. */
  width   = class_count + 1U;
  members = (uint32 *)(void *)workspace;
  system  = workspace + states;
  right   = system + ((size_t)states * states);
  solver  = right + ((size_t)states * width);
  status  = blaze_matrixndf64_workspace_count_get(states, width, &solver_count);

  if (status != BMS_SUCCESS) {
    return status;
  }

  for (state = 0; state < states; state++) {
    if (!closed[classes[state]]) {
      members[count] = state;
      count++;
    }
  }

  nexus_memory_bytes_clear(right, (size_t)count * width * NEXUS_SIZEOF(real64));

  for (state = 0; state < count; state++) {
    real64 *line = right + ((size_t)state * width);

    for (next = 0; next < states; next++) {
      if (closed[classes[next]]) {
        line[classes[next]] += b_chain_entry_get(transition, members[state], next);
      }
    }

    line[class_count] = 1;
  }

  status = b_chain_restricted_solve(transition, members, count, system, right, width, solver, solver_count);

  if (status != BMS_SUCCESS) {
    return status;
  }

  for (state = 0; state < states; state++) {
    real64 *line = probabilities->elements + ((size_t)state * probabilities->row_stride);

    for (column = 0; column < class_count; column++) {
      line[column] = closed[classes[state]] && classes[state] == column ? 1 : 0;
    }

    steps[state] = 0;
  }

  for (state = 0; state < count; state++) {
    const real64 *line = right + ((size_t)state * width);

    nexus_memory_bytes_copy(line, probabilities->elements + ((size_t)members[state] * probabilities->row_stride), class_count * NEXUS_SIZEOF(real64));
    steps[members[state]] = line[class_count];
  }

  return BMS_SUCCESS;
}

static boolean b_chain_output_is_valid(const BMatrixNdf64 *out, uint32 states) {
  return (boolean)(out->elements != NULL && out->rows == states && out->columns == states && out->row_stride >= states);
}

BMathStatus blaze_chain_passage_compute(const BMatrixNdConstf64 *transition, real64 *workspace, size_t workspace_count, BMatrixNdf64 *times,
                                        real64 *kemeny) {
  BMatrixNdConstf64 matrix;
  BMatrixNdConstf64 identity;
  BMatrixNdf64      inverse;
  real64           *stationary;
  real64           *system;
  real64           *right;
  real64           *solver;
  size_t            solver_count;
  size_t            elements;
  uint32            states;
  uint32            row;
  uint32            column;
  real64            trace = 0;
  BMathStatus       status;

  NEXUS_PROGRAM_PRECONDITION(transition != NULL && workspace != NULL && times != NULL && kemeny != NULL, "%s", "chain arguments must not be NULL");

  status = b_chain_inputs_validate(transition, workspace_count);

  if (status != BMS_SUCCESS) {
    return status;
  }

  states = transition->rows;

  if (!b_chain_output_is_valid(times, states)) {
    return BMS_INVALID_ARGUMENT;
  }

  elements = (size_t)states * states;

  /* The search for the distribution uses the front of the workspace, so it is built behind that first. */
  stationary = workspace + ((size_t)6U * states) + elements;
  status     = b_chain_stationary_find(transition, workspace, stationary);

  if (status != BMS_SUCCESS) {
    return status;
  }

  for (row = 0; row < states; row++) {
    if (!(stationary[row] > 0)) {
      return BMS_SINGULAR;
    }
  }

  nexus_memory_bytes_copy(stationary, workspace, states * NEXUS_SIZEOF(real64));
  stationary = workspace;
  system     = workspace + states;
  right      = system + elements;
  solver     = right + elements;

  /* The fundamental matrix Z = (I - P + 1 pi')^-1. */
  for (row = 0; row < states; row++) {
    for (column = 0; column < states; column++) {
      system[((size_t)row * states) + column] = (row == column ? 1 : 0) - b_chain_entry_get(transition, row, column) + stationary[column];
      right[((size_t)row * states) + column]  = row == column ? 1 : 0;
    }
  }

  status = blaze_matrixndf64_workspace_count_get(states, states, &solver_count);

  if (status == BMS_SUCCESS) {
    status = blaze_matrixndf64_const_view_make(system, states, states, states, elements, &matrix);
  }

  if (status == BMS_SUCCESS) {
    status = blaze_matrixndf64_const_view_make(right, states, states, states, elements, &identity);
  }

  if (status == BMS_SUCCESS) {
    status = blaze_matrixndf64_view_make(right, states, states, states, elements, &inverse);
  }

  if (status == BMS_SUCCESS) {
    status = blaze_matrixndf64_solve(&matrix, &identity, &inverse, solver, solver_count);
  }

  if (status != BMS_SUCCESS) {
    return status;
  }

  for (row = 0; row < states; row++) {
    trace += right[((size_t)row * states) + row];

    for (column = 0; column < states; column++) {
      real64 value = row == column ? 1 : right[((size_t)column * states) + column] - right[((size_t)row * states) + column];

      times->elements[((size_t)row * times->row_stride) + column] = value / stationary[column];
    }
  }

  *kemeny = trace - 1;

  return BMS_SUCCESS;
}

static boolean b_chain_distribution_is_positive(const real64 *stationary, uint32 states) {
  uint32 state;

  for (state = 0; state < states; state++) {
    if (!(stationary[state] > 0) || !blaze_numerics_is_finitef64(stationary[state])) {
      return FALSE;
    }
  }

  return TRUE;
}

BMathStatus blaze_chain_reversal_compute(const BMatrixNdConstf64 *transition, const real64 *stationary, BMatrixNdf64 *reversed, real64 *imbalance) {
  real64 worst = 0;
  uint32 states;
  uint32 row;
  uint32 column;

  NEXUS_PROGRAM_PRECONDITION(transition != NULL && stationary != NULL && reversed != NULL && imbalance != NULL, "%s",
                             "chain arguments must not be NULL");

  if (!b_chain_transition_is_valid(transition) || !b_chain_distribution_is_positive(stationary, transition->rows) ||
      !b_chain_output_is_valid(reversed, transition->rows)) {
    return BMS_INVALID_ARGUMENT;
  }

  states = transition->rows;

  for (row = 0; row < states; row++) {
    for (column = 0; column < states; column++) {
      /* The step the other way. NOLINTNEXTLINE(readability-suspicious-call-argument) */
      real64 back = stationary[column] * b_chain_entry_get(transition, column, row);

      worst = blaze_numerics_fmaxf64(worst, blaze_numerics_fabsf64((stationary[row] * b_chain_entry_get(transition, row, column)) - back));
      reversed->elements[((size_t)row * reversed->row_stride) + column] = back / stationary[row];
    }
  }

  *imbalance = worst;

  return BMS_SUCCESS;
}

BMathStatus blaze_chain_spectrum_compute(const BMatrixNdConstf64 *transition, const real64 *stationary, real64 *workspace, size_t workspace_count,
                                         real64 *eigenvalues, real64 *relaxation) {
  BMatrixNdConstf64     symmetric;
  BMatrixNdf64          vectors;
  BMatrixSpectralResult result;
  real64               *matrix;
  real64               *basis;
  real64               *solver;
  size_t                solver_count;
  size_t                elements;
  uint32                states;
  uint32                row;
  uint32                column;
  real64                second;
  BMathStatus           status;

  NEXUS_PROGRAM_PRECONDITION(transition != NULL && stationary != NULL && workspace != NULL && eigenvalues != NULL && relaxation != NULL, "%s",
                             "chain arguments must not be NULL");

  status = b_chain_inputs_validate(transition, workspace_count);

  if (status != BMS_SUCCESS) {
    return status;
  }

  states   = transition->rows;
  elements = (size_t)states * states;

  if (!b_chain_distribution_is_positive(stationary, states)) {
    return BMS_INVALID_ARGUMENT;
  }

  matrix = workspace;
  basis  = matrix + elements;
  solver = basis + elements;
  status = blaze_matrixnd_eigen_symmetric_workspace_count_get(states, &solver_count);

  if (status != BMS_SUCCESS || workspace_count - (2U * elements) < solver_count) {
    return status != BMS_SUCCESS ? status : BMS_WORKSPACE_TOO_SMALL;
  }

  /* A reversible chain is similar to the symmetric D^1/2 P D^-1/2, so its eigenvalues are real. */
  for (row = 0; row < states; row++) {
    for (column = 0; column < states; column++) {
      real64 forward = stationary[row] * b_chain_entry_get(transition, row, column);
      /* The step the other way. NOLINTNEXTLINE(readability-suspicious-call-argument) */
      real64 back = stationary[column] * b_chain_entry_get(transition, column, row);

      if (blaze_numerics_fabsf64(forward - back) > B_CHAIN_ROW_TOLERANCE * blaze_numerics_fmaxf64(forward, back)) {
        return BMS_INVALID_ARGUMENT;
      }

      matrix[((size_t)row * states) + column] =
          blaze_numerics_sqrtf64(stationary[row] / stationary[column]) * b_chain_entry_get(transition, row, column);
    }
  }

  status = blaze_matrixndf64_const_view_make(matrix, states, states, states, elements, &symmetric);

  if (status == BMS_SUCCESS) {
    status = blaze_matrixndf64_view_make(basis, states, states, states, elements, &vectors);
  }

  if (status == BMS_SUCCESS) {
    status = blaze_matrixnd_eigen_symmetricf64(&symmetric, 1.0e-6, 1.0e-14, 64U, eigenvalues, states, &vectors, solver, solver_count, &result);
  }

  if (status != BMS_SUCCESS) {
    return status;
  }

  /* Descending order. */
  for (row = 1; row < states; row++) {
    real64 moved = eigenvalues[row];

    for (column = row; column > 0 && eigenvalues[column - 1U] < moved; column--) {
      eigenvalues[column] = eigenvalues[column - 1U];
    }

    eigenvalues[column] = moved;
  }

  second      = states > 1U ? blaze_numerics_fmaxf64(eigenvalues[1], -eigenvalues[states - 1U]) : 0;
  *relaxation = 1 - second > B_CHAIN_ROW_TOLERANCE ? 1 / (1 - second) : BLAZE_NUMERICS_INFINITY_F64;

  return BMS_SUCCESS;
}

BMathStatus blaze_chain_distribution_advance(const BMatrixNdConstf64 *transition, real64 *distribution, uint32 steps, real64 *workspace) {
  uint32 states;
  uint32 step;
  uint32 state;

  NEXUS_PROGRAM_PRECONDITION(transition != NULL && distribution != NULL && workspace != NULL, "%s", "chain arguments must not be NULL");

  if (!b_chain_transition_is_valid(transition)) {
    return BMS_INVALID_ARGUMENT;
  }

  states = transition->rows;

  for (step = 0; step < steps; step++) {
    nexus_memory_bytes_clear(workspace, states * NEXUS_SIZEOF(real64));

    for (state = 0; state < states; state++) {
      blaze_kernel_add_scaledf64(distribution[state], transition->elements + ((size_t)state * transition->row_stride), workspace, states);
    }

    nexus_memory_bytes_copy(workspace, distribution, states * NEXUS_SIZEOF(real64));
  }

  return BMS_SUCCESS;
}
