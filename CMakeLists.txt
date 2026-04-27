cmake_minimum_required(VERSION 3.20)

project(
    hpc_electric_field_particle_simulation
    VERSION 1.0.0
    DESCRIPTION "2D particle dynamics in a uniform electric field"
    LANGUAGES C
)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

option(BUILD_TESTING "Enable tests" ON)

add_executable(
    particle_sim
    src/main.c
    src/simulation.c
)

target_include_directories(particle_sim PRIVATE include)

if(MSVC)
    target_compile_options(particle_sim PRIVATE /W4)
else()
    target_compile_options(particle_sim PRIVATE -Wall -Wextra -Wpedantic)
    target_link_libraries(particle_sim PRIVATE m)
endif()

include(CTest)

if(BUILD_TESTING)
    add_test(
        NAME run_small_scenario
        COMMAND particle_sim
            --scenario small
            --output-dir ${CMAKE_BINARY_DIR}/test-output/small
    )

    add_test(
        NAME verify_small_outputs
        COMMAND ${CMAKE_COMMAND}
            -DDIR=${CMAKE_BINARY_DIR}/test-output/small
            -P ${CMAKE_CURRENT_SOURCE_DIR}/tests/check_outputs.cmake
    )
    set_tests_properties(verify_small_outputs PROPERTIES DEPENDS run_small_scenario)

    add_test(
        NAME run_benchmark_suite
        COMMAND particle_sim
            --benchmark
            --benchmark-repeats 2
            --output-dir ${CMAKE_BINARY_DIR}/test-output/benchmarks
    )

    add_test(
        NAME verify_benchmark_outputs
        COMMAND ${CMAKE_COMMAND}
            -DDIR=${CMAKE_BINARY_DIR}/test-output/benchmarks
            -DMODE=benchmark
            -P ${CMAKE_CURRENT_SOURCE_DIR}/tests/check_outputs.cmake
    )
    set_tests_properties(verify_benchmark_outputs PROPERTIES DEPENDS run_benchmark_suite)

    find_package(Python3 COMPONENTS Interpreter)
    if(Python3_Interpreter_FOUND)
        add_test(
            NAME visualize_outputs
            COMMAND ${Python3_EXECUTABLE}
                ${CMAKE_CURRENT_SOURCE_DIR}/scripts/visualize.py
                --input-dir ${CMAKE_BINARY_DIR}/test-output/small
                --benchmark-csv ${CMAKE_BINARY_DIR}/test-output/benchmarks/benchmarks.csv
                --output-dir ${CMAKE_BINARY_DIR}/test-output/figures
        )
        set_tests_properties(visualize_outputs PROPERTIES DEPENDS verify_benchmark_outputs)
    endif()
endif()
