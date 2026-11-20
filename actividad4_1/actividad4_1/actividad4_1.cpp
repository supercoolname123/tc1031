#include <iostream>

#include <vector>
#include "Edge.h"
#include "AppGrafo.h"

int main()
{
	std::vector<Edge> edges = {
		//0 is unconnected node
		{1, 2}, {1, 7}, {1, 8}, {2, 3}, {2, 6}, {3, 4},
		{3, 5}, {8, 9}, {8, 12}, {9, 10}, {9, 11}
	};

	AppGrafo* app = new AppGrafo();
	app->loadGraph(edges, 13, edges.size());

	app->BFS(12);
	app->DFS(12);
}
