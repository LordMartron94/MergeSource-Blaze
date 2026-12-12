#!/usr/bin/env python3
"""Validate actual Blaze gradient, Adam and minimizers with NumPy, scikit-learn and SciPy."""
import argparse
import ctypes as C
from pathlib import Path
import numpy as np
import scipy
import sklearn
from scipy.optimize import least_squares as scipy_least_squares, minimize as scipy_minimize
from sklearn.neural_network._stochastic_optimizers import AdamOptimizer


def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('library',type=Path);args=p.parse_args()
    lib=C.CDLL(str(args.library.resolve()));checks=0;rng=np.random.default_rng(20261225);pointer=C.POINTER(C.c_double)
    class Descriptor(C.Structure):
        _fields_=[('dimension',C.c_size_t),('first_decay',C.c_double),('second_decay',C.c_double),('epsilon',C.c_double),('steps',C.c_uint64),('workspace_count',C.c_size_t)]
    def data(a):return a.ctypes.data_as(pointer)
    def api(name,restype,*arguments):
        f=getattr(lib,'blaze_optimization_'+name);f.restype=restype;f.argtypes=arguments;return f
    gradient_step=api('gradient_step',C.c_int,pointer,pointer,C.c_size_t,C.c_double,pointer,C.c_size_t)
    create=api('adam_create',C.c_int,C.c_size_t,C.c_double,C.c_double,C.c_double,C.POINTER(C.c_void_p))
    reset=api('adam_reset',None,C.c_void_p);destroy=api('adam_destroy',None,C.c_void_p)
    getter=api('adam_descriptor_get',None,C.c_void_p,C.POINTER(Descriptor))
    moments=api('adam_moments_get',C.c_int,C.c_void_p,pointer,C.c_size_t,pointer,C.c_size_t)
    step=api('adam_step',C.c_int,C.c_void_p,pointer,C.c_size_t,pointer,C.c_size_t,C.c_double,pointer,C.c_size_t)
    def close(actual,expected,rtol=3e-12,atol=3e-14):
        nonlocal checks
        np.testing.assert_allclose(actual,expected,rtol=rtol,atol=atol);checks+=1
    assert gradient_step(None,None,0,.1,None,0)==0;checks+=1
    for n in [1,3,17,1000]:
        for rate in [0,.001,.1,1,2]:
            x=rng.normal(size=n);g=rng.normal(size=n);before=x.copy();workspace=np.empty(n)
            assert gradient_step(data(x),data(g),n,rate,data(workspace),n)==0
            close(x,before-rate*g)
        x=rng.normal(size=n);before=x.copy();g=x
        assert gradient_step(data(x),data(g),n,.1,data(workspace),n)==0;close(x,.9*before)
        shared=rng.normal(size=n+1);x=shared[:n];g=shared[1:];expected=x.copy()-.1*g.copy()
        assert gradient_step(data(x),data(g),n,.1,data(workspace),n)==0;close(x,expected)
        x=rng.normal(size=n);g=rng.normal(size=n);before=x.copy()
        for rate in [-1,np.nan,np.inf]:
            assert gradient_step(data(x),data(g),n,rate,data(workspace),n)==1 and np.array_equal(x,before);checks+=1
        assert gradient_step(data(x),data(g),n,.1,data(workspace),n-1)==7 and np.array_equal(x,before);checks+=1
        assert gradient_step(data(x),data(g),n,.1,data(x),n)==8 and np.array_equal(x,before);checks+=1
        g[-1]=np.nan
        assert gradient_step(data(x),data(g),n,.1,data(workspace),n)==2 and np.array_equal(x,before);checks+=1
    x=np.array([1e308]);g=x.copy();w=np.empty(1)
    assert gradient_step(data(x),data(g),1,2,data(w),1)==0;close(x,[-1e308],rtol=0,atol=0)
    for dimension in [1,3,17]:
        for beta1,beta2,epsilon in [(.9,.999,1e-8),(0,0,1e-8),(.99,.9,1e-3),(np.nextafter(1.,0.),np.nextafter(1.,0.),1e-8)]:
            model=C.c_void_p();assert create(dimension,beta1,beta2,epsilon,C.byref(model))==0
            x=rng.normal(size=dimension);expected=x.copy();sk_x=x.copy();m=np.zeros(dimension);v=np.zeros(dimension);workspace=np.empty(3*dimension)
            reference=AdamOptimizer([sk_x],learning_rate_init=.01,beta_1=beta1,beta_2=beta2,epsilon=epsilon)
            try:
                descriptor=Descriptor();getter(model,C.byref(descriptor))
                assert descriptor.dimension==dimension and descriptor.workspace_count==3*dimension and descriptor.steps==0;checks+=1
                out_m=np.empty(dimension);out_root=np.empty(dimension);assert moments(model,data(out_m),dimension,data(out_root),dimension)==0
                assert np.all(out_m==0) and np.all(out_root==0);checks+=1
                for iteration in range(1,501):
                    gradient=rng.normal(size=dimension);rate=0 if iteration%71==0 else .01/(1+iteration/1000)
                    status=step(model,data(x),dimension,data(gradient),dimension,rate,data(workspace),workspace.size)
                    assert status==0,(dimension,beta1,beta2,iteration,status)
                    m=beta1*m+(1-beta1)*gradient;v=beta2*v+(1-beta2)*gradient*gradient
                    correction1=1 if beta1==0 else -np.expm1(iteration*np.log(beta1))
                    correction2=1 if beta2==0 else -np.expm1(iteration*np.log(beta2))
                    expected-=rate*(m/correction1)/(np.sqrt(v/correction2)+epsilon)
                    close(x,expected)
                    # sklearn's implementation places epsilon before the bias
                    # normalization. Scale that input to match the original Adam
                    # epsilon outside sqrt(v_hat) used by Blaze and this oracle.
                    reference.learning_rate_init=rate;reference.epsilon=epsilon*np.sqrt(correction2)
                    sk_x+=reference._get_updates([gradient])[0]
                    close(x,sk_x,rtol=3e-11,atol=3e-13)
                    if iteration%25==0:
                        assert moments(model,data(out_m),dimension,data(out_root),dimension)==0
                        close(out_m,m);close(out_root,np.sqrt(v));getter(model,C.byref(descriptor));assert descriptor.steps==iteration;checks+=1
                # Later-coordinate failure cannot commit earlier staged entries.
                saved_x=x.copy();saved_m=out_m.copy();saved_root=out_root.copy();g=np.ones(dimension);g[-1]=np.nan
                assert step(model,data(x),dimension,data(g),dimension,.01,data(workspace),workspace.size)==2
                assert np.array_equal(x,saved_x);getter(model,C.byref(descriptor));assert descriptor.steps==500
                assert moments(model,data(out_m),dimension,data(out_root),dimension)==0
                assert np.array_equal(out_m,saved_m) and np.array_equal(out_root,saved_root);checks+=3
                g=np.ones(dimension)
                assert step(model,data(x),dimension,data(g),dimension,.01,data(workspace),workspace.size-1)==7 and np.array_equal(x,saved_x)
                assert step(model,data(x),dimension,data(g),dimension,.01,data(x),workspace.size)==8 and np.array_equal(x,saved_x)
                assert moments(model,data(out_m),dimension,data(out_m),dimension)==8;checks+=3
                reset(model);getter(model,C.byref(descriptor));assert descriptor.steps==0
                assert moments(model,data(out_m),dimension,data(out_root),dimension)==0 and np.all(out_m==0) and np.all(out_root==0)
                assert np.array_equal(x,saved_x);checks+=3
                descriptor.first_decay=0;descriptor.steps=999
                getter(model,C.byref(descriptor));assert descriptor.first_decay==beta1 and descriptor.steps==0;checks+=1
            finally:destroy(model)
    # Root-state range tests: g*g overflows/underflows, yet normalized steps fit.
    for gradient,epsilon,beta1,beta2,expected_direction in [(1e200,1e-8,.9,.999,1.),(1e-200,1e-300,.9,.999,1.),
            (np.finfo(float).max,np.finfo(float).max,0,0,.5),(np.nextafter(0.,1.),np.nextafter(0.,1.),0,0,.5)]:
        model=C.c_void_p();assert create(1,beta1,beta2,epsilon,C.byref(model))==0
        try:
            x=np.zeros(1);g=np.array([gradient]);workspace=np.empty(3)
            assert step(model,data(x),1,data(g),1,.1,data(workspace),3)==0
            close(x,[-.1*expected_direction],rtol=3e-12,atol=0)
        finally:destroy(model)
    model=C.c_void_p();assert create(1,.9,.999,1e-8,C.byref(model))==0
    try:
        x=np.zeros(1);g=np.array([np.nextafter(0.,1.)]);workspace=np.empty(3)
        assert step(model,data(x),1,data(g),1,.1,data(workspace),3)==4 and x[0]==0
        descriptor=Descriptor();getter(model,C.byref(descriptor));assert descriptor.steps==0;checks+=2
    finally:destroy(model)
    for dimension,beta1,beta2,epsilon in [(0,.9,.999,1e-8),(2**64-1,.9,.999,1e-8),(1,1,.999,1e-8),(1,-.1,.999,1e-8),
            (1,.9,1,1e-8),(1,.9,np.nan,1e-8),(1,.9,.999,0),(1,.9,.999,np.inf)]:
        model=C.c_void_p(1234);assert create(dimension,beta1,beta2,epsilon,C.byref(model))==1 and model.value==1234;checks+=1
    checks+=minimizer_checks(lib)+least_squares_checks(lib)
    print(f'Gradient/Adam/minimizer checks passed: {checks}; NumPy {np.__version__}, scikit-learn {sklearn.__version__}, SciPy {scipy.__version__}')

