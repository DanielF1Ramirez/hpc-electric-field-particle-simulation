# Verification Notes

## Intended Verification Flow

The repository is designed to be verified in the following order:

1. Configure with CMake.
2. Build in `Release`.
3. Run `ctest`.
4. Run the small scenario manually.
5. Run the benchmark suite manually.
6. Generate SVG and markdown summaries with the Python post-processing script.

## Required Local Tooling

- CMake
- A C99 compiler
- Python 3
- Git Bash on Windows for `scripts/build.sh`

## Expected Commands

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
./build/particle_sim --scenario small --output-dir results/manual-run
./build/particle_sim --benchmark --benchmark-repeats 3 --output-dir results/benchmarks
python3 scripts/visualize.py --input-dir results/manual-run --benchmark-csv results/benchmarks/benchmarks.csv --output-dir results/figures
```

## Interpretation

If all commands succeed, the repository is considered functionally closed for its current scope:

- the simulation core builds,
- the reference scenario runs,
- timing metrics are emitted,
- benchmark comparisons are reproducible,
- post-processing produces lightweight report assets.

If the commands fail, the failure should be treated as either:

- missing local toolchain,
- build-system issue,
- regression in simulation behavior,
- regression in output format.
