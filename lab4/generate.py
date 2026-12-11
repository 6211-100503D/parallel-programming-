import sys, random

def gen(size, filename, seed=42):
    random.seed(seed)
    with open(filename, 'w') as f:
        f.write(f"{size}\n")
        for _ in range(size):
            f.write(" ".join(str(random.randint(0, 9)) for _ in range(size)) + "\n")

if __name__ == "__main__":
    n = int(sys.argv[1])
    gen(n, f"mat_A_{n}.txt", seed=1)
    gen(n, f"mat_B_{n}.txt", seed=2)
    print(f"Generated {n}x{n} matrices: mat_A_{n}.txt, mat_B_{n}.txt")
