# High Performance Computing (HPC) Laboratory

**Author:** D Mahadev  
**Roll No:** S20240030360  
**Institution:** Indian Institute of Information Technology Sri City (IIIT Sri City)  
**Semester:** 5th Semester  
**Course:** High Performance Computing (HPC)  

---

## Repository Structure & Overview

This repository contains comprehensive source code, documentation, benchmarks, and experimental reports for the High Performance Computing laboratory assignments covering shared-memory multithreading (Pthreads, OpenMP), massively parallel GPU computing (CUDA), and distributed-memory message passing (MPI).

| Directory | Topic / Paradigm | Description |
|---|---|---|
| [`Tutorial_00/`](./Tutorial_00) | **Performance Profiling (GPROF)** | Comparative performance profiling of Bubble Sort and Quick Sort under `-O0`, `-O2`, and `-O3` compiler optimization flags using GNU GPROF. |
| [`Tutorial_01/`](./Tutorial_01) | **Network-on-Chip (NoC)** | Simulation and thermal/latency analysis of 8x8 Mesh vs. 8x8 Torus topologies under varying packet injection rates using BookSim. |
| [`Tutorial_02/`](./Tutorial_02) | **POSIX Threads (Pthreads)** | Shared-memory multithreading in C: Monte Carlo Pi estimation, 3x3 Sobel convolution edge detection, and deadlock-free Dining Philosophers. |
| [`Lab_04/`](./Lab_04) | **OpenMP Multithreading** | OpenMP directive-based parallelism: critical sections for race conditions, static/dynamic scheduling analysis with `nowait`, and parallel Monte Carlo Pi. |
| [`Lab_05/`](./Lab_05) | **CUDA GPU Architecture** | Introduction to GPU computing: device properties query, 1D/2D grid & block thread mapping, image brightness scaling, and 2D matrix addition. |
| [`Lab_06/`](./Lab_06) | **MPI Message Passing** | Distributed-memory communication: environment setup, blocking communication benchmarks (1 MB - 50 MB), non-blocking computation-communication overlap, 1D ring exchange, and 2D Cartesian grid exchange. |
| [`Lab_07/`](./Lab_07) | **Advanced MPI & CUDA** | MPI block-cyclic array distribution with `MPI_Scatterv`/`MPI_Reduce` and GPU-accelerated dense matrix multiplication using 2D CUDA thread blocks. |

---

## Technologies & Compilers

- **C / C++**: GCC / Clang
- **Profiling**: GNU GPROF
- **Shared Memory**: POSIX Threads (`-pthread`), OpenMP (`-fopenmp`)
- **GPU Computing**: NVIDIA CUDA Toolkit (`nvcc`, tested on NVIDIA T4 via Google Colab and local GPUs)
- **Distributed Memory**: OpenMPI / MPICH (`mpicc`, `mpirun`)
- **Analysis & Visualization**: Python (Matplotlib, NumPy)
