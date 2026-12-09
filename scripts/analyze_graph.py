import numpy as np

row_offsets = np.fromfile("data/row_offsets.bin", dtype=np.int32)

degrees = np.diff(row_offsets)

print(f"Vertices: {len(degrees)}")
print(f"Minimum degree: {degrees.min()}")
print(f"Maximum degree: {degrees.max()}")
print(f"Average degree: {degrees.mean():.2f}")
print(f"Median degree: {np.median(degrees):.2f}")

for percentile in [50, 75, 90, 95, 99, 99.9]:
    print(
        f"{percentile}th percentile: "
        f"{np.percentile(degrees, percentile):.2f}"
    )
