#!/usr/bin/env bash
set -euo pipefail

BUILD_DIR="${1:-build}"
BUILD_TYPE="${BUILD_TYPE:-Release}"

cmake -S . -B "${BUILD_DIR}" -DCMAKE_BUILD_TYPE="${BUILD_TYPE}"
cmake --build "${BUILD_DIR}" --config "${BUILD_TYPE}"
ctest --test-dir "${BUILD_DIR}" --output-on-failure -C "${BUILD_TYPE}"

EXECUTABLE="${BUILD_DIR}/particle_sim"
if [[ -f "${BUILD_DIR}/Release/particle_sim.exe" ]]; then
  EXECUTABLE="${BUILD_DIR}/Release/particle_sim.exe"
elif [[ -f "${BUILD_DIR}/particle_sim.exe" ]]; then
  EXECUTABLE="${BUILD_DIR}/particle_sim.exe"
fi

"${EXECUTABLE}" --scenario small --output-dir results/manual-run
"${EXECUTABLE}" --benchmark --benchmark-repeats 3 --output-dir results/benchmarks
python3 scripts/visualize.py --input-dir results/manual-run --benchmark-csv results/benchmarks/benchmarks.csv --output-dir results/generated

echo "Release verification completed."
