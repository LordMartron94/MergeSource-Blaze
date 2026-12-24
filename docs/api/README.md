# Blaze API reference

Generated from the public headers; do not edit.

To read it in a browser, run this from the Library's directory and open the address it prints:

```sh
python3 docs/api/serve.py
```

- [blaze.h](blaze.md)
- [extensions/color/blaze_color.h](blaze_color.md): Blaze colour: values in named colour spaces, converted and compared without losing what the space means.
- [extensions/exact/blaze_exact.h](blaze_exact.md): arithmetic without rounding: integers of any size and fractions.
- [extensions/learning/blaze_learning.h](blaze_learning.md): models fitted to data.
- [extensions/noise/blaze_noise.h](blaze_noise.md): Blaze noise: deterministic scalar fields that can be sampled anywhere and composed.
- [extensions/optimization/blaze_optimization.h](blaze_optimization.md): Blaze optimization: better parameters or the caller's parameters unchanged, never half of an update.
- [extensions/processes/blaze_processes.h](blaze_processes.md): Blaze processes: systems whose next state depends on the states before it.
- [extensions/signal/blaze_signal.h](blaze_signal.md): Fourier transforms, convolution, windows, digital filters and power spectra over arrays of real64.
- [extensions/statistics/blaze_statistics.h](blaze_statistics.md): Blaze statistics: what a body of data says, and distributions over what it could have said.
- [extensions/tensor/blaze_tensor.h](blaze_tensor.md): strided N-dimensional arrays, neural network kernels and reverse mode differentiation over them.
