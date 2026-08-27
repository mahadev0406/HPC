import os
import matplotlib.pyplot as plt
import numpy as np

# Use script's directory for Screenshots
script_dir = os.path.dirname(os.path.abspath(__file__))
out_dir = os.path.join(script_dir, "Screenshots")
os.makedirs(out_dir, exist_ok=True)

# Measured data
points = [10, 100, 10000, 1000000, 10000000, 100000000, 1000000000]
est_pi = [2.40000000, 3.16000000, 3.12440000, 3.14084000, 3.14138640, 3.14153268, 3.14158512]
errors = [0.74159265, 0.01840735, 0.01719265, 0.00075265, 0.00020625, 0.00005997, 0.00000754]

threads = [1, 2, 4, 8, 16]
time_taken = [1.164612, 0.592171, 0.322935, 0.183560, 0.161326]
speedup = [0.9960, 1.9588, 3.5919, 6.3192, 7.1901]
efficiency = [0.9960, 0.9794, 0.8980, 0.7899, 0.4494]

# 1. Points vs Estimated Pi
plt.figure(figsize=(7, 4.5))
plt.plot(points, est_pi, marker='o', label='Estimated Pi')
plt.axhline(y=np.pi, color='red', linestyle='--', label=f'True Pi ({np.pi:.5f})')
plt.xscale('log')
plt.xlabel('Number of Points')
plt.ylabel('Estimated Pi')
plt.title('Points vs Estimated Pi')
plt.grid(True)
plt.legend()
plt.tight_layout()
plt.savefig(os.path.join(out_dir, 'points_vs_pi.png'), dpi=200)
plt.close()

# 2. Points vs Error
plt.figure(figsize=(7, 4.5))
plt.plot(points, errors, marker='s', color='red', label='Error')
plt.xscale('log')
plt.yscale('log')
plt.xlabel('Number of Points')
plt.ylabel('Absolute Error')
plt.title('Points vs Error')
plt.grid(True)
plt.legend()
plt.tight_layout()
plt.savefig(os.path.join(out_dir, 'points_vs_error.png'), dpi=200)
plt.close()

# 3. Threads vs Execution Time
plt.figure(figsize=(7, 4.5))
plt.plot(threads, time_taken, marker='o', color='green', label='Execution Time')
plt.xticks(threads)
plt.xlabel('Number of Threads')
plt.ylabel('Time (s)')
plt.title('Threads vs Execution Time (10^8 points)')
plt.grid(True)
plt.legend()
plt.tight_layout()
plt.savefig(os.path.join(out_dir, 'threads_vs_time.png'), dpi=200)
plt.close()

# 4. Threads vs Speedup
plt.figure(figsize=(7, 4.5))
plt.plot(threads, speedup, marker='^', color='orange', label='Measured Speedup')
plt.plot(threads, threads, linestyle='--', color='gray', label='Ideal Speedup')
plt.xticks(threads)
plt.xlabel('Number of Threads')
plt.ylabel('Speedup')
plt.title('Threads vs Speedup')
plt.grid(True)
plt.legend()
plt.tight_layout()
plt.savefig(os.path.join(out_dir, 'threads_vs_speedup.png'), dpi=200)
plt.close()

# 5. Threads vs Efficiency
plt.figure(figsize=(7, 4.5))
plt.plot(threads, efficiency, marker='d', color='purple', label='Efficiency')
plt.axhline(y=1.0, color='gray', linestyle='--', label='Ideal (1.0)')
plt.xticks(threads)
plt.ylim(0, 1.2)
plt.xlabel('Number of Threads')
plt.ylabel('Efficiency')
plt.title('Threads vs Efficiency')
plt.grid(True)
plt.legend()
plt.tight_layout()
plt.savefig(os.path.join(out_dir, 'threads_vs_efficiency.png'), dpi=200)
plt.close()

print("Graphs saved to Question_1/Screenshots/")
