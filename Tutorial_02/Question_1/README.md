# Question 1: Monte Carlo Estimation of Pi

## Compile & Run

```bash
gcc -O2 serial_pi.c -o serial_pi -lm
gcc -O2 pthread_pi.c -o pthread_pi -pthread -lm

./serial_pi 10000000
./pthread_pi 10000000 4
```

## Output Screenshots

### Serial Output
![Serial Output](Screenshots/serial_pi_output.png)

### Parallel Output
![Parallel Output](Screenshots/pthread_pi_output.png)

## Graphs

![Points vs Pi](Screenshots/points_vs_pi.png)
![Points vs Error](Screenshots/points_vs_error.png)
![Threads vs Time](Screenshots/threads_vs_time.png)
![Threads vs Speedup](Screenshots/threads_vs_speedup.png)
![Threads vs Efficiency](Screenshots/threads_vs_efficiency.png)
