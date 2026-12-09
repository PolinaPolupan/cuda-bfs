#include "bfs_cpu.hpp"

void bfs_cpu(int n, const std::vector<int> &row_offsets,
             const std::vector<int> &col_indices, int source,
             std::vector<int> &distance) {
  distance.assign(n, -1);

  std::vector<int> frontier;
  std::vector<int> next_frontier;

  distance[source] = 0;
  frontier.push_back(source);

  int level = 0;

  while (!frontier.empty()) {
    for (int u : frontier) {
      for (int i = row_offsets[u]; i < row_offsets[u + 1]; i++) {
        int v = col_indices[i];

        if (distance[v] == -1) {
          distance[v] = distance[u] + 1;
          next_frontier.push_back(v);
        }
      }
    }

    frontier.swap(next_frontier);
    next_frontier.clear();
    level++;
  }
}
