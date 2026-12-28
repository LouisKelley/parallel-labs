import numpy as np
import sys

def load(path):
    with open(path) as f:
        n = int(f.readline())
    return np.loadtxt(path, skiprows=1), n

def verify(n):
    A, nA = load(f"data/A_{n}.txt")
    B, nB = load(f"data/B_{n}.txt")
    C, nC = load(f"results/C_{n}.txt")
    assert nA == nB == nC == n, "Size mismatch"
    C_ref = A @ B
    ok = np.allclose(C, C_ref, rtol=1e-6, atol=1e-9)
    print(f"N={n}: {'OK' if ok else 'FAIL'}")
    return ok

if __name__ == "__main__":
    sizes = [int(x) for x in sys.argv[1:]] or [200, 400, 800]
    all_ok = all(verify(n) for n in sizes)
    sys.exit(0 if all_ok else 1)