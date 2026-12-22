# Voronoi diagram benchmark

Build and run the opt-in target from the Blaze source directory after following the [dependency instructions](../README.md#dependencies-and-build):

```sh
cmake -S . -B build/Release -DCMAKE_BUILD_TYPE=Release
cmake --build build/Release --parallel 4 --target blaze_voronoi_diagram_benchmark
build/Release/bin/blaze_voronoi_diagram_benchmark
```

Both methods rasterize the same explicit 2D integer sites with squared
Euclidean distances and the lowest input index breaking ties. The exhaustive
baseline checks every site at every pixel. Adaptive subdivision fills coherent
rectangles and caches corner queries in its output. It includes validation,
output initialization and traversal in the timed region. This benchmark does
not compare with Blaze's unbounded seeded 3D Voronoi/Worley generators, whose
input, feature distribution and output semantics differ.

Each workload warms both methods once, then retains seven paired repetitions
with alternating method order. The program reports each method's median and
their ratio. Allocation, deterministic site generation, complete output-equality
checks and reporting occur outside timing. Release uses Clang 21.1.8, C90,
`-O3 -DNDEBUG`, with Nexus developer assertions, memory debug and tracing off.

A local run on an Intel Core i7-12650H produced:

```text
512 x 512, 1 sites: exhaustive 0.572 ms; adaptive 0.140 ms; ratio 4.07x (7-run medians)
1024 x 1024, 64 sites: exhaustive 66.060 ms; adaptive 6.855 ms; ratio 9.64x (7-run medians)
513 x 257, 128 sites: exhaustive 21.495 ms; adaptive 7.479 ms; ratio 2.87x (7-run medians)
1 x 1024, 16 sites: exhaustive 0.027 ms; adaptive 0.008 ms; ratio 3.29x (7-run medians)
64 x 64, 4096 sites: exhaustive 39.038 ms; adaptive 38.220 ms; ratio 1.02x (7-run medians)

```

A second run after the final compiler fix produced:

```text
512 x 512, 1 sites: exhaustive 1.500 ms; adaptive 0.176 ms; ratio 8.54x (7-run medians)
1024 x 1024, 64 sites: exhaustive 250.899 ms; adaptive 19.510 ms; ratio 12.86x (7-run medians)
513 x 257, 128 sites: exhaustive 42.948 ms; adaptive 12.930 ms; ratio 3.32x (7-run medians)
1 x 1024, 16 sites: exhaustive 0.034 ms; adaptive 0.010 ms; ratio 3.37x (7-run medians)
64 x 64, 4096 sites: exhaustive 22.538 ms; adaptive 29.117 ms; ratio 0.77x (7-run medians)

```

These are local comparisons without CPU affinity/frequency isolation or
confidence bounds. The variation in absolute times is substantial; the two
runs are retained rather than selecting the faster one. Large coherent cells
benefit most. The dense fixture has a site at every pixel: it ranged from
near parity to about 29% longer runtime for adaptive subdivision. The method
retains O(pixels*sites) worst-case distance work and is not a universal
replacement for spatial indexing or a distance transform. Output memory is
four bytes per pixel, plus 1504 bytes of fixed traversal scratch; it allocates
no site-distance cache or per-pixel objects.
