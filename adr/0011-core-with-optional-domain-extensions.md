# 0011. A mathematical core with optional domain extensions

## Status
*Proposed*

## Context and Problem Statement
Blaze is where computation belongs, and its roadmap adds statistics, processes, learning, signal processing and exact
arithmetic. Everything so far lived behind one header of roughly 28,000 lines and one shared library that nearly every
other library links.

## Decision Drivers
- The library most others depend on should change least (`STYLE_GUIDE.md § Dependability`).
- Mr. Hoorn wants all complex computation in one library, yet optional to import.
- The line should follow meaning, even where existing callers must then link something extra.

## Considered Options
- One core of general mathematics plus domain extensions in the same repository.
- Keep everything in one header and library.
- A separate library for fitted models and automatic differentiation.

## Decision Outcome
The core keeps general mathematics: numerics, vectors, matrices and their factorizations, sparse algebra, calculus,
polynomials, geometry, sampling and special functions. A domain lives in `extensions/<name>/`, with its own header
`blaze_<name>.h`, target `Blaze::<Name>`, sources and tests. The core never depends on an extension.

The extensions are colour, noise, statistics (which holds the probability system), processes (Markov), and optimization.
Learning, signal and exact arithmetic join when their first algorithms do.

Function names keep their system, so only Markov changes: its functions were in the `probability` system and would have
split one system across two libraries, so they are now `blaze_markov_*` with their own argument error.

### Pros and Cons of the Options
**Core plus extensions.** One repository, one set of conventions, and a consumer links only the domains it uses. It
costs more build targets, and a consumer must know which header holds what.

**One header and library.** Nothing to move and nothing to choose. Every consumer compiles and loads every domain, and
the header keeps growing with each roadmap batch.

**A separate learning library.** A clean boundary for models. It splits the computation Mr. Hoorn wants in one place and
adds a repository to keep in step.

## Consequences
- A consumer of colour or noise must include `blaze_color.h` or `blaze_noise.h` and link `Blaze::Color` or
  `Blaze::Noise`. Vision, Aether, Gaia, Ruleforge and Vertex Siege need this when they adopt this revision.
- Adopting it also needs a Nexus with `nexus_memory_ranges_overlap` and `nexus_memory_span_validate`, which replace
  private checks that extensions could not reach.
- `blaze_matrixnd_layout_validate` becomes public for the same reason.
- `blaze.janus` and `blaze.pactum` still describe the old layout.

## Framework Hook
Each extension is its own system with one public header; the core is its environment and knows nothing of it.

## Related Decisions
Related to [0001-unified-color-value](./0001-unified-color-value.md),
[0002-owned-weighted-markov-model](./0002-owned-weighted-markov-model.md) and
[0003-sparse-markov-context-automaton](./0003-sparse-markov-context-automaton.md), whose Markov functions are renamed
here.
