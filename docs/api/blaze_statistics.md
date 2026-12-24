# extensions/statistics/blaze_statistics.h

Generated from the public headers; do not edit.

Blaze statistics: what a body of data says, and distributions over what it could have said.

**Layer:** extension of Blaze above Nexus and Blaze.

**See:** ../../ALGORITHMS.md, ../../adr/0011-core-with-optional-domain-extensions.md

## DESCRIPTIVE AND STREAMING STATISTICS

### `BStatisticsMomentsDescriptor`

```c
typedef struct BStatisticsMomentsDescriptor {
  uint64 count;
  uint32 maximum_order;
  real64 mean;
  real64 minimum;
  real64 maximum;
  real64 second;
  real64 third;
  real64 fourth;
} BStatisticsMomentsDescriptor;
```

detached snapshot of an owned streaming accumulator.

second/third/fourth are unnormalized central sums, not divided
moments. Fields above maximum_order are zero. With count zero the numerical
fields are zero and do not denote a measured minimum/maximum/mean.
Integer count is exact; real64 arithmetic/denominators round above 2^53.

### `BStatisticsMoments`

```c
typedef struct BStatisticsMoments BStatisticsMoments;
```

### `blaze_statistics_moments_create`, `blaze_statistics_moments_destroy`, `blaze_statistics_moments_reset`, `blaze_statistics_moments_state_get`

```c
extern BStatisticsMoments *blaze_statistics_moments_create(uint32 maximum_order);
extern void                blaze_statistics_moments_destroy(BStatisticsMoments *moments);
extern void                blaze_statistics_moments_reset(BStatisticsMoments *moments);
extern void                blaze_statistics_moments_state_get(const BStatisticsMoments *moments, BStatisticsMomentsDescriptor *out);
```

create/destroy/reset an opaque real64 streaming moment accumulator.

maximum_order must be 1..4 (asserts otherwise). Select order 1
for means, 2 for variance, 3 for skewness, 4 for kurtosis. Higher raw central
sums can overflow while lower moments remain representable; select only
required orders. Welford/Pebay recurrences reduce cancellation but do not
certify accuracy or prevent all overflow/underflow. No missing-value policy:
every supplied observation must be finite. Reset preserves configured order.

**Ownership:**

create allocates through Nexus; destroy releases. Other operations
do not allocate. NULL required model/output pointers assert.

**Thread-safety:** caller synchronizes shared mutable accumulators.

**Complexity:** O(1) storage/time per create/reset/update/query/merge.

### `blaze_statistics_moments_add`

```c
extern NEXUS_NODISCARD BMathStatus blaze_statistics_moments_add(BStatisticsMoments *moments, real64 value);
```

append one observation or merge independently accumulated central sums.

add/merge commit atomically on success. Merge requires equal orders;
self-merge duplicates the represented observations. Empty accumulators merge
naturally. Mean-only updates use a weighted fallback if subtraction overflows.

**Returns:**

BMS_SUCCESS; INVALID_ARGUMENT for different merge orders; NONFINITE
for input/arithmetic overflow; ROUNDOFF for a negative even central sum;
LIMIT for uint64 count overflow. NULL pointers assert.

**Ownership:** owned internals; no allocation. Thread-safety: synchronize mutations.

**Complexity:** O(1) time/scratch.

### `blaze_statistics_moments_add_many`, `blaze_statistics_moments_merge`

```c
extern NEXUS_NODISCARD BMathStatus blaze_statistics_moments_add_many(BStatisticsMoments *moments, const real64 *values, size_t count);
extern NEXUS_NODISCARD BMathStatus blaze_statistics_moments_merge(BStatisticsMoments *moments, const BStatisticsMoments *other);
```

append a whole array of observations at once.

all of them or none. Several times faster than one
blaze_statistics_moments_add per value; it computes the array's own central
sums with a corrected two-pass method and merges them, so its last bits
differ from adding one by one.

**Params:**

- `values` count finite observations; may be NULL when count is 0

**Returns:**

BMS_SUCCESS; NONFINITE for a non-finite value or an overflowing sum;
LIMIT for uint64 count overflow. NULL pointers assert.

**Ownership:** nothing is allocated or kept. Thread-safety: synchronize mutations.

**Complexity:** O(count) time, a fixed 4 KiB of stack.

### `blaze_statistics_moments_mean_get`, `blaze_statistics_moments_variance_get`, `blaze_statistics_moments_standard_deviation_get`, `blaze_statistics_moments_skewness_get` and 1 more

```c
extern NEXUS_NODISCARD BMathStatus blaze_statistics_moments_mean_get(const BStatisticsMoments *moments, real64 *out);
extern NEXUS_NODISCARD BMathStatus blaze_statistics_moments_variance_get(const BStatisticsMoments *moments, uint64 degrees_of_freedom, real64 *out);
extern NEXUS_NODISCARD BMathStatus blaze_statistics_moments_standard_deviation_get(const BStatisticsMoments *moments, uint64 degrees_of_freedom,
                                                                                   real64 *out);
extern NEXUS_NODISCARD BMathStatus blaze_statistics_moments_skewness_get(const BStatisticsMoments *moments, boolean bias_corrected, real64 *out);
extern NEXUS_NODISCARD BMathStatus blaze_statistics_moments_kurtosis_get(const BStatisticsMoments *moments, boolean bias_corrected, boolean excess,
                                                                         real64 *out);
```

query mean, variance/deviation, Fisher-Pearson skewness, or kurtosis.

variance uses sum((x-mean)^2)/(count-degrees_of_freedom): zero is
population, one is the usual unbiased sample variance. Corrected skewness
uses sqrt(n\*(n-1))/(n-2) times the biased coefficient; corrected kurtosis
uses the usual finite-sample correction. excess selects normal reference
zero (otherwise Pearson normal reference three). Constant samples have
undefined skewness/kurtosis and are rejected. Corrections do not guarantee
unbiasedness for arbitrary dependent observations or model misspecification.

**Returns:**

BMS_SUCCESS; INVALID_ARGUMENT for empty/insufficient samples, unavailable
moment order, invalid degrees of freedom, or zero dispersion; NONFINITE or
ROUNDOFF for arithmetic failure. Output commits only on success. NULL asserts.

**Ownership:** read-only model/caller scalar output. Thread-safety: shared read access.

**Complexity:** O(1); no allocation.

### `blaze_statistics_covariance_workspace_count_get`

```c
extern NEXUS_NODISCARD BMathStatus blaze_statistics_covariance_workspace_count_get(uint32 dimension, size_t *out_count);
```

covariance workspace count in real64 elements: D\*(D+1)/2+2\*D.

**Returns:**

BMS_SUCCESS; INVALID_ARGUMENT for zero dimension/count overflow.
out_count commits on success; NULL asserts. Reentrant, allocation-free, O(1).

### `blaze_statistics_meanf32`

```c
extern NEXUS_NODISCARD BMathStatus blaze_statistics_meanf32(const real32 *values, size_t count, real64 *out);
```

blaze_statistics_meanf32 computes a nonempty buffer mean with real64 streaming arithmetic.

input is contiguous and finite. Mean-only recurrence can avoid
overflow of x-mean through a weighted fallback. Output is always real64.

**Returns:**

SUCCESS, INVALID_ARGUMENT for zero count/spans, OVERLAP for input/output,
or NONFINITE for invalid observations/arithmetic. NULL pointers assert.

**Ownership:** caller buffers; output commits on success; no allocation.

**Thread-safety:** independent output. Complexity: O(count) time, O(1) scratch.

### `blaze_statistics_quantilesf32`

```c
extern NEXUS_NODISCARD BMathStatus blaze_statistics_quantilesf32(const real32 *values, size_t count, const real64 *quantiles, size_t quantile_count,
                                                                 real64 *out, size_t out_capacity, real64 *workspace, size_t workspace_count);
```

blaze_statistics_quantilesf32 computes batched type-7 linear empirical quantiles in real64.

h=(count-1)\*q with q in \[0,1\]; interpolate adjacent sorted values.
Requires nonzero counts and count\<=1/REAL64_EPSILON for exact index range.
Copies finite input into count real64 scratch slots and sorts using Nexus
introsort once. Endpoints select extrema; midpoint is the usual median.
Numerical convex interpolation avoids subtracting opposite huge endpoints.

