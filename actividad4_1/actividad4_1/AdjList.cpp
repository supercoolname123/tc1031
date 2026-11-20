#include "AdjList.h"

AdjList::AdjList(std::vector<Edge> const& edges, int N)
{
	graph.resize(N);
	for (auto& edge : edges)
	{
		graph[edge.src].push_back(edge.dest);
		graph[edge.dest].push_back(edge.src);
	}
}

void AdjList::BFS(int node, std::vector<bool>& discovered)
{
	std::queue<int> q;
	discovered[node] = true;
	q.push(node);

	while (!q.empty())
	{
		node = q.front();
		q.pop();
		std::cout << node << " ";

		// do for every edge (node -> u)
		for (int u : graph[node])
			if (!discovered[u])
			{
				discovered[u] = true;
				q.push(u);
			}
	}
}
