# Release Checklist

Use this checklist before publishing a repository snapshot or GitHub release.

## Functional Checks

- Configure the project with CMake in a clean build directory.
- Build the `particle_sim` executable in `Release`.
- Run the small scenario and confirm `trajectory.csv` and `metrics.csv` are produced.
- Run the benchmark suite and confirm `benchmarks.csv` and `benchmark_summary.txt` are produced.
- Run `scripts/visualize.py` and confirm `trajectory.svg` and `timing_summary.md` are produced.

## Quality Checks

- Run `ctest --test-dir build --output-on-failure`.
- Review the benchmark summary for timing anomalies.
- Confirm that README instructions still match the real commands.
- Confirm that no large generated outputs are staged for commit.

## Publication Checks

- Verify `.gitignore` coverage for generated files and local tooling outputs.
- Verify that `LICENSE`, `CHANGELOG.md`, and `CONTRIBUTING.md` are present.
- Verify that the docs still describe the current numerical method and timing workflow.
