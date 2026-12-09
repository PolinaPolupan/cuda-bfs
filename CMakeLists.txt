cmake_minimum_required(VERSION 3.24)

project(cuda_bfs LANGUAGES CXX CUDA)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CUDA_ARCHITECTURES 75)

find_package(benchmark REQUIRED)

add_executable(bfs
    src/main.cpp
    src/graph.cpp
    src/bfs_cpu.cpp
    src/bfs_cuda.cu
)

target_include_directories(bfs PRIVATE include)

target_link_libraries(bfs PRIVATE benchmark::benchmark)
