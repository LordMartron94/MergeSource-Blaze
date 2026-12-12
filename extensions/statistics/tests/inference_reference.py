#!/usr/bin/env python3
"""Compare Blaze's tests, intervals, densities and information measures with SciPy."""
import argparse
import ctypes as C
from pathlib import Path

import numpy as np
import scipy
from scipy import stats
from scipy.spatial.distance import jensenshannon

POINTER = C.POINTER(C.c_double)


class Test(C.Structure):
    _fields_ = [('statistic', C.c_double), ('degrees_of_freedom', C.c_double), ('denominator_degrees', C.c_double), ('p_value', C.c_double)]


class Matrix(C.Structure):
    _fields_ = [('elements', POINTER), ('rows', C.c_uint32), ('columns', C.c_uint32), ('row_stride', C.c_size_t), ('capacity', C.c_size_t)]


def data(array):
    return array.ctypes.data_as(POINTER)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('library', type=Path)
    library = C.CDLL(str(parser.parse_args().library.resolve()))
    rng = np.random.default_rng(20261212)
    checks = 0

    def api(name, *arguments):
        function = getattr(library, 'blaze_inference_' + name)
        function.restype = C.c_int
        function.argtypes = arguments
        return function

    one = api('t_one_sample_test', POINTER, C.c_size_t, C.c_double, C.POINTER(Test))
    two = api('t_two_sample_test', POINTER, C.c_size_t, POINTER, C.c_size_t, C.c_int, C.POINTER(Test))
    fit = api('chi_square_fit_test', POINTER, POINTER, C.c_size_t, C.c_size_t, C.POINTER(Test))
    independence = api('chi_square_independence_test', C.POINTER(Matrix), POINTER, C.c_size_t, C.POINTER(Test))
    anova = api('anova_test', POINTER, C.POINTER(C.c_size_t), C.c_size_t, C.POINTER(Test))
    ranks = api('mann_whitney_test', POINTER, C.c_size_t, POINTER, C.c_size_t, POINTER, C.c_size_t, C.POINTER(Test))
    mean_interval = api('mean_interval_compute', POINTER, C.c_size_t, C.c_double, POINTER, POINTER)
    proportion = api('proportion_interval_compute', C.c_uint64, C.c_uint64, C.c_double, POINTER, POINTER)
    bandwidth = api('kde_bandwidth_get', POINTER, C.c_size_t, C.c_int, POINTER, C.c_size_t, POINTER)
    density = api('kde_evaluate', POINTER, C.c_size_t, C.c_double, POINTER, C.c_size_t, POINTER)

    def same(result, statistic, p_value):
        nonlocal checks
        np.testing.assert_allclose(result.statistic, statistic, rtol=1e-10, atol=1e-12)
        np.testing.assert_allclose(result.p_value, p_value, rtol=1e-8, atol=1e-14)
        checks += 2

    for trial in range(300):
        first_count, second_count = int(rng.integers(3, 80)), int(rng.integers(3, 80))
        first = np.ascontiguousarray(rng.normal(rng.normal(), rng.uniform(0.2, 3), first_count))
        second = np.ascontiguousarray(rng.normal(rng.normal(), rng.uniform(0.2, 3), second_count))
        if trial % 3 == 0:
            first, second = np.round(first), np.round(second)
            if np.ptp(first) == 0 or np.ptp(second) == 0:
                continue
        result = Test()

        expected_mean = float(rng.normal())
        assert one(data(first), first_count, expected_mean, C.byref(result)) == 0
        reference = stats.ttest_1samp(first, expected_mean)
        same(result, reference.statistic, reference.pvalue)

        for equal in (True, False):
            assert two(data(first), first_count, data(second), second_count, int(equal), C.byref(result)) == 0
            reference = stats.ttest_ind(first, second, equal_var=equal)
            same(result, reference.statistic, reference.pvalue)
            np.testing.assert_allclose(result.degrees_of_freedom, reference.df, rtol=1e-12)

        workspace = np.zeros(first_count + second_count)
        assert ranks(data(first), first_count, data(second), second_count, data(workspace), workspace.size, C.byref(result)) == 0
        reference = stats.mannwhitneyu(first, second, method='asymptotic', use_continuity=True)
        same(result, reference.statistic, reference.pvalue)

        groups = [np.ascontiguousarray(rng.normal(rng.normal(0, 0.5), 1, int(rng.integers(2, 20)))) for _ in range(int(rng.integers(2, 6)))]
        joined = np.concatenate(groups)
        sizes = (C.c_size_t * len(groups))(*[len(group) for group in groups])
        assert anova(data(joined), sizes, len(groups), C.byref(result)) == 0
        reference = stats.f_oneway(*groups)
        same(result, reference.statistic, reference.pvalue)

        categories = int(rng.integers(2, 12))
        observed = np.ascontiguousarray(rng.integers(0, 60, categories).astype(float))
        if observed.sum() > 0:
            weights = rng.uniform(0.5, 2, categories)
            expected = weights / weights.sum() * observed.sum()
            assert fit(data(observed), data(expected), categories, 0, C.byref(result)) == 0
            reference = stats.chisquare(observed, expected)
            same(result, reference.statistic, reference.pvalue)

        rows, columns = int(rng.integers(2, 6)), int(rng.integers(2, 6))
        table = np.ascontiguousarray(rng.integers(1, 40, (rows, columns)).astype(float))
        workspace = np.zeros(rows + columns)
        view = Matrix(data(table), rows, columns, columns, table.size)
        assert independence(C.byref(view), data(workspace), workspace.size, C.byref(result)) == 0
        reference = stats.chi2_contingency(table, correction=False)
        same(result, reference.statistic, reference.pvalue)

        confidence = float(rng.uniform(0.5, 0.999))
        lower, upper = np.zeros(1), np.zeros(1)
        assert mean_interval(data(first), first_count, confidence, data(lower), data(upper)) == 0
        reference = stats.t.interval(confidence, first_count - 1, loc=first.mean(), scale=stats.sem(first))
        np.testing.assert_allclose([lower[0], upper[0]], reference, rtol=1e-8, atol=1e-10)
        trials = int(rng.integers(1, 1000))
        successes = int(rng.integers(0, trials + 1))
        assert proportion(successes, trials, confidence, data(lower), data(upper)) == 0
        reference = stats.binomtest(successes, trials).proportion_ci(confidence, method='wilson')
        np.testing.assert_allclose([lower[0], upper[0]], [reference.low, reference.high], rtol=1e-9, atol=1e-12)
        checks += 4

        workspace = np.zeros(first_count)
        width = np.zeros(1)
        if np.ptp(first) > 0:
            assert bandwidth(data(first), first_count, 0, data(workspace), first_count, data(width)) == 0
            spread = first.std(ddof=1)
            quartiles = np.subtract(*np.percentile(first, [75, 25]))
            if quartiles > 0:
                spread = min(spread, quartiles / 1.34)
            np.testing.assert_allclose(width[0], 0.9 * spread * first_count ** -0.2, rtol=1e-12)
            points = np.linspace(first.min() - 2, first.max() + 2, 41)
            values = np.zeros_like(points)
            assert density(data(first), first_count, width[0], data(points), points.size, data(values)) == 0
            reference = stats.gaussian_kde(first, bw_method=width[0] / first.std(ddof=1))
            np.testing.assert_allclose(values, reference(points), rtol=1e-10, atol=1e-14)
            checks += 2

    def measure(name, *arguments):
        function = getattr(library, 'blaze_information_' + name)
        function.restype = C.c_int
        function.argtypes = arguments
        return function

    entropy = measure('entropy_compute', POINTER, C.c_size_t, POINTER)
    kl = measure('kl_divergence_compute', POINTER, POINTER, C.c_size_t, POINTER)
    js = measure('js_divergence_compute', POINTER, POINTER, C.c_size_t, POINTER)
    cross = measure('cross_entropy_compute', POINTER, POINTER, C.c_size_t, POINTER)
    mutual = measure('mutual_compute', C.POINTER(Matrix), POINTER, C.c_size_t, POINTER)
    out = np.zeros(1)
    for _ in range(300):
        size = int(rng.integers(1, 40))
        first = np.ascontiguousarray(rng.integers(0, 20, size).astype(float))
        second = np.ascontiguousarray(rng.integers(1, 20, size).astype(float))
        if first.sum() == 0:
            continue
        assert entropy(data(first), size, data(out)) == 0
        np.testing.assert_allclose(out[0], stats.entropy(first), rtol=1e-12, atol=1e-14)
        assert kl(data(first), data(second), size, data(out)) == 0
        np.testing.assert_allclose(out[0], stats.entropy(first, second), rtol=1e-11, atol=1e-13)
        assert cross(data(first), data(second), size, data(out)) == 0
        np.testing.assert_allclose(out[0], stats.entropy(first) + stats.entropy(first, second), rtol=1e-11, atol=1e-13)
        assert js(data(first), data(second), size, data(out)) == 0
        np.testing.assert_allclose(out[0], jensenshannon(first, second) ** 2, rtol=1e-9, atol=1e-12)
        rows, columns = int(rng.integers(1, 8)), int(rng.integers(1, 8))
        table = np.ascontiguousarray(rng.integers(0, 15, (rows, columns)).astype(float))
        if table.sum() > 0:
            workspace = np.zeros(rows + columns)
            view = Matrix(data(table), rows, columns, columns, table.size)
            assert mutual(C.byref(view), data(workspace), workspace.size, data(out)) == 0
            expected = stats.entropy(table.sum(1)) + stats.entropy(table.sum(0)) - stats.entropy(table.ravel())
            np.testing.assert_allclose(out[0], max(expected, 0), rtol=1e-10, atol=1e-12)
        checks += 5

    print(f'Inference checks passed: {checks}; NumPy {np.__version__}, SciPy {scipy.__version__}')


if __name__ == '__main__':
    main()
