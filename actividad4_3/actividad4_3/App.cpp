#include "App.h"
#include <fstream>
#include <sstream>
#include <exception>

#include <algorithm>
#include <iostream>
#include <unordered_set>

Node* App::createNode(std::string ip)
{
    return new Node{ ip, {} };
}

void App::addToNodeListIfNew(std::string ip)
{
    bool isIPNew = !nodes_by_ip->contains(ip);
    if (isIPNew) {
        nodes_by_ip->insert({ ip, createNode(ip) });
    }
}

int App::getFanOut(Node* node)
{
    return node->adyacentes.size();
}

int App::findIndexOfMinimum(const std::vector<Node*>& nodeList)
{
    int minIndex = 0;
    if (nodeList[minIndex] == NULL) {
        return 0;
    }

    int min = getFanOut(nodeList[minIndex]);
    for (int i = 0; i < nodeList.size(); i++) { 
        if (nodeList[i] == NULL) {
            return i;
        }

        if (int curr = getFanOut(nodeList[i]); curr <= min) {
            min = curr;
            minIndex = i;
        }
    }
    return minIndex;
}

App::App(std::string path)
{
    file_path = path;
    nodes_by_ip = new std::unordered_map<std::string, Node*>();
}

void App::run()
{
    const int N = 5;
    std::vector<Edge> edges = parseEdgesList(file_path);
    loadNodeList(edges);

    std::cout << "All fanouts:" << std::endl;
    printNodeFanOuts();
    std::cout << std::endl;

    std::cout << "Top " << N << ":" << std::endl;
    printTopN(N);
    std::cout << std::endl;

    std::cout << "Bootmaster: ";
    printTopN(1);
    std::cout << std::endl;
}

std::vector<Edge> App::parseEdgesList(std::string path)
{
    const bool FIRST_ROW_ARE_NAMES = true;
    std::vector<Edge> list; 

    std::ifstream file(path);
    if (!file.is_open()) {
        throw std::invalid_argument("Error: Could not open the file!");
    }

    std::string line;
    if (FIRST_ROW_ARE_NAMES) { std::getline(file, line); } //skip the column names
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        
        std::string source, destination;
        std::getline(ss, source, ',');
        std::getline(ss, destination, ',');
        
        list.push_back({ source, destination });
    }

    return list;
}

void App::loadNodeList(std::vector<Edge> edgesList)
{
    for (int i = 0; i < edgesList.size(); i++) {
        Edge currentEdge = edgesList[i];
        
        addToNodeListIfNew(currentEdge.src);
        addToNodeListIfNew(currentEdge.dest);

        nodes_by_ip->at(currentEdge.src)->adyacentes.push_back(currentEdge.dest);
    } 
}

std::vector<Node*> App::findNodesWithMaxFanOut(int n)
{
    std::vector<Node*> maximums(n);

    for (const auto& [ip, current] : *nodes_by_ip)
    {
        int currFanOut = getFanOut(current);  
        int minFromMaximumsIndex = findIndexOfMinimum(maximums);
        Node* minFromMaximums = maximums[minFromMaximumsIndex];
       
        if (minFromMaximums == NULL || currFanOut > getFanOut(minFromMaximums)) { 
            maximums[minFromMaximumsIndex] = current;
        }
    }
    return maximums;
}

void App::printTopN(int n)
{
    auto maxFanOuts = findNodesWithMaxFanOut(n);
    std::sort(maxFanOuts.begin(), maxFanOuts.end(), [](const Node* a, const Node* b) { return a->adyacentes.size() > b->adyacentes.size(); });

    for (int i = 0; i < maxFanOuts.size(); i++) {
        std::cout << "ip: " << maxFanOuts[i]->ip << ", fanout: " << getFanOut(maxFanOuts[i]) << std::endl;
    }
}

void App::printNodeFanOuts()
{
    for (const auto& [ip, current] : *nodes_by_ip){
        std::cout << "ip: " << ip << ", fanout: " << getFanOut(current) << std::endl;
    }
}
