#!/usr/bin/env python3
"""Differential checks of Blaze probability operations against NumPy/LAPACK.

Usage: python probability_reference.py /path/to/libblaze.so
NumPy is a test-only reference; Blaze never links it.
"""

import argparse
import ctypes as ct
import math
from pathlib import Path

import numpy as np


class Error(ct.Structure):
    pass


Error._fields_ = [("file", ct.c_char_p), ("line", ct.c_uint32),
                 ("code", ct.c_uint64), ("message", ct.c_char_p),
                 ("cause", ct.POINTER(Error))]


class StationaryResult(ct.Structure):
    _fields_ = [("iterations", ct.c_uint64), ("residual", ct.c_double)]


class MixingResult(ct.Structure):
    _fields_ = [("iterations", ct.c_uint64), ("bound", ct.c_double)]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("library", type=Path)
    args = parser.parse_args()
    library = ct.CDLL(str(args.library.resolve()))
    success = Error.in_dll(library, "nexus_program_errors_success").code
    pointer = ct.POINTER(ct.c_double)
    error_pointer = ct.POINTER(Error)
    checks = 0

    def api(name, result, *arguments):
        function = getattr(library, "blaze_probability_" + name)
        function.restype = result
        function.argtypes = arguments
        return function

    def checked(error):
        assert error, "Blaze returned a NULL error object"
        if error.contents.code != success:
            chain = []
            while error:
                value = error.contents
                chain.append(value.message.decode() if value.message else str(value.code))
                error = value.cause
            raise AssertionError(" <- ".join(chain))

    create = api("markov_model_create", ct.c_void_p)
    destroy = api("markov_model_destroy", None, ct.c_void_p)
    state_new = api("markov_model_state_new", ct.c_uint64, ct.c_void_p)
    transition_set = api("markov_model_transition_set", error_pointer, ct.c_void_p, ct.c_uint64, ct.c_uint64, ct.c_uint64)
    predict = api("markov_model_distribution_predict", error_pointer, ct.c_void_p, ct.c_uint64, ct.c_uint64,
                  pointer, ct.c_uint64, pointer, ct.c_uint64)
    stationary = api("markov_model_stationary_distribution_get", error_pointer, ct.c_void_p, ct.c_double, ct.c_uint64,
                     pointer, ct.c_uint64, pointer, ct.c_uint64, ct.POINTER(StationaryResult))
    mixing = api("markov_model_mixing_time_get", error_pointer, ct.c_void_p, ct.c_double, ct.c_uint64,
                 pointer, ct.c_uint64, ct.POINTER(MixingResult))
    estimate = api("sample_count_estimate", error_pointer, ct.c_double, ct.c_double, ct.POINTER(ct.c_uint64))
    rng = np.random.default_rng(20261211)

    for size in (1, 2, 3, 5, 9):
        for trial in range(10):
            weights = rng.integers(1, 1000, size=(size, size), dtype=np.uint64)
            if trial % 2:
                weights[rng.random((size, size)) < 0.6] = 0
            matrix = np.zeros((size, size), dtype=float)
            for i, row in enumerate(weights):
                total = int(row.sum())
                if total:
                    matrix[i] = row / total
                else:
                    matrix[i, i] = 1.0
            model = create()
            try:
                for i in range(size):
                    assert state_new(model) == i
                for i in range(size):
                    for j in range(size):
                        checked(transition_set(model, i, j, int(weights[i, j])))
                out = (ct.c_double * size)()
                scratch = (ct.c_double * size)()
                for start in range(size):
                    for steps in (0, 1, 2, 7, 31):
                        checked(predict(model, start, steps, out, size, scratch, size))
                        expected = np.linalg.matrix_power(matrix, steps)[start]
                        np.testing.assert_allclose(np.ctypeslib.as_array(out), expected, atol=2e-13, rtol=2e-13)
                        checks += 1
                if trial % 2 == 0:
                    system = matrix.T - np.eye(size)
                    system[-1] = 1.0
                    right = np.zeros(size)
                    right[-1] = 1.0
                    exact_stationary = np.linalg.solve(system, right)
                    result = StationaryResult()
                    checked(stationary(model, 1e-13, 10000, out, size, scratch, size, ct.byref(result)))
                    np.testing.assert_allclose(np.ctypeslib.as_array(out), exact_stationary, atol=2e-11, rtol=2e-11)
                    assert result.residual <= 1e-13
                    checks += 1
                    work = (ct.c_double * (3 * size))()
                    bound = MixingResult()
                    checked(mixing(model, 0.01, 128, work, 3 * size, ct.byref(bound)))
                    power = np.linalg.matrix_power(matrix, bound.iterations)
                    true_worst_distance = 0.5 * np.abs(power - exact_stationary).sum(axis=1).max()
                    assert true_worst_distance <= bound.bound + 2e-12
                    assert bound.bound <= 0.01
                    checks += 1
            finally:
                destroy(model)

    for epsilon in (1.0, 0.1, 0.01, 0.005):
        for delta in (0.5, 0.05, 0.01, 1e-12):
            count = ct.c_uint64()
            checked(estimate(epsilon, delta, ct.byref(count)))
            assert count.value == math.ceil(math.log(2.0 / delta) / (2 * epsilon * epsilon))
            checks += 1

    print(f"Probability differential checks passed: {checks}; NumPy {np.__version__}")


if __name__ == "__main__":
    main()
