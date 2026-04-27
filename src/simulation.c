#include "simulation.h"

#include <errno.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <direct.h>
#include <windows.h>
#define MKDIR(path) _mkdir(path)
#define PATH_SEPARATOR '\\'
#else
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/time.h>
#define MKDIR(path) mkdir(path, 0777)
#define PATH_SEPARATOR '/'
#endif

typedef struct {
    double t;
    ParticleState state;
} TrajectorySample;

static double now_seconds(void) {
#ifdef _WIN32
    static LARGE_INTEGER frequency;
    LARGE_INTEGER counter;

    if (frequency.QuadPart == 0) {
        QueryPerformanceFrequency(&frequency);
    }

    QueryPerformanceCounter(&counter);
    return (double)counter.QuadPart / (double)frequency.QuadPart;
#else
    struct timeval current_time;
    gettimeofday(&current_time, NULL);
    return (double)current_time.tv_sec + (double)current_time.tv_usec / 1000000.0;
#endif
}

static int ensure_directory_recursive(const char *path) {
    char buffer[512];
    size_t length;
    size_t i;

    if (path == NULL || path[0] == '\0') {
        return -1;
    }

    length = strlen(path);
    if (length >= sizeof(buffer)) {
        return -1;
    }

    strcpy(buffer, path);

    for (i = 1; i < length; ++i) {
        if (buffer[i] == '/' || buffer[i] == '\\') {
            char original = buffer[i];
            buffer[i] = '\0';
            if (strlen(buffer) > 0 && MKDIR(buffer) != 0 && errno != EEXIST) {
                return -1;
            }
            buffer[i] = original;
        }
    }

    if (MKDIR(buffer) != 0 && errno != EEXIST) {
        return -1;
    }

    return 0;
}

static int build_path(char *destination, size_t capacity, const char *directory, const char *filename) {
    int written = snprintf(destination, capacity, "%s%c%s", directory, PATH_SEPARATOR, filename);
    if (written < 0 || (size_t)written >= capacity) {
        return -1;
    }
    return 0;
}

static size_t count_samples(size_t steps, size_t sample_stride) {
    size_t stride = sample_stride == 0 ? 1 : sample_stride;
    size_t count = 1;
    size_t step;

    for (step = 1; step <= steps; ++step) {
        if (step % stride == 0 || step == steps) {
            ++count;
        }
    }

    return count;
}

static void compute_displacement_and_speed(const ParticleState *initial_state, const ParticleState *final_state, double *displacement, double *final_speed) {
    double dx = final_state->x - initial_state->x;
    double dy = final_state->y - initial_state->y;
    *displacement = sqrt(dx * dx + dy * dy);
    *final_speed = sqrt(final_state->vx * final_state->vx + final_state->vy * final_state->vy);
}

static int write_trajectory_csv(const char *path, const TrajectorySample *samples, size_t sample_count) {
    FILE *file = fopen(path, "w");
    size_t i;

    if (file == NULL) {
        return -1;
    }

    fprintf(file, "time,x,y,vx,vy\n");
    for (i = 0; i < sample_count; ++i) {
        fprintf(
            file,
            "%.10f,%.10f,%.10f,%.10f,%.10f\n",
            samples[i].t,
            samples[i].state.x,
            samples[i].state.y,
            samples[i].state.vx,
            samples[i].state.vy
        );
    }

    fclose(file);
    return 0;
}

static int write_metrics_csv(const char *path, const SimulationConfig *config, const SimulationMetrics *metrics) {
    FILE *file = fopen(path, "w");

    if (file == NULL) {
        return -1;
    }

    fprintf(file, "scenario,steps,dt,simulated_time,sample_stride,sample_count,compute_wall_seconds,output_wall_seconds,total_wall_seconds,avg_compute_step_seconds,final_x,final_y,final_vx,final_vy,final_speed,displacement\n");
    fprintf(
        file,
        "%s,%zu,%.10f,%.10f,%zu,%zu,%.10f,%.10f,%.10f,%.10f,%.10f,%.10f,%.10f,%.10f,%.10f,%.10f\n",
        config->scenario_name,
        config->steps,
        config->dt,
        metrics->final_time,
        config->sample_stride,
        metrics->sample_count,
        metrics->compute_wall_seconds,
        metrics->output_wall_seconds,
        metrics->total_wall_seconds,
        metrics->average_compute_step_seconds,
        metrics->final_state.x,
        metrics->final_state.y,
        metrics->final_state.vx,
        metrics->final_state.vy,
        metrics->final_speed,
        metrics->displacement
    );

    fclose(file);
    return 0;
}

