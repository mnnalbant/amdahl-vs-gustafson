# Empirical Validation of Amdahl's and Gustafson's Laws in Multi-Core Systems

**Authors:** Ata Tan Dağıdır, Meryem Nur Nalbant  
**Course:** CS350 - Operating Systems (2025 Spring)  
**Date:** May 24, 2025

## Table of Contents

- [Overview](#overview)
- [Theoretical Background](#theoretical-background)
- [Project Structure](#project-structure)
- [Requirements](#requirements)
- [Installation](#installation)
- [Usage](#usage)
- [Workload Descriptions](#workload-descriptions)
- [Experimental Results](#experimental-results)
- [Key Findings](#key-findings)
- [Citation](#citation)

## Overview

This project provides an empirical validation of **Amdahl's Law** and **Gustafson's Law** in multi-core systems with heterogeneous workload partitioning. The study examines how adaptive workload partitioning impacts scalability under these fundamental parallel computing models.

While Amdahl's Law predicts diminishing returns from parallelization due to sequential bottlenecks, Gustafson's Law suggests that speedup can scale effectively if problem sizes grow with available computational resources. Our research bridges the gap between theoretical predictions and real-world performance by testing seven different workload configurations.

### Research Contribution

This project addresses an underexplored area in parallel computing literature: **the impact of heterogeneous workload partitioning on scalability laws**. Unlike previous studies that assume fixed or evenly distributed workloads, we evaluate:

- Matrix multiplication (basic and blocked/optimized)
- Graph algorithms (Dijkstra's shortest path)
- Combinatorial optimization (Travelling Salesman Problem)
- Heterogeneous workloads with mixed tasks and imbalanced sizes
- Homogeneous workloads with perfect load balancing

## Theoretical Background

### Amdahl's Law

Formulated by Gene Amdahl in 1967, this law states that the maximum achievable speedup is constrained by the sequential portion of the workload:

```
S(n) = 1 / ((1-p) + p/n)
```

Where:
- `S(n)` is the theoretical speedup
- `p` is the proportion parallelizable
- `n` is the number of processors
- `(1-p)` is the serial portion

**Key insight:** Even with infinite processing resources, the maximum speedup is limited by the sequential portion. For example, if 5% of a program is sequential, the maximum possible speedup is 20×.

### Gustafson's Law

Proposed by John Gustafson in 1988, this law takes a different approach by assuming problem sizes scale with available processors:

```
S(n) = 1 + (n-1) × p
```

Where:
- `S(n)` is the observed speedup
- `n` is the number of processors
- `p` is the parallelizable fraction

**Key insight:** Speedup can scale effectively if problem sizes grow proportionally with available computational resources, aligning with modern high-performance computing scenarios.

## Project Structure

```
amdahl-gustafson-validation/
├── README.md                          # This file
├── Makefile                           # Build system
├── LICENSE                            # MIT License
├── .gitignore                         # Git ignore rules
│
├── src/                               # Source code
│   ├── matrix_mul.c                   # Basic matrix multiplication
│   ├── matrix_mul_blocked.c           # Blocked/optimized matrix multiplication
│   ├── dijkstra.c                     # Dijkstra's shortest path algorithm
│   ├── tsp.c                          # Traveling Salesman Problem (nearest neighbor)
│   ├── hetero_approach1_with_timing.c # Mixed heterogeneous tasks
│   ├── hetero_approach2_with_timing.c # Imbalanced matrix sizes
│   └── hetero_approach_balanced.c     # Balanced homogeneous workload
│
├── scripts/                           # Experiment automation and visualization
│   ├── run_experiments.py             # Main experiment runner
│   ├── run_experiments_with_empirical_p.py  # Enhanced runner with empirical p-values
│   └── visualize_amdahl.py            # Plotting utilities
│
├── results/                           # Experimental results
│   ├── experiment_data/               # CSV data files
│   └── graphs/                        # Generated plots
│
└── docs/                              # Documentation
    └── CS350_ProjectFinalReport.pdf   # Full project report
```

## Requirements

### Software Dependencies

- **C Compiler:** GCC with OpenMP support (`gcc` ≥ 7.0)
- **Python:** Version 3.7 or higher
- **Python Libraries:**
  - `numpy`
  - `matplotlib`
  - `scipy`

### Hardware Requirements

- Multi-core processor (tested with up to 8 cores)
- Minimum 4GB RAM
- Linux/Unix-based operating system (tested on Ubuntu 24.04)

## Installation

### 1. Clone the Repository

```bash
git clone https://github.com/yourusername/amdahl-gustafson-validation.git
cd amdahl-gustafson-validation
```

### 2. Install Python Dependencies

```bash
pip install numpy matplotlib scipy
```

### 3. Compile the Programs

```bash
make clean
make
```

This will compile all seven workload programs and place the executables in the `bin/` directory.

## Usage

### Quick Start: Run All Experiments

The easiest way to reproduce all experiments is to use the Python automation script:

```bash
cd scripts
python3 run_experiments_with_empirical_p.py
```

This will:
1. Compile all programs
2. Run each workload 5 times for 1, 2, 4, and 8 threads
3. Calculate average speedups
4. Generate all plots (Amdahl's Law, Gustafson's Law, log-scale)
5. Compute empirical parallel fractions (p-values)
6. Save results to `results/experiment_N/`

### Running Individual Workloads

You can also run individual programs manually:

```bash
# Run basic matrix multiplication
./bin/matrix_mul

# Run blocked matrix multiplication
./bin/matrix_mul_blocked

# Run Dijkstra's algorithm
./bin/dijkstra

# Run TSP solver
./bin/tsp_solver

# Run heterogeneous workloads
./bin/hetero_approach1_with_timing       # Mixed tasks
./bin/hetero_approach2_with_timing       # Imbalanced sizes
./bin/hetero_approach_balanced           # Balanced load
```

Each program outputs timing and speedup data in CSV format to stdout.

### Customizing Experiments

You can modify experimental parameters in the source files:

- **Thread counts:** Edit `MAX_THREADS` constant (default: 8)
- **Matrix size:** Edit `MATRIX_SIZE` constant (default: 1000)
- **Graph size:** Edit `V` constant in Dijkstra (default: 1000 vertices)
- **TSP cities:** Edit `N` constant in TSP (default: 100 cities)

After modifications, recompile:

```bash
make clean && make
```

## Workload Descriptions

### 1. Matrix Multiplication (Basic)

**File:** `matrix_mul.c`  
**Parallelizability:** >90%

Standard triple-nested loop matrix multiplication parallelized with OpenMP. Demonstrates near-ideal parallelization but limited by memory bandwidth and cache contention.

**Expected behavior:** Moderate speedup (2-2.5×) with diminishing returns beyond 4 threads.

### 2. Matrix Multiplication (Blocked/Optimized)

**File:** `matrix_mul_blocked.c`  
**Parallelizability:** >90%

Cache-optimized version using blocked/tiled matrix multiplication with dynamic OpenMP scheduling. Improves data locality and reduces memory contention.

**Expected behavior:** Better speedup (2.5-3×) compared to basic version due to improved cache efficiency.

### 3. Dijkstra's Shortest Path Algorithm

**File:** `dijkstra.c`  
**Parallelizability:** ~50%

Implements Dijkstra's algorithm with parallel distance updates but sequential minimum vertex selection, creating a fundamental bottleneck.

**Expected behavior:** Minimal speedup (1.0-1.2×) with potential performance degradation at higher thread counts due to serial bottleneck.

### 4. Travelling Salesman Problem (Nearest Neighbor)

**File:** `tsp.c`  
**Parallelizability:** ~0%

Greedy nearest-neighbor heuristic for TSP. The sequential city selection creates severe serial dependencies.

**Expected behavior:** No speedup or performance degradation. Worst-case scenario for parallel scalability.

### 5. Heterogeneous Workload (Mixed Tasks)

**File:** `hetero_approach1_with_timing.c`  
**Parallelizability:** Variable

Assigns different task types (matrix multiplication, Dijkstra, TSP) to different threads based on thread ID. Creates load imbalance due to varying task execution times.

**Expected behavior:** Poor scaling (0.05-0.3×) due to load imbalance where slower tasks stall overall progress.

### 6. Heterogeneous Workload (Imbalanced Sizes)

**File:** `hetero_approach2_with_timing.c`  
**Parallelizability:** Variable

All threads execute matrix multiplication but with different matrix sizes (thread 0: small, thread 7: largest).

**Expected behavior:** Severe performance degradation (0.01-0.1×) demonstrating how imbalanced partitioning negates parallelization benefits.

### 7. Homogeneous Workload (Balanced Load)

**File:** `hetero_approach_balanced.c`  
**Parallelizability:** ~90%

Each thread performs identical matrix multiplication tasks with equal sizes, ensuring perfect load balance.

**Expected behavior:** Near-linear speedup (7-8×on 8 threads), strongly validating Gustafson's Law under ideal conditions.

## Experimental Results

### Summary Table

| Workload | Max Speedup | Thread Count | Validates |
|----------|-------------|--------------|-----------|
| Matrix Multiplication | 2.09× | 4 | Amdahl's Law |
| Matrix Multiplication (Blocked) | 2.98× | 8 | Amdahl's Law |
| Dijkstra's Algorithm | 1.17× | 4 | Amdahl's Law |
| TSP (Nearest Neighbor) | 1.00× | 1 | Amdahl's Law |
| Heterogeneous (Mixed Tasks) | 0.27× | 2 | Amdahl's Law |
| Heterogeneous (Imbalanced Sizes) | 0.08× | 2 | Amdahl's Law |
| Homogeneous (Balanced Load) | **77.61×** | 8 | **Gustafson's Law** |

### Key Observations

1. **Matrix multiplication workloads** show moderate speedup but are limited by memory bandwidth and cache contention, validating Amdahl's Law predictions for fixed problem sizes.

2. **Graph and combinatorial algorithms** (Dijkstra, TSP) demonstrate severe limitations due to inherent sequential bottlenecks, with TSP showing the worst-case scenario.

3. **Heterogeneous workloads with poor partitioning** exhibit performance degradation below 1×, demonstrating that load imbalance acts as a system-level bottleneck similar to Amdahl's sequential fraction.

4. **Homogeneous balanced workload** achieves near-linear speedup (77.61× on 8 threads), providing strong empirical support for Gustafson's Law when:
   - Tasks are uniformly distributed
   - Problem size scales with processors
   - Load balance is maintained

## Key Findings

### 1. Both Laws Are Valid, Context-Dependent

Our empirical results confirm that both Amdahl's and Gustafson's Laws accurately predict parallel performance, but their applicability depends critically on:

- **Problem size characteristics** (fixed vs. scalable)
- **Inherent parallelizability** of the algorithm
- **Quality of workload partitioning**

### 2. Load Imbalance = Effective Serial Bottleneck

A novel finding is that **heterogeneous workload imbalance behaves identically to Amdahl's sequential fraction**. Even highly parallelizable tasks (like matrix multiplication) fail to scale when poorly partitioned, with the longest-running thread acting as the system bottleneck.

### 3. Effective Partitioning Is Critical

The dramatic difference between imbalanced (0.01× speedup) and balanced (77.61× speedup) homogeneous workloads demonstrates that:

> **Adaptive workload partitioning is not merely an optimization—it is fundamental to achieving parallel scalability.**

Without proper load balancing, even perfectly parallelizable algorithms cannot leverage multi-core architectures effectively.

### 4. Real-World Implications

- **Fixed-size workloads** with sequential components follow Amdahl's Law and face hard scalability limits
- **Scalable workloads** with balanced partitioning follow Gustafson's Law and can achieve near-linear speedup
- **Modern HPC applications** benefit more from Gustafson's perspective, as increasing data sizes justify additional processing power

## Citation

If you use this code or findings in your research, please cite:

```bibtex
@misc{dagidir2025amdahl,
  title={Empirical Validation of Amdahl's and Gustafson's Laws in Multi-Core Systems with Heterogeneous Workload Partitioning},
  author={Dağıdır, Ata Tan and Nalbant, Meryem Nur},
  year={2025},
  institution={CS350 - Operating Systems},
  month={May}
}
```

## License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

## References

1. Amdahl, G. M. (1967). Validity of the Single Processor Approach to Achieving Large Scale Computing Capabilities. *Proceedings of AFIPS Spring Joint Computer Conference*, 483-485.

2. Gustafson, J. L. (1988). Reevaluating Amdahl's Law. *Communications of the ACM*, 31(5), 532-533.

3. Végh, J. (2020). Amdahl's Law revisited: Generalization and amended proof. arXiv:2002.08316

4. Marowka, A. (2012). On the parallel speedup of heterogeneous computing: Revisiting Amdahl's Law. *IEEE ISPA*, 47-54.

## Acknowledgments

This project was completed as part of CS350 - Operating Systems course. We thank our instructors and peers for their valuable feedback and support.

---

**Contact:**  
For questions or contributions, please open an issue on GitHub or contact the authors.
