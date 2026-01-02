/*
Afsana Tasnim
Assignment 6
Parallel Processing
*/
#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char** argv) {

    // Initialize MPI environment
    MPI_Init(&argc, &argv);
    int world_size, p_rank;
    MPI_Comm_size(MPI_COMM_WORLD, &world_size);
    MPI_Comm_rank(MPI_COMM_WORLD, &p_rank);

    // Check for correct usage
    if (argc != 2) {

        if (p_rank == 0) {  // Only master process issues the error message

            printf("Pass array size as the argument\n");

        }

        MPI_Abort(MPI_COMM_WORLD, 1);

        return 1;

    }

    int array_size = atoi(argv[1]);

    if (array_size <= 0) {

        if (p_rank == 0) {

            printf("Contstraint: Array size = positive integer\n");

        }

        MPI_Abort(MPI_COMM_WORLD, 1);

        return 1;

    }

    // Allocate memory for send and receive buffers
    int* send_data = (int*) malloc(array_size * world_size * sizeof(int));
    int* recv_data = (int*) malloc(array_size * world_size * sizeof(int));

    if (send_data == NULL || recv_data == NULL) {

        printf("Failed to allocate memory\n");
        MPI_Abort(MPI_COMM_WORLD, 1);

    }

    // Initialize send data
    for (int i = 0; i < array_size; i++) {

        send_data[i] = p_rank * array_size + i;

    }

    // Execute MPI_Alltoall
    double start_time = MPI_Wtime();
    
    MPI_Barrier(MPI_COMM_WORLD);

    MPI_Alltoall(send_data, array_size/world_size, MPI_INT, recv_data, array_size/world_size, MPI_INT, MPI_COMM_WORLD);
    double end_time = MPI_Wtime();

    // Print timing information from the master process
    if (p_rank == 0) {

        printf("\nTime needed with array size %d on %d processors: %f seconds\n", array_size, world_size, end_time - start_time);
    
    }


    // Display sent and received data for each process
    printf("\nProcessor %d, Original Data: ", p_rank);

    for (int i = 0; i < array_size; i++) {

        printf("%d ", send_data[i]);

    }

    printf("\n");

    printf("\nProcessor %d, Result Data: ", p_rank);

    for (int i = 0; i < array_size; i++) {

        printf("%d ", recv_data[i]);

    }

    // Free allocated memory and finalize MPI
    free(send_data);
    free(recv_data);
    MPI_Finalize();

    printf("\n");

    return 0;

}