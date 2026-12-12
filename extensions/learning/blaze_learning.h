#ifndef MR_HOORN_BLAZE_LEARNING_H
#define MR_HOORN_BLAZE_LEARNING_H

/*
Summary: models fitted to data.
Layer: an extension of Blaze; uses the core and the optimization extension.
Description:
  Observations are a matrix with one row per observation and one column per
  feature. Nothing allocates: scratch comes from the caller, sized by the
  matching workspace count getter.
*/

#include <nexus.h>
#include <blaze.h>
#include <blaze_optimization.h>

/* -------------------------------------------------------------------------- */
/* REGRESSION                                                                 */
/* -------------------------------------------------------------------------- */

/*
Summary: how a lasso fit ended.
Params:
  duality_gap  distance from the optimum of the objective, at most
  sweeps       passes over all features
*/
typedef struct BRegressionLassoResult {
  real64 duality_gap;
  uint32 sweeps;
} BRegressionLassoResult;

/*
Summary: real64 scratch elements blaze_regression_linear_fit needs.
Returns: BMS_SUCCESS, or BMS_INVALID_ARGUMENT for empty or oversized extents.
Errors: a NULL out_count asserts.
*/
extern NEXUS_NODISCARD BMathStatus blaze_regression_linear_workspace_count_get(uint32 rows, uint32 columns, size_t *out_count);

/*
Summary: least squares, plain or ridge.
Description:
  Minimizes |y - b0 - X b|^2 + penalty |b|^2 by pivoted QR; the intercept is not
  penalized. A penalty of 0 is ordinary least squares.
Params:
  observations       rows by columns
  targets            rows entries
  penalty            ridge strength, finite and not negative
  with_intercept     FALSE fixes b0 at 0
  out_coefficients   columns entries
  out_intercept      b0
Returns: BMS_SUCCESS, BMS_SINGULAR when the penalty is 0 and the columns are not
  independent (or fewer observations than features), BMS_INVALID_ARGUMENT,
  BMS_NONFINITE, BMS_WORKSPACE_TOO_SMALL or BMS_OVERLAP. Outputs are untouched
  on failure.
Errors: NULL pointers assert.
Ownership: every pointer is borrowed; nothing is retained.
Complexity: O(rows columns^2).
*/
extern NEXUS_NODISCARD BMathStatus blaze_regression_linear_fit(const BMatrixNdConstf64 *observations, const real64 *targets, real64 penalty,
                                                               boolean with_intercept, real64 *out_coefficients, real64 *out_intercept,
                                                               real64 *workspace, size_t workspace_count);

/*
Summary: out[i] = intercept + observations row i . coefficients.
Returns: BMS_SUCCESS, or BMS_INVALID_ARGUMENT for a malformed matrix.
Errors: NULL pointers assert.
*/
extern NEXUS_NODISCARD BMathStatus blaze_regression_linear_predict(const BMatrixNdConstf64 *observations, const real64 *coefficients,
                                                                   real64 intercept, real64 *out);

/*
Summary: real64 scratch elements blaze_regression_lasso_fit needs.
Returns: BMS_SUCCESS, or BMS_INVALID_ARGUMENT for empty or oversized extents.
Errors: a NULL out_count asserts.
*/
extern NEXUS_NODISCARD BMathStatus blaze_regression_lasso_workspace_count_get(uint32 rows, uint32 columns, size_t *out_count);

/*
Summary: least squares with an L1 penalty, which sets coefficients to zero.
Description:
  Minimizes |y - b0 - X b|^2 / (2 rows) + penalty |b|_1 by coordinate descent,
  stopping when the duality gap is at most tolerance |y - mean|^2 / rows.
Params:
  penalty         finite and not negative
  tolerance       relative gap accepted, positive
  maximum_sweeps  at least 1
  coefficients    columns entries: the start in (zeros, or a neighbouring
                  penalty's solution), the fit out
Returns: BMS_SUCCESS, BMS_LIMIT with the last iterate, BMS_INVALID_ARGUMENT,
  BMS_NONFINITE, BMS_WORKSPACE_TOO_SMALL or BMS_OVERLAP.
Errors: NULL pointers assert.
Complexity: O(rows columns) per sweep; keeps a column-major copy of the data.
*/
extern NEXUS_NODISCARD BMathStatus blaze_regression_lasso_fit(const BMatrixNdConstf64 *observations, const real64 *targets, real64 penalty,
                                                              real64 tolerance, uint32 maximum_sweeps, boolean with_intercept, real64 *coefficients,
                                                              real64 *out_intercept, real64 *workspace, size_t workspace_count,
                                                              BRegressionLassoResult *out_result);

