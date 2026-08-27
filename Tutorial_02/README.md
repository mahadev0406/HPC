# Tutorial 02: Pthreads

## Questions

- **Question 1**: Monte Carlo Pi estimation using serial and Pthreads.
- **Question 2**: 3x3 Edge detection (Sobel) using Pthreads.
- **Question 3**: Dining Philosophers problem using Pthreads.

## Compile & Run

### Question 1
```bash
gcc -O2 serial_pi.c -o serial_pi -lm
gcc -O2 pthread_pi.c -o pthread_pi -pthread -lm
./serial_pi 10000000
./pthread_pi 10000000 4
```

### Question 2
```bash
gcc -O2 serial_edge.c -o serial_edge -lm
gcc -O2 pthread_edge.c -o pthread_edge -pthread -lm
./serial_edge 2048
./pthread_edge 2048 4
```

### Question 3
```bash
gcc -O2 dining_philosophers.c -o dining_philosophers -pthread
./dining_philosophers
```