**Returns:**

SUCCESS; INVALID_ARGUMENT for spans/counts/quantiles; WORKSPACE_TOO_SMALL,
OVERLAP, or NONFINITE as applicable. NULL required pointers assert.

**Ownership:**

all buffers borrowed; writable scratch/output disjoint from inputs,
queries, and each other. Output commits only on success; scratch may change.

**Thread-safety:**

independent writable buffers. Complexity: O(count\*log(count)+queries)
time, O(count) caller real64 scratch; no allocation.

### `blaze_statistics_medianf32`

```c
extern NEXUS_NODISCARD BMathStatus blaze_statistics_medianf32(const real32 *values, size_t count, real64 *out, real64 *workspace,
                                                              size_t workspace_count);
```

blaze_statistics_medianf32 computes the type-7 midpoint empirical quantile.

delegates quantiles with q=0.5. Input/output/scratch and failures
follow that operation; output is real64. NULL required pointers assert.

**Ownership:** caller buffers; output commits on success. Thread-safety: independent buffers.

**Complexity:** O(count\*log(count)) time, O(count) caller scratch; no allocation.

### `blaze_statistics_modef32`

```c
extern NEXUS_NODISCARD BMathStatus blaze_statistics_modef32(const real32 *values, size_t count, real64 *out_value, uint64 *out_frequency,
                                                            real64 *workspace, size_t workspace_count);
```

blaze_statistics_modef32 finds the exact-value mode, breaking ties by smallest value.

copies finite input to count real64 scratch entries and sorts with
Nexus introsort. Equality is exact numeric equality; signed zeros compare
equal. Continuous-density mode estimation instead needs KDE or a model.

**Returns:**

SUCCESS; INVALID_ARGUMENT for empty input/spans; WORKSPACE_TOO_SMALL,
OVERLAP, or NONFINITE. NULL required pointers assert. Both outputs commit
only on success; all writable buffers must be disjoint from inputs/each other.

**Ownership:** caller buffers; no allocation. Thread-safety: independent buffers.

**Complexity:** O(count\*log(count)) time, O(count) real64 scratch.

### `blaze_statistics_covariancef32`

```c
extern NEXUS_NODISCARD BMathStatus blaze_statistics_covariancef32(const BMatrixNdConstf32 *observations, uint64 degrees_of_freedom,
                                                                  boolean correlation, BMatrixNdf64 *out, real64 *out_mean, size_t mean_capacity,
                                                                  real64 *workspace, size_t workspace_count);
```

blaze_statistics_covariancef32 computes covariance or Pearson correlation and column means.

rows are observations and D columns are numerical variables.
Uses online centered real64 updates with packed lower-triangle scratch.
Output is a symmetric D-by-D real64 matrix and D real64 means. degrees_of_freedom
controls the covariance denominator count-ddof; zero is population and one
sample. Correlation cancels that denominator, rejects constant columns, and
clips roundoff to \[-1,1\]. It is not a significance test or an SPD certificate.
Native raw central sums can overflow even if divided covariance would fit.

**Returns:**

SUCCESS; INVALID_ARGUMENT for spans/insufficient count/constant
correlation; SHAPE_MISMATCH for output shape; WORKSPACE_TOO_SMALL, OVERLAP,
NONFINITE, or ROUNDOFF. NULL required pointers assert. All writable buffers
are mutually disjoint and disjoint from input. Final matrix/means commit only
on success; padding preserved; scratch may change.

**Ownership:** caller buffers; no allocation. Thread-safety: independent outputs.

**Complexity:** O(observations\*D^2) time; O(D^2) packed caller real64 scratch.

### `blaze_statistics_meanf64`

```c
extern NEXUS_NODISCARD BMathStatus blaze_statistics_meanf64(const real64 *values, size_t count, real64 *out);
```

blaze_statistics_meanf64 computes a nonempty buffer mean with real64 streaming arithmetic.

input is contiguous and finite. Mean-only recurrence can avoid
overflow of x-mean through a weighted fallback. Output is always real64.

**Returns:**

SUCCESS, INVALID_ARGUMENT for zero count/spans, OVERLAP for input/output,
or NONFINITE for invalid observations/arithmetic. NULL pointers assert.

**Ownership:** caller buffers; output commits on success; no allocation.

**Thread-safety:** independent output. Complexity: O(count) time, O(1) scratch.

### `blaze_statistics_quantilesf64`

```c
extern NEXUS_NODISCARD BMathStatus blaze_statistics_quantilesf64(const real64 *values, size_t count, const real64 *quantiles, size_t quantile_count,
                                                                 real64 *out, size_t out_capacity, real64 *workspace, size_t workspace_count);
```

blaze_statistics_quantilesf64 computes batched type-7 linear empirical quantiles in real64.

h=(count-1)\*q with q in \[0,1\]; interpolate adjacent sorted values.
Requires nonzero counts and count\<=1/REAL64_EPSILON for exact index range.
Copies finite input into count real64 scratch slots and sorts using Nexus
introsort once. Endpoints select extrema; midpoint is the usual median.
Numerical convex interpolation avoids subtracting opposite huge endpoints.

**Returns:**

SUCCESS; INVALID_ARGUMENT for spans/counts/quantiles; WORKSPACE_TOO_SMALL,
OVERLAP, or NONFINITE as applicable. NULL required pointers assert.

**Ownership:**

all buffers borrowed; writable scratch/output disjoint from inputs,
queries, and each other. Output commits only on success; scratch may change.

**Thread-safety:**

independent writable buffers. Complexity: O(count\*log(count)+queries)
time, O(count) caller real64 scratch; no allocation.

### `blaze_statistics_medianf64`

```c
extern NEXUS_NODISCARD BMathStatus blaze_statistics_medianf64(const real64 *values, size_t count, real64 *out, real64 *workspace,
                                                              size_t workspace_count);
```

blaze_statistics_medianf64 computes the type-7 midpoint empirical quantile.

delegates quantiles with q=0.5. Input/output/scratch and failures
follow that operation; output is real64. NULL required pointers assert.

**Ownership:** caller buffers; output commits on success. Thread-safety: independent buffers.

**Complexity:** O(count\*log(count)) time, O(count) caller scratch; no allocation.

### `blaze_statistics_modef64`

```c
extern NEXUS_NODISCARD BMathStatus blaze_statistics_modef64(const real64 *values, size_t count, real64 *out_value, uint64 *out_frequency,
                                                            real64 *workspace, size_t workspace_count);
```

blaze_statistics_modef64 finds the exact-value mode, breaking ties by smallest value.

copies finite input to count real64 scratch entries and sorts with
Nexus introsort. Equality is exact numeric equality; signed zeros compare
equal. Continuous-density mode estimation instead needs KDE or a model.

**Returns:**

SUCCESS; INVALID_ARGUMENT for empty input/spans; WORKSPACE_TOO_SMALL,
OVERLAP, or NONFINITE. NULL required pointers assert. Both outputs commit
only on success; all writable buffers must be disjoint from inputs/each other.

**Ownership:** caller buffers; no allocation. Thread-safety: independent buffers.

**Complexity:** O(count\*log(count)) time, O(count) real64 scratch.

### `blaze_statistics_covariancef64`

```c
extern NEXUS_NODISCARD BMathStatus blaze_statistics_covariancef64(const BMatrixNdConstf64 *observations, uint64 degrees_of_freedom,
                                                                  boolean correlation, BMatrixNdf64 *out, real64 *out_mean, size_t mean_capacity,
                                                                  real64 *workspace, size_t workspace_count);
```

blaze_statistics_covariancef64 computes covariance or Pearson correlation and column means.

rows are observations and D columns are numerical variables.
Uses online centered real64 updates with packed lower-triangle scratch.
Output is a symmetric D-by-D real64 matrix and D real64 means. degrees_of_freedom
controls the covariance denominator count-ddof; zero is population and one
sample. Correlation cancels that denominator, rejects constant columns, and
clips roundoff to \[-1,1\]. It is not a significance test or an SPD certificate.
Native raw central sums can overflow even if divided covariance would fit.

