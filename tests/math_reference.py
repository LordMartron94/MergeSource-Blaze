#!/usr/bin/env python3
"""Compare Blaze itself with NumPy/LAPACK, SciPy/QUADPACK and mpmath.

Build blaze_math_reference_bridge, then pass its shared-library path. These
packages are test-only dependencies. No reference results come from Blaze.
"""

import argparse
import ctypes as ct
from pathlib import Path

import mpmath as mp
import numpy as np
from scipy import integrate, optimize
from scipy.spatial.transform import Rotation


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("bridge", type=Path)
    args = parser.parse_args()
    library = ct.CDLL(str(args.bridge.resolve()))
    rng = np.random.default_rng(431023)
    checks = 0

    def api(name, result, *arguments):
        function = getattr(library, name)
        function.restype = result
        function.argtypes = arguments
        return function

    def close(actual, expected, tolerance):
        nonlocal checks
        np.testing.assert_allclose(actual, expected, atol=tolerance, rtol=tolerance)
        checks += 1

    scalar_types = [("f", ct.c_double), ("f32", ct.c_float), ("f64", ct.c_double)]
    scalar_types += [(f"{kind}{bits}", getattr(ct, f"c_{stem}{bits}"))
                     for kind, stem in [("i", "int"), ("u", "uint")]
                     for bits in (8, 16, 32, 64)]

    for dimension in (2, 3, 4):
        for suffix, scalar in scalar_types:
            class Matrix(ct.Structure):
                _fields_ = [("elements", (scalar * dimension) * dimension)]

            class Vector(ct.Structure):
                _fields_ = [(name, scalar) for name in "xyzw"[:dimension]]

            floating = suffix.startswith("f")
            tolerance = 5e-5 if scalar is ct.c_float else 5e-12
            bridge_prefix = f"blaze_math_reference_bridge_matrix{dimension}{suffix}_"
            multiply = api(bridge_prefix + "multiply", None, ct.POINTER(Matrix), ct.POINTER(Matrix), ct.POINTER(Matrix))
            add = api(bridge_prefix + "add", None, ct.POINTER(Matrix), ct.POINTER(Matrix), ct.POINTER(Matrix))
            subtract = api(bridge_prefix + "subtract", None, ct.POINTER(Matrix), ct.POINTER(Matrix), ct.POINTER(Matrix))
            transpose = api(bridge_prefix + "transpose", None, ct.POINTER(Matrix), ct.POINTER(Matrix))
            scale = api(bridge_prefix + "multiply_scalar", None, ct.POINTER(Matrix), scalar, ct.POINTER(Matrix))
            determinant = api(bridge_prefix + "determinant_get", scalar, ct.POINTER(Matrix))
            apply = api(bridge_prefix + "vector_apply", None, ct.POINTER(Matrix), ct.POINTER(Vector), ct.POINTER(Vector))

            def pack(values):
                result = Matrix()
                np.ctypeslib.as_array(result.elements)[:] = values
                return result

            for _ in range(64):
                # Integer intermediates fit even int8, rather than invoking UB.
                a = rng.uniform(-2, 2, (dimension, dimension)) if floating else rng.integers(0, 4, (dimension, dimension))
                b = rng.uniform(-2, 2, (dimension, dimension)) if floating else rng.integers(0, 4, (dimension, dimension))
                left, right, out = pack(a), pack(b), Matrix()
                a = np.ctypeslib.as_array(left.elements).copy()
                b = np.ctypeslib.as_array(right.elements).copy()
                multiply(left, right, out)
                close(np.ctypeslib.as_array(out.elements), a @ b, tolerance)
                multiply(left, right, right)
                close(np.ctypeslib.as_array(right.elements), a @ b, tolerance)
                right = pack(b)
                add(left, right, out)
                close(np.ctypeslib.as_array(out.elements), a + b, tolerance)
                subtract(left, right, out)
                close(np.ctypeslib.as_array(out.elements), a - b, tolerance)
                transpose(left, left)
                close(np.ctypeslib.as_array(left.elements), a.T, tolerance)
                scale(left, scalar(2), out)
                close(np.ctypeslib.as_array(out.elements), a.T * 2, tolerance)
                vector = Vector(*range(1, dimension + 1))
                apply(left, vector, vector)
                close([getattr(vector, x) for x in "xyzw"[:dimension]], a.T @ np.arange(1, dimension + 1), tolerance)

            # Diagonal determinants have no overflow/cancellation ambiguity.
            diagonal = pack(np.eye(dimension) * 2)
            close(determinant(diagonal), 2**dimension, tolerance)
            if floating:
                implementation = bridge_prefix if suffix == "f" else f"blaze_matrix{dimension}{suffix}_"
                inverse = api(implementation + "invert", ct.c_ubyte, ct.POINTER(Matrix), ct.POINTER(Matrix))
                solve = api(implementation + "solve", ct.c_ubyte, ct.POINTER(Matrix), ct.POINTER(Vector), ct.POINTER(Vector))
                for _ in range(100):
                    values = rng.normal(size=(dimension, dimension)) + np.eye(dimension) * 4
                    matrix = pack(values)
                    values = np.ctypeslib.as_array(matrix.elements).copy()
                    expected = np.linalg.inv(values)
                    assert inverse(matrix, matrix)
                    close(np.ctypeslib.as_array(matrix.elements), expected, tolerance)
                    close(np.ctypeslib.as_array(matrix.elements) @ values, np.eye(dimension), tolerance * 4)
                    matrix = pack(values)
                    rhs = Vector(*rng.normal(size=dimension))
                    expected = np.linalg.solve(values, np.array([getattr(rhs, x) for x in "xyzw"[:dimension]]))
                    assert solve(matrix, rhs, rhs)
                    close([getattr(rhs, x) for x in "xyzw"[:dimension]], expected, tolerance)
                    close(determinant(matrix), np.linalg.det(values), tolerance * 4)
                for bad in (np.zeros((dimension, dimension)), np.full((dimension, dimension), np.nan), np.full((dimension, dimension), np.inf)):
                    matrix, out = pack(bad), pack(np.eye(dimension) * 7)
                    assert not inverse(matrix, out)
                    close(np.ctypeslib.as_array(out.elements), np.eye(dimension) * 7, 0)

            vector_prefix = f"blaze_math_reference_bridge_vector{dimension}{suffix}_"
            distance = api(vector_prefix + "distance", scalar if floating else ct.c_double, ct.POINTER(Vector), ct.POINTER(Vector))
            dot = api(vector_prefix + "dot", scalar, ct.POINTER(Vector), ct.POINTER(Vector))
            class InterpolatedVector(ct.Structure):
                _fields_ = [(name, scalar if floating else ct.c_double) for name in "xyzw"[:dimension]]

            lerp = api(vector_prefix + "lerp", None, ct.POINTER(Vector), ct.POINTER(Vector),
                       scalar if floating else ct.c_double, ct.POINTER(InterpolatedVector))
            cross = None
            if dimension < 4 and not suffix.startswith("u"):
                cross = api(vector_prefix + "cross", scalar if dimension == 2 else None,
                            ct.POINTER(Vector), ct.POINTER(Vector),
                            *([] if dimension == 2 else [ct.POINTER(Vector)]))
            for _ in range(32):
                left, right = Vector(*rng.integers(0, 4, dimension)), Vector(*rng.integers(0, 4, dimension))
                a = np.array([getattr(left, x) for x in "xyzw"[:dimension]], dtype=float)
                b = np.array([getattr(right, x) for x in "xyzw"[:dimension]], dtype=float)
                close(distance(left, right), np.linalg.norm(a - b), tolerance)
                close(dot(left, right), a @ b, tolerance)
                interpolated = InterpolatedVector()
                weight = (scalar if floating else ct.c_double)(0.3).value
                lerp(left, right, weight, interpolated)
                close([getattr(interpolated, x) for x in "xyzw"[:dimension]], a * (1 - weight) + b * weight, tolerance)
                if cross is not None:
                    if dimension == 2:
                        close(cross(left, right), a[0] * b[1] - a[1] * b[0], tolerance)
                    else:
                        cross(left, right, left)
                        close([getattr(left, x) for x in "xyz"], np.cross(a, b), tolerance)
            if floating:
                normalize = api(vector_prefix + "normalize", ct.c_ubyte, ct.POINTER(Vector), ct.POINTER(Vector))
                dtype = np.float32 if scalar is ct.c_float else np.float64
                for magnitude in (1, np.finfo(dtype).max / 4, np.finfo(dtype).tiny, float(np.nextafter(dtype(0), dtype(1)))):
                    vector = Vector(*([magnitude] * dimension))
                    assert normalize(vector, vector)
                    close([getattr(vector, x) for x in "xyzw"[:dimension]], np.ones(dimension) / np.sqrt(dimension), tolerance)
                for bad in (0, np.inf, np.nan):
                    vector, out = Vector(*([bad] * dimension)), Vector(*([7] * dimension))
                    assert not normalize(vector, out)
                    close([getattr(out, x) for x in "xyzw"[:dimension]], [7] * dimension, 0)

    nd_rng = np.random.default_rng(68203)
    for suffix, scalar in scalar_types[1:]:
        floating = suffix.startswith("f")
        dtype = np.ctypeslib.as_array((scalar * 1)()).dtype
        tolerance = 8e-5 if scalar is ct.c_float else 5e-11

        class View(ct.Structure):
            _fields_ = [("elements", ct.POINTER(scalar)), ("rows", ct.c_uint32),
                        ("columns", ct.c_uint32), ("row_stride", ct.c_size_t), ("capacity", ct.c_size_t)]

        prefix = f"blaze_matrixnd{suffix}_"
        make = api(prefix + "view_make", ct.c_int, ct.POINTER(scalar), ct.c_uint32, ct.c_uint32,
                   ct.c_size_t, ct.c_size_t, ct.POINTER(View))
        read = api(prefix + "const_view_make", ct.c_int, ct.POINTER(scalar), ct.c_uint32, ct.c_uint32,
                   ct.c_size_t, ct.c_size_t, ct.POINTER(View))
        multiply = api(prefix + "multiply", ct.c_int, ct.POINTER(View), ct.POINTER(View), ct.POINTER(View))
        add = api(prefix + "add", ct.c_int, ct.POINTER(View), ct.POINTER(View), ct.POINTER(View))
        subtract = api(prefix + "subtract", ct.c_int, ct.POINTER(View), ct.POINTER(View), ct.POINTER(View))
        scale = api(prefix + "multiply_scalar", ct.c_int, ct.POINTER(View), scalar, ct.POINTER(View))
        transpose = api(prefix + "transpose", ct.c_int, ct.POINTER(View), ct.POINTER(View))
        trace = api(prefix + "trace_get", ct.c_int, ct.POINTER(View), ct.POINTER(scalar))

        def pack_nd(values, padding=2):
            rows, columns = values.shape
            storage = np.full((rows, columns + padding), 7, dtype=dtype)
            storage[:, :columns] = values
            mutable, const = View(), View()
            pointer = storage.ctypes.data_as(ct.POINTER(scalar))
            assert make(pointer, rows, columns, storage.shape[1], storage.size, mutable) == 0
            assert read(pointer, rows, columns, storage.shape[1], storage.size, const) == 0
            return storage, mutable, const

        for rows, inner, columns in [(1, 1, 1), (3, 5, 2), (7, 11, 9), (17, 13, 23), (33, 35, 31)]:
            a_values = nd_rng.uniform(-1, 1, (rows, inner)) if floating else nd_rng.integers(0, 2, (rows, inner))
            b_values = nd_rng.uniform(-1, 1, (inner, columns)) if floating else nd_rng.integers(0, 2, (inner, columns))
            a_storage, a_mutable, a = pack_nd(a_values)
            b_storage, _, b = pack_nd(b_values)
            a_values, b_values = a_storage[:, :inner].copy(), b_storage[:, :columns].copy()
            out_storage, output, _ = pack_nd(np.zeros((rows, columns)))
            assert multiply(a, b, output) == 0
            close(out_storage[:, :columns], a_values @ b_values, tolerance)
            close(out_storage[:, columns:], 7, 0)
            close(a_storage[:, :inner], a_values, 0)
            close(b_storage[:, :columns], b_values, 0)
            transposed_storage, transposed, _ = pack_nd(np.zeros((inner, rows)))
            assert transpose(a, transposed) == 0
            close(transposed_storage[:, :rows], a_values.T, 0)
            close(transposed_storage[:, rows:], 7, 0)
            value = scalar()
            assert trace(a, value) == 0
            close(value.value, np.trace(a_values), tolerance)
            assert add(a, a, a_mutable) == 0
            close(a_storage[:, :inner], a_values * 2, tolerance)
            assert scale(a, scalar(2), a_mutable) == 0
            close(a_storage[:, :inner], a_values * 4, tolerance)
            assert subtract(a, a, a_mutable) == 0
            close(a_storage[:, :inner], 0, 0)
            close(a_storage[:, inner:], 7, 0)
            bad = View(a.elements, rows, inner, inner - 1, a.capacity)
            assert add(bad, a, a_mutable) == 1
            if rows == 3:
                overlapping = View(a.elements, rows, columns, a.row_stride, a.capacity)
                before = a_storage.copy()
                assert multiply(a, b, overlapping) == 8
                close(a_storage, before, 0)
                offset = a_storage.ravel()[1:].ctypes.data_as(ct.POINTER(scalar))
                overlapping = View(offset, rows, inner, a.row_stride, a.capacity - 1)
                assert add(a, a, overlapping) == 8
                wrong_storage, wrong, _ = pack_nd(np.zeros((rows, columns + 1)))
                assert multiply(a, b, wrong) == 6
                close(wrong_storage, np.concatenate([np.zeros((rows, columns + 1)), np.full((rows, 2), 7)], axis=1), 0)

        for dimension in (1, 5, 33):
            values = nd_rng.uniform(-1, 1, (dimension, dimension)) if floating else nd_rng.integers(0, 2, (dimension, dimension))
            storage, mutable, const = pack_nd(values)
            expected = storage[:, :dimension].copy().T
            assert transpose(const, mutable) == 0
            close(storage[:, :dimension], expected, 0)
            close(storage[:, dimension:], 7, 0)

        sentinel = View(None, 123, 456, 789, 999)
        saved = bytes(sentinel)
        storage = np.ones(8, dtype=dtype)
        pointer = storage.ctypes.data_as(ct.POINTER(scalar))
        assert make(pointer, 0, 1, 1, 8, sentinel) == 1
        assert bytes(sentinel) == saved
        assert make(pointer, 0xFFFFFFFF, 0xFFFFFFFF, ct.c_size_t(-1).value, 8, sentinel) == 1
        assert bytes(sentinel) == saved

        if not floating:
            continue

        query = api(prefix + "workspace_count_get", ct.c_int, ct.c_uint32, ct.c_uint32, ct.POINTER(ct.c_size_t))
        solve = api(prefix + "solve", ct.c_int, ct.POINTER(View), ct.POINTER(View), ct.POINTER(View),
                    ct.POINTER(scalar), ct.c_size_t)
        inverse = api(prefix + "invert", ct.c_int, ct.POINTER(View), ct.POINTER(View), ct.POINTER(scalar), ct.c_size_t)
        determinant = api(prefix + "determinant_get", ct.c_int, ct.POINTER(View), ct.POINTER(scalar), ct.POINTER(scalar), ct.c_size_t)
        for dimension in (1, 2, 5, 9, 17):
            values = nd_rng.normal(size=(dimension, dimension)) + np.eye(dimension) * (dimension + 1)
            values = np.roll(values, 1, axis=0)
            a_storage, a_mutable, a = pack_nd(values)
            a_values = a_storage[:, :dimension].copy()
            rhs_values = nd_rng.normal(size=(dimension, 3))
            rhs_storage, rhs_mutable, rhs = pack_nd(rhs_values)
            rhs_values = rhs_storage[:, :3].copy()
            count = ct.c_size_t()
            assert query(dimension, 3, count) == 0
            assert count.value == dimension * (dimension + 3)
            work = (scalar * max(count.value, dimension * dimension * 2))()
            assert solve(a, rhs, rhs_mutable, work, count.value - 1) == 7
            close(rhs_storage[:, :3], rhs_values, 0)
            assert solve(a, rhs, rhs_mutable, work, count.value) == 0
            close(rhs_storage[:, :3], np.linalg.solve(a_values, rhs_values), tolerance)
            close(rhs_storage[:, 3:], 7, 0)
            result = scalar()
            assert determinant(a, result, work, dimension * dimension) == 0
            close(result.value, np.linalg.det(a_values), tolerance)
            assert inverse(a, a_mutable, work, dimension * dimension * 2) == 0
            close(a_storage[:, :dimension], np.linalg.inv(a_values), tolerance)
            close(a_storage[:, :dimension] @ a_values, np.eye(dimension), tolerance * 4)
            close(a_storage[:, dimension:], 7, 0)

        for values in (np.zeros((5, 5)), np.full((5, 5), np.nan), np.full((5, 5), np.inf)):
            a_storage, _, a = pack_nd(values)
            out_storage, output, _ = pack_nd(np.full((5, 5), 7))
            work = (scalar * 50)()
            assert inverse(a, output, work, 50) == (9 if np.isfinite(values).all() else 2)
            close(out_storage, 7, 0)
            result = scalar(7)
            status = determinant(a, result, work, 50)
            assert status == (0 if np.isfinite(values).all() else 2)
            close(result.value, 0 if status == 0 else 7, 0)

        small, large = (1e-20, 1e20) if scalar is ct.c_float else (1e-200, 1e200)
        values = np.diag(np.asarray([small, small, large, large], dtype=dtype))
        storage, _, const = pack_nd(values)
        work = (scalar * 16)()
        result = scalar()
        assert determinant(const, result, work, 16) == 0
        close(result.value, np.linalg.det(values), tolerance)
        count = ct.c_size_t(123)
        assert query(0, 0, count) == 1 and count.value == 123
        assert query(0xFFFFFFFF, 0xFFFFFFFF, count) == 1 and count.value == 123

    mp.mp.dps = 70
    for suffix, scalar in scalar_types[1:3]:
        ending = "" if suffix == "f" else suffix
        tolerance = 2e-3 if scalar is ct.c_float else 2e-8
        quadrature_tolerance = 2e-5 if scalar is ct.c_float else 2e-10
        algebra_tolerance = 5e-5 if scalar is ct.c_float else 2e-11
        rotation_tolerance = 5e-6 if scalar is ct.c_float else 2e-12
        dtype = np.float32 if scalar is ct.c_float else np.float64
        tiny = float(np.nextafter(dtype(0), dtype(1)))
        largest = float(np.finfo(dtype).max)
        midpoint = api("blaze_math_reference_bridge_midpoint" + ending, scalar, scalar, scalar)
        for left, right in [(tiny, tiny * 3), (-tiny, tiny * 3), (largest, largest),
                            (-largest, largest), (largest, -largest / 2), (0, tiny * 2)]:
            expected = scalar(float((mp.mpf(left) + mp.mpf(right)) / 2)).value
            close(midpoint(left, right), expected, 0)
        callback_type = ct.CFUNCTYPE(scalar, scalar, ct.c_void_p)

        class Result(ct.Structure):
            _fields_ = [("value", scalar), ("absolute_error", scalar), ("evaluations", ct.c_uint32), ("iterations", ct.c_uint32)]

        class Interval(ct.Structure):
            _fields_ = [(name, scalar) for name in ("left", "right", "value", "error")]

        derivative = api("blaze_calculus_differentiate" + ending, ct.c_int, callback_type, ct.c_void_p, scalar, scalar, ct.c_uint32,
                         scalar, scalar, ct.c_uint32, ct.POINTER(Result))
        quadrature = api("blaze_calculus_integrate" + ending, ct.c_int, callback_type, ct.c_void_p, scalar, scalar,
                         scalar, scalar, ct.c_uint32, ct.POINTER(Result), ct.POINTER(Interval), ct.c_uint32)
        root = api("blaze_calculus_root_find" + ending, ct.c_int, callback_type, ct.c_void_p, scalar, scalar,
                   scalar, scalar, ct.c_uint32, ct.POINTER(Result))
        workspace = (Interval * 2048)()
        cases = [
            (lambda x: x**7 - 3*x + 1, lambda x: x**7 - 3*x + 1, -1, 2),
            (np.sin, mp.sin, 0, np.pi),
            (np.exp, mp.exp, -2, 2),
            (lambda x: np.exp(-x*x), lambda x: mp.exp(-x*x), -4, 4),
            (lambda x: 1/(1 + 400*x*x), lambda x: 1/(1 + 400*x*x), -1, 1),
            (lambda x: abs(x - 0.12345), lambda x: abs(x - mp.mpf("0.12345")), -1, 1),
            (lambda x: np.sqrt(x), mp.sqrt, 0, 1),
            (lambda x: np.sin(40*x), lambda x: mp.sin(40*x), 0, 2),
        ]
        for function, high_precision, left, right in cases:
            counter = [0]

            def sample(x, context):
                counter[0] += 1
                return float(function(x))

            callback = callback_type(sample)
            result = Result()
            status = quadrature(callback, None, left, right, quadrature_tolerance, quadrature_tolerance, 60000, result, workspace, len(workspace))
            assert status == 0, (suffix, function, status, result.value, result.absolute_error)
            expected = integrate.quad(function, left, right, epsabs=1e-11, epsrel=1e-11, limit=500)[0]
            close(result.value, expected, quadrature_tolerance * 3)
            assert result.evaluations == counter[0] <= 60000
            assert 0 <= result.absolute_error <= max(quadrature_tolerance, quadrature_tolerance * abs(result.value))
            for index in range(1, result.iterations + 1):
                assert workspace[(index - 1) // 2].error >= workspace[index].error
            # Smooth cases also have a separate high-precision reference.
            if function is not cases[5][0]:
                precise = float(mp.quad(high_precision, [left, (left + right) / 2, right]))
                close(result.value, precise, quadrature_tolerance * 3)
            counter[0] = 0
            status = quadrature(callback, None, right, left, quadrature_tolerance, quadrature_tolerance, 60000, result, workspace, len(workspace))
            assert status == 0
            close(result.value, -expected, quadrature_tolerance * 3)

        for function, precise in [(np.sin, mp.sin), (np.exp, mp.exp), (lambda x: x**5, lambda x: x**5)]:
            callback = callback_type(lambda x, context: float(function(x)))
            for point in (-1.0, 0.25, 1.0):
                for order in (1, 2):
                    result = Result()
                    status = derivative(callback, None, point, 0.25, order, tolerance, tolerance, 64, result)
                    assert status == 0, (suffix, point, order, status, result.value, result.absolute_error)
                    close(result.value, float(mp.diff(precise, mp.mpf(point), order)), tolerance * 3)
        for function, left, right in [(lambda x: x*x - 2, 0, 2), (lambda x: np.cos(x) - x, 0, 1), (lambda x: x**3 - 5, 0, 3)]:
            callback = callback_type(lambda x, context: float(function(x)))
            result = Result()
            assert root(callback, None, left, right, tolerance, tolerance, 256, result) == 0
            close(result.value, optimize.brentq(function, left, right), tolerance * 3)

        callback = callback_type(lambda x, context: np.exp(x))
        result = Result()
        for budget in (0, 1, 14):
            assert quadrature(callback, None, 0, 1, tolerance, tolerance, budget, result, workspace, len(workspace)) == 3
            assert result.evaluations == 0
        assert quadrature(callback, None, 1, 1, tolerance, tolerance, 0, result, workspace, len(workspace)) == 0
        assert result.evaluations == 0 and result.value == 0 and result.absolute_error == 0
        constant_callback = callback_type(lambda x, context: 1)
        assert quadrature(constant_callback, None, tiny, tiny * 3, tiny, 0, 15, result, workspace, len(workspace)) == 0
        close(result.value, tiny * 2, 0)
        assert quadrature(callback, None, 0, 1, -1, tolerance, 100, result, workspace, len(workspace)) == 1
        assert quadrature(callback, None, 0, 1, tolerance, tolerance, 100, result, workspace, 0) == 1
        impossible = scalar(1e-30 if scalar is ct.c_float else 1e-300).value
        assert quadrature(callback, None, 0, 1, impossible, 0, 15, result, workspace, 1) == 3
        assert result.evaluations == 15
        assert derivative(callback, None, 1, 0.1, 1, tolerance, tolerance, 1, result) == 3
        assert derivative(callback, None, 1, 0.1, 3, tolerance, tolerance, 64, result) == 1
        assert derivative(callback, None, 1, impossible, 1, tolerance, tolerance, 64, result) == 4
        offset_callback = callback_type(lambda x, context: 1e20 + x)
        assert derivative(offset_callback, None, 1, 0.25, 1, tolerance, tolerance, 64, result) == 4
        assert root(callback, None, 0, 1, tolerance, tolerance, 100, result) == 5
        for bad in (float("nan"), float("inf")):
            callback = callback_type(lambda x, context: bad)
            assert quadrature(callback, None, 0, 1, tolerance, tolerance, 100, result, workspace, len(workspace)) == 2
            assert derivative(callback, None, 1, 0.1, 1, tolerance, tolerance, 100, result) == 2
            assert root(callback, None, 0, 1, tolerance, tolerance, 100, result) == 2

        evaluate = api("blaze_polynomial_evaluate" + ending, scalar, ct.POINTER(scalar), ct.c_uint32, scalar)
        differentiate = api("blaze_polynomial_derivative_get" + ending, None, ct.POINTER(scalar), ct.c_uint32, ct.POINTER(scalar))
        antiderivative = api("blaze_polynomial_antiderivative_get" + ending, None, ct.POINTER(scalar), ct.c_uint32, scalar, ct.POINTER(scalar))
        polynomial_integral = api("blaze_polynomial_integral_between" + ending, scalar, ct.POINTER(scalar), ct.c_uint32, scalar, scalar)
        for degree in range(1, 13):
            values = np.asarray(rng.normal(size=degree + 1), dtype=np.float32 if scalar is ct.c_float else np.float64)
            coefficients = (scalar * (degree + 2))(*values)
            point = scalar(0.3).value
            close(evaluate(coefficients, degree + 1, point), np.polynomial.polynomial.polyval(point, values), algebra_tolerance)
            expected = np.polynomial.polynomial.polyint(values)
            close(polynomial_integral(coefficients, degree + 1, -0.7, 1.3),
                  np.polynomial.polynomial.polyval(scalar(1.3).value, expected) - np.polynomial.polynomial.polyval(scalar(-0.7).value, expected), algebra_tolerance * 3)
            antiderivative(coefficients, degree + 1, 0, coefficients)
            close(list(coefficients), expected, algebra_tolerance)
            differentiate(coefficients, degree + 2, coefficients)
            close(list(coefficients)[:degree + 1], values, algebra_tolerance)

        class Quaternion(ct.Structure):
            _fields_ = [(name, scalar) for name in "xyzw"]

        class Vector3(ct.Structure):
            _fields_ = [(name, scalar) for name in "xyz"]

        prefix = f"blaze_math_reference_bridge_quaternion{suffix}_"
        axis_angle = api(prefix + "axis_angle_make", ct.c_ubyte, ct.POINTER(Vector3), scalar, ct.POINTER(Quaternion))
        multiply = api(prefix + "multiply", None, ct.POINTER(Quaternion), ct.POINTER(Quaternion), ct.POINTER(Quaternion))
        rotate = api(prefix + "vector_apply", None, ct.POINTER(Quaternion), ct.POINTER(Vector3), ct.POINTER(Vector3))
        for _ in range(100):
            axis = rng.normal(size=3)
            angle = scalar(rng.uniform(-3, 3)).value
            axis_value = Vector3(*axis)
            axis = np.array([axis_value.x, axis_value.y, axis_value.z])
            quaternion = Quaternion()
            assert axis_angle(axis_value, angle, quaternion)
            reference = Rotation.from_rotvec(axis / np.linalg.norm(axis) * angle)
            close([getattr(quaternion, x) for x in "xyzw"], reference.as_quat(), rotation_tolerance)
            vector = Vector3(*rng.normal(size=3))
            initial = np.array([vector.x, vector.y, vector.z])
            rotate(quaternion, vector, vector)
            close([vector.x, vector.y, vector.z], reference.apply(initial), rotation_tolerance)
            multiply(quaternion, quaternion, quaternion)
            close([getattr(quaternion, x) for x in "xyzw"], (reference * reference).as_quat(), rotation_tolerance)

    print(f"Blaze reference checks passed: {checks}; NumPy {np.__version__}, mpmath {mp.__version__}.")


if __name__ == "__main__":
    main()