/*
Summary: real64 scratch elements blaze_regression_logistic_fit needs.
Returns: BMS_SUCCESS, or BMS_INVALID_ARGUMENT for empty or oversized extents.
Errors: a NULL out_count asserts.
*/
extern NEXUS_NODISCARD BMathStatus blaze_regression_logistic_workspace_count_get(uint32 rows, uint32 columns, size_t *out_count);

/*
Summary: two-class logistic regression.
Description:
  Minimizes the summed log loss plus penalty |b|^2 / 2 by Newton's method; the
  intercept is not penalized. Perfectly separable classes have no finite minimum
  without a penalty.
Params:
  labels          rows entries, each 0 or 1
  penalty         finite and not negative
  tolerance       largest gradient component per observation accepted, positive
  maximum_iterations  at least 1
  coefficients    columns entries: the start in, the fit out
  intercept       the start in, the fit out; left alone without an intercept
  out_result      how the search ended
Returns: as blaze_optimization_minimize, plus BMS_INVALID_ARGUMENT for a label
  other than 0 or 1.
Errors: NULL pointers assert.
Complexity: O(rows columns^2 + columns^3) per iteration.
*/
extern NEXUS_NODISCARD BMathStatus blaze_regression_logistic_fit(const BMatrixNdConstf64 *observations, const real64 *labels, real64 penalty,
                                                                 real64 tolerance, uint32 maximum_iterations, boolean with_intercept,
                                                                 real64 *coefficients, real64 *intercept, real64 *workspace, size_t workspace_count,
                                                                 BOptimizationResult *out_result);

/*
Summary: out[i] = probability that observation i has label 1.
Returns: BMS_SUCCESS, or BMS_INVALID_ARGUMENT for a malformed matrix.
Errors: NULL pointers assert.
*/
extern NEXUS_NODISCARD BMathStatus blaze_regression_logistic_predict(const BMatrixNdConstf64 *observations, const real64 *coefficients,
                                                                     real64 intercept, real64 *out);

/*
Summary: real64 scratch elements blaze_regression_polynomial_fit needs.
Returns: BMS_SUCCESS, or BMS_INVALID_ARGUMENT for no points, degree 0 or an
  oversized request.
Errors: a NULL out_count asserts.
*/
extern NEXUS_NODISCARD BMathStatus blaze_regression_polynomial_workspace_count_get(uint32 count, uint32 degree, size_t *out_count);

/*
Summary: fit a polynomial of a given degree to points.
Description:
  The points are moved to [-1, 1] before fitting, which keeps high degrees
  well conditioned, and the coefficients are in that variable:
  blaze_polynomial_evaluatef64(out_coefficients, degree + 1,
                               (x - *out_center) / *out_half_width).
Params:
  out_coefficients  degree + 1 entries, constant term first
Returns: BMS_SUCCESS, BMS_SINGULAR when there are fewer distinct x than
  coefficients, BMS_INVALID_ARGUMENT, BMS_NONFINITE or BMS_WORKSPACE_TOO_SMALL.
Errors: NULL pointers assert.
Complexity: O(count degree^2).
*/
extern NEXUS_NODISCARD BMathStatus blaze_regression_polynomial_fit(const real64 *x, const real64 *y, uint32 count, uint32 degree,
                                                                   real64 *out_coefficients, real64 *out_center, real64 *out_half_width,
                                                                   real64 *workspace, size_t workspace_count);

/* -------------------------------------------------------------------------- */
/* PRINCIPAL COMPONENTS                                                       */
/* -------------------------------------------------------------------------- */

/*
Summary: real64 scratch elements blaze_pca_fit needs.
Returns: BMS_SUCCESS, or BMS_INVALID_ARGUMENT for empty or oversized extents.
Errors: a NULL out_count asserts.
*/
extern NEXUS_NODISCARD BMathStatus blaze_pca_workspace_count_get(uint32 rows, uint32 columns, size_t *out_count);

/*
Summary: the directions along which the observations vary most.
Description:
  Singular value decomposition of the centred data. Each component's largest
  entry is made positive, so equal data gives equal components.
Params:
  observations      at least 2 rows
  out_mean          columns entries
  out_components    one component per row, by columns; its row count chooses how
                    many, at most min(rows, columns)
  out_variance      one entry per component: variance along it (divisor rows - 1),
                    largest first
Returns: BMS_SUCCESS, BMS_INVALID_ARGUMENT, BMS_SHAPE_MISMATCH,
  BMS_WORKSPACE_TOO_SMALL, BMS_NONFINITE, BMS_LIMIT or BMS_ROUNDOFF.
Errors: NULL pointers assert.
Complexity: that of blaze_matrixnd_svdf64.
*/
extern NEXUS_NODISCARD BMathStatus blaze_pca_fit(const BMatrixNdConstf64 *observations, real64 *out_mean, BMatrixNdf64 *out_components,
                                                 real64 *out_variance, real64 *workspace, size_t workspace_count);

