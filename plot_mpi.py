import matplotlib.pyplot as plt
import csv

# Read data from CSV
sizes = []
times = []

# Read data from CSV
sizes = []
times = []

with open('mpi_times.csv', 'r') as csvfile:
    for row in csvfile:
        parts = row.strip().split(', ')
        sizes.append(int(parts[0].split(': ')[1]))
        times.append(float(parts[1].split(': ')[1].split(' ')[0]))
# Plot the graph
plt.figure(figsize=(8, 6))
plt.plot(sizes, times, marker='o', linestyle='-', label='MPI Execution Time')
plt.xlabel('Array Size')
plt.ylabel('Execution Time (seconds)')
plt.title('MPI Prefix Sum Execution Time')
plt.grid()
plt.legend()
plt.savefig('mpi_execution_time.png')
plt.show()
