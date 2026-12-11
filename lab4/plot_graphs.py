import pandas as pd, matplotlib.pyplot as plt

df = pd.read_csv("lab4/bench.csv")

# 1) Время ядра vs размер
plt.figure(figsize=(8,5))
for blk, grp in df.groupby("BLOCK"):
    plt.plot(grp["SIZE"], grp["KERNEL_S"], marker="o", label=blk)
plt.xlabel("Matrix size N"); plt.ylabel("Kernel time (s)")
plt.title("CUDA kernel time vs matrix size"); plt.legend(); plt.grid()
plt.savefig("lab4/graph_time_cuda.png", dpi=150); plt.close()

# 2) Ускорение относительно 16x16
base = df[df["BLOCK"]=="16x16"].set_index("SIZE")["KERNEL_S"]
df["speedup"] = df.apply(lambda r: base[r["SIZE"]] / r["KERNEL_S"], axis=1)
plt.figure(figsize=(8,5))
for blk, grp in df.groupby("BLOCK"):
    plt.plot(grp["SIZE"], grp["speedup"], marker="o", label=blk)
plt.axhline(1, color="k", ls="--")
plt.xlabel("Matrix size N"); plt.ylabel("Speedup vs 16x16")
plt.title("Relative speedup"); plt.legend(); plt.grid()
plt.savefig("lab4/graph_speedup_cuda.png", dpi=150); plt.close()

# 3) Kernel vs Wall (overhead)
plt.figure(figsize=(8,5))
for col, lab in [("KERNEL_S","kernel"), ("WALL_S","wall (incl. copy)")]:
    sub = df[df["BLOCK"]=="32x32"]
    plt.plot(sub["SIZE"], sub[col], marker="o", label=lab)
plt.xlabel("Matrix size N"); plt.ylabel("Time (s)")
plt.title("Kernel time vs total wall time"); plt.legend(); plt.grid()
plt.savefig("lab4/graph_overhead_cuda.png", dpi=150); plt.close()
print("Saved 3 graphs")
