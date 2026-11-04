#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <cuda_runtime.h>

__global__ void matMulKernel(float *A, float *B, float *C, int N) {
    int col = blockIdx.x * blockDim.x + threadIdx.x;
    int row = blockIdx.y * blockDim.y + threadIdx.y;

    if (row < N && col < N) {
        float sum = 0.0f;
        for (int k = 0; k < N; k++) {
            sum += A[row * N + k] * B[k * N + col];
        }
        C[row * N + col] = sum;
    }
}

void matMulCPU(float *A, float *B, float *C, int N) {
    for (int i = 0; i < N * N; i++) {
        C[i] = 0.0f;
    }
    for (int i = 0; i < N; i++) {
        for (int k = 0; k < N; k++) {
            float a = A[i * N + k];
            for (int j = 0; j < N; j++) {
                C[i * N + j] += a * B[k * N + j];
            }
        }
    }
}

int verify(float *C_gpu, float *C_cpu, int N) {
    for (int i = 0; i < N * N; i++) {
        if (fabs(C_gpu[i] - C_cpu[i]) > 1e-2f) {
            return 0;
        }
    }
    return 1;
}

int main() {
    int sizes[3] = {512, 1024, 2048};

    for (int s = 0; s < 3; s++) {
        int N = sizes[s];
        size_t bytes = N * N * sizeof(float);

        float *h_A = (float *)malloc(bytes);
        float *h_B = (float *)malloc(bytes);
        float *h_C_gpu = (float *)malloc(bytes);
        float *h_C_cpu = (float *)malloc(bytes);

        for (int i = 0; i < N * N; i++) {
            h_A[i] = (float)(rand() % 5);
            h_B[i] = (float)(rand() % 5);
        }

        float *d_A, *d_B, *d_C;
        cudaMalloc((void **)&d_A, bytes);
        cudaMalloc((void **)&d_B, bytes);
        cudaMalloc((void **)&d_C, bytes);

        cudaMemcpy(d_A, h_A, bytes, cudaMemcpyHostToDevice);
        cudaMemcpy(d_B, h_B, bytes, cudaMemcpyHostToDevice);

        dim3 block(16, 16);
        dim3 grid((N + block.x - 1) / block.x, (N + block.y - 1) / block.y);

        cudaEvent_t start, stop;
        cudaEventCreate(&start);
        cudaEventCreate(&stop);

        cudaEventRecord(start);
        matMulKernel<<<grid, block>>>(d_A, d_B, d_C, N);
        cudaEventRecord(stop);

        cudaEventSynchronize(stop);

        float gpu_ms = 0.0f;
        cudaEventElapsedTime(&gpu_ms, start, stop);

        cudaMemcpy(h_C_gpu, d_C, bytes, cudaMemcpyDeviceToHost);

        matMulCPU(h_A, h_B, h_C_cpu, N);

        int passed = verify(h_C_gpu, h_C_cpu, N);

        printf("===================================================\n");
        printf("Matrix Size      : %d x %d\n", N, N);
        printf("Grid Dimension   : (%d, %d)\n", grid.x, grid.y);
        printf("Block Dimension  : (%d, %d)\n", block.x, block.y);
        printf("GPU Kernel Time  : %.3f ms (%.6f s)\n", gpu_ms, gpu_ms / 1000.0f);
        if (passed) {
            printf("CPU Verification : PASSED\n");
        } else {
            printf("CPU Verification : FAILED\n");
        }
        printf("===================================================\n\n");

        cudaEventDestroy(start);
        cudaEventDestroy(stop);
        cudaFree(d_A);
        cudaFree(d_B);
        cudaFree(d_C);

        free(h_A);
        free(h_B);
        free(h_C_gpu);
        free(h_C_cpu);
    }

    return 0;
}