/*
Summary: coordinates of observations along fitted components.
Params:
  mean, components  from blaze_pca_fit
  out               one row per observation, one column per component
  workspace         columns entries
Returns: BMS_SUCCESS, BMS_INVALID_ARGUMENT or BMS_SHAPE_MISMATCH.
Errors: NULL pointers assert.
*/
extern NEXUS_NODISCARD BMathStatus blaze_pca_transform(const BMatrixNdConstf64 *observations, const real64 *mean, const BMatrixNdConstf64 *components,
                                                       BMatrixNdf64 *out, real64 *workspace);

/* -------------------------------------------------------------------------- */
/* CLUSTERING                                                                 */
/* -------------------------------------------------------------------------- */

/*
Summary: how a k-means fit ended.
Params:
  inertia     summed squared distance of observations to their centers
  iterations  center updates made
*/
typedef struct BClusterKmeansResult {
  real64 inertia;
  uint32 iterations;
} BClusterKmeansResult;

/*
Summary: real64 scratch elements the k-means calls need.
Returns: BMS_SUCCESS, or BMS_INVALID_ARGUMENT for empty or oversized extents or
  more clusters than observations.
Errors: a NULL out_count asserts.
*/
extern NEXUS_NODISCARD BMathStatus blaze_cluster_kmeans_workspace_count_get(uint32 rows, uint32 columns, uint32 clusters, size_t *out_count);

/*
Summary: choose starting centers by k-means++.
Description:
  The first center is an observation picked evenly; each next one is picked
  with probability proportional to its squared distance from the nearest
  center so far, which spreads the start over the data.
Params:
  uniforms     one value in [0, 1) per cluster, from any generator; equal values
               give equal centers
  out_centers  one center per row, by observations' columns
Returns: BMS_SUCCESS, BMS_INVALID_ARGUMENT, BMS_SHAPE_MISMATCH,
  BMS_WORKSPACE_TOO_SMALL or BMS_NONFINITE.
Errors: NULL pointers assert.
Complexity: O(rows clusters columns).
*/
extern NEXUS_NODISCARD BMathStatus blaze_cluster_kmeans_seed(const BMatrixNdConstf64 *observations, const real64 *uniforms, BMatrixNdf64 *out_centers,
                                                             real64 *workspace, size_t workspace_count);

/*
Summary: k-means by Lloyd's algorithm.
Description:
  Alternates assigning observations to their nearest center and moving each
  center to the mean of its observations. A center left with none moves to the
  observation farthest from its own center. Stops when no label changes, or
  when the centers' summed squared movement is at most tolerance times the mean
  variance of the columns. This finds a local minimum; try several seeds when it
  matters.
Params:
  tolerance    0 runs until the labels settle
  centers      starting centers in, fitted centers out
  out_labels   one per observation
  pool         nullable; splits the assignment over it, with the same result
Returns: BMS_SUCCESS, BMS_LIMIT at maximum_iterations (centers and labels are
  still consistent), BMS_INVALID_ARGUMENT, BMS_SHAPE_MISMATCH,
  BMS_WORKSPACE_TOO_SMALL or BMS_NONFINITE.
Errors: NULL pointers (other than pool) assert.
Complexity: O(rows clusters columns) per iteration.
*/
extern NEXUS_NODISCARD BMathStatus blaze_cluster_kmeans_fit(const BMatrixNdConstf64 *observations, real64 tolerance, uint32 maximum_iterations,
                                                            BMatrixNdf64 *centers, uint32 *out_labels, real64 *workspace, size_t workspace_count,
                                                            NexusThreadsPool *pool, BClusterKmeansResult *out_result);

/*
Summary: the nearest center of each observation, the lowest index on ties.
Returns: BMS_SUCCESS, BMS_INVALID_ARGUMENT or BMS_SHAPE_MISMATCH.
Errors: NULL pointers assert.
*/
extern NEXUS_NODISCARD BMathStatus blaze_cluster_kmeans_assign(const BMatrixNdConstf64 *observations, const BMatrixNdConstf64 *centers,
                                                               uint32 *out_labels);

/* The label DBSCAN gives an observation that belongs to no cluster. */
#define BLAZE_CLUSTER_NOISE 0xFFFFFFFFU

