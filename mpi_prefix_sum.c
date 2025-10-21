#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>

// Compute the prefix sum locally on each process
void local_prefix_sum(int *local_array, int *local_result, int local_size) {
    local_result[0] = local_array[0];
    for (int i = 1; i < local_size; i++) {
        local_result[i] = local_result[i - 1] + local_array[i];
    }
}

int main(int argc, char **argv) {
    int rank, size;

    // Initialize MPI
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    // Define array sizes for testing
    int test_sizes[] = {1000, 10000, 100000, 1000000};
    int num_tests = 4;

    // Run tests for different sizes
    for (int t = 0; t < num_tests; t++) {
        int n = test_sizes[t]; // Current array size
        int local_size = n / size;

        // Initialize global array only in root process
        int *global_array = NULL;
        if (rank == 0) {
            global_array = (int *)malloc(n * sizeof(int));
            for (int i = 0; i < n; i++) {
                global_array[i] = i + 1; // Example array: [1, 2, 3, ..., n]
            }
        }

        // Distribute the array among processes
        int *local_array = (int *)malloc(local_size * sizeof(int));
        MPI_Scatter(global_array, local_size, MPI_INT, local_array, local_size, MPI_INT, 0, MPI_COMM_WORLD);

        // Start timing
        double start_time = MPI_Wtime();

        // Compute local prefix sum
        int *local_result = (int *)malloc(local_size * sizeof(int));
        local_prefix_sum(local_array, local_result, local_size);

        // Compute global offsets
        int local_sum = local_result[local_size - 1];
        int offset = 0;
        MPI_Exscan(&local_sum, &offset, 1, MPI_INT, MPI_SUM, MPI_COMM_WORLD);

        // Adjust local results with the offset
        for (int i = 0; i < local_size; i++) {
            local_result[i] += offset;
        }

        // End timing
        double end_time = MPI_Wtime();

        // Gather results in the root process
        int *global_result = NULL;
        if (rank == 0) {
            global_result = (int *)malloc(n * sizeof(int));
        }
        MPI_Gather(local_result, local_size, MPI_INT, global_result, local_size, MPI_INT, 0, MPI_COMM_WORLD);

        // Print timing results in root process
        if (rank == 0) {
            printf("Array Size: %d, Execution Time: %f seconds\n", n, end_time - start_time);
            free(global_array);
            free(global_result);
        }

        free(local_array);
        free(local_result);
    }

    // Finalize MPI
    MPI_Finalize();
    return 0;
}
