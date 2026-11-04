#define __USE_MINGW_ANSI_STDIO 1
#include <stdio.h>
#include <omp.h>

#define N 1000

void f(int i) {
    volatile double dummy = 0.0;
    long cycles = (long)i * 300;
    for (long k = 0; k < cycles; k++) {
        dummy += 1.0;
    }
    (void)dummy;
}

int main() {
    omp_set_num_threads(2);

    int mid = N / 2;

    printf("Iteration Execution (2 threads, n = %d):\n", N);
    printf("Loop 1: Thread 0 runs i = 1..%d, Thread 1 runs i = %d..%d\n", mid - 1, mid, N - 1);
    printf("Loop 2: Thread 0 runs i = 1..%d, Thread 1 runs i = %d..%d\n\n", mid - 1, mid, N - 1);

    long long t0_loop1 = 0, t1_loop1 = 0;
    long long t0_loop2 = 0, t1_loop2 = 0;

    for (int i = 1; i < mid; i++) t0_loop1 += i;
    for (int i = mid; i < N; i++) t1_loop1 += i;

    for (int i = 1; i < mid; i++) t0_loop2 += (N - i);
    for (int i = mid; i < N; i++) t1_loop2 += (N - i);

    long long wait_t0 = t1_loop1 - t0_loop1;
    long long wait_t1 = t0_loop2 - t1_loop2;
    long long total_barrier = t1_loop1 + t0_loop2;
    long long total_nowait = t0_loop1 + t0_loop2;

    printf("Timing Calculations:\n");
    printf("Loop 1 work: T0 = %lld units, T1 = %lld units (T0 waits %lld units)\n", t0_loop1, t1_loop1, wait_t0);
    printf("Loop 2 work: T0 = %lld units, T1 = %lld units (T1 waits %lld units)\n", t0_loop2, t1_loop2, wait_t1);
    printf("Total time with barrier : %lld units (each thread waits %lld units)\n", total_barrier, wait_t0);
    printf("Total time with nowait  : %lld units (waiting time eliminated)\n\n", total_nowait);

    printf("Execution Times:\n");

    double start = omp_get_wtime();
    #pragma omp parallel
    {
        #pragma omp for schedule(static)
        for (int i = 1; i < N; i++) {
            f(i);
        }

        #pragma omp for schedule(static)
        for (int i = 1; i < N; i++) {
            f(N - i);
        }
    }
    printf("1. schedule(static) default   : %.4f s\n", omp_get_wtime() - start);

    start = omp_get_wtime();
    #pragma omp parallel
    {
        #pragma omp for schedule(static, 1)
        for (int i = 1; i < N; i++) {
            f(i);
        }

        #pragma omp for schedule(static, 1)
        for (int i = 1; i < N; i++) {
            f(N - i);
        }
    }
    printf("2. schedule(static, 1)        : %.4f s\n", omp_get_wtime() - start);

    start = omp_get_wtime();
    #pragma omp parallel
    {
        #pragma omp for schedule(dynamic, 1)
        for (int i = 1; i < N; i++) {
            f(i);
        }

        #pragma omp for schedule(dynamic, 1)
        for (int i = 1; i < N; i++) {
            f(N - i);
        }
    }
    printf("3. schedule(dynamic, 1)       : %.4f s\n", omp_get_wtime() - start);

    start = omp_get_wtime();
    #pragma omp parallel
    {
        #pragma omp for schedule(static) nowait
        for (int i = 1; i < N; i++) {
            f(i);
        }

        #pragma omp for schedule(static)
        for (int i = 1; i < N; i++) {
            f(N - i);
        }
    }
    printf("4. schedule(static) with nowait: %.4f s\n", omp_get_wtime() - start);

    return 0;
}
