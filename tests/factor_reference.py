#!/usr/bin/env python3
"""Check actual Blaze dense factors against NumPy/SciPy LAPACK invariants."""

import argparse
import ctypes as ct
from pathlib import Path

import numpy as np
from scipy import linalg


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("library", type=Path)
    args = parser.parse_args()
    library = ct.CDLL(str(args.library.resolve()))
    rng = np.random.default_rng(20261212)
    checks = 0

    for suffix, dtype, scalar in (("f32", np.float32, ct.c_float), ("f64", np.float64, ct.c_double)):
        class Matrix(ct.Structure):
            _fields_ = [("elements", ct.POINTER(scalar)), ("rows", ct.c_uint32), ("columns", ct.c_uint32),
                        ("row_stride", ct.c_size_t), ("capacity", ct.c_size_t)]

        matrix_ptr = ct.POINTER(Matrix)
        scalars = ct.POINTER(scalar)
        indices = ct.POINTER(ct.c_uint32)
        eps = np.finfo(dtype).eps
        tolerance = 100 * eps
        cutoff = 100 * eps

        def api(action, *arguments):
            function = getattr(library, f"blaze_matrixnd_{action}{suffix}")
            function.restype = ct.c_int
            function.argtypes = arguments
            return function

        def pack(values, padding=0):
            values = np.asarray(values, dtype=dtype)
            rows, columns = values.shape
            array = np.full((rows, columns + padding), np.nan, dtype=dtype)
            array[:, :columns] = values
            return array, Matrix(array.ctypes.data_as(scalars), rows, columns, columns + padding, array.size)

        def close(actual, expected, multiplier=1):
            nonlocal checks
            scale = max(1.0, float(np.max(np.abs(expected))))
            np.testing.assert_allclose(actual, expected, atol=tolerance * multiplier * scale, rtol=tolerance * multiplier)
            checks += 1

        lu_factor = api("lu_factor", matrix_ptr, indices, ct.c_size_t)
        lu_solve = api("lu_solve", matrix_ptr, indices, ct.c_size_t, matrix_ptr)
        chol = api("cholesky_factor", matrix_ptr, scalar)
        chol_solve = api("cholesky_solve", matrix_ptr, matrix_ptr)
        logdet = api("cholesky_log_determinant", matrix_ptr, scalars)
        triangular = api("triangular_solve", matrix_ptr, ct.c_ubyte, ct.c_ubyte, ct.c_ubyte, matrix_ptr)
        qr = api("qr_factor", matrix_ptr, scalars, ct.c_size_t, indices, ct.c_size_t, scalar, indices)
        apply_q = api("qr_apply", matrix_ptr, scalars, ct.c_size_t, ct.c_ubyte, matrix_ptr)
        least_squares = api("qr_solve", matrix_ptr, scalars, ct.c_size_t, indices, ct.c_size_t, scalar,
                           matrix_ptr, matrix_ptr, scalars, ct.c_size_t)

        for rows, columns in ((1, 1), (2, 2), (3, 5), (7, 3), (9, 9), (15, 7)):
            count = min(rows, columns)
            for _ in range(8):
                original = rng.normal(size=(rows, columns)).astype(dtype)
                original[:count, :count] += np.eye(count, dtype=dtype) * 2
                data, matrix = pack(original, 2)
                pivots = (ct.c_uint32 * count)()
                assert lu_factor(matrix, pivots, count) == 0
                packed = data[:, :columns]
                permuted = original.copy()
                for i, pivot in enumerate(pivots):
                    permuted[[i, pivot]] = permuted[[pivot, i]]
                lower = np.tril(packed[:, :count], -1) + np.eye(rows, count, dtype=dtype)
                upper = np.triu(packed[:count])
                close(lower @ upper, permuted, rows)
                assert np.isnan(data[:, columns:]).all()
                if rows == columns:
                    right = rng.normal(size=(rows, 3)).astype(dtype)
                    solution, rhs = pack(right, 1)
                    assert lu_solve(matrix, pivots, count, rhs) == 0
                    close(solution[:, :3], linalg.solve(original, right), rows)
                    close(original @ solution[:, :3], right, rows)

                data, matrix = pack(original, 1)
                tau = np.empty(count, dtype=dtype)
                permutation = (ct.c_uint32 * columns)()
                rank = ct.c_uint32()
                assert qr(matrix, tau.ctypes.data_as(scalars), count, permutation, columns, cutoff, ct.byref(rank)) == 0
                assert rank.value == count
                q_data, q_view = pack(np.eye(rows, dtype=dtype))
                assert apply_q(matrix, tau.ctypes.data_as(scalars), count, False, q_view) == 0
                q = q_data.copy()
                r = np.triu(data[:count, :columns])
                close(q[:, :count] @ r, original[:, np.asarray(permutation)], rows)
                close(q.T @ q, np.eye(rows), rows)
                assert apply_q(matrix, tau.ctypes.data_as(scalars), count, True, q_view) == 0
                close(q_data, np.eye(rows), rows)
                reference_q, reference_r, _ = linalg.qr(original, pivoting=True, mode="economic")
                close(np.linalg.svd(r, compute_uv=False), np.linalg.svd(reference_r, compute_uv=False), rows)
                assert np.isnan(data[:, columns:]).all()
                if rows >= columns:
                    right = rng.normal(size=(rows, 2)).astype(dtype)
                    rhs_array, rhs = pack(right)
                    output, out = pack(np.full((columns, 2), -99, dtype=dtype), 1)
                    work = np.empty(rows * 2 + columns, dtype=dtype)
                    assert least_squares(matrix, tau.ctypes.data_as(scalars), count, permutation, columns, cutoff,
                                         rhs, out, work.ctypes.data_as(scalars), work.size) == 0
                    expected = linalg.lstsq(original, right, cond=cutoff, lapack_driver="gelsy")[0]
                    close(output[:, :2], expected, rows)
                    close(original.T @ (original @ output[:, :2] - right), np.zeros((columns, 2)), rows * rows)
                    output[:, :2] = -99
                    assert least_squares(matrix, tau.ctypes.data_as(scalars), count, permutation, columns, cutoff,
                                         rhs, out, work.ctypes.data_as(scalars), work.size - 1) != 0
                    assert np.all(output[:, :2] == -99)

        for size in (1, 2, 5, 12):
            for _ in range(8):
                source = rng.normal(size=(size, size)).astype(dtype)
                original = source @ source.T + np.eye(size, dtype=dtype)
                data, matrix = pack(original, 2)
                assert chol(matrix, 10 * eps) == 0
                factor = data[:, :size]
                close(factor, linalg.cholesky(original, lower=True), size)
                close(factor @ factor.T, original, size)
                result = scalar()
                assert logdet(matrix, ct.byref(result)) == 0
                close(result.value, np.linalg.slogdet(original)[1], size)
                right = rng.normal(size=(size, 2)).astype(dtype)
                output, rhs = pack(right)
                assert chol_solve(matrix, rhs) == 0
                close(output, linalg.solve(original, right, assume_a="pos"), size)
                assert np.isnan(data[:, size:]).all()

                for lower in (False, True):
                    triangular_matrix = np.tril(original) if lower else np.triu(original)
                    tri_array, tri_view = pack(triangular_matrix)
                    for transpose in (False, True):
                        for unit in (False, True):
                            output, rhs = pack(right)
                            assert triangular(tri_view, lower, transpose, unit, rhs) == 0
                            expected = linalg.solve_triangular(triangular_matrix, right, lower=lower,
                                                               trans="T" if transpose else "N", unit_diagonal=unit)
                            close(output, expected, size)

        # Extreme diagonal scales have representable factors even when global scaling would underflow.
        exponents = [-30, 0, 30] if suffix == "f32" else [-300, 0, 300]
        extreme = np.diag(np.power(10.0, exponents)).astype(dtype)
        data, matrix = pack(extreme)
        assert chol(matrix, 0) == 0
        np.testing.assert_allclose(np.diag(data), np.sqrt(np.diag(extreme)), rtol=tolerance, atol=0)
        checks += 1
        result = scalar()
        assert logdet(matrix, ct.byref(result)) == 0
        close(result.value, np.linalg.slogdet(extreme)[1], 10)
        high = 1e30 if suffix == "f32" else 1e300
        low = 1e-30 if suffix == "f32" else 1e-300
        asymmetric = np.array([[high, low], [0, low]], dtype=dtype)
        data, matrix = pack(asymmetric)
        assert chol(matrix, 0) != 0
        np.testing.assert_array_equal(data, asymmetric)
        for bad in (np.zeros((2, 2)), np.array([[1, 2], [2, 1]])):
            data, matrix = pack(bad)
            assert chol(matrix, 0) != 0
        for bad in (np.full((2, 2), np.nan), np.full((2, 2), np.inf)):
            data, matrix = pack(bad)
            pivots = (ct.c_uint32 * 2)()
            assert lu_factor(matrix, pivots, 2) != 0
            assert chol(matrix, 0) != 0
        for rows, columns in ((5, 3), (3, 5)):
            original = np.ones((rows, columns), dtype=dtype)
            data, matrix = pack(original)
            tau = np.empty(min(rows, columns), dtype=dtype)
            permutation = (ct.c_uint32 * columns)()
            rank = ct.c_uint32()
            assert qr(matrix, tau.ctypes.data_as(scalars), len(tau), permutation, columns, cutoff, ct.byref(rank)) == 0
            assert rank.value == 1

    print(f"Dense factor differential/property checks passed: {checks}; NumPy {np.__version__}")


if __name__ == "__main__":
    main()
