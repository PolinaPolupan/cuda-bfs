#include <iostream>
#include <vector>


using namespace std;

int main() {
	int n = 7;

	vector<int> row_offsets = {0, 2, 5, 8, 9, 10, 11, 12};

	vector<int> col_indices = {
    		1, 2,
    		0, 3, 4,
    		0, 5, 6,
    		1,
    		1,
    		2,
    		2
	};

	int source = 0;

	vector<int> distance(n, -1);
	vector<int> frontier;
	vector<int> next_frontier;

	distance[source] = 0;
	frontier.push_back(source);

	while (!frontier.empty()) {
		for (int u : frontier) {

			int start = row_offsets[u];
			int end = row_offsets[u + 1];

			for (int i = start; i < end; i++) {
				int v = col_indices[i];
				if (distance[v] == -1) {
					distance[v] = distance[u] + 1;
					next_frontier.push_back(v);
				}
			}
		}

		frontier.swap(next_frontier);
		next_frontier.clear();
	}

	for (int i = 0; i < n; i++) {
        	cout << "Vertex " << i
             		<< ": distance = " << distance[i]
             		<< endl;
    	}

	return 0;
}
