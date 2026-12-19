# StoryLoop: 24-Hour Story Expiry and Navigation Engine

Data Structures semester project (209111, Fall 2026), Institute of Space Technology.
**Student:** Naba Rana | **Reg. No.:** 250901017 | **Section:** AI02

## Problem Statement
Apps like Instagram show stories that disappear after 24 hours. This project compares five data structures on the same story workload: posting, next/previous navigation, 24-hour expiry, per-user search, delete by ID and view counting.

## Data Structures Compared (all written from scratch in C++)
| Structure | File |
|---|---|
| Dynamic Array | `src/DynamicArray.h` |
| Singly Linked List | `src/SingleList.h` |
| Doubly Linked List | `src/DoubleList.h` |
| Queue | `src/StoryQueue.h` |
| Binary Search Tree (BST) | `src/StoryBST.h` |

## Repository Structure
- `src/` — C++17 implementations (`Adapters.h`, `Benchmark.h`, `DataLoader.h`, `main.cpp`, and structure headers)
- `data_scripts/` — Dataset generation scripts (`generate_stories.py`)
- `benchmarks/` — Raw results (`results.csv`), summary (`summary.csv`), and plotting script (`make_plots.py`)
- `report/plots/` — 16 benchmark PNG charts (`memory.png`, `bst_height.png`, and operation plots)

## Environment & Build
- **Machine:** HP EliteBook 850 G6
- **OS:** Microsoft Windows 10 Pro
- **RAM:** 7,998 MB
- **Compiler:** `g++ -O2 -std=c++17`
- **Python Plotting Dependencies:** `pandas`, `matplotlib`
 ### Build & Run (from repo root)

```bash
g++ -O2 -std=c++17 src/main.cpp -o storyloop
./storyloop


## Running Benchmarks & Plots
```bash
python benchmarks/make_plots.py
