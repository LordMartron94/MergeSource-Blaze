#!/usr/bin/env python3
"""Compare Blaze signal processing with NumPy and SciPy."""
import argparse
import ctypes as C
from pathlib import Path

import numpy as np
import scipy
from scipy import signal

POINTER = C.POINTER(C.c_double)


class Section(C.Structure):
    _fields_ = [(name, C.c_double) for name in ('b0', 'b1', 'b2', 'a0', 'a1', 'a2')]


def data(array):
    return array.ctypes.data_as(POINTER)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('library', type=Path)
    library = C.CDLL(str(parser.parse_args().library.resolve()))
    rng = np.random.default_rng(20261212)
    checks = 0

    def api(name, *arguments, result=C.c_int):
        function = getattr(library, 'blaze_' + name)
        function.restype = result
        function.argtypes = arguments
        return function

    plan_bytes = api('fourier_plan_bytes_get', C.c_int, C.c_size_t, result=C.c_size_t)
    plan_create = api('fourier_plan_create', C.c_void_p, C.c_size_t, C.c_int, C.c_size_t, C.POINTER(C.c_void_p))
    scratch_count = api('fourier_scratch_count_get', C.c_void_p, result=C.c_size_t)
    transform = api('fourier_complex_transform', C.c_void_p, C.c_void_p, C.c_void_p, C.c_void_p, C.c_int)
    real_transform = api('fourier_real_transform', C.c_void_p, POINTER, C.c_void_p, C.c_void_p)
    real_invert = api('fourier_real_invert', C.c_void_p, C.c_void_p, POINTER, C.c_void_p)
    convolve_size = api('convolution_size_get', C.c_size_t, C.c_size_t, C.c_int, result=C.c_size_t)
    convolve_need = api('convolution_workspace_count_get', C.c_size_t, C.c_size_t, result=C.c_size_t)
    convolve = api('convolution_sequence_compute', POINTER, C.c_size_t, POINTER, C.c_size_t, C.c_int, POINTER, POINTER, C.c_size_t)
    correlate = api('convolution_sequence_correlate', POINTER, C.c_size_t, POINTER, C.c_size_t, C.c_int, POINTER, POINTER, POINTER, C.c_size_t)
    window_values = api('window_values_compute', C.c_int, C.c_double, C.c_size_t, C.c_int, POINTER)
    fir_design = api('filter_fir_design', C.c_int, C.c_double, C.c_double, POINTER, C.c_size_t, POINTER)
    fir_apply = api('filter_fir_apply', POINTER, C.c_size_t, POINTER, POINTER, C.c_size_t, POINTER)
    sections_apply = api('filter_sections_apply', C.POINTER(Section), C.c_size_t, POINTER, POINTER, C.c_size_t, POINTER)
    butterworth = api('filter_butterworth_design', C.c_int, C.c_uint32, C.c_double, C.c_double, C.POINTER(Section), C.c_size_t, C.POINTER(C.c_size_t))
    spectrum_need = api('spectrum_workspace_count_get', C.c_void_p, result=C.c_size_t)
    spectrum = api('spectrum_power_estimate', C.c_void_p, POINTER, C.c_size_t, POINTER, C.c_size_t, C.c_double, POINTER, C.c_size_t, POINTER)

    def close(actual, expected, tolerance=1e-11):
        nonlocal checks
        scale = max(1.0, float(np.max(np.abs(expected)))) if np.size(expected) else 1.0
        np.testing.assert_allclose(actual, expected, rtol=0, atol=tolerance * scale)
        checks += 1

    def make_plan(kind, length):
        memory = np.zeros(plan_bytes(kind, length) // 8 + 1)
        plan = C.c_void_p()
        assert plan_create(memory.ctypes.data_as(C.c_void_p), memory.nbytes, kind, length, C.byref(plan)) == 0
        return plan, memory

    def raw(array):
        return array.ctypes.data_as(C.c_void_p)

    lengths = list(range(1, 260)) + [512, 625, 729, 1000, 1009, 1024, 2018, 2401, 4096, 10007, 15015, 30030, 65536, 100000, 131071]
    for length in lengths:
        x = rng.normal(size=length) + 1j * rng.normal(size=length)
        plan, memory = make_plan(0, length)
        scratch = np.zeros(scratch_count(plan), np.complex128)
        out = np.zeros(length, np.complex128)
        assert transform(plan, raw(x), raw(out), raw(scratch), 0) == 0
        close(out, np.fft.fft(x))
        assert transform(plan, raw(x), raw(out), raw(scratch), 1) == 0
        close(out, np.fft.ifft(x))
        assert transform(plan, raw(out), raw(out), raw(scratch), 0) == 0  # in place
        close(out, x)

        r = np.ascontiguousarray(x.real)
        plan, memory = make_plan(1, length)
        scratch = np.zeros(scratch_count(plan), np.complex128)
        half = np.zeros(length // 2 + 1, np.complex128)
        assert real_transform(plan, data(r), raw(half), raw(scratch)) == 0
        close(half, np.fft.rfft(r))
        spectrum_in = rng.normal(size=half.size) + 1j * rng.normal(size=half.size)
        back = np.zeros(length)
        assert real_invert(plan, raw(spectrum_in), data(back), raw(scratch)) == 0
        close(back, np.fft.irfft(spectrum_in, n=length))

    modes = ['full', 'same', 'valid']
    for trial in range(600):
        limit = 40 if trial % 4 else 4000
        a, b = rng.normal(size=int(rng.integers(1, limit))), rng.normal(size=int(rng.integers(1, limit)))
        mode = trial % 3
        size = convolve_size(a.size, b.size, mode)
        out = np.zeros(size)
        need = convolve_need(a.size, b.size)
        work = np.zeros(max(need, 1))
        assert convolve(data(a), a.size, data(b), b.size, mode, data(out), data(work) if need else None, need) == 0
        if mode == 2 and a.size < b.size:
            expected = signal.convolve(b, a, mode='valid', method='direct')
        else:
            expected = signal.convolve(a, b, mode=modes[mode], method='direct')
        close(out, expected)
        reversed_b = np.zeros(b.size)
        assert correlate(data(a), a.size, data(b), b.size, mode, data(out), data(reversed_b), data(work) if need else None, need) == 0
        flipped = np.ascontiguousarray(b[::-1])
        if mode == 2 and a.size < b.size:
            expected = signal.convolve(flipped, a, mode='valid', method='direct')
        else:
            expected = signal.convolve(a, flipped, mode=modes[mode], method='direct')
        close(out, expected)

    names = {0: 'boxcar', 1: 'bartlett', 2: 'hann', 3: 'hamming', 4: 'blackman', 5: 'blackmanharris', 6: 'kaiser'}
    for count in list(range(1, 40)) + [255, 256]:
        for kind, name in names.items():
            for periodic in (0, 1):
                beta = float(rng.uniform(0, 14))
                out = np.zeros(count)
                assert window_values(kind, beta, count, periodic, data(out)) == 0
                spec = (name, beta) if kind == 6 else name
                close(out, signal.get_window(spec, count, fftbins=bool(periodic)), 1e-12)

    bands = {0: 'lowpass', 1: 'highpass', 2: 'bandpass', 3: 'bandstop'}
    for trial in range(400):
        band = trial % 4
        count = int(rng.integers(2, 80))
        if band in (1, 3):
            count |= 1
        low = float(rng.uniform(0.02, 0.6))
        high = float(rng.uniform(low + 0.05, 0.98))
        window = signal.get_window('hamming', count, fftbins=False)
        taps = np.zeros(count)
        assert fir_design(band, low, high, data(window), count, data(taps)) == 0
        cutoff = [low, high] if band > 1 else low
        close(taps, signal.firwin(count, cutoff, window='hamming', pass_zero=bands[band]))

        x = rng.normal(size=int(rng.integers(1, 300)))
        out = np.zeros_like(x)
        assert fir_apply(data(taps), count, None, data(x), x.size, data(out)) == 0
        close(out, signal.lfilter(taps, 1, x))
        history = np.zeros(max(count - 1, 1))
        out, done = np.zeros_like(x), 0
        while done < x.size:  # in random blocks
            block = min(int(rng.integers(1, 60)), x.size - done)
            piece = np.ascontiguousarray(x[done:done + block])
            part = np.zeros(block)
            assert fir_apply(data(taps), count, data(history), data(piece), block, data(part)) == 0
            out[done:done + block] = part
            done += block
        close(out, signal.lfilter(taps, 1, x))

    for trial in range(600):
        band = trial % 4
        order = int(rng.integers(1, 13))
        low = float(rng.uniform(0.05, 0.6))
        high = float(rng.uniform(low + 0.08, 0.95))
        sections = (Section * 40)()
        count = C.c_size_t()
        assert butterworth(band, order, low, high, sections, 40, C.byref(count)) == 0
        count = count.value
        ours = np.array([[getattr(s, f) for f, _ in Section._fields_] for s in sections[:count]])
        cutoff = [low, high] if band > 1 else low
        theirs = signal.butter(order, cutoff, btype=bands[band], output='sos')
        assert count == theirs.shape[0]
        frequencies = np.linspace(0, np.pi, 200)
        close(signal.sosfreqz(ours, frequencies)[1], signal.sosfreqz(theirs, frequencies)[1], 1e-8)
        impulse_poles = np.abs(np.concatenate([np.roots(row[3:]) for row in ours]))
        assert impulse_poles.max() < 1
        x = rng.normal(size=200)
        out, state = np.zeros_like(x), np.zeros(2 * count)
        assert sections_apply(sections, count, data(state), data(x), x.size, data(out)) == 0
        expected, final = signal.sosfilt(ours, x, zi=np.zeros((count, 2)))
        close(out, expected)
        close(state, final.ravel())

    for trial in range(200):
        segment = int(rng.integers(2, 200))
        overlap = int(rng.integers(0, segment))
        x = rng.normal(size=segment + int(rng.integers(0, 2000))) + rng.normal()
        window = signal.get_window('hann' if segment > 2 else 'boxcar', segment)
        rate = float(rng.uniform(0.5, 1000))
        plan, memory = make_plan(1, segment)
        work, out = np.zeros(spectrum_need(plan)), np.zeros(segment // 2 + 1)
        assert spectrum(plan, data(x), x.size, data(window), overlap, rate, data(work), work.size, data(out)) == 0
        _, expected = signal.welch(x, fs=rate, window=window, noverlap=overlap, detrend='constant')
        close(out, expected)

    print(f'Signal checks passed: {checks}; NumPy {np.__version__}, SciPy {scipy.__version__}')


if __name__ == '__main__':
    main()