**Returns:**

SUCCESS; INVALID_ARGUMENT for spans/insufficient count/constant
correlation; SHAPE_MISMATCH for output shape; WORKSPACE_TOO_SMALL, OVERLAP,
NONFINITE, or ROUNDOFF. NULL required pointers assert. All writable buffers
are mutually disjoint and disjoint from input. Final matrix/means commit only
on success; padding preserved; scratch may change.

**Ownership:** caller buffers; no allocation. Thread-safety: independent outputs.

**Complexity:** O(observations\*D^2) time; O(D^2) packed caller real64 scratch.

### `blaze_statistics_meanf`

```c
static NEXUS_MAYBE_UNUSED NEXUS_NODISCARD BMathStatus blaze_statistics_meanf(const f_real *values, size_t count, real64 *out);
```

### `blaze_statistics_quantilesf`

```c
static NEXUS_MAYBE_UNUSED NEXUS_NODISCARD BMathStatus blaze_statistics_quantilesf(const f_real *values, size_t count, const real64 *quantiles,
                                                                                  size_t quantile_count, real64 *out, size_t out_capacity,
                                                                                  real64 *workspace, size_t workspace_count);
```

### `blaze_statistics_medianf`

```c
static NEXUS_MAYBE_UNUSED NEXUS_NODISCARD BMathStatus blaze_statistics_medianf(const f_real *values, size_t count, real64 *out, real64 *workspace,
                                                                               size_t workspace_count);
```

### `blaze_statistics_modef`

```c
static NEXUS_MAYBE_UNUSED NEXUS_NODISCARD BMathStatus blaze_statistics_modef(const f_real *values, size_t count, real64 *out_value,
                                                                             uint64 *out_frequency, real64 *workspace, size_t workspace_count);
```

### `blaze_statistics_covariancef`

```c
static NEXUS_MAYBE_UNUSED NEXUS_NODISCARD BMathStatus blaze_statistics_covariancef(const BMatrixNdConstf *observations, uint64 degrees_of_freedom,
                                                                                   boolean correlation, BMatrixNdf64 *out, real64 *out_mean,
                                                                                   size_t mean_capacity, real64 *workspace, size_t workspace_count);
```

## PROBABILITY

### `BLAZE_ERROR_PROBABILITY_FACILITY`, `BProbabilityErrorCategory`, `BLAZE_PROBABILITY_ERROR_LIST`, `BProbabilityError`

```c
#define BLAZE_ERROR_PROBABILITY_FACILITY NEXUS_PROGRAM_ERROR_FACILITY_IDENTIFIER_CREATE((uint32)'P', (uint32)'R', (uint32)'O', (uint32)'B')
typedef enum BProbabilityErrorCategory {
  BPEC_ARGUMENT,
  BPEC_RANGE,
  BPEC_ERROR_COUNT
} BProbabilityErrorCategory;
#define BLAZE_PROBABILITY_ERROR_LIST(X, library, facility)                                                                                           \
  X(BLAZE_ERROR_PROBABILITY_INVALID_ARGUMENT, (uint32)BPEC_ARGUMENT, 1U, library, facility)                                                          \
  X(BLAZE_ERROR_PROBABILITY_COUNT_RANGE, (uint32)BPEC_RANGE, 1U, library, facility)                                                                  \
  X(BLAZE_ERROR_PROBABILITY_NUMERICAL, (uint32)BPEC_RANGE, 2U, library, facility)                                                                    \
  X(BLAZE_ERROR_PROBABILITY_ITERATION_LIMIT, (uint32)BPEC_RANGE, 3U, library, facility)
NEXUS_ERROR_FACILITY_DEFINE(BProbabilityError, BLAZE_ERROR_LIBRARY_IDENTIFIER, BLAZE_ERROR_PROBABILITY_FACILITY, BLAZE_PROBABILITY_ERROR_LIST)
```

general probability calculation errors, separate from Markov models.

## SCALAR PROBABILITY DISTRIBUTIONS

### `BProbabilityDistributionKind`

```c
typedef enum BProbabilityDistributionKind {
  BPD_NORMAL,
  BPD_UNIFORM,
  BPD_EXPONENTIAL,
  BPD_LOGNORMAL,
  BPD_GAMMA,
  BPD_BETA,
  BPD_STUDENT_T,
  BPD_CHI_SQUARED,
  BPD_F,
  BPD_CAUCHY,
  BPD_WEIBULL,
  BPD_LAPLACE,
  BPD_LOGISTIC,
  BPD_BERNOULLI,
  BPD_BINOMIAL,
  BPD_POISSON,
  BPD_GEOMETRIC,
  BPD_NEGATIVE_BINOMIAL,
  BPD_KIND_COUNT
} BProbabilityDistributionKind;
```

### `BLAZE_PROBABILITY_COUNT_MAX_F64`

```c
#define BLAZE_PROBABILITY_COUNT_MAX_F64 9007199254740991.0
```

largest count supported exactly by scalar real64 probability outputs.

### `BProbabilityDistributionDescriptor`

```c
typedef struct BProbabilityDistributionDescriptor {
  BProbabilityDistributionKind kind;
  union {
    struct {
      real64 mean;
      real64 standard_deviation;
    } normal;
    struct {
      real64 minimum;
      real64 maximum;
    } uniform;
    struct {
      real64 rate;
    } exponential;
    struct {
      real64 mean_log;
      real64 standard_deviation_log;
    } lognormal;
    struct {
      real64 shape;
      real64 scale;
    } gamma;
    struct {
      real64 alpha;
      real64 beta;
    } beta;
    struct {
      real64 degrees_of_freedom;
      real64 location;
      real64 scale;
    } student_t;
    struct {
      real64 degrees_of_freedom;
    } chi_squared;
    struct {
      real64 numerator_degrees;
      real64 denominator_degrees;
    } f;
    struct {
      real64 location;
      real64 scale;
    } cauchy;
    struct {
      real64 shape;
      real64 scale;
    } weibull;
    struct {
      real64 location;
      real64 scale;
    } laplace;
    struct {
      real64 location;
      real64 scale;
    } logistic;
    struct {
      real64 probability;
    } bernoulli;
    struct {
      uint64 trials;
      real64 probability;
    } binomial;
    struct {
      real64 rate;
    } poisson;
    struct {
      real64 probability;
    } geometric;
    struct {
      real64 successes;
      real64 probability;
    } negative_binomial;
  } parameters;
} BProbabilityDistributionDescriptor;
```

scalar distribution parameters, copied into an owned validated model.

all real parameters must be finite. Shapes/scales/deviations/rates
are positive except Poisson permits rate zero. Uniform requires minimum\<maximum.
Location parameters are
unrestricted finite values. Bernoulli/binomial probabilities are in \[0,1\];
geometric/negative-binomial probabilities are in (0,1\]. Geometric and negative
binomial count failures starting at zero. Negative-binomial successes is a
positive real shape (an integer gives failures before that many successes).
Binomial trials, Poisson rate, and negative-binomial shape cannot exceed
BLAZE_PROBABILITY_COUNT_MAX_F64, the exact integer scalar range.

**Ownership:** no owned pointers; configuration and detached snapshot only.

### `BProbabilityDistribution`

```c
typedef struct BProbabilityDistribution BProbabilityDistribution;
```

### `blaze_probability_distribution_create`, `blaze_probability_distribution_parameters_set`, `blaze_probability_distribution_descriptor_get`, `blaze_probability_distribution_destroy`

```c
extern NEXUS_NODISCARD BMathStatus blaze_probability_distribution_create(const BProbabilityDistributionDescriptor *descriptor,
                                                                         BProbabilityDistribution                **out_model);
extern NEXUS_NODISCARD BMathStatus blaze_probability_distribution_parameters_set(BProbabilityDistribution                 *model,
                                                                                 const BProbabilityDistributionDescriptor *descriptor);
extern void blaze_probability_distribution_descriptor_get(const BProbabilityDistribution *model, BProbabilityDistributionDescriptor *out);
extern void blaze_probability_distribution_destroy(BProbabilityDistribution *model);
```

create/update/inspect/destroy a validated cached scalar distribution.

