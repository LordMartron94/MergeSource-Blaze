#!/usr/bin/env python3
"""Compare Blaze tensor operations, kernels and gradients with PyTorch."""
import argparse
import ctypes as C
from pathlib import Path

import numpy as np
import torch
import torch.nn.functional as F

POINTER = C.POINTER(C.c_double)
WORDS = C.POINTER(C.c_uint32)
RANK = 6


class Tensor(C.Structure):
    _fields_ = [('elements', POINTER), ('rank', C.c_uint32), ('shape', C.c_uint32 * RANK), ('stride', C.c_size_t * RANK)]


def make(array):
    """A view of a contiguous array; the array must stay alive."""
    assert array.flags.c_contiguous and array.dtype == np.float64
    tensor = Tensor()
    tensor.elements = array.ctypes.data_as(POINTER)
    tensor.rank = array.ndim
    for axis in range(array.ndim):
        tensor.shape[axis] = array.shape[axis]
        tensor.stride[axis] = array.strides[axis] // 8
    return tensor


def buffer(array, order='C'):
    return np.array(array, np.float64, order=order)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('library', type=Path)
    library = C.CDLL(str(parser.parse_args().library.resolve()))
    rng = np.random.default_rng(20261212)
    torch.set_default_dtype(torch.float64)
    torch.set_num_threads(1)
    checks = 0
    T = C.POINTER(Tensor)

    def api(name, *arguments, result=C.c_int):
        function = getattr(library, 'blaze_' + name)
        function.restype = result
        function.argtypes = arguments
        return function

    binary = api('tensor_binary_compute', C.c_int, T, T, T)
    binary_gradient = api('tensor_binary_gradient_compute', C.c_int, T, T, T, T, T)
    unary = api('tensor_unary_compute', C.c_int, T, T)
    unary_gradient = api('tensor_unary_gradient_compute', C.c_int, T, T, T, T)
    reduce = api('tensor_reduce_compute', C.c_int, T, T)
    reduce_gradient = api('tensor_reduce_gradient_compute', C.c_int, T, T, T, T)
    matmul = api('tensor_matmul_compute', T, T, T, C.c_void_p)
    matmul_gradient = api('tensor_matmul_gradient_compute', T, T, T, T, T, C.c_void_p)
    permute = api('tensor_permute_view_make', T, WORDS, T)
    softmax = api('network_softmax_compute', T, C.c_int, T)
    softmax_gradient = api('network_softmax_gradient_compute', C.c_int, T, T, T)
    cross_entropy = api('network_cross_entropy_compute', T, WORDS, C.c_double, T, POINTER)
    convolution = api('network_convolution_compute', T, T, C.c_uint32, C.c_uint32, T, C.c_void_p)
    convolution_gradient = api('network_convolution_gradient_compute', T, T, C.c_uint32, C.c_uint32, T, T, T, C.c_void_p)
    pooling = api('network_pooling_compute', C.c_int, T, C.c_uint32, C.c_uint32, T)
    pooling_gradient = api('network_pooling_gradient_compute', C.c_int, T, C.c_uint32, C.c_uint32, T, T)
    normalize = api('network_normalize_compute', T, C.c_double, T)
    normalize_gradient = api('network_normalize_gradient_compute', T, C.c_double, T, T)

    def close(actual, expected, tolerance=1e-10):
        nonlocal checks
        expected = expected.detach().numpy() if isinstance(expected, torch.Tensor) else expected
        np.testing.assert_allclose(actual, expected, rtol=tolerance, atol=tolerance)
        checks += 1

    def leaf(array):
        return torch.tensor(np.array(array), requires_grad=True)

    def random_shape(limit=4):
        return [int(v) for v in rng.integers(1, 5, size=int(rng.integers(1, limit + 1)))]

    def shrink(shape):
        """A shape that broadcasts to the given one."""
        kept = shape[int(rng.integers(0, len(shape))):] if rng.random() < 0.5 else list(shape)
        return [1 if rng.random() < 0.3 else v for v in kept]

    operations = [torch.add, torch.sub, torch.mul, torch.div, torch.maximum, torch.minimum, torch.pow]
    for trial in range(1400):
        operation = trial % 7
        shape = random_shape()
        shapes = [shape, shrink(shape)]
        if rng.random() < 0.5:
            shapes.reverse()
        a, b = (buffer(rng.uniform(0.3, 3, size=s)) for s in shapes)
        result_shape = np.broadcast_shapes(a.shape, b.shape)
        out, upstream = np.zeros(result_shape), buffer(rng.normal(size=result_shape))
        assert binary(operation, make(a), make(b), make(out)) == 0
        x, y = leaf(a), leaf(b)
        expected = operations[operation](x, y)
        close(out, expected)
        expected.backward(torch.tensor(upstream))
        ga, gb = np.zeros_like(a), np.zeros_like(b)
        assert binary_gradient(operation, make(a), make(b), make(upstream), make(ga), make(gb)) == 0
        close(ga, x.grad)
        close(gb, y.grad)

    functions = [torch.neg, torch.abs, torch.exp, torch.log, torch.sqrt, torch.square, torch.sin, torch.cos, torch.tanh,
                 torch.sigmoid, torch.relu, F.gelu, F.softplus]
    for trial in range(650):
        operation = trial % 13
        shape = random_shape()
        positive = operation in (3, 4)
        a = buffer(rng.uniform(0.1, 5, size=shape) if positive else rng.uniform(-6, 6, size=shape))
        out, upstream = np.zeros_like(a), buffer(rng.normal(size=shape))
        assert unary(operation, make(a), make(out)) == 0
        x = leaf(a)
        expected = functions[operation](x)
        close(out, expected)
        expected.backward(torch.tensor(upstream))
        gradient = np.zeros_like(a)
        assert unary_gradient(operation, make(a), make(out), make(upstream), make(gradient)) == 0
        close(gradient, x.grad)
        if len(shape) > 1:  # a permuted view reads the same elements in another order
            axes = rng.permutation(len(shape)).astype(np.uint32)
            turned = Tensor()
            assert permute(make(a), axes.ctypes.data_as(WORDS), turned) == 0
            other = np.zeros(np.transpose(a, axes).shape)
            assert unary(operation, turned, make(other)) == 0
            close(other, np.transpose(out, axes))

    reductions = [torch.sum, torch.mean, torch.amax, torch.amin]
    for trial in range(800):
        operation = trial % 4
        shape = random_shape()
        a = buffer(rng.integers(-3, 4, size=shape) if trial % 3 == 0 else rng.normal(size=shape))  # with ties
        axes = [axis for axis in range(len(shape)) if rng.random() < 0.5] or [len(shape) - 1]
        out_shape = [1 if axis in axes else v for axis, v in enumerate(shape)]
        out, upstream = np.zeros(out_shape), buffer(rng.normal(size=out_shape))
        assert reduce(operation, make(a), make(out)) == 0
        x = leaf(a)
        expected = reductions[operation](x, dim=axes, keepdim=True)
        close(out, expected)
        expected.backward(torch.tensor(upstream))
        gradient = np.zeros_like(a)
        assert reduce_gradient(operation, make(a), make(out), make(upstream), make(gradient)) == 0
        close(gradient, x.grad)

    for trial in range(300):
        batch = random_shape(2) if trial % 2 else []
        m, k, n = (int(v) for v in rng.integers(1, 12 if trial % 10 else 90, size=3))
        a, b = buffer(rng.normal(size=batch + [m, k])), buffer(rng.normal(size=batch + [k, n]))
        out, upstream = np.zeros(batch + [m, n]), buffer(rng.normal(size=batch + [m, n]))
        assert matmul(make(a), make(b), make(out), None) == 0
        x, y = leaf(a), leaf(b)
        expected = x @ y
        close(out, expected, 1e-9)
        expected.backward(torch.tensor(upstream))
        ga, gb = np.zeros_like(a), np.zeros_like(b)
        assert matmul_gradient(make(a), make(b), make(upstream), make(ga), make(gb), None) == 0
        close(ga, x.grad, 1e-9)
        close(gb, y.grad, 1e-9)

    for trial in range(300):
        rows, classes = int(rng.integers(1, 9)), int(rng.integers(1, 9))
        a = buffer(rng.normal(size=(rows, classes)) * (1 if trial % 2 else 40))
        upstream = buffer(rng.normal(size=a.shape))
        for logarithm, function in ((0, F.softmax), (1, F.log_softmax)):
            out = np.zeros_like(a)
            assert softmax(make(a), logarithm, make(out)) == 0
            x = leaf(a)
            expected = function(x, dim=-1)
            close(out, expected)
            expected.backward(torch.tensor(upstream))
            gradient = np.zeros_like(a)
            assert softmax_gradient(logarithm, make(out), make(upstream), make(gradient)) == 0
            close(gradient, x.grad)
        labels = np.ascontiguousarray(rng.integers(classes, size=rows), np.uint32)
        x = leaf(a)
        expected = F.cross_entropy(x, torch.tensor(labels.astype(np.int64)))
        (1.7 * expected).backward()
        gradient, loss = np.zeros_like(a), np.zeros(1)
        assert cross_entropy(make(a), labels.ctypes.data_as(WORDS), 1.7, make(gradient), loss.ctypes.data_as(POINTER)) == 0
        close(loss[0], expected)
        close(gradient, x.grad)

        epsilon = float(rng.choice([1e-5, 0.1]))
        a = buffer(rng.normal(size=(rows, int(rng.integers(2, 20)))) * 3 + 2)
        upstream = buffer(rng.normal(size=a.shape))
        out, gradient = np.zeros_like(a), np.zeros_like(a)
        assert normalize(make(a), epsilon, make(out)) == 0
        x = leaf(a)
        expected = F.layer_norm(x, [a.shape[1]], eps=epsilon)
        close(out, expected)
        expected.backward(torch.tensor(upstream))
        assert normalize_gradient(make(a), epsilon, make(upstream), make(gradient)) == 0
        close(gradient, x.grad, 1e-9)

    for trial in range(300):
        batch, channels, filters = (int(v) for v in rng.integers(1, 4, size=3))
        height, width = (int(v) for v in rng.integers(1, 10, size=2))
        stride, padding = int(rng.integers(1, 4)), int(rng.integers(0, 3))
        kh = int(rng.integers(1, min(5, height + 2 * padding) + 1))
        kw = int(rng.integers(1, min(5, width + 2 * padding) + 1))
        a = buffer(rng.normal(size=(batch, channels, height, width)))
        w = buffer(rng.normal(size=(filters, channels, kh, kw)))
        x, y = leaf(a), leaf(w)
        expected = F.conv2d(x, y, stride=stride, padding=padding)
        out, upstream = np.full(tuple(expected.shape), np.nan), buffer(rng.normal(size=tuple(expected.shape)))
        assert convolution(make(a), make(w), stride, padding, make(out), None) == 0
        close(out, expected)
        expected.backward(torch.tensor(upstream))
        ga, gw = np.zeros_like(a), np.zeros_like(w)
        assert convolution_gradient(make(a), make(w), stride, padding, make(upstream), make(ga), make(gw), None) == 0
        close(ga, x.grad, 1e-9)
        close(gw, y.grad, 1e-9)

        window = int(rng.integers(1, min(height, width, 4) + 1))
        for operation, function in ((2, F.max_pool2d), (1, F.avg_pool2d)):
            x = leaf(a)
            expected = function(x, window, stride)
            out, upstream = np.zeros(tuple(expected.shape)), buffer(rng.normal(size=tuple(expected.shape)))
            assert pooling(operation, make(a), window, stride, make(out)) == 0
            close(out, expected)
            expected.backward(torch.tensor(upstream))
            gradient = np.zeros_like(a)
            assert pooling_gradient(operation, make(a), window, stride, make(upstream), make(gradient)) == 0
            close(gradient, x.grad)

    # Whole models recorded on a tape.
    Value = C.c_uint32
    create = api('tape_create', C.c_void_p, C.c_size_t, C.c_uint32, C.POINTER(C.c_void_p))
    rewind = api('tape_rewind', C.c_void_p, C.c_uint32, result=None)
    record_leaf = api('tape_leaf_record', C.c_void_p, T, C.c_int, result=Value)
    record_binary = api('tape_binary_record', C.c_void_p, C.c_int, Value, Value, result=Value)
    record_unary = api('tape_unary_record', C.c_void_p, C.c_int, Value, result=Value)
    record_matmul = api('tape_matmul_record', C.c_void_p, Value, Value, result=Value)
    record_reduce = api('tape_reduce_record', C.c_void_p, C.c_int, Value, C.c_uint32, result=Value)
    record_reshape = api('tape_reshape_record', C.c_void_p, Value, C.c_uint32, WORDS, result=Value)
    record_entropy = api('tape_cross_entropy_record', C.c_void_p, Value, WORDS, result=Value)
    record_convolution = api('tape_convolution_record', C.c_void_p, Value, Value, C.c_uint32, C.c_uint32, result=Value)
    record_pooling = api('tape_pooling_record', C.c_void_p, C.c_int, Value, C.c_uint32, C.c_uint32, result=Value)
    record_normalize = api('tape_normalize_record', C.c_void_p, Value, C.c_double, result=Value)
    backward = api('tape_backward_run', C.c_void_p, Value)
    gradient_get = api('tape_gradient_get', C.c_void_p, Value, T)
    value_get = api('tape_value_get', C.c_void_p, Value, T)

    memory = (C.c_double * (1 << 20))()
    tape = C.c_void_p()
    assert create(memory, C.sizeof(memory), 256, C.byref(tape)) == 0

    def read(view):
        shape = tuple(view.shape[:view.rank])
        return np.ctypeslib.as_array(view.elements, shape=shape or (1,)).reshape(shape)

    for trial in range(60):
        rewind(tape, 0)
        batch, filters, classes, hidden = 4, int(rng.integers(1, 4)), int(rng.integers(2, 6)), int(rng.integers(2, 9))
        features = filters * 3 * 3
        arrays = [buffer(rng.normal(size=s)) for s in [
            (batch, 2, 8, 8), (filters, 2, 3, 3), (features, hidden), (hidden,), (hidden, classes), (1, classes)]]
        image, kernel, first, bias, second, offset = arrays
        labels = np.ascontiguousarray(rng.integers(classes, size=batch), np.uint32)
        views = [make(a) for a in arrays]
        ids = [record_leaf(tape, v, int(i > 0)) for i, v in enumerate(views)]
        value = record_convolution(tape, ids[0], ids[1], 1, 0)        # 4 x f x 6 x 6
        value = record_unary(tape, 10, value)                         # relu
        value = record_pooling(tape, 2, value, 2, 2)                  # 4 x f x 3 x 3
        flat = np.array([batch, features], np.uint32)
        value = record_reshape(tape, value, 2, flat.ctypes.data_as(WORDS))
        value = record_matmul(tape, value, ids[2])
        value = record_binary(tape, 0, value, ids[3])                 # broadcast bias
        value = record_normalize(tape, value, 1e-5)
        value = record_unary(tape, 11, value)                         # gelu
        value = record_matmul(tape, value, ids[4])
        value = record_binary(tape, 0, value, ids[5])
        loss = record_entropy(tape, value, labels.ctypes.data_as(WORDS))
        penalty = record_reduce(tape, 1, record_unary(tape, 5, ids[4]), 3)
        total = record_binary(tape, 0, loss, record_reshape(tape, penalty, 0, None))
        assert backward(tape, total) == 0

        leaves = [torch.tensor(np.array(a), requires_grad=i > 0) for i, a in enumerate(arrays)]
        image_t, kernel_t, first_t, bias_t, second_t, offset_t = leaves
        out = F.max_pool2d(torch.relu(F.conv2d(image_t, kernel_t)), 2, 2).reshape(batch, features)
        out = F.gelu(F.layer_norm(out @ first_t + bias_t, [hidden], eps=1e-5))
        expected = F.cross_entropy(out @ second_t + offset_t, torch.tensor(labels.astype(np.int64))) + second_t.square().mean()
        expected.backward()
        view = Tensor()
        assert value_get(tape, total, view) == 0
        close(read(view), expected, 1e-9)
        for index in range(1, 6):
            assert gradient_get(tape, ids[index], view) == 0
            close(read(view), leaves[index].grad, 1e-8)

    print(f'Tensor checks passed: {checks}; NumPy {np.__version__}, PyTorch {torch.__version__}')


if __name__ == '__main__':
    main()
