/*
Summary: Blaze optimization: better parameters or the caller's parameters unchanged, never half of an update.
Layer: extension of Blaze above Nexus and Blaze.
See: ../../ALGORITHMS.md, ../../adr/0011-core-with-optional-domain-extensions.md
*/
#pragma once

#include <nexus.h>
#include <blaze.h>

/* -------------------------------------------------------------------------- */
/* OPTIMIZATION                                                               */
/* -------------------------------------------------------------------------- */

/*
Summary: apply one real64 gradient-descent update x<-x-learning_rate*gradient.
Description: learning_rate is finite and nonnegative. Gradients supplied from
  stochastic estimates use exactly the same numerical update; Blaze does not
  choose observations or schedule iterations. The count-entry caller scratch
  stages every finite result before commit. Scratch must be disjoint from both
  inputs; parameters and gradient may overlap. Empty count is an identity.
Returns: SUCCESS, INVALID_ARGUMENT for rate/spans, WORKSPACE_TOO_SMALL, OVERLAP,
  or NONFINITE for data/arithmetic. Parameters commit together on success;
  scratch may change on failure. Nonempty NULL pointers assert.
Ownership: caller owns parameters, gradient, and reusable scratch. No allocation.
Thread-safety: independent writable buffers; no shared state.
Complexity: O(count) time and count real64 scratch elements.
*/
extern NEXUS_NODISCARD BMathStatus blaze_optimization_gradient_step(real64 *parameters, const real64 *gradient, uint_large count,
                                                                    real64 learning_rate, real64 *workspace, uint_large workspace_capacity);

typedef struct BOptimizationAdam BOptimizationAdam;

/*
Summary: detached Adam configuration, exact update count, and scratch count.
Ownership: no owned pointers; editing a snapshot does not edit the optimizer.
*/
typedef struct BOptimizationAdamDescriptor {
  uint_large dimension;
  real64     first_decay;
  real64     second_decay;
  real64     epsilon;
  uint64     steps;
  uint_large workspace_count;
} BOptimizationAdamDescriptor;

/*
Summary: create/reset/inspect/destroy an opaque real64 Adam accumulator.
Description: dimension is positive; finite decays are in [0,1), epsilon>0.
  Mathematical first/second moments start at zero. Internally the square root
  of the second moment avoids forming an overflowing gradient square. Reset
  clears both moments and the exact uint64 update count, preserving configuration.
  No parameter vector, objective callback, dataset, or RNG is retained.
Returns: create returns SUCCESS or INVALID_ARGUMENT and commits its output only
  on success. Required NULL pointers assert. Creation allocates through Nexus;
  reset/getters allocate nothing.
Ownership: model owns its moments; destroy releases it. Descriptor is detached.
Thread-safety: caller synchronizes shared state updates/reset/destruction.
Complexity: O(D) storage/create/reset; O(1) descriptor inspection.
*/
extern NEXUS_NODISCARD BMathStatus blaze_optimization_adam_create(uint_large dimension, real64 first_decay, real64 second_decay, real64 epsilon,
                                                                  BOptimizationAdam **out_model);
extern void                        blaze_optimization_adam_reset(BOptimizationAdam *model);
extern void                        blaze_optimization_adam_descriptor_get(const BOptimizationAdam *model, BOptimizationAdamDescriptor *out);
extern void                        blaze_optimization_adam_destroy(BOptimizationAdam *model);

/*
Summary: copy Adam's first moment and square-root second moment into caller arrays.
Description: the second output is sqrt(v), not v. Squaring it can overflow even
  when the optimizer itself can still update parameters. The D-entry outputs
  must be disjoint; entries outside D are untouched.
Returns: SUCCESS, INVALID_ARGUMENT for spans, WORKSPACE_TOO_SMALL, or OVERLAP.
  Both outputs commit after validation; required NULL pointers assert.
Ownership: detached caller-owned moment copies. No allocation.
Thread-safety: caller synchronizes against updates/reset/destruction.
Complexity: O(D) time, O(1) scratch.
*/
extern NEXUS_NODISCARD BMathStatus blaze_optimization_adam_moments_get(const BOptimizationAdam *model, real64 *out_first, uint_large first_capacity,
                                                                       real64 *out_second_root, uint_large second_capacity);

/*
Summary: apply one bias-corrected Adam update and commit parameters/state together.
Description: uses the original Adam epsilon outside sqrt(v_hat). Learning rate
  is finite and nonnegative and may change each call; zero still advances the
  moments/count while preserving parameters. Caller 3*D scratch stages the new
  parameters, first moment, and second-moment root. Scratch is disjoint from
  parameters and gradient; those two inputs may overlap. Bias correction uses
  expm1/log and real64 conversion of the exact unsigned step count; counts
  above 2^53 round in that conversion. Numerical range remains finite;
  detected moment underflow returns ROUNDOFF. No convergence or
  descent guarantee is implied by a successful individual stochastic update.
Returns: SUCCESS; INVALID_ARGUMENT, WORKSPACE_TOO_SMALL, OVERLAP, NONFINITE,
  ROUNDOFF, or LIMIT at update-count exhaustion. Parameters and owned state
  commit only on success; scratch may change on failure. Required NULL asserts.
Ownership: borrowed gradient/parameter buffers, caller scratch; owned moments.
Thread-safety: synchronize the optimizer and parameter vector during updates.
Complexity: O(D) time, 3*D caller real64 scratch, no successful-path allocation.
*/
extern NEXUS_NODISCARD BMathStatus blaze_optimization_adam_step(BOptimizationAdam *model, real64 *parameters, uint_large parameter_capacity,
                                                                const real64 *gradient, uint_large gradient_capacity, real64 learning_rate,
                                                                real64 *workspace, uint_large workspace_capacity);