/*
Summary: how blaze_cluster_linkage_compute measures the distance between two groups.
  BCL_SINGLE    their closest pair
  BCL_COMPLETE  their farthest pair
  BCL_AVERAGE   the mean over all pairs
  BCL_WARD      the growth in summed squared deviation that merging causes
*/
typedef enum BClusterLinkage {
  BCL_SINGLE,
  BCL_COMPLETE,
  BCL_AVERAGE,
  BCL_WARD
} BClusterLinkage;

/*
Summary: one merge of a hierarchy, in the layout SciPy uses.
Description:
  Observations are groups 0 to rows - 1; merge i forms group rows + i.
Params:
  first, second  the groups joined, first the smaller index
  distance       between them; never decreasing along the merges
  size           observations in the new group
*/
typedef struct BClusterMerge {
  uint32 first;
  uint32 second;
  real64 distance;
  uint32 size;
} BClusterMerge;

/*
Summary: DBSCAN: clusters are regions dense in observations, of any shape.
Description:
  An observation with at least minimum_points observations within radius
  (itself included) is a core point; core points within radius of each other
  share a cluster, and a point within radius of a core point joins it. The rest
  is noise. A border point reached by two clusters takes the lower numbered one.
Params:
  out_labels   one per observation: a cluster number from 0, or BLAZE_CLUSTER_NOISE
  workspace    2 * rows entries
Returns: BMS_SUCCESS, BMS_INVALID_ARGUMENT, BMS_WORKSPACE_TOO_SMALL or BMS_NONFINITE.
Errors: NULL pointers assert.
Complexity: O(rows^2 columns): every pair is examined.
*/
extern NEXUS_NODISCARD BMathStatus blaze_cluster_dbscan_fit(const BMatrixNdConstf64 *observations, real64 radius, uint32 minimum_points,
                                                            uint32 *out_labels, real64 *workspace, size_t workspace_count, uint32 *out_cluster_count);

/*
Summary: real64 scratch elements blaze_cluster_linkage_compute needs.
Returns: BMS_SUCCESS, or BMS_INVALID_ARGUMENT for fewer than 2 observations or
  more than 2^20.
Errors: a NULL out_count asserts.
*/
extern NEXUS_NODISCARD BMathStatus blaze_cluster_linkage_workspace_count_get(uint32 rows, size_t *out_count);

/*
Summary: agglomerative hierarchical clustering: merge the two closest groups until one is left.
Description: the nearest neighbour chain algorithm on Euclidean distances.
Params: out_merges  rows - 1 entries
Returns: BMS_SUCCESS, BMS_INVALID_ARGUMENT, BMS_WORKSPACE_TOO_SMALL or BMS_NONFINITE.
Errors: NULL pointers assert.
Complexity: O(rows^2 (columns + 1)) time, O(rows^2 / 2) scratch.
*/
extern NEXUS_NODISCARD BMathStatus blaze_cluster_linkage_compute(const BMatrixNdConstf64 *observations, BClusterLinkage linkage,
                                                                 BClusterMerge *out_merges, real64 *workspace, size_t workspace_count);

/*
Summary: cut a hierarchy into a number of flat clusters.
Params:
  merges      rows - 1 entries from blaze_cluster_linkage_compute
  out_labels  rows cluster numbers, in order of each cluster's first observation
  workspace   2 * rows entries
Returns: BMS_SUCCESS, BMS_INVALID_ARGUMENT or BMS_WORKSPACE_TOO_SMALL.
Errors: NULL pointers assert.
*/
extern NEXUS_NODISCARD BMathStatus blaze_cluster_linkage_cut(const BClusterMerge *merges, uint32 rows, uint32 clusters, uint32 *out_labels,
                                                             uint32 *workspace, size_t workspace_count);

/* -------------------------------------------------------------------------- */
/* GAUSSIAN MIXTURES                                                          */
/* -------------------------------------------------------------------------- */

/*
Summary: how a mixture fit ended.
Params:
  mean_log_likelihood  per observation, at the parameters returned
  iterations           EM steps made
*/
typedef struct BMixtureResult {
  real64 mean_log_likelihood;
  uint32 iterations;
} BMixtureResult;

/*
Summary: real64 scratch elements the mixture calls need.
Returns: BMS_SUCCESS, or BMS_INVALID_ARGUMENT for empty or oversized extents.
Errors: a NULL out_count asserts.
*/
extern NEXUS_NODISCARD BMathStatus blaze_mixture_workspace_count_get(uint32 rows, uint32 columns, uint32 components, size_t *out_count);

