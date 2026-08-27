#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846

int main(int argc, char *argv[]) {
    long long n = 10000000;
    if (argc > 1) {
        n = atoll(argv[1]);
    }

    if (n <= 0) {
        printf("Invalid input\n");
        return 1;
    }

    unsigned int seed = 12345;
    long long in_circle = 0;

    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);

    for (long long i = 0; i < n; i++) {
        double x = (double)rand_r(&seed) / RAND_MAX;
        double y = (double)rand_r(&seed) / RAND_MAX;
        if (x * x + y * y <= 1.0) {
            in_circle++;
        }
    }

    clock_gettime(CLOCK_MONOTONIC, &end);
    double time_taken = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;

    double pi_est = 4.0 * (double)in_circle / (double)n;
    double error = fabs(pi_est - PI);

    printf("Points: %lld\n", n);
    printf("Estimated Pi: %.8f\n", pi_est);
    printf("Actual Pi: %.8f\n", PI);
    printf("Error: %.8f\n", error);
    printf("Time: %.6f s\n", time_taken);

    return 0;
}
