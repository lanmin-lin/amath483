import matplotlib.pyplot as plt
import numpy as np
import re

# --- Load strong scaling efficiency data ---
threads = []
times = []

with open("output_problem1c.txt", "r") as f:
    for line in f:
        if "Thread:" in line:
            threads.append(int(re.findall(r"\d+", line)[0]))
        elif "Strong Scaling Efficiency:" in line:
            times.append(float(re.findall(r"[\d.]+", line)[0]))

# --- Plot Strong Scaling Efficiency ---
plt.figure(figsize=(8, 6))
plt.plot(threads, times, marker='o')
plt.xlabel("Number of Threads")
plt.ylabel("Execution Time (s)")
plt.title("Strong Scaling Efficiency")
plt.grid(True)
plt.xticks(threads)
plt.tight_layout()
plt.savefig("plot_for_problem1c.png")
plt.show()

# --- Load numeric error data ---
partitions = []
errors = []

with open("output_problem1d.txt", "r") as f:
    for line in f:
        if "Partition Points:" in line:
            partitions.append(int(re.findall(r"\d+", line)[0]))
        elif "Numeric Error:" in line:
            errors.append(float(re.findall(r"[\d.]+", line)[0]))

# --- Plot Logarithm of Numerical Error ---
plt.figure(figsize=(8, 6))
plt.plot(partitions, np.log10(errors), marker='o')
plt.xlabel("Number of Partition Points")
plt.ylabel("log10(Numerical Error)")
plt.title("Logarithmic Numerical Error vs Partition Points")
plt.xscale('log')
plt.grid(True, which='both', linestyle='--', linewidth=0.5)
plt.tight_layout()
plt.savefig("plot_for_problem1d.png")
plt.show()