/*
Summary: the value to minimize at parameters and, when asked, its gradient.
Params: out_gradient  dimension entries, or NULL when only the value is wanted
Returns: BMS_SUCCESS; any other status ends the search and is returned from it.
  A non-finite value or gradient marks a point the search backs away from.
*/
typedef BMathStatus (*BOptimizationObjectiveFunc)(const real64 *parameters, uint_large dimension, real64 *out_value, real64 *out_gradient,
                                                  void *user_data);

/*
Summary: the Hessian at parameters, dimension by dimension, row by row.
Returns: as BOptimizationObjectiveFunc; every entry must be finite.
*/
typedef BMathStatus (*BOptimizationHessianFunc)(const real64 *parameters, uint_large dimension, real64 *out_hessian, void *user_data);

/*
Summary: how blaze_optimization_minimize chooses its steps.
  BOM_GRADIENT_DESCENT  downhill, with a line search
  BOM_NEWTON            the Hessian's step, shifted until positive definite
  BOM_BFGS              a dense estimate of the inverse Hessian
  BOM_LBFGS             that estimate from the last few steps only
  BOM_NELDER_MEAD       a moving simplex; values only
*/
typedef enum BOptimizationMethod {
  BOM_GRADIENT_DESCENT,
  BOM_NEWTON,
  BOM_BFGS,
  BOM_LBFGS,
  BOM_NELDER_MEAD
} BOptimizationMethod;

/*
Summary: which test ended a search.
*/
typedef enum BOptimizationStop {
  BOS_GRADIENT,    /* every gradient component within gradient_tolerance */
  BOS_STEP,        /* a step moved less than step_tolerance */
  BOS_SIMPLEX,     /* the simplex fits within value_tolerance and step_tolerance */
  BOS_ITERATIONS,  /* max_iterations reached */
  BOS_EVALUATIONS, /* max_evaluations reached */
  BOS_LINE_SEARCH, /* no acceptable step: rounding, or a gradient that does not match */
  BOS_CALLBACK     /* a callback returned an error */
} BOptimizationStop;

/*
Summary: what to minimize.
Params:
  objective  required
  hessian    required for BOM_NEWTON, otherwise not read
  user_data  given to both
  dimension  number of parameters, at least 1
*/
typedef struct BOptimizationProblem {
  BOptimizationObjectiveFunc objective;
  BOptimizationHessianFunc   hessian;
  void                      *user_data;
  uint_large                 dimension;
} BOptimizationProblem;

/*
Summary: how to minimize; every field a method reads must be set.
Params:
  method              see BOptimizationMethod
  gradient_tolerance  largest gradient component accepted as flat; not for Nelder-Mead
  step_tolerance      smallest movement worth continuing, relative to the largest
                      parameter or 1; zero turns the test off
  value_tolerance     Nelder-Mead: spread of the simplex's values
  initial_step        Nelder-Mead: edge of the first simplex; others: length of the first step
  max_iterations      at least 1
  max_evaluations     at least 1; objective calls
  memory              BOM_LBFGS: steps remembered, at least 1 (5 to 20 is usual)
*/
typedef struct BOptimizationOptions {
  BOptimizationMethod method;
  real64              gradient_tolerance;
  real64              step_tolerance;
  real64              value_tolerance;
  real64              initial_step;
  uint_large          max_iterations;
  uint_large          max_evaluations;
  uint32              memory;
} BOptimizationOptions;

/*
Summary: how a search ended.
Params:
  value          objective at the parameters returned
  gradient_norm  largest gradient component there; NaN for Nelder-Mead
  iterations     steps taken
  evaluations    objective calls made
  reason         the test that ended it
*/
typedef struct BOptimizationResult {
  real64            value;
  real64            gradient_norm;
  uint_large        iterations;
  uint_large        evaluations;
  BOptimizationStop reason;
} BOptimizationResult;

/*
Summary: real64 scratch elements blaze_optimization_minimize needs.
Returns: BMS_SUCCESS, or BMS_INVALID_ARGUMENT for a zero dimension, an unknown
  method, L-BFGS without memory, or a size that does not fit.
Errors: NULL pointers assert.
*/
extern NEXUS_NODISCARD BMathStatus blaze_optimization_minimize_workspace_count_get(uint_large dimension, const BOptimizationOptions *options,
                                                                                   uint_large *out_count);

