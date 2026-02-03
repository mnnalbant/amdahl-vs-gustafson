
#include <stdio.h>
#include <stdlib.h>
#include <omp.h>
#include <time.h>
#include <limits.h>

#define MATRIX_SIZE 256
#define V 200
#define N 10
#define MAX_THREADS 8

void matrix_task() {
    double *A = malloc(MATRIX_SIZE * MATRIX_SIZE * sizeof(double));
    double *B = malloc(MATRIX_SIZE * MATRIX_SIZE * sizeof(double));
    double *C = malloc(MATRIX_SIZE * MATRIX_SIZE * sizeof(double));
    for (int i = 0; i < MATRIX_SIZE * MATRIX_SIZE; i++) {
        A[i] = rand() % 100; B[i] = rand() % 100; C[i] = 0;
    }
    for (int i = 0; i < MATRIX_SIZE; i++)
        for (int j = 0; j < MATRIX_SIZE; j++)
            for (int k = 0; k < MATRIX_SIZE; k++)
                C[i * MATRIX_SIZE + j] += A[i * MATRIX_SIZE + k] * B[k * MATRIX_SIZE + j];
    free(A); free(B); free(C);
}

void dijkstra_task() {
    int graph[V][V], dist[V], sptSet[V];
    for (int i = 0; i < V; i++)
        for (int j = 0; j < V; j++)
            graph[i][j] = (i == j) ? 0 : rand() % 10 + 1;
    for (int i = 0; i < V; i++) dist[i] = INT_MAX, sptSet[i] = 0;
    dist[0] = 0;
    for (int count = 0; count < V - 1; count++) {
        int min = INT_MAX, u;
        for (int v = 0; v < V; v++)
            if (!sptSet[v] && dist[v] <= min) min = dist[v], u = v;
        sptSet[u] = 1;
        for (int v = 0; v < V; v++)
            if (!sptSet[v] && graph[u][v] && dist[u] != INT_MAX &&
                dist[u] + graph[u][v] < dist[v])
                dist[v] = dist[u] + graph[u][v];
    }
}

typedef struct { int x, y; } City;
int calculateDistance(City a, City b) { return abs(a.x - b.x) + abs(a.y - b.y); }
void tsp_task() {
    City cities[N]; int visited[N] = {0}, totalDistance = 0;
    for (int i = 0; i < N; i++) { cities[i].x = rand() % 100; cities[i].y = rand() % 100; }
    visited[0] = 1; int current = 0;
    for (int i = 1; i < N; i++) {
        int minDist = INT_MAX, next = -1;
        for (int j = 0; j < N; j++)
            if (!visited[j]) {
                int dist = calculateDistance(cities[current], cities[j]);
                if (dist < minDist) minDist = dist, next = j;
            }
        totalDistance += minDist;
        current = next;
        visited[current] = 1;
    }
    totalDistance += calculateDistance(cities[current], cities[0]);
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
            double local_start = omp_get_wtime();

            if (tid % 3 == 0) matrix_task();
            else if (tid % 3 == 1) dijkstra_task();
            else tsp_task();

            double local_end = omp_get_wtime();
            thread_times[tid] = local_end - local_start;
        }

        double t_end = omp_get_wtime();
        double elapsed = t_end - t_start;
        if (threads == 1) baseline_time = elapsed;
        double speedup = baseline_time / elapsed;
        printf("%d, %f, %f\n", threads, elapsed, speedup);

        // Imbalance analysis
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
