# Blaze algorithms and use cases

Blaze provides domain-independent computational mathematics. It owns numerical
operations, probability models, statistical estimators, optimization, and related
algorithms. Applications own datasets, feature engineering, training pipelines,
hyperparameter orchestration, deployment, and domain semantics. Graphs belong in
Plexus; symbolic algebra, SAT, SMT and reasoning belong in Dianoia.

This guide lists implemented algorithm families and explains when to choose them.
Exact signatures, scalar variants, ownership, and error contracts live in
[blaze.h](blaze.h) and the extension headers below. Each new implementation batch updates this guide and its
validation references. Planned work is listed separately at the end.

## Core and extensions

The core holds general mathematics and depends only on Nexus. Each domain is an
extension with its own header and target; link only what you use. The core never
depends on an extension.
See [adr/0011](docs/adr/0011-core-with-optional-domain-extensions.md).

| Target | Header | Holds |
|---|---|---|
| `Blaze::Blaze` | `blaze.h` | Numerics, vectors, matrices, factorizations, spectral and sparse algebra, calculus, polynomials, geometry, sampling, special functions |
| `Blaze::Color` | `extensions/color/blaze_color.h` | Colour spaces, conversion and difference |
| `Blaze::Noise` | `extensions/noise/blaze_noise.h` | Noise fields and their composition |
| `Blaze::Statistics` | `extensions/statistics/blaze_statistics.h` | Descriptive statistics, probability distributions, sample budgets, inference, information measures, Monte Carlo, metrics |
| `Blaze::Processes` | `extensions/processes/blaze_processes.h` | Markov chains and their analysis, decision processes, semi-Markov and continuous time chains, hidden Markov and symbol sequence models, Kalman filtering, time series |
| `Blaze::Optimization` | `extensions/optimization/blaze_optimization.h` | Update kernels, minimizers, least squares, linear programming, annealing |
| `Blaze::Learning` | `extensions/learning/blaze_learning.h` | Regression, principal components, clustering, mixtures, neighbours, naive Bayes, trees and ensembles, support vector machines |
| `Blaze::Signal` | `extensions/signal/blaze_signal.h` | Fourier transforms, convolution, windows, filters, power spectra |
| `Blaze::Tensor` | `extensions/tensor/blaze_tensor.h` | Tensors, neural network kernels, reverse mode differentiation |
| `Blaze::Exact` | `extensions/exact/blaze_exact.h` | Integers of any size, fractions, number theory |

## Choosing an existing operation

| Problem | Implemented operation | When to use it | Important limits |
|---|---|---|---|
| Finite scalar arithmetic, interpolation, elementary/special functions | `blaze_numerics_*` | Shared numerical primitives; avoid local copies of constants or clamp/lerp functions | Use explicit `f32`/`f64` when precision is part of the ABI; integer overflow and conversion rules differ by operation |
| Complex arithmetic | `blaze_complex32_*`, `blaze_complex64_*` | Complex-valued intermediate calculations | Floating-point arithmetic; no arbitrary precision or symbolic expressions |
| Small vector operations | `blaze_vector2<type>_*`, `vector3`, `vector4` | Fixed-dimensional geometry and linear algebra | Signed intermediates must fit; large integer-to-real conversions can round |
| Small fixed square matrices | `blaze_matrix2<type>_*`, `matrix3`, `matrix4` | Transforms, bounded linear systems, fixed-size kernels | Floating solves/inversion use partial pivoting; success does not establish good conditioning |
| Operations on plain arrays | `blaze_kernel_*` | Dot products, sums, scaled additions, matrix-vector and matrix-matrix products where throughput matters | Fixed order of operations with identical bits on every path; `_fused` variants trade that for speed; one thread unless a pool is passed |
| Runtime-sized rectangular matrix operations | `blaze_matrixnd<type>_*` | Borrowed, strided M-by-N arrays; rectangular products and transposes | No hidden allocation; shape, capacity, and alias contracts apply |
| General square systems, inverses, determinants | `blaze_matrixndf32_solve`, `blaze_matrixndf64_solve`, `_invert`, `_determinant_get` | Multiple right-hand sides, reusable caller workspace | Partial pivoting; use reusable factors below for repeated right-hand sides; prefer solving to explicitly inverting |
| Reusable LU factors | `blaze_matrixnd_lu_factor*`, `_lu_solve*` | Repeated general square solves, rectangular elimination | Partial pivoting; packed in-place factors and zero-based pivot metadata |
| Pivoted Householder QR | `blaze_matrixnd_qr_factor*`, `_qr_apply*`, `_qr_solve*` | Full-column-rank least squares, rank estimates, orthogonal transforms | Caller rank cutoff; packed reflectors; underdetermined/minimum-norm problems require SVD |
| Cholesky factors and log determinants | `blaze_matrixnd_cholesky_factor*`, `_cholesky_solve*`, `_cholesky_log_determinant*` | SPD systems, covariance factors, Gaussian likelihoods | Explicit symmetry tolerance; no implicit regularization; nonpositive pivots fail |
| Triangular systems | `blaze_matrixnd_triangular_solve*` | Whitening, factor solves, multiple right-hand sides | Lower/upper, transpose, and unit-diagonal modes; in-place RHS |
| Symmetric eigendecomposition | `blaze_matrixnd_eigen_symmetric*` | Real symmetric modes, covariance eigensystems, spectral analysis | Cyclic Jacobi; ascending eigenvalues; explicit sweep limit and off-diagonal tolerance |
| Singular value decomposition | `blaze_matrixnd_svd*` | Rank inspection, low-rank reconstruction, principal components | Thin one-sided Jacobi; rectangular inputs; descending singular values; no normal equations |
| Moore–Penrose pseudoinverse | `blaze_matrixnd_pseudoinverse*` | Minimum-norm/rank-deficient systems, truncated inversion | Explicit relative cutoff; unrepresentable arithmetic fails; factor solves are preferable when applicable |
| Sparse real matrix products | `blaze_sparse_csr_validate*`, `_multiply*`, `_product_size_get*`, `_product*` | Large matrices with few stored entries; batched sparse/dense or sparse/sparse multiplication | Canonical sorted CSR; caller storage/scratch; explicit zeros retained in structural products |
| Sparse iterative systems | `blaze_sparse_csr_solve*` | CG for SPD operators; BiCGSTAB for nonsymmetric operators | Caller initial guess, tolerances, and budget; true residual checked; no hidden preconditioner |
| Streaming/mergeable descriptive moments | `blaze_statistics_moments_*` | Online mean, variance/deviation, skewness, kurtosis; combine independent shards | Owned real64 state; explicit maximum order and bias/denominator conventions; atomic updates |
| Buffer mean and order statistics | `blaze_statistics_mean*`, `_quantiles*`, `_median*`, `_mode*` | Numerical summaries, empirical percentiles, exact-value frequencies | real64 output/accumulation for either input precision; type-7 quantiles; finite inputs only |
| Covariance and correlation | `blaze_statistics_covariance*` | Covariance factors, Gaussian estimation, PCA inputs, variable relationships | Rows are observations; real64 symmetric output and means; explicit ddof; constant correlations rejected |
| Log-domain normalization | `blaze_numerics_log_sum_exp*` | Likelihood sums, mixture responsibilities, stable normalizers | Max shift and compensated sum; explicit empty/infinity/NaN semantics |
| Regularized gamma/beta functions | `blaze_numerics_gamma_regularized*`, `_beta_regularized*` | Distribution CDFs, incomplete-integral probabilities, inference | Explicit recurrence tolerance/budget; diagnostics are not certified errors; complement tail can lose relative accuracy |
| Stable scalar log kernels | `blaze_numerics_log_beta*`, `_log1p_minus_x*` | Beta normalizers and cancellation-sensitive likelihood terms | Positive beta shapes; bounded Taylor kernel near zero; native exponent-range limits |
| Centered likelihood kernels | `blaze_numerics_gamma_log_kernel*`, `_beta_log_kernel*`, `_log_ratio*` | Gamma/Poisson likelihoods, beta/F normalizers, close scaled arguments | Centered deviance avoids large near-mode cancellation; explicit recurrence/arithmetic limits |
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
| Scalar probability distributions | `blaze_probability_distribution_*` | Densities/log likelihoods, complementary CDFs, quantiles, random variates | 18 continuous/count families; cached owned parameters; external RNG; explicit arithmetic and iteration limits |
| Correlated Gaussian vectors | `blaze_probability_multivariate_normal_*` | Repeated multivariate likelihoods, correlated simulation, Gaussian component kernels | SPD covariance; cached Cholesky; fixed dimension; caller scratch and explicit range failures |
| Weighted categorical choices | `blaze_probability_categorical_*` | Independently mutable unsigned relative weights; stochastic decisions and mixture-component selection | Positive checked uint64 total; cached real64 cumulative bands; finite RNG resolution |
| Discrete stochastic trajectories | `blaze_markov_model_*` | Finite first-order, time-homogeneous transition models | Relative unsigned counts; externally supplied RNG; empty rows absorb |
| Higher-order symbol sequences | `blaze_markov_sequence_*` | Fixed N-symbol contexts, variable-order supported suffixes, and backoff | Explicit training/compilation; fixed terminals stop symbol generation |
| Independent-observation sample budgets | `blaze_probability_sample_count_estimate` | Fixed-sample Hoeffding bounds for one bounded mean/frequency | Independence required; does not establish a Markov mixing time |
| Parameter updates from a gradient you already have | `blaze_optimization_gradient_step`, `blaze_optimization_adam_*` | Caller-driven training loops: plain/stochastic gradient descent and Adam | One step only; no convergence test, schedule or objective evaluation |
| Local minimization and curve fitting | `blaze_optimization_minimize`, `blaze_optimization_least_squares_solve` | A function or residuals Blaze can call | Local minima only; explicit budgets |
| Linear programs; heuristic search | `blaze_program_linear_solve`, `blaze_annealing_minimize` | Linear objective and constraints; any state with propose and apply callbacks | Dense simplex, no integer variables; annealing gives no optimality guarantee |
| Fitted models | `blaze_regression_*`, `blaze_pca_*`, `blaze_cluster_*`, `blaze_mixture_*`, `blaze_neighbors_*`, `blaze_bayes_*`, `blaze_tree_*`, `blaze_svm_*` | Regression, dimension reduction, clustering and classification on arrays | Data preparation and model selection stay with the caller |
| Tests, information, simulation, model quality | `blaze_inference_*`, `blaze_information_*`, `blaze_montecarlo_*`, `blaze_metrics_*` | Hypothesis tests, intervals, resampling, entropy, sampling, scores | Assumptions of each test are the caller's to check |
| State estimation and time series | `blaze_hmm_*`, `blaze_kalman_*`, `blaze_series_*` | Hidden states, noisy linear systems, smoothing, autocorrelation | Models are given or fitted to local optima |
| Chains and decision processes | `blaze_chain_*`, `blaze_mdp_*`, `blaze_semimarkov_*`, `blaze_ctmc_*` | Long-run behaviour, hitting times, optimal policies | Dense matrices for chain analysis |
| Signals | `blaze_fourier_*`, `blaze_convolution_*`, `blaze_window_*`, `blaze_filter_*`, `blaze_spectrum_*` | Spectra, filtering, convolution | One dimension |
| Tensors and differentiation | `blaze_tensor_*`, `blaze_network_*`, `blaze_tape_*` | Broadcasting operations, network kernels, gradients | `real64`, central processor only |
| Exact integers and fractions | `blaze_integer_*`, `blaze_rational_*`, `blaze_fraction_*`, `blaze_number_*` | Results that must not round or overflow | Run time depends on the values, so unsuitable for secret data |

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

