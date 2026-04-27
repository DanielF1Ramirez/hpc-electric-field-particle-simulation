# HPC Electric Field Particle Simulation

Professional scientific computing repository for simulating a charged particle in a 2D uniform electric field. The project is intentionally small, reproducible, and measurable: it focuses on a clear numerical workflow, lightweight outputs, and timing comparisons that make performance tradeoffs explicit.

## Project Goals

- Simulate the motion of a single charged particle in a 2D electric field.
- Keep the runtime architecture simple and low-overhead.
- Measure wall-clock performance alongside physical outputs.
- Provide a reproducible build, run, benchmark, and visualization workflow.
- Package the repository for a professional GitHub delivery.

## Physical Model

The particle obeys:

\[
m \frac{d\mathbf{v}}{dt} = q \mathbf{E}, \qquad \frac{d\mathbf{x}}{dt} = \mathbf{v}
\]

with a constant 2D electric field:

\[
\mathbf{E} = (E_x, E_y)
\]

This repository uses a velocity-Verlet style update. For a constant electric field, the acceleration is constant, the implementation remains inexpensive, and the method stays numerically robust for the benchmark scenarios included here.

## Repository Layout

- `include/`: public headers for the simulation core.
- `src/`: simulation executable and numerical implementation.
- `scripts/`: build and post-processing helpers.
- `tests/`: output validation and smoke-test assets.
- `docs/`: technical notes on the model, method, and performance workflow.
- `data/`: small reproducible input assets or explanations of why external input is unnecessary.
- `results/`: generated lightweight outputs such as CSV files, SVG figures, and timing summaries.

## Build Requirements

- CMake 3.20 or newer
- A C compiler with C99 support
- Git Bash for `scripts/build.sh` on Windows
- Python 3 for `scripts/visualize.py`

## Build

### Git Bash or Unix shell

```bash
bash scripts/build.sh
```

### Manual CMake

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

On Windows with the default CMake generator, the executable may be `build/Release/particle_sim.exe` instead of `build/particle_sim`.

## Run a Single Scenario

```bash
./build/particle_sim --scenario small --output-dir results/manual-run
```

Generated files:

- `trajectory.csv`: sampled particle states.
- `metrics.csv`: physical and timing metrics for the run.

## Run the Benchmark Suite

```bash
./build/particle_sim --benchmark --benchmark-repeats 3 --output-dir results/benchmarks
```

Generated files:

- `benchmarks.csv`: one row per benchmark repetition and scenario.
- `benchmark_summary.txt`: aggregate timing summary.

Recommended interpretation:

- compare `avg_compute_step_seconds` first,
- compare total wall time second,
- keep the build type fixed when comparing revisions.

## Generate Lightweight Figures

```bash
python3 scripts/visualize.py \
  --input-dir results/manual-run \
  --benchmark-csv results/benchmarks/benchmarks.csv \
  --output-dir results/figures
```

Generated files:

- `trajectory.svg`: trajectory plot without external plotting dependencies.
- `timing_summary.md`: markdown timing table for reports or README updates.

## Available Scenarios

- `small`: fast smoke test for local validation and CI.
- `medium`: longer run for stable timing inspection.
- `extended`: larger controlled run for benchmark comparisons.

All scenarios are deterministic and embedded in the executable, so the core workflow does not depend on external input files.

## Testing

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
```

The test suite covers:

- executable smoke run,
- output file existence and headers,
- benchmark file generation,
- visualization script execution when Python is available to CMake.

For a full release-oriented verification pass, run:

```bash
bash scripts/validate_release.sh
```

## Performance Measurement Strategy

The repository records:

- total simulated time,
- number of time steps,
- compute wall-clock time,
- output wall-clock time,
- total wall-clock time,
- average compute time per step.

Performance comparisons are always based on the same numerical kernel. The workflow avoids hidden abstraction layers and keeps the integration loop free of per-step allocations so timing results remain interpretable.

## Release Readiness Checklist

- Build passes with CMake.
- Benchmark suite produces `benchmarks.csv`.
- Visualization script produces SVG and markdown summaries.
- README, docs, CI, and contribution guidelines stay aligned with the implementation.

Use [docs/release_checklist.md](docs/release_checklist.md) before publishing and [docs/verification.md](docs/verification.md) when validating a clean environment.

## Limitations

- The electric field is uniform and constant in time.
- The repository targets one particle, not a many-body plasma solver.
- Performance metrics depend on hardware, compiler, and build type.

See [docs/model_and_method.md](docs/model_and_method.md) and [docs/performance.md](docs/performance.md) for the technical details behind the method and the timing workflow.
