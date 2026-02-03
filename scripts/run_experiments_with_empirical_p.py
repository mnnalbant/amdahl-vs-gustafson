import subprocess
import csv
import os
from visualize_amdahl import plot_experimental_results, plot_amdahls_law_theoretical_overview, plot_gustafsons_law, plot_log_speedup, plot_log_speedup_with_theory

NUM_RUNS = 5 
OUTPUT_DIR_BASE = "results"

EXECUTABLES = {
    "Matrix Multiplication": "matrix_mul",
    "Matrix Multiplication (Blocked Optimized)": "matrix_mul_blocked",
    "Dijkstra": "dijkstra",
    "TSP": "tsp_solver",
    "Heterogeneous (Mixed Tasks)": "hetero_approach1_with_timing",
    "Heterogeneous (Imbalanced Sizes)": "hetero_approach2_with_timing",
    "Heterogeneous (Balanced Load)": "hetero_approach_balanced"
}

P_VALUES = {
    "matrix_mul": 0.93,
    "matrix_mul_blocked": 0.93,
    "dijkstra": 0.56,
    "tsp_solver": 0.00,
    "hetero_approach1_with_timing": 0.75,
    "hetero_approach2_with_timing": 0.65,
    "hetero_approach_balanced": 0.90  # assumed; will be empirically checked
}

def run_single_executable_pass(executable_path):
    try:
        result = subprocess.run([f'./{executable_path}'], capture_output=True, text=True, check=True, timeout=300)
    except subprocess.CalledProcessError as e:
        print(f"Error running {executable_path}: {e}")
        print(f"Stdout: {e.stdout}")
        print(f"Stderr: {e.stderr}")
        return None
    except subprocess.TimeoutExpired:
        print(f"Timeout running {executable_path}")
        return None

    lines = result.stdout.strip().split('\n')
    parsed_data = []
    header_found = False
    for line in lines:
        if 'Thread count' in line or 'threads,time,speedup' in line.lower():
            header_found = True
            continue
        if header_found and ',' in line:
            try:
                threads, time_val, speedup_val = map(float, line.strip().split(','))
                parsed_data.append((int(threads), time_val, speedup_val))
            except ValueError:
                print(f"Warning: Could not parse line: {line.strip()}")
                continue
    if not header_found:
        print(f"Warning: Header not found in output of {executable_path}")
    if not parsed_data:
        print(f"Warning: No data parsed from {executable_path}. Output:\n{result.stdout}")
        return None
    return parsed_data

def run_experiment_multiple_times(executable_name, num_runs=NUM_RUNS):
    all_runs_data = {}
    print(f"  Running {executable_name} {num_runs} times...")
    for i in range(num_runs):
        print(f"    Run {i+1}/{num_runs}...")
        single_pass_results = run_single_executable_pass(executable_name)
        if single_pass_results is None:
            print(f"    Run {i+1} failed for {executable_name}. Skipping this run.")
            continue
        for threads, time_val, speedup_val_from_c in single_pass_results:
            if threads not in all_runs_data:
                all_runs_data[threads] = {'times': [], 'c_speedups': []}
            all_runs_data[threads]['times'].append(time_val)
            all_runs_data[threads]['c_speedups'].append(speedup_val_from_c)

    if not all_runs_data:
        print(f"  No data collected for {executable_name} after {num_runs} runs.")
        return []

    averaged_results = []
    baseline_time_1_thread = sum(all_runs_data[1]['times']) / len(all_runs_data[1]['times']) if 1 in all_runs_data else 0
    for threads, data in sorted(all_runs_data.items()):
        if not data['times']:
            continue
        avg_time = sum(data['times']) / len(data['times'])
        calculated_speedup = baseline_time_1_thread / avg_time if baseline_time_1_thread > 0 and avg_time > 0 else 0
        averaged_results.append((threads, avg_time, calculated_speedup))
        print(f"    {threads} threads: Avg Time={avg_time:.4f}s, Speedup={calculated_speedup:.2f}x")
    return averaged_results

def get_next_experiment_number(base_dir):
    exp_num = 1
    while os.path.exists(os.path.join(base_dir, f"experiment_{exp_num}")):
        exp_num += 1
    return exp_num

def save_results_to_csv(data, filename):
    if not data:
        print(f"No data to save to {filename}")
        return
    os.makedirs(os.path.dirname(filename), exist_ok=True)
    with open(filename, 'w', newline='') as f:
        writer = csv.writer(f)
        writer.writerow(['Threads', 'Average Time (s)', 'Speedup'])
        for row in data:
            writer.writerow(row)
    print(f"  Results saved to {filename}")

def main():
    os.makedirs(OUTPUT_DIR_BASE, exist_ok=True)
    experiment_num = get_next_experiment_number(OUTPUT_DIR_BASE)
    current_experiment_dir = os.path.join(OUTPUT_DIR_BASE, f"experiment_{experiment_num}")
    os.makedirs(current_experiment_dir, exist_ok=True)
    print(f"\nStarting experiment {experiment_num}. Results will be in: {current_experiment_dir}")

    print("Compiling C programs...")
    try:
        subprocess.run(['make', 'clean'], check=True)
        subprocess.run(['make'], check=True)
        print("Compilation successful.")
    except subprocess.CalledProcessError as e:
        print(f"Make command failed: {e}")
        return

    print("Generating theoretical Amdahl's Law overview plot...")
    plot_amdahls_law_theoretical_overview(current_experiment_dir)

    for algorithm_name, executable_file in EXECUTABLES.items():
        print(f"\nRunning experiment for: {algorithm_name} (executable: {executable_file})")
        experiment_data = run_experiment_multiple_times(executable_file, NUM_RUNS)
        if not experiment_data:
            print(f"Skipping plotting and CSV saving for {algorithm_name} due to no data.")
            continue

        speedups_for_plot = [(d[0], d[2]) for d in experiment_data]
        p_value = P_VALUES[executable_file]
        plot_filename_base = f"{executable_file.replace('_', '-')}_speedup"

        plot_experimental_results(speedups_for_plot, algorithm_name, p_value, current_experiment_dir, plot_filename_base)
        plot_log_speedup(experimental_speedups=speedups_for_plot, algorithm_name=algorithm_name, output_dir=current_experiment_dir, filename_base=plot_filename_base)
        plot_gustafsons_law(speedups_for_plot, algorithm_name, p_value, current_experiment_dir, plot_filename_base)
        plot_log_speedup_with_theory(experimental_speedups=speedups_for_plot, algorithm_name=algorithm_name, output_dir=current_experiment_dir, filename_base=plot_filename_base, p_value=p_value)

        csv_filename = os.path.join(current_experiment_dir, f"{executable_file.replace('_', '-')}_data.csv")
        save_results_to_csv(experiment_data, csv_filename)

        # 🔍 Empirical p-estimation
        empirical_p_values = []
        for threads, _, speedup in experiment_data:
            if threads == 1 or speedup <= 1:
                continue
            try:
                p_empirical = (threads * (1 - 1/speedup) - 1) / (threads - 1)
                empirical_p_values.append(p_empirical)
            except ZeroDivisionError:
                continue

        if empirical_p_values:
            avg_empirical_p = sum(empirical_p_values) / len(empirical_p_values)
            print(f"  Empirical p estimate for {algorithm_name}: {avg_empirical_p:.3f}")
        else:
            print(f"  Could not estimate empirical p for {algorithm_name}")

    print(f"\nExperiments completed. Results saved in {current_experiment_dir}/")

if __name__ == "__main__":
    main()
