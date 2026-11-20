#include "AdjMatrix.h"

AdjMatrix::AdjMatrix(std::vector<Edge> const& edges, int N)
{
	graph.resize(N);

	for (int i = 0; i < N; i++) {
		graph[i].resize(N);
	}

	for (int i = 0; i < edges.size(); i++) {
		Edge e = edges[i];
		graph[e.src][e.dest] = true;
		graph[e.dest][e.src] = true;
	}
}

void AdjMatrix::DFS(int node, std::vector<bool> discovered)
{
	discovered[node] = true;
	std::cout << node << " ";
	// do for every edge (node -> u)
	for (int i = 0; i < graph.size(); i++) {
		if (graph[node][i] && !discovered[i])
		{
			DFS(i, discovered);
		}
	}
}