/*
Summary: starting parameters from a hard assignment, such as k-means labels.
Params:
  labels          one component index per observation
  regularization  added to each covariance diagonal; not negative
  out_weights     components entries
  out_means       one mean per row; its row count is the number of components
  out_covariances components matrices of columns by columns, one after another
Returns: BMS_SUCCESS, BMS_INVALID_ARGUMENT (also a label out of range, or a
  component without observations) or BMS_SHAPE_MISMATCH.
Errors: NULL pointers assert.
*/
extern NEXUS_NODISCARD BMathStatus blaze_mixture_initialize(const BMatrixNdConstf64 *observations, const uint32 *labels, real64 regularization,
                                                            real64 *out_weights, BMatrixNdf64 *out_means, real64 *out_covariances);

/*
Summary: fit a mixture of Gaussians with full covariances by expectation maximization.
Description:
  Stops when the mean log likelihood changes by less than tolerance. The
  regularization keeps covariances from collapsing onto single points.
Params:
  weights, means, covariances  starting parameters in, fitted ones out
Returns: BMS_SUCCESS, BMS_LIMIT at maximum_iterations, BMS_NOT_POSITIVE_DEFINITE
  when a covariance collapses (raise the regularization), BMS_INVALID_ARGUMENT,
  BMS_SHAPE_MISMATCH, BMS_WORKSPACE_TOO_SMALL or BMS_NONFINITE.
Errors: NULL pointers assert.
Complexity: O(components (rows columns^2 + columns^3)) per iteration.
*/
extern NEXUS_NODISCARD BMathStatus blaze_mixture_fit(const BMatrixNdConstf64 *observations, real64 regularization, real64 tolerance,
                                                     uint32 maximum_iterations, real64 *weights, BMatrixNdf64 *means, real64 *covariances,
                                                     real64 *workspace, size_t workspace_count, BMixtureResult *out_result);

/*
Summary: log density of each observation under a mixture, and optionally which component it came from.
Params:
  out_log_density       one per observation
  out_responsibilities  NULL, or rows by components probabilities
Returns: as blaze_mixture_fit.
Errors: NULL pointers (other than out_responsibilities) assert.
*/
extern NEXUS_NODISCARD BMathStatus blaze_mixture_log_density(const BMatrixNdConstf64 *observations, const real64 *weights,
                                                             const BMatrixNdConstf64 *means, const real64 *covariances, real64 *out_log_density,
                                                             BMatrixNdf64 *out_responsibilities, real64 *workspace, size_t workspace_count);

/* -------------------------------------------------------------------------- */
/* NEAREST NEIGHBOURS                                                         */
/* -------------------------------------------------------------------------- */

/*
Summary: the k points nearest to each query, by Euclidean distance.
Description: nearest first; equal distances in order of index.
Params:
  out_indices    queries rows by neighbours
  out_distances  NULL, or the same shape
  workspace      neighbours entries per participant: (workers + 1) * neighbours
                 with a pool
  pool           nullable; splits the queries over it
Returns: BMS_SUCCESS, BMS_INVALID_ARGUMENT, BMS_SHAPE_MISMATCH,
  BMS_WORKSPACE_TOO_SMALL or BMS_NONFINITE.
Errors: NULL pointers (other than the optional ones) assert.
Complexity: O(queries points (columns + log neighbours)): every point is examined.
*/
extern NEXUS_NODISCARD BMathStatus blaze_neighbors_search(const BMatrixNdConstf64 *points, const BMatrixNdConstf64 *queries, uint32 neighbours,
                                                          uint32 *out_indices, real64 *out_distances, real64 *workspace, size_t workspace_count,
                                                          NexusThreadsPool *pool);

/*
Summary: each query's class by vote of its neighbours.
Params:
  indices      from blaze_neighbors_search, queries by neighbours
  labels       class of each point, below classes
  distances    NULL for equal votes; else closer neighbours weigh 1 / distance,
               and an exact match decides alone
  out_votes    queries by classes shares of the vote
Returns: BMS_SUCCESS or BMS_INVALID_ARGUMENT.
Errors: NULL pointers (other than distances) assert.
*/
extern NEXUS_NODISCARD BMathStatus blaze_neighbors_classify(const uint32 *indices, const real64 *distances, size_t queries, uint32 neighbours,
                                                            const uint32 *labels, uint32 classes, real64 *out_votes);

