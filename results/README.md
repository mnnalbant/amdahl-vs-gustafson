# Results Directory

This directory contains experimental data and visualizations from running the parallel computing experiments.

## Directory Structure

```
results/
├── experiment_data/       # CSV files with raw timing and speedup data
└── graphs/               # Generated plots and visualizations
```

## Experiment Data Files

CSV files contain averaged results from 5 runs of each workload configuration:

- `matrix-mul_data.csv` - Basic matrix multiplication results
- `matrix-mul-blocked_data.csv` - Blocked matrix multiplication results
- `dijkstra_data.csv` - Dijkstra's algorithm results
- `tsp-solver_data.csv` - TSP nearest neighbor results
- `hetero-approach1-with-timing_data.csv` - Mixed heterogeneous tasks
- `hetero-approach2-with-timing_data.csv` - Imbalanced sizes
- `hetero-approach-balanced_data.csv` - Balanced homogeneous workload

### CSV Format

Each CSV file contains:
- **Threads**: Number of threads used (1, 2, 4, 8)
- **Average Time (s)**: Mean execution time over 5 runs
- **Speedup**: Calculated as (1-thread time) / (n-thread time)

## Graph Types

### 1. Amdahl's Law Plots
Files: `*_speedup.png`

Compares experimental speedup against Amdahl's Law theoretical predictions.

### 2. Gustafson's Law Plots
Files: `*_speedup_gustafson.png`

Compares experimental speedup against Gustafson's Law theoretical predictions.

### 3. Log-Scale Plots
Files: `*_speedup_log.png`

Shows speedup on logarithmic scale, useful for visualizing performance degradation.

### 4. Log-Scale with Theory
Files: `*_speedup_log_theory.png`

Combines log-scale experimental data with both Amdahl's and Gustafson's theoretical curves.

### 5. Theoretical Overview
File: `amdahls_law_theoretical.png`

Shows theoretical Amdahl's Law curves for various parallel fractions (p = 0.25, 0.50, 0.75, 0.90, 0.95, 0.99).

## Regenerating Results

To regenerate all experimental data and plots:

```bash
cd scripts
python3 run_experiments_with_empirical_p.py
```

This will create a new `experiment_N/` directory with fresh results.

## Key Results Summary

From our experiments, we observed:

- **Matrix multiplication**: Moderate speedup (2-3×) limited by memory bandwidth
- **Dijkstra & TSP**: Minimal/no speedup due to sequential bottlenecks
- **Heterogeneous (imbalanced)**: Performance degradation (< 1×) due to load imbalance
- **Homogeneous (balanced)**: Near-linear speedup (77.61× on 8 threads) validating Gustafson's Law

See the main README.md for detailed analysis.
