import os
import matplotlib.pyplot as plt

script_dir = os.path.dirname(os.path.abspath(__file__))
out_dir = os.path.join(script_dir, "Screenshots")
os.makedirs(out_dir, exist_ok=True)

# Measured data for 4096 x 4096 image
threads = [1, 2, 4, 8, 16]
times = [0.198035, 0.106818, 0.068434, 0.052657, 0.049660]
speedup = [1.0469, 1.9409, 3.0295, 3.9372, 4.1748]
efficiency = [1.0469, 0.9705, 0.7574, 0.4921, 0.2609]

# 1. Threads vs Time
plt.figure(figsize=(7, 4.5))
plt.plot(threads, times, marker='o', color='blue', label='Execution Time')
plt.xticks(threads)
plt.xlabel('Number of Threads')
plt.ylabel('Time (s)')
plt.title('Threads vs Execution Time (4096x4096)')
plt.grid(True)
plt.legend()
plt.tight_layout()
plt.savefig(os.path.join(out_dir, 'threads_vs_time.png'), dpi=200)
plt.close()

# 2. Threads vs Speedup
plt.figure(figsize=(7, 4.5))
plt.plot(threads, speedup, marker='^', color='orange', label='Measured Speedup')
plt.plot(threads, threads, linestyle='--', color='gray', label='Ideal Speedup')
plt.xticks(threads)
plt.xlabel('Number of Threads')
plt.ylabel('Speedup')
plt.title('Threads vs Speedup (4096x4096)')
plt.grid(True)
plt.legend()
plt.tight_layout()
plt.savefig(os.path.join(out_dir, 'threads_vs_speedup.png'), dpi=200)
plt.close()

# 3. Threads vs Efficiency
plt.figure(figsize=(7, 4.5))
plt.plot(threads, efficiency, marker='d', color='green', label='Efficiency')
plt.axhline(y=1.0, color='gray', linestyle='--', label='Ideal (1.0)')
plt.xticks(threads)
plt.ylim(0, 1.2)
plt.xlabel('Number of Threads')
plt.ylabel('Efficiency')
plt.title('Threads vs Efficiency (4096x4096)')
plt.grid(True)
plt.legend()
plt.tight_layout()
plt.savefig(os.path.join(out_dir, 'threads_vs_efficiency.png'), dpi=200)
plt.close()

print("Graphs saved to Question_2/Screenshots/")
