#!/usr/bin/env python3
"""Compare Blaze regression, components, clustering and mixtures with scikit-learn and NumPy."""
import argparse
import ctypes as C
import warnings
from pathlib import Path

import numpy as np
import sklearn
from scipy.cluster.hierarchy import fcluster, linkage as scipy_linkage
from sklearn.cluster import DBSCAN, KMeans
from sklearn.decomposition import PCA
from sklearn.linear_model import Lasso, LinearRegression, LogisticRegression, Ridge
from sklearn.mixture import GaussianMixture
from sklearn.naive_bayes import GaussianNB, MultinomialNB
from sklearn.neighbors import KNeighborsClassifier, KNeighborsRegressor
from sklearn.svm import SVC, SVR

POINTER = C.POINTER(C.c_double)


class Matrix(C.Structure):
    _fields_ = [('elements', POINTER), ('rows', C.c_uint32), ('columns', C.c_uint32), ('row_stride', C.c_size_t), ('capacity', C.c_size_t)]


class Clustered(C.Structure):
    _fields_ = [('inertia', C.c_double), ('iterations', C.c_uint32)]


class Mixed(C.Structure):
    _fields_ = [('mean_log_likelihood', C.c_double), ('iterations', C.c_uint32)]


class Merge(C.Structure):
    _fields_ = [('first', C.c_uint32), ('second', C.c_uint32), ('distance', C.c_double), ('size', C.c_uint32)]


class Machine(C.Structure):
    _fields_ = [('kernel', C.c_int), ('gamma', C.c_double), ('coefficient', C.c_double), ('degree', C.c_uint32), ('penalty', C.c_double),
                ('epsilon', C.c_double), ('tolerance', C.c_double), ('maximum_iterations', C.c_size_t)]


class Supported(C.Structure):
    _fields_ = [('bias', C.c_double), ('objective', C.c_double), ('iterations', C.c_size_t), ('support_count', C.c_uint32)]


class Lassoed(C.Structure):
    _fields_ = [('duality_gap', C.c_double), ('sweeps', C.c_uint32)]


class Minimized(C.Structure):
    _fields_ = [('value', C.c_double), ('gradient_norm', C.c_double), ('iterations', C.c_size_t), ('evaluations', C.c_size_t), ('reason', C.c_int)]


def data(array):
    return array.ctypes.data_as(POINTER)