## Floating-point environment

Blaze never changes the calling thread's floating-point environment. Its error
bounds and failure statuses assume IEEE 754 round-to-nearest with gradual
underflow, and it is not built with `-ffast-math`.

Flushing subnormals to zero is the caller's choice, made per thread through Nexus:

```c
uint32 previous = nexus_platform_denormal_policy_push(NDP_FLUSH);
/* the loop whose values decay */
nexus_platform_denormal_policy_pop(previous);
```

`NDP_GRADUAL` turns gradual underflow back on inside such a region and
`NDP_PRESERVE` changes nothing. Work that Blaze hands to a Nexus thread pool
runs under the submitter's setting. Flushing changes results: two different
normal numbers can subtract to zero, and a subnormal intermediate is lost even
when the final result would be normal.

It matters for speed only where values decay into the subnormal range. Measured
on an i7-12650H (Xen), one core, 2026-12-13:

| Work | Gradual underflow | Flush to zero |
|---|---|---|
| Fourth order Butterworth over 10^6 samples that fall silent | 1.8 s | 10 ms |
| f32 Jacobi eigensystem, 100 by 100, full rank | 90 ms | 9.7 ms |
| f64 Jacobi eigensystem; the Householder routines | no difference | no difference |

For a filter, set the policy around the loop over blocks rather than around each
sample: setting and restoring it costs about 16 ns. See
[ADR 0017](docs/adr/0017-callers-own-the-floating-point-environment.md).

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
Implementation decisions: [0002-owned-weighted-markov-model](docs/adr/0002-owned-weighted-markov-model.md).

## Reusable dense factors

The `blaze_matrixnd_*f32` and `*f64` factor operations reuse `BMatrixNdf32` /
`BMatrixNdf64` views. Unsuffixed dispatch uses the caller's `f_real` precision.
They allocate nothing. Logical entries are modified in place while row padding
is preserved. Preserve a separate input copy when the original matrix is needed.

LU stores U on/above the diagonal and strict-lower unit-L multipliers below it.
`pivots[k]` is the row swapped with k; applying the swaps gives P*A=L*U.
Rectangular factors are supported, while the reuse solve requires square factors.
Exact zero pivots return `BMS_SINGULAR`; there is no absolute small-pivot cutoff.

Pivoted QR stores R and Householder tails in the same matrix, tau separately,
and a column permutation such that A[:,permutation]=Q*R. `_qr_apply` applies Q
or Q^T without materializing it; an identity RHS constructs Q explicitly.
Trailing column norms are recomputed to avoid cancellation from norm downdates.
Reflectors use scaled application and ratio-based construction to reduce
avoidable overflow. A user cutoff classifies numerical rank from R diagonals;
this is not an exact algebraic rank certificate. Full-rank least squares needs
M*R+N scratch elements and commits its separate N-by-R output only on success.
Rank-deficient/underdetermined minimum-norm problems belong to the SVD path.

Cholesky checks symmetry relative to the largest absolute input entry, then uses
the lower triangle as authoritative input. It returns lower L with A=L*L^T and
zeros the upper triangle. Nonpositive pivots return
`BMS_NOT_POSITIVE_DEFINITE`; the operation does not silently add diagonal noise.
Its log determinant is twice a compensated sum of logarithms, avoiding a direct
product that could overflow or underflow.

All descriptors, metadata capacities, overlaps, and non-finite logical values
are checked before numerical mutation. Numerical factorization/in-place-solve
failure can leave partial buffers; discard them. Argument-validation failures
leave numerical outputs unchanged. Existing one-shot solves retain their prior
transactional output behavior. Factors can be shared read-only with separate RHS
and scratch storage. Factor construction is O(M*N*min(M,N)) for LU/QR and O(N^3)
for Cholesky; repeated square solves cost O(N^2*R). LU and Cholesky work in panels
of 24 columns and update the rest with the fused kernel product, which needs about
65 KiB of stack; LU factors are bit for bit those of the column-by-column method.

