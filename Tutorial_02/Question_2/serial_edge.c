#include <stdio.h>
#include <stdlib.h>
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

void make_sample_image(unsigned char *img, int n) {
    for (int y = 0; y < n; y++) {
        for (int x = 0; x < n; x++) {
            img[y * n + x] = (x + y) % 256;
        }
    }
}

int main(int argc, char *argv[]) {
    int n = 2048;
    if (argc > 1) n = atoi(argv[1]);

    if (n < 3) {
        printf("Size must be at least 3\n");
        return 1;
    }

    unsigned char *input = (unsigned char*)malloc(n * n);
    unsigned char *output = (unsigned char*)calloc(n * n, 1);

    make_sample_image(input, n);

    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);

    for (int y = 1; y < n - 1; y++) {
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

    clock_gettime(CLOCK_MONOTONIC, &end);
    double time_taken = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;

    printf("Image Size: %d x %d\n", n, n);
    printf("Time: %.6f s\n", time_taken);

    free(input);
    free(output);
    return 0;
}
