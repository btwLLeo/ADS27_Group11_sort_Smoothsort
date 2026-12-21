"""Plots results/smoothsort.csv and results/heapsort.csv into results/plots.png.

Grid: one row per metric (comparisons, swaps, time), one column per input type
(random, sorted, reversed); each panel has one line per algorithm, linear axes from 0.
Run from anywhere:  python3 benchmark/plot.py
"""
import csv
from pathlib import Path

import matplotlib
matplotlib.use("Agg")  # write a file, no window needed (works in WSL)
import matplotlib.pyplot as plt
from matplotlib.ticker import EngFormatter

RESULTS = Path(__file__).resolve().parent.parent / "results"

# algorithm -> line color (fixed order: blue, orange)
ALGORITHMS = {"smoothsort": "#257de0", "heapsort": "#f47230"}
INPUTS = ["random", "sorted", "reversed"]
METRICS = {"comparisons": "Comparisons", "swaps": "Swaps", "time_us": "Time (µs)"}


def load(algorithm):
    """Returns {input: {"n": [...], metric: [...]}} for one algorithm's CSV."""
    data = {}
    with open(RESULTS / f"{algorithm}.csv", newline="") as f:
        for row in csv.DictReader(f):
            series = data.setdefault(row["input"], {"n": [], **{m: [] for m in METRICS}})
            series["n"].append(int(row["n"]))
            for m in METRICS:
                series[m].append(float(row[m]))
    return data


def main():
    data = {algo: load(algo) for algo in ALGORITHMS}

    fig, axes = plt.subplots(len(METRICS), len(INPUTS), figsize=(13, 10), constrained_layout=True)
    for r, (metric, label) in enumerate(METRICS.items()):
        for c, inp in enumerate(INPUTS):
            ax = axes[r][c]
            for algo, color in ALGORITHMS.items():
                s = data[algo][inp]
                ax.plot(s["n"], s[metric], color=color, linewidth=2, marker="o", markersize=5, label=algo)
            ax.set_xlim(left=0)
            ax.set_ylim(bottom=0)  # axes start at 0 so the gap between the lines isn't exaggerated
            ax.xaxis.set_major_formatter(EngFormatter())  # 500k, 10M instead of a hidden "1e7"
            ax.yaxis.set_major_formatter(EngFormatter())
            ax.grid(True, which="major", color="#e5e5e5", linewidth=0.8)
            for side in ("top", "right"):
                ax.spines[side].set_visible(False)
            if r == 0:
                ax.set_title(inp, fontsize=13)
            if c == 0:
                ax.set_ylabel(label)
            if r == len(METRICS) - 1:
                ax.set_xlabel("n (elements)")

    axes[0][0].legend(loc="upper left", frameon=False, fontsize=11)

    out = RESULTS / "plots.png"
    fig.savefig(out, dpi=150)
    print(f"wrote {out}")


if __name__ == "__main__":
    main()
