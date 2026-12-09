cmake_minimum_required(VERSION 3.24)

project(cuda_bfs LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)

option(HAS_CUDA "Build with CUDA support" OFF)

if(HAS_CUDA)
    enable_language(CUDA)
    set(CMAKE_CUDA_ARCHITECTURES 75)
endif()

find_package(benchmark REQUIRED)

set(BFS_SOURCES
    src/graph.cpp
    src/bfs_cpu.cpp
)

add_executable(bfs
    src/main.cpp
    ${BFS_SOURCES}
)

target_include_directories(bfs PRIVATE include)

add_executable(bfs_bench
    src/benchmark.cpp
    ${BFS_SOURCES}
)

target_include_directories(bfs_bench PRIVATE include)
target_link_libraries(bfs_bench PRIVATE benchmark::benchmark)

add_executable(bfs_example
    src/example.cpp
)

if(HAS_CUDA)
    target_sources(bfs PRIVATE src/bfs_cuda.cu)
    target_sources(bfs_bench PRIVATE src/bfs_cuda.cu)

    target_compile_definitions(bfs PRIVATE HAS_CUDA)
    target_compile_definitions(bfs_bench PRIVATE HAS_CUDA)
endif()