/*
Summary: each query's value as the mean of its neighbours' targets, weighted as blaze_neighbors_classify.
Returns: BMS_SUCCESS or BMS_INVALID_ARGUMENT.
Errors: NULL pointers (other than distances) assert.
*/
extern NEXUS_NODISCARD BMathStatus blaze_neighbors_regress(const uint32 *indices, const real64 *distances, size_t queries, uint32 neighbours,
                                                           const real64 *targets, real64 *out);

/* -------------------------------------------------------------------------- */
/* NAIVE BAYES                                                                */
/* -------------------------------------------------------------------------- */

/*
Summary: fit Gaussian naive Bayes: per class, each feature's mean and variance.
Params:
  labels         class of each observation, below classes
  smoothing      added to every variance, as a share of the largest feature
                 variance; 1e-9 is usual
  out_priors     classes entries
  out_means, out_variances  classes by columns, row after row
Returns: BMS_SUCCESS, BMS_INVALID_ARGUMENT (also a class without observations) or
  BMS_NONFINITE (also a variance of 0 with no smoothing).
Errors: NULL pointers assert.
*/
extern NEXUS_NODISCARD BMathStatus blaze_bayes_gaussian_fit(const BMatrixNdConstf64 *observations, const uint32 *labels, uint32 classes,
                                                            real64 smoothing, real64 *out_priors, real64 *out_means, real64 *out_variances);

/*
Summary: class probabilities under Gaussian naive Bayes.
Params: out_probabilities  observations by classes
Returns: BMS_SUCCESS, BMS_INVALID_ARGUMENT or BMS_NONFINITE.
Errors: NULL pointers assert.
*/
extern NEXUS_NODISCARD BMathStatus blaze_bayes_gaussian_predict(const BMatrixNdConstf64 *observations, uint32 classes, const real64 *priors,
                                                                const real64 *means, const real64 *variances, BMatrixNdf64 *out_probabilities);

/*
Summary: fit multinomial naive Bayes to counts, such as word counts per document.
Params:
  observations          non-negative counts, one column per feature
  smoothing             added to every count (Laplace: 1); positive
  out_priors            classes entries
  out_log_probabilities classes by columns: log share of each feature in a class
Returns: BMS_SUCCESS or BMS_INVALID_ARGUMENT.
Errors: NULL pointers assert.
*/
extern NEXUS_NODISCARD BMathStatus blaze_bayes_multinomial_fit(const BMatrixNdConstf64 *observations, const uint32 *labels, uint32 classes,
                                                               real64 smoothing, real64 *out_priors, real64 *out_log_probabilities);

/*
Summary: class probabilities under multinomial naive Bayes.
Returns: as blaze_bayes_gaussian_predict.
Errors: NULL pointers assert.
*/
extern NEXUS_NODISCARD BMathStatus blaze_bayes_multinomial_predict(const BMatrixNdConstf64 *observations, uint32 classes, const real64 *priors,
                                                                   const real64 *log_probabilities, BMatrixNdf64 *out_probabilities);

/* -------------------------------------------------------------------------- */
/* DECISION TREES AND ENSEMBLES                                               */
/* -------------------------------------------------------------------------- */

/* The feature of a node that is a leaf. */
#define BLAZE_TREE_LEAF 0xFFFFFFFFU

/*
Summary: what a split should reduce.
  BTC_SQUARED_ERROR  the variance of a real target (regression)
  BTC_GINI           Gini impurity of class labels
  BTC_ENTROPY        entropy of class labels
*/
typedef enum BTreeCriterion {
  BTC_SQUARED_ERROR,
  BTC_GINI,
  BTC_ENTROPY
} BTreeCriterion;

/*
Summary: the loss gradient boosting descends.
  BTL_SQUARED   regression on targets
  BTL_LOGISTIC  two classes with labels 0 and 1; predictions are log odds
*/
typedef enum BTreeLoss {
  BTL_SQUARED,
  BTL_LOGISTIC
} BTreeLoss;

/*
Summary: one node; a tree is an array of them with the root first.
Params:
  feature    column tested, or BLAZE_TREE_LEAF
  left       index of the child for values <= threshold; the other child follows it
  threshold  unused in a leaf
*/
typedef struct BTreeNode {
  uint32 feature;
  uint32 left;
  real64 threshold;
} BTreeNode;

/*
Summary: how trees are grown.
Params:
  maximum_depth       splits on the longest path; 0 for no limit
  minimum_leaf        fewest samples either side of a split may keep
  features_per_split  columns drawn at random per node; 0 for all
  seed                of the column draws and bootstrap samples
*/
typedef struct BTreeOptions {
  uint32 maximum_depth;
  uint32 minimum_leaf;
  uint32 features_per_split;
  uint64 seed;
} BTreeOptions;

