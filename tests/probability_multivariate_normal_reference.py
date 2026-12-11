#!/usr/bin/env python3
"""Validate cached Blaze Gaussian factors, likelihoods, updates and samples."""
import argparse
import ctypes as C
from pathlib import Path
import numpy as np
from scipy import stats


def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('library',type=Path);p.add_argument('--bridge',type=Path,required=True);args=p.parse_args()
    lib=C.CDLL(str(args.library.resolve()));checks=0;rng=np.random.default_rng(20261224)
    class Matrix(C.Structure):_fields_=[('elements',C.POINTER(C.c_double)),('rows',C.c_uint32),('columns',C.c_uint32),('row_stride',C.c_size_t),('capacity',C.c_size_t)]
    class Descriptor(C.Structure):_fields_=[('dimension',C.c_uint32),('log_determinant',C.c_double),('parameter_scratch_count',C.c_size_t),('evaluation_scratch_count',C.c_size_t),('sampling_scratch_count',C.c_size_t)]
    pointer=C.POINTER(C.c_double)
    def data(a):return a.ctypes.data_as(pointer)
    def view(a,columns=None):return Matrix(data(a),a.shape[0],a.shape[1] if columns is None else columns,a.shape[1],a.size)
    def api(name,restype,*arguments):
        f=getattr(lib,'blaze_probability_multivariate_normal_'+name);f.restype=restype;f.argtypes=arguments;return f
    create=api('create',C.c_int,pointer,C.c_size_t,C.POINTER(Matrix),C.c_double,C.POINTER(C.c_void_p))
    setter=api('parameters_set',C.c_int,C.c_void_p,pointer,C.c_size_t,C.POINTER(Matrix),C.c_double,pointer,C.c_size_t)
    destroy=api('destroy',None,C.c_void_p);descriptor_get=api('descriptor_get',None,C.c_void_p,C.POINTER(Descriptor))
    factors=api('factor_get',C.c_int,C.c_void_p,pointer,C.c_size_t,C.POINTER(Matrix))
    logpdf=api('log_density',C.c_int,C.c_void_p,pointer,C.c_size_t,pointer,C.c_size_t,pointer)
    pdf=api('density',C.c_int,C.c_void_p,pointer,C.c_size_t,pointer,C.c_size_t,pointer)
    def close(actual,expected,rtol=3e-10,atol=3e-12):
        nonlocal checks
        np.testing.assert_allclose(actual,expected,rtol=rtol,atol=atol);checks+=1
    cases=[]
    for dimension in [1,2,3,5,8,16]:
        for trial in range(8):
            a=rng.normal(size=(dimension,dimension));cov=a@a.T+np.eye(dimension)*.1
            cases.append((rng.normal(size=dimension),cov,True))
    for dimension in [1,2,5]:
        for scale in [1e-300,1e-200,1e200,1e300]:
            cases.append((np.zeros(dimension),np.eye(dimension)*scale,False))
    for number,(mean,cov,scipy_case) in enumerate(cases):
        dimension=mean.size;model=C.c_void_p();padded=np.full((dimension,dimension+2),-777.);padded[:,:dimension]=cov;matrix=view(padded,dimension)
        status=create(data(mean),mean.size,matrix,0,C.byref(model));assert status==0,(number,'create',status)
        original_mean=mean.copy();original_cov=cov.copy()
        try:
            descriptor=Descriptor();descriptor_get(model,C.byref(descriptor))
            assert descriptor.dimension==dimension
            assert descriptor.parameter_scratch_count==dimension*dimension+dimension
            assert descriptor.evaluation_scratch_count==dimension and descriptor.sampling_scratch_count==2*dimension;checks+=3
            chol=np.linalg.cholesky(cov);expected_logdet=2*np.log(np.diag(chol)).sum();close(descriptor.log_determinant,expected_logdet)
            # Inputs are copied, and snapshots preserve caller row padding.
            padded[:,:dimension]=0;mean.fill(999)
            detached_mean=np.full(dimension+2,-999.);detached_lower=np.full((dimension,dimension+3),-999.);lower_view=view(detached_lower,dimension)
            assert factors(model,data(detached_mean),detached_mean.size,lower_view)==0
            close(detached_mean[:dimension],original_mean);assert np.all(detached_mean[dimension:]==-999)
            scale=np.max(np.diag(original_cov));close(detached_lower[:,:dimension]/np.sqrt(scale),chol/np.sqrt(scale))
            assert np.all(detached_lower[:,dimension:]==-999);assert np.all(padded[:,dimension:]==-777);checks+=3
            workspace=np.full(descriptor.parameter_scratch_count,-333.)
            for z in [np.zeros(dimension),*rng.normal(size=(8,dimension))]:
                point=original_mean+chol@z;out=C.c_double(-77)
                status=logpdf(model,data(point),point.size,data(workspace),workspace.size,C.byref(out));assert status==0,(number,'logpdf',status)
                expected=-(dimension*np.log(2*np.pi)+expected_logdet+np.dot(z,z))/2
                close(out.value,expected)
                if scipy_case:close(out.value,stats.multivariate_normal.logpdf(point,original_mean,original_cov))
                status=pdf(model,data(point),point.size,data(workspace),workspace.size,C.byref(out))
                if expected>np.log(np.finfo(float).max):assert status==2
                else:
                    assert status==0,(number,'pdf',status)
                    close(out.value,np.exp(expected),rtol=1e-9,atol=0)
                checks+=1
            # Caller scratch updates preserve ownership and failed transactions.
            replacement_mean=np.arange(dimension,dtype=float);replacement_cov=np.eye(dimension)*2;replacement=view(replacement_cov)
            assert setter(model,data(replacement_mean),dimension,replacement,0,data(workspace),workspace.size)==0
            replacement_mean.fill(-100);replacement_cov.fill(0)
            out=C.c_double(-77);point=np.arange(dimension,dtype=float)
            assert logpdf(model,data(point),dimension,data(workspace),workspace.size,C.byref(out))==0
            expected=-(dimension*np.log(2*np.pi)+dimension*np.log(2))/2;close(out.value,expected)
            assert setter(model,data(replacement_mean),dimension,replacement,0,data(workspace),workspace.size)==10
            assert logpdf(model,data(point),dimension,data(workspace),workspace.size,C.byref(out))==0;close(out.value,expected)
            out.value=-77
            assert logpdf(model,data(point),dimension,data(workspace),dimension-1,C.byref(out))==7 and out.value==-77
            assert logpdf(model,data(point),dimension,data(point),dimension,C.byref(out))==8 and out.value==-77
            assert pdf(model,data(point),dimension,data(workspace),workspace.size,data(workspace))==8
            bad=point.copy();bad[0]=np.nan
            assert logpdf(model,data(bad),dimension,data(workspace),workspace.size,C.byref(out))==2 and out.value==-77
            # Too-small update scratch fails before changing any parameter.
            assert setter(model,data(point),dimension,replacement,0,data(workspace),dimension)==7
            assert logpdf(model,data(point),dimension,data(workspace),workspace.size,C.byref(out))==0;close(out.value,expected)
            checks+=8
        finally:
            destroy(model);mean[:]=original_mean
    # Invalid constructors leave the result handle untouched.
    mean=np.zeros(2)
    for cov,status in [(np.ones((2,2)),10),(np.array([[1.,2.],[2.,1.]]),10),(np.array([[1.,.1],[.2,1.]]),1),(np.array([[1.,0.],[0.,np.nan]]),2)]:
        model=C.c_void_p(1234);matrix=view(cov)
        assert create(data(mean),2,matrix,0,C.byref(model))==status and model.value==1234;checks+=1
    # Empirical mean/covariance and chi-squared radial probabilities.
    bridge=C.CDLL(str(args.bridge.resolve()));sample=bridge.blaze_probability_reference_multivariate_samples
    sample.restype=C.c_int32;sample.argtypes=[pointer,C.c_size_t,C.POINTER(Matrix),C.c_uint64,C.c_uint32,pointer,C.POINTER(C.c_uint32)]
    for dimension in [1,2,5]:
        a=rng.normal(size=(dimension,dimension));cov=a@a.T+np.eye(dimension);mean=rng.normal(size=dimension);matrix=view(cov)
        draws=30000;out=np.empty((draws,dimension));written=C.c_uint32()
        assert sample(data(mean),dimension,matrix,3700+dimension,draws,data(out),C.byref(written))==0 and written.value==draws
        replay=np.empty_like(out);assert sample(data(mean),dimension,matrix,3700+dimension,draws,data(replay),C.byref(written))==0
        assert np.array_equal(out,replay);checks+=2
        assert np.all(abs(out.mean(axis=0)-mean)<7*np.sqrt(np.diag(cov)/draws));checks+=1
        estimate=np.atleast_2d(np.cov(out,rowvar=False,ddof=1));variance=(np.outer(np.diag(cov),np.diag(cov))+cov*cov)/(draws-1)
        assert np.all(abs(estimate-cov)<7*np.sqrt(variance));checks+=1
        standardized=np.linalg.solve(np.linalg.cholesky(cov),(out-mean).T).T;radius=np.sum(standardized*standardized,axis=1)
        for q in [.1,.5,.9]:
            actual=np.mean(radius<=stats.chi2.ppf(q,dimension));bound=np.sqrt(np.log(6/1e-10)/(2*draws))
            assert abs(actual-q)<bound;checks+=1
    print(f'Multivariate normal differential/property/statistical checks passed: {checks}; NumPy {np.__version__}')

if __name__=='__main__':main()
