# Blaze algorithms and use cases

Blaze provides domain-independent computational mathematics. It owns numerical
operations, probability models, statistical estimators, optimization, and related
algorithms. Applications own datasets, feature engineering, training pipelines,
hyperparameter orchestration, deployment, and domain semantics. Symbolic algebra,
SAT, SMT, and a Z3-like reasoning engine belong in a separate library.

This guide lists implemented algorithm families and explains when to choose them.
Exact signatures, scalar variants, ownership, and error contracts live in
[blaze.h](blaze.h). Each new implementation batch updates this guide and its
validation references. Planned work is listed separately at the end.

## Choosing an existing operation

| Problem | Implemented operation | When to use it | Important limits |
|---|---|---|---|
| Finite scalar arithmetic, interpolation, elementary/special functions | `blaze_numerics_*` | Shared numerical primitives; avoid local copies of constants or clamp/lerp functions | Use explicit `f32`/`f64` when precision is part of the ABI; integer overflow and conversion rules differ by operation |
| Complex arithmetic | `blaze_complex32_*`, `blaze_complex64_*` | Complex-valued intermediate calculations | Floating-point arithmetic; no arbitrary precision or symbolic expressions |
| Small vector operations | `blaze_vector2<type>_*`, `vector3`, `vector4` | Fixed-dimensional geometry and linear algebra | Signed intermediates must fit; large integer-to-real conversions can round |
| Small fixed square matrices | `blaze_matrix2<type>_*`, `matrix3`, `matrix4` | Transforms, bounded linear systems, fixed-size kernels | Floating solves/inversion use partial pivoting; success does not establish good conditioning |
| Runtime-sized rectangular matrix operations | `blaze_matrixnd<type>_*` | Borrowed, strided M-by-N arrays; rectangular products and transposes | No hidden allocation; shape, capacity, and alias contracts apply |
| General square systems, inverses, determinants | `blaze_matrixndf32_solve`, `blaze_matrixndf64_solve`, `_invert`, `_determinant_get` | Multiple right-hand sides, reusable caller workspace | Partial pivoting; no reusable factorization object yet; prefer solving to explicitly inverting |
| Polynomial evaluation and algebraic derivatives/integrals | `blaze_polynomial_*` | A polynomial is already available as coefficients | Coefficients are in ascending powers; Horner arithmetic can still suffer cancellation |
| Derivatives of callback functions | `blaze_calculus_differentiate*` | First/second numerical derivatives without a symbolic expression | Smoothness and step size matter; Richardson estimates are not certificates |
| Finite-interval integration | `blaze_calculus_integrate*` | Adaptive numerical integrals of callbacks | Embedded Gauss–Kronrod 7/15; split known discontinuities/narrow features; explicit budget and workspace |
| Scalar root solving | `blaze_calculus_root_find*` | Continuous scalar functions with a sign-changing bracket | Safeguarded secant/bisection; not symbolic solving, SMT, or an unconstrained nonlinear-system solver |
| Simple equal-interval extrapolation | `blaze_projection_extrapolate_<type>` | Batched average-change forecasts | Endpoint-based average change; no fitted stochastic time-series model |
| Quaternions and geometric transforms | `blaze_quaternion*`, `blaze_affine2*`, matrix transform families | Rotations, 2D affine mappings, camera/geometry calculations | Coordinate, composition, angle, and normalization conventions are documented in the header |
| Geometric queries | Rectangle, AABB, segment, ray, and triangle families | Containment, intersection, distance, and geometric computation | Numerical geometry; review boundary and degeneracy contracts for each query |
| Geometric sampling mappings | `blaze_samplingf*_*` | Map uniform inputs to disks, spheres, hemispheres, cones, or construct orthonormal bases | Caller supplies uniform variates; these are mappings, not an owned RNG |
| Color computation | `blaze_color_*` | Color-space conversions, perceptual differences, compositing, interpolation, gamut operations | Explicit white points and transfer functions; not every operation accepts out-of-gamut inputs |
| Procedural scalar/vector fields | `blaze_noise_*` | Perlin, improved Perlin, simplex, value, Voronoi/Worley, compositions, warps, tiled and N-dimensional fields | Noise is not an independent probability distribution or statistical sampling guarantee |
| Discrete stochastic trajectories | `blaze_probability_markov_model_*` | Finite first-order, time-homogeneous transition models | Relative unsigned counts; externally supplied RNG; empty rows absorb |
| Higher-order symbol sequences | `blaze_probability_markov_sequence_*` | Fixed N-symbol contexts, variable-order supported suffixes, and backoff | Explicit training/compilation; fixed terminals stop symbol generation |
| Independent-observation sample budgets | `blaze_probability_sample_count_estimate` | Fixed-sample Hoeffding bounds for one bounded mean/frequency | Independence required; does not establish a Markov mixing time |

