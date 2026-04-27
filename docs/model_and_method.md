# Model And Numerical Method

## Problem Definition

The repository models a single charged particle moving in a two-dimensional uniform electric field. The acceleration is:

\[
\mathbf{a} = \frac{q}{m}\mathbf{E}
\]

with:

- particle charge `q`,
- particle mass `m`,
- constant field `E = (E_x, E_y)`.

The particle state is:

\[
\mathbf{s} = (x, y, v_x, v_y)
\]

## Numerical Update

The implementation uses a velocity-Verlet style update:

\[
x_{n+1} = x_n + v_{x,n}\Delta t + \frac{1}{2}a_x \Delta t^2
\]

\[
y_{n+1} = y_n + v_{y,n}\Delta t + \frac{1}{2}a_y \Delta t^2
\]

\[
v_{x,n+1} = v_{x,n} + a_x \Delta t
\]

\[
v_{y,n+1} = v_{y,n} + a_y \Delta t
\]

For the current constant-field model, acceleration remains constant and the update stays both inexpensive and physically transparent.

## Architectural Decisions

- The simulation core is written in C for portability and low overhead.
- The inner time-stepping loop performs no per-step dynamic allocation.
- Scenario definitions are embedded in the executable to remove input parsing overhead from the benchmark path.
- I/O is kept outside the measured numerical kernel whenever possible:
  - compute time measures the integration loop,
  - output time measures file serialization,
  - total time captures the end-to-end run.

## Correctness Notes

- The motion is deterministic for a given scenario.
- The current model is intentionally narrow: it does not cover time-varying fields or particle-particle interactions.
- The benchmark scenarios are designed for reproducibility rather than physical realism at large scale.

## Failure Modes And Limits

- Extremely large time steps reduce numerical fidelity even in a simple constant field.
- Timing comparisons between machines should be treated as relative, not absolute.
- Extending the model to non-uniform fields would require revisiting both the update scheme and the validation strategy.
