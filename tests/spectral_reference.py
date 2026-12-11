#!/usr/bin/env python3
"""Differential and invariant checks for Blaze's actual native spectral kernels."""
import argparse
import ctypes as ct
from pathlib import Path
import numpy as np
from scipy import linalg


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('library', type=Path)
    args = parser.parse_args()
    lib = ct.CDLL(str(args.library.resolve()))
    rng = np.random.default_rng(20261213)
    checks = 0

    class Result(ct.Structure):
        _fields_ = [('sweeps', ct.c_uint32), ('residual', ct.c_double)]

    for suffix, dtype, scalar in [('f32', np.float32, ct.c_float), ('f64', np.float64, ct.c_double)]:
        class Matrix(ct.Structure):
            _fields_ = [('elements', ct.POINTER(scalar)), ('rows', ct.c_uint32), ('columns', ct.c_uint32),
                        ('row_stride', ct.c_size_t), ('capacity', ct.c_size_t)]
        pointer = ct.POINTER(scalar)
        matrix_pointer = ct.POINTER(Matrix)
        eps = np.finfo(dtype).eps
        target = 16 * eps
        accuracy = 200 * eps

        def api(name, *arguments):
            f = getattr(lib, 'blaze_matrixnd_' + name + suffix)
            f.argtypes = arguments
            f.restype = ct.c_int
            return f

        eigen = api('eigen_symmetric', matrix_pointer, scalar, scalar, ct.c_uint32, pointer, ct.c_size_t,
                    matrix_pointer, pointer, ct.c_size_t, ct.POINTER(Result))
        svd = api('svd', matrix_pointer, scalar, ct.c_uint32, matrix_pointer, pointer, ct.c_size_t,
                  matrix_pointer, pointer, ct.c_size_t, ct.POINTER(Result))
        pinv = api('pseudoinverse', matrix_pointer, scalar, scalar, ct.c_uint32, matrix_pointer, pointer, ct.c_size_t, ct.POINTER(Result))

        def pack(data, padding=1):
            data = np.asarray(data, dtype=dtype)
            rows, columns = data.shape
            array = np.full((rows, columns + padding), np.nan, dtype=dtype)
            array[:, :columns] = data
            return array, Matrix(array.ctypes.data_as(pointer), rows, columns, columns + padding, array.size)

        def ptr(data):
            return data.ctypes.data_as(pointer)

        def close(actual, expected, scale=1, multiplier=1):
            nonlocal checks
            np.testing.assert_allclose(actual, expected, atol=accuracy * scale * multiplier, rtol=accuracy * multiplier)
            checks += 1

        def check_svd(original):
            nonlocal checks
            m, n = original.shape
            k = min(m, n)
            input_data, view = pack(original)
            left, left_view = pack(np.full((m, k), -77))
            right, right_view = pack(np.full((k, n), -77))
            values = np.full(k, -77, dtype=dtype)
            work = np.empty(m*n+k*k+k, dtype=dtype)
            result = Result()
            code = svd(view, target, 150, left_view, ptr(values), k, right_view, ptr(work), work.size, ct.byref(result))
            assert code == 0, (suffix, 'svd', original, code, result.sweeps, result.residual)
            u, vt = left[:, :k], right[:, :n]
            scale = float(np.max(np.abs(original))) or 1
            close((u * (values / scale)) @ vt, original / scale, multiplier=max(m,n))
            reference = linalg.svdvals(original.astype(np.float64))
            close(values / scale, reference / scale, multiplier=max(m,n))
            close(u.T @ u, np.eye(k), multiplier=max(m,n))
            close(vt @ vt.T, np.eye(k), multiplier=max(m,n))
            assert np.all(values >= 0) and np.all(values[:-1] >= values[1:])
            assert result.residual <= target
            assert np.isnan(input_data[:, n:]).all() and np.isnan(left[:, k:]).all() and np.isnan(right[:, n:]).all()
            np.testing.assert_array_equal(input_data[:, :n], original)
            checks += 3
            return view, input_data

        for m,n in [(1,1),(1,5),(5,1),(2,2),(3,7),(9,3),(8,8),(20,9)]:
            for i in range(10):
                original = rng.normal(size=(m,n)).astype(dtype)
                if i == 0: original.fill(0)
                elif i == 1: original = np.ones((m,n), dtype=dtype)
                elif i == 2 and n > 1: original[:, -1] = original[:,0]
                view, input_data = check_svd(original)
                output, out = pack(np.full((n,m), -77))
                k = min(m,n)
                work = np.empty(m*n+k*k+2*k+k*(m+n), dtype=dtype)
                result = Result()
                cutoff = 100 * eps
                code = pinv(view, cutoff, target, 150, out, ptr(work), work.size, ct.byref(result))
                assert code == 0, (suffix,'pinv',code)
                expected = np.linalg.pinv(original.astype(np.float64), rcond=cutoff)
                close(output[:,:m], expected, scale=max(1,float(np.max(np.abs(expected)))), multiplier=max(m,n))
                inverse = output[:,:m].astype(np.float64)
                original64 = original.astype(np.float64)
                close(original64 @ inverse @ original64, original64, multiplier=max(m,n))
                close(inverse @ original64 @ inverse, inverse, scale=max(1,float(np.max(np.abs(inverse)))), multiplier=max(m,n))
                close(original64 @ inverse, (original64 @ inverse).T, multiplier=max(m,n))
                close(inverse @ original64, (inverse @ original64).T, multiplier=max(m,n))

        for n in [1,2,3,7,15]:
            for _ in range(12):
                original = rng.normal(size=(n,n)).astype(dtype)
                original = (original + original.T) * dtype(0.5)
                input_data, view = pack(original)
                vectors, out = pack(np.full((n,n), -77))
                values = np.full(n,-77,dtype=dtype)
                work = np.empty(2*n*n,dtype=dtype)
                result = Result()
                assert eigen(view, 0, target, 150, ptr(values), n, out, ptr(work), work.size, ct.byref(result)) == 0
                q = vectors[:,:n]
                close(q @ np.diag(values) @ q.T, original, multiplier=n)
                close(q.T @ q, np.eye(n), multiplier=n)
                close(values, linalg.eigvalsh(original.astype(np.float64)), multiplier=n)
                close(original @ q, q * values, multiplier=n)
                assert np.all(values[:-1] <= values[1:])
                assert result.residual <= target and np.isnan(vectors[:,n:]).all()
                checks += 2

        high, low = (1e30,1e-30) if dtype == np.float32 else (1e300,1e-300)
        check_svd(np.diag(np.array([high,1,low],dtype=dtype)))
        # A zero cutoff retains nonzero modes even if s/s_max underflows.
        original = np.diag(np.array([high,1,low],dtype=dtype))
        _, view = pack(original)
        output, out = pack(np.full((3,3),-77))
        work = np.empty(42,dtype=dtype)
        result = Result()
        assert pinv(view,0,target,0,out,ptr(work),work.size,ct.byref(result)) == 0
        close(np.diag(output[:,:3]) * np.diag(original), np.ones(3))
        # In-place final output is safe after the input copy.
        input_data, view = pack(np.array([[2,1],[1,3]],dtype=dtype))
        alias = Matrix(view.elements,2,2,view.row_stride,view.capacity)
        work = np.empty(20,dtype=dtype)
        expected = np.linalg.inv(input_data[:,:2].copy())
        assert pinv(view,target,target,50,alias,ptr(work),work.size,ct.byref(result)) == 0
        close(input_data[:,:2],expected)
        for original in [np.eye(4,dtype=dtype)*dtype(high),np.eye(4,dtype=dtype)*dtype(low)]:
            _, view = pack(original)
            output, out = pack(np.full((4,4),-77))
            work = np.empty(2*16+2*16+8,dtype=dtype)
            result=Result()
            assert pinv(view,0,target,0,out,ptr(work),work.size,ct.byref(result)) == 0
            close(output[:,:4] * dtype(high if original[0,0] == high else low),np.eye(4),multiplier=4)

        # All final output buffers must be untouched on validation/budget failure.
        original=np.array([[2,1],[1,3]],dtype=dtype)
        _,view=pack(original)
        vectors,out=pack(np.full((2,2),-77))
        values=np.full(2,-77,dtype=dtype)
        work=np.empty(10,dtype=dtype)
        result=Result()
        assert eigen(view,0,target,0,ptr(values),2,out,ptr(work),8,ct.byref(result)) == 3
        assert np.all(values == -77) and np.all(vectors[:,:2] == -77)
        assert svd(view,target,0,out,ptr(values),2,out,ptr(work),10,ct.byref(result)) == 8
        right,rv=pack(np.full((2,2),-77))
        assert svd(view,target,0,out,ptr(values),2,rv,ptr(work),10,ct.byref(result)) == 3
        assert np.all(values == -77) and np.all(vectors[:,:2] == -77) and np.all(right[:,:2] == -77)
        assert eigen(view,0,target,100,ptr(values),2,out,ptr(work),7,ct.byref(result)) == 7
        assert eigen(view,0,0,100,ptr(values),2,out,ptr(work),8,ct.byref(result)) == 1
        _,bad=pack(np.array([[high,low],[0,low]],dtype=dtype))
        assert eigen(bad,0,target,100,ptr(values),2,out,ptr(work),8,ct.byref(result)) == 1
        _,bad=pack(np.array([[np.inf,0],[0,1]],dtype=dtype))
        assert eigen(bad,0,target,100,ptr(values),2,out,ptr(work),8,ct.byref(result)) == 2
        assert np.all(values == -77) and np.all(vectors[:,:2] == -77)
        checks += 10

    print(f'Spectral differential/property checks passed: {checks}; NumPy {np.__version__}')


if __name__ == '__main__':
    main()
