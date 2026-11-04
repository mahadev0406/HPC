#include <mpi.h>
#include <stdio.h>
#include <math.h>

int main(int argc, char **argv) {
    int rank, size;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int R = (int)sqrt((double)size);
    while (size % R != 0) R--;
    int C = size / R;

    if (rank == 0)
        printf("Grid: %d rows x %d columns\n\n", R, C);

    int row = rank / C;
    int col = rank % C;

    int up    = (row > 0)     ? rank - C : MPI_PROC_NULL;
    int down  = (row < R - 1) ? rank + C : MPI_PROC_NULL;
    int left  = (col > 0)     ? rank - 1 : MPI_PROC_NULL;
    int right = (col < C - 1) ? rank + 1 : MPI_PROC_NULL;

    int got_up    = -1;
    int got_down  = -1;
    int got_left  = -1;
    int got_right = -1;

    int me = rank;
    MPI_Status st;

    MPI_Sendrecv(&me, 1, MPI_INT, up,    0, &got_down,  1, MPI_INT, down,  0, MPI_COMM_WORLD, &st);
    MPI_Sendrecv(&me, 1, MPI_INT, down,  0, &got_up,    1, MPI_INT, up,    0, MPI_COMM_WORLD, &st);
    MPI_Sendrecv(&me, 1, MPI_INT, right, 0, &got_left,  1, MPI_INT, left,  0, MPI_COMM_WORLD, &st);
    MPI_Sendrecv(&me, 1, MPI_INT, left,  0, &got_right, 1, MPI_INT, right, 0, MPI_COMM_WORLD, &st);

    MPI_Barrier(MPI_COMM_WORLD);

    for (int r = 0; r < size; r++) {
        if (rank == r) {
            printf("Rank %d (row=%d col=%d) | up=%d down=%d left=%d right=%d\n",
                   rank, row, col, got_up, got_down, got_left, got_right);
            fflush(stdout);
        }
        MPI_Barrier(MPI_COMM_WORLD);
    }

    MPI_Finalize();
    return 0;
}
