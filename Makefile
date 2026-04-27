BUILD_DIR ?= build
BUILD_TYPE ?= Release

.PHONY: configure build test run benchmark visualize clean

configure:
	cmake -S . -B $(BUILD_DIR) -DCMAKE_BUILD_TYPE=$(BUILD_TYPE)

build: configure
	cmake --build $(BUILD_DIR) --config $(BUILD_TYPE)

test: build
	ctest --test-dir $(BUILD_DIR) --output-on-failure -C $(BUILD_TYPE)

run: build
	./$(BUILD_DIR)/particle_sim --scenario small --output-dir results/manual-run

benchmark: build
	./$(BUILD_DIR)/particle_sim --benchmark --benchmark-repeats 3 --output-dir results/benchmarks

visualize:
	python3 scripts/visualize.py --input-dir results/manual-run --benchmark-csv results/benchmarks/benchmarks.csv --output-dir results/figures

clean:
	cmake -E rm -rf $(BUILD_DIR)
