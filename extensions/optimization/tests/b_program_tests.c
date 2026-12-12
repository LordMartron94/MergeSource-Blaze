#include <nexus.h>

#include <blaze.h>

#include "../blaze_optimization.h"

#define SCRATCH 512U

#define CHECK(condition) NEXUS_PROGRAM_ASSERT_ALWAYS((condition), "%s", #condition)

static real64 b_test_scratch[SCRATCH];

static boolean b_test_near(real64 value, real64 expected) {
  return (boolean)(blaze_numerics_fabsf64(value - expected) <= 1.0e-9);
}

static BMathStatus b_test_solve(const real64 *matrix, uint32 rows, uint32 variables, const BProgramRelation *relations, const real64 *limits,
                                const real64 *costs, const real64 *lower, const real64 *upper, real64 *solution, real64 *duals,
                                BProgramResult *result) {
  BMatrixNdConstf64 view;
  BProgramProblem   problem;
  size_t            required;

  CHECK(blaze_matrixndf64_const_view_make(matrix, rows, variables, variables, (size_t)rows * variables, &view) == BMS_SUCCESS);
  CHECK(blaze_program_workspace_count_get(rows, variables, &required) == BMS_SUCCESS && required <= SCRATCH);
  problem.constraints = &view;
  problem.relations   = relations;
  problem.limits      = limits;
  problem.costs       = costs;
  problem.lower       = lower;
  problem.upper       = upper;

  return blaze_program_linear_solve(&problem, 1000U, solution, duals, NULL, b_test_scratch, required, result);
}

/* The textbook two product problem: maximize 3x + 5y. */
static void b_test_optimum(void) {
  static const real64           matrix[6]    = {1, 0, 0, 2, 3, 2};
  static const BProgramRelation relations[3] = {BPR_AT_MOST, BPR_AT_MOST, BPR_AT_MOST};
  static const real64           limits[3]    = {4, 12, 18};
  static const real64           costs[2]     = {-3, -5};
  real64                        solution[2];
  real64                        duals[3];
  BProgramResult                result;

  CHECK(b_test_solve(matrix, 3U, 2U, relations, limits, costs, NULL, NULL, solution, duals, &result) == BMS_SUCCESS);
  CHECK(result.outcome == BPO_OPTIMAL && b_test_near(result.objective, -36));
  CHECK(b_test_near(solution[0], 2) && b_test_near(solution[1], 6));
  CHECK(b_test_near(duals[0], 0) && b_test_near(duals[1], -1.5) && b_test_near(duals[2], -1));
}

/* Equalities, at-least rows, bounds on both sides and a free variable. */
static void b_test_mixed(void) {
  static const real64           matrix[6]    = {1, 1, 1, 1, -1, 0};
  static const BProgramRelation relations[2] = {BPR_EQUAL, BPR_AT_LEAST};
  static const real64           limits[2]    = {10, -2};
  static const real64           costs[3]     = {2, 3, 1};
  real64                        lower[3]     = {1, -BLAZE_NUMERICS_INFINITY_F64, 0};
  real64                        upper[3]     = {6, BLAZE_NUMERICS_INFINITY_F64, 3};
  real64                        solution[3];
  BProgramResult                result;

  /* x + y + z = 10, x - y >= -2: cheapest is z full, then x as far as its bound. */
  CHECK(b_test_solve(matrix, 2U, 3U, relations, limits, costs, lower, upper, solution, NULL, &result) == BMS_SUCCESS);
  CHECK(result.outcome == BPO_OPTIMAL && b_test_near(solution[0], 6) && b_test_near(solution[1], 1) && b_test_near(solution[2], 3));
  CHECK(b_test_near(result.objective, 18));

  lower[0] = 7;
  CHECK(b_test_solve(matrix, 2U, 3U, relations, limits, costs, lower, upper, solution, NULL, &result) == BMS_SUCCESS);
  CHECK(result.outcome == BPO_INFEASIBLE);
  upper[0] = 1;
  lower[0] = 0;
  CHECK(b_test_solve(matrix, 2U, 3U, relations, limits, costs, lower, upper, solution, NULL, &result) == BMS_SUCCESS);
  CHECK(result.outcome == BPO_INFEASIBLE);
}

static void b_test_unbounded(void) {
  static const real64           matrix[2]    = {1, -1};
  static const BProgramRelation relations[1] = {BPR_AT_MOST};
  static const real64           limits[1]    = {1};
  static const real64           costs[2]     = {-1, 0};
  real64                        solution[2];
  BProgramResult                result;

  CHECK(b_test_solve(matrix, 1U, 2U, relations, limits, costs, NULL, NULL, solution, NULL, &result) == BMS_SUCCESS);
  CHECK(result.outcome == BPO_UNBOUNDED);
}

/* Beale's example, on which the plain largest coefficient rule can cycle. */
static void b_test_degenerate(void) {
  static const real64           matrix[12]   = {0.25, -60, -0.04, 9, 0.5, -90, -0.02, 3, 0, 0, 1, 0};
  static const BProgramRelation relations[3] = {BPR_AT_MOST, BPR_AT_MOST, BPR_AT_MOST};
  static const real64           limits[3]    = {0, 0, 1};
  static const real64           costs[4]     = {-0.75, 150, -0.02, 6};
  real64                        solution[4];
  BProgramResult                result;

  CHECK(b_test_solve(matrix, 3U, 4U, relations, limits, costs, NULL, NULL, solution, NULL, &result) == BMS_SUCCESS);
  CHECK(result.outcome == BPO_OPTIMAL && b_test_near(result.objective, -0.05));
}

int main(void) {
  b_test_optimum();
  b_test_mixed();
  b_test_unbounded();
  b_test_degenerate();

  return 0;
}
