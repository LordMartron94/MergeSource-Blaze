#include <nexus.h>

#include <blaze.h>

#include "../blaze_optimization.h"

#define B_PROGRAM_EXTENT_LIMIT ((uint32)1U << 20U)

#define B_PROGRAM_FEASIBILITY_TOLERANCE 1.0e-9
#define B_PROGRAM_OPTIMALITY_TOLERANCE  1.0e-9
#define B_PROGRAM_PIVOT_TOLERANCE       1.0e-9

/*
Updates of the basis inverse between factorizations from scratch: this many plus
half the rows, so that the cubic factorization stays a small share of the pivots.
*/
#define B_PROGRAM_REFACTOR_PERIOD 64U

/* A variable that is in no basis position. */
#define B_PROGRAM_NONBASIC 0xFFFFFFFFU

/*
The simplex state. Variables 0 to columns - 1 are the problem's; variable
columns + i is the slack of row i, so that every row reads A x + s = limit.
*/
typedef struct BProgramState {
  real64 *columns_major; /* variables by rows: column j of A is contiguous */
  real64 *inverse;       /* of the basis matrix, rows by rows; row i belongs to basis position i */
  real64 *factor;        /* scratch for refactorizing */
  real64 *values;        /* every variable */
  real64 *lower;
  real64 *upper;
  real64 *reduced;
  real64 *multipliers; /* y */
  real64 *direction;   /* the entering column in basis coordinates */
  real64 *scratch;     /* rows */
  uint32 *basis;       /* the variable in each position */
  uint32 *position;    /* the position of each variable */
  uint32 *pivots;
  uint32  rows;
  uint32  variables; /* the problem's */
} BProgramState;

typedef struct BProgramMove {
  uint32 entering;
  real64 sense; /* +1 the entering variable rises, -1 it falls */
} BProgramMove;

static real64 b_program_slack(real64 bound) {
  return B_PROGRAM_FEASIBILITY_TOLERANCE * blaze_numerics_fmaxf64(1, blaze_numerics_fabsf64(bound));
}

/* -1, 0 or +1: below its lower bound, within, or above its upper. */
static int32 b_program_violation(const BProgramState *state, uint32 variable) {
  real64 value = state->values[variable];

  if (value < state->lower[variable] - b_program_slack(state->lower[variable])) {
    return -1;
  }

  return value > state->upper[variable] + b_program_slack(state->upper[variable]) ? 1 : 0;
}

/* direction = inverse times the variable's column. */
static void b_program_column_transform(const BProgramState *state, uint32 variable) {
  uint32 rows = state->rows;
  uint32 row;

  if (variable < state->variables) {
    blaze_kernel_matrix_vectorf64(state->inverse, rows, state->columns_major + ((size_t)variable * rows), state->direction, rows, rows);
    return;
  }

  for (row = 0; row < rows; row++) {
    state->direction[row] = state->inverse[((size_t)row * rows) + (variable - state->variables)];
  }
}

/* The basic values that satisfy the rows, given the nonbasic ones. */
static void b_program_basics_recompute(const BProgramState *state, const real64 *limits) {
  uint32 rows = state->rows;
  uint32 variable;
  uint32 row;

  nexus_memory_bytes_copy(limits, state->scratch, rows * NEXUS_SIZEOF(real64));

  for (variable = 0; variable < state->variables + rows; variable++) {
    if (state->position[variable] != B_PROGRAM_NONBASIC || state->values[variable] == 0) {
      continue;
    }

    if (variable < state->variables) {
      blaze_kernel_add_scaledf64(-state->values[variable], state->columns_major + ((size_t)variable * rows), state->scratch, rows);
    } else {
      state->scratch[variable - state->variables] -= state->values[variable];
    }
  }

  blaze_kernel_matrix_vectorf64(state->inverse, rows, state->scratch, state->direction, rows, rows);

  for (row = 0; row < rows; row++) {
    state->values[state->basis[row]] = state->direction[row];
  }
}

