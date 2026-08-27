# Question 2: Parallel Edge Detection

## Compile & Run

```bash
gcc -O2 serial_edge.c -o serial_edge -lm
gcc -O2 pthread_edge.c -o pthread_edge -pthread -lm

./serial_edge 4096
./pthread_edge 4096 4
```

## Output Screenshot

![Edge Detection Output](Screenshots/edge_detection_output.png)

## Graphs

![Threads vs Time](Screenshots/threads_vs_time.png)
![Threads vs Speedup](Screenshots/threads_vs_speedup.png)
![Threads vs Efficiency](Screenshots/threads_vs_efficiency.png)