parameter changes validate and rebuild log-normalization caches
before commit. Getters return detached parameters. No RNG is stored.

**Returns:**

create/set return SUCCESS, INVALID_ARGUMENT for invalid parameters,
or NONFINITE/ROUNDOFF for unrepresentable normalization. Outputs/state commit on success.
NULL required pointers assert; create allocates through Nexus, destroy releases.

**Ownership:** model owns its scalar storage; descriptors remain caller-owned.

**Thread-safety:** const evaluation can be shared; caller synchronizes mutations.

**Complexity:** O(1) storage/setup; set/evaluation allocate nothing.

### `blaze_probability_distribution_log_density`, `blaze_probability_distribution_density`

```c
extern NEXUS_NODISCARD BMathStatus blaze_probability_distribution_log_density(const BProbabilityDistribution *model, real64 value, real64 *out);
extern NEXUS_NODISCARD BMathStatus blaze_probability_distribution_density(const BProbabilityDistribution *model, real64 value, real64 *out);
```

compute a scalar density/mass or its natural logarithm.

outside support the density is zero. Log zero is negative infinity. Mathematically singular endpoint densities can
return positive infinity. Finite-density overflow is an explicit failure;
log-density is preferable for likelihood work. NaN observations are rejected.
Discrete mass is zero for negative/noninteger values. Unbounded discrete laws
reject finite integer arguments above COUNT_MAX_F64 with ROUNDOFF.

**Returns:**

SUCCESS, NONFINITE, or ROUNDOFF; scalar output commits on success.
NULL pointers assert. No allocation; reentrant for independent outputs.

**Complexity:** O(1), excluding fixed-cost libm primitives.

### `blaze_probability_distribution_cdf`

```c
extern NEXUS_NODISCARD BMathStatus blaze_probability_distribution_cdf(const BProbabilityDistribution *model, real64 value, real64 tolerance,
                                                                      uint32 maximum_iterations, real64 *out_lower, real64 *out_upper,
                                                                      BSpecialFunctionResult *result);
```

compute F(x)=P(X\<=x) and P(X>x), with explicit recurrence limits.

continuous endpoints and +/-infinity use their limiting values;
Discrete observations are floored; finite counts above COUNT_MAX_F64 return
ROUNDOFF except known finite/degenerate supports. Tolerance in (0,1) controls special-function
updates, not a certified probability error. Closed forms need zero updates.
Complements/incomplete-function numerical limits follow the numerics APIs.

**Returns:**

SUCCESS, INVALID_ARGUMENT for tolerance, NONFINITE, ROUNDOFF, LIMIT,
or OVERLAP for the three outputs. NaN is rejected. All outputs except working
diagnostics commit together only on success. NULL pointers assert.

**Ownership:** disjoint caller outputs, no allocation. Thread-safety: shared const model.

**Complexity:** O(maximum_iterations) for incomplete functions, O(1) closed forms.

### `blaze_probability_distribution_quantile`

```c
extern NEXUS_NODISCARD BMathStatus blaze_probability_distribution_quantile(const BProbabilityDistribution *model, real64 probability,
                                                                           real64 absolute_tolerance, real64 relative_tolerance,
                                                                           uint32 maximum_evaluations, uint32 maximum_cdf_iterations,
                                                                           BCalculusResultf64 *out);
```

compute a scalar distribution quantile with a bounded numerical solve.

q in \[0,1\]. Continuous endpoint quantiles use support limits;
Numerical inversion reuses Blaze's bracketed root finder.
Absolute/relative tolerances control the working root bracket; CDF rounding
and conditioning remain additional limits. CDF recurrences use 8\*real64 epsilon
and maximum_cdf_iterations (also bounding normal log-tail recurrences).
Normal/lognormal inversion solves a standardized log-CDF and checks the
transformed working error against the requested tolerance. NaN probabilities
are invalid. Discrete laws return the smallest nonnegative integer k with
F(k)>=q using bounded integer search; tolerances do not relax that search.
Their absolute_error is zero for the integer search, not a CDF error guarantee.
Near an unresolved CDF jump, inversion returns ROUNDOFF instead of choosing a
count from an indistinguishable tail. Bernoulli thresholds use an exact
compensated comparison; known symmetric binomial medians use their identity.
Degenerate laws return their point for every q, including endpoints.

**Returns:**

SUCCESS, INVALID_ARGUMENT, LIMIT, NONFINITE, ROUNDOFF or NOT_BRACKETED.
BCalculusResultf64 carries value, estimated absolute error, evaluations, and
refinements; it is assigned only on success. NULL pointers assert.

**Ownership:** caller result; no allocation. Thread-safety: shared const model.

**Complexity:** O(maximum_evaluations\*maximum_cdf_iterations), O(1) scratch.

### `blaze_probability_distribution_sample`

```c
extern NEXUS_NODISCARD NexusError *blaze_probability_distribution_sample(const BProbabilityDistribution *model, NexusRandomGenerator *generator,
                                                                         uint32 maximum_iterations, real64 *out);
```

sample one scalar outcome using an external Nexus generator.

rejection/inversion work is bounded by the supplied budget;
no spare variate is stored in the model. Each nested rejection loop has
the given budget; extreme parameters can overflow samples or round them to
zero. Numerical/source failure leaves the output untouched. Discrete outputs
are exact integers no greater than COUNT_MAX_F64; oversized draws return
COUNT_RANGE, never a rounded integer. Degenerate laws draw no randomness.

**Returns:**

Nexus success or the original RNG exhaustion chain; probability range,
numerical, or iteration failures use the probability facility. Output commits
only on success; RNG state may advance on failure. NULL pointers assert.

**Ownership:**

model and generator are borrowed; no allocation on the successful
numerical path. Thread-safety: shared const model, independent/synchronized RNG.

**Complexity:** algorithm-dependent bounded work; no per-draw heap allocation.

## WEIGHTED CATEGORICAL DISTRIBUTIONS

### `BProbabilityCategorical`

```c
typedef struct BProbabilityCategorical BProbabilityCategorical;
```

### `BProbabilityCategoricalDescriptor`

```c
typedef struct BProbabilityCategoricalDescriptor {
  uint_large count;
  uint64     total_weight;
} BProbabilityCategoricalDescriptor;
```

detached categorical size and exact unsigned total weight.

**Ownership:** no owned pointers; editing a snapshot does not edit the model.

### `BProbabilityCategoricalItem`

```c
typedef struct BProbabilityCategoricalItem {
  uint64 weight;
  real64 probability;
} BProbabilityCategoricalItem;
```

detached category weight and its real64 normalized probability.

**Ownership:** no owned pointers; editing a snapshot does not edit the model.

### `blaze_probability_categorical_create`, `blaze_probability_categorical_weight_set`, `blaze_probability_categorical_descriptor_get`, `blaze_probability_categorical_item_get` and 1 more

```c
extern NEXUS_NODISCARD BMathStatus blaze_probability_categorical_create(const uint64 *weights, uint_large count, BProbabilityCategorical **out_model);
extern NEXUS_NODISCARD BMathStatus blaze_probability_categorical_weight_set(BProbabilityCategorical *model, uint_large index, uint64 weight);
extern void blaze_probability_categorical_descriptor_get(const BProbabilityCategorical *model, BProbabilityCategoricalDescriptor *out);
extern NEXUS_NODISCARD BMathStatus blaze_probability_categorical_item_get(const BProbabilityCategorical *model, uint_large index,
                                                                          BProbabilityCategoricalItem *out);
extern void                        blaze_probability_categorical_destroy(BProbabilityCategorical *model);
```

create/update/inspect/destroy an owned unsigned-weight categorical law.

categories are stable zero-based indices. Zero weights disable
categories; at least one must remain positive. The exact uint64 total must not
overflow. Weights are copied and cached cumulative real64 bands end at one.
A setter validates the replacement total before committing. Descriptor and
item getters return detached snapshots. No RNG is stored.

**Returns:**

create/set/item_get return SUCCESS or INVALID_ARGUMENT for zero size,
invalid index, overflowing total, or all-zero weights. Outputs/state commit
on success. Required NULL pointers assert; create allocates through Nexus.

