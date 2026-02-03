
#include <stdio.h>
#include <stdlib.h>
#include <omp.h>
#include <time.h>

#define MAX_THREADS 8

void simulate_workload(int size) {
    double *A = malloc(size * size * sizeof(double));
    double *B = malloc(size * size * sizeof(double));
    double *C = malloc(size * size * sizeof(double));
    for (int i = 0; i < size * size; i++) {
        A[i] = rand() % 100; B[i] = rand() % 100; C[i] = 0;
    }
    for (int i = 0; i < size; i++)
        for (int j = 0; j < size; j++)
            for (int k = 0; k < size; k++)
                C[i * size + j] += A[i * size + k] * B[k * size + j];
    free(A); free(B); free(C);
}

int main() {
    double start = omp_get_wtime();
    printf("Thread count, Time(s), Speedup\n");

    double baseline_time;
    for (int threads = 1; threads <= MAX_THREADS; threads *= 2) {
        omp_set_num_threads(threads);
        double thread_times[MAX_THREADS] = {0};
        double t_start = omp_get_wtime();

        #pragma omp parallel
        {
            int tid = omp_get_thread_num();
            int size = 200 + 50 * tid;
            double local_start = omp_get_wtime();
            simulate_workload(size);
            double local_end = omp_get_wtime();
            thread_times[tid] = local_end - local_start;
        }

        double t_end = omp_get_wtime();
        double elapsed = t_end - t_start;
        if (threads == 1) baseline_time = elapsed;
        double speedup = baseline_time / elapsed;
        printf("%d, %f, %f\n", threads, elapsed, speedup);

        double sum = 0, max = 0;
        for (int i = 0; i < threads; i++) {
            sum += thread_times[i];
            if (thread_times[i] > max) max = thread_times[i];
        }
        double avg = sum / threads;
        double imbalance = max / avg;
        printf("  [Thread Imbalance] Max: %.4fs | Avg: %.4fs | Max/Avg: %.2f\n", max, avg, imbalance);
    }
    return 0;
}
