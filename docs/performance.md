# Performance And Timing Methodology

## Why Timing Is Part Of The Delivery

This repository is intended as a professional HPC-oriented delivery, so execution time must be visible and comparable. A build that only "works" is not sufficient; the workflow must show how the method and architecture behave under controlled scenarios.

## Metrics Recorded

Each run records:

- simulated time,
- number of steps,
- sampled output count,
- compute wall-clock seconds,
- output wall-clock seconds,
- total wall-clock seconds,
- average compute wall-clock seconds per step.

## Scenarios

The benchmark suite uses three embedded scenarios:

- `small`: CI-safe smoke benchmark.
- `medium`: more stable local benchmark.
- `extended`: larger controlled benchmark for timing comparison.

These scenarios use the same physical model but different step counts. This makes it possible to compare how runtime scales while keeping the implementation unchanged.

## Measurement Rules

- Use `Release` builds for representative timings.
- Keep the benchmark scenarios fixed when comparing revisions.
- Re-run benchmarks on the same machine before claiming a regression or improvement.
- Compare average compute time per step before comparing total time alone.
- Treat file output time separately from numerical kernel time.

## Debug Versus Release

The repository supports both configurations through CMake:

- `Debug`: useful for development, diagnostics, and stepping through the code.
- `Release`: required for meaningful benchmark comparisons.

The expected professional workflow is:

1. Validate correctness in `Debug` if needed.
2. Rebuild in `Release`.
3. Run the benchmark suite.
4. Generate the timing summary.

## Interpreting Results

If a change reduces total time but increases compute time per step, investigate whether the difference comes from:

- reduced output volume,
- altered sampling behavior,
- different build configuration,
- measurement noise.

Only treat a change as a real numerical-kernel improvement when the benchmark suite shows a consistent reduction in compute time per step under the same scenario and build type.
