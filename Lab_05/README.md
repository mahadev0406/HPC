# CUDA Programming Assignment: Lab 05

This repository contains clean and straightforward CUDA C++ implementations for the Lab 05 assignments.

## Assignment Programs

1. **`q1_device_info.cu`**: Queries and prints properties of CUDA devices using `cudaGetDeviceCount()` and `cudaGetDeviceProperties()`.
2. **`q2_threads_blocks.cu`**: Demonstrates thread and block indexing by launching 3 blocks with 4 threads per block (12 total threads).
3. **`q3_matrix_2d_index.cu`**: Demonstrates 2D thread and block mapping for a 4×4 matrix using 2×2 blocks and 2D grid/block indexing.
4. **`q4_image_brightness.cu`**: Increases brightness of a 512×512 image array using `dim3 block(16, 16)` and `dim3 grid(32, 32)` with pixel clamping at 255.
5. **`q5_matrix_addition.cu`**: Performs element-wise addition of two 4×4 matrices using 2D indexing, copying results back to host memory.

## Running on Google Colab (Recommended)

Since standard laptops with integrated graphics (e.g., Intel Iris Xe) do not feature an NVIDIA GPU or local CUDA compiler, Google Colab provides a free cloud NVIDIA GPU environment (such as an NVIDIA T4).

Refer to [COLAB_INSTRUCTIONS.md](COLAB_INSTRUCTIONS.md) for full step-by-step instructions.

### Quick Colab Commands

In Google Colab notebook code cells (with T4 GPU runtime enabled):

```bash
# Check GPU
!nvidia-smi

# Question 1: Device Information
!nvcc q1_device_info.cu -o q1
!./q1

# Question 2: Threads and Blocks
!nvcc q2_threads_blocks.cu -o q2
!./q2

# Question 3: 2D Matrix Index Mapping
!nvcc q3_matrix_2d_index.cu -o q3
!./q3

# Question 4: Image Brightness
!nvcc q4_image_brightness.cu -o q4
!./q4

# Question 5: Matrix Addition
!nvcc q5_matrix_addition.cu -o q5
!./q5
```

## Screenshots Directory

The `screenshots/` folder is reserved for saving genuine screenshots of the code cells and actual execution outputs captured directly from Google Colab for your assignment submission.
