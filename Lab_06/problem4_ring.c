#include <mpi.h>
#include <stdio.h>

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

    int next = (rank + 1) % size;
    int prev = (rank - 1 + size) % size;

    int send_val = rank;
    int recv_val = -1;
    MPI_Status st;

    MPI_Sendrecv(&send_val, 1, MPI_INT, next, 0,
                 &recv_val, 1, MPI_INT, prev, 0,
                 MPI_COMM_WORLD, &st);

    printf("Process %d: sent to %d, received %d from %d\n",
           rank, next, recv_val, prev);

    MPI_Barrier(MPI_COMM_WORLD);

    if (rank == 0) {
        printf("\nRank    Prev    Next\n");
        for (int r = 0; r < size; r++) {
            int p = (r - 1 + size) % size;
            int n = (r + 1) % size;
            printf("%d       %d       %d\n", r, p, n);
        }
    }

    MPI_Finalize();
    return 0;
}
