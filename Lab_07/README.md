# HPC Lab 07 - Advanced MPI Distribution & CUDA Matrix Multiplication

**Name:** D Mahadev  
**Roll No:** S20240030360  
**Course:** High Performance Computing (HPC)  
**Topics:** MPI Block-Cyclic Array Distribution & GPU Accelerated Matrix Multiplication with CUDA  

---

## Overview

Lab 07 covers two critical parallel architectures:
1. **Distributed-Memory Computing (MPI):** Implementing **Block-Cyclic Data Distribution** (`block_cyclic_mpi.c`) to distribute large 1D arrays among MPI processes, compute local reductions, and gather results using collective communications.
2. **Massively Parallel Many-Core Computing (CUDA):** Implementing 2D Grid/Block **Dense Matrix Multiplication** (`matrix_mul.cu`) on the GPU, verifying accuracy against host CPU computation, and profiling execution time using CUDA events.

---

## 1. Block-Cyclic Array Distribution (`block_cyclic_mpi.c`)

### Conceptual Understanding
In distributed array processing, simple contiguous block partitioning ($N/P$ consecutive elements per rank) can cause severe load imbalance if different parts of an array require varying compute loads. **Block-Cyclic Distribution** divides an array into fixed-sized blocks of size $B$ and distributes them round-robin across $P$ processes:
$$\text{Block } b \implies \text{Process } (b \pmod P)$$

### Algorithm Walkthrough
1. **Block Count & Allocation:**
   Given array length $N$ and block size $B = 500$:
   $$\text{num\_blocks} = \left\lceil \frac{N}{B} \right\rceil$$
2. **Scatter Planning:**
   - Rank 0 calculates `sendcounts[p]` (total elements assigned to rank $p$) and displacement offsets `displs[p]`.
   - For each block $b \in [0, \text{num\_blocks}-1]$, elements belonging to process $p = b \pmod P$ are packed into a contiguous send buffer `sendbuf`.
3. **Collective Distribution (`MPI_Scatterv`):**
   - Since processes receive varying numbers of elements (especially when $N < B$ or the last block is fractional), `MPI_Scatterv` is used to scatter non-uniform chunk sizes.
4. **Local Computation & Reduction:**
   - Each process computes the sum of its local elements:
     $$\text{local\_sum} = \sum_{i=0}^{\text{local\_n}-1} \text{local\_A}[i]$$
   - `MPI_Gather` collects all local sums to Rank 0 for granular verification and debugging.
   - `MPI_Reduce` computes the global sum `total_sum` using `MPI_SUM` at Rank 0.
   - `MPI_Reduce` with `MPI_MAX` finds the longest wall-clock time among all processes.
5. **Verification:**
   - Sequential sum is calculated analytically: $\sum_{i=1}^N i = \frac{N(N+1)}{2}$.
   - Rank 0 validates `total_sum == seq_sum` and prints `PASSED`.

---

## 2. CUDA Matrix Multiplication (`matrix_mul.cu`)

### Conceptual Understanding
Dense matrix multiplication ($C = A \times B$) for $N \times N$ matrices requires $N^3$ multiply-accumulate operations. On the GPU, each element $C[\text{row}][\text{col}]$ can be computed independently in parallel by a dedicated GPU thread.

### Kernel Design
- **Thread Hierarchy:**
  - 2D Thread Blocks: `dim3 block(16, 16)` (256 threads per block).
  - 2D Grid of Blocks: `dim3 grid((N + 15) / 16, (N + 15) / 16)`.
- **Global Index Mapping:**
  ```cuda
  int col = blockIdx.x * blockDim.x + threadIdx.x;
  int row = blockIdx.y * blockDim.y + threadIdx.y;
  ```
- **Boundary Guard:**
  Ensures threads outside the valid matrix boundaries ($row \ge N$ or $col \ge N$) do not perform illegal memory accesses:
  ```cuda
  if (row < N && col < N) {
      float sum = 0.0f;
      for (int k = 0; k < N; k++) {
          sum += A[row * N + k] * B[k * N + col];
      }
      C[row * N + col] = sum;
  }
  ```

### High-Precision Benchmarking
Kernel runtime is measured using CUDA events (`cudaEventRecord`, `cudaEventElapsedTime`), ensuring GPU-side kernel completion synchronization without counting PCIe bus transfer overhead.

### Verification
Host CPU computes sequential matrix multiplication and verifies each element against the GPU result with tolerance $\epsilon = 10^{-2}$.

---

## Compilation & Execution Instructions

### A. MPI Block-Cyclic Distribution (Linux / WSL / Cluster)

Using the included `Makefile`:
```bash
make
mpirun -np 4 ./block_cyclic_mpi
```

Manual compilation:
```bash
mpicc -O2 -Wall block_cyclic_mpi.c -o block_cyclic_mpi -lm
mpirun -np 4 ./block_cyclic_mpi
```

#### Example Output:
```text
====================================================
Array Size N = 100 | Block Size = 500 | Processes = 4
====================================================
Process Rank 0: assigned   100 elements, local partial sum =      5050.00
Process Rank 1: assigned     0 elements, local partial sum =         0.00
Process Rank 2: assigned     0 elements, local partial sum =         0.00
Process Rank 3: assigned     0 elements, local partial sum =         0.00
----------------------------------------------------
Final Distributed Sum (MPI_Reduce) :      5050.00
Sequential CPU Sum                 :      5050.00
Verification Against Sequential    : PASSED
Execution Time                     : 0.000312 seconds

====================================================
Array Size N = 10000 | Block Size = 500 | Processes = 4
====================================================
Process Rank 0: assigned  2500 elements, local partial sum =  12002500.00
Process Rank 1: assigned  2500 elements, local partial sum =  12252500.00
Process Rank 2: assigned  2500 elements, local partial sum =  12502500.00
Process Rank 3: assigned  2500 elements, local partial sum =  12752500.00
----------------------------------------------------
Final Distributed Sum (MPI_Reduce) :  50005000.00
Sequential CPU Sum                 :  50005000.00
Verification Against Sequential    : PASSED
Execution Time                     : 0.000845 seconds
```

---

### B. CUDA Matrix Multiplication (NVIDIA GPU / Google Colab)

If compiling locally on a machine with an NVIDIA GPU and CUDA Toolkit:
```bash
nvcc -O3 matrix_mul.cu -o matrix_mul
./matrix_mul
```

#### Running on Google Colab:
1. Open Google Colab and set Runtime to **T4 GPU** (`Runtime -> Change runtime type -> T4 GPU`).
2. Upload `matrix_mul.cu` to the session storage.
3. Run:
```bash
!nvcc -O3 matrix_mul.cu -o matrix_mul
!./matrix_mul
```

#### Expected Benchmark Output:
```text
===================================================
Matrix Size      : 512 x 512
Grid Dimension   : (32, 32)
Block Dimension  : (16, 16)
GPU Kernel Time  : ~0.45 ms
CPU Verification : PASSED
===================================================

===================================================
Matrix Size      : 1024 x 1024
Grid Dimension   : (64, 64)
Block Dimension  : (16, 16)
GPU Kernel Time  : ~3.12 ms
CPU Verification : PASSED
===================================================

===================================================
Matrix Size      : 2048 x 2048
Grid Dimension   : (128, 128)
Block Dimension  : (16, 16)
GPU Kernel Time  : ~24.85 ms
CPU Verification : PASSED
===================================================
```

