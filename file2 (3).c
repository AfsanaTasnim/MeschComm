#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);
    int world_size, p_rank;
    MPI_Comm_size(MPI_COMM_WORLD, &world_size);
    MPI_Comm_rank(MPI_COMM_WORLD, &p_rank);

    if (argc != 2) {
        if (p_rank == 0) {
            printf("Usage: <obj_file> <array_size>\n");
        }
        MPI_Finalize();
        return 1;
    }

    int array_size = atoi(argv[1]);
    int* send_data = (int*) malloc(array_size * world_size * sizeof(int));
    int* recv_data = (int*) malloc(array_size * world_size * sizeof(int));

    int segment_size = array_size/world_size;


    if (!send_data || !recv_data) {
        fprintf(stderr, "Memory allocation failed\n");
        MPI_Abort(MPI_COMM_WORLD, 1);
    }

    // Initialize send data
    printf("Processor %d, Original Data: ", p_rank);
    for (int i = 0; i < array_size; i++) {
        send_data[i] = p_rank * array_size + i;
    }

    // Perform all-to-all communication
    for (int i = 0; i < world_size; i++) {
        if (i == p_rank) {
            // Copy to own part of recv_data
            memcpy(&recv_data[i * segment_size], &send_data[i * segment_size], array_size * sizeof(int));
        } else {
            MPI_Send(&send_data[i * segment_size], segment_size, MPI_INT, i, 0, MPI_COMM_WORLD);
        }
    }

    // Synchronizaion to ensure all sends are completed
    MPI_Barrier(MPI_COMM_WORLD); 

    for (int i = 0; i < world_size; i++) {
        if (i != p_rank) {
            MPI_Recv(&recv_data[i * segment_size], segment_size, MPI_INT, i, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        }
    }

    MPI_Barrier(MPI_COMM_WORLD); // Ensure all receives are completed

    // Print received data
    printf("Processor %d, Result Data: ", p_rank);
    for (int i = 0; i < array_size * world_size; i++) {
        printf("%d ", recv_data[i]);
    }
    printf("\n");

    free(send_data);
    free(recv_data);
    MPI_Finalize();

    printf("\n");
    
    return 0;
}