/*
Summary: what a model is fitted to.
Params:
  targets  one per observation, for squared error and squared loss
  labels   class of each observation, for the others
  classes  number of classes; 2 for the logistic loss
*/
typedef struct BTreeData {
  const BMatrixNdConstf64 *observations;
  const real64            *targets;
  const uint32            *labels;
  uint32                   classes;
} BTreeData;

/*
Summary: a tree or an ensemble, in storage the caller owns.
Description:
  A prediction is base + scale times the sum, over the trees, of the values of
  the leaf reached. Tree t uses nodes[t * node_capacity] onwards. Fitting reads
  nodes, values, node_counts, tree_count and node_capacity, and writes the rest.
Params:
  nodes        tree_count * node_capacity entries
  values       tree_count * node_capacity * outputs entries
  node_counts  tree_count entries: nodes each tree uses
  outputs      values per leaf: 1, or the number of classes
*/
typedef struct BTreeModel {
  BTreeNode *nodes;
  real64    *values;
  uint32    *node_counts;
  uint32     tree_count;
  uint32     node_capacity;
  uint32     outputs;
  real64     base;
  real64     scale;
} BTreeModel;

/*
Summary: the most nodes one tree can need.
Returns: BMS_SUCCESS or BMS_INVALID_ARGUMENT.
Errors: a NULL out_count asserts.
*/
extern NEXUS_NODISCARD BMathStatus blaze_tree_node_capacity_get(uint32 rows, uint32 maximum_depth, uint32 minimum_leaf, uint32 *out_count);

/*
Summary: real64 scratch elements the fitting calls need.
Params:
  outputs       1, or the number of classes
  participants  1, or the pool's worker count plus 1
Returns: BMS_SUCCESS, or BMS_INVALID_ARGUMENT for a zero or oversized extent.
Errors: a NULL out_count asserts.
*/
extern NEXUS_NODISCARD BMathStatus blaze_tree_workspace_count_get(uint32 rows, uint32 columns, uint32 outputs, uint32 node_capacity,
                                                                  uint32 participants, size_t *out_count);

/*
Summary: fit a decision tree, or a random forest.
Description:
  CART with exact splits. One tree without bootstrap and with all features is a
  decision tree; many trees with bootstrap samples and a few random features per
  node are a random forest. Leaves hold the target mean or the class shares, and
  the model averages its trees. The same seed gives the same model with or
  without a pool.
Params:
  bootstrap  each tree sees rows drawn with replacement, as many as there are
  pool       nullable; grows trees in parallel
Returns: BMS_SUCCESS, BMS_INVALID_ARGUMENT, BMS_WORKSPACE_TOO_SMALL or
  BMS_NONFINITE.
Errors: NULL pointers (other than pool) assert.
Complexity: O(columns rows log rows) to sort once, then O(columns rows) per tree
  level.
*/
extern NEXUS_NODISCARD BMathStatus blaze_tree_forest_fit(const BTreeData *data, BTreeCriterion criterion, const BTreeOptions *options,
                                                         boolean bootstrap, BTreeModel *model, real64 *workspace, size_t workspace_count,
                                                         NexusThreadsPool *pool);

/*
Summary: fit gradient boosted trees.
Description:
  Each tree takes a Newton step on the loss: splits gain G^2/(H + regularization)
  from the sums of gradients G and second derivatives H, and leaves hold
  learning_rate G/(H + regularization).
Params:
  learning_rate   in (0, 1]
  regularization  L2 penalty on leaf values, non-negative; 1 is usual
Returns: as blaze_tree_forest_fit.
Errors: NULL pointers assert.
*/
extern NEXUS_NODISCARD BMathStatus blaze_tree_boost_fit(const BTreeData *data, BTreeLoss loss, real64 learning_rate, real64 regularization,
                                                        const BTreeOptions *options, BTreeModel *model, real64 *workspace, size_t workspace_count);

/*
Summary: evaluate a model.
Params: out  observations by model->outputs
Returns: BMS_SUCCESS, BMS_SHAPE_MISMATCH, or BMS_INVALID_ARGUMENT for a model
  that is not well formed (so loaded models can be trusted after one call).
Errors: NULL pointers assert.
*/
extern NEXUS_NODISCARD BMathStatus blaze_tree_model_predict(const BTreeModel *model, const BMatrixNdConstf64 *observations, BMatrixNdf64 *out);

