#define __USE_MINGW_ANSI_STDIO 1
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <omp.h>

#define PI_ACTUAL 3.14159265358979323846

static inline double get_rand(unsigned int *state) {
    unsigned int x = *state;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    *state = x;
    return (double)x / 4294967296.0;
}

int main() {
    long long samples[] = {
        10LL,
        100LL,
        10000LL,
        1000000LL,
        10000000LL,
        100000000LL,
        1000000000LL
    };
    int num_tests = sizeof(samples) / sizeof(samples[0]);

    FILE *fp = fopen("output/pi_results.csv", "w");
    if (fp) {
        fprintf(fp, "samples,pi,error\n");
    }

    printf("%-14s %-16s %-16s\n", "Samples", "Estimated Pi", "Error");

    for (int t = 0; t < num_tests; t++) {
        long long n = samples[t];
        long long count = 0;

        #pragma omp parallel reduction(+:count)
        {
            unsigned int seed = (unsigned int)(123456789 + omp_get_thread_num() * 987654321 + 1);

            #pragma omp for schedule(static)
            for (long long i = 0; i < n; i++) {
                double x = get_rand(&seed);
                double y = get_rand(&seed);
                if (x * x + y * y <= 1.0) {
                    count++;
                }
            }
        }

        double pi = 4.0 * (double)count / (double)n;
        double error = fabs(pi - PI_ACTUAL);

        printf("%-14lld %-16.8f %-16.8f\n", n, pi, error);

        if (fp) {
            fprintf(fp, "%lld,%.8f,%.8f\n", n, pi, error);
        }
    }

    if (fp) {
        fclose(fp);
    }

    return 0;
}
