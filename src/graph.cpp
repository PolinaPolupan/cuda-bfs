#include <fstream>
#include <iostream>
#include <stdexcept>
#include <vector>

using namespace std;

void load_graph(const char *row_path, const char *col_path, int n,
                std::vector<int> &row_offsets, std::vector<int> &col_indices) {
  row_offsets.resize(n + 1);

  std::ifstream row_file(row_path, std::ios::binary);

  if (!row_file) {
    throw std::runtime_error("Cannot open row offsets file");
  }

  row_file.read(reinterpret_cast<char *>(row_offsets.data()),
                row_offsets.size() * sizeof(int));

  if (!row_file) {
    throw std::runtime_error("Failed to read row offsets");
  }

  int m = row_offsets[n];
  col_indices.resize(m);

  std::ifstream col_file(col_path, std::ios::binary);

  if (!col_file) {
    throw std::runtime_error("Cannot open column indices file");
  }

  col_file.read(reinterpret_cast<char *>(col_indices.data()),
                col_indices.size() * sizeof(int));

  if (!col_file) {
    throw std::runtime_error("Failed to read column indices");
  }
}
