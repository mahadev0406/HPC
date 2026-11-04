# HPC Lab 04 - OpenMP

## Files

- `q1_race_condition.c`: Normal shared-array update vs update using `#pragma omp critical`.
- `q2_scheduling.c`: Loop scheduling (`static`, `static, 1`, `dynamic, 1`) and `nowait` clause.
- `q3_monte_carlo_pi.c`: Monte Carlo estimation of Pi using OpenMP (samples: 10 to 10^9).
- `plot_graphs.py`: Generates the two required graphs from the CSV output.

## Waiting Time & nowait (Question 2)

- Under `schedule(static)` with 2 threads, Thread 0 executes the light chunk ($i = 1 \dots n/2$) of Loop 1 and waits at the implicit barrier for Thread 1 to finish the heavy chunk ($i = n/2 \dots n$).
- In Loop 2, the reverse occurs: Thread 1 finishes early and waits for Thread 0.
- Each thread spends $\approx 25\%$ to $33\%$ of its parallel region time idle at barriers.
- Adding the `nowait` clause to the first loop (`#pragma omp for schedule(static) nowait`) removes the barrier. Thread 0 immediately starts Loop 2 while Thread 1 finishes Loop 1, overlapping their complementary workloads and eliminating idle waiting time.

## Compilation (Windows PowerShell)

```powershell
gcc -fopenmp -Wall -O2 q1_race_condition.c -o output/q1_race_condition.exe
gcc -fopenmp -Wall -O2 q2_scheduling.c -o output/q2_scheduling.exe
gcc -fopenmp -Wall -O2 q3_monte_carlo_pi.c -o output/q3_monte_carlo_pi.exe
```

## Running (Windows PowerShell)

```powershell
.\output\q1_race_condition.exe
.\output\q2_scheduling.exe
.\output\q3_monte_carlo_pi.exe
python plot_graphs.py
```

## Graphs Generated

- `output/graph1_points_vs_pi.png`: Number of Points vs Estimated Pi
- `output/graph2_error_vs_samples.png`: Sample Size vs Estimation Error
