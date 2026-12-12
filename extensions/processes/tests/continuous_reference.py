#!/usr/bin/env python3
"""Check Blaze semi-Markov and continuous time chains against NumPy and SciPy."""
import argparse
import ctypes as C
from pathlib import Path

import numpy as np
import scipy
from scipy.linalg import expm, null_space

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
        function = getattr(library, 'blaze_' + name)
        function.restype = C.c_int
        function.argtypes = arguments
        return function

    M, P, V, Z = C.POINTER(Matrix), POINTER, C.c_void_p, C.c_size_t
    size = api('semimarkov_workspace_count_get', C.c_uint32, C.POINTER(Z))
    shares = api('semimarkov_stationary_compute', M, P, P, Z, P)
    hitting = api('semimarkov_hitting_compute', M, P, V, P, Z, P, P)
    occupancy = api('semimarkov_occupancy_compute', M, M, P, C.c_uint32, P, Z, M)
    stationary = api('ctmc_stationary_compute', M, P, Z, P)
    transition = api('ctmc_transition_compute', M, C.c_double, P, Z, M)
    advance = api('ctmc_distribution_advance', M, P, C.c_double, P, Z)
    sample = api('ctmc_path_sample', M, C.c_uint32, C.c_double, C.POINTER(C.c_uint64), WORDS, P, Z, C.POINTER(Z))

    def close(actual, expected, tolerance=1e-9):
        nonlocal checks
        np.testing.assert_allclose(actual, expected, rtol=tolerance, atol=tolerance)
        checks += 1

    def workspace(n, extra=0):
        count = Z()
        assert size(n, C.byref(count)) == 0
        total = max(count.value, extra)
        return np.zeros(total), total

    for trial in range(500):
        n = int(rng.integers(2, 10))
        chain = rng.random((n, n)) + 0.01
        np.fill_diagonal(chain, 0)
        chain /= chain.sum(1, keepdims=True)
        holding = np.ascontiguousarray(rng.uniform(0.1, 5, n))
        work, count = workspace(n)

        out = np.zeros(n)
        assert shares(view(chain), data(holding), data(work), count, data(out)) == 0
        values, vectors = np.linalg.eig(chain.T)
        embedded = np.real(vectors[:, np.argmin(abs(values - 1))])
        expected = embedded * holding / (embedded @ holding)
        close(out, expected)

        targets = np.zeros(n, np.uint8)
        targets[rng.choice(n, int(rng.integers(1, n)), replace=False)] = 1
        probability, times = np.zeros(n), np.zeros(n)
        assert hitting(view(chain), data(holding), targets.ctypes.data_as(V), data(work), count, data(probability), data(times)) == 0
        others = np.flatnonzero(targets == 0)
        expected = np.zeros(n)
        expected[others] = np.linalg.solve(np.eye(others.size) - chain[np.ix_(others, others)], holding[others])
        close(probability, np.ones(n))
        close(times, expected)

        longest, horizon = int(rng.integers(1, 6)), int(rng.integers(0, 25))
        sojourn = rng.random((n, longest)) + 0.01
        sojourn /= sojourn.sum(1, keepdims=True)
        start = np.ascontiguousarray(rng.dirichlet(np.ones(n)))
        history = np.zeros((horizon + 1, n))
        work, count = workspace(n, (horizon + 1) * n + n * (longest + 1))
        assert occupancy(view(chain), view(sojourn), data(start), horizon, data(work), count, view(history)) == 0
        # The same process as a Markov chain over (state, steps left to stay).
        big = np.zeros((n * longest, n * longest))
        for i in range(n):
            for left in range(longest):
                if left > 0:
                    big[i * longest + left, i * longest + left - 1] = 1
                else:
                    for j in range(n):
                        big[i * longest, j * longest: (j + 1) * longest] = chain[i, j] * sojourn[j]
        spread = (start[:, None] * sojourn).ravel()
        for step in range(horizon + 1):
            close(history[step], spread.reshape(n, longest).sum(1))
            spread = spread @ big

        generator = rng.random((n, n)) * (rng.random((n, n)) < 0.7) * float(rng.choice([0.01, 1, 100]))
        np.fill_diagonal(generator, 0)
        np.fill_diagonal(generator, -generator.sum(1))
        generator = np.ascontiguousarray(generator)
        work, count = workspace(n)
        time = float(rng.choice([0.0, 0.01, 0.5, 3.0, 40.0]))
        matrix = np.zeros((n, n))
        assert transition(view(generator), time, data(work), count, view(matrix)) == 0
        exact = expm(generator * time)
        close(matrix, exact, 1e-8)
        assert matrix.min() >= 0
        start = np.ascontiguousarray(rng.dirichlet(np.ones(n)))
        moved = start.copy()
        assert advance(view(generator), data(moved), time, data(work), count) == 0
        close(moved, start @ exact, 1e-8)

        kernel = null_space(generator.T)
        out = np.zeros(n)
        status = stationary(view(generator), data(work), count, data(out))
        if kernel.shape[1] == 1:
            assert status == 0, status
            close(out, kernel[:, 0] / kernel[:, 0].sum(), 1e-8)
        else:
            assert status == 9, status

    # Long paths spend time in each state as the stationary distribution says.
    generator = np.array([[-2.0, 1.5, 0.5], [1.0, -1.0, 0.0], [0.0, 4.0, -4.0]])
    capacity = 400000
    states, times, written, seed = np.zeros(capacity, np.uint32), np.zeros(capacity), Z(), C.c_uint64(99)
    until = 100000.0
    assert sample(view(generator), 0, until, C.byref(seed), states.ctypes.data_as(WORDS), data(times), capacity, C.byref(written)) == 0
    stays = np.diff(np.append(times[:written.value], until))
    share = np.bincount(states[:written.value], weights=stays, minlength=3) / until
    work, count = workspace(3)
    out = np.zeros(3)
    assert stationary(view(generator), data(work), count, data(out)) == 0
    close(share, out, 0.01)

    print(f'Continuous and semi-Markov checks passed: {checks}; NumPy {np.__version__}, SciPy {scipy.__version__}')


if __name__ == '__main__':
    main()
