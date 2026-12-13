# 0017. The caller owns the floating-point environment

## Status
*Proposed*

## Context and Problem Statement
Arithmetic on subnormal numbers is very slow on x86. A recursive filter whose input falls silent took 1.8 s instead
of 10 ms for a million samples, and the f32 Jacobi eigensystem of a full 100 by 100 matrix took nine times longer.
Flushing subnormals removes the cost and changes what arithmetic guarantees. Who decides?

## Decision Drivers
- Correct by default: the documented bounds rest on gradual underflow.
- Composability: the setting is thread state that other libraries in the process share.
- Real-time callers need predictable time.
- Parallel results must not depend on which thread computed them.

## Considered Options
1. Blaze flushes inside its own decaying loops, opt-out.
2. A build option.
3. Blaze preserves the environment; the caller opts in at run time, per thread.

## Decision Outcome
Option 3. Disabling gradual underflow changes numerical semantics, so it needs the caller's consent. The mechanism is
`nexus_platform_denormal_policy_push` with `NDP_PRESERVE`, `NDP_GRADUAL` or `NDP_FLUSH`, in Nexus because it concerns
every library. The Nexus thread pool runs jobs and loops under their submitter's setting. Blaze documents the
environment its guarantees assume and where flushing pays (`ALGORITHMS.md`).

### Pros and Cons of the Options
1. *Opt-out:* fast without being asked; silently loses values, including normal results that pass through a
   subnormal intermediate.
2. *Build option:* one setting for every caller of a shared library; cannot differ between threads.
3. *Opt-in:* correct and composable; a caller who does not know about subnormals pays for them.

## Consequences
The filter and the f32 Jacobi solver stay slow on decaying data until the caller flushes. Reference tests run with
gradual underflow. The control exists on x86 only; elsewhere the functions change nothing.

## Related Decisions
Related to [0012](./0012-array-kernels-with-fixed-order-and-fused-mode.md), which likewise makes a numerically
different mode explicit.