**Ownership:**

create owns a model released by destroy; input weights are borrowed
only during create. Getters copy into caller storage.

**Thread-safety:** const inspection/sampling can be shared; synchronize mutations.

**Complexity:**

O(K) setup and setter time, O(K) model storage; O(1) getters. Setters
and successful sampling allocate nothing.

### `blaze_probability_categorical_sample`

```c
extern NEXUS_NODISCARD NexusError *blaze_probability_categorical_sample(const BProbabilityCategorical *model, NexusRandomGenerator *generator,
                                                                        uint_large *out_index);
```

sample one categorical index using an externally supplied generator.

binary search selects the first cumulative band strictly above a
uniform \[0,1) variate. Zero weights are never selected. A sole positive weight
is deterministic and draws no randomness. Extremely small positive weights
can have no real64 RNG draw in their rounded band. Original RNG errors are
propagated; output commits on success and RNG state can advance on failure.

**Ownership:** borrowed const model and generator; caller owns output index.

**Errors:**

required NULL pointers assert; otherwise returns Nexus success or the
original generator failure chain. No successful-path allocation.

**Thread-safety:** shared const model, independent or synchronized generators.

**Complexity:** O(log(K+1)) search time and O(1) scratch.

## MULTIVARIATE NORMAL DISTRIBUTIONS

### `BProbabilityMultivariateNormal`

```c
typedef struct BProbabilityMultivariateNormal BProbabilityMultivariateNormal;
```

### `BProbabilityMultivariateNormalDescriptor`

```c
typedef struct BProbabilityMultivariateNormalDescriptor {
  uint32     dimension;
  real64     log_determinant;
  uint_large parameter_scratch_count;
  uint_large evaluation_scratch_count;
  uint_large sampling_scratch_count;
} BProbabilityMultivariateNormalDescriptor;
```

detached multivariate normal dimension, covariance log determinant,
and caller workspace requirements in real64 elements.

**Ownership:** no owned pointers; editing a snapshot does not edit the model.

### `blaze_probability_multivariate_normal_create`, `blaze_probability_multivariate_normal_parameters_set`, `blaze_probability_multivariate_normal_descriptor_get`, `blaze_probability_multivariate_normal_destroy`

```c
extern NEXUS_NODISCARD BMathStatus blaze_probability_multivariate_normal_create(const real64 *mean, uint_large mean_capacity,
                                                                                const BMatrixNdConstf64         *covariance,
                                                                                real64                           relative_symmetry_tolerance,
                                                                                BProbabilityMultivariateNormal **out_model);
extern NEXUS_NODISCARD BMathStatus blaze_probability_multivariate_normal_parameters_set(BProbabilityMultivariateNormal *model, const real64 *mean,
                                                                                        uint_large mean_capacity, const BMatrixNdConstf64 *covariance,
                                                                                        real64 relative_symmetry_tolerance, real64 *workspace,
                                                                                        uint_large workspace_capacity);
extern void                        blaze_probability_multivariate_normal_descriptor_get(const BProbabilityMultivariateNormal     *model,
                                                                                        BProbabilityMultivariateNormalDescriptor *out);
extern void                        blaze_probability_multivariate_normal_destroy(BProbabilityMultivariateNormal *model);
```

create/update/inspect/destroy a cached real64 multivariate normal law.

covariance is a nonempty square SPD matrix; mean has at least
covariance.rows entries. Copies the mean and factors the covariance using
Blaze Cholesky with the explicit relative symmetry tolerance. No implicit
regularization, singular Gaussian measure, or RNG state is stored. Setters
stage a complete replacement in caller scratch before commit. Dimension is
fixed at creation; create a new model to change it. Parameter scratch needs
D\*D+D real64 elements, disjoint from mean/covariance; it may change on
failure. Successful setters allocate nothing.

**Returns:**

create/set return matrix validation/factor statuses: INVALID_ARGUMENT,
SHAPE_MISMATCH, WORKSPACE_TOO_SMALL, OVERLAP, NONFINITE, NOT_POSITIVE_DEFINITE. The
output/state commits only on success. Required NULL pointers assert.

**Ownership:**

create allocates through Nexus; destroy releases the model. Mean
and covariance are borrowed only during construction/update.

**Thread-safety:** const evaluation can be shared; caller synchronizes mutations.

**Complexity:** O(D^3) construction/update and O(D^2) storage; descriptor get O(1).

### `blaze_probability_multivariate_normal_factor_get`

```c
extern NEXUS_NODISCARD BMathStatus blaze_probability_multivariate_normal_factor_get(const BProbabilityMultivariateNormal *model, real64 *out_mean,
                                                                                    uint_large mean_capacity, BMatrixNdf64 *out_lower);
```

copy the mean and lower Cholesky factor into caller storage.

out_lower is a D-by-D view; row padding is preserved. The detached
factor satisfies covariance=L\*L^T. No writable model storage is exposed.

**Returns:**

SUCCESS, INVALID_ARGUMENT, SHAPE_MISMATCH, WORKSPACE_TOO_SMALL, or
OVERLAP for the two outputs. Required NULL pointers assert; outputs commit
together only after validation.

**Ownership:** caller owns disjoint output storage. No allocation.

**Thread-safety:** shared const model, independent outputs.

**Complexity:** O(D^2) time, O(1) scratch.

### `blaze_probability_multivariate_normal_log_density`, `blaze_probability_multivariate_normal_density`

```c
extern NEXUS_NODISCARD BMathStatus blaze_probability_multivariate_normal_log_density(const BProbabilityMultivariateNormal *model, const real64 *point,
                                                                                     uint_large point_capacity, real64 *workspace,
                                                                                     uint_large workspace_capacity, real64 *out);
extern NEXUS_NODISCARD BMathStatus blaze_probability_multivariate_normal_density(const BProbabilityMultivariateNormal *model, const real64 *point,
                                                                                 uint_large point_capacity, real64 *workspace,
                                                                                 uint_large workspace_capacity, real64 *out);
```

compute multivariate normal density or log density using cached factors.

log p(x)=-D\*log(2\*pi)/2-log(det(covariance))/2-
||L^-1\*(x-mean)||^2/2. All point entries must be finite. Evaluation workspace
holds D real64 entries; it must not overlap the D input entries or scalar
output. Caller may reuse it between calls. Numerical range failure is explicit.

**Returns:**

SUCCESS; INVALID_ARGUMENT for spans; WORKSPACE_TOO_SMALL for capacities;
OVERLAP; or NONFINITE for data/arithmetic. Scalar output commits on success;
workspace is working storage and can change on failure. Required NULL asserts.

**Ownership:** borrowed point/model; caller owns scratch and output; no allocation.

**Thread-safety:** shared const model with independent workspace/outputs.

**Complexity:** O(D^2) time and D caller scratch elements.

### `blaze_probability_multivariate_normal_sample`

```c
extern NEXUS_NODISCARD NexusError *blaze_probability_multivariate_normal_sample(const BProbabilityMultivariateNormal *model,
                                                                                NexusRandomGenerator *generator, uint32 maximum_iterations,
                                                                                real64 *workspace, uint_large workspace_capacity, real64 *out_point,
                                                                                uint_large point_capacity);
```

sample one multivariate normal point with an external Nexus generator.

generates independent Box-Muller normals then returns mean+L\*z.
Workspace requires 2\*D real64 entries disjoint from the D-entry output, which
commits only when every draw and transformation succeeds. RNG state and
scratch can change on failure. Each nested rejection uses maximum_iterations.

**Ownership:** borrowed model/generator, caller-owned workspace and output.

**Errors:**

required NULL pointers assert. Returns Nexus success/original source
chain, probability INVALID_ARGUMENT for spans/capacities/overlap, NUMERICAL
for arithmetic range failure, or ITERATION_LIMIT. No success-path allocation.

**Thread-safety:** shared const model, independent/synchronized RNGs and outputs.

**Complexity:** O(D^2) transform work, bounded rejection work, 2\*D caller scratch.

### `blaze_probability_sample_count_estimate`

```c
extern NEXUS_NODISCARD NexusError *blaze_probability_sample_count_estimate(real64 absolute_error, real64 failure_probability, uint64 *out_count);
```

