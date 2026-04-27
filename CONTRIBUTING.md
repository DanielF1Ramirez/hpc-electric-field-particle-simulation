# Contributing Guide

## Scope

This repository is a compact scientific computing project. Contributions should stay small, reviewable, and physically meaningful.

## Development Rules

- Keep comments and documentation in English.
- Preserve the physical and numerical meaning of the simulation.
- Do not introduce heavy generated outputs into version control.
- Prefer simple interfaces over unnecessary abstraction.
- Measure performance changes before claiming improvements.

## Recommended Workflow

1. Configure the toolchain with CMake.
2. Build in `Release` for timing work and `Debug` for development.
3. Run `ctest --test-dir build --output-on-failure`.
4. Run the benchmark suite when changing numerical or I/O behavior.
5. Update the documentation if behavior, parameters, or outputs change.

## Pull Request Expectations

- Explain the physical or numerical motivation of the change.
- State whether timing behavior changed and how it was measured.
- Include any new commands or output files that users must know about.
- Keep commits focused and in English.
