#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main(int argc, char **argv) {
    int rank, size;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (size < 2) {
        printf("Please run with at least 2 processes\n");
        MPI_Finalize();
        return 1;
    }

    int sizes[3]  = {250000, 2500000, 12500000};
    int mb[3]     = {1, 10, 50};
    int trials    = 3;
    int maxcount  = 12500000;

    int *sendbuf = NULL;
    int *recvbuf = NULL;

    if (rank == 0) {
        sendbuf = (int *)malloc(maxcount * sizeof(int));
        for (int i = 0; i < maxcount; i++)
            sendbuf[i] = i + 1;
    }

    if (rank == 1) {
        recvbuf = (int *)malloc(maxcount * sizeof(int));
    }

    double times[3][3];
    double dummy = 0.0;

    for (int s = 0; s < 3; s++) {
        int count = sizes[s];

        for (int t = 0; t < trials; t++) {
            MPI_Request req;

            MPI_Barrier(MPI_COMM_WORLD);
            double start = MPI_Wtime();

            if (rank == 0) {
                MPI_Isend(sendbuf, count, MPI_INT, 1, 0, MPI_COMM_WORLD, &req);
            }

            if (rank == 1) {
                MPI_Irecv(recvbuf, count, MPI_INT, 0, 0, MPI_COMM_WORLD, &req);
            }

            for (long i = 1; i <= 1000000; i++)
                dummy += sqrt((double)i) / i;

            if (rank == 0 || rank == 1) {
                MPI_Wait(&req, MPI_STATUS_IGNORE);
            }

            double elapsed = MPI_Wtime() - start;

            if (rank == 1) {
                printf("Size %d MB | Trial %d | first=%d last=%d\n",
                       mb[s], t + 1, recvbuf[0], recvbuf[count - 1]);
                MPI_Send(&elapsed, 1, MPI_DOUBLE, 0, 1, MPI_COMM_WORLD);
            }

            if (rank == 0) {
                MPI_Recv(&elapsed, 1, MPI_DOUBLE, 1, 1, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
                times[s][t] = elapsed;
            }
        }
    }

    if (rank == 0) {
        printf("\n--- Non-Blocking Communication Timing (dummy=%.2f) ---\n", dummy);
        printf("Size    Trial1      Trial2      Trial3      Average\n");

        for (int s = 0; s < 3; s++) {
            double avg = (times[s][0] + times[s][1] + times[s][2]) / 3.0;
            printf("%d MB   %.6f   %.6f   %.6f   %.6f\n",
                   mb[s], times[s][0], times[s][1], times[s][2], avg);
        }

        free(sendbuf);
    }

    if (rank == 1) {
        free(recvbuf);
    }

    MPI_Finalize();
    return 0;
}
