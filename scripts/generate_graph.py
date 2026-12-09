
import argparse

import numpy as np
from scipy.sparse import random


parser = argparse.ArgumentParser(description="Generate an undirected random graph")
parser.add_argument("--vertices", type=int, default=100_000)
parser.add_argument("--degree", type=float, default=20.0)
parser.add_argument("--seed", type=int, default=42)
args = parser.parse_args()

n = args.vertices
p = 1 - np.sqrt(1 - args.degree / (n - 1))
seed = args.seed

if n < 2:
    parser.error("--vertices must be at least 2")

if not 0 < p <= 1:
    parser.error("The requested average degree is invalid for this graph size")

rng = np.random.default_rng(seed)

# Generate a random sparse adjacency matrix.
A = random(
    n, n,
    density=p,
    format="csr",
    random_state=rng,
    data_rvs=lambda k: np.ones(k, dtype=np.int32)
)

# Make it undirected.
A = A.maximum(A.T).tocsr()

# Remove self-loops.
A.setdiag(0)
A.eliminate_zeros()

# Store as 32-bit integers.
A.data = np.ones(A.nnz, dtype=np.int32)
A.indices = A.indices.astype(np.int32)
A.indptr = A.indptr.astype(np.int32)

# Save CSR arrays.
A.indptr.tofile("data/row_offsets.bin")
A.indices.tofile("data/col_indices.bin")

print(f"Vertices: {n}")
print(f"Target average degree: {args.degree}")
print(f"Actual average degree: {A.nnz / n:.2f}")
print(f"Undirected edges: {A.nnz // 2}")
print(f"CSR entries: {A.nnz}")
print(f"Seed: {seed}")

