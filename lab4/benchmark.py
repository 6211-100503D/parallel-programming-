import subprocess, os, sys

SIZES = [200, 400, 800, 1200, 1600, 2000]
BLOCKS = [(16,16), (32,32), (32,16), (16,32)]
EXE = "./lab4/main"

def ensure(n):
    a, b = f"mat_A_{n}.txt", f"mat_B_{n}.txt"
    if not os.path.exists(a):
        subprocess.run([sys.executable, "lab4/generate.py", str(n)], check=True)
    return a, b

results = []
for n in SIZES:
    a, b = ensure(n)
    for bx, by in BLOCKS:
        c = f"res_{n}_{bx}x{by}.txt"
        out = subprocess.check_output([EXE, a, b, c, str(bx), str(by)], text=True)
        for line in out.splitlines():
            if line.startswith("RESULT_CSV"):
                _, N, blk, kern, wall = line.split(",")
                results.append((int(N), blk, float(kern), float(wall)))
                break

print("SIZE,BLOCK,KERNEL_S,WALL_S")
for n, blk, k, w in results:
    print(f"{n},{blk},{k:.6f},{w:.6f}")
