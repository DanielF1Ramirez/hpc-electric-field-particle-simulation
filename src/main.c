#include "simulation.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void print_usage(const char *program_name) {
    fprintf(stderr, "Usage:\n");
    fprintf(stderr, "  %s --scenario <small|medium|extended> [--output-dir <dir>]\n", program_name);
    fprintf(stderr, "  %s --benchmark [--benchmark-repeats <n>] [--output-dir <dir>]\n", program_name);
}

static int parse_unsigned(const char *value, unsigned int *result) {
    char *end = NULL;
    unsigned long parsed = strtoul(value, &end, 10);
    if (value == NULL || *value == '\0' || end == NULL || *end != '\0') {
        return -1;
    }
    *result = (unsigned int)parsed;
    return 0;
}

int main(int argc, char **argv) {
    const char *scenario_name = "small";
    const char *output_dir = "results/manual-run";
    unsigned int benchmark_repeats = 3;
    int benchmark_mode = 0;
    int output_dir_explicit = 0;
    int i;

    for (i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "--scenario") == 0 && i + 1 < argc) {
            scenario_name = argv[++i];
        } else if (strcmp(argv[i], "--output-dir") == 0 && i + 1 < argc) {
            output_dir = argv[++i];
            output_dir_explicit = 1;
        } else if (strcmp(argv[i], "--benchmark") == 0) {
            benchmark_mode = 1;
        } else if (strcmp(argv[i], "--benchmark-repeats") == 0 && i + 1 < argc) {
            if (parse_unsigned(argv[++i], &benchmark_repeats) != 0 || benchmark_repeats == 0) {
                fprintf(stderr, "Invalid benchmark repeat count.\n");
                return 1;
            }
        } else if (strcmp(argv[i], "--help") == 0 || strcmp(argv[i], "-h") == 0) {
            print_usage(argv[0]);
            return 0;
        } else {
            fprintf(stderr, "Unknown argument: %s\n", argv[i]);
            print_usage(argv[0]);
            return 1;
        }
    }

    if (benchmark_mode) {
        if (!output_dir_explicit) {
            output_dir = "results/benchmarks";
        }
        if (run_benchmark_suite(output_dir, benchmark_repeats) != 0) {
            fprintf(stderr, "Benchmark suite failed.\n");
            return 1;
        }
        printf("Benchmark suite completed in %s\n", output_dir);
        return 0;
    }

    {
        SimulationConfig config;
        SimulationMetrics metrics;

        if (load_scenario(scenario_name, &config) != 0) {
            fprintf(stderr, "Unknown scenario: %s\n", scenario_name);
            return 1;
        }

        if (run_single_simulation(&config, output_dir, &metrics) != 0) {
            fprintf(stderr, "Simulation failed.\n");
            return 1;
        }

        printf("Scenario: %s\n", config.scenario_name);
        printf("Steps: %zu\n", config.steps);
        printf("Simulated time: %.6f s\n", metrics.final_time);
        printf("Compute wall time: %.10f s\n", metrics.compute_wall_seconds);
        printf("Average compute step time: %.10f s\n", metrics.average_compute_step_seconds);
        printf("Output written to: %s\n", output_dir);
    }

    return 0;
}
