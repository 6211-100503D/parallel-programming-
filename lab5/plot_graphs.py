import pandas as pd, matplotlib.pyplot as plt

df = pd.read_csv("lab5/bench.csv")

# 1) Ускорение block (view1 vs view2)
plt.figure(figsize=(8,5))
for v, grp in df[df.MODE=="block"].groupby("VIEW"):
    plt.plot(grp["THREADS"], grp["SPEEDUP"], marker="o", label=f"view {v}")
plt.axhline(1, color="k", ls="--")
plt.xlabel("Threads"); plt.ylabel("Speedup")
plt.title("Block partition: speedup vs threads"); plt.legend(); plt.grid()
plt.savefig("lab5/graph_block_speedup.png", dpi=150); plt.close()

# 2) Ускорение round-robin (view1 vs view2)
plt.figure(figsize=(8,5))
for v, grp in df[df.MODE=="rr"].groupby("VIEW"):
    plt.plot(grp["THREADS"], grp["SPEEDUP"], marker="o", label=f"view {v}")
plt.axhline(1, color="k", ls="--")
plt.xlabel("Threads"); plt.ylabel("Speedup")
plt.title("Round-robin: speedup vs threads"); plt.legend(); plt.grid()
plt.savefig("lab5/graph_rr_speedup.png", dpi=150); plt.close()

# 3) Сравнение block vs rr на view 1
plt.figure(figsize=(8,5))
for m, grp in df[df.VIEW==1].groupby("MODE"):
    plt.plot(grp["THREADS"], grp["SPEEDUP"], marker="o", label=m)
plt.axhline(1, color="k", ls="--")
plt.xlabel("Threads"); plt.ylabel("Speedup")
plt.title("Block vs round-robin (view 1)"); plt.legend(); plt.grid()
plt.savefig("lab5/graph_compare.png", dpi=150); plt.close()
print("Saved 3 graphs")
