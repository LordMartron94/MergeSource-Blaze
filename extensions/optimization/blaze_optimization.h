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
