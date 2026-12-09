#include "bfs_cuda.hpp"

#include <cuda_runtime.h>
#include <iostream>
#include <stdexcept>

#define CUDA_CHECK(call)                                                       \
  do {                                                                         \
    cudaError_t err = call;                                                    \
    if (err != cudaSuccess) {                                                  \
      throw std::runtime_error(cudaGetErrorString(err));                       \
    }                                                                          \
  } while (0)

int *d_row_offsets = nullptr;
int *d_col_indices = nullptr;
int *d_distance = nullptr;
int *d_frontier = nullptr;
int *d_next_frontier = nullptr;
int *d_next_count = nullptr;

__global__ void bfs_expand(int frontier_size, const int *frontier,
                           const int *row_offsets, const int *col_indices,
                           int *distance, int *next_frontier, int *next_count,
                           int level) {
  int tid = blockIdx.x * blockDim.x + threadIdx.x;

  if (tid >= frontier_size) {
    return;
  }

  int u = frontier[tid];

  for (int i = row_offsets[u]; i < row_offsets[u + 1]; i++) {
    int v = col_indices[i];

    if (atomicCAS(&distance[v], -1, level + 1) == -1) {
      int pos = atomicAdd(next_count, 1);
      next_frontier[pos] = v;
    }
  }
}

__global__ void bfs_expand_warp(int frontier_size, const int *frontier,
                                const int *row_offsets, const int *col_indices,
                                int *distance, int *next_frontier,
                                int *next_count, int level) {
  int tid = blockIdx.x * blockDim.x + threadIdx.x;

  int lane = threadIdx.x % 32;
  int warp_id = tid / 32;

  if (warp_id >= frontier_size) {
    return;
  }

  int u = frontier[warp_id];

  int start = row_offsets[u];
  int end = row_offsets[u + 1];

  for (int i = start + lane; i < end; i += 32) {
    int v = col_indices[i];

    if (atomicCAS(&distance[v], -1, level + 1) == -1) {
      int pos = atomicAdd(next_count, 1);
      next_frontier[pos] = v;
    }
  }
}

void init_cuda(int n, const std::vector<int> &row_offsets,
               const std::vector<int> &col_indices) {
  int m = col_indices.size();

  CUDA_CHECK(cudaMalloc(&d_row_offsets, (n + 1) * sizeof(int)));
  CUDA_CHECK(cudaMalloc(&d_col_indices, m * sizeof(int)));
  CUDA_CHECK(cudaMalloc(&d_distance, n * sizeof(int)));
  CUDA_CHECK(cudaMalloc(&d_frontier, n * sizeof(int)));
  CUDA_CHECK(cudaMalloc(&d_next_frontier, n * sizeof(int)));
  CUDA_CHECK(cudaMalloc(&d_next_count, sizeof(int)));

  CUDA_CHECK(cudaMemcpy(d_row_offsets, row_offsets.data(),
                        (n + 1) * sizeof(int), cudaMemcpyHostToDevice));

  CUDA_CHECK(cudaMemcpy(d_col_indices, col_indices.data(), m * sizeof(int),
                        cudaMemcpyHostToDevice));
}

void bfs_cuda(int n, int source, std::vector<int> &distance) {
  distance.assign(n, -1);
  distance[source] = 0;

  CUDA_CHECK(cudaMemcpy(d_distance, distance.data(), n * sizeof(int),
                        cudaMemcpyHostToDevice));

  int frontier_size = 1;
  int level = 0;

  CUDA_CHECK(
      cudaMemcpy(d_frontier, &source, sizeof(int), cudaMemcpyHostToDevice));

  const int threads_per_block = 256;

  while (frontier_size > 0) {
    int blocks = (frontier_size + threads_per_block - 1) / threads_per_block;

    CUDA_CHECK(cudaMemset(d_next_count, 0, sizeof(int)));

    bfs_expand<<<blocks, threads_per_block>>>(
        frontier_size, d_frontier, d_row_offsets, d_col_indices, d_distance,
        d_next_frontier, d_next_count, level);

    CUDA_CHECK(cudaGetLastError());

    CUDA_CHECK(cudaMemcpy(&frontier_size, d_next_count, sizeof(int),
                          cudaMemcpyDeviceToHost));

    std::swap(d_frontier, d_next_frontier);
    level++;
  }

  CUDA_CHECK(cudaMemcpy(distance.data(), d_distance, n * sizeof(int),
                        cudaMemcpyDeviceToHost));
}

void bfs_cuda_warp(int n, int source, std::vector<int> &distance) {
  distance.assign(n, -1);
  distance[source] = 0;

  CUDA_CHECK(cudaMemcpy(d_distance, distance.data(), n * sizeof(int),
                        cudaMemcpyHostToDevice));

  int frontier_size = 1;
  int level = 0;

  CUDA_CHECK(
      cudaMemcpy(d_frontier, &source, sizeof(int), cudaMemcpyHostToDevice));

  const int threads_per_block = 256;

  while (frontier_size > 0) {
    int warps_per_block = threads_per_block / 32;

    int blocks = (frontier_size + warps_per_block - 1) / warps_per_block;

    CUDA_CHECK(cudaMemset(d_next_count, 0, sizeof(int)));

    bfs_expand_warp<<<blocks, threads_per_block>>>(
        frontier_size, d_frontier, d_row_offsets, d_col_indices, d_distance,
        d_next_frontier, d_next_count, level);

    CUDA_CHECK(cudaGetLastError());

    CUDA_CHECK(cudaMemcpy(&frontier_size, d_next_count, sizeof(int),
                          cudaMemcpyDeviceToHost));

    std::swap(d_frontier, d_next_frontier);
    level++;
  }

  CUDA_CHECK(cudaMemcpy(distance.data(), d_distance, n * sizeof(int),
                        cudaMemcpyDeviceToHost));
}

void cleanup_cuda() {
  cudaFree(d_row_offsets);
  cudaFree(d_col_indices);
  cudaFree(d_distance);
  cudaFree(d_frontier);
  cudaFree(d_next_frontier);
  cudaFree(d_next_count);

  d_row_offsets = nullptr;
  d_col_indices = nullptr;
  d_distance = nullptr;
  d_frontier = nullptr;
  d_next_frontier = nullptr;
  d_next_count = nullptr;
}
