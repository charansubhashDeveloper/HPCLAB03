import subprocess
import math
import matplotlib.pyplot as plt

# Configuration based on assignment requirements
point_sizes = [10, 100, 10000, 1000000, 10000000, 100000000]
thread_counts = [1, 2, 4, 8, 16]

# ==========================================
# --- 1. QUESTION 1 BENCHMARKS & PLOTS ---
# ==========================================
estimated_pis = []
errors = []

print("Running Q1 Points Sweep (Serial)...")
for pts in point_sizes:
    res = subprocess.run(["./q1_serial", str(pts)], capture_output=True, text=True)
    for line in res.stdout.strip().split("\n"):
        if line.startswith("pi="):
            parts = line.split()
            pi_val = float(parts[0].split("=")[1])
            estimated_pis.append(pi_val)
            errors.append(abs(pi_val - math.pi))

q1_runtimes = []
bench_pts = 100000000

print("Running Q1 Thread Sweep (Pthreads)...")
for t in thread_counts:
    res = subprocess.run(["./q1_pthreads", str(bench_pts), str(t)], capture_output=True, text=True)
    for line in res.stdout.strip().split("\n"):
        if line.startswith("pi="):
            t_val = float(line.split("time=")[1])
            q1_runtimes.append(t_val)

q1_t1_time = q1_runtimes[0]
q1_speedups = [q1_t1_time / t for t in q1_runtimes]
q1_efficiencies = [s / t for s, t in zip(q1_speedups, thread_counts)]

# Plot Question 1 (5 Graphs)
fig, axs = plt.subplots(2, 3, figsize=(16, 10))
axs[0, 0].plot(point_sizes, estimated_pis, marker='o', color='b')
axs[0, 0].axhline(y=math.pi, color='r', linestyle='--', label='Actual Pi')
axs[0, 0].set_xscale('log')
axs[0, 0].set_xlabel("Number of Points")
axs[0, 0].set_ylabel("Estimated Pi")
axs[0, 0].set_title("Number of Points vs. Estimated Pi")
axs[0, 0].legend()
axs[0, 0].grid(True)

axs[0, 1].plot(point_sizes, errors, marker='o', color='r')
axs[0, 1].set_xscale('log')
axs[0, 1].set_yscale('log')
axs[0, 1].set_xlabel("Number of Points")
axs[0, 1].set_ylabel("Absolute Error")
axs[0, 1].set_title("Number of Points vs. Error")
axs[0, 1].grid(True)

axs[0, 2].plot(thread_counts, q1_runtimes, marker='o', color='g')
axs[0, 2].set_xlabel("Number of Threads")
axs[0, 2].set_ylabel("Execution Time (s)")
axs[0, 2].set_title("Number of Threads vs. Execution Time")
axs[0, 2].grid(True)

axs[1, 0].plot(thread_counts, q1_speedups, marker='o', color='m', label='Measured Speedup')
axs[1, 0].plot(thread_counts, thread_counts, color='gray', linestyle='--', label='Ideal Speedup')
axs[1, 0].set_xlabel("Number of Threads")
axs[1, 0].set_ylabel("Speedup")
axs[1, 0].set_title("Number of Threads vs. Speedup")
axs[1, 0].legend()
axs[1, 0].grid(True)

axs[1, 1].plot(thread_counts, q1_efficiencies, marker='o', color='c')
axs[1, 1].set_xlabel("Number of Threads")
axs[1, 1].set_ylabel("Efficiency")
axs[1, 1].set_title("Number of Threads vs. Efficiency")
axs[1, 1].grid(True)

fig.delaxes(axs[1, 2])
plt.tight_layout()
plt.savefig("q1_results.png")
print("Saved Q1 plots to q1_results.png successfully!")

# ==========================================
# --- 2. QUESTION 2 BENCHMARKS & PLOTS ---
# ==========================================
q2_runtimes = []

print("Running Q2 Thread Sweep (Pthreads)...")
for t in thread_counts:
    res = subprocess.run(["./q2_pthreads", str(t)], capture_output=True, text=True)
    for line in res.stdout.strip().split("\n"):
        if "time=" in line:
            parts = line.split()
            for part in parts:
                if part.startswith("time="):
                    t_val = float(part.split("=")[1])
                    q2_runtimes.append(t_val)

q2_t1_time = q2_runtimes[0]
q2_speedups = [q2_t1_time / t for t in q2_runtimes]
q2_efficiencies = [s / t for s, t in zip(q2_speedups, thread_counts)]

# Plot Question 2 (3 Graphs)
fig, axs = plt.subplots(1, 3, figsize=(16, 5))

# Graph 1: Threads vs. Parallel Execution Time
axs[0].plot(thread_counts, q2_runtimes, marker='o', color='b')
axs[0].set_xlabel("Number of Threads")
axs[0].set_ylabel("Execution Time (s)")
axs[0].set_title("Threads vs. Parallel Execution Time")
axs[0].grid(True)

# Graph 2: Threads vs. Speedup
axs[1].plot(thread_counts, q2_speedups, marker='o', color='g', label='Measured Speedup')
axs[1].plot(thread_counts, thread_counts, color='gray', linestyle='--', label='Ideal Speedup')
axs[1].set_xlabel("Number of Threads")
axs[1].set_ylabel("Speedup")
axs[1].set_title("Threads vs. Speedup")
axs[1].legend()
axs[1].grid(True)

# Graph 3: Threads vs. Efficiency
axs[2].plot(thread_counts, q2_efficiencies, marker='o', color='r')
axs[2].set_xlabel("Number of Threads")
axs[2].set_ylabel("Efficiency")
axs[2].set_title("Threads vs. Efficiency")
axs[2].grid(True)

plt.tight_layout()
plt.savefig("q2_results.png")
print("Saved Q2 plots to q2_results.png successfully!")