## Scalar and storage conventions

`f32` and `f64` select fixed floating precision. Configurable `f` families use
Nexus's `f_real` or dispatch to fixed-width implementations. Relevant integer
families cover signed/unsigned fixed widths; consult the header for each family's
supported suffixes. Integer interpolation/magnitudes may return `real64` rather
than an integer. These conversions cannot preserve every 64-/128-bit integer.

Runtime matrix descriptors borrow typed scalar arrays and carry row/column counts,
row strides, and accessible capacity. Mathematical algorithms take caller-owned
workspace where a bounded scratch size is practical. Repeated evaluation and
sampling avoid allocations inside their numerical loops.

## Linear algebra, polynomials, and calculus

For a square system A*x=b, choose `_solve`; explicitly forming an inverse adds
work and generally worsens the numerical path. Existing floating solvers copy
into caller workspace and use partial pivoting. Singular systems and non-finite
arithmetic return explicit failure. Runtime `_workspace_count_get` reports storage
requirements in scalar elements. Padded matrix rows and multiple RHS columns are
supported. Matrix multiplication costs O(M*K*N); pivoted square elimination costs
O(N^3), with O(N^2 + N*R) solve workspace for R right-hand sides.

Polynomial evaluation uses O(K) Horner operations for K coefficients. Its derivative
and antiderivative routines are algebraic coefficient transformations. Use these
instead of finite differences or quadrature when the polynomial coefficients are
known. Numerical differentiation is appropriate for opaque callbacks; numerical
integration handles functions that are not supplied as polynomial coefficients.

The root finder requires a valid bracket. An iteration/evaluation limit, roundoff,
non-finite sample, or missing bracket is a failure state, not convergence. The
integration and differentiation results include estimated error and evaluation
counts; applications decide whether those estimates are adequate for their use.