Tests: `tests/b_matrixnd_factor_tests.c` in both caller-precision settings and
`tests/factor_reference.py`. Checks include reconstruction, orthogonality,
permutations, least-squares normal residuals, SPD factors/log determinants,
multiple RHS, padding, extreme scales, rank deficiency, invalid metadata, and
non-finite inputs, compared with NumPy and SciPy/LAPACK.
See [0004-reusable-dense-factorizations](docs/adr/0004-reusable-dense-factorizations.md),
[LAPACK LU](https://www.netlib.org/lapack/explore-html/db/d04/group__getrf.html),
[Householder QR](https://www.netlib.org/lapack/explore-html/d0/da1/group__geqrf_gade26961283814bb4e62183d9133d8bf5.html),
and [Cholesky](https://www.netlib.org/lapack/explore-html/d2/d09/group__potrf_ga84e90859b02139934b166e579dd211d4.html).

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
Decision: [0003-sparse-markov-context-automaton](docs/adr/0003-sparse-markov-context-automaton.md).

## Independent empirical sample budgets

`blaze_probability_sample_count_estimate(epsilon, delta, &n)` computes
`ceil(log(2/delta)/(2*epsilon^2))`. It gives a sufficient fixed count for one
empirical frequency or bounded [0,1] mean of independent observations. It is not
a simultaneous bound for every category, a rule for optional stopping, or a bound
for correlated Markov observations. Accuracy 0.01 and failure probability 0.05
give 18,445 independent observations. The operation costs O(1), avoids forming
an overflowing `2/delta`, and rejects counts outside unsigned range.

Definition: [Duchi's Hoeffding notes](https://cs229.stanford.edu/extra-notes/hoeffding.pdf).
It belongs to `Blaze::Statistics`; `extensions/statistics/tests/b_probability_sample_tests.c` and
`statistics_reference.py` check it.

Markov tests live in `extensions/processes/tests/`: `b_markov_tests.c`,
`b_markov_analysis_tests.c`, `b_markov_sequence_tests.c`, and `markov_reference.py`.
The C tests include analytical examples, exact RNG boundaries, prefix failures,
periodic/reducible chains, sparse high orders, and exhaustive direct-count backoff
checks. The Python suite checks actual Blaze propagation against NumPy matrix
powers, stationary vectors against LAPACK solves, and mixing bounds against
computed total variation.

## Spectral decompositions

`blaze_matrixnd_eigen_symmetric*` computes a real symmetric eigensystem with
cyclic Jacobi rotations. It checks symmetry relative to the largest input entry;
zero symmetry tolerance requires equality before scaling. The lower triangle is
authoritative. Its stopping residual is the maximum off-diagonal working entry
divided by the largest original entry. This controls a backward-error proxy,
not relative accuracy of tiny eigenvalues or a certified forward error. Values
are ascending; vector columns form an orthonormal basis. Repeated eigenvalues
allow different equally valid bases. General nonsymmetric eigensystems are not
implemented by this operation.

`blaze_matrixnd_svd*` returns thin U, descending nonnegative singular values, and
V-transpose for any nonempty real rectangular matrix. It uses one-sided cyclic
Jacobi rotations on a tall workspace copy, transposing wide inputs internally,
and each sweep takes the longest remaining column first.
It does not form A-transpose*A. The stopping residual is maximum absolute
normalized column correlation. Caller tolerance and maximum sweeps are explicit;
zero/orthogonal inputs can succeed with zero sweeps. Exactly zero columns receive
an orthonormal completion. Rotated subnormal columns are deflated once normal
relative precision is exhausted; untouched tiny orthogonal columns are retained.
Norm overflow or an unrepresentable rotation can still fail: this native,
unscaled implementation does not promise relative accuracy across every finite
input's exponent range. SVD signs and bases of repeated values are unspecified.

`blaze_matrixnd_pseudoinverse*` composes SVD with a caller relative cutoff.
Positive cutoff discards s/s_max <= cutoff; zero retains every nonzero mode,
including ratios too small to represent. Exponent-scaled products avoid first
forming an overflowing reciprocal. The result is the pseudoinverse of the
retained model. Cancellation and final-sum overflow remain possible. Choose
QR for full-column-rank least squares or a factor solve for nonsingular square
systems; use a pseudoinverse when its minimum-norm/truncation semantics matter.

All operations use strided borrowed views and explicit caller scratch. Count
queries report scalar elements with checked size arithmetic. Output matrices,
values, and scratch must be mutually disjoint; final outputs can alias input
after copying. Output padding is preserved. Final outputs commit only on success;
scratch may change on failure. Diagnostics record completed sweeps and the last
working residual once iteration begins. A limit is a failure, never an implicit
convergence claim. Work per sweep is O(N^3) for symmetric eigen iteration and
O(M*N*min(M,N)) for SVD. Scratch is O(N^2) and O(M*N+min(M,N)^2), respectively.

Definitions and background: [LAPACK Jacobi SVD](https://www.netlib.org/lapack/explore-html/d9/deb/group__gesvj.html),
[Jacobi eigenvalue algorithm](https://www.cs.cornell.edu/courses/cs6210/2025fa/lec/2025-11-05.html).
Decision: [0005-native-jacobi-spectral-kernels](docs/adr/0005-native-jacobi-spectral-kernels.md).
Validation: `b_matrixnd_spectral_tests.c` builds in both configurable precisions;
`tests/spectral_reference.py` compares actual exported f32/f64 kernels with
NumPy/SciPy, using reconstruction, orthogonality, singular/eigenvalue comparisons,
Moore–Penrose identities, repeated/rank-deficient/zero matrices, padded views,
wide exponent ranges, aliasing, and failure-output invariants. Python libraries
remain test dependencies only.

### Householder routines

`blaze_matrixnd_eigen_symmetric_tridiagonal*` (tridiagonal reduction and
implicit QL), `blaze_matrixnd_svd_bidiagonal*` (bidiagonal reduction and
implicit QR, after a QR factorization when one side is at least twice the other)
and `blaze_matrixnd_pseudoinverse_bidiagonal*` are several times faster than the
Jacobi routines and take no tolerance or sweep count.

The trade-off is accuracy. Their errors are small relative to the largest
eigenvalue or singular value, about the precision's epsilon times it, so values
far below it keep few digits. Jacobi usually keeps more on graded matrices.
Choose Jacobi when small values matter, these when speed does. Both have their
own workspace count queries.

Milliseconds, f64, i7-12650H (Xen), one core, clang `-O3`, 2026-12-13:

| Problem | Jacobi | Householder, native | Householder, OpenBLAS build |
|---|---|---|---|
| Eigensystem, 100 | 12 | 2.0 | 1.7 |
| Eigensystem, 300 | 337 | 37 | 17 |
| SVD, 200 by 200 | 58 | 18 | 12 |
| SVD, 1000 by 100 | 40 | 14 | 11 |

Validation: `b_matrixnd_dense_tests.c` in both precisions.

## Sparse linear algebra

`BSparseCsrConstf32/f64` and writable `BSparseCsrf32/f64` borrow compressed
sparse row arrays. The representation has positive dimensions, `rows+1`
`size_t` row offsets, zero-based `uint32` column indices, and native scalar
values. Each row has strictly ascending unique columns. Empty rows and zero
stored entries are valid; explicit zero values can be stored. Layout/structure
and finite-value validation costs O(rows+entries). Views own no memory and
impose no allocation or insertion policy on applications.

Use `_multiply` for a CSR matrix or its transpose times one or more dense
strided right-hand sides. One-column views perform matvecs. Products preserve
output padding and require disjoint writable storage. `_product_size_get`
counts the symbolic sparse-by-sparse pattern using caller markers. `_product`
then uses row accumulators and touched-column indices, sorting each output
row through Nexus's existing allocation-free introsort. Entries that cancel to
zero stay in the symbolic pattern; no hidden value-dependent drop tolerance
changes capacity requirements. Work follows structural multiplication paths,
plus touched-row sorting, rather than scanning a full output matrix per row.
Insufficient capacity precedes writes; arithmetic failure can leave partial
product arrays that must be discarded.

`_solve` takes CG or BiCGSTAB, a caller initial solution, tolerances, an iteration
budget, and caller scalar scratch (4*N or 7*N elements). CG assumes symmetry and
positive definiteness; it detects nonpositive search curvature but does not
certify the operator's mathematical class. BiCGSTAB allows nonsymmetric systems
but can break down. Both stop only after a fresh sparse matvec verifies
`norm(b-A*x) <= max(atol, rtol*norm(b))`. Every committed iterate has a verified
true residual; a limit/breakdown preserves that iterate and its diagnostics.
Validation failures leave outputs untouched. Exact initial guesses can succeed
with zero iterations. Native dot-product overflow/underflow returns an explicit
failure. No conditioning guarantee or implicit preconditioning is provided.

True-residual replacement adds matvec work compared with recursive-only
stopping. This is a deliberate correctness/throughput tradeoff for the initial
baseline, recorded in [0006-borrowed-csr-and-verified-iterates](docs/adr/0006-borrowed-csr-and-verified-iterates.md).
Per-iteration work is O(rows+entries), scratch O(rows), and there is no allocation
inside multiplication, accumulation, sorting, or solver loops.

Background: [Templates for the Solution of Linear Systems](https://netlib.org/templates/templates.pdf),
[SciPy CG contract](https://docs.scipy.org/doc/scipy/reference/generated/scipy.sparse.linalg.cg.html),
[SciPy BiCGSTAB contract](https://docs.scipy.org/doc/scipy/reference/generated/scipy.sparse.linalg.bicgstab.html).
Validation: `b_sparse_tests.c` builds in both configurable precisions;
`tests/sparse_reference.py` checks actual exported kernels against SciPy CSR
products and iterative solvers, independent true residuals, analytical systems,
canonical patterns, empty rows, malformed metadata, capacities, and breakdown.

## Descriptive and streaming statistics

`BStatisticsMoments` owns an opaque fixed-size real64 accumulator. Choose order
1 for means, 2 for variance/deviation, 3 for skewness, or 4 for kurtosis. Welford
updates and Pébay pairwise merge formulas retain centered sums rather than
subtracting large raw powers. Add/merge allocate nothing and commit only after
all requested moments are finite and even central sums remain nonnegative.
Order selection matters: a fourth central sum can overflow while variance is
still representable. Count overflow returns a limit without changing state;
integer counts remain exact, while real64 denominators round above 2^53.

`blaze_statistics_moments_add_many` appends an array at once, about six times
faster than adding one value at a time (10^7 values to order 4: 34 ms against
200 ms). It takes the array's own central sums by a corrected two-pass method
and merges them, so the last bits differ from one-by-one addition.

The snapshot contains count, extrema, mean, and unnormalized central sums.
It is detached and cannot mutate the accumulator. Mean-only updates/merges can
use weighted arithmetic when the difference between finite means overflows.
Raw centered sums remain unscaled: overflow can fail even if a divided moment
would fit; underflow and large offsets can erase small terms. Welford is more
stable than raw-sum subtraction, not a forward-error guarantee. A nonzero
second moment with a zero fourth sum is an explicit kurtosis roundoff failure.

Variance is M2/(n-ddof): choose zero for population and one for the conventional
sample estimate. Skewness uses the Fisher-Pearson standardized third moment;
the corrected coefficient requires n>=3. Kurtosis can be Pearson (normal
reference three) or excess (normal reference zero); its sample correction needs
n>=4. These corrections do not establish independence or make every ratio an
unbiased estimator for every underlying process. Empty/insufficient samples and
undefined constant-sample skewness/kurtosis return explicit errors.

Buffer `mean`, `quantiles`, `median`, and `mode` accept contiguous f32/f64 input
and produce real64 outputs. Type-7 quantiles use h=(n-1)*q and convex interpolation
between adjacent sorted observations; endpoints select extrema and q=0.5 gives
the usual median. Up to 16 quantiles select only the ranks they need, in expected
O(n) time; more than that, and the mode, sort with Nexus introsort in O(n log n).
The exact numeric mode breaks ties by smallest value; this is distinct from
estimating a continuous density's mode. All use n real64 caller scratch entries. Buffer means use O(n) time and O(1) scratch. Nonfinite values
are rejected; there is no missing-value/data-cleaning policy in Blaze.

`covariance` accepts a strided matrix of observations, computes real64 column
means and a symmetric real64 covariance or Pearson correlation matrix, and uses
D*(D+1)/2+2*D real64 caller scratch entries. Centered updates accumulate only a
packed lower triangle. Correlation rejects constant variables, uses an exact
unit diagonal, and clips rounding excursions to [-1,1]. It is neither a test of
significance nor a positive-definiteness certificate. Work is O(M*D^2), scratch
O(D^2). Matrix/mean outputs commit together only on success; padding is preserved.

No numerical loop allocates. Streaming objects allocate once at creation;
buffer operations borrow caller storage. API design:
[0007-owned-moments-and-real64-statistics](docs/adr/0007-owned-moments-and-real64-statistics.md).
Definitions: [Pébay's Sandia moment/merge report](https://www.sandia.gov/research/publications/details/formulas-for-robust-one-pass-parallel-computation-of-covariances-and-arbitr-2008-09-01/),
[SciPy skewness](https://docs.scipy.org/doc/scipy/reference/generated/scipy.stats.skew.html),
[SciPy kurtosis](https://docs.scipy.org/doc/scipy/reference/generated/scipy.stats.kurtosis.html).
Validation: `extensions/statistics/tests/b_statistics_tests.c` builds in both configurable precisions;
`extensions/statistics/tests/statistics_reference.py` checks actual calls against NumPy/SciPy, analytical
moments, merge partitions, exact count overflow, extrema, quantiles/mode ties,
covariance/correlation, padded views, extreme endpoints, and failure outputs.

## Special functions and log-domain arithmetic

`log_sum_exp` computes log(sum(exp(x_i))) by subtracting the maximum and
leaving one maximum term implicit, renormalizing Neumaier compensation, and
retaining its low part through log1p, rather
than rounding that part away before taking the logarithm. This preserves tails
smaller than one ulp of the shifted sum in either input order. Use it for likelihood mixtures and normalization
when direct exponentiation would overflow or underflow. Negative infinity is a
zero term; empty/all-negative-infinity inputs return negative infinity. Positive
infinity returns positive infinity after checking every input for NaN. NaN is a
failure. These extended-real successes are intentional. Work is O(n), scratch
O(1), with no allocation. The shared infinity constants and NaN classifiers
live in Blaze numerics rather than being repeated in consumers.

`log_beta` computes log(B(a,b)) for positive shapes without forming gamma
products or subtracting huge lgamma values. Recurrences shift small shapes to
at least eight; log-ratio Stirling arithmetic then handles the normalizer.
`log1p_minus_x` evaluates log(1+x)-x using a bounded Taylor series near zero,
avoiding cancellation in gamma log-prefactors. Its result may round to zero
when the true quadratic term is below the floating range.

`gamma_regularized` returns P(a,x)=gamma(a,x)/Gamma(a) and its upper complement.
It selects a lower positive series when x-a<1 and a modified Lentz upper
continued fraction otherwise. Near x=a the log-prefactor uses the stable
log1p-minus-x kernel and a Stirling correction. `beta_regularized` returns
I_x(a,b)=B_x(a,b)/B(a,b) and its complement, using symmetry and modified Lentz
iteration with centered log-kernel normalization. Endpoints and the beta
symmetry case a=b,x=0.5 are exact. Both have explicit
native f32/f64 arithmetic, caller tolerance/budgets, O(budget) time,
and O(1) scratch. No numerical loop allocates.

The shared likelihood kernels expose log(x^a*exp(-x)/Gamma(a)) and
log(x^a*(1-x)^b/B(a,b)). Near their modes, centered log1p-minus-x deviances,
fused residuals, compensated shape sums, and Stirling corrections retain
values that raw differences of enormous logarithms would erase. The beta CDF
reuses this kernel. If both beta shapes cannot represent unit recurrence
increments, the iterative path returns roundoff rather than accepting
coefficient stagnation; the exact symmetry case remains available. `log_ratio`
uses log1p near equal positive inputs and logarithm differences elsewhere,
retaining a finite logarithm when the quotient overflows or underflows. Shared
quiet-NaN constants support explicit failure callbacks without generating a
new invalid arithmetic operation.

Recurrence update diagnostics are not probability error certificates. The
complementary probability is formed by subtraction and can lose relative
accuracy near zero; large-shape beta prefactors can suffer cancellation.
Very large shapes may exhaust the budget or native arithmetic range; a uniform
asymptotic backend is not part of this initial implementation. Probability
outputs commit together only on success. A limit, unrepresentable arithmetic,
or excessive departure from probability bounds is an explicit failure, and
the last recurrence diagnostics remain available. No silent convergence is
inferred from a loop ending.

Background: [DLMF Stirling expansion](https://dlmf.nist.gov/5.11),
[incomplete gamma continued fractions](https://dlmf.nist.gov/8.9),
[incomplete beta](https://dlmf.nist.gov/8.17),
[computational methods and limitations](https://dlmf.nist.gov/8.25), and
[SciPy log-sum-exp](https://docs.scipy.org/doc/scipy/reference/generated/scipy.special.logsumexp.html).
Validation: `b_numerics_special_tests.c` builds in both configurable precisions;
`tests/numerics_special_reference.py` compares actual exported calls with SciPy
and mpmath, including analytical endpoints, complement identities, extreme
log-beta shapes, cancellation-sensitive logarithms, extended reals, and
transactional failure outputs.

## Continuous scalar probability models

`BProbabilityDistribution` owns validated real64 parameters and cached log
normalizers. Use `_create`, `_parameters_set`, `_descriptor_get`, and `_destroy`
for the model lifecycle. Setters validate a replacement before committing; the
getter returns a detached configuration. Shared const models can serve independent
simulations with separately supplied Nexus generators. There is no stored RNG,
spare normal variate, or allocation on the successful evaluation/sampling path.
See decision [0008-owned-scalar-probability-models](docs/adr/0008-owned-scalar-probability-models.md).

| Kind | Parameters and support | Typical numerical use |
|---|---|---|
| Normal | mean, positive standard deviation; real line | Gaussian noise, residual likelihoods |
| Uniform | finite minimum < maximum; closed interval | Bounded stochastic inputs |
| Exponential | positive rate; x >= 0 | Memoryless waiting times |
| Lognormal | log-space mean and positive log-space deviation; x > 0 | Positive multiplicative variation |
| Gamma | positive shape and scale; x >= 0 | Positive waiting times, conjugate calculations |
| Beta | positive alpha and beta; 0 <= x <= 1 | Proportions and bounded prior densities |
| Student t | positive degrees of freedom and scale, finite location; real line | Heavy-tailed residuals, mean inference |
| Chi-squared | positive degrees of freedom; x >= 0 | Quadratic Gaussian forms, variance inference |
| F | positive numerator and denominator degrees of freedom; x >= 0 | Variance ratios |
| Cauchy | finite location, positive scale; real line | Heavy tails without finite mean/variance |
| Weibull | positive shape and scale; x >= 0 | Survival and reliability calculations |
| Laplace | finite location, positive scale; real line | Absolute-deviation residual models |
| Logistic | finite location, positive scale; real line | Smooth symmetric heavy-tailed likelihoods |

Normal has density `exp(-z*z/2)/(sigma*sqrt(2*pi))`, with
`z=(x-mu)/sigma`. Gamma has density `x^(a-1)*exp(-x/s)/(Gamma(a)*s^a)`;
beta has `x^(a-1)*(1-x)^(b-1)/B(a,b)`. Student t uses the location/scale
transform of its standard degrees-of-freedom law; chi-squared is Gamma(df/2,2),
and F is the ratio of independent normalized chi-squared variables. Exponential
uses a **rate**, whereas gamma and Weibull use a **scale**. Lognormal parameters
describe log(X), not the arithmetic mean/deviation of X. These conventions match
the corresponding [SciPy continuous laws](https://docs.scipy.org/doc/scipy/reference/stats.html#continuous-distributions).

`_log_density` is preferable for likelihoods. Density is zero outside support,
with log zero equal to negative infinity. Singular endpoint densities return
positive infinity when mathematically appropriate; an unrepresentable finite
density instead fails explicitly. NaN observations are rejected. Complementary
CDF outputs are `P(X<=x)` and `P(X>x)`; infinite observations use limiting values.
The recurrence tolerance controls updates, not a certified probability error.
Gamma/beta backend restrictions from the preceding section still apply.

`_quantile` takes absolute/relative **coordinate** tolerances, a total evaluation
budget, and a separate CDF recurrence budget. Elementary inverse transforms are
closed form. Other families reuse Blaze's bracketed root finder with bounded
bracket expansion. Normal/lognormal inversion solves a standardized log-CDF,
using a Mills tail expansion below -30, then checks the transformed working
error. `BCalculusResultf64` reports the estimated absolute coordinate error,
evaluations, and refinements. A narrow or steep distribution can have a large
CDF change within a tiny coordinate error. No root-error estimate is a probability
certificate. Endpoint probabilities return mathematical support limits.

Sampling uses Box-Muller normals, Marsaglia-Tsang gamma rejection with the
shape<1 power transform, gamma ratios for beta/F, normal-gamma ratios for t,
and elementary inverse transforms for other laws. Separate gamma log parts keep
beta/F ratios meaningful even when both latent raw values underflow. Uniform
uses Nexus's real64 range sampler; exponential and Weibull accept its zero
endpoint. Laws with infinite lower inverse endpoints draw an open uniform by
bounded rejection. Every nested rejection loop has the supplied budget; this
is not one global bound on RNG words. Exhaustion propagates the original Nexus
error, numerical failure and budget exhaustion use the probability facility,
and RNG state can advance on failure. The scalar output remains unchanged.

Setup, density, and closed forms use O(1) storage/work. Incomplete-function CDFs
use O(I) time, numerical quantiles O(E*I), with O(1) scratch; sampling has bounded
nested rejection work and constant expected work in ordinary parameter ranges.
Native real64 resolution/exponent limits remain: narrow laws can round to their
location, positive variates can round to zero, extreme samples can overflow,
and unresolvable special-function recurrences return ROUNDOFF/LIMIT. No
asymptotic large-shape backend or arbitrary-range distribution representation is
claimed. Parameter/evaluation results commit on success; recurrence diagnostics
can record the last failed update.

References: [NIST distribution handbook](https://www.itl.nist.gov/div898/handbook/eda/section3/eda36.htm),
[DLMF incomplete gamma/beta methods](https://dlmf.nist.gov/8.25), and
[Marsaglia and Tsang, ACM TOMS 26(3), 363–372 (2000)](https://doi.org/10.1145/358407.358414).
Validation: `extensions/statistics/tests/b_probability_distribution_tests.c` builds in both configurable
precisions; `extensions/statistics/tests/probability_distribution_reference.py` checks exported densities,
complementary CDFs, quantiles, analytical endpoints, transactional failures,
extreme tails with mpmath, and sampler frequencies/means via the C bridge.
The deterministic sampler checks cover replay, source exhaustion, bounded
zero rejection, wide uniform ranges, and tiny beta shapes. Python dependencies
remain external test tools.

## Discrete scalar probability models

The scalar model also supports five count laws through the same lifecycle,
`_density`/`_log_density` (probability **mass** here), complementary CDF, quantile,
and external-generator sampling API. No extra model allocation or mutable RNG
state is introduced.

| Kind | Parameters and convention | Use case |
|---|---|---|
| Bernoulli | success probability p in [0,1]; values 0 and 1 | Binary stochastic decisions |
| Binomial | unsigned trials n; success probability p in [0,1] | Successes in n independent trials |
| Poisson | rate lambda >= 0; nonnegative integer count | Independent-event counts at fixed exposure |
| Geometric | p in (0,1]; **failures before first success**, starting at 0 | Discrete waiting times |
| Negative binomial | positive real success shape r; p in (0,1]; failures starting at 0 | Overdispersed counts; integer r means failures before r successes |

Masses are `p^k*(1-p)^(1-k)` for Bernoulli,
`C(n,k)*p^k*(1-p)^(n-k)` for binomial,
`exp(-lambda)*lambda^k/k!` for Poisson,
`p*(1-p)^k` for geometric, and
`Gamma(r+k)/(Gamma(r)*Gamma(k+1))*p^r*(1-p)^k` for negative binomial.
The latter also admits the Gamma(r,(1-p)/p)-Poisson mixture construction.
Geometric results correspond to SciPy's geometric law **minus one**; negative
binomial uses its failures convention directly.

Counts are returned as real64 exact integers, bounded by
`BLAZE_PROBABILITY_COUNT_MAX_F64 = 2^53-1`. Binomial trials use uint64 but must
fit that bound. Poisson rate and negative-binomial shape have the same maximum;
finite integer observations outside it return ROUNDOFF for unbounded laws.
A sampled count beyond it returns COUNT_RANGE and leaves output unchanged.
This explicit scalar limit prevents an integer draw from silently becoming a
rounded real64 number. Noninteger/negative observations have zero mass; CDFs
floor their argument. Infinities use limiting probabilities. Known finite or
degenerate supports can resolve oversized arguments without numerical work.

Log masses reuse centered gamma/beta kernels rather than subtracting three huge
log factorials. CDFs use complementary regularized gamma/beta functions;
geometric uses stable logarithm/expm1 formulas. Their explicit recurrence budgets
and native large-shape limits still apply. Unit-shape beta tails use exact
logarithm/expm1 identities. Other reflected beta arguments return ROUNDOFF if
the symmetry mapping loses more relative coordinate precision than the requested
tolerance; an asymptotic backend would be needed to remove that restriction.
Degenerate laws return their point
without consuming randomness or iterative work, including endpoint quantiles.

Discrete quantiles use bounded integer bracket expansion and bisection. They
seek the first integer whose computed CDF reaches q, with coordinate error zero
for the integer search. This is **not** a probability-error certificate. A
conservative near-jump check returns ROUNDOFF when floating tails cannot reliably
choose a side. Bernoulli uses an error-free sum comparison of exact binary p+q;
symmetric binomial medians use their exact identity. Geometric p=1/2 tails use
exact powers of two within the real64 resolution. CDF rounding remains an
additional limit for all other cases. Endpoint q=0 uses the minimum support
point; q=1 uses the maximum, including infinity for nondegenerate unbounded laws.

Binomial sampling partitions uniform order statistics using beta variates until
a small expected-count remainder can use inversion. Partitions halve the
remaining trial count, avoiding one draw per trial. Poisson uses the product
method below rate 10 and Hörmann PTRS above it; the large-rate candidate is
centered before rounding to preserve its integer lattice. Acceptance uses the
centered log mass. Negative binomial uses the gamma-Poisson construction;
Bernoulli and geometric use elementary transforms. Each nested rejection or
search loop respects its explicit budget; RNG state may advance on failure.
Successful draws/evaluations allocate nothing.

Mass and closed forms use O(1) work/storage; incomplete-function CDFs cost O(I),
and generic integer inversion O(I*log(K+1)) within the requested evaluation
budget. Binomial partition sampling has O(log(n+1)) expected partitions with
constant-size storage; Poisson PTRS has constant expected work in its ordinary
parameter range. Extreme arithmetic, lost inversion tails, oversized latent
rates, or exhausted budgets fail explicitly. No unbounded rejection loops,
normal approximations silently replacing count laws, or arbitrary-precision
counts are provided.

References: [NIST binomial distribution](https://www.itl.nist.gov/div898/handbook/eda/section3/eda366i.htm),
[Devroye, Non-Uniform Random Variate Generation, chapter X, section 4.5](https://numerical.recipes/devroye/Devroye_files/chapter_ten.pdf),
and [Hörmann, transformed rejection for Poisson variables](https://statmath.wu.ac.at/papers/92-04-13.wh.abs.html).
Validation: the two C distribution targets exercise mass/CDF identities,
noninteger observations, degenerate no-RNG behavior, count-range rejection,
and untouched failure outputs. `extensions/statistics/tests/probability_discrete_reference.py`
compares actual calls with SciPy and high-precision mpmath at CDF jumps and
large near-mode counts, plus empirical sampler means and frequencies.

## Unsigned-weight categorical sampling

`BProbabilityCategorical` owns a fixed number of zero-based categories. Create it
from a copied uint64 weight array, change one weight with `_weight_set`, inspect
its detached `_descriptor_get`/`_item_get` snapshots, and release with `_destroy`.
The normalized probability is `w[i]/sum(w)`; callers never normalize weights.
This supports relative stochastic choices, observed-frequency tables, and future
mixture-component selection without constructing a transition graph.

A zero weight disables a category. Empty support, an invalid index, or a total
that exceeds uint64 is rejected with INVALID_ARGUMENT; failed setters preserve
all weights and caches. Positive totals remain exact unsigned integers even
above 2^53. Probability getters and cached cumulative bands use real64, so very
small bands may contain no real64 RNG draw. Reported theoretical probabilities
and a finite-resolution sampler have that intrinsic distinction.

`_sample` receives an external Nexus generator. Binary upper-bound search over
cached cumulative bands chooses the first band strictly above a uniform [0,1)
variate. Zero weights cannot be selected, and the final positive band ends at
one. A sole positive category returns directly without consuming RNG data.
Generator failure propagates its original cause and leaves the output untouched.
Shared const models can serve independent generators; synchronize edits.

Construction/setters use O(K) time to rebuild cumulative bands, with O(K) owned
storage. Getters cost O(1); sampling uses O(log(K+1)) comparisons and O(1) scratch.
No successful setter, getter, or sample allocates. The owned numerical-model
boundary follows [0008-owned-scalar-probability-models](docs/adr/0008-owned-scalar-probability-models.md);
relative-weight conversion follows the same contract as
[0002-owned-weighted-markov-model](docs/adr/0002-owned-weighted-markov-model.md).

Validation: both C probability precision targets cover copied ownership,
unsigned overflow, failed-mutation rollback, upper-index rejection, source
exhaustion, and deterministic no-RNG support. The independent
`extensions/statistics/tests/probability_categorical_reference.py` checks exact snapshots and normalized
probabilities against Python integers/NumPy, zero-weight exclusion, seed replay,
and fixed-partition empirical frequencies with simultaneous Hoeffding bounds.
Cases include sparse/512-category tables and totals through UINT64_MAX.

## Cached multivariate normal distributions

`BProbabilityMultivariateNormal` represents a real64 mean vector mu and SPD
covariance Sigma through copied mu and a lower Cholesky factor `Sigma=L*L^T`.
Use it for correlated Gaussian simulation, repeated joint likelihoods, and
Gaussian components in probabilistic models. Create from a borrowed mean and
strided covariance view with an explicit symmetry tolerance. Dimension is fixed
at creation. Singular covariances are rejected; there is no implicit covariance
regularization or singular-measure density convention.

The model caches `log(det(Sigma))=2*sum(log(L[i,i]))` and its density normalizer.
Evaluation solves `L*z=x-mu`, then computes
`log p(x)=-D*log(2*pi)/2-log(det(Sigma))/2-||z||^2/2`.
It reuses the existing checked triangular solve and stable hypot primitive;
it forms neither an inverse nor a determinant product. Sampling draws independent
Box-Muller standard normals with the external Nexus generator, then computes
`mu+L*z`. There is no stored RNG or spare variate.

| Operation | Caller workspace | Work and ownership |
|---|---|---|
| `_create` | none | O(D^3) factorization; copies parameters into O(D^2) owned storage |
| `_parameters_set` | D*D+D real64 elements | O(D^3); stages mean/factor and commits together; no allocation |
| `_descriptor_get` | none | O(1); detached dimension, log determinant, and scratch counts |
| `_factor_get` | mean and D-by-D output view | O(D^2); detached copies; output row padding preserved |
| `_log_density`, `_density` | D real64 elements | O(D^2); scalar output commits on success |
| `_sample` | 2*D real64 elements | O(D^2) transform plus bounded rejection; full point commits on success |

Parameter scratch must be disjoint from the mean and covariance inputs.
Evaluation scratch must be disjoint from the point and scalar output. Sampling
scratch must be disjoint from the output point; its second half stages the
completed transform so exhaustion cannot expose a partial sample. Scratch and
RNG state may change on failure. Shape, capacity, alias, nonfinite, and SPD
failures are explicit. Finite arithmetic has native exponent limits; a finite
final mathematical answer does not guarantee every intermediate is representable.
A finite density overflow fails, while density underflow can return zero; use
log likelihoods for very high dimensions or narrow covariances.

Const models can be shared with separate workspaces/generators. Callers
synchronize parameter changes and destruction. Copy getters prevent clients from
changing cache invariants. Fixed-size updates and all successful numerical calls
allocate nothing. The checked triangular API revalidates its factor on every
likelihood call, and the stable hypot fold costs a libm operation per dimension;
these retain established numerical behavior at a throughput cost to measure
before adding an internal fast path. No performance benchmark is claimed.

For estimation, `blaze_statistics_covariance*` with ddof=0 computes the Gaussian
maximum-likelihood mean/covariance from observation rows; pass those numerical
results into this model. Applications choose any regularization explicitly before
construction. Dataset organization remains outside Blaze. Multivariate CDFs and
singular Gaussian distributions are not part of this initial model.

References: [Stan's multivariate normal Cholesky parameterization](https://mc-stan.org/docs/functions-reference/multivariate-normal-distribution.html),
[SciPy multivariate normal](https://docs.scipy.org/doc/scipy/reference/generated/scipy.stats.multivariate_normal.html),
and [LAPACK Cholesky](https://www.netlib.org/lapack/explore-html/d2/d09/group__potrf_ga84e90859b02139934b166e579dd211d4.html).
Decision: [0009-cached-gaussians-with-caller-update-workspace](docs/adr/0009-cached-gaussians-with-caller-update-workspace.md).
Validation: the two C probability targets cover analytical density/factor
identities, copied inputs, failed-update rollback, alias/capacity errors, and
RNG exhaustion. `extensions/statistics/tests/probability_multivariate_normal_reference.py` checks
actual factors and likelihoods against NumPy/SciPy, row padding, transactional
updates, degenerate/indefinite input, diagonal scales from 1e-300 to 1e300,
seed replay, sample means/covariances, and chi-squared radial frequencies.

## Gradient and Adam update kernels

Use these when the caller owns the loop: it computes a gradient, asks Blaze for
one update, and decides itself about batches, schedules and stopping. To minimize
a function Blaze can call directly, use the minimizers instead.

| Operation | Use case | Workspace and cost |
|---|---|---|
| `_gradient_step` | x <- x - rate*g; gradient descent, or SGD when g is a stochastic estimate | D doubles; O(D) |
| `_adam_create` / `_reset` / `_destroy` | Own the two moments and the exact update count | O(D) storage |
| `_adam_step` | Bias-corrected Adam update with a per-call learning rate | 3*D doubles; O(D), one `hypot` per coordinate |
| `_adam_moments_get` | Detached first moment and sqrt(second moment) | O(D) |

Both updates stage every coordinate in caller scratch and commit together, so a
non-finite gradient, a short buffer or an overflow leaves parameters, moments and
the update count unchanged. Adam keeps sqrt(v) rather than v and updates it with
`hypot`, so large finite gradients never have to be squared; epsilon stays
outside sqrt(v_hat) as in the original paper (scikit-learn places it before the
bias normalization, which the reference suite accounts for). A successful step
says nothing about descent or convergence. Scratch must not overlap the
parameters or the gradient.

References: [Kingma and Ba, Adam](https://arxiv.org/abs/1412.6980).
Decision: [0010-caller-staged-updates-and-root-space-adam](docs/adr/0010-caller-staged-updates-and-root-space-adam.md).
Validation: `extensions/optimization/tests/b_optimization_tests.c` covers the analytic steps and rejection
paths; `extensions/optimization/tests/optimization_reference.py` compares 500-step trajectories and
moments with independent NumPy recurrences and scikit-learn's Adam, plus alias,
capacity, rollback, reset and extreme-gradient cases.

## Minimizers

`blaze_optimization_minimize` finds a local minimum of a function Blaze calls
itself. The caller describes the problem (objective, optional Hessian, dimension)
and the method with its tolerances and budgets, and gives the scratch buffer whose
size `_minimize_workspace_count_get` reports.

| Method | When to use it | Scratch (doubles) and cost per step |
|---|---|---|
| `BOM_GRADIENT_DESCENT` | Cheap gradients, well-scaled problems | 5n; O(n) |
| `BOM_NEWTON` | A Hessian is available and n is small | 5n + 2n^2; O(n^3) |
| `BOM_BFGS` | Smooth problems up to a few hundred parameters | 8n + n^2; O(n^2) |
| `BOM_LBFGS` | Smooth problems with many parameters | (5 + 2m)n + 2m; O(nm) |
| `BOM_NELDER_MEAD` | No gradient, or kinks; a handful of parameters | 5n + n^2 + 1; O(n^2) |

The gradient methods share one strong Wolfe line search, so they only move
downhill, and the returned parameters are the best point accepted even when the
search stops on a budget or an error. A point where the function or gradient is
not finite counts as infinitely high, which lets barrier functions be minimized
without bounds. Newton shifts the Hessian by a multiple of the identity until its
Cholesky factorization succeeds. Nelder-Mead uses the dimension-dependent
coefficients of Gao and Han. BFGS and L-BFGS update through the array kernels.

Success means the named test held (flat gradient, small step or small simplex),
never that the minimum is global: the chained Rosenbrock function in four or more
dimensions has a second local minimum that Newton finds from the usual start.

References: Nocedal and Wright, Numerical Optimization, 2nd ed. (algorithms 3.3,
3.5, 3.6, 6.1 and 7.5); [Gao and Han](https://doi.org/10.1007/s10589-010-9329-3).
Validation: `extensions/optimization/tests/b_minimize_tests.c` covers analytic
minima, budgets, callback errors, undefined regions and a gradient of the wrong
sign; `optimization_reference.py` compares every method with SciPy on strictly
convex functions.

### Least squares

`blaze_optimization_least_squares_solve` fits parameters to residuals with their
Jacobian, minimizing half the sum of squares. Each step solves the linearized
problem by pivoted Householder QR, so the normal equations, which square the
condition number, are never formed.

| Method | When to use it |
|---|---|
| `BOL_LEVENBERG_MARQUARDT` | The default: tolerates poor starts and rank-deficient Jacobians |
| `BOL_GAUSS_NEWTON` | A good start and small residuals; reports `BMS_SINGULAR` on a rank-deficient Jacobian |

Levenberg-Marquardt scales its damping by the largest norm each Jacobian column
has had, which makes it indifferent to the parameters' units, and follows the
gain ratio (Nielsen's update). Cost per step is O(m n^2); scratch is
2mn + (m + n)n plus O(m + n) doubles.

References: Madsen, Nielsen and Tingleff, Methods for Non-Linear Least Squares
Problems (2004). Validation: `b_minimize_tests.c` covers the classic valley, an
exponential decay fit, a rank-deficient fit, budgets and callback errors;
`optimization_reference.py` compares 200 random fits with SciPy.

## Regression and principal components

In `Blaze::Learning`. Observations are one row per observation; every call takes
caller scratch and allocates nothing.

| Operation | Model | Method |
|---|---|---|
| `blaze_regression_linear_fit` | Least squares; ridge with a penalty | Pivoted QR of the centred (and augmented) data |
| `blaze_regression_lasso_fit` | L1 penalty, sparse coefficients | Coordinate descent, stopped by the duality gap |
| `blaze_regression_logistic_fit` | Two classes, optional L2 penalty | Newton, through `blaze_optimization_minimize` |
| `blaze_regression_polynomial_fit` | Degree-d polynomial in one variable | QR in the variable moved to [-1, 1] |
| `blaze_pca_fit` / `_transform` | Directions of greatest variance | SVD of the centred data |

The penalties follow the common conventions, which differ between ridge and
lasso: ridge minimizes |r|^2 + penalty |b|^2, lasso |r|^2 / (2n) + penalty |b|_1,
logistic the summed log loss plus penalty |b|^2 / 2. No intercept is penalized.
Columns are not rescaled; standardize them first when their units differ and a
penalty is used.

Without a penalty, linear regression reports `BMS_SINGULAR` for dependent
columns instead of choosing one of the many fits. Polynomial coefficients belong
to the moved variable, returned as centre and half-width, because the powers of
an unmoved x lose precision quickly.

Decision: [0013-learning-extension](docs/adr/0013-learning-extension-for-fitted-models.md).
Validation: `extensions/learning/tests/`; `learning_reference.py` compares
random problems with scikit-learn and NumPy.

## Clustering and mixtures

| Operation | Use | Cost per iteration |
|---|---|---|
| `blaze_cluster_kmeans_seed` | k-means++ start from caller-supplied uniform values | O(nkd) once |
| `blaze_cluster_kmeans_fit` / `_assign` | Lloyd's algorithm; round clusters of similar size | O(nkd) |
| `blaze_mixture_initialize` / `_fit` / `_log_density` | Gaussian mixture with full covariances by EM; elongated or overlapping clusters, densities | O(k(nd^2 + d^3)) |

The usual chain is seed, k-means, initialize, fit. Seeding takes uniform values
rather than a generator, so a run is reproducible from the numbers alone.
k-means moves an empty cluster to the observation farthest from its center, and
its assignment step can use a thread pool without changing the result. Both
methods find local optima. Mixture covariances take a regularization on the
diagonal; a covariance that collapses without it reports
`BMS_NOT_POSITIVE_DEFINITE`.

Validation: `b_cluster_tests.c`, `b_mixture_tests.c`; `learning_reference.py`
matches scikit-learn's Lloyd iteration and EM step for step.

## Inference

In `Blaze::Statistics`, the `blaze_inference_*` calls. All p-values are
two-sided. Nothing allocates, apart from the quantile behind a confidence
interval.

| Question | Operation | Assumption to check |
|---|---|---|
| Is a mean (or paired difference) a given value? | `_t_one_sample_test` | Roughly normal, or many values |
| Do two groups have the same mean? | `_t_two_sample_test` (Welch unless variances are known equal) | Independent samples |
| Do several groups? | `_anova_test` | Similar variances |
| Does one sample tend to be larger? | `_mann_whitney_test` | No normality; normal approximation |
| Do counts fit a model; are two factors independent? | `_chi_square_fit_test`, `_chi_square_independence_test` | Expected counts not tiny |
| How sure is a mean or a proportion? | `_mean_interval_compute`, `_proportion_interval_compute` (Wilson) | |
| Bias and spread of any statistic | `_jackknife_estimate`, `_bootstrap_resample` | Bootstrap is seeded and reproducible |
| What does the distribution look like? | `_kde_bandwidth_get`, `_kde_evaluate` | O(count x points) |
| Which parameters? | `_distribution_fit` (closed forms), `_beta_/_gamma_/_normal_posterior_compute` | |

A p-value is not the chance that the null hypothesis is true, and testing many
hypotheses needs a correction that these calls do not make.

Validation: `extensions/statistics/tests/b_inference_tests.c`;
`inference_reference.py` compares 300 random cases of every test, interval and
density with SciPy.

## Information measures and Monte Carlo

In `Blaze::Statistics`.

| Operation | Use |
|---|---|
| `blaze_information_entropy_compute` / `_cross_entropy_` / `_kl_divergence_` / `_js_divergence_` / `_mutual_` | Discrete information measures in nats, from probabilities or counts |
| `blaze_montecarlo_integral_estimate` | Integrals over boxes in many dimensions, with a standard error that falls as 1/sqrt(samples) |
| `blaze_montecarlo_metropolis_sample` | Draws from an unnormalized log density (a Bayesian posterior without a conjugate form) |

For one-dimensional integrals use the adaptive quadrature in the core instead;
it is far more accurate per evaluation. Metropolis samples are correlated and
start from where you put them: discard a burn-in, thin, and compare chains from
different seeds before trusting a tail. All three are deterministic for a seed.

Validation: `b_information_tests.c`, `b_montecarlo_tests.c`;
`inference_reference.py` compares the measures with SciPy.

## Hidden Markov models, Kalman filtering and time series

In `Blaze::Processes`.

| Operation | Use | Cost |
|---|---|---|
| `blaze_hmm_smooth` | Sequence likelihood and state probabilities (forward-backward) | O(T K^2) |
| `blaze_hmm_decode` | The single most probable state path (Viterbi) | O(T K^2) |
| `blaze_hmm_fit` | Baum-Welch for symbol emissions, several sequences | O(T K (K + 1)) per iteration |
| `blaze_kalman_predict` / `_update` | Estimate a linear Gaussian state from noisy measurements | O(n^3 + m^3) |
| `blaze_series_moving_average`, `_exponential_average`, `_difference` | Smoothing and detrending | O(count) |
| `blaze_series_autocorrelation`, `_autoregression_fit` | Correlation structure; Yule-Walker autoregression and partial autocorrelations | O(count x lags), O(order^2) |

Smoothing and decoding take log emission likelihoods, so Gaussian or any other
emissions work: fill the matrix yourself (`blaze_mixture_log_density` or a
distribution's log density) and reestimate from the posteriors. The most probable
path is not the sequence of most probable states; use the posteriors for the
latter. The Kalman update uses the Joseph form, which stays symmetric and
positive semidefinite where the short form can drift. For a control input, add
B u to the state after predicting.

Validation: `b_hmm_tests.c` checks every pass against all 729 state paths of a
small model; `temporal_reference.py` compares with independent NumPy passes, a
NumPy Kalman filter and statsmodels.

## Density, hierarchy, neighbours and naive Bayes

In `Blaze::Learning`.

| Operation | Use | Cost |
|---|---|---|
| `blaze_cluster_dbscan_fit` | Clusters of any shape as dense regions; the rest is noise | O(n^2 d) |
| `blaze_cluster_linkage_compute` / `_cut` | Single, complete, average and Ward hierarchies; flat cuts | O(n^2 d) time, O(n^2) scratch |
| `blaze_neighbors_search` | Exact k nearest points, optionally over a thread pool | O(q n (d + log k)) |
| `blaze_neighbors_classify` / `_regress` | Vote or mean of the neighbours, plain or by inverse distance | O(q k) |
| `blaze_bayes_gaussian_*`, `blaze_bayes_multinomial_*` | Fast baseline classifiers for real features and for counts | O(n d), O(n c d) |

Search and DBSCAN examine every pair. That beats a spatial index in high
dimensions and for modest sizes; a k-d tree would win for large low-dimensional
sets and is not here yet. Linkage output has SciPy's layout.

Validation: `learning_reference.py` compares with scikit-learn's DBSCAN,
neighbours and naive Bayes and with SciPy's linkage.

## Decision trees and ensembles

In `Blaze::Learning`.

| Operation | Use | Cost |
|---|---|---|
| `blaze_tree_forest_fit` | A CART tree (one tree, no bootstrap) or a random forest; regression, Gini or entropy | O(d n log n) once, O(d n) per tree level |
| `blaze_tree_boost_fit` | Gradient boosted trees, squared or logistic loss, Newton leaves | O(d n depth) per round |
| `blaze_tree_model_predict` | Evaluate any of them; validates a loaded model first | O(n trees depth) |
| `blaze_tree_out_of_bag_predict` | A forest's error estimate without held out data | O(n trees depth) |

A model is flat arrays of index-linked nodes with no pointers, so it can be
stored or mapped as it is. Splits are exact (no histogram binning): every
midpoint between distinct values is tried, and each column is radix sorted once
per fit. A forest grown over a thread pool is identical to one grown without.
Very large sets would be faster with binned histograms, which are not here yet;
so are multiclass boosting and row subsampling.

Validation: `tree_reference.py` compares splits node by node with
scikit-learn's trees (equal-gain ties may differ), predictions with its squared
loss boosting, and checks every logistic split against a search over all splits.

## Support vector machines

In `Blaze::Learning`.

| Operation | Use | Cost |
|---|---|---|
| `blaze_svm_classifier_fit` | Two class soft margin, linear, RBF or polynomial kernel | O(n d) per uncached row, O(n) per iteration |
| `blaze_svm_regression_fit` | Epsilon support vector regression | As above, over 2n variables |
| `blaze_svm_decision_compute` | Evaluate either | O(q s d) for s support vectors |

Sequential minimal optimization with the second order pair rule, in double
precision. Kernel rows are cached least recently used; give more workspace to
keep more. There is no shrinking of the active set yet, and no multiclass
wrapper (fit one classifier per class or per pair). Feature scaling is the
caller's job and matters for RBF.

Validation: `learning_reference.py` checks the optimality conditions from
scratch and that the dual objective is at least as good as libsvm's.

## Linear programming and simulated annealing

In `Blaze::Optimization`.

| Operation | Use | Cost |
|---|---|---|
| `blaze_program_linear_solve` | Minimize a linear objective under linear constraints and bounds; duals and reduced costs | O(m (m + n)) per pivot |
| `blaze_annealing_minimize` | Heuristic search over any state given propose and apply callbacks | One proposal per iteration |

The simplex solver is dense: it suits problems up to a few thousand rows. It has
two phases, handles bounds without extra rows, falls back to Bland's rule on
long degenerate runs and uses relative tolerances of 1e-9, so scale the data. It
is not a sparse or integer solver; HiGHS is faster on larger programs.

Annealing never copies the state except to keep the best one, so a proposal that
prices its change directly costs what that takes. It gives no optimality
guarantee; the same seed gives the same walk.

Validation: `program_reference.py` compares outcomes and objectives with SciPy's
HiGHS on random programs and checks the duality conditions.

## Model and clustering metrics

In `Blaze::Statistics`.

| Operation | Use | Cost |
|---|---|---|
| `blaze_metrics_regression_compute` | MSE, RMSE, MAE, maximum and percentage error, R^2, explained variance, optionally weighted | O(n) |
| `blaze_metrics_confusion_compute` / `_classification_compute` | Per class precision, recall and F1; accuracy, averages, Matthews, kappa | O(n), O(c^2) |
| `blaze_metrics_ranking_compute` | ROC AUC and average precision | O(n) by radix sort |
| `blaze_metrics_probability_compute` | Log loss and Brier score | O(n c) |
| `blaze_metrics_criteria_compute` | AIC, AICc, BIC, Hannan-Quinn | O(1) |
| `blaze_metrics_agreement_compute` | Adjusted Rand, mutual information, homogeneity, completeness, V measure, Fowlkes-Mallows | O(n + tc) |
| `blaze_metrics_silhouette_compute` / `_dispersion_compute` | Silhouette; Davies-Bouldin and Calinski-Harabasz | O(n^2 d); O(n d + k^2 d) |

Conventions follow scikit-learn where it has one. The Brier score sums over all
classes, so for two classes it is twice the single class form.

Validation: `metrics_reference.py`.

## Tensors, neural network kernels and differentiation

In `Blaze::Tensor`, on `real64`.

| Operation | Use | Cost |
|---|---|---|
| `blaze_tensor_binary_compute` / `_unary_compute` | Elementwise operations with NumPy broadcasting | O(n); axes every operand crosses contiguously are merged into one inner loop |
| `blaze_tensor_reduce_compute` | Sum, mean, maximum, minimum over any axes | O(n) |
| `blaze_tensor_matmul_compute` | Batched matrix products through the array kernels | O(b m k n), optionally over a pool |
| `blaze_network_softmax_compute` / `_cross_entropy_compute` | Softmax, its logarithm, classification loss | O(n), shifted by the row maximum |
| `blaze_network_convolution_compute` / `_pooling_compute` | 2D convolution (cross-correlation), max and average pooling | O(output x kernel x channels), no scratch memory |
| `blaze_network_normalize_compute` | Layer normalization | O(n) |
| `blaze_tape_*` | Reverse mode differentiation | a backward run costs a small multiple of the forward one |

Every operation has a `_gradient_compute` that adds into the caller's buffers.

A pool never changes a result: work is split into parts that write to different
memory, and each part adds in the same order as one core does.

Known gaps against PyTorch on one core, not re-measured since the extension
landed: matrix products and convolution take about twice as long, softmax about
1.5 times (the exponential is scalar). The tensor product uses the unfused
kernel, which spends two instructions on each term.

Validation: `tensor_reference.py`, which compares values and gradients with
PyTorch.

## Signal processing

In `Blaze::Signal`, on `real64` and `BComplexf64`.

| Operation | Use | Cost |
|---|---|---|
| `blaze_fourier_complex_transform` | DFT and inverse of any length | O(n log n): Stockham radices 4, 2, 3, 5, 7, 11, 13; Bluestein for larger primes |
| `blaze_fourier_real_transform` / `_real_invert` | DFT of reals and back | about half the complex transform for even lengths |
| `blaze_convolution_sequence_compute` / `_correlate` | Full, same and valid convolution or correlation | direct or by transforms, chosen by size alone |
| `blaze_window_values_compute` | Hann, Hamming, Blackman, Blackman-Harris, Bartlett, Kaiser | O(n) |
| `blaze_filter_fir_design` / `_fir_apply` | Windowed-sinc design; streaming application | O(n taps) |
| `blaze_filter_butterworth_design` / `_sections_apply` | Butterworth as second order sections; streaming application | O(n sections) |
| `blaze_spectrum_power_estimate` | Welch power spectral density | O(n log segment) |

A plan is computed once per length in caller memory and may be shared between
threads, each with its own scratch.

Against SciPy 1.18 on one core, complex transforms of power of two lengths from
1024 to 1048576 take 0.44 to 0.61 times as long and real ones 0.37 to 0.88;
length 10000 takes about 1.2 times and the prime 10007 about 1.1 times.

Validation: `signal_reference.py`, which compares with NumPy and SciPy.

## Markov chain analysis

In `Blaze::Processes`, on dense row stochastic matrices.

| Operation | Use | Cost |
|---|---|---|
| `blaze_chain_classes_compute` | Communicating classes, which are closed, their periods | O(n^2) |
| `blaze_chain_stationary_compute` | Stationary distribution by GTH elimination, accurate for tiny probabilities | O(n^3) |
| `blaze_chain_hitting_compute` | Probability and expected time of reaching a target set | O(n^3) |
| `blaze_chain_absorption_compute` | Which closed class each state ends in, and how long it takes | O(n^3) |
| `blaze_chain_passage_compute` | Mean first passage and return times, Kemeny's constant | O(n^3) |
| `blaze_chain_reversal_compute` / `_spectrum_compute` | Time reversal, reversibility, eigenvalues and relaxation time | O(n^2), O(n^3) |
| `blaze_chain_distribution_advance` | A distribution some steps later | O(steps n^2) |

Which states have probability or time exactly 1, 0 or infinity is decided from
the transition graph, not from rounded numbers.

Validation: `chain_reference.py`.

## Markov decision processes

In `Blaze::Processes`. Transitions are a CSR matrix with one row per state and
action; an empty row is an unavailable action.

| Operation | Use | Cost |
|---|---|---|
| `blaze_mdp_values_iterate` | Optimal values and policy by Gauss-Seidel value iteration, with a proven tolerance | O(sweeps * entries) |
| `blaze_mdp_policy_evaluate` | The values of one policy | O(sweeps * entries) |
| `blaze_mdp_policy_iterate` | Policy iteration, for discounts close to 1 | O(rounds * sweeps * entries) |
| `blaze_mdp_horizon_solve` | Backward induction over a finite horizon | O(horizon * entries) |

Validation: `mdp_reference.py`, which solves the same problems as linear programs.

## Semi-Markov and continuous time chains

In `Blaze::Processes`.

| Operation | Use | Cost |
|---|---|---|
| `blaze_semimarkov_stationary_compute` / `_hitting_compute` | Long run time shares; expected time to a target | O(n^3) |
| `blaze_semimarkov_occupancy_compute` | State probabilities over discrete time for any stay distribution | O(horizon (n d + n^2)) |
| `blaze_ctmc_stationary_compute` / `_embedded_compute` | Stationary distribution of a generator; its jump chain | O(n^3), O(n^2) |
| `blaze_ctmc_transition_compute` | exp(tQ) by uniformization and squaring | O(n^3 log(rate t)) |
| `blaze_ctmc_distribution_advance` | A distribution after time t | O(rate t n^2) |
| `blaze_ctmc_path_sample` | A sampled trajectory | O(n) per jump |

Validation: `continuous_reference.py`.

## Exact arithmetic

`Blaze::Exact`: integers of any size and fractions in caller memory.

| Operation | Method | Cost in limbs n |
|---|---|---|
| `blaze_integer_sum_compute` / `_difference_compute` / shifts | Carry chains | O(n) |
| `blaze_integer_product_compute` | Schoolbook, Karatsuba from 32 limbs (48 for squares) | O(n^1.58) |
| `blaze_integer_quotient_compute` | Knuth's algorithm D; by halves (Burnikel and Ziegler) when divisor and quotient have 64 limbs | O(n^2), then O(M(n) log n) |
| `blaze_integer_text_format` | Split by powers of 10^19 from 24 limbs, chunks below | O(M(n) log n) |
| `blaze_integer_text_parse` | Base 10^19 chunks | O(n^2) |
| `blaze_integer_text_parse_large` | Blocks of chunks joined by squared powers, in caller scratch; from 609 decimal digits | O(M(n) log n) |
| `blaze_number_divisor_compute` / `_bezout_compute` / `_modular_inverse_compute` | Lehmer | O(n^2) |
| `blaze_number_modular_power_compute` | Montgomery with sliding windows (odd moduli) | O(bits n^1.58) |
| `blaze_number_power_compute` / `_root_compute` | Binary powering; Newton | |
| `blaze_number_primality_test` | Miller-Rabin, certain below 2^64 | |
| `blaze_rational_*` | Reduced fractions, cross cancellation (Knuth 4.5.1); nearest real64 | |
| `blaze_fraction_*` | The same on two machine words, reporting a limit when a result leaves 64 bits | O(1) |

Validation: `exact_reference.py` against Python's integers and fractions.

## Array kernels

`blaze_kernel_dot`, `_squared_distance`, `_sum`, `_add_scaled`, `_matrix_vector` and `_matrix_multiply`
(each for `f32` and `f64`) work on plain arrays with strides. `blaze.h` states the
order in which each one adds, and the portable and AVX2 paths both follow it, so a
result does not depend on the processor. The `_fused` variants use FMA where it
exists and may differ in the last bits
([ADR 0012](docs/adr/0012-array-kernels-with-fixed-order-and-fused-mode.md)).
`blaze_matrixnd*_multiply_fused` is the matrix product in that mode, about 1.7
times as fast as `_multiply` at 500 to 1000. The
factorizations, spectral routines and covariance run on fused code, so their last
bits can differ between processors with and without FMA. The `matrixnd` and
tensor products use the unfused kernel and do not (in a native build).

The matrix product copies the right-hand matrix four panels at a time, each two
vectors wide, with 256 inner indices per pass, and computes tiles of six rows by
one panel. Edge rows use smaller tiles and a partial last panel goes through a
zero-padded copy. Products narrower than one panel, or below 512 multiply-adds,
use the plain loops. A pool is used from two million multiply-adds, splitting rows.
Complexity is O(rows x inner x columns) with about 65 KiB of stack and no
allocation.

`tests/b_kernel_tests.c` compares every unfused result bit for bit with the stated
order written out plainly, against both the AVX2 and the portable build
(`BLAZE_KERNEL_PORTABLE_ONLY`), and bounds the fused results by the sum of term
magnitudes. `benchmarks/b_kernel_benchmark.c` (target `blaze_kernel_benchmark`)
times them. Medians of seven runs on an Intel i7-12650H under Xen, GCC `-O3`;
"plain loop" is the matrix product Blaze used before, and NumPy is 2.3.5 with
OpenBLAS on one thread:

| Operation | Plain loop | Kernel | Fused | Kernel, 4 threads | NumPy |
|---|---|---|---|---|---|
| f32 dot, 4096 | 4.5 us | 0.42 us | 0.42 us | — | — |
| f64 dot, 4096 | 4.5 us | 0.92 us | 0.92 us | — | — |
| f32 product, 64 | 39 us | 29 us | 19 us | — | 23 us |
| f32 product, 256 | 2.3 ms | 1.8 ms | 1.0 ms | 1.0 ms | 1.0 ms |
| f32 product, 1024 | 179 ms | 117 ms | 74 ms | 37 ms | 65 ms |
| f64 product, 256 | 5.1 ms | 3.4 ms | 2.0 ms | 2.1 ms | 1.9 ms |
| f64 product, 1024 | 416 ms | 259 ms | 159 ms | 50 ms | 124 ms |

The table was measured before the product copied several panels at once, which
made large products 8 to 17% faster.
Single runs vary by up to 2x on this virtual machine. Against OpenBLAS through
FlexiBLAS, interleaved in one process on one core (f64, 2026-12-13), the fused
kernel takes 1.05 times as long at 1024 and 1.21 times at 2048, the unfused one
1.9 and 2.0 times. OpenBLAS also blocks and copies the left-hand matrix, and the
unfused product is slower because each term costs two instructions.

## Backends

`BLAZE_BACKEND` is chosen when Blaze is built. `native`, the default, needs
nothing else. `openblas` keeps the same API and hands these to OpenBLAS and
LAPACK:

- matrix products, `_multiply` and `_multiply_fused`, above 5 in some dimension;
- LU of square matrices and Cholesky factorization from 32, and triangular
  solves with several right-hand sides;
- the Householder eigen, SVD and pseudoinverse routines.

Everything else is native in both: QR, the Jacobi routines, the array kernels and
the tensor operations. A matrix the backend cannot take falls back to Blaze's
own code. Results differ from a native build in their last bits, and `_multiply`
no longer promises the kernel's order of addition.

| f64, one core | Native | OpenBLAS build |
|---|---|---|
| Product, 500 | 28 ms (fused 16) | 15 ms |
| Product, 1000 | 235 ms (fused 141) | 129 ms |
| LU, 500 | 11.7 ms | 7.3 ms |
| Cholesky, 500 | 5.8 ms | 3.5 ms |

OpenBLAS is built with one thread. Threading it is open work: either bridge it
to the Nexus thread pool or expose its thread count through Blaze. Licences are
in `THIRD_PARTY_NOTICES.md`; the decision is
[ADR 0016](docs/adr/0016-optional-openblas-backend.md).

## Not implemented yet

Update this section as batches land; do not describe planned APIs as available.
In the suggested order:

1. Ordinary differential equations: explicit embedded Runge-Kutta pairs with
   dense output and events, then stiff solvers.
2. Splines and approximation: cubic, PCHIP and Akima, barycentric and Chebyshev.
3. Elementary functions over arrays with a stated error bound.
4. LDLT, tridiagonal and banded solvers, condition estimates.
5. Nonsymmetric and complex eigenproblems, polynomial roots, matrix functions.
6. Infinite and multidimensional quadrature, Gauss nodes, systems of nonlinear
   equations.
8. Further special functions: digamma, zeta, Bessel J, Y and K, Airy, elliptic,
   Lambert W, orthogonal polynomials, inverse error function.
9. Sparse preconditioners, GMRES, Lanczos and direct factorizations.
10. Quadratic programming, constrained nonlinear and global optimization.
11. Quasi-random sequences here; a counter-based generator in Nexus, which owns
    random numbers.
12. Cosine and sine transforms, multidimensional transforms, wavelets.
13. Compensated and reproducible reductions.

Every nontrivial addition needs a mathematical definition and authoritative
references, assumptions, time/workspace complexity, numerical/convergence failure
contracts, analytical/property/stress tests, and differential checks against a
mature independent implementation where applicable. Benchmarks report measured
work and allocation costs separately from correctness validation. Label/sign
nonuniqueness is compared through mathematical invariants rather than byte equality.
