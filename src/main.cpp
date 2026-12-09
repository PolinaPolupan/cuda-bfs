#include "bfs_cpu.hpp"
#include "bfs_cuda.hpp"
#include "graph.hpp"

#include <chrono>
#include <iostream>
#include <vector>

int main() {
  const int n = 100000;
  const int source = 0;
  const int repetitions = 10;

  std::vector<int> row_offsets;
  std::vector<int> col_indices;
  std::vector<int> distance;

  load_graph("data/row_offsets.bin", "data/col_indices.bin", n, row_offsets,
             col_indices);

  std::cout << "Vertices: " << n << '\n';
  std::cout << "CSR entries: " << col_indices.size() << '\n';
  std::cout << "Undirected edges: " << col_indices.size() / 2 << '\n';

  double total_ms = 0;

  for (int r = 0; r < repetitions; r++) {
    auto start = std::chrono::steady_clock::now();

    bfs_cpu(n, row_offsets, col_indices, source, distance);

    auto end = std::chrono::steady_clock::now();

    std::chrono::duration<double, std::milli> elapsed = end - start;
    total_ms += elapsed.count();
  }

  int reached = 0;
  int max_distance = 0;

  for (int d : distance) {
    if (d != -1) {
      reached++;
      max_distance = std::max(max_distance, d);
    }
  }

  std::cout << "Reached vertices: " << reached << '\n';
  std::cout << "Maximum distance: " << max_distance << '\n';

  std::cout << "Average CPU BFS time: " << total_ms / repetitions << " ms\n";

  std::vector<int> cuda_distance;

  init_cuda(n, row_offsets, col_indices);

  double cuda_total_ms = 0;

  for (int r = 0; r < repetitions; r++) {
    auto start = std::chrono::steady_clock::now();

    bfs_cuda(n, source, cuda_distance);

    auto end = std::chrono::steady_clock::now();

    std::chrono::duration<double, std::milli> elapsed = end - start;
    cuda_total_ms += elapsed.count();
  }

  cleanup_cuda();

  std::cout << "Average CUDA BFS time: " << cuda_total_ms / repetitions
            << " ms\n";

  int mismatches = 0;

  for (int i = 0; i < n; i++) {
    if (distance[i] != cuda_distance[i]) {
      mismatches++;
    }
  }

  std::cout << "Distance mismatches: " << mismatches << '\n';

  std::vector<int> warp_distance;

  double warp_total_ms = 0;

  for (int r = 0; r < repetitions; r++) {
    auto start = std::chrono::steady_clock::now();

    bfs_cuda_warp(n, source, warp_distance);

    auto end = std::chrono::steady_clock::now();

    std::chrono::duration<double, std::milli> elapsed = end - start;
    warp_total_ms += elapsed.count();
  }

  std::cout << "Average warp BFS time: " << warp_total_ms / repetitions
            << " ms\n";

  int warp_mismatches = 0;

  for (int i = 0; i < n; i++) {
    if (cpu_distance[i] != warp_distance[i]) {
      warp_mismatches++;
    }
  }

  std::cout << "Warp distance mismatches: " << warp_mismatches << '\n';

  return 0;
}
