#pragma once

#ifdef HAS_CUDA

#include <vector>

void init_cuda(int n, const std::vector<int> &row_offsets,
               const std::vector<int> &col_indices);

void bfs_cuda(int n, int source, std::vector<int> &distance);

void bfs_cuda_warp(int n, int source, std::vector<int> &distance);

void cleanup_cuda();

#endif
