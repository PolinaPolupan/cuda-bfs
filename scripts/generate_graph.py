
import numpy as np
from scipy.sparse import random

n = 100_000
p = 0.0001
seed = 42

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
print(f"Undirected edges: {A.nnz // 2}")
print(f"CSR entries: {A.nnz}")

