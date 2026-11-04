#include <stdio.h>

__global__ void mapMatrix(int rows, int cols) {
    int row = blockIdx.y * blockDim.y + threadIdx.y;
    int col = blockIdx.x * blockDim.x + threadIdx.x;

    if (row < rows && col < cols) {
        printf("Position: (%d, %d) Block: (%d, %d) Thread: (%d, %d)\n",
               row, col, blockIdx.x, blockIdx.y, threadIdx.x, threadIdx.y);
    }
}

int main() {
    int rows = 4;
    int cols = 4;

    dim3 block(2, 2);
    dim3 grid((cols + block.x - 1) / block.x, (rows + block.y - 1) / block.y);

    mapMatrix<<<grid, block>>>(rows, cols);
    cudaDeviceSynchronize();

    return 0;
}
