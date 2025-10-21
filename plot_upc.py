import matplotlib.pyplot as plt

# Parse the UPC timing results
sizes = []
times = []

with open('upc_times.csv', 'r') as csvfile:
    for row in csvfile:
        # Skip lines that do not contain timing results
        if "Array Size" in row and "Execution Time" in row:
            parts = row.strip().split(', ')
            sizes.append(int(parts[0].split(': ')[1]))
            times.append(float(parts[1].split(': ')[1]))

# Check if we successfully parsed data
if not sizes or not times:
    print("Error: No valid timing data found in upc_times.csv.")
    exit()

# Plot the graph
plt.figure(figsize=(8, 6))
plt.plot(sizes, times, marker='o', linestyle='-', label='UPC Execution Time')
plt.xlabel('Array Size')
plt.ylabel('Execution Time (seconds)')
plt.title('UPC Prefix Sum Execution Time')
plt.grid()
plt.legend()
plt.savefig('upc_execution_time.png')
plt.show()

