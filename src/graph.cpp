
#include <iostream>
#include <fstream>
#include <vector>
#include <stdexcept>
#include <chrono>


using namespace std;

int main() {
	const int n = 100000;

    	vector<int> row_offsets(n + 1);

    	ifstream row_file("data/row_offsets.bin", ios::binary);

    	if (!row_file) {
        	throw runtime_error("Cannot open data/row_offsets.bin");
    	}

    	row_file.read(
        	reinterpret_cast<char*>(row_offsets.data()),
        	row_offsets.size() * sizeof(int)
    	);

    	if (!row_file) {
        	throw runtime_error("Failed to read data/row_offsets.bin");
    	}

    	int m = row_offsets[n];

    	vector<int> col_indices(m);

    	ifstream col_file("data/col_indices.bin", ios::binary);

    	if (!col_file) {
        	throw runtime_error("Cannot open data/col_indices.bin");
    	}

    	col_file.read(
        	reinterpret_cast<char*>(col_indices.data()),
        	col_indices.size() * sizeof(int)
    	);

    	if (!col_file) {
        	throw runtime_error("Failed to read data/col_indices.bin");
    	}

    	cout << "Vertices: " << n << '\n';
    	cout << "CSR entries: " << m << '\n';
    	cout << "Undirected edges: " << m / 2 << '\n';

    	int source = 0;

	const int repetitions = 10;

	double total_ms = 0;

	for (int r = 0; r < repetitions; r++) {
		vector<int> distance(n, -1);
		vector<int> frontier;
		vector<int> next_frontier;

		auto start = chrono::steady_clock::now();

		distance[source] = 0;
		frontier.push_back(source);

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
		}

		auto end = chrono::steady_clock::now();

		chrono::duration<double, milli> elapsed = end - start;
		total_ms += elapsed.count();
	}

	cout << "Average BFS time: "
     		<< total_ms / repetitions << " ms\n";
    	
	return 0;
}