static int write_benchmark_csv(const char *path, const SimulationConfig *configs, const SimulationMetrics *metrics, unsigned int repeats, size_t scenario_count) {
    FILE *file = fopen(path, "w");
    size_t scenario_index;
    unsigned int repeat_index;

    if (file == NULL) {
        return -1;
    }

    fprintf(file, "scenario,repeat,steps,dt,simulated_time,compute_wall_seconds,output_wall_seconds,total_wall_seconds,avg_compute_step_seconds,final_speed,displacement\n");
    for (scenario_index = 0; scenario_index < scenario_count; ++scenario_index) {
        for (repeat_index = 0; repeat_index < repeats; ++repeat_index) {
            const size_t offset = scenario_index * repeats + repeat_index;
            fprintf(
                file,
                "%s,%u,%zu,%.10f,%.10f,%.10f,%.10f,%.10f,%.10f,%.10f,%.10f\n",
                configs[scenario_index].scenario_name,
                repeat_index + 1,
                configs[scenario_index].steps,
                configs[scenario_index].dt,
                metrics[offset].final_time,
                metrics[offset].compute_wall_seconds,
                metrics[offset].output_wall_seconds,
                metrics[offset].total_wall_seconds,
                metrics[offset].average_compute_step_seconds,
                metrics[offset].final_speed,
                metrics[offset].displacement
            );
        }
    }

    fclose(file);
    return 0;
}

static int write_benchmark_summary(const char *path, const SimulationConfig *configs, const SimulationMetrics *metrics, unsigned int repeats, size_t scenario_count) {
    FILE *file = fopen(path, "w");
    size_t scenario_index;

    if (file == NULL) {
        return -1;
    }

    fprintf(file, "Benchmark summary\n");
    fprintf(file, "=================\n\n");

    for (scenario_index = 0; scenario_index < scenario_count; ++scenario_index) {
        double total_seconds = 0.0;
        double total_step_seconds = 0.0;
        unsigned int repeat_index;

        for (repeat_index = 0; repeat_index < repeats; ++repeat_index) {
            const size_t offset = scenario_index * repeats + repeat_index;
            total_seconds += metrics[offset].compute_wall_seconds;
            total_step_seconds += metrics[offset].average_compute_step_seconds;
        }

        fprintf(file, "Scenario: %s\n", configs[scenario_index].scenario_name);
        fprintf(file, "  repeats: %u\n", repeats);
        fprintf(file, "  steps: %zu\n", configs[scenario_index].steps);
        fprintf(file, "  mean compute wall seconds: %.10f\n", total_seconds / repeats);
        fprintf(file, "  mean compute wall seconds per step: %.10f\n\n", total_step_seconds / repeats);
    }

    fclose(file);
    return 0;
}

static int execute_simulation(const SimulationConfig *config, int write_outputs, const char *output_dir, SimulationMetrics *metrics) {
    const size_t sample_count = count_samples(config->steps, config->sample_stride);
    const size_t sample_stride = config->sample_stride == 0 ? 1 : config->sample_stride;
    TrajectorySample *samples = NULL;
    ParticleState state = config->initial_state;
    const double ax = config->charge * config->field.ex / config->mass;
    const double ay = config->charge * config->field.ey / config->mass;
    size_t sample_index = 0;
    size_t step;
    double total_start = now_seconds();
    double compute_start;
    double compute_end;
    double output_start;
    double output_end;

    if (metrics == NULL) {
        return -1;
    }

    if (write_outputs) {
        samples = (TrajectorySample *)calloc(sample_count, sizeof(TrajectorySample));
        if (samples == NULL) {
            return -1;
        }
        samples[sample_index].t = 0.0;
        samples[sample_index].state = state;
        ++sample_index;
    }

    compute_start = now_seconds();
    for (step = 1; step <= config->steps; ++step) {
        state.x += state.vx * config->dt + 0.5 * ax * config->dt * config->dt;
        state.y += state.vy * config->dt + 0.5 * ay * config->dt * config->dt;
        state.vx += ax * config->dt;
        state.vy += ay * config->dt;

        if (write_outputs && (step % sample_stride == 0 || step == config->steps)) {
            samples[sample_index].t = step * config->dt;
            samples[sample_index].state = state;
            ++sample_index;
        }
    }
    compute_end = now_seconds();

    metrics->final_time = config->steps * config->dt;
    metrics->final_state = state;
    metrics->sample_count = write_outputs ? sample_index : 0;
    metrics->compute_wall_seconds = compute_end - compute_start;
    metrics->average_compute_step_seconds = config->steps > 0
        ? metrics->compute_wall_seconds / (double)config->steps
        : 0.0;

    compute_displacement_and_speed(&config->initial_state, &state, &metrics->displacement, &metrics->final_speed);

    output_start = now_seconds();
    if (write_outputs) {
        char trajectory_path[512];
        char metrics_path[512];

        if (ensure_directory_recursive(output_dir) != 0) {
            free(samples);
            return -1;
        }

        if (build_path(trajectory_path, sizeof(trajectory_path), output_dir, "trajectory.csv") != 0 ||
            build_path(metrics_path, sizeof(metrics_path), output_dir, "metrics.csv") != 0) {
            free(samples);
            return -1;
        }

        if (write_trajectory_csv(trajectory_path, samples, sample_index) != 0 ||
            write_metrics_csv(metrics_path, config, metrics) != 0) {
            free(samples);
            return -1;
        }
    }
    output_end = now_seconds();

    metrics->output_wall_seconds = output_end - output_start;
    metrics->total_wall_seconds = now_seconds() - total_start;

    free(samples);
    return 0;
}

