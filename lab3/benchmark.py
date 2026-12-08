import subprocess, os

sizes = [200, 400, 800, 1200, 1600, 2000]
procs = [1, 2, 4, 8]
results = {}

os.chdir(os.path.dirname(os.path.abspath(__file__)))

for N in sizes:
    with open('benchA.txt', 'w') as f:
        f.write(f'{N}\n')
        for i in range(N):
            f.write(' '.join(['1' for _ in range(N)]) + '\n')
    with open('benchB.txt', 'w') as f:
        f.write(f'{N}\n')
        for i in range(N):
            f.write(' '.join(['1' if i==j else '0' for j in range(N)]) + '\n')
    results[N] = {}
    for p in procs:
        out = subprocess.run(['mpiexec', '-n', str(p), './lab3_mpi', 'benchA.txt', 'benchB.txt', 'bench_out.txt'],
                            capture_output=True, text=True)
        for line in out.stdout.split('\n'):
            if line.startswith('RESULT_CSV:'):
                parts = line.split(',')
                t = float(parts[2])
                results[N][p] = t
                print(f'N={N}, procs={p}, time={t:.6f}')
                break

with open('bench_results.txt', 'w') as f:
    for N in sizes:
        for p in procs:
            f.write(f'{N} {p} {results[N][p]}\n')
print('Done')