def minimizer_checks(lib):
    """Each method must reach the minimum SciPy finds for a smooth strictly convex function."""
    pointer=C.POINTER(C.c_double);rng=np.random.default_rng(20261212);checks=0
    Objective=C.CFUNCTYPE(C.c_int,pointer,C.c_size_t,pointer,pointer,C.c_void_p)
    Hessian=C.CFUNCTYPE(C.c_int,pointer,C.c_size_t,pointer,C.c_void_p)
    class Problem(C.Structure):
        _fields_=[('objective',Objective),('hessian',Hessian),('user_data',C.c_void_p),('dimension',C.c_size_t)]
    class Options(C.Structure):
        _fields_=[('method',C.c_int),('gradient_tolerance',C.c_double),('step_tolerance',C.c_double),('value_tolerance',C.c_double),
                  ('initial_step',C.c_double),('max_iterations',C.c_size_t),('max_evaluations',C.c_size_t),('memory',C.c_uint32)]
    class Result(C.Structure):
        _fields_=[('value',C.c_double),('gradient_norm',C.c_double),('iterations',C.c_size_t),('evaluations',C.c_size_t),('reason',C.c_int)]
    count_get=lib.blaze_optimization_minimize_workspace_count_get;count_get.restype=C.c_int
    count_get.argtypes=(C.c_size_t,C.POINTER(Options),C.POINTER(C.c_size_t))
    minimize=lib.blaze_optimization_minimize;minimize.restype=C.c_int
    minimize.argtypes=(C.POINTER(Problem),C.POINTER(Options),pointer,pointer,C.c_size_t,C.POINTER(Result))

    for trial in range(60):
        n=int(rng.integers(1,13));rows=int(rng.integers(1,30))
        matrix=rng.normal(size=(rows,n));shift=rng.normal(size=rows);ridge=float(10**rng.uniform(-2,0))
        value=lambda x:float(np.logaddexp(0,matrix@x+shift).sum()+0.5*ridge*x@x)
        slope=lambda x:matrix.T@(1/(1+np.exp(-(matrix@x+shift))))+ridge*x
        def curve(x):
            weight=1/(1+np.exp(-(matrix@x+shift)))
            return (matrix.T*(weight*(1-weight)))@matrix+ridge*np.eye(n)

        @Objective
        def objective(x,count,out_value,out_gradient,_):
            point=np.ctypeslib.as_array(x,(count,));out_value[0]=value(point)
            if out_gradient:np.ctypeslib.as_array(out_gradient,(count,))[:]=slope(point)
            return 0

        @Hessian
        def hessian(x,count,out_hessian,_):
            np.ctypeslib.as_array(out_hessian,(count,count))[:]=curve(np.ctypeslib.as_array(x,(count,)))
            return 0

        start=rng.normal(size=n)*3
        expected=scipy_minimize(value,start,jac=slope,hess=curve,method='trust-exact',options={'gtol':1e-10}).x
        for method in range(5):
            if method==4 and n>6:continue
            options=Options(method,1e-8,1e-9 if method==4 else 0,1e-13,0.5,200000,1000000,8)
            required=C.c_size_t();assert count_get(n,C.byref(options),C.byref(required))==0
            workspace=(C.c_double*required.value)();x=start.copy();result=Result();problem=Problem(objective,hessian,None,n)
            status=minimize(C.byref(problem),C.byref(options),x.ctypes.data_as(pointer),workspace,required.value,C.byref(result))
            # Near the minimum the value stops changing before the gradient reaches the tolerance.
            assert status in (0,4),(trial,method,status,result.reason)
            np.testing.assert_allclose(x,expected,rtol=0,atol=1e-4/np.sqrt(ridge));checks+=1
            assert result.value<=value(expected)+1e-9*max(1,abs(value(expected))),(trial,method,result.value,value(expected));checks+=1
    return checks


