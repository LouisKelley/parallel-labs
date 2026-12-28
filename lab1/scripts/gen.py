import numpy as np
import os
import sys

def generate(n, out_dir="data"):
    os.makedirs(out_dir, exist_ok=True)
    rng = np.random.default_rng(42 + n)
    A = rng.random((n, n))
    B = rng.random((n, n))

    with open(os.path.join(out_dir, f"A_{n}.txt"), "w") as f:
        f.write(f"{n}\n")
        np.savetxt(f, A, fmt="%.6f")

    with open(os.path.join(out_dir, f"B_{n}.txt"), "w") as f:
        f.write(f"{n}\n")
        np.savetxt(f, B, fmt="%.6f")

    print(f"Generated matrices {n}x{n} in {out_dir}")

if __name__ == "__main__":
    sizes = [int(x) for x in sys.argv[1:]] or [200, 400, 800]
    for n in sizes:
        generate(n)