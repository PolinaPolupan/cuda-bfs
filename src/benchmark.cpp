#include "bfs_cpu.hpp"

#ifdef HAS_CUDA
#include "bfs_cuda.hpp"
#endif

#include "graph.hpp"

#include <benchmark/benchmark.h>
#include <vector>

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

#ifdef HAS_CUDA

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

#endif

BENCHMARK(BM_BfsCPU)->UseRealTime();

#ifdef HAS_CUDA
BENCHMARK(BM_BfsCUDA)->UseRealTime();
BENCHMARK(BM_BfsCUDAWarp)->UseRealTime();
#endif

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

#ifdef HAS_CUDA
  init_cuda(n, row_offsets, col_indices);
#endif

  benchmark::Initialize(&argc, argv);

  if (benchmark::ReportUnrecognizedArguments(argc, argv)) {
#ifdef HAS_CUDA
    cleanup_cuda();
#endif
    return 1;
  }

  benchmark::RunSpecifiedBenchmarks();

#ifdef HAS_CUDA
  cleanup_cuda();
#endif

  benchmark::Shutdown();

  return 0;
}
