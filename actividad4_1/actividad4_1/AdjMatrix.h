#pragma once
#include <vector>
#include <stack>
#include <iostream>
#include "Edge.h"

class AdjMatrix
{
private:
	std::vector<std::vector<bool>> graph;

public:
	AdjMatrix(std::vector<Edge> const& edges, int N);

	void DFS(int node, std::vector<bool> discovered);
};

