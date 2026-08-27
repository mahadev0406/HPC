#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846

long long total_in_circle = 0;
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

struct thread_args {
    int id;
    long long points;
    unsigned int seed;
};

void* compute_pi(void* arg) {
    struct thread_args *args = (struct thread_args*)arg;
    long long local_circle = 0;
    unsigned int seed = args->seed;

    for (long long i = 0; i < args->points; i++) {
        double x = (double)rand_r(&seed) / RAND_MAX;
        double y = (double)rand_r(&seed) / RAND_MAX;
        if (x * x + y * y <= 1.0) {
            local_circle++;
        }
    }

    pthread_mutex_lock(&lock);
    total_in_circle += local_circle;
    pthread_mutex_unlock(&lock);

    return NULL;
}

int main(int argc, char *argv[]) {
    long long n = 10000000;
    int num_threads = 4;

    if (argc > 1) n = atoll(argv[1]);
    if (argc > 2) num_threads = atoi(argv[2]);

    if (n <= 0 || num_threads <= 0) {
        printf("Invalid input\n");
        return 1;
    }

    pthread_t threads[num_threads];
    struct thread_args args[num_threads];

    long long base_pts = n / num_threads;
    long long rem = n % num_threads;

    total_in_circle = 0;

    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);

    for (int i = 0; i < num_threads; i++) {
        args[i].id = i;
        args[i].points = base_pts + (i < rem ? 1 : 0);
        args[i].seed = 12345 + (i * 7919);
        pthread_create(&threads[i], NULL, compute_pi, (void*)&args[i]);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    clock_gettime(CLOCK_MONOTONIC, &end);
    double time_taken = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;

    double pi_est = 4.0 * (double)total_in_circle / (double)n;
    double error = fabs(pi_est - PI);

    printf("Points: %lld\n", n);
    printf("Threads: %d\n", num_threads);
    printf("Estimated Pi: %.8f\n", pi_est);
    printf("Actual Pi: %.8f\n", PI);
    printf("Error: %.8f\n", error);
    printf("Time: %.6f s\n", time_taken);

    pthread_mutex_destroy(&lock);
    return 0;
}
