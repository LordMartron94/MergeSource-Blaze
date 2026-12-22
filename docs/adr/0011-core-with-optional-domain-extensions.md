# Keep general mathematics in the core and link domains separately

A single growing header made every Blaze consumer depend on changes to
specialized domains. Each domain now has its own header, target, sources
and tests within Blaze so callers link only what they use while computation
stays in one repository. The core never depends on extensions.

## Consequences

Callers select additional headers and targets, including
[Color (ADR 0001)](0001-unified-color-value.md) and Noise. Moving
[Markov models (ADR 0002)](0002-owned-weighted-markov-model.md) and
[sequence models (ADR 0003)](0003-sparse-markov-context-automaton.md) to Processes
requires the `blaze_markov_*` prefix and a separate argument error to keep
the probability system within Statistics. Extensions share public matrix
layout validation and Nexus span and overlap checks.
