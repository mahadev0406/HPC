#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

int main(int argc, char *argv[]) {
    int rank, size;
    int test_sizes[2] = {100, 10000};
    int block_size = 500;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    for (int t = 0; t < 2; t++) {
        int n = test_sizes[t];
        double *A = NULL;
        double *sendbuf = NULL;
        double seq_sum = 0.0;

        int num_blocks = (n + block_size - 1) / block_size;
        int *sendcounts = (int *)calloc(size, sizeof(int));
        int *displs = (int *)calloc(size, sizeof(int));

        for (int b = 0; b < num_blocks; b++) {
            int p = b % size;
            int start = b * block_size;
            int len = (start + block_size > n) ? (n - start) : block_size;
            sendcounts[p] += len;
        }

        displs[0] = 0;
        for (int i = 1; i < size; i++) {
            displs[i] = displs[i - 1] + sendcounts[i - 1];
        }

        if (rank == 0) {
            A = (double *)malloc(n * sizeof(double));
            for (int i = 0; i < n; i++) {
                A[i] = (double)(i + 1);
                seq_sum += A[i];
            }

            sendbuf = (double *)malloc(n * sizeof(double));
            int *offsets = (int *)malloc(size * sizeof(int));
            for (int i = 0; i < size; i++) {
                offsets[i] = displs[i];
            }

            for (int b = 0; b < num_blocks; b++) {
                int p = b % size;
                int start = b * block_size;
                int len = (start + block_size > n) ? (n - start) : block_size;
                for (int j = 0; j < len; j++) {
                    sendbuf[offsets[p]++] = A[start + j];
                }
            }
            free(offsets);
        }

        int local_n = sendcounts[rank];
        double *local_A = NULL;
        if (local_n > 0) {
            local_A = (double *)malloc(local_n * sizeof(double));
        }

        MPI_Barrier(MPI_COMM_WORLD);
        double t1 = MPI_Wtime();

        MPI_Scatterv(sendbuf, sendcounts, displs, MPI_DOUBLE,
                     local_A, local_n, MPI_DOUBLE,
                     0, MPI_COMM_WORLD);

        double local_sum = 0.0;
        for (int i = 0; i < local_n; i++) {
            local_sum += local_A[i];
        }

        double *gathered_sums = NULL;
        if (rank == 0) {
            gathered_sums = (double *)malloc(size * sizeof(double));
        }

        MPI_Gather(&local_sum, 1, MPI_DOUBLE, gathered_sums, 1, MPI_DOUBLE, 0, MPI_COMM_WORLD);

        double total_sum = 0.0;
        MPI_Reduce(&local_sum, &total_sum, 1, MPI_DOUBLE, MPI_SUM, 0, MPI_COMM_WORLD);

        double t2 = MPI_Wtime();
        double local_time = t2 - t1;
        double max_time = 0.0;
        MPI_Reduce(&local_time, &max_time, 1, MPI_DOUBLE, MPI_MAX, 0, MPI_COMM_WORLD);

        if (rank == 0) {
            printf("====================================================\n");
            printf("Array Size N = %d | Block Size = %d | Processes = %d\n", n, block_size, size);
            printf("====================================================\n");
            for (int i = 0; i < size; i++) {
                printf("Process Rank %d: assigned %5d elements, local partial sum = %12.2f\n",
                       i, sendcounts[i], gathered_sums[i]);
            }
            printf("----------------------------------------------------\n");
            printf("Final Distributed Sum (MPI_Reduce) : %12.2f\n", total_sum);
            printf("Sequential CPU Sum                 : %12.2f\n", seq_sum);
            if (total_sum == seq_sum) {
                printf("Verification Against Sequential    : PASSED\n");
            } else {
                printf("Verification Against Sequential    : FAILED\n");
            }
            printf("Execution Time                     : %.6f seconds\n\n", max_time);

            free(A);
            free(sendbuf);
            free(gathered_sums);
        }

        if (local_A != NULL) {
            free(local_A);
        }
        free(sendcounts);
        free(displs);

        MPI_Barrier(MPI_COMM_WORLD);
    }

    MPI_Finalize();
    return 0;
}
