#include <upc.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>

// Function to measure elapsed time
double get_time() {
    struct timeval t;
    gettimeofday(&t, NULL);
    return t.tv_sec + t.tv_usec / 1e6;
}

// Function to compute the local prefix sum
void local_prefix_sum(shared int *global_array, shared int *global_result, int n) {
    int local_sum = 0;

    // Compute local prefix sum for this thread's chunk
    for (int i = MYTHREAD; i < n; i += THREADS) {
        local_sum += global_array[i];
        global_result[i] = local_sum;
    }

    // Perform synchronization to ensure all threads have completed their local computation
    upc_barrier;

    // Add offsets to the local results
    if (MYTHREAD != 0) {
        int offset = 0;
        for (int i = 0; i < MYTHREAD; i++) {
            offset += global_result[i * (n / THREADS)];
        }

        for (int i = MYTHREAD; i < n; i += THREADS) {
            global_result[i] += offset;
        }
    }

    // Synchronize to ensure global result is ready
    upc_barrier;
}

int main(int argc, char **argv) {
    int test_sizes[] = {1000, 10000, 100000, 1000000}; // Array sizes to test
    int num_tests = 4;

    for (int t = 0; t < num_tests; t++) {
        int n = test_sizes[t];

        // Dynamically allocate shared memory
        shared int *global_array = upc_global_alloc(n, sizeof(int));
        shared int *global_result = upc_global_alloc(n, sizeof(int));

        // Initialize array by thread 0
        if (MYTHREAD == 0) {
            for (int i = 0; i < n; i++) {
                global_array[i] = i + 1;
            }
        }

        upc_barrier;

        // Measure execution time
        double start_time = get_time();
        local_prefix_sum(global_array, global_result, n);
        double end_time = get_time();

        // Print timing results
        if (MYTHREAD == 0) {
            printf("Array Size: %d, Execution Time: %f seconds\n", n, end_time - start_time);
        }

        // Free allocated shared memory
        upc_free(global_array);
        upc_free(global_result);

        upc_barrier;
    }

    return 0;
}
