#ifndef SIMULATION_H
#define SIMULATION_H

#include <stddef.h>

typedef struct {
    double x;
    double y;
    double vx;
    double vy;
} ParticleState;

typedef struct {
    double ex;
    double ey;
} ElectricField;

typedef struct {
    const char *scenario_name;
    ParticleState initial_state;
    ElectricField field;
    double charge;
    double mass;
    double dt;
    size_t steps;
    size_t sample_stride;
} SimulationConfig;

typedef struct {
    double final_time;
    ParticleState final_state;
    size_t sample_count;
    double compute_wall_seconds;
    double output_wall_seconds;
    double total_wall_seconds;
    double average_compute_step_seconds;
    double final_speed;
    double displacement;
} SimulationMetrics;

int load_scenario(const char *scenario_name, SimulationConfig *config);
int run_single_simulation(
    const SimulationConfig *config,
    const char *output_dir,
    SimulationMetrics *metrics
);
int run_benchmark_suite(const char *output_dir, unsigned int repeats);

#endif
