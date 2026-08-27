#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <math.h>

int Gx[3][3] = {
    {-1, 0, 1},
    {-2, 0, 2},
    {-1, 0, 1}
};

int Gy[3][3] = {
    {-1, -2, -1},
    { 0,  0,  0},
    { 1,  2,  1}
};

struct thread_args {
    int id;
    int start_row;
    int end_row;
    int n;
    unsigned char *input;
    unsigned char *output;
};

void* edge_worker(void *arg) {
    struct thread_args *args = (struct thread_args*)arg;
    int n = args->n;
    unsigned char *input = args->input;
    unsigned char *output = args->output;

    for (int y = args->start_row; y < args->end_row; y++) {
        for (int x = 1; x < n - 1; x++) {
            int sum_x = 0;
            int sum_y = 0;

            for (int ky = -1; ky <= 1; ky++) {
                for (int kx = -1; kx <= 1; kx++) {
                    int p = input[(y + ky) * n + (x + kx)];
                    sum_x += p * Gx[ky + 1][kx + 1];
                    sum_y += p * Gy[ky + 1][kx + 1];
                }
            }

            int mag = (int)sqrt(sum_x * sum_x + sum_y * sum_y);
            if (mag > 255) mag = 255;
            output[y * n + x] = (unsigned char)mag;
        }
    }

    return NULL;
}

void make_sample_image(unsigned char *img, int n) {
    for (int y = 0; y < n; y++) {
        for (int x = 0; x < n; x++) {
            img[y * n + x] = (x + y) % 256;
        }
    }
}

int main(int argc, char *argv[]) {
    int n = 2048;
    int num_threads = 4;

    if (argc > 1) n = atoi(argv[1]);
    if (argc > 2) num_threads = atoi(argv[2]);

    if (n < 3 || num_threads <= 0) {
        printf("Invalid arguments\n");
        return 1;
    }

    unsigned char *input = (unsigned char*)malloc(n * n);
    unsigned char *output = (unsigned char*)calloc(n * n, 1);

    make_sample_image(input, n);

    pthread_t threads[num_threads];
    struct thread_args args[num_threads];

    int total_rows = n - 2;
    int base_rows = total_rows / num_threads;
    int rem = total_rows % num_threads;

    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);

    int cur_start = 1;
    for (int i = 0; i < num_threads; i++) {
        int rows = base_rows + (i < rem ? 1 : 0);
        args[i].id = i;
        args[i].start_row = cur_start;
        args[i].end_row = cur_start + rows;
        args[i].n = n;
        args[i].input = input;
        args[i].output = output;

        pthread_create(&threads[i], NULL, edge_worker, (void*)&args[i]);
        cur_start += rows;
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    clock_gettime(CLOCK_MONOTONIC, &end);
    double time_taken = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;

    printf("Image Size: %d x %d\n", n, n);
    printf("Threads: %d\n", num_threads);
    printf("Time: %.6f s\n", time_taken);

    free(input);
    free(output);
    return 0;
}
