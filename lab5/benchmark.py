import subprocess, os, re, csv

EXE = "./lab5/main"
THREADS = [1, 2, 4, 8, 16]
MODES = ["block", "rr"]
VIEWS = [1, 2]

rows = []
for m in MODES:
    for v in VIEWS:
        for t in THREADS:
            out = subprocess.check_output([EXE, "-t", str(t), "-v", str(v), "-m", m], text=True)
            s = re.search(r"\[mandelbrot serial\]:\s*\[([\d.]+)\]", out)
            th = re.search(r"\[mandelbrot thread\]:\s*\[([\d.]+)\]", out)
            if s and th:
                serial = float(s.group(1))
                thread = float(th.group(1))
                rows.append([m, v, t, round(serial,3), round(thread,3), round(serial/thread,2)])
                print(f"{m} v{v} t{t}: serial={serial:.1f} thread={thread:.1f} speedup={serial/thread:.2f}")

with open("lab5/bench.csv", "w", newline="") as f:
    w = csv.writer(f)
    w.writerow(["MODE","VIEW","THREADS","SERIAL_MS","THREAD_MS","SPEEDUP"])
    w.writerows(rows)
print("Saved lab5/bench.csv")
