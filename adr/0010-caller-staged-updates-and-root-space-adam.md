# 0010. Caller-staged update kernels and root-space Adam state

## Status
Proposed — implementation draft for Mr. Hoorn to finalize.

## Context and Problem Statement
Blaze needs parameter-update kernels that training code elsewhere can drive.
Blaze must not own datasets, batches or schedules, a failed update must not
leave a half-written parameter vector, and Adam's textbook second moment
squares the gradient, which overflows long before the update itself does.

## Decision Drivers
- A failed numerical step commits nothing.
- No allocation on the update path.
- Finite large and tiny gradients must not overflow or vanish inside the state.
- Schedules, minibatches and stopping rules stay with the caller.

## Considered Options
1. In-place updates that can stop halfway, keeping v = E[g^2].
2. Caller-staged updates, keeping sqrt(v) and updating it with hypot.
3. An optimizer that owns the parameters, objective callback and schedule.

## Decision Outcome
Use option 2 under `blaze_optimization_*`. The stateless gradient step stages
into D caller scratch slots and Adam into 3D, then both commit by copy. Adam is
an opaque accumulator holding the two moments and an exact update count; the
learning rate is passed per call. The second moment is stored as its square
root, `root = hypot(sqrt(beta2)*root, sqrt(1-beta2)*g)`, which is the same
exponential average without ever forming g^2.

## Consequences
Callers keep the whole training policy and can apply their own schedules. A step
needs scratch three times the parameter size and one `hypot` per coordinate,
which is slower than squaring; no throughput claim is made until measured.
Callers that want `v` must square the returned root and can overflow doing so.
Kingma and Ba's convergence analysis is not implied by a successful step.
