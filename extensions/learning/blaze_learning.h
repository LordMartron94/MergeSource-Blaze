#ifndef MR_HOORN_BLAZE_LEARNING_H
#define MR_HOORN_BLAZE_LEARNING_H

/*
Summary: models fitted to data.
Layer: an extension of Blaze; uses the core and the optimization extension.
Description:
  Observations are a matrix with one row per observation and one column per
  feature. Nothing allocates: scratch comes from the caller, sized by the
  matching workspace count getter.
*/

#include <nexus.h>
#include <blaze.h>
#include <blaze_optimization.h>

/* -------------------------------------------------------------------------- */
/* REGRESSION                                                                 */
/* -------------------------------------------------------------------------- */

/*
Summary: how a lasso fit ended.
Params:
  duality_gap  distance from the optimum of the objective, at most
  sweeps       passes over all features
*/
typedef struct BRegressionLassoResult {
  real64 duality_gap;
  uint32 sweeps;
} BRegressionLassoResult;

/*
Summary: real64 scratch elements blaze_regression_linear_fit needs.
Returns: BMS_SUCCESS, or BMS_INVALID_ARGUMENT for empty or oversized extents.
Errors: a NULL out_count asserts.
*/
extern NEXUS_NODISCARD BMathStatus blaze_regression_linear_workspace_count_get(uint32 rows, uint32 columns, size_t *out_count);

/*
Summary: least squares, plain or ridge.
Description:
  Minimizes |y - b0 - X b|^2 + penalty |b|^2 by pivoted QR; the intercept is not
  penalized. A penalty of 0 is ordinary least squares.
Params:
  observations       rows by columns
  targets            rows entries
  penalty            ridge strength, finite and not negative
  with_intercept     FALSE fixes b0 at 0
  out_coefficients   columns entries
  out_intercept      b0
Returns: BMS_SUCCESS, BMS_SINGULAR when the penalty is 0 and the columns are not
  independent (or fewer observations than features), BMS_INVALID_ARGUMENT,
  BMS_NONFINITE, BMS_WORKSPACE_TOO_SMALL or BMS_OVERLAP. Outputs are untouched
  on failure.
Errors: NULL pointers assert.
Ownership: every pointer is borrowed; nothing is retained.
Complexity: O(rows columns^2).
*/
extern NEXUS_NODISCARD BMathStatus blaze_regression_linear_fit(const BMatrixNdConstf64 *observations, const real64 *targets, real64 penalty,
                                                               boolean with_intercept, real64 *out_coefficients, real64 *out_intercept,
                                                               real64 *workspace, size_t workspace_count);

/*
Summary: out[i] = intercept + observations row i . coefficients.
Returns: BMS_SUCCESS, or BMS_INVALID_ARGUMENT for a malformed matrix.
Errors: NULL pointers assert.
*/
extern NEXUS_NODISCARD BMathStatus blaze_regression_linear_predict(const BMatrixNdConstf64 *observations, const real64 *coefficients,
                                                                   real64 intercept, real64 *out);

/*
Summary: real64 scratch elements blaze_regression_lasso_fit needs.
Returns: BMS_SUCCESS, or BMS_INVALID_ARGUMENT for empty or oversized extents.
Errors: a NULL out_count asserts.
*/
extern NEXUS_NODISCARD BMathStatus blaze_regression_lasso_workspace_count_get(uint32 rows, uint32 columns, size_t *out_count);

/*
Summary: least squares with an L1 penalty, which sets coefficients to zero.
Description:
  Minimizes |y - b0 - X b|^2 / (2 rows) + penalty |b|_1 by coordinate descent,
  stopping when the duality gap is at most tolerance |y - mean|^2 / rows.
Params:
  penalty         finite and not negative
  tolerance       relative gap accepted, positive
  maximum_sweeps  at least 1
  coefficients    columns entries: the start in (zeros, or a neighbouring
                  penalty's solution), the fit out
Returns: BMS_SUCCESS, BMS_LIMIT with the last iterate, BMS_INVALID_ARGUMENT,
  BMS_NONFINITE, BMS_WORKSPACE_TOO_SMALL or BMS_OVERLAP.
Errors: NULL pointers assert.
Complexity: O(rows columns) per sweep; keeps a column-major copy of the data.
*/
extern NEXUS_NODISCARD BMathStatus blaze_regression_lasso_fit(const BMatrixNdConstf64 *observations, const real64 *targets, real64 penalty,
                                                              real64 tolerance, uint32 maximum_sweeps, boolean with_intercept, real64 *coefficients,
                                                              real64 *out_intercept, real64 *workspace, size_t workspace_count,
                                                              BRegressionLassoResult *out_result);

/*
Summary: real64 scratch elements blaze_regression_logistic_fit needs.
Returns: BMS_SUCCESS, or BMS_INVALID_ARGUMENT for empty or oversized extents.
Errors: a NULL out_count asserts.
*/
extern NEXUS_NODISCARD BMathStatus blaze_regression_logistic_workspace_count_get(uint32 rows, uint32 columns, size_t *out_count);

