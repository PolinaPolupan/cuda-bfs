#include "bfs_cpu.hpp"

#ifdef HAS_CUDA
#include "bfs_cuda.hpp"
#endif

#include "graph.hpp"

#include <iostream>
#include <vector>

int main(int argc, char *argv[]) {
  int n = 100000;
  constexpr int source = 0;

  std::vector<int> row_offsets;
  std::vector<int> col_indices;

  int benchmark_argc = 1;

  for (int i = 1; i < argc; i++) {
    std::string arg = argv[i];

    if (arg == "--vertices" && i + 1 < argc) {
      n = std::stoi(argv[++i]);
    } else if (arg.rfind("--vertices=", 0) == 0) {
      n = std::stoi(arg.substr(11));
    } else {
      argv[benchmark_argc++] = argv[i];
    }
  }

  argc = benchmark_argc;

  load_graph("data/row_offsets.bin", "data/col_indices.bin", n, row_offsets,
             col_indices);

  std::vector<int> cpu_distance;

  bfs_cpu(n, row_offsets, col_indices, source, cpu_distance);

  int reached = 0;
  int max_distance = 0;

  for (int d : cpu_distance) {
    if (d != -1) {
      reached++;
      max_distance = std::max(max_distance, d);
    }
  }

  std::cout << "Reached vertices: " << reached << '\n';
  std::cout << "Maximum distance: " << max_distance << '\n';

#ifdef HAS_CUDA
  init_cuda(n, row_offsets, col_indices);

  std::vector<int> cuda_distance;
  std::vector<int> warp_distance;

  bfs_cuda(n, source, cuda_distance);
  bfs_cuda_warp(n, source, warp_distance);

  int cuda_mismatches = 0;
  int warp_mismatches = 0;

  for (int i = 0; i < n; i++) {
    if (cpu_distance[i] != cuda_distance[i])
      cuda_mismatches++;

    if (cpu_distance[i] != warp_distance[i])
      warp_mismatches++;
  }

  std::cout << "CUDA distance mismatches: " << cuda_mismatches << '\n';
  std::cout << "Warp distance mismatches: " << warp_mismatches << '\n';

  if (cuda_mismatches != 0 || warp_mismatches != 0) {
    cleanup_cuda();
    return 1;
  }
  cleanup_cuda();
#endif

  return 0;
}