Definitions and background: [LAPACK pivoted LU](https://www.netlib.org/lapack/explore-html/db/d04/group__getrf.html),
[GSL differentiation](https://www.gnu.org/software/gsl/doc/html/diff.html), and
[GSL integration](https://www.gnu.org/software/gsl/doc/html/integration.html).

Tests: `b_math_tests.c`, `b_vectors_tests.c`, `b_projection_tests.c`,
`b_numerics_tests.c`, `b_lerp_tests.c`, and `tests/math_reference.py`. The Python
reference suite compares actual Blaze calls with NumPy/LAPACK, SciPy, and mpmath;
its packages are test dependencies, never Blaze runtime dependencies.

## First-order Markov models

`BMarkovModel` is an opaque sparse directed graph. IDs are stable zero-based
indices. Each outgoing edge owns a positive `uint64` weight; a zero setter weight
removes that edge. A transition's theoretical probability is its weight divided
by the row's total. Checked totals prevent unsigned overflow. State/transition
getters return detached snapshots, not writable internal storage.

| Operation | Use case | Cost and numerical contract |
|---|---|---|
| `_state_new`, `_state_get` | Create states and inspect metadata | Amortized O(1) creation; O(1) lookup |
| `_transition_set`, `_transition_get` | Edit relative weights and inspect one edge | Set is O(row degree); cached cumulative `real64` bands rebuilt on mutation |
| `_train` | Count adjacent observed pairs | Independent calls represent independent sequences; invalid IDs reject before mutation; overflow reports completed pairs |
| `_sample` | Generate one possible future trajectory | Initial ID plus caller RNG; linear row sampling; successful calls allocate nothing; errors report completed prefix |
| `_distribution_predict` | Compute p0*P^n from one initial state | Deterministic sparse propagation; O(n*(S+T)) time and one S-entry scratch buffer |
| `_stationary_distribution_get` | Obtain a numerical stationary candidate | Lazy power iteration from uniform; tolerance controls TV(p,pP) residual, not distance to the true stationary set |
| `_mixing_time_get` | Obtain a sufficient worst-start transition count | Common-row-mass upper bound at geometric checkpoints; three S-entry buffers; explicit limit |

Empty rows are implicit absorbing self-transitions. Sampling repeats their state
without drawing randomness. Deterministic propagation preserves their probability
mass. RNG exhaustion leaves the completed output prefix valid and the suffix
untouched. Large counts stay exact as integers, but conversion to probabilities
has the resolution of `real64`; extremely small bands may contain no RNG draw.

For stationary analysis, lazy updates p <- (p+pP)/2 preserve stationary vectors
and avoid periodic oscillation in the solver. A small residual can nevertheless
occur far from equilibrium in a slowly mixing chain. Multiple stationary vectors
may exist. The solver does not assert uniqueness or use its residual as mixing
proof.

Mixing analysis instead propagates every start and bounds distance by
`1 - sum_j min_i P^n(i,j)` in exact arithmetic. A stationary vector is a convex
combination of these rows, so their common mass gives a worst-start bound without
trusting a stationary estimate. Checkpoints 0,1,2,4,... and the final budget give a
sufficient upper bound, not an exact minimum. A rounding allowance is included,
but results are numerical estimates, not formal interval certificates. Limit
failure says no bound was established within budget. Periodic chains or multiple
absorbing classes need not mix.

Definitions: [Cornell Markov-chain notes](https://www.cs.cornell.edu/courses/cs4850/2022sp/lectures/handouts/markov.pdf),
[Gaubert and Qu's contraction coefficients](https://www.cmap.polytechnique.fr/~gaubert/PAPERS/GaubertQuIEOTD14QuFinal.pdf).
Implementation decisions: [0002-owned-weighted-markov-model](adr/0002-owned-weighted-markov-model.md).

## Fixed and variable-order sequences

A `BMarkovSequenceModel` adds symbol IDs and context training around the same
probability primitive. It stores observed contexts with hash-indexed count slots
and immutable longest-proper-suffix links. It does not allocate the full S^N
state space. Training calls reset context, preserving record boundaries.

| Setting/operation | Use case | Contract |
|---|---|---|
| `BMSK_FIXED`, `max_order=N` | Exactly N preceding symbols influence the next symbol | Seeds need N symbols and an observed exact suffix; terminal contexts return an explicit completed-prefix result |
| `BMSK_VARIABLE` | Different histories need different context lengths | Longest suffix meeting `min_context_observations`; nonempty global frequencies are the final fallback |
| `max_order=0` | Independent categorical frequencies | History does not affect the distribution; symbol carrier states support unambiguous output |
| `_symbol_new` | Register application-owned words/actions/events | Stable symbol IDs; payload mapping remains outside Blaze |
| `_train` | Learn context-conditioned observed counts | Expected O(L*(min(N,L)+1)) with indexed updates; new contexts/edges may allocate |
| `_compile` | Freeze context selection into an ordinary `BMarkovModel` | Explicit allocation/construction phase; mutations invalidate compilation |
| `_next_distribution_get` | Inspect probabilities and the selected suffix length | One output probability per registered symbol; no RNG |
| `_sample` | Generate symbols from a seed | Allocation-free successful generation; RNG and terminal failures preserve prefix progress |
| `_engine_get`, `_context_state_get`, `_state_get` | Run existing deterministic/stationary/mixing analysis on composite states | Borrowed engine plus context/symbol translation; state IDs expire on mutation |

Retained history and selected backoff context are separate. A shorter selected
suffix does not discard the longer known history. Compilation includes this
context evolution, so one engine transition corresponds to one emitted symbol.
Fixed terminals become absorbing states for stopped-process analysis; repeated
composite self-loops do not fabricate repeated symbols.

Compilation may replicate broad fallback rows. Its use of the primitive's owned
row setters incurs a sum-of-squared-row-degrees construction cost. That cost is
outside indexed training and sampling. No smoothing or interpolation is inferred
from hard support-threshold backoff.

Definitions: [Hoffmeister and Zeugmann's variable-memory model](https://www-alg.ist.hokudai.ac.jp/~thomas/publications/fow06hz.pdf).
Decision: [0003-sparse-markov-context-automaton](adr/0003-sparse-markov-context-automaton.md).

## Independent empirical sample budgets

`blaze_probability_sample_count_estimate(epsilon, delta, &n)` computes
`ceil(log(2/delta)/(2*epsilon^2))`. It gives a sufficient fixed count for one
empirical frequency or bounded [0,1] mean of independent observations. It is not
a simultaneous bound for every category, a rule for optional stopping, or a bound
for correlated Markov observations. Accuracy 0.01 and failure probability 0.05
give 18,445 independent observations. The operation costs O(1), avoids forming
an overflowing `2/delta`, and rejects counts outside unsigned range.

Definition: [Duchi's Hoeffding notes](https://cs229.stanford.edu/extra-notes/hoeffding.pdf).

Tests for probability: `b_probability_tests.c`, `b_probability_analysis_tests.c`,
`b_probability_markov_sequence_tests.c`, and `tests/probability_reference.py`.
The C tests include analytical examples, exact RNG boundaries, prefix failures,
periodic/reducible chains, sparse high orders, and exhaustive direct-count backoff
checks. The Python suite checks actual Blaze propagation against NumPy matrix
powers, stationary vectors against LAPACK solves, mixing bounds against computed
total variation, and Hoeffding counts against Python's mathematical functions.

## Further computational batches — not implemented yet

Update this section as batches land; do not describe planned APIs as available.
The dependency order is:

1. Reusable dense factorizations: LU, QR, Cholesky, symmetric eigenanalysis, SVD,
   pseudoinverse, and sparse matrix operations.
2. Streaming/descriptive statistics, covariance/correlation, stable likelihood
   arithmetic, common probability distributions, and multivariate Gaussians.
3. General numerical optimization and least-squares machinery; PCA and regression;
   K-means/K-means++; Gaussian mixtures with regularized EM and explicit convergence.
4. Inference and information measures: confidence intervals, tests, resampling,
   KDE, Bayesian calculations, Monte Carlo/MCMC, HMMs, Kalman filtering, and
   numerical time-series operations.
5. Further independent computational estimators and optimization: density and
   hierarchical clustering, nearest neighbours, Naive Bayes, trees/ensembles,
   SVMs, constrained/global solvers, loss and evaluation functions.
6. Tensor operations and automatic differentiation; mathematical neural-network
   and optimization kernels that do not manage datasets or deployment.

Every nontrivial addition needs a mathematical definition and authoritative
references, assumptions, time/workspace complexity, numerical/convergence failure
contracts, analytical/property/stress tests, and differential checks against a
mature independent implementation where applicable. Benchmarks report measured
work and allocation costs separately from correctness validation. Label/sign
nonuniqueness is compared through mathematical invariants rather than byte equality.
