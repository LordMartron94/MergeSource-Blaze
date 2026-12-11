#!/usr/bin/env python3
"""Compare Blaze CSR products and iterative solves with NumPy and SciPy."""
import argparse
import ctypes as ct
from pathlib import Path
import numpy as np
from scipy import sparse
from scipy.sparse import linalg as spla


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('library',type=Path)
    args=parser.parse_args()
    lib=ct.CDLL(str(args.library.resolve()))
    rng=np.random.default_rng(20261214)
    checks=0
    class Result(ct.Structure):
        _fields_=[('iterations',ct.c_uint32),('residual_norm',ct.c_double)]
    for suffix,dtype,scalar in [('f32',np.float32,ct.c_float),('f64',np.float64,ct.c_double)]:
        scalars=ct.POINTER(scalar);indices=ct.POINTER(ct.c_uint32);offsets=ct.POINTER(ct.c_size_t)
        class Csr(ct.Structure):
            _fields_=[('elements',scalars),('column_indices',indices),('row_offsets',offsets),('rows',ct.c_uint32),
                      ('columns',ct.c_uint32),('entries',ct.c_size_t),('row_offset_capacity',ct.c_size_t),('entry_capacity',ct.c_size_t)]
        class Matrix(ct.Structure):
            _fields_=[('elements',scalars),('rows',ct.c_uint32),('columns',ct.c_uint32),('row_stride',ct.c_size_t),('capacity',ct.c_size_t)]
        cp=ct.POINTER(Csr);mp=ct.POINTER(Matrix)
        def api(name,*arguments):
            f=getattr(lib,'blaze_sparse_csr_'+name+suffix);f.argtypes=arguments;f.restype=ct.c_int;return f
        validate=api('validate',cp)
        multiply=api('multiply',cp,ct.c_ubyte,mp,mp)
        size_get=api('product_size_get',cp,cp,indices,ct.c_size_t,offsets)
        product=api('product',cp,cp,cp,scalars,ct.c_size_t,indices,ct.c_size_t)
        solve=api('solve',cp,ct.c_int,scalars,ct.c_size_t,scalar,scalar,ct.c_uint32,scalars,ct.c_size_t,scalars,ct.c_size_t,ct.POINTER(Result))
        eps=np.finfo(dtype).eps
        tol=100*eps
        def ptr(data):return data.ctypes.data_as(scalars)
        def csr(data):
            a=sparse.csr_matrix(data,dtype=dtype);a.sort_indices()
            v=a.data.copy();c=a.indices.astype(np.uint32);r=a.indptr.astype(np.uintp)
            view=Csr(ptr(v),c.ctypes.data_as(indices),r.ctypes.data_as(offsets),*a.shape,a.nnz,r.size,v.size)
            return a,view,(v,c,r)
        def pack(data):
            data=np.asarray(data,dtype=dtype);m,n=data.shape
            array=np.full((m,n+2),np.nan,dtype=dtype);array[:,:n]=data
            return array,Matrix(ptr(array),m,n,n+2,array.size)
        def close(actual,expected,multiplier=1):
            nonlocal checks
            scale=max(1,float(np.max(np.abs(expected))))
            np.testing.assert_allclose(actual,expected,rtol=tol*multiplier,atol=tol*multiplier*scale);checks+=1
        for m,k,n in [(1,1,1),(3,7,5),(12,4,9),(20,30,15)]:
            for run in range(10):
                av=rng.normal(size=(m,k)).astype(dtype);av[rng.random((m,k))<0.7]=0
                bv=rng.normal(size=(k,n)).astype(dtype);bv[rng.random((k,n))<0.7]=0
                if run==0:av.fill(0)
                a,left,keep_a=csr(av);b,right,keep_b=csr(bv)
                assert validate(left)==0 and validate(right)==0
                for transpose in [False,True]:
                    operand=a.T if transpose else a
                    rhs=rng.normal(size=(operand.shape[1],3)).astype(dtype)
                    rhs_array,rhs_view=pack(rhs)
                    output,out=pack(np.full((operand.shape[0],3),-77))
                    assert multiply(left,transpose,rhs_view,out)==0
                    close(output[:,:3],operand@rhs,multiplier=k)
                    assert np.isnan(output[:,3:]).all()
                    checks+=1
                markers=np.empty(n,dtype=np.uint32);count=ct.c_size_t()
                assert size_get(left,right,markers.ctypes.data_as(indices),n,ct.byref(count))==0
                structural_a=a.copy();structural_a.data[:]=1
                structural_b=b.copy();structural_b.data[:]=1
                required=(structural_a@structural_b).nnz
                assert count.value==required
                values=np.full(required,-77,dtype=dtype)
                cols=np.full(required,999,dtype=np.uint32)
                rows=np.full(m+1,999,dtype=np.uintp)
                out=Csr(ptr(values),cols.ctypes.data_as(indices),rows.ctypes.data_as(offsets),m,n,0,m+1,required)
                scratch=np.empty(n,dtype=dtype);index_work=np.empty(2*n,dtype=np.uint32)
                assert product(left,right,out,ptr(scratch),n,index_work.ctypes.data_as(indices),2*n)==0
                assert out.entries==required and rows[0]==0 and rows[-1]==required
                actual=sparse.csr_matrix((values,cols,rows),shape=(m,n))
                close(actual.toarray(),(a@b).toarray(),multiplier=k)
                assert actual.has_canonical_format
                checks+=3
                if required:
                    values[:]=-77;rows[:]=999;out.entry_capacity=required-1
                    assert product(left,right,out,ptr(scratch),n,index_work.ctypes.data_as(indices),2*n)==7
                    assert np.all(values==-77) and np.all(rows==999)
                    checks+=1
        # Exact cancellation remains one stored structural entry.
        _,left,keep_left=csr([[1,1]])
        _,right,keep_right=csr([[1],[-1]])
        count=ct.c_size_t();index_work=np.empty(2,dtype=np.uint32)
        assert size_get(left,right,index_work.ctypes.data_as(indices),1,ct.byref(count))==0
        assert count.value==1
        values=np.full(1,-77,dtype=dtype);cols=np.full(1,99,dtype=np.uint32);rows=np.full(2,99,dtype=np.uintp)
        out=Csr(ptr(values),cols.ctypes.data_as(indices),rows.ctypes.data_as(offsets),1,1,0,2,1)
        scratch=np.empty(1,dtype=dtype)
        assert product(left,right,out,ptr(scratch),1,index_work.ctypes.data_as(indices),2)==0
        assert out.entries==1 and values[0]==0 and cols[0]==0 and np.array_equal(rows,[0,1])
        checks+=3
        for method in [0,1]:
            for n in [1,2,7,30,80]:
                for run in range(8):
                    if method==0:
                        dense=np.diag(rng.uniform(3,5,size=n))
                        if n>1:dense+=np.diag(np.full(n-1,-1),1)+np.diag(np.full(n-1,-1),-1)
                    else:
                        dense=rng.normal(size=(n,n));dense[rng.random((n,n))<0.85]=0
                        dense[np.diag_indices(n)]=np.abs(dense).sum(axis=1)+2
                    a,view,keep=csr(dense)
                    rhs=rng.normal(size=n).astype(dtype)
                    solution=rng.normal(size=n).astype(dtype)
                    scratch=np.empty((4 if method==0 else 7)*n,dtype=dtype)
                    result=Result();rtol=5e-5 if dtype==np.float32 else 1e-11
                    code=solve(view,method,ptr(rhs),n,rtol,rtol,1000,ptr(solution),n,ptr(scratch),scratch.size,ct.byref(result))
                    assert code==0,(suffix,method,n,run,code,result.iterations,result.residual_norm)
                    residual=float(np.linalg.norm(rhs.astype(np.float64)-a.astype(np.float64)@solution.astype(np.float64)))
                    assert residual<=max(rtol,rtol*float(np.linalg.norm(rhs)))*1.1
                    assert abs(residual-result.residual_norm)<tol*max(1,float(np.linalg.norm(rhs)))
                    reference,info=(spla.cg if method==0 else spla.bicgstab)(a,rhs,rtol=rtol,atol=rtol,maxiter=1000)
                    assert info==0
                    # Iterative approximations differ within the requested residual budget;
                    # machine-epsilon equality would impose an unrelated stricter contract.
                    np.testing.assert_allclose(solution,reference,rtol=rtol*20,atol=rtol*20)
                    np.testing.assert_allclose(a@solution,rhs,rtol=rtol*20,atol=rtol*20)
                    checks+=2
                    checks+=3
        a,view,keep=csr(np.eye(3,dtype=dtype))
        rhs=np.array([1,2,3],dtype=dtype);x=np.zeros(3,dtype=dtype);scratch=np.empty(21,dtype=dtype);result=Result()
        assert solve(view,0,ptr(rhs),3,tol,0,0,ptr(x),3,ptr(scratch),12,ct.byref(result))==3
        assert np.all(x==0) and result.iterations==0
        assert solve(view,0,ptr(rhs),3,tol,0,1,ptr(x),3,ptr(scratch),12,ct.byref(result))==0
        close(x,rhs)
        assert solve(view,1,ptr(rhs),3,tol,0,0,ptr(x),3,ptr(scratch),21,ct.byref(result))==0
        assert result.iterations==0
        before=x.copy();result.iterations=99
        assert solve(view,0,ptr(rhs),3,tol,0,1,ptr(x),3,ptr(scratch),11,ct.byref(result))==7
        assert np.array_equal(before,x) and result.iterations==99
        a,negative,keep_negative=csr(-np.eye(3,dtype=dtype));x[:]=0
        assert solve(negative,0,ptr(rhs),3,tol,0,10,ptr(x),3,ptr(scratch),12,ct.byref(result))==10
        assert np.all(x==0)
        a,zero,keep_zero=csr(np.zeros((3,3),dtype=dtype))
        assert validate(zero)==0
        assert solve(zero,1,ptr(rhs),3,tol,0,10,ptr(x),3,ptr(scratch),21,ct.byref(result))==4
        # A nonconverged budget returns the last verified complete iterate.
        a,diagonal,keep_diagonal=csr(np.diag(np.array([1,2,3],dtype=dtype)))
        x[:]=0
        assert solve(diagonal,0,ptr(rhs),3,tol,0,1,ptr(x),3,ptr(scratch),12,ct.byref(result))==3
        assert result.iterations==1
        actual_residual=float(np.linalg.norm(rhs-a@x))
        assert abs(actual_residual-result.residual_norm)<tol*10
        # All scratch/right/solution spans must be disjoint.
        before=x.copy()
        assert solve(diagonal,0,ptr(rhs),3,tol,0,10,ptr(x),3,ptr(x),12,ct.byref(result))==8
        assert np.array_equal(x,before)
        checks+=4
        x[:]=0
        # No entries permits null value/index pointers.
        zero.elements=scalars();zero.column_indices=indices()
        assert validate(zero)==0
        rhs[:]=0
        assert solve(zero,0,ptr(rhs),3,tol,0,0,ptr(x),3,ptr(scratch),12,ct.byref(result))==0
        # Duplicated/out-of-range columns and malformed offsets are rejected.
        a,bad,keep_bad=csr([[1,2],[0,3]])
        keep_bad[1][1]=0
        assert validate(bad)==1
        keep_bad[1][1]=2
        assert validate(bad)==1
        keep_bad[1][1]=1;keep_bad[2][1]=4
        assert validate(bad)==1
        keep_bad[2][1]=2;keep_bad[0][0]=np.nan
        assert validate(bad)==2
        checks+=14
    print(f'Sparse differential/property checks passed: {checks}; NumPy {np.__version__}')


if __name__=='__main__':main()
