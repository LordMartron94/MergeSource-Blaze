#!/usr/bin/env python3
"""Validate actual Blaze discrete models with SciPy, mpmath and properties."""
import argparse
import ctypes as C
from pathlib import Path
import mpmath as mp
import numpy as np
from scipy import stats


def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('library',type=Path);p.add_argument('--bridge',type=Path);args=p.parse_args()
    lib=C.CDLL(str(args.library.resolve()));checks=0
    class Parameters(C.Union):
        class Binomial(C.Structure):_fields_=[('trials',C.c_uint64),('probability',C.c_double)]
        _fields_=[('values',C.c_double*3),('binomial',Binomial)]
    class Descriptor(C.Structure):_fields_=[('kind',C.c_int),('parameters',Parameters)]
    class Iteration(C.Structure):_fields_=[('iterations',C.c_uint32),('relative_update',C.c_double)]
    class Quantile(C.Structure):_fields_=[('value',C.c_double),('absolute_error',C.c_double),('evaluations',C.c_uint32),('iterations',C.c_uint32)]
    def descriptor(kind,parameters):
        d=Descriptor();d.kind=kind
        if kind==14:d.parameters.binomial.trials=int(parameters[0]);d.parameters.binomial.probability=parameters[1]
        else:
            for i,v in enumerate(parameters):d.parameters.values[i]=v
        return d
    def api(name,restype,*arguments):
        f=getattr(lib,'blaze_probability_distribution_'+name);f.restype=restype;f.argtypes=arguments;return f
    create=api('create',C.c_int,C.POINTER(Descriptor),C.POINTER(C.c_void_p));destroy=api('destroy',None,C.c_void_p)
    mass=api('density',C.c_int,C.c_void_p,C.c_double,C.POINTER(C.c_double));logmass=api('log_density',C.c_int,C.c_void_p,C.c_double,C.POINTER(C.c_double))
    cdf=api('cdf',C.c_int,C.c_void_p,C.c_double,C.c_double,C.c_uint32,C.POINTER(C.c_double),C.POINTER(C.c_double),C.POINTER(Iteration))
    quantile=api('quantile',C.c_int,C.c_void_p,C.c_double,C.c_double,C.c_double,C.c_uint32,C.c_uint32,C.POINTER(Quantile))
    def close(actual,expected,rtol=3e-9,atol=5e-13):
        nonlocal checks
        np.testing.assert_allclose(actual,expected,rtol=rtol,atol=atol);checks+=1
    def exact_log_mass(kind,parameters,x):
        if x<0 or x!=np.floor(x) or np.isinf(x):return -np.inf
        with mp.workdps(90):
            k=mp.mpf(float(x))
            if kind==15:
                rate=mp.mpf(parameters[0])
                if rate==0:return 0. if k==0 else -np.inf
                return float(k*mp.log(rate)-rate-mp.loggamma(k+1))
            p0=mp.mpf(parameters[1] if kind in [14,17] else parameters[0])
            if p0==0:return 0. if k==0 else -np.inf
            if p0==1:return 0. if k==(parameters[0] if kind==14 else 1 if kind==13 else 0) else -np.inf
            if kind==13:return float(mp.log(p0) if k==1 else mp.log1p(-p0)) if k<=1 else -np.inf
            if kind==14:
                n=mp.mpf(parameters[0])
                if k>n:return -np.inf
                return float(mp.loggamma(n+1)-mp.loggamma(k+1)-mp.loggamma(n-k+1)+k*mp.log(p0)+(n-k)*mp.log1p(-p0))
            if kind==16:return float(mp.log(p0)+k*mp.log1p(-p0))
            r=mp.mpf(parameters[0])
            return float(mp.loggamma(r+k)-mp.loggamma(r)-mp.loggamma(k+1)+r*mp.log(p0)+k*mp.log1p(-p0))
    def precise_cdf(kind,parameters,x):
        if x<0:return 0.
        if np.isposinf(x):return 1.
        with mp.workdps(90):
            k=mp.mpf(np.floor(x))
            if kind==15:
                rate=mp.mpf(parameters[0])
                return 1. if rate==0 else float(mp.gammainc(k+1,rate,mp.inf)/mp.gamma(k+1))
            p0=mp.mpf(parameters[1] if kind in [14,17] else parameters[0])
            if kind==13:return float(1-p0) if k<1 else 1.
            if kind==14:
                n=mp.mpf(parameters[0])
                if p0==0 or k>=n:return 1.
                if p0==1:return 0.
                return float(mp.betainc(n-k,k+1,0,1-p0,regularized=True))
            if p0==1:return 1.
            if kind==16:return float(-mp.expm1((k+1)*mp.log1p(-p0)))
            return float(mp.betainc(mp.mpf(parameters[0]),k+1,0,p0,regularized=True))
    cases=[]
    for probability in [0,1e-8,.01,.3,.5,.9,1-1e-8,1]:
        cases.append((13,[probability],stats.bernoulli(probability)))
        for trials in [0,1,2,10,100,10000]:cases.append((14,[trials,probability],stats.binom(trials,probability)))
    for rate in [0,1e-10,.1,1,9.999,10,100,10000]:cases.append((15,[rate],stats.poisson(rate)))
    for probability in [1e-8,.01,.3,.9,1]:
        cases.append((16,[probability],stats.geom(probability,loc=-1)))
        for shape in [.1,1,2.5,50]:cases.append((17,[shape,probability],stats.nbinom(shape,probability)))
    for kind,parameters,reference in cases:
        d=descriptor(kind,parameters);model=C.c_void_p();assert create(d,C.byref(model))==0,(kind,parameters,'create')
        try:
            observations=list(range(-2,15))+[-.5,.5,1.5,np.inf,-np.inf]
            observations+=list(reference.ppf([.01,.1,.5,.9,.99]))
            for x in observations:
                value=C.c_double(-77);code=logmass(model,float(x),C.byref(value));assert code==0,(kind,parameters,x,'logmass',code)
                expected_log=-np.inf if np.isinf(x) else reference.logpmf(x)
                if not np.isclose(value.value,expected_log,rtol=3e-9,atol=5e-13):
                    # SciPy's raw log-gamma differences can lose low digits at
                    # billion-count observations. Use an independent high-precision
                    # factorial definition when the two implementations disagree.
                    expected_log=exact_log_mass(kind,parameters,x)
                try:close(value.value,expected_log)
                except AssertionError as error:raise AssertionError((kind,parameters,x,'log mass',value.value,expected_log)) from error
                assert mass(model,float(x),C.byref(value))==0
                close(value.value,np.exp(expected_log))
                lower=C.c_double(-77);upper=C.c_double(-88);diagnostics=Iteration()
                code=cdf(model,float(x),8*np.finfo(float).eps,20000,C.byref(lower),C.byref(upper),C.byref(diagnostics))
                if code==4:
                    p0=parameters[1] if kind in [14,17] else parameters[0]
                    assert kind in [14,17] and p0<.5 and abs((1-(1-p0))-p0)>8*np.finfo(float).eps*p0
                    assert (lower.value,upper.value)==(-77,-88)
                    checks+=2
                    continue
                assert code==0,(kind,parameters,x,'cdf',code)
                expected_cdf,expected_sf=reference.cdf(x),reference.sf(x)
                if not np.allclose([lower.value,upper.value],[expected_cdf,expected_sf],rtol=3e-9,atol=5e-13):
                    expected_cdf=precise_cdf(kind,parameters,x);expected_sf=1-expected_cdf
                try:close([lower.value,upper.value],[expected_cdf,expected_sf])
                except AssertionError as error:raise AssertionError((kind,parameters,x,'CDF',lower.value,upper.value,expected_cdf,expected_sf)) from error
                close(lower.value+upper.value,1,rtol=0,atol=3e-15)
            for probability in [0,1e-10,.01,.1,.25,.5,.9,.99,1-1e-10,1]:
                result=Quantile(-77,-88,99,99)
                code=quantile(model,probability,1e-12,1e-12,256,20000,C.byref(result))
                expected=reference.ppf(probability)
                if code==4:
                    assert (result.value,result.absolute_error,result.evaluations,result.iterations)==(-77,-88,99,99)
                    nearest=min(abs(reference.cdf(expected)-probability),abs(reference.cdf(expected-1)-probability))
                    p0=parameters[1] if kind in [14,17] else parameters[0]
                    unresolved_mapping=kind in [14,17] and p0<.5 and abs((1-(1-p0))-p0)>8*np.finfo(float).eps*p0
                    assert unresolved_mapping or nearest<=256*np.finfo(float).eps*min(probability,1-probability),(kind,parameters,probability,'unexpected roundoff',nearest)
                    checks+=2
                    continue
                assert code==0,(kind,parameters,probability,'quantile',code)
                point=reference.var()==0
                if point:expected=reference.mean()
                elif probability==0:expected=0
                if result.value!=expected:
                    # At a jump, rounded q+p can place SciPy on the other side.
                    # Validate the mathematical inverse with exact binary inputs.
                    with mp.workdps(90):
                        def exact_cdf(k):
                            if k<0:return mp.mpf(0)
                            k=mp.mpf(k)
                            if kind==13:return 1-mp.mpf(parameters[0]) if k<1 else mp.mpf(1)
                            if kind==14:
                                n=mp.mpf(parameters[0]);p0=mp.mpf(parameters[1])
                                return mp.mpf(1) if k>=n else mp.betainc(n-k,k+1,0,1-p0,regularized=True)
                            if kind==15:return mp.gammainc(k+1,mp.mpf(parameters[0]),mp.inf)/mp.gamma(k+1)
                            if kind==16:return -mp.expm1((k+1)*mp.log1p(-mp.mpf(parameters[0])))
                            return mp.betainc(mp.mpf(parameters[0]),k+1,0,mp.mpf(parameters[1]),regularized=True)
                        before=exact_cdf(result.value-1);at=exact_cdf(result.value);target=mp.mpf(probability)
                        assert before<target<=at,(kind,parameters,probability,'quantile mismatch',result.value,expected,float(before),float(at))
                checks+=1
                assert result.absolute_error==0
                checks+=1
        finally:destroy(model)
    for kind,parameters in [(13,[-.1]),(13,[1.1]),(14,[2**53,.5]),(14,[10,np.nan]),(15,[-1]),(15,[np.inf]),(15,[2**53]),
                            (16,[0]),(16,[1.01]),(17,[0,.5]),(17,[1,0]),(17,[np.inf,.5])]:
        d=descriptor(kind,parameters);model=C.c_void_p(1234);assert create(d,C.byref(model))==1 and model.value==1234;checks+=1
    # Centered log kernels avoid factorial cancellation at large counts.
    for kind,parameters,count in [(14,[10**14,.3],3*10**13),(15,[1e14],10**14),(17,[1e13,.4],15*10**12)]:
        d=descriptor(kind,parameters);model=C.c_void_p();assert create(d,C.byref(model))==0
        try:
            value=C.c_double();assert logmass(model,count,C.byref(value))==0
            with mp.workdps(90):
                k=mp.mpf(count)
                if kind==14:
                    n=mp.mpf(parameters[0]);p0=mp.mpf(parameters[1]);expected=mp.loggamma(n+1)-mp.loggamma(k+1)-mp.loggamma(n-k+1)+k*mp.log(p0)+(n-k)*mp.log1p(-p0)
                elif kind==15:
                    rate=mp.mpf(parameters[0]);expected=k*mp.log(rate)-rate-mp.loggamma(k+1)
                else:
                    r=mp.mpf(parameters[0]);p0=mp.mpf(parameters[1]);expected=mp.loggamma(r+k)-mp.loggamma(r)-mp.loggamma(k+1)+r*mp.log(p0)+k*mp.log1p(-p0)
            close(value.value,float(expected),rtol=1e-11,atol=1e-11)
        finally:destroy(model)
    if args.bridge:
        bridge=C.CDLL(str(args.bridge.resolve()));sample=bridge.blaze_probability_reference_samples
        sample.argtypes=[C.POINTER(Descriptor),C.c_uint64,C.c_uint32,C.POINTER(C.c_double),C.POINTER(C.c_uint32)];sample.restype=C.c_int32
        draws=40000;buffer=np.empty(draws);written=C.c_uint32()
        sample_cases=[(13,[.3],stats.bernoulli(.3)),(14,[10,.3],stats.binom(10,.3)),(14,[1000,.7],stats.binom(1000,.7)),
                      (14,[1000000,.5],stats.binom(1000000,.5)),(14,[10**14,.3],stats.binom(10**14,.3)),(14,[1000000,1e-6],stats.binom(1000000,1e-6)),
                      (15,[.1],stats.poisson(.1)),(15,[9.999],stats.poisson(9.999)),(15,[10],stats.poisson(10)),(15,[1000],stats.poisson(1000)),
                      (15,[1e14],stats.poisson(1e14)),(16,[.01],stats.geom(.01,loc=-1)),(16,[.8],stats.geom(.8,loc=-1)),
                      (17,[.1,.3],stats.nbinom(.1,.3)),(17,[10,.7],stats.nbinom(10,.7)),(17,[100,.001],stats.nbinom(100,.001))]
        for i,(kind,parameters,reference) in enumerate(sample_cases):
            d=descriptor(kind,parameters);code=sample(d,1200+i,draws,buffer.ctypes.data_as(C.POINTER(C.c_double)),C.byref(written))
            assert code==0 and written.value==draws,(kind,parameters,'sample failure',code,written.value)
            assert np.all(buffer>=0) and np.all(buffer==np.floor(buffer))
            mean,variance=reference.stats(moments='mv')
            assert abs(buffer.mean()-mean)<=7*np.sqrt(variance/draws)+1e-10,(kind,parameters,'sample mean',buffer.mean(),mean)
            checks+=2
            # SciPy's large-parameter CDF uses its own asymptotic backend; avoid
            # judging it through Blaze's bounded incomplete-gamma iterations.
            boundaries=reference.ppf([.1,.25,.5,.75,.9])
            if not np.all(np.isfinite(boundaries)):
                # Boost's very-large-rate Poisson inverse may return NaN.
                # Pick finite probes independently; the CDF remains the oracle.
                boundaries=np.floor(mean+np.sqrt(variance)*stats.norm.ppf([.1,.25,.5,.75,.9]))
            for boundary in boundaries:
                actual=np.mean(buffer<=boundary);expected=reference.cdf(boundary)
                tolerance=np.sqrt(np.log(10/1e-9)/(2*draws))
                assert abs(actual-expected)<tolerance,(kind,parameters,'sample CDF',boundary,actual,expected)
                checks+=1
    print(f'Discrete distribution differential/property checks passed: {checks}; SciPy reference')

if __name__=='__main__':main()
