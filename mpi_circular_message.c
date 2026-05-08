#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mpi.h>

int main(int argc, char *argv[])
{
    int rank, size;

    int msg_size = 1;

    char *buffer;

    MPI_Status status;

    MPI_Init(&argc, &argv);

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if(size != 3)
    {
        printf("Run with 3 processes\n");

        MPI_Finalize();

        return 0;
    }

    while(msg_size <= 1000000)
    {
        buffer = (char*)malloc(msg_size);

        memset(buffer, 'A', msg_size);

        if(rank == 0)
        {
            MPI_Send(buffer, msg_size, MPI_CHAR,
                     1, 0, MPI_COMM_WORLD);

            MPI_Recv(buffer, msg_size, MPI_CHAR,
                     2, 0, MPI_COMM_WORLD, &status);
        }

        else if(rank == 1)
        {
            MPI_Recv(buffer, msg_size, MPI_CHAR,
                     0, 0, MPI_COMM_WORLD, &status);

            MPI_Send(buffer, msg_size, MPI_CHAR,
                     2, 0, MPI_COMM_WORLD);
        }

        else
        {
            MPI_Recv(buffer, msg_size, MPI_CHAR,
                     1, 0, MPI_COMM_WORLD, &status);

            MPI_Send(buffer, msg_size, MPI_CHAR,
                     0, 0, MPI_COMM_WORLD);
        }

        free(buffer);

        msg_size *= 2;
    }

    MPI_Finalize();

    return 0;
}