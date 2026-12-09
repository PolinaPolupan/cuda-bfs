#pragma once

#include <vector>

void bfs_cuda(int n, const std::vector<int> &row_offsets,
              const std::vector<int> &col_indices, int source,
              std::vector<int> &distance);