/*
Summary: two-class logistic regression.
Description:
  Minimizes the summed log loss plus penalty |b|^2 / 2 by Newton's method; the
  intercept is not penalized. Perfectly separable classes have no finite minimum
  without a penalty.
Params:
  labels          rows entries, each 0 or 1
  penalty         finite and not negative
  tolerance       largest gradient component per observation accepted, positive
  maximum_iterations  at least 1
  coefficients    columns entries: the start in, the fit out
  intercept       the start in, the fit out; left alone without an intercept
  out_result      how the search ended
Returns: as blaze_optimization_minimize, plus BMS_INVALID_ARGUMENT for a label
  other than 0 or 1.
Errors: NULL pointers assert.
Complexity: O(rows columns^2 + columns^3) per iteration.
*/
extern NEXUS_NODISCARD BMathStatus blaze_regression_logistic_fit(const BMatrixNdConstf64 *observations, const real64 *labels, real64 penalty,
                                                                 real64 tolerance, uint32 maximum_iterations, boolean with_intercept,
                                                                 real64 *coefficients, real64 *intercept, real64 *workspace, size_t workspace_count,
                                                                 BOptimizationResult *out_result);

/*
Summary: out[i] = probability that observation i has label 1.
Returns: BMS_SUCCESS, or BMS_INVALID_ARGUMENT for a malformed matrix.
Errors: NULL pointers assert.
*/
extern NEXUS_NODISCARD BMathStatus blaze_regression_logistic_predict(const BMatrixNdConstf64 *observations, const real64 *coefficients,
                                                                     real64 intercept, real64 *out);

/*
Summary: real64 scratch elements blaze_regression_polynomial_fit needs.
Returns: BMS_SUCCESS, or BMS_INVALID_ARGUMENT for no points, degree 0 or an
  oversized request.
Errors: a NULL out_count asserts.
*/
extern NEXUS_NODISCARD BMathStatus blaze_regression_polynomial_workspace_count_get(uint32 count, uint32 degree, size_t *out_count);

/*
Summary: fit a polynomial of a given degree to points.
Description:
  The points are moved to [-1, 1] before fitting, which keeps high degrees
  well conditioned, and the coefficients are in that variable:
  blaze_polynomial_evaluatef64(out_coefficients, degree + 1,
                               (x - *out_center) / *out_half_width).
Params:
  out_coefficients  degree + 1 entries, constant term first
Returns: BMS_SUCCESS, BMS_SINGULAR when there are fewer distinct x than
  coefficients, BMS_INVALID_ARGUMENT, BMS_NONFINITE or BMS_WORKSPACE_TOO_SMALL.
Errors: NULL pointers assert.
Complexity: O(count degree^2).
*/
extern NEXUS_NODISCARD BMathStatus blaze_regression_polynomial_fit(const real64 *x, const real64 *y, uint32 count, uint32 degree,
                                                                   real64 *out_coefficients, real64 *out_center, real64 *out_half_width,
                                                                   real64 *workspace, size_t workspace_count);

/* -------------------------------------------------------------------------- */
/* PRINCIPAL COMPONENTS                                                       */
/* -------------------------------------------------------------------------- */

/*
Summary: real64 scratch elements blaze_pca_fit needs.
Returns: BMS_SUCCESS, or BMS_INVALID_ARGUMENT for empty or oversized extents.
Errors: a NULL out_count asserts.
*/
extern NEXUS_NODISCARD BMathStatus blaze_pca_workspace_count_get(uint32 rows, uint32 columns, size_t *out_count);

/*
Summary: the directions along which the observations vary most.
Description:
  Singular value decomposition of the centred data. Each component's largest
  entry is made positive, so equal data gives equal components.
Params:
  observations      at least 2 rows
  out_mean          columns entries
  out_components    one component per row, by columns; its row count chooses how
                    many, at most min(rows, columns)
  out_variance      one entry per component: variance along it (divisor rows - 1),
                    largest first
Returns: BMS_SUCCESS, BMS_INVALID_ARGUMENT, BMS_SHAPE_MISMATCH,
  BMS_WORKSPACE_TOO_SMALL, BMS_NONFINITE, BMS_LIMIT or BMS_ROUNDOFF.
Errors: NULL pointers assert.
Complexity: that of blaze_matrixnd_svdf64.
*/
extern NEXUS_NODISCARD BMathStatus blaze_pca_fit(const BMatrixNdConstf64 *observations, real64 *out_mean, BMatrixNdf64 *out_components,
                                                 real64 *out_variance, real64 *workspace, size_t workspace_count);

/*
Summary: coordinates of observations along fitted components.
Params:
  mean, components  from blaze_pca_fit
  out               one row per observation, one column per component
  workspace         columns entries
Returns: BMS_SUCCESS, BMS_INVALID_ARGUMENT or BMS_SHAPE_MISMATCH.
Errors: NULL pointers assert.
*/
extern NEXUS_NODISCARD BMathStatus blaze_pca_transform(const BMatrixNdConstf64 *observations, const real64 *mean, const BMatrixNdConstf64 *components,
                                                       BMatrixNdf64 *out, real64 *workspace);

#endif