/* Inverts the basis matrix afresh, discarding the rounding the updates piled up. */
static BMathStatus b_program_basis_refactorize(const BProgramState *state) {
  uint32            rows = state->rows;
  BMatrixNdf64      factor;
  BMatrixNdf64      inverse;
  BMatrixNdConstf64 factored;
  BMathStatus       status;
  uint32            row;
  uint32            position;

  nexus_memory_bytes_clear(state->factor, (size_t)rows * rows * NEXUS_SIZEOF(real64));
  nexus_memory_bytes_clear(state->inverse, (size_t)rows * rows * NEXUS_SIZEOF(real64));

  for (position = 0; position < rows; position++) {
    uint32 variable = state->basis[position];

    if (variable < state->variables) {
      for (row = 0; row < rows; row++) {
        state->factor[((size_t)row * rows) + position] = state->columns_major[((size_t)variable * rows) + row];
      }
    } else {
      state->factor[((size_t)(variable - state->variables) * rows) + position] = 1;
    }

    state->inverse[((size_t)position * rows) + position] = 1;
  }

  status = blaze_matrixndf64_view_make(state->factor, rows, rows, rows, (size_t)rows * rows, &factor);

  if (status == BMS_SUCCESS) {
    status = blaze_matrixndf64_view_make(state->inverse, rows, rows, rows, (size_t)rows * rows, &inverse);
  }

  if (status == BMS_SUCCESS) {
    status = blaze_matrixnd_lu_factorf64(&factor, state->pivots, rows);
  }

  if (status != BMS_SUCCESS) {
    return status;
  }

  blaze_matrixndf64_read_view_get(&factor, &factored);

  return blaze_matrixnd_lu_solvef64(&factored, state->pivots, rows, &inverse);
}

/* The multipliers of the current phase's basic costs: y = inverse' c_B. */
static boolean b_program_multipliers_compute(const BProgramState *state, const real64 *costs) {
  uint32  rows       = state->rows;
  boolean infeasible = FALSE;
  uint32  position;

  for (position = 0; position < rows && !infeasible; position++) {
    infeasible = (boolean)(b_program_violation(state, state->basis[position]) != 0);
  }

  nexus_memory_bytes_clear(state->multipliers, rows * NEXUS_SIZEOF(real64));

  for (position = 0; position < rows; position++) {
    uint32 variable = state->basis[position];
    real64 cost     = 0;

    if (infeasible) {
      /* Phase one minimizes the total violation. */
      cost = (real64)b_program_violation(state, variable);
    } else if (variable < state->variables) {
      cost = costs[variable];
    }

    if (cost != 0) {
      blaze_kernel_add_scaledf64(cost, state->inverse + ((size_t)position * rows), state->multipliers, rows);
    }
  }

  return infeasible;
}

/* The nonbasic variable whose movement lowers the phase objective fastest, or the first with Bland's rule. */
static boolean b_program_entering_choose(const BProgramState *state, const real64 *costs, boolean infeasible, boolean bland, BProgramMove *move) {
  uint32 rows  = state->rows;
  uint32 total = state->variables + rows;
  real64 best  = B_PROGRAM_OPTIMALITY_TOLERANCE;
  uint32 variable;

  blaze_kernel_matrix_vectorf64(state->columns_major, rows, state->multipliers, state->reduced, state->variables, rows);

  for (variable = 0; variable < state->variables; variable++) {
    state->reduced[variable] = (infeasible ? 0 : costs[variable]) - state->reduced[variable];
  }

  for (variable = state->variables; variable < total; variable++) {
    state->reduced[variable] = -state->multipliers[variable - state->variables];
  }

  move->entering = B_PROGRAM_NONBASIC;

  for (variable = 0; variable < total; variable++) {
    real64 cost  = state->reduced[variable];
    real64 value = state->values[variable];
    real64 sense;

    if (state->position[variable] != B_PROGRAM_NONBASIC || !(state->lower[variable] < state->upper[variable])) {
      continue;
    }

    if (cost < 0 && value < state->upper[variable]) {
      sense = 1;
    } else if (cost > 0 && value > state->lower[variable]) {
      sense = -1;
    } else {
      continue;
    }

    if (blaze_numerics_fabsf64(cost) > best) {
      move->entering = variable;
      move->sense    = sense;

      if (bland) {
        break;
      }

      best = blaze_numerics_fabsf64(cost);
    }
  }

  return (boolean)(move->entering != B_PROGRAM_NONBASIC);
}

