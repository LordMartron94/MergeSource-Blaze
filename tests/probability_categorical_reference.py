#!/usr/bin/env python3
"""Check owned uint64 categorical laws and actual sampler frequencies."""
import argparse
import ctypes as C
from pathlib import Path
import numpy as np


def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('library',type=Path);p.add_argument('--bridge',type=Path,required=True);args=p.parse_args()
    lib=C.CDLL(str(args.library.resolve()));bridge=C.CDLL(str(args.bridge.resolve()));checks=0
    class Descriptor(C.Structure):_fields_=[('count',C.c_size_t),('total_weight',C.c_uint64)]
    class Item(C.Structure):_fields_=[('weight',C.c_uint64),('probability',C.c_double)]
    create=lib.blaze_probability_categorical_create;create.argtypes=[C.POINTER(C.c_uint64),C.c_size_t,C.POINTER(C.c_void_p)];create.restype=C.c_int
    setter=lib.blaze_probability_categorical_weight_set;setter.argtypes=[C.c_void_p,C.c_size_t,C.c_uint64];setter.restype=C.c_int
    getter=lib.blaze_probability_categorical_item_get;getter.argtypes=[C.c_void_p,C.c_size_t,C.POINTER(Item)];getter.restype=C.c_int
    descriptor_get=lib.blaze_probability_categorical_descriptor_get;descriptor_get.argtypes=[C.c_void_p,C.POINTER(Descriptor)]
    destroy=lib.blaze_probability_categorical_destroy;destroy.argtypes=[C.c_void_p]
    sample=bridge.blaze_probability_reference_categorical_samples;sample.argtypes=[C.POINTER(C.c_uint64),C.c_size_t,C.c_uint64,C.c_uint32,C.POINTER(C.c_size_t),C.POINTER(C.c_uint32)];sample.restype=C.c_int32
    rng=np.random.default_rng(20261222)
    models=[[50,0,30,20],[0,0,1],[1],[2**64-1],[1,2**64-2],[2**63,2**63-1],list(rng.integers(0,1000,512,dtype=np.uint64))]
    for number,weights in enumerate(models):
        data=np.asarray(weights,dtype=np.uint64);original=[int(x) for x in data];total=sum(original);model=C.c_void_p()
        assert create(data.ctypes.data_as(C.POINTER(C.c_uint64)),data.size,C.byref(model))==0
        try:
            data.fill(0)
            descriptor=Descriptor();descriptor_get(model,C.byref(descriptor))
            assert descriptor.count==len(weights) and descriptor.total_weight==total;checks+=1
            for i,weight in enumerate(original):
                item=Item();assert getter(model,i,C.byref(item))==0
                assert item.weight==weight
                np.testing.assert_allclose(item.probability,weight/total,rtol=3e-16,atol=0);checks+=2
            assert getter(model,len(weights),C.byref(Item()))==1;checks+=1
            # A failed mutation leaves exact total and every item intact.
            if total>original[0]:
                assert setter(model,0,2**64-1)==1
                descriptor_get(model,C.byref(descriptor));assert descriptor.total_weight==total;checks+=2
            assert setter(model,len(weights),0)==1;checks+=1
            replacement=7 if total-original[0]<=2**64-1-7 else 0
            assert setter(model,0,replacement)==0
            descriptor_get(model,C.byref(descriptor));assert descriptor.total_weight==total-original[0]+replacement;checks+=2
            current=original.copy();current[0]=replacement
            positive=[i for i,w in enumerate(current) if w]
            if len(positive)==1:
                i=positive[0]
                assert setter(model,i,0)==1
                item=Item();assert getter(model,i,C.byref(item))==0
                assert item.weight==current[i] and item.probability==1;checks+=3
        finally:destroy(model)
        data=np.array(original,dtype=np.uint64);draws=50000;out=np.empty(draws,dtype=np.uintp);written=C.c_uint32()
        assert sample(data.ctypes.data_as(C.POINTER(C.c_uint64)),data.size,2200+number,draws,out.ctypes.data_as(C.POINTER(C.c_size_t)),C.byref(written))==0
        assert written.value==draws and np.all(out<data.size)
        replay=np.empty(draws,dtype=np.uintp)
        assert sample(data.ctypes.data_as(C.POINTER(C.c_uint64)),data.size,2200+number,draws,replay.ctypes.data_as(C.POINTER(C.c_size_t)),C.byref(written))==0
        assert np.array_equal(out,replay);checks+=1
        histogram=np.bincount(out.astype(np.intp),minlength=data.size)
        assert np.all(histogram[data==0]==0);checks+=3
        # Fixed partition groups keep a meaningful mass in large-category tests.
        for group in np.array_split(np.arange(data.size),min(8,data.size)):
            expected=sum(original[int(i)] for i in group)/total
            actual=histogram[group].sum()/draws
            bound=np.sqrt(np.log(16/1e-10)/(2*draws))
            assert abs(actual-expected)<bound,(weights,group,actual,expected)
            checks+=1
    for weights in [[],[0],[0,0],[2**64-1,1]]:
        data=np.array(weights,dtype=np.uint64);model=C.c_void_p(1234)
        assert create(data.ctypes.data_as(C.POINTER(C.c_uint64)),data.size,C.byref(model))==1 and model.value==1234;checks+=1
    print(f'Categorical differential/property/statistical checks passed: {checks}; NumPy {np.__version__}')

if __name__=='__main__':main()
