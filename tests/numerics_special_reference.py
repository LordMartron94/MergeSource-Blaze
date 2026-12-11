#!/usr/bin/env python3
"""Differential checks of native Blaze special recurrences against SciPy/mpmath."""
import argparse
import ctypes as ct
from pathlib import Path
import mpmath as mp
import numpy as np
from scipy import special


def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('library',type=Path);args=p.parse_args()
    lib=ct.CDLL(str(args.library.resolve()));checks=0;rng=np.random.default_rng(20261216)
    class Result(ct.Structure):
        _fields_=[('iterations',ct.c_uint32),('relative_update',ct.c_double)]
    for suffix,dtype,scalar in [('f32',np.float32,ct.c_float),('f64',np.float64,ct.c_double)]:
        pointer=ct.POINTER(scalar);eps=np.finfo(dtype).eps;target=8*eps
        accuracy=2e-5 if dtype==np.float32 else 2e-12
        def api(name,*arguments):
            f=getattr(lib,'blaze_numerics_'+name+suffix);f.restype=ct.c_int;f.argtypes=arguments;return f
        gamma_kernel=api('gamma_log_kernel',scalar,scalar,scalar,ct.c_uint32,pointer)
        beta_kernel=api('beta_log_kernel',scalar,scalar,scalar,scalar,ct.c_uint32,pointer)
        log_ratio=api('log_ratio',scalar,scalar,pointer)
        logbeta=api('log_beta',scalar,scalar,pointer)
        log1pmx=api('log1p_minus_x',scalar,scalar,ct.c_uint32,pointer,ct.POINTER(Result))
        gamma=api('gamma_regularized',scalar,scalar,scalar,ct.c_uint32,pointer,pointer,ct.POINTER(Result))
        beta=api('beta_regularized',scalar,scalar,scalar,scalar,ct.c_uint32,pointer,pointer,ct.POINTER(Result))
        lse=api('log_sum_exp',pointer,ct.c_size_t,pointer)
        def close(actual,expected,rtol=accuracy,atol=accuracy):
            nonlocal checks
            np.testing.assert_allclose(actual,expected,rtol=rtol,atol=atol);checks+=1
        high=1e30 if dtype==np.float32 else 1e300
        for a in [0.1,1,8,100,1e6,high]:
            a=float(dtype(a));x=a;out=scalar(-77)
            assert gamma_kernel(a,x,target,20000,ct.byref(out))==0
            with mp.workdps(380):reference=float(mp.mpf(a)*mp.log(x)-mp.mpf(x)-mp.loggamma(a))
            close(out.value,reference)
        for a,b in [(0.5,10),(8,8),(100,200),(1e6,2e6),(high,high)]:
            for x in [0.1,a/(a+b),0.9]:
                a,b,x=float(dtype(a)),float(dtype(b)),float(dtype(x));out=scalar(-77)
                code=beta_kernel(a,b,x,target,20000,ct.byref(out));assert code==0,(suffix,'beta kernel',a,b,x,code)
                with mp.workdps(380):
                    reference=float(mp.mpf(a)*mp.log(x)+mp.mpf(b)*mp.log1p(-mp.mpf(x))-mp.loggamma(a)-mp.loggamma(b)+mp.loggamma(mp.mpf(a)+mp.mpf(b)))
                close(out.value,reference,atol=accuracy*10)
        for a,b in [(np.finfo(dtype).max,np.finfo(dtype).tiny),(np.finfo(dtype).tiny,np.finfo(dtype).max),(1,1),
                    (1,float(np.nextafter(dtype(1),dtype(2))))]:
            a,b=float(dtype(a)),float(dtype(b));out=scalar(-77)
            assert log_ratio(a,b,ct.byref(out))==0
            with mp.workdps(90):reference=float(mp.log(mp.mpf(a)/mp.mpf(b)))
            close(out.value,reference,atol=abs(reference)*accuracy)
        lower=scalar(-77);upper=scalar(-77);result=Result()
        assert beta(high,2*high,0.3,target,100,ct.byref(lower),ct.byref(upper),ct.byref(result))==4
        assert lower.value==-77 and upper.value==-77
        assert beta(high,high,0.5,target,0,ct.byref(lower),ct.byref(upper),ct.byref(result))==0
        assert lower.value==0.5 and upper.value==0.5
        checks+=3
        # At the first missing integer increment, ties can round upward rather
        # than stagnate; either behavior is outside the recurrence's unit grid.
        boundary=float(np.nextafter(dtype(2/eps),dtype(np.inf)))
        lower=scalar(-77);upper=scalar(-77);result=Result()
        assert beta(boundary,2*boundary,0.3,target,100,ct.byref(lower),ct.byref(upper),ct.byref(result))==4
        assert lower.value==-77 and upper.value==-77
        checks+=1
        # Small original x must survive reflection in the first CF denominator.
        for a in [.1,1,2.5,8]:
            for x in [2e-9,1e-8,1e-7]:
                a,b,x=float(dtype(a)),float(dtype(230258509)),float(dtype(x))
                lower=scalar(-77);upper=scalar(-77);result=Result()
                code=beta(a,b,x,target,20000,ct.byref(lower),ct.byref(upper),ct.byref(result))
                reflected=float(dtype(dtype(1)-dtype(x)))
                mapping_error=abs(float(dtype(dtype(1)-dtype(reflected)))-x)
                if code==4:
                    assert a!=1 and x>(a+1)/(a+b+2) and mapping_error>target*x
                    assert lower.value==-77 and upper.value==-77
                    checks+=2
                    continue
                assert code==0,(suffix,a,b,x,code)
                with mp.workdps(90):
                    p0=mp.betainc(mp.mpf(a),mp.mpf(b),0,mp.mpf(x),regularized=True)
                    expected=[float(p0),float(1-p0)]
                # Log-beta shifting can cancel low prefactor digits at these
                # asymmetric shapes; preserve the suite's native absolute
                # accuracy contract. Unit-shape closed tails retain relative checks.
                absolute=accuracy if a!=1 else 8*np.finfo(dtype).tiny
                close([lower.value,upper.value],expected,rtol=500*eps,atol=absolute)
        for a,b in [(1,1),(0.1,0.2),(8,8),(100,500),(1e-5,1000),(1000,1e-5)]+list(np.exp(rng.uniform(-6,8,size=(100,2)))):
            a,b=float(dtype(a)),float(dtype(b));out=scalar(-77)
            code=logbeta(a,b,ct.byref(out));assert code==0,(suffix,'logbeta',a,b,code)
            close(out.value,special.betaln(a,b),atol=accuracy*10)
        high=1e30 if dtype==np.float32 else 1e300
        low=1e-30 if dtype==np.float32 else 1e-300
        for a,b in [(high,1),(high,high),(low,2*low)]:
            a,b=float(dtype(a)),float(dtype(b));out=scalar(-77)
            assert logbeta(a,b,ct.byref(out))==0
            with mp.workdps(380):reference=float(mp.loggamma(a)+mp.loggamma(b)-mp.loggamma(mp.mpf(a)+mp.mpf(b)))
            close(out.value,reference,atol=accuracy*20)
        for x in [-0.99,-0.5,-0.25,-0.1,-1e-10,0,1e-10,0.1,0.25,1,1e3]:
            x=float(dtype(x));out=scalar(-77);result=Result()
            assert log1pmx(x,target,1000,ct.byref(out),ct.byref(result))==0
            with mp.workdps(80):reference=float(mp.log1p(mp.mpf(x))-mp.mpf(x))
            close(out.value,reference,atol=max(np.finfo(dtype).tiny,abs(reference)*accuracy))
        for a in [0.01,0.1,0.5,1,2,8,30,100,1000]:
            for x in [0,1e-8,0.01,0.1,1,2,a*0.1,a,a*2,100,1000]:
                a,x=float(dtype(a)),float(dtype(x));lower=scalar(-77);upper=scalar(-77);result=Result()
                code=gamma(a,x,target,20000,ct.byref(lower),ct.byref(upper),ct.byref(result))
                assert code==0,(suffix,'gamma',a,x,code,result.iterations,result.relative_update)
                close([lower.value,upper.value],[special.gammainc(a,x),special.gammaincc(a,x)],atol=accuracy*10)
                assert 0<=lower.value<=1 and 0<=upper.value<=1
                close(lower.value+upper.value,1,atol=eps*2)
        # Large balanced shapes test the centered normalization near the mode.
        if dtype==np.float64:
            a,b=1e8,2e8
            mean=a/(a+b);deviation=np.sqrt(a*b/((a+b)**2*(a+b+1)))
            for x in [mean-deviation,mean,mean+deviation]:
                lower=scalar(-77);upper=scalar(-77);result=Result()
                code=beta(a,b,x,target,100000,ct.byref(lower),ct.byref(upper),ct.byref(result))
                assert code==0,('large beta',x,code,result.iterations)
                close([lower.value,upper.value],[special.betainc(a,b,x),special.betaincc(a,b,x)],rtol=2e-8,atol=2e-9)
        for a,b in [(0.01,0.02),(0.1,5),(0.5,0.5),(1,1),(2,3),(8,8),(30,70),(1000,2000)]:
            for x in [0,1e-8,0.001,0.1,0.3,0.5,0.9,0.999,1]:
                a,b,x=float(dtype(a)),float(dtype(b)),float(dtype(x));lower=scalar(-77);upper=scalar(-77);result=Result()
                code=beta(a,b,x,target,20000,ct.byref(lower),ct.byref(upper),ct.byref(result))
                assert code==0,(suffix,'beta',a,b,x,code,result.iterations,result.relative_update)
                close([lower.value,upper.value],[special.betainc(a,b,x),special.betaincc(a,b,x)],atol=accuracy*20)
                assert 0<=lower.value<=1 and 0<=upper.value<=1
                close(lower.value+upper.value,1,atol=eps*2)
        for n in [0,1,2,7,100,1000]:
            for scale in [1,1000]:
                data=rng.normal(size=n).astype(dtype)*dtype(scale);out=scalar(-77)
                assert lse(data.ctypes.data_as(pointer),n,ct.byref(out))==0
                close(out.value,special.logsumexp(data.astype(np.float64)),atol=accuracy*10)
        # Retain low parts below one ulp of the shifted sum, in either order.
        exponent=-20 if dtype==np.float32 else -100
        for data in [[0,exponent],[exponent,0],[exponent,0,exponent]]:
            data=np.array(data,dtype=dtype);out=scalar(-77)
            assert lse(data.ctypes.data_as(pointer),data.size,ct.byref(out))==0
            close(out.value,special.logsumexp(data.astype(np.float64)),atol=0)
        if dtype==np.float32:
            # Large equal-weight buffers must carry the low accumulator back
            # into the high part instead of saturating both components.
            data=np.zeros(2**26,dtype=dtype);out=scalar(-77)
            assert lse(data.ctypes.data_as(pointer),data.size,ct.byref(out))==0
            close(out.value,np.log(float(data.size)),atol=accuracy)
            del data
        for data in [[-np.inf,-np.inf],[-np.inf,0],[np.inf,1],[]]:
            data=np.array(data,dtype=dtype);out=scalar(-77)
            assert lse(data.ctypes.data_as(pointer),data.size,ct.byref(out))==0
            close(out.value,special.logsumexp(data.astype(np.float64)))
        data=np.array([np.inf,np.nan],dtype=dtype);out=scalar(-77)
        assert lse(data.ctypes.data_as(pointer),2,ct.byref(out))==2 and out.value==-77
        lower=scalar(-77);upper=scalar(-77);result=Result()
        assert gamma(1,0.5,target,0,ct.byref(lower),ct.byref(upper),ct.byref(result))==3
        assert lower.value==-77 and upper.value==-77
        assert beta(2,3,0.5,target,0,ct.byref(lower),ct.byref(upper),ct.byref(result))==3
        assert lower.value==-77 and upper.value==-77
        assert gamma(-1,1,target,20,ct.byref(lower),ct.byref(upper),ct.byref(result))==1
        assert beta(1,1,1.1,target,20,ct.byref(lower),ct.byref(upper),ct.byref(result))==1
        assert gamma(1,1,target,20,ct.byref(lower),ct.byref(lower),ct.byref(result))==8
        checks+=10
    print(f'Special-function differential/property checks passed: {checks}; NumPy {np.__version__}')


if __name__=='__main__':main()