/* How far a basic variable changing at rate may go before it hits a bound that matters; the bound is in *target. */
static real64 b_program_basic_limit(const BProgramState *state, uint32 variable, real64 rate, real64 *target) {
  real64 value = state->values[variable];
  real64 lower = state->lower[variable];
  real64 upper = state->upper[variable];
  int32  side  = b_program_violation(state, variable);

  /* A violating variable may travel to the bound it violates; moving further away is the objective's concern. */
  if (rate > 0) {
    if (side < 0) {
      *target = lower;
    } else if (side == 0 && upper < BLAZE_NUMERICS_INFINITY_F64) {
      *target = upper;
    } else {
      return BLAZE_NUMERICS_INFINITY_F64;
    }
  } else {
    if (side > 0) {
      *target = upper;
    } else if (side == 0 && lower > -BLAZE_NUMERICS_INFINITY_F64) {
      *target = lower;
    } else {
      return BLAZE_NUMERICS_INFINITY_F64;
    }
  }

  return blaze_numerics_fmaxf64((*target - value) / rate, 0);
}

/*
Moves the entering variable as far as the bounds allow and changes the basis if a
basic variable stops it. Returns FALSE when nothing does.
*/
static boolean b_program_step_take(const BProgramState *state, const BProgramMove *move, real64 *out_step, boolean *out_pivoted) {
  uint32 rows     = state->rows;
  uint32 entering = move->entering;
  uint32 leaving  = B_PROGRAM_NONBASIC;
  real64 step     = move->sense > 0 ? state->upper[entering] - state->values[entering] : state->values[entering] - state->lower[entering];
  real64 bound    = 0;
  real64 largest  = 0;
  uint32 position;

  b_program_column_transform(state, entering);

  for (position = 0; position < rows; position++) {
    real64 weight = state->direction[position];
    real64 target = 0;
    real64 limit;

    if (blaze_numerics_fabsf64(weight) <= B_PROGRAM_PIVOT_TOLERANCE) {
      continue;
    }

    limit = b_program_basic_limit(state, state->basis[position], -move->sense * weight, &target);

    /* Among equal limits the largest pivot is the most stable. */
    if (limit < step - 1.0e-12 || (limit <= step + 1.0e-12 && blaze_numerics_fabsf64(weight) > largest)) {
      step    = blaze_numerics_fminf64(step, limit);
      leaving = position;
      bound   = target;
      largest = blaze_numerics_fabsf64(weight);
    }
  }

  if (!blaze_numerics_is_finitef64(step)) {
    return FALSE;
  }

  for (position = 0; position < rows; position++) {
    state->values[state->basis[position]] -= move->sense * step * state->direction[position];
  }

  state->values[entering] += move->sense * step;
  *out_step    = step;
  *out_pivoted = (boolean)(leaving != B_PROGRAM_NONBASIC);

  if (leaving == B_PROGRAM_NONBASIC) {
    state->values[entering] = move->sense > 0 ? state->upper[entering] : state->lower[entering];
  } else {
    real64 *row      = state->inverse + ((size_t)leaving * rows);
    real64  pivot    = state->direction[leaving];
    uint32  departed = state->basis[leaving];
    uint32  column;

    state->values[departed]   = bound;
    state->position[departed] = B_PROGRAM_NONBASIC;
    state->position[entering] = leaving;
    state->basis[leaving]     = entering;

    for (column = 0; column < rows; column++) {
      row[column] /= pivot;
    }

    for (position = 0; position < rows; position++) {
      if (position != leaving && state->direction[position] != 0) {
        blaze_kernel_add_scaledf64(-state->direction[position], row, state->inverse + ((size_t)position * rows), rows);
      }
    }
  }

  return TRUE;
}

