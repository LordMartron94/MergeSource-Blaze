#!/usr/bin/env python3
"""Compare Blaze regression and principal components with scikit-learn and NumPy."""
import argparse
import ctypes as C
import warnings
from pathlib import Path

import numpy as np
import sklearn
from sklearn.decomposition import PCA
from sklearn.linear_model import Lasso, LinearRegression, LogisticRegression, Ridge

POINTER = C.POINTER(C.c_double)


class Matrix(C.Structure):
    _fields_ = [('elements', POINTER), ('rows', C.c_uint32), ('columns', C.c_uint32), ('row_stride', C.c_size_t), ('capacity', C.c_size_t)]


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

    print(f'Regression/PCA checks passed: {checks}; NumPy {np.__version__}, scikit-learn {sklearn.__version__}')


if __name__ == '__main__':
    main()