def view(array):
    return Matrix(data(array), array.shape[0], array.shape[1], array.shape[1], array.size)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('library', type=Path)
    library = C.CDLL(str(parser.parse_args().library.resolve()))
    rng = np.random.default_rng(20261212)
    checks = 0

    def api(name, *arguments):
        function = getattr(library, name)
        function.restype = C.c_int
        function.argtypes = arguments
        return function

    def sized(name, *extents):
        count = C.c_size_t()
        getter = getattr(library, name)
        getter.restype = C.c_int
        assert getter(*[C.c_uint32(extent) for extent in extents], C.byref(count)) == 0
        return (C.c_double * count.value)(), count.value

    linear = api('blaze_regression_linear_fit', C.POINTER(Matrix), POINTER, C.c_double, C.c_int, POINTER, POINTER, POINTER, C.c_size_t)
    lasso = api('blaze_regression_lasso_fit', C.POINTER(Matrix), POINTER, C.c_double, C.c_double, C.c_uint32, C.c_int, POINTER, POINTER,
                POINTER, C.c_size_t, C.POINTER(Lassoed))
    logistic = api('blaze_regression_logistic_fit', C.POINTER(Matrix), POINTER, C.c_double, C.c_double, C.c_uint32, C.c_int, POINTER,
                   POINTER, POINTER, C.c_size_t, C.POINTER(Minimized))
    polynomial = api('blaze_regression_polynomial_fit', POINTER, POINTER, C.c_uint32, C.c_uint32, POINTER, POINTER, POINTER, POINTER,
                     C.c_size_t)
    components_fit = api('blaze_pca_fit', C.POINTER(Matrix), POINTER, C.POINTER(Matrix), POINTER, POINTER, C.c_size_t)

    for _ in range(120):
        rows, columns = int(rng.integers(8, 80)), int(rng.integers(1, 8))
        x = rng.normal(size=(rows, columns)) * rng.uniform(0.2, 4, columns) + rng.normal(size=columns)
        y = x @ rng.normal(size=columns) + rng.normal() + rng.normal(0, 0.5, rows)
        x = np.ascontiguousarray(x)
        observations = view(x)
        coefficients = np.zeros(columns)
        intercept = np.zeros(1)

        for penalty in [0.0, float(10 ** rng.uniform(-2, 2))]:
            for with_intercept in [1, 0]:
                workspace, count = sized('blaze_regression_linear_workspace_count_get', rows, columns)
                assert linear(observations, data(y), penalty, with_intercept, data(coefficients), data(intercept), workspace, count) == 0
                model = (LinearRegression(fit_intercept=bool(with_intercept)) if penalty == 0
                         else Ridge(alpha=penalty, fit_intercept=bool(with_intercept), solver='svd'))
                model.fit(x, y)
                np.testing.assert_allclose(coefficients, model.coef_, rtol=1e-8, atol=1e-9)
                np.testing.assert_allclose(intercept[0], model.intercept_, rtol=1e-8, atol=1e-9)
                checks += 2

        penalty = float(10 ** rng.uniform(-3, 0))
        coefficients = np.zeros(columns)
        workspace, count = sized('blaze_regression_lasso_workspace_count_get', rows, columns)
        report = Lassoed()
        assert lasso(observations, data(y), penalty, 1e-12, 100000, 1, data(coefficients), data(intercept), workspace, count,
                     C.byref(report)) == 0
        model = Lasso(alpha=penalty, tol=1e-12, max_iter=100000).fit(x, y)
        np.testing.assert_allclose(coefficients, model.coef_, rtol=1e-5, atol=1e-5)
        np.testing.assert_allclose(intercept[0], model.intercept_, rtol=1e-5, atol=1e-5)
        checks += 2

        labels = (rng.uniform(size=rows) < 1 / (1 + np.exp(-(x @ rng.normal(size=columns))))).astype(float)
        if 0 < labels.sum() < rows:
            penalty = float(10 ** rng.uniform(-1, 1))
            coefficients = np.zeros(columns)
            intercept = np.zeros(1)
            workspace, count = sized('blaze_regression_logistic_workspace_count_get', rows, columns)
            outcome = Minimized()
            status = logistic(observations, data(labels), penalty, 1e-11, 200, 1, data(coefficients), data(intercept), workspace, count,
                              C.byref(outcome))
            assert status in (0, 4), (status, outcome.reason, outcome.gradient_norm)
            with warnings.catch_warnings():
                warnings.simplefilter('ignore')
                model = LogisticRegression(C=1 / penalty, tol=1e-12, max_iter=10000, solver='newton-cholesky').fit(x, labels)
            np.testing.assert_allclose(coefficients, model.coef_[0], rtol=1e-6, atol=1e-7)
            np.testing.assert_allclose(intercept[0], model.intercept_[0], rtol=1e-6, atol=1e-7)
            checks += 2

        degree = int(rng.integers(1, 7))
        points = np.sort(rng.uniform(-3, 9, rows))
        values = np.sin(points) + rng.normal(0, 0.1, rows)
        fitted = np.zeros(degree + 1)
        center, half_width = np.zeros(1), np.zeros(1)
        workspace, count = sized('blaze_regression_polynomial_workspace_count_get', rows, degree)
        assert polynomial(data(points), data(values), rows, degree, data(fitted), data(center), data(half_width), workspace, count) == 0
        expected = np.polynomial.Polynomial.fit(points, values, degree)
        np.testing.assert_allclose(np.polynomial.polynomial.polyval((points - center[0]) / half_width[0], fitted), expected(points),
                                   rtol=1e-8, atol=1e-8)
        checks += 1

    for _ in range(80):
        rows, columns = int(rng.integers(3, 40)), int(rng.integers(1, 10))
        x = np.ascontiguousarray(rng.normal(size=(rows, columns)) @ rng.normal(size=(columns, columns)) + rng.normal(size=columns))
        kept = int(rng.integers(1, min(rows - 1, columns) + 1))
        mean, variance = np.zeros(columns), np.zeros(kept)
        axes = np.zeros((kept, columns))
        workspace, count = sized('blaze_pca_workspace_count_get', rows, columns)
        status = components_fit(view(x), data(mean), view(axes), data(variance), workspace, count)
        assert status == 0, (status, rows, columns, kept)
        model = PCA(n_components=kept, svd_solver='full').fit(x)
        np.testing.assert_allclose(mean, model.mean_, rtol=1e-12, atol=1e-12)
        np.testing.assert_allclose(variance, model.explained_variance_, rtol=1e-8, atol=1e-10)
        signs = np.sign(np.sum(axes * model.components_, axis=1))
        np.testing.assert_allclose(axes * signs[:, None], model.components_, rtol=1e-6, atol=1e-7)
        checks += 3

    checks += cluster_checks(api, sized, rng)
    checks += neighbor_checks(api, rng)
    checks += machine_checks(api, rng)
    print(f'Learning checks passed: {checks}; NumPy {np.__version__}, scikit-learn {sklearn.__version__}')