BMathStatus blaze_program_workspace_count_get(uint32 rows, uint32 variables, size_t *out_count) {
  size_t total;

  NEXUS_PROGRAM_PRECONDITION(out_count != NULL, "%s", "count output must not be NULL");

  if (rows == 0 || variables == 0 || rows > B_PROGRAM_EXTENT_LIMIT || variables > B_PROGRAM_EXTENT_LIMIT) {
    return BMS_INVALID_ARGUMENT;
  }

  total = (size_t)rows + variables;

  /* Two square matrices, the columns, four vectors over all variables, three over rows and the index arrays. */
  *out_count = ((size_t)rows * variables) + ((size_t)2 * rows * rows) + (4U * total) + ((size_t)3 * rows) + ((total + ((size_t)2 * rows) + 1U) / 2U);

  return BMS_SUCCESS;
}

/* Sets every variable's bounds and the starting point: the slacks basic, the rest on a finite bound. */
static BMathStatus b_program_state_initialize(const BProgramProblem *problem, BProgramState *state) {
  const BMatrixNdConstf64 *constraints = problem->constraints;
  uint32                   rows        = state->rows;
  uint32                   variables   = state->variables;
  uint32                   row;
  uint32                   variable;

  for (row = 0; row < rows; row++) {
    const real64    *line     = constraints->elements + ((size_t)row * constraints->row_stride);
    uint32           slack    = variables + row;
    BProgramRelation relation = problem->relations[row];

    if (relation < BPR_AT_MOST || relation > BPR_AT_LEAST) {
      return BMS_INVALID_ARGUMENT;
    }

    if (!blaze_numerics_is_finitef64(problem->limits[row])) {
      return BMS_NONFINITE;
    }

    for (variable = 0; variable < variables; variable++) {
      if (!blaze_numerics_is_finitef64(line[variable])) {
        return BMS_NONFINITE;
      }

      state->columns_major[((size_t)variable * rows) + row] = line[variable];
    }

    state->lower[slack]    = relation == BPR_AT_LEAST ? -BLAZE_NUMERICS_INFINITY_F64 : 0;
    state->upper[slack]    = relation == BPR_AT_MOST ? BLAZE_NUMERICS_INFINITY_F64 : 0;
    state->values[slack]   = 0;
    state->basis[row]      = slack;
    state->position[slack] = row;
  }

  for (variable = 0; variable < variables; variable++) {
    real64 lower = problem->lower != NULL ? problem->lower[variable] : 0;
    real64 upper = problem->upper != NULL ? problem->upper[variable] : BLAZE_NUMERICS_INFINITY_F64;

    if (!blaze_numerics_is_finitef64(problem->costs[variable]) || blaze_numerics_is_nanf64(lower) || blaze_numerics_is_nanf64(upper)) {
      return BMS_NONFINITE;
    }

    if (lower >= BLAZE_NUMERICS_INFINITY_F64 || upper <= -BLAZE_NUMERICS_INFINITY_F64) {
      return BMS_INVALID_ARGUMENT;
    }

    state->lower[variable]    = lower;
    state->upper[variable]    = upper;
    state->position[variable] = B_PROGRAM_NONBASIC;
    state->values[variable]   = 0;

    if (lower > -BLAZE_NUMERICS_INFINITY_F64) {
      state->values[variable] = lower;
    } else if (upper < BLAZE_NUMERICS_INFINITY_F64) {
      state->values[variable] = upper;
    }
  }

  nexus_memory_bytes_clear(state->inverse, (size_t)rows * rows * NEXUS_SIZEOF(real64));

  for (row = 0; row < rows; row++) {
    state->inverse[((size_t)row * rows) + row] = 1;
  }

  b_program_basics_recompute(state, problem->limits);

  return BMS_SUCCESS;
}