estimates sufficient independent Bernoulli observations using Hoeffding.

Returns ceil(log(2 / failure_probability) / (2 \* absolute_error^2)).
Applies to one empirical frequency, or means of independent \[0,1\] variables,
at one fixed sample size. It does not apply to dependent Markov observations,
simultaneous bounds for every state, or repeated optional stopping.

**Params:**

- `out_count` out; assigned only on success

**Ownership:** output storage is borrowed, never retained.

**Errors:**

NULL output asserts. Accuracy outside (0,1\], failure probability outside
(0,1), and non-finite inputs return GLOBAL_BLAZE_ERROR_PROBABILITY_INVALID_ARGUMENT.
An unrepresentable result returns GLOBAL_BLAZE_ERROR_PROBABILITY_COUNT_RANGE.

**Complexity:** O(1) time and space; no allocation.

## INFERENCE

### `BInferenceTest`

```c
typedef struct BInferenceTest {
  real64 statistic;
  real64 degrees_of_freedom;
  real64 denominator_degrees;
  real64 p_value;
} BInferenceTest;
```

the outcome of a hypothesis test.

**Params:**

- `statistic` t, chi square, F or U
- `degrees_of_freedom` of the statistic; for F the numerator's; 0 for U
- `denominator_degrees` for F; otherwise 0
- `p_value` two-sided: the chance, if the null hypothesis holds, of a
  result at least this extreme

### `BInferenceStatisticFunc`

The estimate of interest, computed from a sample.

```c
typedef real64 (*BInferenceStatisticFunc)(const real64 *sample, size_t count, void *user_data);
```

### `BInferenceBandwidth`

```c
typedef enum BInferenceBandwidth {
  BIB_ROBUST,
  BIB_NORMAL
} BInferenceBandwidth;
```

how blaze_inference_kde_bandwidth_get chooses a width.
BIB_ROBUST  0.9 min(deviation, IQR / 1.34) n^-1/5; tolerates outliers and skew
BIB_NORMAL  1.059 deviation n^-1/5; best when the data are normal

### `blaze_inference_t_one_sample_test`

```c
extern NEXUS_NODISCARD BMathStatus blaze_inference_t_one_sample_test(const real64 *values, size_t count, real64 expected_mean, BInferenceTest *out);
```

Student's t test of a mean, or of paired differences.

**Returns:**

BMS_SUCCESS, BMS_INVALID_ARGUMENT for fewer than 2 values,
BMS_NONFINITE for non-finite values or values that do not vary.

**Errors:** NULL pointers assert.

### `blaze_inference_t_two_sample_test`

```c
extern NEXUS_NODISCARD BMathStatus blaze_inference_t_two_sample_test(const real64 *first, size_t first_count, const real64 *second,
                                                                     size_t second_count, boolean equal_variances, BInferenceTest *out);
```

t test that two means are equal.

**Params:**

- `equal_variances` TRUE pools the variances (Student); FALSE is Welch's test

**Returns:** as blaze_inference_t_one_sample_test.

**Errors:** NULL pointers assert.

### `blaze_inference_chi_square_fit_test`

```c
extern NEXUS_NODISCARD BMathStatus blaze_inference_chi_square_fit_test(const real64 *observed, const real64 *expected, size_t categories,
                                                                       size_t fitted_parameters, BInferenceTest *out);
```

Pearson's chi square test of counts against expected counts.

**Params:**

- `fitted_parameters` parameters of the expectation estimated from these data

**Returns:**

BMS_SUCCESS, or BMS_INVALID_ARGUMENT for a negative count, a
nonpositive expectation, totals that differ, or no degrees of freedom left.

**Errors:** NULL pointers assert.

### `blaze_inference_chi_square_independence_test`

```c
extern NEXUS_NODISCARD BMathStatus blaze_inference_chi_square_independence_test(const BMatrixNdConstf64 *table, real64 *workspace,
                                                                                size_t workspace_count, BInferenceTest *out);
```

chi square test that the rows and columns of a table of counts are independent.

no continuity correction.

**Params:**

- `workspace` rows + columns entries

**Returns:**

BMS_SUCCESS, BMS_INVALID_ARGUMENT for a table below 2 by 2, a negative
count or an empty row or column, or BMS_WORKSPACE_TOO_SMALL.

**Errors:** NULL pointers assert.

### `blaze_inference_anova_test`

```c
extern NEXUS_NODISCARD BMathStatus blaze_inference_anova_test(const real64 *values, const size_t *group_sizes, size_t group_count,
                                                              BInferenceTest *out);
```

one-way analysis of variance: are all group means equal?

**Params:**

- `values` the groups one after another
- `group_sizes` observations in each

**Returns:**

BMS_SUCCESS, BMS_INVALID_ARGUMENT for fewer than 2 groups, an empty
group or no spare observation, or BMS_NONFINITE when no group varies.

**Errors:** NULL pointers assert.

### `blaze_inference_mann_whitney_test`

```c
extern NEXUS_NODISCARD BMathStatus blaze_inference_mann_whitney_test(const real64 *first, size_t first_count, const real64 *second,
                                                                     size_t second_count, real64 *workspace, size_t workspace_count,
                                                                     BInferenceTest *out);
```

Mann-Whitney U test that neither sample tends to be larger.

normal approximation with tie and continuity corrections; with
fewer than about 8 values a side it is rough. The statistic is U of the first.

**Params:**

- `workspace` first_count + second_count entries

**Returns:**

BMS_SUCCESS, BMS_INVALID_ARGUMENT for an empty sample,
BMS_WORKSPACE_TOO_SMALL, or BMS_NONFINITE (also when every value is equal).

**Errors:** NULL pointers assert.

### `blaze_inference_mean_interval_compute`

```c
extern NEXUS_NODISCARD BMathStatus blaze_inference_mean_interval_compute(const real64 *values, size_t count, real64 confidence, real64 *out_lower,
                                                                         real64 *out_upper);
```

a t confidence interval for a mean.

**Params:**

- `confidence` in (0, 1), such as 0.95

**Returns:**

BMS_SUCCESS, BMS_INVALID_ARGUMENT, BMS_NONFINITE, or a status from the
quantile solver.

**Errors:** NULL pointers assert.

### `blaze_inference_proportion_interval_compute`

```c
extern NEXUS_NODISCARD BMathStatus blaze_inference_proportion_interval_compute(uint64 successes, uint64 trials, real64 confidence, real64 *out_lower,
                                                                               real64 *out_upper);
```

Wilson's confidence interval for a proportion; stays inside \[0, 1\].

**Returns:** as blaze_inference_mean_interval_compute; at least one trial.

**Errors:** NULL pointers assert.

### `blaze_inference_jackknife_estimate`

```c
extern NEXUS_NODISCARD BMathStatus blaze_inference_jackknife_estimate(const real64 *values, size_t count, BInferenceStatisticFunc statistic,
                                                                      void *user_data, real64 *workspace, size_t workspace_count,
                                                                      real64 *out_estimate, real64 *out_bias, real64 *out_standard_error);
```

jackknife estimate of a statistic's bias and standard error.

recomputes the statistic leaving one value out at a time.
estimate - bias is the corrected estimate. Unreliable for statistics that
jump, such as the median.

**Params:**

- `workspace` count - 1 entries

**Returns:**

BMS_SUCCESS, BMS_INVALID_ARGUMENT for fewer than 2 values,
BMS_WORKSPACE_TOO_SMALL, or BMS_NONFINITE when the statistic is not finite.

**Errors:** NULL pointers assert.

**Complexity:** count + 1 calls of the statistic.

### `blaze_inference_bootstrap_resample`

```c
extern NEXUS_NODISCARD BMathStatus blaze_inference_bootstrap_resample(const real64 *values, size_t count, BInferenceStatisticFunc statistic,
                                                                      void *user_data, uint64 seed, size_t replicates, real64 *out_replicates,
                                                                      real64 *workspace, size_t workspace_count);
```

bootstrap: the statistic of many resamples drawn with replacement.

The quantiles of the replicates (blaze_statistics_quantilesf64) give a
percentile interval; their deviation estimates the standard error. The same
seed gives the same replicates.

