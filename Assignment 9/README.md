# Assignment 9 - Hybrid evolutionary algorithm

Run from this directory with C++17 and Python 3. No changes to earlier assignments are required.

```sh
g++ -std=c++17 -O3 main.cpp -o hea
g++ -std=c++17 -O2 tests.cpp -o tests
./tests
./hea TSPA 1 0 400
python3 run.py 6
python3 check.py
```

The example runs method 1, trial 0 for 400 ms. Method 1 uses random block assembly and local search, 2 uses weighted repair and local search, 3 uses weighted repair alone after initialization. Trials 0-19 share initialization seeds across methods. All methods use steepest search for initial solutions.

The full runner overwrites results/runs.csv. It reads the Assignment 6 budgets, shuffles the jobs deterministically and runs six processes in the submitted configuration. Omit 6 for serial execution. CPU load affects iteration counts and final solutions. The timer includes initialization and completes the last iteration.

Each row contains timing in ms, initial LS call count, best initial score, offspring count, accepted replacements, equal-score rejections, final best score and a zero-based cyclic tour. Total LS calls equal init plus iterations for methods 1 and 2, and init for method 3.

Tests cover admission, duplicate and worse scores, disjoint and identical parents, reversed wraparound blocks, random parents, cardinality, shared edges and cyclic order. The Python checker independently recalculates rounded distances, node costs and closing edges for every result and checks paired starts and budgets. Run with assertions enabled.

See [REPORT.md](REPORT.md) or [the PDF](Assignment_9_Report.pdf). Run `python3 analyze.py` with Matplotlib installed to regenerate the two figures and summary tables from the checked CSV.
