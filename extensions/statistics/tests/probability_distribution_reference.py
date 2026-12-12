#!/usr/bin/env python3
"""Compare actual Blaze continuous models with SciPy distribution operations."""
import argparse
import ctypes as ct
from pathlib import Path
import numpy as np
import mpmath as mp
from scipy import stats


def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('library',type=Path);p.add_argument('--bridge',type=Path);args=p.parse_args()
    lib=ct.CDLL(str(args.library.resolve()));checks=0
    class Descriptor(ct.Structure):
        _fields_=[('kind',ct.c_int),('parameters',ct.c_double*3)]
    class Iteration(ct.Structure):
        _fields_=[('iterations',ct.c_uint32),('relative_update',ct.c_double)]
    class Quantile(ct.Structure):
        _fields_=[('value',ct.c_double),('absolute_error',ct.c_double),('evaluations',ct.c_uint32),('iterations',ct.c_uint32)]
    def api(name,restype,*arguments):
        f=getattr(lib,'blaze_probability_distribution_'+name);f.restype=restype;f.argtypes=arguments;return f
    create=api('create',ct.c_int,ct.POINTER(Descriptor),ct.POINTER(ct.c_void_p))
    destroy=api('destroy',None,ct.c_void_p)
    setter=api('parameters_set',ct.c_int,ct.c_void_p,ct.POINTER(Descriptor))
    getter=api('descriptor_get',None,ct.c_void_p,ct.POINTER(Descriptor))
    density=api('density',ct.c_int,ct.c_void_p,ct.c_double,ct.POINTER(ct.c_double))
    logdensity=api('log_density',ct.c_int,ct.c_void_p,ct.c_double,ct.POINTER(ct.c_double))
    cdf=api('cdf',ct.c_int,ct.c_void_p,ct.c_double,ct.c_double,ct.c_uint32,ct.POINTER(ct.c_double),ct.POINTER(ct.c_double),ct.POINTER(Iteration))
    quantile=api('quantile',ct.c_int,ct.c_void_p,ct.c_double,ct.c_double,ct.c_double,ct.c_uint32,ct.c_uint32,ct.POINTER(Quantile))
    models=[(0,[1.25,2],stats.norm(1.25,2)),(1,[-3,7],stats.uniform(-3,10)),(2,[1.7],stats.expon(scale=1/1.7)),
            (3,[0.3,0.7],stats.lognorm(0.7,scale=np.exp(0.3))),(4,[2.3,1.7],stats.gamma(2.3,scale=1.7)),
            (5,[2.5,4.7],stats.beta(2.5,4.7)),(6,[7,1.2,0.8],stats.t(7,loc=1.2,scale=0.8)),(7,[5],stats.chi2(5)),
            (8,[5,9],stats.f(5,9)),(9,[1.3,0.8],stats.cauchy(1.3,0.8)),(10,[1.7,2.1],stats.weibull_min(1.7,scale=2.1)),
            (11,[-0.2,1.7],stats.laplace(-0.2,1.7)),(12,[0.7,1.3],stats.logistic(0.7,1.3)),
            (4,[0.1,0.7],stats.gamma(0.1,scale=0.7)),(5,[0.1,0.2],stats.beta(0.1,0.2)),
            (6,[0.2,0,1],stats.t(0.2)),(8,[0.3,0.4],stats.f(0.3,0.4))]
    def descriptor(kind,parameters):
        d=Descriptor();d.kind=kind
        for i,v in enumerate(parameters):d.parameters[i]=v
        return d
    def close(actual,expected,rtol=3e-10,atol=3e-12):
        nonlocal checks
        np.testing.assert_allclose(actual,expected,rtol=rtol,atol=atol);checks+=1
    for kind,parameters,reference in models:
        d=descriptor(kind,parameters);model=ct.c_void_p()
        assert create(d,ct.byref(model))==0,(kind,parameters,'create')
        try:
            snapshot=Descriptor();getter(model,ct.byref(snapshot))
            assert snapshot.kind==kind and list(snapshot.parameters)[:len(parameters)]==parameters
            values=list(np.linspace(-4,12,25))+[0,1,np.inf,-np.inf]
            for x in values:
                value=ct.c_double(-77)
                code=logdensity(model,x,ct.byref(value));assert code==0,(kind,parameters,x,'logpdf',code)
                close(value.value,-np.inf if np.isinf(x) else reference.logpdf(x))
                code=density(model,x,ct.byref(value));assert code==0,(kind,parameters,x,'pdf',code)
                close(value.value,0 if np.isinf(x) else reference.pdf(x))
                lower=ct.c_double(-77);upper=ct.c_double(-77);diagnostics=Iteration()
                code=cdf(model,x,8*np.finfo(float).eps,20000,ct.byref(lower),ct.byref(upper),ct.byref(diagnostics))
                assert code==0,(kind,parameters,x,'cdf',code,diagnostics.iterations)
                close([lower.value,upper.value],[reference.cdf(x),reference.sf(x)])
                close(lower.value+upper.value,1,rtol=0,atol=3e-15)
            for probability in [0,1e-8,0.01,0.1,0.25,0.5,0.9,0.99,1-1e-8,1]:
                result=Quantile(-77,-77,99,99)
                code=quantile(model,probability,0,1e-12,2000,20000,ct.byref(result))
                assert code==0,(kind,parameters,probability,'quantile',code)
                expected=reference.ppf(probability)
                close(result.value,expected,rtol=3e-8,atol=5e-11)
                if probability>0 and probability<1:
                    # Quantile tolerances bound coordinate error, not probability
                    # error near a steep/support-boundary CDF. Check its envelope.
                    spacing=abs(float(np.spacing(result.value)))
                    radius=max(result.absolute_error,1e-12*abs(result.value))+8*spacing
                    left,right=reference.cdf(result.value-radius),reference.cdf(result.value+radius)
                    assert left<=probability+2e-10 and right>=probability-2e-10,(kind,parameters,probability,result.value,left,right)
                    checks+=1
            before=ct.c_double();assert density(model,0.7,ct.byref(before))==0
            bad=descriptor(0,[0,0]);assert setter(model,bad)==1
            after=ct.c_double();assert density(model,0.7,ct.byref(after))==0 and after.value==before.value
            after.value=-77
            assert density(model,np.nan,ct.byref(after))==2 and after.value==-77
            checks+=4
        finally:destroy(model)
    for kind,parameters in [(0,[0,0]),(1,[2,1]),(2,[0]),(3,[0,-1]),(4,[0,1]),(5,[1,-1]),(6,[0,0,1]),(7,[0]),
                            (8,[1,0]),(9,[0,-1]),(10,[0,1]),(11,[0,0]),(12,[0,0])]:
        d=descriptor(kind,parameters);model=ct.c_void_p(1234)
        assert create(d,ct.byref(model))==1 and model.value==1234
        checks+=1
    # Extended widths and narrow relative differences exercise stable transforms.
    maximum=np.finfo(float).max
    d=descriptor(1,[-maximum,maximum]);model=ct.c_void_p()
    assert create(d,ct.byref(model))==0
    try:
        lower=ct.c_double();upper=ct.c_double();result=Iteration()
        assert cdf(model,0,1e-14,0,ct.byref(lower),ct.byref(upper),ct.byref(result))==0
        assert lower.value==0.5 and upper.value==0.5
        value=ct.c_double();assert logdensity(model,0,ct.byref(value))==0
        close(value.value,-np.log(maximum)-np.log(2))
        checks+=1
    finally:destroy(model)
    # Heavy tails must not disappear merely because a squared argument overflows.
    for kind,parameters,reference in [(9,[0,1],stats.cauchy()),(6,[0.1,0,1],stats.t(0.1)),(8,[0.1,0.2],stats.f(0.1,0.2))]:
        d=descriptor(kind,parameters);model=ct.c_void_p();assert create(d,ct.byref(model))==0
        try:
            value=ct.c_double();lower=ct.c_double();upper=ct.c_double();result=Iteration()
            assert logdensity(model,1e200,ct.byref(value))==0
            with mp.workdps(90):
                x=mp.mpf('1e200')
                if kind==9:
                    expected_log=-mp.log(mp.pi)-mp.log1p(x*x)
                    expected_sf=mp.atan(1/x)/mp.pi
                elif kind==6:
                    nu=mp.mpf(parameters[0]);a=nu/2
                    expected_log=mp.loggamma((nu+1)/2)-mp.loggamma(a)-mp.log(mp.pi*nu)/2-((nu+1)/2)*mp.log1p(x*x/nu)
                    expected_sf=mp.betainc(a,mp.mpf('0.5'),0,nu/(nu+x*x),regularized=True)/2
                else:
                    a=mp.mpf(parameters[0])/2;b=mp.mpf(parameters[1])/2;ratio=a/b
                    expected_log=a*mp.log(ratio)+(a-1)*mp.log(x)-(a+b)*mp.log1p(ratio*x)-mp.log(mp.beta(a,b))
                    expected_sf=mp.betainc(b,a,0,1/(1+ratio*x),regularized=True)
                expected_log,expected_sf=float(expected_log),float(expected_sf)
            close(value.value,expected_log)
            code=cdf(model,1e200,1e-14,20000,ct.byref(lower),ct.byref(upper),ct.byref(result))
            assert code==0,(kind,'heavy CDF',code)
            close(upper.value,expected_sf,rtol=2e-9,atol=0)
        finally:destroy(model)
    if args.bridge:
        bridge=ct.CDLL(str(args.bridge.resolve()))
        samples=bridge.blaze_probability_reference_samples
        samples.restype=ct.c_int32
        samples.argtypes=[ct.POINTER(Descriptor),ct.c_uint64,ct.c_uint32,ct.POINTER(ct.c_double),ct.POINTER(ct.c_uint32)]
        count=40000
        # Hoeffding plus a union bound over the five fixed probability probes.
        deviation=np.sqrt(np.log(10/1e-9)/(2*count))
        for kind,parameters,reference in models:
            data=np.empty(count,dtype=np.float64);written=ct.c_uint32()
            d=descriptor(kind,parameters)
            code=samples(d,1234+kind,count,data.ctypes.data_as(ct.POINTER(ct.c_double)),ct.byref(written))
            assert code==0 and written.value==count,(kind,parameters,'sample failure',code,written.value)
            assert np.isfinite(data).all()
            for q in [0.1,0.25,0.5,0.75,0.9]:
                point=reference.ppf(q)
                observed=float(np.mean(data<=point))
                assert abs(observed-q)<deviation,(kind,parameters,q,observed,deviation)
                checks+=1
            mean,variance=reference.stats(moments='mv')
            if np.isfinite(mean) and np.isfinite(variance):
                assert abs(data.mean()-mean)<7*np.sqrt(variance/count)+1e-10,(kind,parameters,'mean',data.mean(),mean)
                checks+=1
        # Both latent raw gammas commonly underflow here; their log parts must
        # still select the two sides of the symmetric law without bias/failure.
        d=descriptor(5,[0.001,0.001]);data=np.empty(count,dtype=np.float64);written=ct.c_uint32()
        assert samples(d,999,count,data.ctypes.data_as(ct.POINTER(ct.c_double)),ct.byref(written))==0
        assert np.all((data>=0)&(data<=1)) and abs(np.mean(data<=0.5)-0.5)<deviation
        checks+=2
    # Numerical quantiles remain useful even at the smallest real64 tail.
    d=descriptor(0,[0,1]);model=ct.c_void_p();assert create(d,ct.byref(model))==0
    try:
        for probability in [np.nextafter(0.,1.),1e-320,1e-300,1e-200,1e-100,1e-30,1-2**-53]:
            result=Quantile(-77,-77,99,99)
            assert quantile(model,probability,0,1e-12,2000,20000,ct.byref(result))==0
            close(result.value,stats.norm.ppf(probability),rtol=3e-12,atol=0)
        result=Quantile(-77,-77,99,99)
        assert quantile(model,.9,1e-12,1e-12,0,100,ct.byref(result))!=0
        assert (result.value,result.absolute_error,result.evaluations,result.iterations)==(-77,-77,99,99)
        lower=ct.c_double(-77);upper=ct.c_double(-88);diagnostics=Iteration()
        assert cdf(model,0,0,100,ct.byref(lower),ct.byref(upper),ct.byref(diagnostics))!=0
        assert (lower.value,upper.value)==(-77,-88)
        assert cdf(model,0,1e-12,100,ct.byref(lower),ct.byref(lower),ct.byref(diagnostics))!=0
        assert lower.value==-77
        assert cdf(model,np.nan,1e-12,100,ct.byref(lower),ct.byref(upper),ct.byref(diagnostics))!=0
        assert (lower.value,upper.value)==(-77,-88)
        checks+=8
    finally:destroy(model)
    d=descriptor(4,[2.3,1.7]);model=ct.c_void_p();assert create(d,ct.byref(model))==0
    try:
        lower=ct.c_double(-77);upper=ct.c_double(-88);diagnostics=Iteration()
        assert cdf(model,1.3,1e-12,0,ct.byref(lower),ct.byref(upper),ct.byref(diagnostics))!=0
        assert (lower.value,upper.value)==(-77,-88)
        checks+=2
    finally:destroy(model)
    print(f'Continuous distribution differential/property checks passed: {checks}; NumPy {np.__version__}')


if __name__=='__main__':main()
