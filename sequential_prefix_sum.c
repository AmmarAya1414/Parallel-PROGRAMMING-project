#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Sequential prefix sum function
void prefix_sum(int *arr, int *result, int n) {
    result[0] = arr[0]; // First element remains the same
    for (int i = 1; i < n; i++) {
        result[i] = result[i - 1] + arr[i]; // Add current element to the previous sum
    }
}

int main() {
    int sizes[] = {100, 1000, 10000, 100000, 1000000}; // Array sizes to test
    int num_tests = 5; // Number of different array sizes

    printf("Array Size, Execution Time (seconds)\n");

    for (int t = 0; t < num_tests; t++) {
        int n = sizes[t];
        int *arr = (int *)malloc(n * sizeof(int)); // Allocate array dynamically
        int *result = (int *)malloc(n * sizeof(int));

        // Initialize array with random values
        for (int i = 0; i < n; i++) {
            arr[i] = rand() % 100; // Random numbers between 0 and 99
        }

        // Measure execution time
        clock_t start = clock();
        prefix_sum(arr, result, n);
        clock_t end = clock();

        // Calculate and print execution time
        double time_spent = (double)(end - start) / CLOCKS_PER_SEC;
        printf("%d, %f\n", n, time_spent);

        free(arr);    // Free allocated memory
        free(result); // Free allocated memory
    }

    return 0;
}

