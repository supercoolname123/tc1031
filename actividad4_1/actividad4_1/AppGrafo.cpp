#include "AppGrafo.h"
#include <stdexcept>

bool AppGrafo::node_exists(int node)
{
	return (node >= 0 && node < vertices);
}

void AppGrafo::loadGraph(std::vector<Edge> const& edges, int n, int m)
{
	adjList = new AdjList(edges, n);
	adjMatrix = new AdjMatrix(edges, n);

	vertices = n;
	archs = m;
}

void AppGrafo::DFS(int node) //con matriz
{
	if (!node_exists(node)) {
		throw std::range_error("El nodo no existe");
	}

	std::vector<bool> discovered(vertices);
	adjMatrix->DFS(node, discovered);
}

void AppGrafo::BFS(int node) //con lista
{
	if (!node_exists(node)) {
		throw std::range_error("El nodo no existe");
	}

	std::vector<bool> discovered(vertices);
	adjList->BFS(node, discovered);
}
