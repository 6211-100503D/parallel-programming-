import sys, numpy as np

def read_mat(f):
    with open(f) as fh:
        n = int(fh.readline())
        return np.array([list(map(int, line.split())) for line in fh], dtype=np.int64), n

A, n = read_mat(sys.argv[1])
B, _ = read_mat(sys.argv[2])
C, _ = read_mat(sys.argv[3])

ref = (A @ B).astype(np.int32)
if np.array_equal(C, ref):
    print(f"OK: {n}x{n} matrices match")
else:
    diff = np.abs(C.astype(np.int64) - ref).sum()
    print(f"FAIL: diff={diff}")
    sys.exit(1)
