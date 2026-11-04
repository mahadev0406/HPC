# HPC Lab 06 - Message Passing Interface (MPI)

**Name:** D Mahadev  
**Roll No:** S20240030360  
**Course:** High Performance Computing (HPC)  
**Topic:** Distributed-Memory Parallel Programming with MPI  

---

## Overview

This lab introduces distributed-memory parallel computing using the **Message Passing Interface (MPI)**. Unlike shared-memory models (OpenMP/Pthreads) where threads communicate via shared RAM, MPI processes have completely private address spaces and communicate by sending and receiving messages over an interconnect.

The lab consists of 5 core problems exploring standard MPI communication paradigms:
1. **Problem 1 (`problem1_hello.c`)**: Environment initialization, rank determination, and parallel execution.
2. **Problem 2 (`problem2_blocking.c`)**: Synchronous/blocking point-to-point communication (`MPI_Send` / `MPI_Recv`) and latency/bandwidth benchmarking across multiple payload sizes (1 MB, 10 MB, 50 MB).
3. **Problem 3 (`problem3_nonblocking.c`)**: Asynchronous/non-blocking communication (`MPI_Isend` / `MPI_Irecv` / `MPI_Wait`) demonstrating computation-communication overlap.
4. **Problem 4 (`problem4_ring.c`)**: Logical 1D Ring communication using atomic `MPI_Sendrecv` to prevent communication deadlocks.
5. **Problem 5 (`problem5_grid.c`)**: 2D Cartesian Mesh/Grid neighbor exchange using `MPI_Sendrecv` with non-periodic boundary conditions (`MPI_PROC_NULL`).

---

## Detailed Problem Breakdown

### Problem 1: MPI Hello World (`problem1_hello.c`)
- **Objective:** Initialize the MPI execution environment and verify multi-process execution.
- **Key Concepts:**
  - `MPI_Init(&argc, &argv)`: Initializes the MPI execution environment.
  - `MPI_Comm_rank(MPI_COMM_WORLD, &rank)`: Assigns a unique integer ID ($0 \dots P-1$) to each process.
  - `MPI_Comm_size(MPI_COMM_WORLD, &size)`: Retrieves the total number of processes $P$ launched.
  - `MPI_Finalize()`: Cleans up and terminates the MPI environment.
- **Output:** Every process prints its unique rank and the total process count. Execution order among processes is non-deterministic.

---

### Problem 2: Blocking Communication Benchmark (`problem2_blocking.c`)
- **Objective:** Measure the round-trip latency and transfer times for blocking point-to-point communication.
- **Workflow:**
  - Rank 0 allocates and initializes integer payloads of 1 MB (250,000 ints), 10 MB (2,500,000 ints), and 50 MB (12,500,000 ints).
  - Across 3 independent trials per size:
    - `MPI_Barrier(MPI_COMM_WORLD)` synchronizes ranks.
    - Rank 0 sends the buffer to Rank 1 via `MPI_Send()`.
    - Rank 1 receives into a local buffer via `MPI_Recv()`.
    - Rank 1 calculates elapsed transfer time using `MPI_Wtime()` and transmits the measured duration back to Rank 0.
    - Rank 0 tabulates Trial 1, Trial 2, Trial 3, and the average transfer time.
- **Characteristics:** `MPI_Send` and `MPI_Recv` block until the buffer can safely be modified or the message has been fully received into user memory.

---

### Problem 3: Non-Blocking Overlap (`problem3_nonblocking.c`)
- **Objective:** Overlap communication latency with active CPU computation using non-blocking primitives.
- **Workflow:**
  - Rank 0 initiates an asynchronous send with `MPI_Isend()`.
  - Rank 1 initiates an asynchronous receive with `MPI_Irecv()`.
  - Both processes immediately enter an intensive computational loop (1,000,000 square root calculations) while the network interface transfers data in the background.
  - Processes synchronize at `MPI_Wait(&req, MPI_STATUS_IGNORE)` to ensure data transfer has finished before reading or freeing the buffer.
- **Advantage:** Hides message transmission latency under useful arithmetic work.

---

### Problem 4: 1D Ring Topology (`problem4_ring.c`)
- **Objective:** Transmit data around a closed 1D ring of $P$ processes without circular-wait deadlocks.
- **Topology Formulation:**
  $$\text{next} = (\text{rank} + 1) \pmod P$$
  $$\text{prev} = (\text{rank} - 1 + P) \pmod P$$
- **Deadlock Avoidance:**
  - Using naive `MPI_Send` followed by `MPI_Recv` on all processes simultaneously causes an immediate deadlock because all processes block waiting for a receiver.
  - `MPI_Sendrecv()` atomically schedules both send and receive operations, internally managing buffering to eliminate deadlock.

---

### Problem 5: 2D Cartesian Grid Neighbor Exchange (`problem5_grid.c`)
- **Objective:** Map $P$ processes onto a 2D grid of size $R \times C$ and exchange boundary data with 4 neighbors (Up, Down, Left, Right).
- **Grid Layout Calculation:**
  - $R$ is chosen as the largest factor of $P$ such that $R \le \sqrt{P}$, and $C = P / R$.
  - Coordinates: $\text{row} = \text{rank} / C$, $\text{col} = \text{rank} \pmod C$.
- **Boundary Handling (`MPI_PROC_NULL`):**
  - Boundary nodes that lack a neighbor in a given direction assign that neighbor rank to `MPI_PROC_NULL`.
  - MPI operations targeting `MPI_PROC_NULL` return immediately with no effect, eliminating cumbersome edge-case branches.

---

## Compilation & Execution

A `Makefile` is provided for automatic compilation:

```bash
# Compile all programs
make

# Clean compiled binaries
make clean
```

### Manual Compilation Commands
```bash
mpicc -O2 -Wall problem1_hello.c -o problem1_hello
mpicc -O2 -Wall problem2_blocking.c -o problem2_blocking -lm
mpicc -O2 -Wall problem3_nonblocking.c -o problem3_nonblocking -lm
mpicc -O2 -Wall problem4_ring.c -o problem4_ring
mpicc -O2 -Wall problem5_grid.c -o problem5_grid -lm
```

### Running the Programs
```bash
# Problem 1 (e.g. 4 processes)
mpirun -np 4 ./problem1_hello

# Problem 2 (2 processes required)
mpirun -np 2 ./problem2_blocking

# Problem 3 (2 processes required)
mpirun -np 2 ./problem3_nonblocking

# Problem 4 (e.g. 4 or 8 processes)
mpirun -np 4 ./problem4_ring

# Problem 5 (e.g. 4, 6, 8, 9, or 16 processes)
mpirun -np 6 ./problem5_grid
```

---

## Output Screenshots

The execution outputs captured during laboratory validation are stored in the root of `lab 06/`:
- `1.png` - Output of Problem 1 (MPI Hello World)
- `2.png` - Output of Problem 2 (Blocking Communication Timing Benchmark)
- `3.png` - Output of Problem 3 (Non-Blocking Overlap Timing Benchmark)
- `4.png` - Output of Problem 4 (1D Ring Exchange)
- `5.png` - Output of Problem 5 (2D Grid Neighbor Exchange)

