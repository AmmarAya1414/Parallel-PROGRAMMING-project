import matplotlib.pyplot as plt
import csv

# Read data from CSV
sizes = []
times = []

with open('sequential_times.csv', 'r') as csvfile:
    reader = csv.reader(csvfile)
    next(reader)  # Skip header
    for row in reader:
        sizes.append(int(row[0]))
        times.append(float(row[1]))

# Plot the graph
plt.figure(figsize=(8, 6))
plt.plot(sizes, times, marker='o', linestyle='-', label='Sequential Execution Time')
plt.xlabel('Array Size')
plt.ylabel('Execution Time (seconds)')
plt.title('Sequential Prefix Sum Execution Time')
plt.grid()
plt.legend()
plt.savefig('sequential_execution_time.png')
plt.show()
