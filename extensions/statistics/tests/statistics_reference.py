#!/usr/bin/env python3
"""Check real Blaze descriptive/streaming statistics against NumPy and SciPy."""
import argparse
import ctypes as ct
import math
from pathlib import Path
import numpy as np
from scipy import stats


def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('library',type=Path);args=p.parse_args()
    lib=ct.CDLL(str(args.library.resolve()));rng=np.random.default_rng(20261215);checks=0
    double_pointer=ct.POINTER(ct.c_double)
    class Snapshot(ct.Structure):
        _fields_=[('count',ct.c_uint64),('maximum_order',ct.c_uint32),('mean',ct.c_double),('minimum',ct.c_double),
                  ('maximum',ct.c_double),('second',ct.c_double),('third',ct.c_double),('fourth',ct.c_double)]
    def bind(name,restype,*arguments):
        f=getattr(lib,'blaze_statistics_'+name);f.restype=restype;f.argtypes=arguments;return f
    create=bind('moments_create',ct.c_void_p,ct.c_uint32)
    destroy=bind('moments_destroy',None,ct.c_void_p)
    reset=bind('moments_reset',None,ct.c_void_p)
    add=bind('moments_add',ct.c_int,ct.c_void_p,ct.c_double)
    merge=bind('moments_merge',ct.c_int,ct.c_void_p,ct.c_void_p)
    get=bind('moments_state_get',None,ct.c_void_p,ct.POINTER(Snapshot))
    mean_get=bind('moments_mean_get',ct.c_int,ct.c_void_p,double_pointer)
    variance=bind('moments_variance_get',ct.c_int,ct.c_void_p,ct.c_uint64,double_pointer)
    deviation=bind('moments_standard_deviation_get',ct.c_int,ct.c_void_p,ct.c_uint64,double_pointer)
    skew=bind('moments_skewness_get',ct.c_int,ct.c_void_p,ct.c_ubyte,double_pointer)
    kurt=bind('moments_kurtosis_get',ct.c_int,ct.c_void_p,ct.c_ubyte,ct.c_ubyte,double_pointer)
    def close(actual,expected,rtol=2e-11,atol=2e-12):
        nonlocal checks
        np.testing.assert_allclose(actual,expected,rtol=rtol,atol=atol);checks+=1
    def snapshot(model):
        out=Snapshot();get(model,ct.byref(out));return out
    for n in [1,2,5,20,127,1000]:
        for run in range(10):
            data=rng.normal(size=n)
            if run==0:data.fill(7)
            a=create(4);b=create(4);c=create(4)
            try:
                for i,x in enumerate(data):
                    assert add(a,float(x))==0
                    assert add(b if i<n//2 else c,float(x))==0
                assert merge(b,c)==0
                sa,sb=snapshot(a),snapshot(b)
                centered=data-data.mean()
                for state in [sa,sb]:
                    assert state.count==n and state.maximum_order==4
                    close(state.mean,data.mean())
                    close(state.minimum,data.min());close(state.maximum,data.max())
                    close([state.second,state.third,state.fourth],[np.sum(centered**k) for k in [2,3,4]],atol=1e-10)
                value=ct.c_double(-77)
                assert mean_get(a,ct.byref(value))==0;close(value.value,data.mean())
                for ddof in [0,1]:
                    if n<=ddof:
                        value.value=-77;assert variance(a,ddof,ct.byref(value))==1 and value.value==-77
                    else:
                        assert variance(a,ddof,ct.byref(value))==0;close(value.value,np.var(data,ddof=ddof))
                        assert deviation(a,ddof,ct.byref(value))==0;close(value.value,np.std(data,ddof=ddof))
                if n>1 and np.var(data)>0:
                    for corrected in [False,True]:
                        if not corrected or n>=3:
                            assert skew(a,corrected,ct.byref(value))==0
                            close(value.value,stats.skew(data,bias=not corrected),atol=1e-10)
                        if not corrected or n>=4:
                            for excess in [False,True]:
                                assert kurt(a,corrected,excess,ct.byref(value))==0
                                close(value.value,stats.kurtosis(data,bias=not corrected,fisher=excess),atol=1e-10)
                assert add(a,np.nan)==2 and snapshot(a).count==n
                assert add(a,np.inf)==2 and snapshot(a).count==n
                reset(a);assert snapshot(a).count==0 and snapshot(a).maximum_order==4
                checks+=6
            finally:
                for model in [a,b,c]:destroy(model)
    # Constant self-merges exercise exact uint64 counts and overflow without huge input.
    a=create(1);b=create(2)
    try:
        assert add(a,3)==0
        for _ in range(63):assert merge(a,a)==0
        assert snapshot(a).count==2**63
        assert merge(a,a)==3 and snapshot(a).count==2**63
        assert add(a,3)==0 and snapshot(a).count==2**63+1
        assert merge(a,b)==1
        reset(a);assert add(a,np.finfo(float).max)==0
        assert add(a,-np.finfo(float).max)==0
        value=ct.c_double();assert mean_get(a,ct.byref(value))==0 and value.value==0
        assert add(b,1e100)==0 and add(b,-1e100)==0
        assert variance(b,0,ct.byref(value))==0;close(value.value,1e200)
        checks+=10
    finally:destroy(a);destroy(b)
    a=create(4)
    try:
        assert add(a,1e100)==0
        assert add(a,-1e100)==2 and snapshot(a).count==1
        value=ct.c_double(-77)
        assert skew(a,False,ct.byref(value))==1 and value.value==-77
        checks+=2
    finally:destroy(a)

    for suffix,dtype,scalar in [('f32',np.float32,ct.c_float),('f64',np.float64,ct.c_double)]:
        scalars=ct.POINTER(scalar)
        class Matrix(ct.Structure):
            _fields_=[('elements',scalars),('rows',ct.c_uint32),('columns',ct.c_uint32),('row_stride',ct.c_size_t),('capacity',ct.c_size_t)]
        class Output(ct.Structure):
            _fields_=[('elements',double_pointer),('rows',ct.c_uint32),('columns',ct.c_uint32),('row_stride',ct.c_size_t),('capacity',ct.c_size_t)]
        mean=bind('mean'+suffix,ct.c_int,scalars,ct.c_size_t,double_pointer)
        quantile=bind('quantiles'+suffix,ct.c_int,scalars,ct.c_size_t,double_pointer,ct.c_size_t,double_pointer,ct.c_size_t,double_pointer,ct.c_size_t)
        median=bind('median'+suffix,ct.c_int,scalars,ct.c_size_t,double_pointer,double_pointer,ct.c_size_t)
        mode=bind('mode'+suffix,ct.c_int,scalars,ct.c_size_t,double_pointer,ct.POINTER(ct.c_uint64),double_pointer,ct.c_size_t)
        covariance=bind('covariance'+suffix,ct.c_int,ct.POINTER(Matrix),ct.c_uint64,ct.c_ubyte,ct.POINTER(Output),double_pointer,ct.c_size_t,double_pointer,ct.c_size_t)
        def ptr(data):return data.ctypes.data_as(double_pointer)
        for n in [1,2,5,20,127,1000]:
            for run in range(8):
                data=rng.integers(-10,10,size=n).astype(dtype) if run==0 else rng.normal(size=n).astype(dtype)
                data_pointer=data.ctypes.data_as(scalars)
                out=ct.c_double(-77);frequency=ct.c_uint64()
                work=np.empty(n,dtype=np.float64)
                assert mean(data_pointer,n,ct.byref(out))==0;close(out.value,np.mean(data,dtype=np.float64))
                qs=np.array([0,0.01,0.25,0.5,0.9,1],dtype=np.float64);values=np.full(qs.size,-77,dtype=np.float64)
                assert quantile(data_pointer,n,ptr(qs),qs.size,ptr(values),qs.size,ptr(work),n)==0
                close(values,np.quantile(data.astype(np.float64),qs,method='linear'))
                assert median(data_pointer,n,ct.byref(out),ptr(work),n)==0;close(out.value,np.median(data.astype(np.float64)))
                assert mode(data_pointer,n,ct.byref(out),ct.byref(frequency),ptr(work),n)==0
                reference=stats.mode(data,keepdims=False)
                assert out.value==reference.mode and frequency.value==reference.count
                values[:]=-77
                assert quantile(data_pointer,n,ptr(qs),qs.size,ptr(values),qs.size,ptr(work),n-1)==7
                assert np.all(values==-77)
                checks+=3
        for n,d in [(2,1),(3,2),(20,5),(100,12)]:
            for _ in range(8):
                data=np.full((n,d+2),np.nan,dtype=dtype);data[:,:d]=rng.normal(size=(n,d))
                view=Matrix(data.ctypes.data_as(scalars),n,d,d+2,data.size)
                output=np.full((d,d+1),np.nan,dtype=np.float64)
                out=Output(ptr(output),d,d,d+1,output.size)
                means=np.empty(d,dtype=np.float64);work=np.empty(d*(d+1)//2+2*d,dtype=np.float64)
                for ddof in [0,1]:
                    assert covariance(view,ddof,False,out,ptr(means),d,ptr(work),work.size)==0
                    close(output[:,:d],np.atleast_2d(np.cov(data[:,:d].astype(np.float64),rowvar=False,ddof=ddof)))
                    close(means,np.mean(data[:,:d],axis=0,dtype=np.float64))
                    assert np.isnan(output[:,d:]).all()
                    assert covariance(view,ddof,True,out,ptr(means),d,ptr(work),work.size)==0
                    close(output[:,:d],np.atleast_2d(np.corrcoef(data[:,:d].astype(np.float64),rowvar=False)))
                    checks+=1
                data[0,0]=np.nan;output[:,:d]=-77;means[:]=-77
                assert covariance(view,0,False,out,ptr(means),d,ptr(work),work.size)==2
                assert np.all(output[:,:d]==-77) and np.all(means==-77)
                checks+=2
        # Invalid probabilities/observations and constant correlations reject before final writes.
        data=np.array([1,2,3,4],dtype=dtype);work=np.empty(4,dtype=np.float64)
        q=np.array([0.5,1.1],dtype=np.float64);result=np.full(2,-77,dtype=np.float64)
        assert quantile(data.ctypes.data_as(scalars),4,ptr(q),2,ptr(result),2,ptr(work),4)==1
        assert np.all(result==-77)
        q[1]=0.9;data[0]=np.nan
        assert quantile(data.ctypes.data_as(scalars),4,ptr(q),2,ptr(result),2,ptr(work),4)==2
        assert np.all(result==-77)
        frequency=ct.c_uint64(99);value=ct.c_double(-77)
        assert mode(data.ctypes.data_as(scalars),4,ct.byref(value),ct.byref(frequency),ptr(work),4)==2
        assert value.value==-77 and frequency.value==99
        assert mean(data.ctypes.data_as(scalars),0,ct.byref(value))==1 and value.value==-77
        data=np.array([[1,2],[1,3],[1,4]],dtype=dtype)
        view=Matrix(data.ctypes.data_as(scalars),3,2,2,6)
        result=np.full((2,2),-77,dtype=np.float64);means=np.full(2,-77,dtype=np.float64);work=np.empty(7,dtype=np.float64)
        out=Output(ptr(result),2,2,2,4)
        assert covariance(view,0,True,out,ptr(means),2,ptr(work),7)==1
        assert np.all(result==-77) and np.all(means==-77)
        assert covariance(view,3,False,out,ptr(means),2,ptr(work),7)==1
        assert np.all(result==-77) and np.all(means==-77)
        checks+=10
        # Convex interpolation handles finite endpoints with an overflowing difference.
        maximum=np.finfo(dtype).max
        data=np.array([-maximum,maximum],dtype=dtype);work=np.empty(2,dtype=np.float64);out=ct.c_double(-77)
        assert median(data.ctypes.data_as(scalars),2,ct.byref(out),ptr(work),2)==0 and out.value==0
        checks+=1
    estimate=lib.blaze_probability_sample_count_estimate;estimate.restype=ct.c_void_p
    estimate.argtypes=(ct.c_double,ct.c_double,ct.POINTER(ct.c_uint64))
    for epsilon in (1.0,0.1,0.01,0.005):
        for delta in (0.5,0.05,0.01,1e-12):
            samples=ct.c_uint64();estimate(epsilon,delta,ct.byref(samples))
            assert samples.value==math.ceil(math.log(2.0/delta)/(2*epsilon*epsilon));checks+=1
    print(f'Statistics differential/property checks passed: {checks}; NumPy {np.__version__}')


if __name__=='__main__':main()
