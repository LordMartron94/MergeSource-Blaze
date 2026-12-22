# Cache scalar probability laws independently of randomness

Repeated validation and normalization wasted work, while an embedded
generator would tie each law to one simulation. Blaze copies validated
parameters into opaque models, caches each normalizer and commits replacements
only after validation. Parameters and results follow the
[statistical precision rule (ADR 0007)](0007-owned-moments-and-real64-statistics.md).

## Consequences

A model needs allocation and destruction once. Independent callers supply
generators and rejection budgets to share a constant model without locks.
Discarding the spare Box-Muller variate costs extra draws and arithmetic
but avoids hidden mutable state. Nested budgets do not bound total generator
words, and exhaustion retains the source error. See
[scalar laws](../../ALGORITHMS.md#continuous-scalar-probability-models).
