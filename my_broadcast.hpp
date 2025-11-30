#ifndef MY_BROADCAST_HPP
#define MY_BROADCAST_HPP

#include <iostream>
#include <mpi.h>

template <typename T>
void my_broadcast(T* data, int count, int root, MPI_Comm comm)
{
    int rank;
    MPI_Comm_rank(comm, &rank);

    int size;
    MPI_Comm_size(comm, &size);
    if (rank == root) {
        for (int i = 0; i < size; ++i) {
            if (i != root) {
                MPI_Send(data, count, MPI_BYTE, i, 0, comm);
            }
        }
    } else {
        MPI_Status status;
        MPI_Recv(data, count, MPI_BYTE, root, 0, comm, &status);
    }
}

#endif