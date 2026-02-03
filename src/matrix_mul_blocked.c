
#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#define MATRIX_SIZE 1000
#define BLOCK_SIZE 64

void init_matrix(double* mat, int size) {
    for (int i = 0; i < size; i++)
        for (int j = 0; j < size; j++)
            mat[i * size + j] = rand() % 100;
}

void blocked_parallel_multiply(double* A, double* B, double* C, int size) {
    #pragma omp parallel for collapse(2) schedule(dynamic)
    for (int ii = 0; ii < size; ii += BLOCK_SIZE) {
        for (int jj = 0; jj < size; jj += BLOCK_SIZE) {
            for (int kk = 0; kk < size; kk += BLOCK_SIZE) {
                for (int i = ii; i < ii + BLOCK_SIZE && i < size; i++) {
                    for (int j = jj; j < jj + BLOCK_SIZE && j < size; j++) {
                        double sum = 0.0;
                        for (int k = kk; k < kk + BLOCK_SIZE && k < size; k++) {
                            sum += A[i * size + k] * B[k * size + j];
                        }
                        #pragma omp atomic
                        C[i * size + j] += sum;
                    }
                }
            }
        }
    }
}

int main() {
    double *A = malloc(sizeof(double) * MATRIX_SIZE * MATRIX_SIZE);
    double *B = malloc(sizeof(double) * MATRIX_SIZE * MATRIX_SIZE);
    double *C = calloc(MATRIX_SIZE * MATRIX_SIZE, sizeof(double));

    init_matrix(A, MATRIX_SIZE);
    init_matrix(B, MATRIX_SIZE);

    printf("threads,time,speedup\n");
    for (int t = 1; t <= 8; t *= 2) {
        omp_set_num_threads(t);

        double start = omp_get_wtime();
        blocked_parallel_multiply(A, B, C, MATRIX_SIZE);
        double end = omp_get_wtime();

        double elapsed = end - start;
        if (t == 1) printf("1,%.4f,1.0\n", elapsed);
        else printf("%d,%.4f,%.4f\n", t, elapsed, 1.0); // real speedup filled by Python
    }

    free(A); free(B); free(C);
    return 0;
}
