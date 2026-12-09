
#include "bfs_cpu.hpp"
#include "bfs_cuda.hpp"
#include "graph.hpp"

#include <benchmark/benchmark.h>
#include <cstdlib>
#include <iostream>
#include <vector>
#include <algorithm>
#include <string>

int n = 100000;
constexpr int source = 0;

std::vector<int> row_offsets;
std::vector<int> col_indices;

static void BM_BfsCPU(benchmark::State &state) {
  std::vector<int> distance;

  for (auto _ : state) {
    bfs_cpu(n, row_offsets, col_indices, source, distance);

    benchmark::DoNotOptimize(distance.data());
    benchmark::ClobberMemory();
  }
}

static void BM_BfsCUDA(benchmark::State &state) {
  std::vector<int> distance;

  for (auto _ : state) {
    bfs_cuda(n, source, distance);

    benchmark::DoNotOptimize(distance.data());
  }
}

static void BM_BfsCUDAWarp(benchmark::State &state) {
  std::vector<int> distance;

  for (auto _ : state) {
    bfs_cuda_warp(n, source, distance);

    benchmark::DoNotOptimize(distance.data());
  }
}

BENCHMARK(BM_BfsCPU)->UseRealTime();
BENCHMARK(BM_BfsCUDA)->UseRealTime();
BENCHMARK(BM_BfsCUDAWarp)->UseRealTime();

int main(int argc, char **argv) {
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

  std::cout << "Vertices: " << n << '\n';
  std::cout << "CSR entries: " << col_indices.size() << '\n';
  std::cout << "Undirected edges: " << col_indices.size() / 2 << '\n';

  init_cuda(n, row_offsets, col_indices);

  std::vector<int> cpu_distance;
  std::vector<int> cuda_distance;
  std::vector<int> warp_distance;

  bfs_cpu(n, row_offsets, col_indices, source, cpu_distance);
  bfs_cuda(n, source, cuda_distance);
  bfs_cuda_warp(n, source, warp_distance);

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

  benchmark::Initialize(&argc, argv);

  if (benchmark::ReportUnrecognizedArguments(argc, argv)) {
    cleanup_cuda();
    return 1;
  }

  benchmark::RunSpecifiedBenchmarks();

  cleanup_cuda();
  benchmark::Shutdown();

  return 0;
}