/*
Summary: find a local minimum, starting from parameters.
Description:
  A local method: it claims a point where one of its tests holds, never a global
  minimum. Gradient methods share a strong Wolfe line search and only move
  downhill, so parameters always hold the best point accepted, also when the
  result is not success.
Params:
  parameters  dimension entries: the start in, the best point out
  workspace   real64 scratch, apart from parameters
  out_result  how the search ended
Returns: BMS_SUCCESS (reason gradient, step or simplex), BMS_LIMIT (a budget),
  BMS_ROUNDOFF (line search), BMS_NONFINITE (start value or gradient, or a
  Hessian), BMS_INVALID_ARGUMENT, BMS_WORKSPACE_TOO_SMALL, BMS_OVERLAP, or a
  callback's own status.
Errors: NULL pointers assert.
Ownership: every pointer is borrowed. No allocation.
Thread-safety: reentrant; callbacks run on the calling thread.
Complexity: per iteration O(n) for gradient descent, O(n m) for L-BFGS, O(n^2)
  for BFGS and Nelder-Mead, O(n^3) for Newton.
*/
extern NEXUS_NODISCARD BMathStatus blaze_optimization_minimize(const BOptimizationProblem *problem, const BOptimizationOptions *options,
                                                               real64 *parameters, real64 *workspace, uint_large workspace_capacity,
                                                               BOptimizationResult *out_result);

/*
Summary: the residuals of a least squares problem at parameters and, when asked, their Jacobian.
Params:
  out_residuals  residual_count entries
  out_jacobian   residual_count rows of dimension entries, or NULL; entry (i, j) is
                 the derivative of residual i by parameter j
Returns: BMS_SUCCESS; any other status ends the search and is returned from it.
  A non-finite residual or derivative marks a point the search backs away from.
*/
typedef BMathStatus (*BOptimizationResidualFunc)(const real64 *parameters, uint_large dimension, real64 *out_residuals, real64 *out_jacobian,
                                                 uint_large residual_count, void *user_data);

/*
Summary: how a least squares search chooses its steps.
  BOL_GAUSS_NEWTON          the linearized solution, shortened until it helps
  BOL_LEVENBERG_MARQUARDT   the linearized solution, damped towards steepest descent
*/
typedef enum BOptimizationLeastSquaresMethod {
  BOL_GAUSS_NEWTON,
  BOL_LEVENBERG_MARQUARDT
} BOptimizationLeastSquaresMethod;

/*
Summary: what to fit.
Params:
  residuals       required
  user_data       given to it
  dimension       parameters, at least 1
  residual_count  residuals, at least dimension
*/
typedef struct BOptimizationLeastSquaresProblem {
  BOptimizationResidualFunc residuals;
  void                     *user_data;
  uint_large                dimension;
  uint_large                residual_count;
} BOptimizationLeastSquaresProblem;

/*
Summary: how to fit; every field the method reads must be set.
Params:
  method              see BOptimizationLeastSquaresMethod
  gradient_tolerance  largest component of the gradient J'r accepted as flat
  step_tolerance      smallest movement worth continuing, relative to the largest
                      parameter or 1; zero turns the test off
  initial_damping     Levenberg-Marquardt: positive; 1e-3 near a good start, 1 far from one
  max_iterations      at least 1
  max_evaluations     at least 1; residual calls
*/
typedef struct BOptimizationLeastSquaresOptions {
  BOptimizationLeastSquaresMethod method;
  real64                          gradient_tolerance;
  real64                          step_tolerance;
  real64                          initial_damping;
  uint_large                      max_iterations;
  uint_large                      max_evaluations;
} BOptimizationLeastSquaresOptions;

/*
Summary: real64 scratch elements blaze_optimization_least_squares_solve needs.
Returns: BMS_SUCCESS, or BMS_INVALID_ARGUMENT for a zero dimension, fewer
  residuals than parameters, or a size beyond 2^31.
Errors: a NULL out_count asserts.
*/
extern NEXUS_NODISCARD BMathStatus blaze_optimization_least_squares_workspace_count_get(uint_large dimension, uint_large residual_count,
                                                                                        uint_large *out_count);

/*
Summary: find parameters that locally minimize half the sum of squared residuals.
Description:
  Each step solves the linearized problem by pivoted QR, so the normal equations
  are never formed. Levenberg-Marquardt scales its damping by the largest norm
  each Jacobian column has had and adjusts it by the gain ratio.
Params:
  parameters  dimension entries: the start in, the best point out
  out_result  value is half the sum of squares; gradient_norm the largest entry of J'r
Returns: as blaze_optimization_minimize, and BMS_SINGULAR when Gauss-Newton meets a
  rank-deficient Jacobian.
Errors: NULL pointers assert.
Ownership: every pointer is borrowed. No allocation.
Complexity: O(m n^2) per step; 2 m n + (m + n) n plus O(m + n) scratch.
*/
extern NEXUS_NODISCARD BMathStatus blaze_optimization_least_squares_solve(const BOptimizationLeastSquaresProblem *problem,
                                                                          const BOptimizationLeastSquaresOptions *options, real64 *parameters,
                                                                          real64 *workspace, uint_large workspace_capacity,
                                                                          BOptimizationResult *out_result);
