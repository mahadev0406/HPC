#include <stdio.h>
#include <stdlib.h>

__global__ void addBrightness(unsigned char *input, unsigned char *output, int width, int height, int brightness) {
    int col = blockIdx.x * blockDim.x + threadIdx.x;
    int row = blockIdx.y * blockDim.y + threadIdx.y;

    if (row < height && col < width) {
        int idx = row * width + col;
        int val = input[idx] + brightness;

        if (val > 255) {
            val = 255;
        } else if (val < 0) {
            val = 0;
        }

        output[idx] = (unsigned char)val;
    }
}

int main() {
    int width = 512;
    int height = 512;
    int totalPixels = width * height;
    int size = totalPixels * sizeof(unsigned char);
    int brightness = 20;

    unsigned char *h_input = (unsigned char *)malloc(size);
    unsigned char *h_output = (unsigned char *)malloc(size);

    // Initialize test pixel values
    for (int i = 0; i < totalPixels; i++) {
        h_input[i] = (unsigned char)(i % 256);
    }

    unsigned char *d_input, *d_output;
    cudaMalloc(&d_input, size);
    cudaMalloc(&d_output, size);

    cudaMemcpy(d_input, h_input, size, cudaMemcpyHostToDevice);

    dim3 block(16, 16);
    dim3 grid(32, 32);

    addBrightness<<<grid, block>>>(d_input, d_output, width, height, brightness);
    cudaDeviceSynchronize();

    cudaMemcpy(h_output, d_output, size, cudaMemcpyDeviceToHost);

    // Print a few sample pixel comparisons
    printf("Sample Pixel Verifications (Brightness increase = %d):\n", brightness);
    int sampleIndices[] = {0, 100, 200, 240, 250, 511, 262143};
    int numSamples = sizeof(sampleIndices) / sizeof(sampleIndices[0]);

    for (int i = 0; i < numSamples; i++) {
        int idx = sampleIndices[i];
        printf("Pixel %d: Original = %d -> Updated = %d\n", idx, h_input[idx], h_output[idx]);
    }

    cudaFree(d_input);
    cudaFree(d_output);
    free(h_input);
    free(h_output);

    return 0;
}
