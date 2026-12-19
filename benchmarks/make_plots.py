"""Read benchmarks/results.csv and make all graphs for the report."""
import os
import pandas as pd
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

os.makedirs("report/plots", exist_ok=True)
df = pd.read_csv("benchmarks/results.csv")

# Average of repeated runs
avg = df.groupby(["structure", "order", "N", "operation"], as_index=False).agg(
    ops=("ops", "mean"),
    time_ms=("time_ms", "mean"),
    comparisons=("comparisons", "mean"),
    memory_mb=("memory_mb", "mean"),
    bst_height=("bst_height", "mean"),
)
avg.to_csv("benchmarks/summary.csv", index=False)


def draw(sub, column, title, ylabel, filename, log=True):
    plt.figure(figsize=(6, 4))
    for name, g in sub.groupby("structure"):
        g = g.sort_values("N")
        y = g[column].clip(lower=0.001) if log else g[column]
        plt.plot(g["N"], y, marker="o", label=name)
    plt.xlabel("N (number of stories)")
    plt.ylabel(ylabel)
    plt.title(title)
    if log:
        plt.yscale("log")
    plt.grid(True, alpha=0.3)
    plt.legend(fontsize=8)
    plt.tight_layout()
    plt.savefig("report/plots/" + filename, dpi=150)
    plt.close()


# 1) Time graphs for every operation, both input orders
operations = ["insert_all", "find_by_id", "user_search", "next_prev",
              "mixed_10000", "delete_by_id", "expire_24h"]
for op in operations:
    for order in ["random", "sorted"]:
        sub = avg[(avg.operation == op) & (avg.order == order)]
        if sub.empty:
            continue
        draw(sub, "time_ms", f"{op} ({order} order)", "Time (ms, log scale)",
             f"time_{op}_{order}.png")

# 2) Memory graph (same for both orders, so random is enough)
sub = avg[(avg.operation == "insert_all") & (avg.order == "random")]
draw(sub, "memory_mb", "Memory used by each structure", "Memory (MB)",
     "memory.png", log=False)

# 3) BST height, random vs sorted input
sub = avg[(avg.operation == "insert_all") & (avg.structure == "BST")].copy()
sub["structure"] = "BST (" + sub["order"] + " input)"
draw(sub, "bst_height", "BST height: random vs sorted input", "Height (levels, log scale)",
     "bst_height.png")

# 4) Text summary: best and worst structure at the largest N
big = avg[avg.N == avg.N.max()]
print(f"\nBest and worst at N = {int(avg.N.max())} (by time):")
for (order, op), g in big.groupby(["order", "operation"]):
    g = g.sort_values("time_ms")
    first, last = g.iloc[0], g.iloc[-1]
    print(f"{order:7} {op:13} best: {first.structure} ({first.time_ms:.3f} ms)"
          f" | worst: {last.structure} ({last.time_ms:.3f} ms)")