/*
Summary: each training row's prediction from the trees that did not sample it.
Description:
  An estimate of the forest's error on new data without held out rows. Call with
  the data and options the forest was fitted with, bootstrap on.
Params:
  out        rows by outputs; NaN for a row every tree sampled
  workspace  2 * rows entries
Returns: as blaze_tree_model_predict, or BMS_WORKSPACE_TOO_SMALL.
Errors: NULL pointers assert.
*/
extern NEXUS_NODISCARD BMathStatus blaze_tree_out_of_bag_predict(const BTreeModel *model, const BMatrixNdConstf64 *observations,
                                                                 const BTreeOptions *options, BMatrixNdf64 *out, real64 *workspace,
                                                                 size_t workspace_count);

/* -------------------------------------------------------------------------- */
/* SUPPORT VECTOR MACHINES                                                    */
/* -------------------------------------------------------------------------- */

/*
Summary: the similarity a machine is built on.
  BSK_LINEAR      a . b
  BSK_RBF         exp(-gamma |a - b|^2)
  BSK_POLYNOMIAL  (gamma a . b + coefficient)^degree
*/
typedef enum BSvmKernel {
  BSK_LINEAR,
  BSK_RBF,
  BSK_POLYNOMIAL
} BSvmKernel;

/*
Summary: what to fit and when to stop.
Params:
  gamma, coefficient, degree  of the kernel, as BSvmKernel says
  penalty             C: the cost of each violation, positive
  epsilon             regression only: errors within it cost nothing
  tolerance           largest violation of optimality left; 1e-3 is usual
  maximum_iterations  pair updates at most
*/
typedef struct BSvmOptions {
  BSvmKernel kernel;
  real64     gamma;
  real64     coefficient;
  uint32     degree;
  real64     penalty;
  real64     epsilon;
  real64     tolerance;
  size_t     maximum_iterations;
} BSvmOptions;

/*
Summary: a fitted machine's scalar parts and how the fit went.
Params:
  bias           added to every decision value
  objective      the dual objective reached (smaller is better)
  support_count  observations with a non-zero coefficient
*/
typedef struct BSvmResult {
  real64 bias;
  real64 objective;
  size_t iterations;
  uint32 support_count;
} BSvmResult;

/*
Summary: real64 scratch elements a fit needs.
Params:
  regression  TRUE for blaze_svm_regression_fit
  cache_rows  kernel rows kept, at least 2; rows of them never recompute one
Returns: BMS_SUCCESS or BMS_INVALID_ARGUMENT.
Errors: a NULL out_count asserts.
*/
extern NEXUS_NODISCARD BMathStatus blaze_svm_workspace_count_get(uint32 rows, boolean regression, uint32 cache_rows, size_t *out_count);

/*
Summary: fit a soft margin classifier for two classes by sequential minimal optimization.
Description:
  The cache takes as many kernel rows as workspace_count allows beyond the
  minimum, up to rows.
Params:
  labels            0 or 1 per observation, both present
  out_coefficients  rows entries, zero except for support vectors
Returns: BMS_SUCCESS, BMS_LIMIT at maximum_iterations (the outputs are still
  written), BMS_INVALID_ARGUMENT, BMS_WORKSPACE_TOO_SMALL or BMS_NONFINITE.
Errors: NULL pointers assert.
Complexity: O(rows columns) per uncached iteration, O(rows) per cached one.
*/
extern NEXUS_NODISCARD BMathStatus blaze_svm_classifier_fit(const BMatrixNdConstf64 *observations, const uint32 *labels, const BSvmOptions *options,
                                                            real64 *out_coefficients, real64 *workspace, size_t workspace_count,
                                                            BSvmResult *out_result);

/*
Summary: fit epsilon support vector regression.
Returns: as blaze_svm_classifier_fit.
Errors: NULL pointers assert.
*/
extern NEXUS_NODISCARD BMathStatus blaze_svm_regression_fit(const BMatrixNdConstf64 *observations, const real64 *targets, const BSvmOptions *options,
                                                            real64 *out_coefficients, real64 *workspace, size_t workspace_count,
                                                            BSvmResult *out_result);

/*
Summary: evaluate a machine: bias + the sum over support vectors of coefficient K(vector, query).
Description:
  For a classifier the class is 1 where the value is positive; for regression the
  value is the prediction.
Params:
  observations  the ones fitted to
  out           one value per query
Returns: BMS_SUCCESS, BMS_INVALID_ARGUMENT or BMS_SHAPE_MISMATCH.
Errors: NULL pointers assert.
*/
extern NEXUS_NODISCARD BMathStatus blaze_svm_decision_compute(const BMatrixNdConstf64 *observations, const real64 *coefficients, real64 bias,
                                                              const BSvmOptions *options, const BMatrixNdConstf64 *queries, real64 *out);

#endif
