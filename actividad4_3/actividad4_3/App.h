#pragma once
#include <vector>
#include <unordered_map>

#include <string>
struct Edge{
	std::string src;
	std::string dest;
};

struct Node {
	std::string ip;
	std::vector<std::string> adyacentes;
};

class App
{
private:
	std::string file_path;
	std::unordered_map<std::string, Node*>* nodes_by_ip;

	Node* createNode(std::string ip);
	void addToNodeListIfNew(std::string ip);
	int getFanOut(Node* node);
	int findIndexOfMinimum(const std::vector<Node*>& nodeList);
	
	std::vector<Edge> parseEdgesList(std::string file_path);
	void loadNodeList(std::vector<Edge> edgesList);

	std::vector<Node*> findNodesWithMaxFanOut(int n);
	void printTopN(int n);
	void printNodeFanOuts();

public:
	App(std::string path);
	void run();
};

