# Test Suite and Performance Tools

This directory contains unit tests and performance measurement tools for the cubacpp library.

## Unit Tests

The following test executables use Catch2 and are run automatically via `ctest`:

- `integration_volume_test` - Tests for integration volume transformations
- `integrand_traits_test` - Tests for integrand type trait detection
- `integrand_test` - Tests for integrand wrapper functionality
- `integration_test` - Tests for all integration algorithms (Vegas, Cuhre, Suave, QNG, QAG, CQUAD)

Run all tests with:
```bash
ctest --test-dir build --output-on-failure
```

## Performance Comparison Tools

Three standalone programs measure the performance of CUBA integration algorithms (Cuhre and Vegas) on different test functions. Each program repeatedly integrates a function with progressively tighter error tolerances (halving `epsrel` each iteration) until either the 60-second time limit is reached, the algorithm fails, or `epsrel` reaches 1.0e-12.

### performance_comparison

Measures performance on a 6-dimensional polynomial-logarithmic function:

```
f(u,v,w,x,y,z) = k * (u*v + (w^y * x * y)/(1+u) + z^2)
```

Integrated over the unit hypercube [0,1]^6, normalized to have an exact integral of 1.0.

**Algorithms tested:**
- `cuhre_0` - Cuhre with flags=0 (pseudorandom samples)
- `cuhre_1` - Cuhre with flags=4 (quasirandom/low-discrepancy samples)
- `vegas` - Vegas adaptive Monte Carlo

**Output columns:**
- `alg` - Algorithm name
- `epsrel` - Requested relative error tolerance
- `value` - Computed integral value
- `errorest` - Algorithm's error estimate
- `error` - Actual absolute error vs. exact answer
- `neval` - Number of function evaluations
- `nregions` - Number of subregions used
- `time` - Wall-clock time in milliseconds

### performance_comparison2

Measures performance on a 5-dimensional oscillatory function (Genz test function):

```
f(v,w,x,y,z) = |cos(4v + 5w + 6x + 7y + 8z)| / k
```

Integrated over the unit hypercube [0,1]^5, normalized to have an exact integral of 1.0.

This function tests algorithm behavior on oscillatory integrands. Uses the same algorithms and output format as `performance_comparison`.

### performance_comparison3

Measures performance on a 2-dimensional function with a near-singularity:

```
f(u,v) = k * 4*u^2 / (0.01 + (u - v - 1/3)^2)
```

Integrated over the square [-1,1] × [-1,1], normalized to have an exact integral of 1.0.

The function has a sharp peak when u - v ≈ 1/3, providing a challenging test case for adaptive algorithms. Note that Vegas is allowed 10x more evaluations (1 billion) for this difficult integral.

## Utility Programs

- `two_d_plot` - Generates data for visualizing 2D integration regions

## Running Performance Comparisons

Build and run the performance tools:
```bash
ninja -C build
./build/test/performance_comparison > results1.tsv
./build/test/performance_comparison2 > results2.tsv
./build/test/performance_comparison3 > results3.tsv
```

The output is tab-separated and can be imported into spreadsheet software or plotting tools for analysis.

Note: Performance comparisons should be run with optimized builds (Release mode) for meaningful timing measurements. The default build type is Release.
