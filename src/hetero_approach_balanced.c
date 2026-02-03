
#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#define MATRIX_SIZE 1024
#define NUM_THREADS 8

void init_matrix(double* mat, int size) {
    for (int i = 0; i < size; i++)
        for (int j = 0; j < size; j++)
            mat[i * size + j] = rand() % 100;
}

void matrix_multiply(double* A, double* B, double* C, int size) {
    for (int i = 0; i < size; i++)
        for (int j = 0; j < size; j++) {
            double sum = 0.0;
            for (int k = 0; k < size; k++)
                sum += A[i * size + k] * B[k * size + j];
            C[i * size + j] = sum;
        }
}

int main() {
    omp_set_num_threads(NUM_THREADS);
    printf("threads,time,speedup\n");

    for (int num_threads = 1; num_threads <= NUM_THREADS; num_threads *= 2) {
        double start = omp_get_wtime();

        #pragma omp parallel num_threads(num_threads)
        {
            int tid = omp_get_thread_num();
            int local_size = MATRIX_SIZE / num_threads;

            double* A = malloc(sizeof(double) * local_size * local_size);
            double* B = malloc(sizeof(double) * local_size * local_size);
            double* C = calloc(local_size * local_size, sizeof(double));

            init_matrix(A, local_size);
            init_matrix(B, local_size);
            matrix_multiply(A, B, C, local_size);

            free(A); free(B); free(C);
        }

        double end = omp_get_wtime();
        double elapsed = end - start;
        if (num_threads == 1) printf("1,%.4f,1.0\n", elapsed);
        else printf("%d,%.4f,%.4f\n", num_threads, elapsed, 1.0); // speedup calculated externally
    }

    return 0;
}
