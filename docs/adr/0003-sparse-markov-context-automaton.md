# Compile observed Markov contexts into a sparse automaton

To keep the [first-order engine (ADR 0002)](0002-owned-weighted-markov-model.md)
independent of symbol history, Blaze trains a separate trie of observed
contexts and explicitly compiles its suffix transitions into that engine.
This avoids enumerating every possible history and lets generation and
analysis share a graph. Variable-order backoff selects the longest well-supported
suffix distribution while retaining the longest known history for the next step.

## Consequences

Compilation can duplicate broad fallback rows and repeated insertions make
construction quadratic in each row’s degree. Generation then allocates
nothing. Training or vocabulary changes invalidate borrowed engines and
compiled state IDs, while symbol IDs remain stable.

A fixed-order context without successors is absorbing for analysis.
Generation reports `CONTEXT_UNAVAILABLE` and the completed prefix so
self-loops cannot invent symbols. See [sequence examples](../../README.md).
