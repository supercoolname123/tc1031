#pragma once 
#include "AdjMatrix.h"
#include "AdjList.h"
#include "Edge.h"

class AppGrafo
{
private:
	int archs = 0;
	int vertices = 0;

	AdjList* adjList = NULL;
	AdjMatrix* adjMatrix = NULL;

	bool node_exists(int node);
public:
	//O(n), cargar el grafo con las conexiones tan solo requiere recorrer cada elemento de la lista una vez, 
	//y aunque hagamos eso para la lista y la matriz de adyacencia, la complejidad sigue siendo O(n)
	void loadGraph(std::vector<Edge> const& edges, int n, int m);

	//O(n) el recorrido de un grafo donde no se repiten nodos es tiempo lineal porque cada nodo solo se recorre 
	//una vez, esto es cierto para BFS y DFS.
	void DFS(int node);
	void BFS(int node);
};

