import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt

data = {}
with open('bench_results.txt') as f:
    for line in f:
        N, p, t = line.split()
        N, p, t = int(N), int(p), float(t)
        if N not in data: data[N] = {}
        data[N][p] = t

sizes = sorted(data.keys())
procs = sorted(data[list(data.keys())[0]].keys())
colors = ['blue', 'orange', 'green', 'red', 'purple', 'brown']

plt.figure(figsize=(10, 7))
for i, N in enumerate(sizes):
    times = [data[N][p] for p in procs]
    plt.plot(procs, times, 'o-', color=colors[i % len(colors)], label=f'N={N}', linewidth=2)
plt.xlabel('Number of processes')
plt.ylabel('Time (seconds)')
plt.title('MPI: Execution Time vs Number of Processes')
plt.legend()
plt.grid(True, alpha=0.3)
plt.yscale('log')
plt.savefig('graph_time_mpi.png', dpi=150, bbox_inches='tight')
print('Saved graph_time_mpi.png')

plt.figure(figsize=(10, 7))
for i, N in enumerate(sizes):
    t1 = data[N][1]
    speedups = [t1 / data[N][p] for p in procs]
    plt.plot(procs, speedups, 's-', color=colors[i % len(colors)], label=f'N={N}', linewidth=2)
plt.plot(procs, procs, '--', color='gray', label='Ideal Speedup', linewidth=1.5)
plt.xlabel('Number of processes')
plt.ylabel('Speedup S = T1 / Tn')
plt.title('MPI: Speedup vs Number of Processes')
plt.legend()
plt.grid(True, alpha=0.3)
plt.savefig('graph_speedup_mpi.png', dpi=150, bbox_inches='tight')
print('Saved graph_speedup_mpi.png')
