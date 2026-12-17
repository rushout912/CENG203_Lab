#include "WeightedGraph.h"
#include <iostream>
#include <iomanip>
#include <queue>                    // std::queue and std::priority_queue
#include <functional>               // std::greater: makes a MIN-heap
#include <algorithm>                // std::reverse
using namespace std;

WeightedGraph::WeightedGraph(int vertices, bool isDirected)
{
    numVertices = vertices;
    numEdges = 0;
    directed = isDirected;
    adjList.resize(vertices);       // one empty list per vertex
}

// ============================ Q1 ============================
PathResult WeightedGraph::bfs(int source) const
{
    PathResult result = emptyResult();
    // TODO: dist of the source, the queue, the loop
    return result;
}

// ============================ Q2 ============================
vector<int> WeightedGraph::pathTo(const PathResult& result,
                                  int destination) const
{
    vector<int> path;
    // TODO: follow result.parent from the destination, then reverse
    return path;
}

// ============================ Q3 ============================
int WeightedGraph::countComponents() const
{
    return 0;                       // TODO: one bfs per component
}

// ============================ Q4 ============================
int WeightedGraph::pathCost(const vector<int>& path) const
{
    return INF;                     // TODO: add up the edge weights
}

// ============================ Q5 ============================
// (distance, vertex): pairs are compared by the distance first
typedef pair<int, int> Entry;

PathResult WeightedGraph::dijkstra(int source, int stopAt) const
{
    PathResult result = emptyResult();
    // MIN-heap: greater<> puts the SMALLEST entry on top
    priority_queue<Entry, vector<Entry>, greater<Entry>> heap;
    // TODO (Q5): finished[], the loop with the relaxation
    // TODO (Q6): leave the loop when stopAt is finished
    return result;
}

// ============================ Q7 ============================
bool WeightedGraph::hasNegativeWeight() const
{
    return false;                   // TODO: look at every edge
}

// ============================ given ============================
bool WeightedGraph::addEdge(int source, int destination, int weight)
{
    if (source < 0 || source >= numVertices ||
        destination < 0 || destination >= numVertices)
        return false;               // no such vertex
    if (source == destination)
        return false;               // no loops
    int old = 0;
    if (getWeight(source, destination, old))
        return false;               // the edge is already there
    adjList[source].push_back({ destination, weight });
    if (!directed)
        adjList[destination].push_back({ source, weight }); // and back
    numEdges++;
    return true;
}

bool WeightedGraph::getWeight(int source, int destination,
                              int& weight) const
{
    if (source < 0 || source >= numVertices)
        return false;
    for (const Edge& e : adjList[source]) {
        if (e.to == destination) {
            weight = e.weight;
            return true;
        }
    }
    return false;                   // no edge source -> destination
}

int WeightedGraph::vertexCount() const
{
    return numVertices;
}

int WeightedGraph::edgeCount() const
{
    return numEdges;
}

void WeightedGraph::display() const
{
    for (int u = 0; u < numVertices; u++) {
        cout << setw(4) << u << ":";
        for (const Edge& e : adjList[u])
            cout << " " << e.to << "(" << e.weight << ")";
        cout << endl;
    }
}

PathResult WeightedGraph::emptyResult() const
{
    PathResult result;
    result.dist.assign(numVertices, INF);       // nothing is reached yet
    result.parent.assign(numVertices, -1);      // nobody has a parent
    result.pushes = 0;
    return result;
}
