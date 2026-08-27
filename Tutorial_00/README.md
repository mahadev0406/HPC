# Performance Profiling and Optimization using GPROF

## Objective

This project compares the performance of Bubble Sort and Quick Sort using execution time and GPROF profiling.

## Requirements

- Ubuntu Linux
- GCC Compiler
- GNU GPROF

## Compile without Optimization

```bash
gcc -O0 -pg mysort.c -o mysort
```

## Run Program

```bash
./mysort
```

## Measure Execution Time

```bash
time ./mysort
```

## Generate GPROF Report

```bash
gprof mysort gmon.out > myreport.txt
```

## Compile with O2

```bash
gcc -O2 -pg mysort.c -o mysort_O2
```

## Compile with O3

```bash
gcc -O3 -pg mysort.c -o mysort_O3
```

## Conclusion

Quick Sort performed much better than Bubble Sort. Compiler optimizations (-O2 and -O3) reduced the execution time.