def least_squares_checks(lib):
    """Both methods must reach the cost SciPy reaches on random exponential fits."""
    pointer=C.POINTER(C.c_double);rng=np.random.default_rng(77);checks=0
    Residuals=C.CFUNCTYPE(C.c_int,pointer,C.c_size_t,pointer,pointer,C.c_size_t,C.c_void_p)
    class Problem(C.Structure):
        _fields_=[('residuals',Residuals),('user_data',C.c_void_p),('dimension',C.c_size_t),('residual_count',C.c_size_t)]
    class Options(C.Structure):
        _fields_=[('method',C.c_int),('gradient_tolerance',C.c_double),('step_tolerance',C.c_double),('initial_damping',C.c_double),
                  ('max_iterations',C.c_size_t),('max_evaluations',C.c_size_t)]
    class Result(C.Structure):
        _fields_=[('value',C.c_double),('gradient_norm',C.c_double),('iterations',C.c_size_t),('evaluations',C.c_size_t),('reason',C.c_int)]
    count_get=lib.blaze_optimization_least_squares_workspace_count_get;count_get.restype=C.c_int
    count_get.argtypes=(C.c_size_t,C.c_size_t,C.POINTER(C.c_size_t))
    solve=lib.blaze_optimization_least_squares_solve;solve.restype=C.c_int
    solve.argtypes=(C.POINTER(Problem),C.POINTER(Options),pointer,pointer,C.c_size_t,C.POINTER(Result))

    for trial in range(200):
        m=int(rng.integers(6,60));time=np.sort(rng.uniform(0,3,m))
        truth=np.array([rng.uniform(1,4),-rng.uniform(0.3,2),rng.uniform(-1,1)])
        observed=truth[0]*np.exp(truth[1]*time)+truth[2]+rng.normal(0,0.01,m)
        model=lambda x:x[0]*np.exp(x[1]*time)+x[2]-observed
        jacobian=lambda x:np.stack([np.exp(x[1]*time),x[0]*time*np.exp(x[1]*time),np.ones(m)],axis=1)

        @Residuals
        def residuals(x,n,out_residuals,out_jacobian,count,_):
            point=np.ctypeslib.as_array(x,(n,));np.ctypeslib.as_array(out_residuals,(count,))[:]=model(point)
            if out_jacobian:np.ctypeslib.as_array(out_jacobian,(count,n))[:]=jacobian(point)
            return 0

        start=truth+rng.normal(0,0.2,3)
        expected=scipy_least_squares(model,start,jac=jacobian,method='lm',ftol=1e-15,xtol=1e-15,gtol=1e-15)
        for method in (0,1):
            required=C.c_size_t();assert count_get(3,m,C.byref(required))==0
            workspace=(C.c_double*required.value)();x=start.copy();result=Result();problem=Problem(residuals,None,3,m)
            options=Options(method,1e-9,1e-12,1e-3,500,5000)
            status=solve(C.byref(problem),C.byref(options),x.ctypes.data_as(pointer),workspace,required.value,C.byref(result))
            assert status in (0,4),(trial,method,status,result.reason)
            assert result.value<=expected.cost*(1+1e-8)+1e-15,(trial,method,result.value,expected.cost);checks+=1
            np.testing.assert_allclose(result.value,0.5*np.sum(model(x)**2),rtol=1e-12);checks+=1
    return checks


if __name__=='__main__':main()