**Params:**

- `out_replicates` replicates entries
- `workspace` count entries

**Returns:**

BMS_SUCCESS, BMS_INVALID_ARGUMENT for no values or replicates,
BMS_WORKSPACE_TOO_SMALL, or BMS_NONFINITE when a replicate is not finite.

**Errors:** NULL pointers assert.

### `blaze_inference_kde_bandwidth_get`

```c
extern NEXUS_NODISCARD BMathStatus blaze_inference_kde_bandwidth_get(const real64 *values, size_t count, BInferenceBandwidth rule, real64 *workspace,
                                                                     size_t workspace_count, real64 *out);
```

a bandwidth for a Gaussian kernel density estimate.

**Params:**

- `workspace` count entries

**Returns:**

BMS_SUCCESS, BMS_INVALID_ARGUMENT for fewer than 2 values,
BMS_WORKSPACE_TOO_SMALL, or BMS_NONFINITE (also when the values do not vary).

**Errors:** NULL pointers assert.

### `blaze_inference_kde_evaluate`

```c
extern NEXUS_NODISCARD BMathStatus blaze_inference_kde_evaluate(const real64 *values, size_t count, real64 bandwidth, const real64 *points,
                                                                size_t point_count, real64 *out_density);
```

the Gaussian kernel density estimate at each point.

**Returns:**

BMS_SUCCESS, or BMS_INVALID_ARGUMENT for no values or a bandwidth that
is not positive.

**Errors:** NULL pointers assert.

**Complexity:** O(count point_count).

### `blaze_inference_distribution_fit`

```c
extern NEXUS_NODISCARD BMathStatus blaze_inference_distribution_fit(BProbabilityDistributionKind kind, const real64 *values, size_t count,
                                                                    BProbabilityDistributionDescriptor *out);
```

maximum likelihood parameters of a distribution.

Normal, lognormal, exponential, uniform, Poisson, Bernoulli and geometric
have closed forms. For the others, minimize the negative log density with
blaze_optimization_minimize.

**Returns:**

BMS_SUCCESS, or BMS_INVALID_ARGUMENT for another kind, values outside
the distribution's support, or values that give no valid parameter.

**Errors:** NULL pointers assert.

### `blaze_inference_beta_posterior_compute`, `blaze_inference_gamma_posterior_compute`, `blaze_inference_normal_posterior_compute`

```c
extern NEXUS_NODISCARD BMathStatus blaze_inference_beta_posterior_compute(const BProbabilityDistributionDescriptor *prior, uint64 successes,
                                                                          uint64 trials, BProbabilityDistributionDescriptor *out);
extern NEXUS_NODISCARD BMathStatus blaze_inference_gamma_posterior_compute(const BProbabilityDistributionDescriptor *prior, const real64 *counts,
                                                                           size_t count, BProbabilityDistributionDescriptor *out);
extern NEXUS_NODISCARD BMathStatus blaze_inference_normal_posterior_compute(const BProbabilityDistributionDescriptor *prior, const real64 *values,
                                                                            size_t count, real64 known_deviation,
                                                                            BProbabilityDistributionDescriptor *out);
```

Bayesian updates with conjugate priors: the posterior has the prior's family.

**Params:**

- `prior` beta for a success probability; gamma for a Poisson rate; normal for
  the mean of normal values of known deviation

**Returns:** BMS_SUCCESS, or BMS_INVALID_ARGUMENT for the wrong kind or bad data.

**Errors:** NULL pointers assert.

## INFORMATION

### `blaze_information_entropy_compute`, `blaze_information_cross_entropy_compute`, `blaze_information_kl_divergence_compute`, `blaze_information_js_divergence_compute`

```c
extern NEXUS_NODISCARD BMathStatus blaze_information_entropy_compute(const real64 *weights, size_t count, real64 *out);
extern NEXUS_NODISCARD BMathStatus blaze_information_cross_entropy_compute(const real64 *first, const real64 *second, size_t count, real64 *out);
extern NEXUS_NODISCARD BMathStatus blaze_information_kl_divergence_compute(const real64 *first, const real64 *second, size_t count, real64 *out);
extern NEXUS_NODISCARD BMathStatus blaze_information_js_divergence_compute(const real64 *first, const real64 *second, size_t count, real64 *out);
```

information measures of discrete distributions, in nats.

Weights are probabilities or counts: each array is normalized by its own sum.
0 log 0 counts as 0. A divergence is infinite where the second distribution
gives no weight to an outcome the first one has.

**Returns:**

BMS_SUCCESS, or BMS_INVALID_ARGUMENT for no outcomes, a negative or
non-finite weight, or weights that sum to nothing.

**Errors:** NULL pointers assert.

**Complexity:** O(count); no allocation.

### `blaze_information_mutual_compute`

```c
extern NEXUS_NODISCARD BMathStatus blaze_information_mutual_compute(const BMatrixNdConstf64 *joint, real64 *workspace, size_t workspace_count,
                                                                    real64 *out);
```

mutual information of the two variables of a joint table of weights.

**Params:**

- `workspace` rows + columns entries

**Returns:** as blaze_information_entropy_compute, or BMS_WORKSPACE_TOO_SMALL.

**Errors:** NULL pointers assert.

**Complexity:** O(rows columns).

## MONTE CARLO

### `BMonteCarloFunc`

A function of a point: an integrand, or the logarithm of an unnormalized density.

```c
typedef real64 (*BMonteCarloFunc)(const real64 *point, size_t dimension, void *user_data);
```

### `blaze_montecarlo_integral_estimate`

```c
extern NEXUS_NODISCARD BMathStatus blaze_montecarlo_integral_estimate(BMonteCarloFunc function, void *user_data, const real64 *lower,
                                                                      const real64 *upper, size_t dimension, size_t samples, uint64 seed,
                                                                      real64 *workspace, real64 *out_value, real64 *out_standard_error);
```

integrate over a box by averaging the function at uniform random points.

The error falls as one over the square root of the samples in any number of
dimensions. The same seed gives the same result.

**Params:**

- `lower, upper` dimension entries each
- `samples` at least 2
- `workspace` dimension entries

**Returns:**

BMS_SUCCESS, BMS_INVALID_ARGUMENT for an empty or unbounded box or too
few samples, or BMS_NONFINITE when the function is not finite somewhere.

**Errors:** NULL pointers assert.

### `blaze_montecarlo_metropolis_sample`

```c
extern NEXUS_NODISCARD BMathStatus blaze_montecarlo_metropolis_sample(BMonteCarloFunc log_density, void *user_data, const real64 *start,
                                                                      const real64 *proposal_scale, size_t dimension, size_t burn_in, size_t thinning,
                                                                      uint64 seed, BMatrixNdf64 *out_samples, real64 *workspace,
                                                                      real64 *out_acceptance);
```

draw from an unnormalized density by random-walk Metropolis.

Proposes a normal step around the current point and keeps it with the ratio
of densities. During burn-in the steps are scaled towards the acceptance rate
that mixes best (0.44 in one dimension, 0.234 otherwise); after it they are
fixed. Successive samples are correlated: thinning spaces them out.

**Params:**

- `start` dimension entries, where the log density is finite
- `proposal_scale` typical step per parameter, positive
- `burn_in` steps discarded first
- `thinning` steps per kept sample, at least 1
- `out_samples` one kept sample per row, by dimension columns
- `workspace` 3 \* dimension entries
- `out_acceptance` share of proposals kept after burn-in

**Returns:**

BMS_SUCCESS, BMS_INVALID_ARGUMENT, BMS_SHAPE_MISMATCH or
BMS_NONFINITE (a NaN or infinitely large density, or a bad start).

**Errors:** NULL pointers assert.

## METRICS

### `BMetricsRegression`

```c
typedef struct BMetricsRegression {
  real64 mean_squared_error;
  real64 root_mean_squared_error;
  real64 mean_absolute_error;
  real64 maximum_error;
  real64 mean_absolute_percentage_error;
  real64 r_squared;
  real64 explained_variance;
} BMetricsRegression;
```

how far predictions are from targets.

**Params:**

