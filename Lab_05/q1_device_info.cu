#include <stdio.h>

int main() {
    int count = 0;
    cudaError_t err = cudaGetDeviceCount(&count);

    if (err != cudaSuccess || count == 0) {
        printf("No CUDA devices found\n");
        return 0;
    }

    for (int i = 0; i < count; i++) {
        cudaDeviceProp prop;
        cudaGetDeviceProperties(&prop, i);

        printf("Device %d: %s\n", i, prop.name);
        printf("Global memory: %zu bytes\n", prop.totalGlobalMem);
        printf("Shared memory per block: %zu bytes\n", prop.sharedMemPerBlock);
        printf("Multiprocessors: %d\n", prop.multiProcessorCount);
        printf("Max threads per block: %d\n", prop.maxThreadsPerBlock);
        printf("Max grid size: (%d, %d, %d)\n", prop.maxGridSize[0], prop.maxGridSize[1], prop.maxGridSize[2]);
        printf("Compute capability: %d.%d\n", prop.major, prop.minor);
        printf("Warp size: %d\n\n", prop.warpSize);
    }

    return 0;
}