BMathStatus blaze_program_linear_solve(const BProgramProblem *problem, size_t maximum_iterations, real64 *solution, real64 *duals,
                                       real64 *reduced_costs, real64 *workspace, size_t workspace_count, BProgramResult *out_result) {
  BProgramState state;
  size_t        required;
  size_t        span;
  size_t        total;
  size_t        degenerate = 0;
  uint32        updates    = 0;
  uint32        rows;
  uint32        variables;
  uint32        variable;
  BMathStatus   status;

  NEXUS_PROGRAM_PRECONDITION(problem != NULL && problem->constraints != NULL && problem->relations != NULL && problem->limits != NULL &&
                                 problem->costs != NULL && solution != NULL && workspace != NULL && out_result != NULL,
                             "%s", "linear program arguments must not be NULL");

  rows      = problem->constraints->rows;
  variables = problem->constraints->columns;
  status    = blaze_program_workspace_count_get(rows, variables, &required);

  if (status != BMS_SUCCESS || !blaze_matrixnd_layout_validate(problem->constraints->elements, rows, variables, problem->constraints->row_stride,
                                                               problem->constraints->capacity, NEXUS_SIZEOF(real64), &span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (workspace_count < required) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  total               = (size_t)rows + variables;
  state.rows          = rows;
  state.variables     = variables;
  state.columns_major = workspace;
  state.inverse       = state.columns_major + ((size_t)rows * variables);
  state.factor        = state.inverse + ((size_t)rows * rows);
  state.values        = state.factor + ((size_t)rows * rows);
  state.lower         = state.values + total;
  state.upper         = state.lower + total;
  state.reduced       = state.upper + total;
  state.multipliers   = state.reduced + total;
  state.direction     = state.multipliers + rows;
  state.scratch       = state.direction + rows;
  state.basis         = (uint32 *)(void *)(state.scratch + rows);
  state.position      = state.basis + rows;
  state.pivots        = state.position + total;

  status = b_program_state_initialize(problem, &state);

  if (status != BMS_SUCCESS) {
    return status;
  }

  out_result->outcome    = BPO_STOPPED;
  out_result->iterations = 0;

  for (variable = 0; variable < variables; variable++) {
    if (state.lower[variable] > state.upper[variable]) {
      out_result->outcome = BPO_INFEASIBLE;
    }
  }

  while (out_result->outcome == BPO_STOPPED) {
    boolean      infeasible = b_program_multipliers_compute(&state, problem->costs);
    BProgramMove move;
    real64       step    = 0;
    boolean      pivoted = FALSE;

    /* A long run of steps that go nowhere may be a cycle; Bland's rule cannot cycle. */
    if (!b_program_entering_choose(&state, problem->costs, infeasible, (boolean)(degenerate > (size_t)2 * total), &move)) {
      out_result->outcome = infeasible ? BPO_INFEASIBLE : BPO_OPTIMAL;
      break;
    }

    if (out_result->iterations >= maximum_iterations) {
      break;
    }

    if (!b_program_step_take(&state, &move, &step, &pivoted)) {
      if (infeasible) {
        return BMS_ROUNDOFF;
      }

      out_result->outcome = BPO_UNBOUNDED;
      break;
    }

    out_result->iterations++;
    degenerate = step <= 1.0e-12 ? degenerate + 1U : 0;

    if (pivoted && ++updates >= B_PROGRAM_REFACTOR_PERIOD + (rows / 2U)) {
      if (b_program_basis_refactorize(&state) != BMS_SUCCESS) {
        return BMS_ROUNDOFF;
      }

      b_program_basics_recompute(&state, problem->limits);
      updates = 0;
    }
  }

  nexus_memory_bytes_copy(state.values, solution, variables * NEXUS_SIZEOF(real64));
  out_result->objective = blaze_kernel_dotf64(problem->costs, solution, variables);

  if (duals != NULL) {
    nexus_memory_bytes_copy(state.multipliers, duals, rows * NEXUS_SIZEOF(real64));
  }

  if (reduced_costs != NULL) {
    nexus_memory_bytes_copy(state.reduced, reduced_costs, variables * NEXUS_SIZEOF(real64));
  }

  return out_result->outcome == BPO_STOPPED ? BMS_LIMIT : BMS_SUCCESS;
}
