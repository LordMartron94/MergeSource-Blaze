# Let callers control gradual underflow

Flushing subnormals can substantially reduce latency in decaying filters
and Jacobi iterations, but it can also erase normal results that depend
on a subnormal intermediate. As with [fused arithmetic (ADR 0012)](0012-array-kernels-with-fixed-order-and-fused-mode.md),
Blaze leaves that choice explicit and preserves the caller’s environment.
Nexus supplies per-thread controls and runs pool jobs under the submitter’s
policy so scheduling cannot change the result.

## Consequences

A build flag would force the same choice on all consumers. The
[documented guarantees](../../ALGORITHMS.md) and reference tests assume
gradual underflow. Callers on x86 can opt into flushing through
`nexus_platform_denormal_policy_push`. The control has no effect elsewhere.
