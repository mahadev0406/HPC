import csv
import math
import matplotlib.pyplot as plt

samples = []
pis = []
errors = []

with open("output/pi_results.csv", "r") as f:
    reader = csv.DictReader(f)
    for row in reader:
        samples.append(int(row["samples"]))
        pis.append(float(row["pi"]))
        errors.append(float(row["error"]))

plt.figure(figsize=(7, 5))
plt.plot(samples, pis, marker='o', color='blue', label='Estimated Pi')
plt.axhline(y=math.pi, color='red', linestyle='--', label=f'Actual Pi ({math.pi:.5f})')
plt.xscale('log')
plt.xlabel('Number of Points (Sample Size)')
plt.ylabel('Estimated Pi Value')
plt.title('Number of Points vs Estimated Pi')
plt.grid(True, which='both', linestyle=':')
plt.legend()
plt.tight_layout()
plt.savefig('output/graph1_points_vs_pi.png', dpi=150)
plt.close()

safe_errors = [max(e, 1e-15) for e in errors]

plt.figure(figsize=(7, 5))
plt.plot(samples, safe_errors, marker='s', color='darkred', label='Absolute Error')
plt.xscale('log')
plt.yscale('log')
plt.xlabel('Sample Size (N)')
plt.ylabel('Absolute Error |Estimated Pi - Actual Pi|')
plt.title('Error in Estimate of Pi vs Sample Size')
plt.grid(True, which='both', linestyle=':')
plt.legend()
plt.tight_layout()
plt.savefig('output/graph2_error_vs_samples.png', dpi=150)
plt.close()

print("Graphs created:")
print("- output/graph1_points_vs_pi.png")
print("- output/graph2_error_vs_samples.png")
