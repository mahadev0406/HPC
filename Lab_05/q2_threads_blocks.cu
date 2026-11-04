#include <stdio.h>

__global__ void printIDs() {
    int id = blockIdx.x * blockDim.x + threadIdx.x;
    printf("Block: %d Thread: %d Global ID: %d\n", blockIdx.x, threadIdx.x, id);
}

int main() {
    int blocks = 3;
    int threads = 4;

    printIDs<<<blocks, threads>>>();
    cudaDeviceSynchronize();

    return 0;
}
