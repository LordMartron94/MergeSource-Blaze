#!/usr/bin/env python3
"""Compare Blaze linear programming with SciPy's HiGHS on random programs."""
import argparse
import ctypes as C
import time
from pathlib import Path

import numpy as np
import scipy
from scipy.optimize import linprog

POINTER = C.POINTER(C.c_double)


class Matrix(C.Structure):
    _fields_ = [('elements', POINTER), ('rows', C.c_uint32), ('columns', C.c_uint32), ('row_stride', C.c_size_t), ('capacity', C.c_size_t)]


class Problem(C.Structure):
    _fields_ = [('constraints', C.POINTER(Matrix)), ('relations', C.POINTER(C.c_int)), ('limits', POINTER), ('costs', POINTER),
                ('lower', POINTER), ('upper', POINTER)]


class Result(C.Structure):
    _fields_ = [('outcome', C.c_int), ('objective', C.c_double), ('iterations', C.c_size_t)]


def data(array):
    return array.ctypes.data_as(POINTER)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('library', type=Path)
    library = C.CDLL(str(parser.parse_args().library.resolve()))
    size = library.blaze_program_workspace_count_get
    size.restype, size.argtypes = C.c_int, [C.c_uint32, C.c_uint32, C.POINTER(C.c_size_t)]
    solve = library.blaze_program_linear_solve
    solve.restype = C.c_int
    solve.argtypes = [C.POINTER(Problem), C.c_size_t, POINTER, POINTER, POINTER, POINTER, C.c_size_t, C.POINTER(Result)]

    def run(a, relations, b, c, lower, upper):
        rows, columns = a.shape
        matrix = Matrix(data(a), rows, columns, columns, a.size)
        problem = Problem(C.pointer(matrix), relations.ctypes.data_as(C.POINTER(C.c_int)), data(b), data(c), data(lower), data(upper))
        needed = C.c_size_t()
        assert size(rows, columns, C.byref(needed)) == 0
        workspace, x, duals, reduced, result = np.zeros(needed.value), np.zeros(columns), np.zeros(rows), np.zeros(columns), Result()
        status = solve(C.byref(problem), 100000, data(x), data(duals), data(reduced), data(workspace), workspace.size, C.byref(result))
        return status, result, x, duals, reduced

    def reference(a, relations, b, c, lower, upper):
        bounds = [(None if np.isneginf(l) else l, None if np.isposinf(u) else u) for l, u in zip(lower, upper)]
        above = np.where(relations == 2, -1.0, 1.0)
        inequality = relations != 1
        return linprog(c, A_ub=(a * above[:, None])[inequality] if inequality.any() else None,
                       b_ub=(b * above)[inequality] if inequality.any() else None,
                       A_eq=a[~inequality] if (~inequality).any() else None, b_eq=b[~inequality] if (~inequality).any() else None,
                       bounds=bounds, method='highs', options={'presolve': False})

    rng = np.random.default_rng(20261212)
    checks, outcomes = 0, [0, 0, 0]
    for trial in range(3000):
        rows, columns = int(rng.integers(1, 25)), int(rng.integers(1, 25))
        integral = trial % 3 == 0
        if integral:  # small integers make degenerate vertices common
            a = rng.integers(-2, 3, size=(rows, columns)).astype(float)
            c = rng.integers(-3, 4, size=columns).astype(float)
        else:
            a = rng.normal(size=(rows, columns)) * (rng.random((rows, columns)) < 0.7)
            c = rng.normal(size=columns)
        a = np.ascontiguousarray(a)
        relations = np.ascontiguousarray(rng.choice([0, 1, 2], size=rows, p=[0.6, 0.15, 0.25]), np.int32)
        lower, upper = np.zeros(columns), np.full(columns, np.inf)
        kind = rng.integers(0, 4, size=columns)
        lower[kind == 1], upper[kind == 1] = -2, 3
        lower[kind == 2], upper[kind == 2] = -np.inf, 4
        lower[(kind == 3) & (rng.random(columns) < 0.5)] = -np.inf
        inside = np.clip(rng.normal(size=columns), lower, upper)
        level = a @ inside
        slack = rng.integers(0, 3, size=rows).astype(float) if integral else rng.random(rows)
        b = level + np.where(relations == 0, slack, np.where(relations == 2, -slack, 0))
        if trial % 5 == 4:  # disturb the limits so that some programs are infeasible
            b = b + rng.normal(size=rows) * 3
        if integral:
            b = np.round(b)
        b = np.ascontiguousarray(b)

        status, result, x, duals, reduced = run(a, relations, b, c, lower, upper)
        expected = reference(a, relations, b, c, lower, upper)
        assert status == 0, (trial, status, result.outcome)
        # HiGHS: 0 optimal, 2 infeasible, 3 unbounded; it may call an unbounded program "infeasible or unbounded".
        if expected.status == 0:
            assert result.outcome == 0, (trial, result.outcome, expected.fun)
            np.testing.assert_allclose(result.objective, expected.fun, rtol=1e-7, atol=1e-7, err_msg=str(trial))
            level = a @ x
            tolerance = 1e-7 * (1 + np.abs(b))
            assert np.all((x >= lower - 1e-7) & (x <= upper + 1e-7))
            assert np.all((relations != 0) | (level <= b + tolerance))
            assert np.all((relations != 2) | (level >= b - tolerance))
            assert np.all((relations != 1) | (np.abs(level - b) <= tolerance))
            # Duality certificate: the reduced costs are consistent and have the right signs.
            np.testing.assert_allclose(reduced, c - a.T @ duals, rtol=0, atol=1e-7)
            assert np.all((reduced > -1e-7) | (x >= upper - 1e-7))
            assert np.all((reduced < 1e-7) | (x <= lower + 1e-7))
            assert np.all((relations != 0) | (duals <= 1e-7)) and np.all((relations != 2) | (duals >= -1e-7))
            assert np.all((np.abs(duals) < 1e-7) | (np.abs(level - b) <= tolerance))
            checks += 10
            outcomes[0] += 1
        elif expected.status in (2, 3):
            feasible = reference(a, relations, b, np.zeros(columns), lower, upper).status == 0
            assert result.outcome == (2 if feasible else 1), (trial, result.outcome, expected.status, feasible)
            outcomes[2 if feasible else 1] += 1
            checks += 1

    times = []
    for rows, columns in ((100, 150), (300, 500)):
        a = np.ascontiguousarray(rng.random((rows, columns)))
        c = -rng.random(columns)
        b = np.ascontiguousarray(a @ rng.random(columns))
        relations = np.zeros(rows, np.int32)
        lower, upper = np.zeros(columns), np.full(columns, np.inf)
        start = time.perf_counter()
        status, result, *_ = run(a, relations, b, c, lower, upper)
        middle = time.perf_counter()
        expected = reference(a, relations, b, c, lower, upper)
        end = time.perf_counter()
        assert status == 0 and result.outcome == 0
        np.testing.assert_allclose(result.objective, expected.fun, rtol=1e-8)
        times.append(f'{rows}x{columns}: {middle - start:.3f} s ({result.iterations} pivots), HiGHS {end - middle:.3f} s')
        checks += 1

    print(f'Program checks passed: {checks}; optimal/infeasible/unbounded {outcomes}; {"; ".join(times)}; SciPy {scipy.__version__}')


if __name__ == '__main__':
    main()
