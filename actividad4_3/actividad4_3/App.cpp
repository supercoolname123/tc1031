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
    bool isIPNew = !nodeList->contains(ip);
    if (isIPNew) {
        nodeList->insert({ ip, createNode(ip) });
    }
}

int App::getFanOut(Node* node)
{
    return node->adyacentes.size();
}

App::App(std::string path)
{
    file_path = path;
    nodeList = new std::unordered_map<std::string, Node*>();
}

void App::run()
{
    std::vector<Edge> edges = parseEdgesList(file_path);
    loadNodeList(edges);
    printTopN(5);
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

        nodeList->at(currentEdge.src)->adyacentes.push_back(currentEdge.dest);
    } 
}

std::vector<Node*> App::findNodesWithMaxFanOut(int n)
{
    std::vector<Node*> maximums(n);

    int i = 0;
    int minFanOut = -1;
    int minimumIndex = -1;
    int currFanOut;
    for (const auto& [ip, current] : *nodeList)
    {
        if (i < n) { 
            maximums[i] = current;
            i++;
            continue;
        }
        else if (i == n) {  
            i++;
            minimumIndex = 0;
            minFanOut = getFanOut(maximums[minimumIndex]);
            for (int j = 0; j < n; j++) {
                currFanOut = getFanOut(maximums[j]);
                if (currFanOut < minFanOut) {
                    minFanOut = currFanOut;
                    minimumIndex = j;
                }
            }
        }
        
        currFanOut = getFanOut(current);
        if (currFanOut > minFanOut) {
            maximums[minimumIndex] = current;
            minFanOut = currFanOut;
            
            for (int j = 0; j < n; j++) {
                currFanOut = getFanOut(maximums[j]);
                if (currFanOut < minFanOut) {
                    minFanOut = currFanOut;
                    minimumIndex = j;
                }
            }
        }
    }
    return maximums;
}

void App::printTopN(int n)
{
    auto maxFanOuts = findNodesWithMaxFanOut(n);
    std::sort(maxFanOuts.begin(), maxFanOuts.end(), [](const Node* a, const Node* b) { return a->adyacentes.size() > b->adyacentes.size(); });

    std::cout << "Top " << n << ":" << std::endl;
    for (int i = 0; i < maxFanOuts.size(); i++) {
        std::cout << "ip: " << maxFanOuts[i]->ip << ", fanout: " << getFanOut(maxFanOuts[i]);
        std::cout << (i == 0 ? " (bootmaster)" : "") << std::endl;
    }
}
