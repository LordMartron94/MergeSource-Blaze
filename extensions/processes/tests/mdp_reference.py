#!/usr/bin/env python3
"""Check Blaze decision processes against linear programming and brute force."""
import argparse
import ctypes as C
import itertools
from pathlib import Path

import numpy as np
import scipy
from scipy import sparse
from scipy.optimize import linprog

POINTER = C.POINTER(C.c_double)
WORDS = C.POINTER(C.c_uint32)


class Csr(C.Structure):
    _fields_ = [('elements', POINTER), ('column_indices', WORDS), ('row_offsets', C.POINTER(C.c_size_t)), ('rows', C.c_uint32),
                ('columns', C.c_uint32), ('entries', C.c_size_t), ('row_offset_capacity', C.c_size_t), ('entry_capacity', C.c_size_t)]


class Model(C.Structure):
    _fields_ = [('transitions', C.POINTER(Csr)), ('rewards', POINTER), ('states', C.c_uint32), ('actions', C.c_uint32)]


class Result(C.Structure):
    _fields_ = [('iterations', C.c_uint32), ('residual', C.c_double)]


def data(array):
    return array.ctypes.data_as(POINTER)


def words(array):
    return array.ctypes.data_as(WORDS)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('library', type=Path)
    library = C.CDLL(str(parser.parse_args().library.resolve()))
    rng = np.random.default_rng(20261212)
    checks = 0

    def api(name, *arguments):
        function = getattr(library, 'blaze_mdp_' + name)
        function.restype = C.c_int
        function.argtypes = arguments
        return function

    M, R = C.POINTER(Model), C.POINTER(Result)
    iterate = api('values_iterate', M, C.c_double, C.c_double, C.c_uint32, POINTER, WORDS, R)
    evaluate = api('policy_evaluate', M, C.c_double, WORDS, C.c_double, C.c_uint32, POINTER, R)
    improve = api('policy_iterate', M, C.c_double, C.c_double, C.c_uint32, POINTER, WORDS, R)
    horizon = api('horizon_solve', M, C.c_double, C.c_uint32, POINTER, POINTER, WORDS, POINTER)

    def close(actual, expected, tolerance=1e-7):
        nonlocal checks
        np.testing.assert_allclose(actual, expected, rtol=tolerance, atol=tolerance)
        checks += 1

    for trial in range(600):
        states, actions = int(rng.integers(1, 12)), int(rng.integers(1, 5))
        available = rng.random((states, actions)) < 0.7
        available[np.arange(states), rng.integers(actions, size=states)] = True
        dense = rng.random((states * actions, states)) * (rng.random((states * actions, states)) < rng.uniform(0.2, 1))
        for row in range(states * actions):
            if not available.flat[row]:
                dense[row] = 0
            else:
                if dense[row].sum() == 0:
                    dense[row, rng.integers(states)] = 1
                dense[row] /= dense[row].sum()
        rewards = np.ascontiguousarray(rng.normal(size=states * actions) * 3)
        matrix = sparse.csr_matrix(dense)
        elements, columns = np.ascontiguousarray(matrix.data), np.ascontiguousarray(matrix.indices, np.uint32)
        offsets = np.ascontiguousarray(matrix.indptr, np.uint64)
        csr = Csr(data(elements), words(columns), offsets.ctypes.data_as(C.POINTER(C.c_size_t)), states * actions, states,
                  matrix.nnz, offsets.size, matrix.nnz)
        model = Model(C.pointer(csr), data(rewards), states, actions)
        discount = float(rng.choice([0.0, 0.5, 0.9, 0.99]))

        rows = [(s, a) for s in range(states) for a in range(actions) if available[s, a]]
        upper = np.array([discount * dense[s * actions + a] - np.eye(states)[s] for s, a in rows])
        bound = np.array([-rewards[s * actions + a] for s, a in rows])
        optimum = linprog(np.ones(states), A_ub=upper, b_ub=bound, bounds=(None, None), method='highs').x

        values, policy, result = np.zeros(states), np.zeros(states, np.uint32), Result()
        assert iterate(C.byref(model), discount, 1e-10, 100000, data(values), words(policy), C.byref(result)) == 0
        close(values, optimum)

        def value_of(choice):
            picked = [s * actions + choice[s] for s in range(states)]
            return np.linalg.solve(np.eye(states) - discount * dense[picked], rewards[picked])

        assert all(available[s, policy[s]] for s in range(states))
        close(value_of(policy), optimum)

        values[:] = 0
        assert improve(C.byref(model), discount, 1e-11, 100000, data(values), words(policy), C.byref(result)) == 0
        close(values, optimum)
        close(value_of(policy), optimum)

        choice = np.ascontiguousarray([rng.choice(np.flatnonzero(available[s])) for s in range(states)], np.uint32)
        values[:] = rng.normal(size=states)
        assert evaluate(C.byref(model), discount, words(choice), 1e-10, 100000, data(values), C.byref(result)) == 0
        close(values, value_of(choice))

        steps = int(rng.integers(1, 6))
        end = rng.normal(size=states)
        gamma = float(rng.choice([1.0, 0.8]))
        expected = end.copy()
        best_actions = []
        for _ in range(steps):
            q = (rewards + gamma * dense @ expected).reshape(states, actions)
            q[~available] = -np.inf
            expected = q.max(1)
            best_actions.append(q.argmax(1))
        values, policies, work = np.zeros(states), np.zeros(steps * states, np.uint32), np.zeros(states)
        assert horizon(C.byref(model), gamma, steps, data(end), data(values), words(policies), data(work)) == 0
        close(values, expected, 1e-11)
        np.testing.assert_array_equal(policies.reshape(steps, states), best_actions[::-1])
        checks += 1
        if states <= 3 and actions <= 2 and steps <= 3:  # every plan, by hand
            best = None
            for plan in itertools.product(*[np.flatnonzero(available[s]) for _ in range(steps) for s in range(states)]):
                v = end.copy()
                for t in reversed(range(steps)):
                    picked = [s * actions + plan[t * states + s] for s in range(states)]
                    v = rewards[picked] + gamma * dense[picked] @ v
                best = v if best is None else np.maximum(best, v)
            close(values, best, 1e-11)

    print(f'Decision process checks passed: {checks}; NumPy {np.__version__}, SciPy {scipy.__version__}')


if __name__ == '__main__':
    main()