int load_scenario(const char *scenario_name, SimulationConfig *config) {
    if (scenario_name == NULL || config == NULL) {
        return -1;
    }

    if (strcmp(scenario_name, "small") == 0) {
        *config = (SimulationConfig){
            "small",
            {0.0, 0.0, 0.2, 0.0},
            {1.0, 0.4},
            1.0,
            1.0,
            0.001,
            5000,
            20
        };
        return 0;
    }

    if (strcmp(scenario_name, "medium") == 0) {
        *config = (SimulationConfig){
            "medium",
            {0.0, 0.0, 0.2, 0.0},
            {1.0, 0.4},
            1.0,
            1.0,
            0.0005,
            40000,
            100
        };
        return 0;
    }

    if (strcmp(scenario_name, "extended") == 0) {
        *config = (SimulationConfig){
            "extended",
            {0.0, 0.0, 0.2, 0.0},
            {1.0, 0.4},
            1.0,
            1.0,
            0.00025,
            160000,
            400
        };
        return 0;
    }

    return -1;
}

int run_single_simulation(const SimulationConfig *config, const char *output_dir, SimulationMetrics *metrics) {
    return execute_simulation(config, 1, output_dir, metrics);
}

int run_benchmark_suite(const char *output_dir, unsigned int repeats) {
    const char *scenario_names[] = {"small", "medium", "extended"};
    const size_t scenario_count = sizeof(scenario_names) / sizeof(scenario_names[0]);
    SimulationConfig configs[3];
    SimulationMetrics *metrics;
    size_t scenario_index;
    unsigned int repeat_index;
    char benchmark_csv_path[512];
    char benchmark_summary_path[512];

    if (repeats == 0) {
        return -1;
    }

    for (scenario_index = 0; scenario_index < scenario_count; ++scenario_index) {
        if (load_scenario(scenario_names[scenario_index], &configs[scenario_index]) != 0) {
            return -1;
        }
    }

    metrics = (SimulationMetrics *)calloc(scenario_count * repeats, sizeof(SimulationMetrics));
    if (metrics == NULL) {
        return -1;
    }

    for (scenario_index = 0; scenario_index < scenario_count; ++scenario_index) {
        for (repeat_index = 0; repeat_index < repeats; ++repeat_index) {
            const size_t offset = scenario_index * repeats + repeat_index;
            if (execute_simulation(&configs[scenario_index], 0, output_dir, &metrics[offset]) != 0) {
                free(metrics);
                return -1;
            }
        }
    }

    if (ensure_directory_recursive(output_dir) != 0) {
        free(metrics);
        return -1;
    }

    if (build_path(benchmark_csv_path, sizeof(benchmark_csv_path), output_dir, "benchmarks.csv") != 0 ||
        build_path(benchmark_summary_path, sizeof(benchmark_summary_path), output_dir, "benchmark_summary.txt") != 0) {
        free(metrics);
        return -1;
    }

    if (write_benchmark_csv(benchmark_csv_path, configs, metrics, repeats, scenario_count) != 0 ||
        write_benchmark_summary(benchmark_summary_path, configs, metrics, repeats, scenario_count) != 0) {
        free(metrics);
        return -1;
    }

    free(metrics);
    return 0;
}