- `mean_absolute_percentage_error` as a share, not a percentage
- `r_squared` 1 - residual / total sum of squares
- `explained_variance` 1 - residual variance / target variance; it
  forgives a constant offset, r_squared does not

### `BMetricsClass`

Summary: one class of a confusion matrix.

```c
typedef struct BMetricsClass {
  real64 precision; /* 0 when the class was never predicted */
  real64 recall;    /* 0 when it never occurred */
  real64 f1;
  uint64 support; /* times it occurred */
} BMetricsClass;
```

### `BMetricsClassification`

```c
typedef struct BMetricsClassification {
  real64 accuracy;
  real64 balanced_accuracy;
  real64 macro_precision;
  real64 macro_recall;
  real64 macro_f1;
  real64 weighted_f1; /* by support */
  real64 matthews;    /* correlation, 0 when undefined */
  real64 kappa;       /* Cohen's; NaN when chance agreement is certain */
} BMetricsClassification;
```

summary scores of a confusion matrix.

macro averages run over the classes that occurred or were
predicted; balanced accuracy is the mean recall of those that occurred.

### `BMetricsRanking`

Summary: how well scores order two classes.

```c
typedef struct BMetricsRanking {
  real64 roc_auc;           /* ties count half */
  real64 average_precision; /* precision weighted by each gain in recall */
} BMetricsRanking;
```

### `BMetricsProbability`

```c
typedef struct BMetricsProbability {
  real64 log_loss;
  real64 brier;
} BMetricsProbability;
```

how good predicted probabilities are; smaller is better.

**Params:**

- `log_loss` mean -log of the probability given to what happened
- `brier` mean squared distance to the outcome, summed over all classes (twice
  the two class convention that looks at one class)

### `BMetricsCriteria`

Summary: model selection criteria; smaller is better.

```c
typedef struct BMetricsCriteria {
  real64 aic;
  real64 aicc; /* corrected for small samples; infinite when there are too few */
  real64 bic;
  real64 hqic;
} BMetricsCriteria;
```

### `BMetricsAgreement`

Summary: agreement of a clustering with known classes.

```c
typedef struct BMetricsAgreement {
  real64 adjusted_rand_index;
  real64 normalized_mutual_information; /* over the mean of both entropies */
  real64 homogeneity;                   /* each cluster holds one class */
  real64 completeness;                  /* each class sits in one cluster */
  real64 v_measure;
  real64 fowlkes_mallows;
} BMetricsAgreement;
```

### `BMetricsDispersion`

Summary: how compact and separate clusters are, from the data alone.

```c
typedef struct BMetricsDispersion {
  real64 davies_bouldin;    /* smaller is better */
  real64 calinski_harabasz; /* larger is better */
} BMetricsDispersion;
```

### `blaze_metrics_regression_compute`

```c
extern NEXUS_NODISCARD BMathStatus blaze_metrics_regression_compute(const real64 *targets, const real64 *predictions, const real64 *weights,
                                                                    size_t count, BMetricsRegression *out);
```

regression errors.

**Params:**

- `weights` NULL, or a non-negative weight per observation

**Returns:** BMS_SUCCESS, BMS_INVALID_ARGUMENT or BMS_NONFINITE.

**Errors:** NULL pointers (other than weights) assert.

### `blaze_metrics_confusion_compute`

```c
extern NEXUS_NODISCARD BMathStatus blaze_metrics_confusion_compute(const uint32 *truth, const uint32 *predicted, size_t count, uint32 classes,
                                                                   uint64 *out);
```

count how often each true class was predicted as each class.

**Params:**

- `out` classes \* classes entries; row = truth, column = prediction

**Returns:** BMS_SUCCESS or BMS_INVALID_ARGUMENT (also a label of classes or more).

**Errors:** NULL pointers assert.

### `blaze_metrics_classification_compute`

```c
extern NEXUS_NODISCARD BMathStatus blaze_metrics_classification_compute(const uint64 *confusion, uint32 classes, BMetricsClass *per_class,
                                                                        BMetricsClassification *out);
```

scores of a confusion matrix.

**Params:**

- `per_class` NULL, or classes entries

**Returns:** BMS_SUCCESS, or BMS_INVALID_ARGUMENT for an empty matrix.

**Errors:** NULL confusion or out asserts.

**Complexity:** O(classes^2).

### `blaze_metrics_ranking_compute`

```c
extern NEXUS_NODISCARD BMathStatus blaze_metrics_ranking_compute(const real64 *scores, const uint32 *labels, size_t count, real64 *workspace,
                                                                 size_t workspace_count, BMetricsRanking *out);
```

ROC AUC and average precision of scores for two classes.

**Params:**

- `labels` 0 or 1, both present
- `workspace` 3 \* count entries

**Returns:**

BMS_SUCCESS, BMS_INVALID_ARGUMENT, BMS_WORKSPACE_TOO_SMALL or
BMS_NONFINITE for a NaN score.

**Errors:** NULL pointers assert.

**Complexity:** O(count).

### `blaze_metrics_probability_compute`

```c
extern NEXUS_NODISCARD BMathStatus blaze_metrics_probability_compute(const BMatrixNdConstf64 *probabilities, const uint32 *labels,
                                                                     BMetricsProbability *out);
```

log loss and Brier score of predicted class probabilities.

**Params:**

- `probabilities` observations by classes, rows summing to 1

**Returns:** BMS_SUCCESS or BMS_INVALID_ARGUMENT (a label or probability out of range).

**Errors:** NULL pointers assert.

### `blaze_metrics_criteria_compute`

```c
extern NEXUS_NODISCARD BMathStatus blaze_metrics_criteria_compute(real64 log_likelihood, size_t parameters, size_t observations,
                                                                  BMetricsCriteria *out);
```

AIC, corrected AIC, BIC and Hannan-Quinn from a model's log likelihood.

**Returns:**

BMS_SUCCESS, or BMS_INVALID_ARGUMENT for fewer than 2 observations or a
log likelihood that is not finite.

**Errors:** a NULL out asserts.

### `blaze_metrics_agreement_compute`

```c
extern NEXUS_NODISCARD BMathStatus blaze_metrics_agreement_compute(const uint32 *truth, const uint32 *found, size_t count, uint32 truth_classes,
                                                                   uint32 found_classes, real64 *workspace, size_t workspace_count,
                                                                   BMetricsAgreement *out);
```

compare two labellings of the same observations; names do not matter.

**Params:**

- `workspace` truth_classes \* found_classes + 2 \* (truth_classes + found_classes) entries

**Returns:** BMS_SUCCESS, BMS_INVALID_ARGUMENT or BMS_WORKSPACE_TOO_SMALL.

**Errors:** NULL pointers assert.

### `blaze_metrics_silhouette_compute`

```c
extern NEXUS_NODISCARD BMathStatus blaze_metrics_silhouette_compute(const BMatrixNdConstf64 *observations, const uint32 *labels, uint32 clusters,
                                                                    real64 *silhouettes, real64 *workspace, size_t workspace_count, real64 *out_mean);
```

the mean silhouette: how much nearer each observation is to its own
cluster than to the next one, from -1 to 1.

**Params:**

- `labels` cluster of each observation; 2 to rows - 1 clusters, none empty
- `silhouettes` NULL, or one per observation
- `workspace` rows \* clusters + clusters entries

**Returns:**

BMS_SUCCESS, BMS_INVALID_ARGUMENT, BMS_WORKSPACE_TOO_SMALL or
BMS_NONFINITE.

**Errors:** NULL pointers (other than silhouettes) assert.

**Complexity:** O(rows^2 columns).

### `blaze_metrics_dispersion_compute`

```c
extern NEXUS_NODISCARD BMathStatus blaze_metrics_dispersion_compute(const BMatrixNdConstf64 *observations, const uint32 *labels, uint32 clusters,
                                                                    real64 *workspace, size_t workspace_count, BMetricsDispersion *out);
```

the Davies-Bouldin and Calinski-Harabasz indices.

**Params:**

- `workspace` clusters \* columns + 2 \* clusters + columns entries

**Returns:** as blaze_metrics_silhouette_compute.

**Errors:** NULL pointers assert.

**Complexity:** O(rows columns + clusters^2 columns).
