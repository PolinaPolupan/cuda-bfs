#pragma once

#include <vector>

void load_graph(const char *row_path, const char *col_path, int n,
                std::vector<int> &row_offsets, std::vector<int> &col_indices);
