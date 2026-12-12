#!/usr/bin/env python3
"""Check Blaze chain analysis against independent NumPy and SciPy computations."""
import argparse
import ctypes as C
from math import gcd
from pathlib import Path

import numpy as np
import scipy
from scipy.sparse.csgraph import connected_components

POINTER = C.POINTER(C.c_double)
WORDS = C.POINTER(C.c_uint32)


class Matrix(C.Structure):
    _fields_ = [('elements', POINTER), ('rows', C.c_uint32), ('columns', C.c_uint32), ('row_stride', C.c_size_t), ('capacity', C.c_size_t)]


def data(array):
    return array.ctypes.data_as(POINTER)


def view(array):
    return C.byref(Matrix(data(array), array.shape[0], array.shape[1], array.shape[1], array.size))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('library', type=Path)
    library = C.CDLL(str(parser.parse_args().library.resolve()))
    rng = np.random.default_rng(20261212)
    checks = 0

    def api(name, *arguments):
        function = getattr(library, 'blaze_chain_' + name)
        function.restype = C.c_int
        function.argtypes = arguments
        return function

    M, P, V = C.POINTER(Matrix), POINTER, C.c_void_p
    size = api('workspace_count_get', C.c_uint32, C.POINTER(C.c_size_t))
    classes_of = api('classes_compute', M, P, C.c_size_t, WORDS, V, WORDS, WORDS)
    stationary_of = api('stationary_compute', M, P, C.c_size_t, P)
    hitting = api('hitting_compute', M, V, P, C.c_size_t, P, P)
    absorption = api('absorption_compute', M, WORDS, V, C.c_uint32, P, C.c_size_t, M, P)
    passage = api('passage_compute', M, P, C.c_size_t, M, P)
    spectrum = api('spectrum_compute', M, P, P, C.c_size_t, P, P)
    advance = api('distribution_advance', M, P, C.c_uint32, P)
    Flag = np.uint8  # nexus boolean

    def close(actual, expected, tolerance=1e-9):
        nonlocal checks
        np.testing.assert_allclose(actual, expected, rtol=tolerance, atol=tolerance)
        checks += 1

    def workspace(n):
        count = C.c_size_t()
        assert size(n, C.byref(count)) == 0
        return np.zeros(count.value), count.value

    def random_chain(n, density):
        matrix = rng.random((n, n)) * (rng.random((n, n)) < density)
        for row in range(n):
            if matrix[row].sum() == 0:
                matrix[row, rng.integers(n)] = 1
        return matrix / matrix.sum(1, keepdims=True)

    for trial in range(1500):
        n = int(rng.integers(1, 10))
        chain = random_chain(n, float(rng.uniform(0.05, 0.7)))
        if trial % 5 == 0:  # deterministic moves give periods
            chain = np.zeros((n, n))
            chain[np.arange(n), rng.integers(n, size=n)] = 1
        work, count = workspace(n)
        labels, periods = np.zeros(n, np.uint32), np.zeros(n, np.uint32)
        closed = np.zeros(n, Flag)
        found = C.c_uint32()
        assert classes_of(view(chain), data(work), count, labels.ctypes.data_as(WORDS), closed.ctypes.data_as(V),
                          periods.ctypes.data_as(WORDS), C.byref(found)) == 0
        number, expected = connected_components(chain > 0, connection='strong')
        order = {}
        relabelled = [order.setdefault(label, len(order)) for label in expected]
        assert found.value == number
        np.testing.assert_array_equal(labels, relabelled)
        power = np.eye(n, dtype=bool)
        returns = [0] * n
        for step in range(1, 2 * n * n + 2):
            power = (power.astype(int) @ (chain > 0).astype(int)) > 0
            for state in range(n):
                if power[state, state]:
                    returns[state] = gcd(returns[state], step)
        leaving = [any(chain[i, j] > 0 and relabelled[i] == c and relabelled[j] != c for i in range(n) for j in range(n)) for c in range(number)]
        for c in range(number):
            assert bool(closed[c]) == (not leaving[c])
            assert periods[c] == returns[relabelled.index(c)], (chain, periods, returns)
        checks += 3

        # Ending up: iterate the chain with closed classes made absorbing.
        out, steps = np.zeros((n, number)), np.zeros(n)
        assert absorption(view(chain), labels.ctypes.data_as(WORDS), closed.ctypes.data_as(V), number, data(work), count, view(out), data(steps)) == 0
        transient = [i for i in range(n) if leaving[relabelled[i]]]
        expected_ends = np.array([[1.0 if relabelled[i] == c and not leaving[c] else 0.0 for c in range(number)] for i in range(n)])
        expected_steps = np.zeros(n)
        if transient:
            q = chain[np.ix_(transient, transient)]
            r = np.array([[sum(chain[i, j] for j in range(n) if relabelled[j] == c and not leaving[c]) for c in range(number)] for i in transient])
            expected_ends[transient] = np.linalg.solve(np.eye(len(transient)) - q, r)
            expected_steps[transient] = np.linalg.solve(np.eye(len(transient)) - q, np.ones(len(transient)))
        close(out, expected_ends)
        close(steps, expected_steps, 1e-7)

        # Hitting a random target set: value iteration from zero gives the minimal solution.
        targets = np.zeros(n, Flag)
        targets[rng.choice(n, int(rng.integers(1, n + 1)), replace=False)] = 1
        probability, times = np.zeros(n), np.zeros(n)
        assert hitting(view(chain), targets.ctypes.data_as(V), data(work), count, data(probability), data(times)) == 0
        mask = targets.astype(bool)
        h = mask.astype(float)
        stopped = chain.copy()
        stopped[mask] = np.eye(n)[mask]
        for _ in range(60):  # repeated squaring: 2^60 steps
            stopped = stopped @ stopped
            stopped /= stopped.sum(1, keepdims=True)
        h = stopped[:, mask].sum(1)
        close(probability, h, 1e-6)
        sure = h > 1 - 1e-9
        inner = [i for i in range(n) if sure[i] and not mask[i]]
        expected_times = np.where(sure, 0.0, np.inf)
        if inner:
            expected_times[inner] = np.linalg.solve(np.eye(len(inner)) - chain[np.ix_(inner, inner)], np.ones(len(inner)))
        close(times, expected_times, 1e-6)

        shut = [c for c in range(number) if not leaving[c]]
        stationary = np.zeros(n)
        status = stationary_of(view(chain), data(work), count, data(stationary))
        assert status == (0 if len(shut) == 1 else 9), (status, shut)
        if status == 0:
            close(stationary @ chain, stationary)
            close(stationary.sum(), 1)
            assert stationary.min() >= 0

        start = rng.dirichlet(np.ones(n))
        moved = start.copy()
        many = int(rng.integers(0, 20))
        assert advance(view(chain), data(moved), many, data(work)) == 0
        close(moved, start @ np.linalg.matrix_power(chain, many))

    for trial in range(300):
        n = int(rng.integers(2, 30))
        chain = random_chain(n, 1.0)
        work, count = workspace(n)
        stationary = np.zeros(n)
        assert stationary_of(view(chain), data(work), count, data(stationary)) == 0
        values, vectors = np.linalg.eig(chain.T)
        leading = np.real(vectors[:, np.argmin(abs(values - 1))])
        close(stationary, leading / leading.sum())
        times, kemeny = np.zeros((n, n)), np.zeros(1)
        assert passage(view(chain), data(work), count, view(times), data(kemeny)) == 0
        expected = np.zeros((n, n))
        for j in range(n):
            others = [i for i in range(n) if i != j]
            m = np.linalg.solve(np.eye(n - 1) - chain[np.ix_(others, others)], np.ones(n - 1))
            expected[others, j] = m
            expected[j, j] = 1 + chain[j, others] @ m
        close(times, expected, 1e-8)
        close(kemeny[0], (stationary * (expected - np.diag(np.diag(expected)))).sum(1).mean(), 1e-8)

        # A reversible chain from a symmetric weight matrix.
        weights = rng.random((n, n))
        weights += weights.T
        chain = weights / weights.sum(1, keepdims=True)
        stationary = weights.sum(1) / weights.sum()
        eigenvalues, relaxation = np.zeros(n), np.zeros(1)
        assert spectrum(view(chain), data(stationary), data(work), count, data(eigenvalues), data(relaxation)) == 0
        expected = np.sort(np.real(np.linalg.eigvals(chain)))[::-1]
        close(eigenvalues, expected, 1e-8)
        close(relaxation[0], 1 / (1 - max(expected[1], -expected[-1])), 1e-7)

    # Tiny probabilities survive the elimination.
    stiff = np.array([[1 - 1e-12, 1e-12, 0], [0.5, 0.5 - 1e-9, 1e-9], [0, 1.0, 0]])
    work, count = workspace(3)
    stationary = np.zeros(3)
    assert stationary_of(view(stiff), data(work), count, data(stationary)) == 0
    ratio = stationary[1] / stationary[0]
    close(ratio, 1e-12 / 0.5, 1e-12)
    close(stationary[2] / stationary[1], 1e-9, 1e-12)

    print(f'Chain checks passed: {checks}; NumPy {np.__version__}, SciPy {scipy.__version__}')


if __name__ == '__main__':
    main()
