#!/usr/bin/env python3
"""Compare Blaze's hidden Markov, Kalman and series calls with NumPy and statsmodels."""
import argparse
import ctypes as C
from pathlib import Path

import numpy as np
import statsmodels
from statsmodels.tsa.stattools import acf, levinson_durbin

POINTER = C.POINTER(C.c_double)


class Matrix(C.Structure):
    _fields_ = [('elements', POINTER), ('rows', C.c_uint32), ('columns', C.c_uint32), ('row_stride', C.c_size_t), ('capacity', C.c_size_t)]


class Fitted(C.Structure):
    _fields_ = [('log_likelihood', C.c_double), ('iterations', C.c_uint32)]


def data(array):
    return array.ctypes.data_as(POINTER)


def view(array):
    return Matrix(data(array), array.shape[0], array.shape[1], array.shape[1], array.size)


def forward_backward(initial, transition, emissions):
    """Scaled passes written independently; returns likelihood, posteriors and expected transitions."""
    steps, states = emissions.shape
    forward, backward, scales = np.zeros((steps, states)), np.ones((steps, states)), np.zeros(steps)
    current = initial * emissions[0]
    for step in range(steps):
        if step:
            current = (forward[step - 1] @ transition) * emissions[step]
        scales[step] = current.sum()
        forward[step] = current / scales[step]
    for step in range(steps - 2, -1, -1):
        backward[step] = transition @ (emissions[step + 1] * backward[step + 1]) / scales[step + 1]
    posteriors = forward * backward
    counts = np.zeros((states, states))
    for step in range(steps - 1):
        counts += np.outer(forward[step], emissions[step + 1] * backward[step + 1] / scales[step + 1]) * transition
    return np.log(scales).sum(), posteriors, counts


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

    smooth = api('blaze_hmm_smooth', POINTER, C.POINTER(Matrix), C.POINTER(Matrix), C.POINTER(Matrix), POINTER, POINTER, C.c_size_t, POINTER)
    fit = api('blaze_hmm_fit', C.POINTER(C.c_uint32), C.POINTER(C.c_size_t), C.c_size_t, C.c_double, C.c_uint32, POINTER, C.POINTER(Matrix),
              C.POINTER(Matrix), POINTER, C.c_size_t, C.POINTER(Fitted))
    size = api('blaze_hmm_workspace_count_get', C.c_size_t, C.c_uint32, C.c_uint32, C.POINTER(C.c_size_t))
    predict = api('blaze_kalman_predict', C.POINTER(Matrix), C.POINTER(Matrix), POINTER, C.POINTER(Matrix), POINTER, C.c_size_t)
    update = api('blaze_kalman_update', C.POINTER(Matrix), C.POINTER(Matrix), POINTER, POINTER, C.POINTER(Matrix), POINTER, C.c_size_t,
                 POINTER)
    correlate = api('blaze_series_autocorrelation', POINTER, C.c_size_t, C.c_size_t, POINTER, POINTER)
    regress = api('blaze_series_autoregression_fit', POINTER, C.c_size_t, POINTER, POINTER, POINTER)

    for _ in range(150):
        states, steps, symbols = int(rng.integers(1, 8)), int(rng.integers(1, 200)), int(rng.integers(2, 6))
        initial = rng.dirichlet(np.ones(states))
        transition = np.ascontiguousarray(rng.dirichlet(np.ones(states), states))
        emission = np.ascontiguousarray(rng.dirichlet(np.ones(symbols), states))
        observed = rng.integers(symbols, size=steps).astype(np.uint32)
        emissions = emission[:, observed].T
        logs = np.ascontiguousarray(np.log(emissions))
        needed = C.c_size_t()
        assert size(steps, states, symbols, C.byref(needed)) == 0
        workspace = np.zeros(needed.value)
        posteriors, counts, likelihood = np.zeros((steps, states)), np.zeros((states, states)), np.zeros(1)
        assert smooth(data(initial), view(transition), view(logs), view(posteriors), data(counts), data(workspace), workspace.size,
                      data(likelihood)) == 0
        expected = forward_backward(initial, transition, emissions)
        np.testing.assert_allclose(likelihood[0], expected[0], rtol=1e-11, atol=1e-11)
        np.testing.assert_allclose(posteriors, expected[1], rtol=1e-9, atol=1e-12)
        np.testing.assert_allclose(counts, expected[2], rtol=1e-9, atol=1e-11)
        checks += 3

        # Three Baum-Welch steps, step for step.
        cuts = sorted(set(rng.integers(1, steps, size=2))) if steps > 2 else []
        lengths = np.diff([0, *cuts, steps]).astype(np.uintp)
        model = [initial.copy(), transition.copy(), emission.copy()]
        total = 0.0
        for iteration in range(4):
            first, moves, emits, total, offset = np.zeros(states), np.zeros((states, states)), np.zeros((states, symbols)), 0.0, 0
            for length in lengths:
                part = observed[offset:offset + int(length)]
                offset += int(length)
                score, shares, expected_moves = forward_backward(model[0], model[1], model[2][:, part].T)
                total += score
                first += shares[0]
                moves += expected_moves
                for symbol in range(symbols):
                    emits[:, symbol] += shares[part == symbol].sum(0)
            if iteration < 3:
                model[0] = first / first.sum()
                keep = moves.sum(1) > 0
                model[1][keep] = moves[keep] / moves[keep].sum(1, keepdims=True)
                model[2] = emits / emits.sum(1, keepdims=True)
        start, mover, emitter, report = initial.copy(), transition.copy(), emission.copy(), Fitted()
        status = fit(observed.ctypes.data_as(C.POINTER(C.c_uint32)), lengths.ctypes.data_as(C.POINTER(C.c_size_t)), lengths.size, 0.0, 3,
                     data(start), view(mover), view(emitter), data(workspace), workspace.size, C.byref(report))
        assert status in (0, 3), status
        if status == 3:
            np.testing.assert_allclose(start, model[0], rtol=1e-8, atol=1e-10)
            np.testing.assert_allclose(mover, model[1], rtol=1e-8, atol=1e-10)
            np.testing.assert_allclose(emitter, model[2], rtol=1e-8, atol=1e-10)
            np.testing.assert_allclose(report.log_likelihood, total, rtol=1e-10, atol=1e-10)
            checks += 4

    for _ in range(150):
        n, m = int(rng.integers(1, 9)), int(rng.integers(1, 6))
        transition = np.ascontiguousarray(rng.normal(size=(n, n)) * 0.4 + np.eye(n) * 0.5)
        root = rng.normal(size=(n, n)) * 0.3
        process = np.ascontiguousarray(root @ root.T + 1e-3 * np.eye(n))
        observation = np.ascontiguousarray(rng.normal(size=(m, n)))
        root = rng.normal(size=(m, m))
        noise = np.ascontiguousarray(root @ root.T + 0.1 * np.eye(m))
        state, covariance = np.ascontiguousarray(rng.normal(size=n)), np.ascontiguousarray(np.eye(n) * 5)
        expected_state, expected_covariance = state.copy(), covariance.copy()
        workspace = np.zeros(3 * m * n + m * m + 3 * m + 2 * n * n + 2 * n)
        for _ in range(12):
            assert predict(view(transition), view(process), data(state), view(covariance), data(workspace), workspace.size) == 0
            expected_state = transition @ expected_state
            expected_covariance = transition @ expected_covariance @ transition.T + process
            measurement = np.ascontiguousarray(rng.normal(size=m) * 2)
            likelihood = np.zeros(1)
            assert update(view(observation), view(noise), data(measurement), data(state), view(covariance), data(workspace),
                          workspace.size, data(likelihood)) == 0
            innovation = measurement - observation @ expected_state
            spread = observation @ expected_covariance @ observation.T + noise
            gain = np.linalg.solve(spread, observation @ expected_covariance).T
            expected_state = expected_state + gain @ innovation
            expected_covariance = expected_covariance - gain @ spread @ gain.T
            expected_likelihood = -0.5 * (m * np.log(2 * np.pi) + np.linalg.slogdet(spread)[1]
                                          + innovation @ np.linalg.solve(spread, innovation))
            np.testing.assert_allclose(state, expected_state, rtol=1e-7, atol=1e-9)
            np.testing.assert_allclose(covariance, expected_covariance, rtol=1e-7, atol=1e-9)
            np.testing.assert_allclose(likelihood[0], expected_likelihood, rtol=1e-8, atol=1e-9)
            checks += 3

    for _ in range(200):
        count = int(rng.integers(10, 400))
        series = np.zeros(count)
        for step in range(1, count):
            series[step] = 0.7 * series[step - 1] + rng.normal()
        lags = int(rng.integers(1, min(count - 1, 20)))
        correlations, workspace = np.zeros(lags + 1), np.zeros(count)
        assert correlate(data(series), count, lags, data(correlations), data(workspace)) == 0
        np.testing.assert_allclose(correlations, acf(series, nlags=lags, fft=False), rtol=1e-10, atol=1e-12)
        coefficients, partial, share = np.zeros(lags), np.zeros(lags), np.zeros(1)
        assert regress(data(correlations), lags, data(coefficients), data(partial), data(share)) == 0
        variance, expected, partials, _, _ = levinson_durbin(correlations, nlags=lags, isacov=True)
        np.testing.assert_allclose(coefficients, expected, rtol=1e-9, atol=1e-11)
        np.testing.assert_allclose(partial, partials[1:], rtol=1e-9, atol=1e-11)
        np.testing.assert_allclose(share[0], variance, rtol=1e-9, atol=1e-11)
        checks += 4

    print(f'Temporal checks passed: {checks}; NumPy {np.__version__}, statsmodels {statsmodels.__version__}')


if __name__ == '__main__':
    main()
