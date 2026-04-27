#!/usr/bin/env python3
"""Generate lightweight SVG and markdown summaries from simulation outputs."""

from __future__ import annotations

import argparse
import csv
from pathlib import Path
from statistics import mean


def parse_arguments() -> argparse.Namespace:
    parser = argparse.ArgumentParser(description="Generate SVG and markdown summaries from simulation outputs.")
    parser.add_argument("--input-dir", required=True, help="Directory containing trajectory.csv and metrics.csv")
    parser.add_argument("--benchmark-csv", required=True, help="Path to benchmarks.csv")
    parser.add_argument("--output-dir", required=True, help="Directory for generated SVG and markdown outputs")
    return parser.parse_args()


def read_csv_rows(path: Path) -> list[dict[str, str]]:
    with path.open("r", newline="", encoding="utf-8") as handle:
        return list(csv.DictReader(handle))


def normalize_points(xs: list[float], ys: list[float], width: int, height: int, padding: int) -> list[tuple[float, float]]:
    min_x, max_x = min(xs), max(xs)
    min_y, max_y = min(ys), max(ys)
    x_span = max(max_x - min_x, 1e-12)
    y_span = max(max_y - min_y, 1e-12)
    points: list[tuple[float, float]] = []

    for x_value, y_value in zip(xs, ys):
        x_pos = padding + ((x_value - min_x) / x_span) * (width - 2 * padding)
        y_pos = height - padding - ((y_value - min_y) / y_span) * (height - 2 * padding)
        points.append((x_pos, y_pos))

    return points


def write_trajectory_svg(trajectory_rows: list[dict[str, str]], output_path: Path) -> None:
    xs = [float(row["x"]) for row in trajectory_rows]
    ys = [float(row["y"]) for row in trajectory_rows]
    width, height, padding = 720, 480, 48
    points = normalize_points(xs, ys, width, height, padding)
    polyline = " ".join(f"{x:.2f},{y:.2f}" for x, y in points)

    svg = f"""<svg xmlns="http://www.w3.org/2000/svg" width="{width}" height="{height}" viewBox="0 0 {width} {height}">
  <rect width="{width}" height="{height}" fill="#f7f8fa"/>
  <line x1="{padding}" y1="{height - padding}" x2="{width - padding}" y2="{height - padding}" stroke="#4b5563" stroke-width="1.5"/>
  <line x1="{padding}" y1="{padding}" x2="{padding}" y2="{height - padding}" stroke="#4b5563" stroke-width="1.5"/>
  <polyline fill="none" stroke="#0f766e" stroke-width="2.5" points="{polyline}"/>
  <circle cx="{points[0][0]:.2f}" cy="{points[0][1]:.2f}" r="4" fill="#1d4ed8"/>
  <circle cx="{points[-1][0]:.2f}" cy="{points[-1][1]:.2f}" r="4" fill="#dc2626"/>
  <text x="{padding}" y="28" font-size="20" font-family="Arial, sans-serif" fill="#111827">Particle trajectory</text>
  <text x="{padding}" y="{height - 12}" font-size="12" font-family="Arial, sans-serif" fill="#374151">x position</text>
  <text x="12" y="{padding}" font-size="12" font-family="Arial, sans-serif" fill="#374151" transform="rotate(-90 12,{padding})">y position</text>
</svg>
"""
    output_path.write_text(svg, encoding="utf-8")


def write_timing_summary(benchmark_rows: list[dict[str, str]], output_path: Path) -> None:
    grouped: dict[str, list[dict[str, str]]] = {}
    for row in benchmark_rows:
        grouped.setdefault(row["scenario"], []).append(row)

    lines = [
        "# Timing Summary",
        "",
        "| Scenario | Repeats | Steps | Mean compute wall seconds | Mean seconds per step |",
        "| --- | ---: | ---: | ---: | ---: |",
    ]

    for scenario in ("small", "medium", "extended"):
        rows = grouped.get(scenario, [])
        if not rows:
            continue
        mean_compute = mean(float(row["compute_wall_seconds"]) for row in rows)
        mean_step = mean(float(row["avg_compute_step_seconds"]) for row in rows)
        steps = rows[0]["steps"]
        lines.append(f"| {scenario} | {len(rows)} | {steps} | {mean_compute:.10f} | {mean_step:.10f} |")

    lines.extend(
        [
            "",
            "Interpretation notes:",
            "",
            "- Use Release builds for representative timing measurements.",
            "- Compare mean seconds per step across scenarios before claiming any optimization.",
            "- Re-run the benchmark suite on the same hardware when validating regressions.",
        ]
    )

    output_path.write_text("\n".join(lines) + "\n", encoding="utf-8")


def main() -> int:
    args = parse_arguments()
    input_dir = Path(args.input_dir)
    benchmark_csv = Path(args.benchmark_csv)
    output_dir = Path(args.output_dir)
    output_dir.mkdir(parents=True, exist_ok=True)

    trajectory_rows = read_csv_rows(input_dir / "trajectory.csv")
    benchmark_rows = read_csv_rows(benchmark_csv)

    write_trajectory_svg(trajectory_rows, output_dir / "trajectory.svg")
    write_timing_summary(benchmark_rows, output_dir / "timing_summary.md")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
