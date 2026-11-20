#pragma once
#include <vector>
#include <iostream>
#include <queue>
#include "Edge.h"

class AdjList
{
private:
	std::vector<std::vector<int>> graph;

public:
 
	AdjList(std::vector<Edge> const& edges, int N);

	void BFS(int node, std::vector<bool>& discovered);
};