def neighbor_checks(api, rng):
    """DBSCAN, hierarchies, nearest neighbours and naive Bayes."""
    labels_type = C.POINTER(C.c_uint32)
    dbscan = api('blaze_cluster_dbscan_fit', C.POINTER(Matrix), C.c_double, C.c_uint32, labels_type, POINTER, C.c_size_t, labels_type)
    hierarchy = api('blaze_cluster_linkage_compute', C.POINTER(Matrix), C.c_int, C.POINTER(Merge), POINTER, C.c_size_t)
    cut = api('blaze_cluster_linkage_cut', C.POINTER(Merge), C.c_uint32, C.c_uint32, labels_type, labels_type, C.c_size_t)
    search = api('blaze_neighbors_search', C.POINTER(Matrix), C.POINTER(Matrix), C.c_uint32, labels_type, POINTER, POINTER, C.c_size_t,
                 C.c_void_p)
    classify = api('blaze_neighbors_classify', labels_type, POINTER, C.c_size_t, C.c_uint32, labels_type, C.c_uint32, POINTER)
    regress = api('blaze_neighbors_regress', labels_type, POINTER, C.c_size_t, C.c_uint32, POINTER, POINTER)
    gaussian_fit = api('blaze_bayes_gaussian_fit', C.POINTER(Matrix), labels_type, C.c_uint32, C.c_double, POINTER, POINTER, POINTER)
    gaussian_predict = api('blaze_bayes_gaussian_predict', C.POINTER(Matrix), C.c_uint32, POINTER, POINTER, POINTER, C.POINTER(Matrix))
    count_fit = api('blaze_bayes_multinomial_fit', C.POINTER(Matrix), labels_type, C.c_uint32, C.c_double, POINTER, POINTER)
    count_predict = api('blaze_bayes_multinomial_predict', C.POINTER(Matrix), C.c_uint32, POINTER, POINTER, C.POINTER(Matrix))
    checks = 0

    def words(array):
        return array.ctypes.data_as(labels_type)

    for _ in range(120):
        rows, columns = int(rng.integers(2, 160)), int(rng.integers(1, 5))
        x = np.ascontiguousarray(rng.normal(size=(rows, columns)) * 2)
        radius, needed = float(rng.uniform(0.2, 2.5)), int(rng.integers(1, 7))
        labels, scratch, found = np.zeros(rows, np.uint32), np.zeros(2 * rows), C.c_uint32()
        assert dbscan(view(x), radius, needed, words(labels), data(scratch), scratch.size, C.byref(found)) == 0
        model = DBSCAN(eps=radius, min_samples=needed, algorithm='brute').fit(x)
        ours = np.where(labels == 0xFFFFFFFF, -1, labels.astype(np.int64))
        assert found.value == len(set(model.labels_) - {-1})
        np.testing.assert_array_equal(ours == -1, model.labels_ == -1)
        core = model.core_sample_indices_
        np.testing.assert_array_equal(ours[core], model.labels_[core])
        checks += 3

        merges = (Merge * (rows - 1))()
        workspace = np.zeros(rows * (rows - 1) // 2 + 4 * rows)
        for kind, method in enumerate(['single', 'complete', 'average', 'ward']):
            assert hierarchy(view(x), kind, merges, data(workspace), workspace.size) == 0
            expected = scipy_linkage(x, method=method)
            ours = np.array([[m.first, m.second, m.distance, m.size] for m in merges])
            np.testing.assert_allclose(ours, expected, rtol=1e-9, atol=1e-10)
            clusters = int(rng.integers(1, min(rows, 9) + 1))
            flat, parents = np.zeros(rows, np.uint32), np.zeros(2 * rows, np.uint32)
            assert cut(merges, rows, clusters, words(flat), words(parents), parents.size) == 0
            reference = fcluster(expected, clusters, criterion='maxclust')
            assert len(set(flat)) == clusters
            assert len(set(zip(flat.tolist(), reference.tolist()))) == clusters
            checks += 3

    for _ in range(150):
        rows, queries, columns = int(rng.integers(5, 300)), int(rng.integers(1, 80)), int(rng.integers(1, 8))
        neighbours, classes = int(rng.integers(1, min(rows, 15))), int(rng.integers(2, 5))
        x = np.ascontiguousarray(rng.normal(size=(rows, columns)))
        q = np.ascontiguousarray(rng.normal(size=(queries, columns)))
        labels = np.ascontiguousarray(np.arange(rows) % classes, np.uint32)
        targets = np.ascontiguousarray(rng.normal(size=rows))
        indices, distances = np.zeros((queries, neighbours), np.uint32), np.zeros((queries, neighbours))
        scratch = np.zeros(neighbours)
        assert search(view(x), view(q), neighbours, words(indices), data(distances), data(scratch), scratch.size, None) == 0
        weights = 'uniform' if rng.random() < 0.5 else 'distance'
        model = KNeighborsClassifier(neighbours, weights=weights, algorithm='brute').fit(x, labels)
        expected_distances, expected_indices = model.kneighbors(q)
        np.testing.assert_array_equal(indices, expected_indices)
        np.testing.assert_allclose(distances, expected_distances, rtol=1e-7, atol=1e-7)
        weighted = data(distances) if weights == 'distance' else None
        votes = np.zeros((queries, classes))
        assert classify(words(indices), weighted, queries, neighbours, words(labels), classes, data(votes)) == 0
        expected_votes = model.predict_proba(q)
        np.testing.assert_allclose(votes[:, :expected_votes.shape[1]], expected_votes, rtol=1e-9, atol=1e-10)
        values = np.zeros(queries)
        assert regress(words(indices), weighted, queries, neighbours, data(targets), data(values)) == 0
        regressor = KNeighborsRegressor(neighbours, weights=weights, algorithm='brute').fit(x, targets)
        np.testing.assert_allclose(values, regressor.predict(q), rtol=1e-9, atol=1e-10)
        checks += 4

    for _ in range(150):
        classes, columns = int(rng.integers(2, 6)), int(rng.integers(1, 9))
        rows = int(rng.integers(classes * 3, classes * 50))
        labels = np.ascontiguousarray(rng.permutation(np.arange(rows) % classes), np.uint32)
        x = np.ascontiguousarray(rng.normal(size=(rows, columns)) + labels[:, None] * rng.uniform(0, 2, columns))
        q = np.ascontiguousarray(x[: min(rows, 30)] + rng.normal(size=(min(rows, 30), columns)) * 0.3)
        priors, means, variances = np.zeros(classes), np.zeros((classes, columns)), np.zeros((classes, columns))
        assert gaussian_fit(view(x), words(labels), classes, 1e-9, data(priors), data(means), data(variances)) == 0
        model = GaussianNB().fit(x, labels)
        np.testing.assert_allclose(priors, model.class_prior_, rtol=1e-12)
        np.testing.assert_allclose(means, model.theta_, rtol=1e-10, atol=1e-12)
        np.testing.assert_allclose(variances, model.var_, rtol=1e-9)
        shares = np.zeros((q.shape[0], classes))
        assert gaussian_predict(view(q), classes, data(priors), data(means), data(variances), view(shares)) == 0
        np.testing.assert_allclose(shares, model.predict_proba(q), rtol=1e-7, atol=1e-9)

        counts = np.ascontiguousarray(rng.poisson(1 + labels[:, None], size=(rows, columns)).astype(float))
        smoothing = float(rng.uniform(0.1, 2))
        logs = np.zeros((classes, columns))
        assert count_fit(view(counts), words(labels), classes, smoothing, data(priors), data(logs)) == 0
        model = MultinomialNB(alpha=smoothing).fit(counts, labels)
        np.testing.assert_allclose(logs, model.feature_log_prob_, rtol=1e-12)
        shares = np.zeros((min(rows, 30), classes))
        small = np.ascontiguousarray(counts[: min(rows, 30)])
        assert count_predict(view(small), classes, data(priors), data(logs), view(shares)) == 0
        np.testing.assert_allclose(shares, model.predict_proba(small), rtol=1e-8, atol=1e-10)
        checks += 6

    return checks


def machine_checks(api, rng):
    """Support vector machines against libsvm through scikit-learn."""
    labels_type = C.POINTER(C.c_uint32)
    size = api('blaze_svm_workspace_count_get', C.c_uint32, C.c_int, C.c_uint32, C.POINTER(C.c_size_t))
    classifier = api('blaze_svm_classifier_fit', C.POINTER(Matrix), labels_type, C.POINTER(Machine), POINTER, POINTER, C.c_size_t,
                     C.POINTER(Supported))
    regression = api('blaze_svm_regression_fit', C.POINTER(Matrix), POINTER, C.POINTER(Machine), POINTER, POINTER, C.c_size_t,
                     C.POINTER(Supported))
    decide = api('blaze_svm_decision_compute', C.POINTER(Matrix), POINTER, C.c_double, C.POINTER(Machine), C.POINTER(Matrix), POINTER)
    checks = 0

    for trial in range(90):
        rows, columns = int(rng.integers(20, 200)), int(rng.integers(1, 6))
        x = np.ascontiguousarray(rng.normal(size=(rows, columns)))
        q = np.ascontiguousarray(rng.normal(size=(25, columns)))
        signal = np.sin(x @ rng.normal(size=columns)) + 0.3 * rng.normal(size=rows)
        labels = np.ascontiguousarray(signal > np.median(signal), np.uint32)
        kind = trial % 3
        name = ['linear', 'rbf', 'poly'][kind]
        options = Machine(kind, float(rng.uniform(0.1, 1)), 1.0, int(rng.integers(2, 4)), float(rng.uniform(0.3, 5)), 0.1, 1e-9, 10 ** 7)
        regress = trial % 2 == 1
        needed = C.c_size_t()
        assert size(rows, regress, int(rng.integers(2, rows + 1)), C.byref(needed)) == 0
        workspace, coefficients, outcome, values = np.zeros(needed.value), np.zeros(rows), Supported(), np.zeros(25)
        settings = dict(C=options.penalty, kernel=name, gamma=options.gamma, coef0=1.0, degree=options.degree, tol=1e-9)
        if regress:
            assert regression(view(x), data(signal), C.byref(options), data(coefficients), data(workspace), workspace.size,
                              C.byref(outcome)) == 0, trial
            model = SVR(epsilon=0.1, **settings).fit(x, signal)
            expected = model.predict(q)
        else:
            assert classifier(view(x), labels.ctypes.data_as(labels_type), C.byref(options), data(coefficients), data(workspace),
                              workspace.size, C.byref(outcome)) == 0, trial
            model = SVC(**settings).fit(x, labels)
            expected = model.decision_function(q)
        assert decide(view(x), data(coefficients), outcome.bias, C.byref(options), view(q), data(values)) == 0
        # libsvm keeps kernel values in single precision, so it only agrees to that.
        scale = max(1.0, np.abs(expected).max())
        np.testing.assert_allclose(values, expected, rtol=0, atol=1e-3 * scale, err_msg=f'{trial} {name} {regress}')

        # The dual objective is unique even where the coefficients are not.
        gram = {'linear': lambda: x @ x.T, 'poly': lambda: (options.gamma * x @ x.T + 1) ** options.degree,
                'rbf': lambda: np.exp(-options.gamma * ((x[:, None] - x[None]) ** 2).sum(-1))}[name]()

        def objective(dual):
            linear = -dual @ signal + 0.1 * np.abs(dual).sum() if regress else -np.abs(dual).sum()
            return 0.5 * dual @ gram @ dual + linear

        theirs = np.zeros(rows)
        theirs[model.support_] = model.dual_coef_[0]
        np.testing.assert_allclose(outcome.objective, objective(coefficients), rtol=1e-8, atol=1e-8)
        assert outcome.objective <= objective(theirs) + 1e-7 * max(1, abs(outcome.objective)), (trial, outcome.objective, objective(theirs))

        # Optimality from scratch: no pair of variables may improve the objective by more than the tolerance allows.
        fitted = gram @ coefficients
        if regress:
            # Variables a (sign +1) and a* (sign -1) with coefficient a - a*.
            up, down = np.maximum(coefficients, 0), np.maximum(-coefficients, 0)
            alphas = np.concatenate([up, down])
            signs = np.concatenate([np.ones(rows), -np.ones(rows)])
            gradient = np.concatenate([fitted + 0.1 - signal, -fitted + 0.1 + signal])
        else:
            signs = np.where(labels == 1, 1.0, -1.0)
            alphas = signs * coefficients
            gradient = signs * fitted - 1
        assert alphas.min() >= -1e-12 and alphas.max() <= options.penalty + 1e-12
        assert abs(coefficients.sum()) < 1e-8 * max(1, options.penalty)
        score = -signs * gradient
        rising = np.where(signs > 0, alphas < options.penalty, alphas > 0)
        falling = np.where(signs > 0, alphas > 0, alphas < options.penalty)
        assert score[rising].max() - score[falling].min() < 1e-6, (trial, score[rising].max() - score[falling].min())
        checks += 5

    return checks


def cluster_checks(api, sized, rng):
    labels_type = C.POINTER(C.c_uint32)
    seed = api('blaze_cluster_kmeans_seed', C.POINTER(Matrix), POINTER, C.POINTER(Matrix), POINTER, C.c_size_t)
    kmeans = api('blaze_cluster_kmeans_fit', C.POINTER(Matrix), C.c_double, C.c_uint32, C.POINTER(Matrix), labels_type, POINTER, C.c_size_t,
                 C.c_void_p, C.POINTER(Clustered))
    initialize = api('blaze_mixture_initialize', C.POINTER(Matrix), labels_type, C.c_double, POINTER, C.POINTER(Matrix), POINTER)
    mixture = api('blaze_mixture_fit', C.POINTER(Matrix), C.c_double, C.c_double, C.c_uint32, POINTER, C.POINTER(Matrix), POINTER, POINTER,
                  C.c_size_t, C.POINTER(Mixed))
    density = api('blaze_mixture_log_density', C.POINTER(Matrix), POINTER, C.POINTER(Matrix), POINTER, POINTER, C.POINTER(Matrix), POINTER,
                  C.c_size_t)
    checks = 0

    for trial in range(80):
        groups, columns = int(rng.integers(1, 6)), int(rng.integers(1, 6))
        rows = int(rng.integers(groups * 12, groups * 60))
        spread = rng.uniform(1, 4)
        truth = rng.normal(0, spread, size=(groups, columns))
        x = np.ascontiguousarray(truth[rng.integers(groups, size=rows)] + rng.normal(size=(rows, columns)))
        centers = np.zeros((groups, columns))
        labels = np.zeros(rows, dtype=np.uint32)
        workspace, count = sized('blaze_cluster_kmeans_workspace_count_get', rows, columns, groups)
        uniforms = rng.uniform(size=groups)
        assert seed(view(x), data(uniforms), view(centers), workspace, count) == 0
        # Every seed is an observation.
        assert all(np.any(np.all(x == center, axis=1)) for center in centers)
        start = centers.copy()
        report = Clustered()
        status = kmeans(view(x), 1e-4, 300, view(centers), labels.ctypes.data_as(labels_type), workspace, count, None, C.byref(report))
        assert status == 0, (trial, status)
        model = KMeans(n_clusters=groups, init=start, n_init=1, tol=1e-4, max_iter=300, algorithm='lloyd').fit(x)
        np.testing.assert_allclose(centers, model.cluster_centers_, rtol=1e-6, atol=1e-6)
        np.testing.assert_array_equal(labels, model.labels_)
        np.testing.assert_allclose(report.inertia, model.inertia_, rtol=1e-8)
        checks += 3

        weights, means = np.zeros(groups), np.zeros((groups, columns))
        covariances = np.zeros((groups, columns, columns))
        if np.bincount(labels, minlength=groups).min() == 0:
            continue
        assert initialize(view(x), labels.ctypes.data_as(labels_type), 1e-3, data(weights), view(means), data(covariances)) == 0
        for group in range(groups):
            members = x[labels == group]
            np.testing.assert_allclose(covariances[group], np.cov(members.T, bias=True).reshape(columns, columns) + 1e-3 * np.eye(columns),
                                       rtol=1e-9, atol=1e-10)
        steps = int(rng.integers(1, 6))
        model = GaussianMixture(groups, covariance_type='full', reg_covar=1e-3, tol=0, max_iter=steps, weights_init=weights.copy(),
                                means_init=means.copy(), precisions_init=np.linalg.inv(covariances))
        with warnings.catch_warnings():
            warnings.simplefilter('ignore')
            model.fit(x)
        workspace, count = sized('blaze_mixture_workspace_count_get', rows, columns, groups)
        outcome = Mixed()
        status = mixture(view(x), 1e-3, 0.0, steps, data(weights), view(means), data(covariances), workspace, count, C.byref(outcome))
        assert status in (0, 3), (trial, status)
        np.testing.assert_allclose(weights, model.weights_, rtol=1e-7, atol=1e-9)
        np.testing.assert_allclose(means, model.means_, rtol=1e-7, atol=1e-8)
        np.testing.assert_allclose(covariances, model.covariances_, rtol=1e-6, atol=1e-8)
        log_density, shares = np.zeros(rows), np.zeros((rows, groups))
        assert density(view(x), data(weights), view(means), data(covariances), data(log_density), view(shares), workspace, count) == 0
        np.testing.assert_allclose(log_density, model.score_samples(x), rtol=1e-7, atol=1e-8)
        np.testing.assert_allclose(shares, model.predict_proba(x), rtol=1e-6, atol=1e-8)
        checks += 6 + groups

    return checks


if __name__ == '__main__':
    main()
