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
    if (source < 0 || source >= numVertices)
        return result;              // no such vertex: nothing is reached
    queue<int> waiting;             // discovered, neighbours not seen yet
    result.dist[source] = 0;
    waiting.push(source);
    result.pushes++;
    while (!waiting.empty()) {
        int u = waiting.front();
        waiting.pop();
        result.order.push_back(u);
        for (const Edge& e : adjList[u]) {
            int v = e.to;
            if (result.dist[v] == INF) {            // not discovered yet
                result.dist[v] = result.dist[u] + 1;    // one edge more
                result.parent[v] = u;                   // we came from u
                waiting.push(v);
                result.pushes++;
            }
        }
    }
    return result;
}

// ============================ Q2 ============================
vector<int> WeightedGraph::pathTo(const PathResult& result,
    int destination) const
{
    vector<int> path;
    if (destination < 0 || destination >= numVertices ||
        result.dist[destination] == INF)
        return path;                // no path: the vector stays empty
    for (int v = destination; v != -1; v = result.parent[v])
        path.push_back(v);          // destination, ..., source
    reverse(path.begin(), path.end());      // source, ..., destination
    return path;
}

// ============================ Q3 ============================
int WeightedGraph::countComponents() const
{
    vector<bool> seen(numVertices, false);
    int components = 0;
    for (int v = 0; v < numVertices; v++) {
        if (seen[v])
            continue;               // v belongs to an earlier component
        components++;               // v starts a new component
        PathResult part = bfs(v);
        for (int u : part.order)
            seen[u] = true;         // everything that v can reach
    }
    return components;
}

// ============================ Q4 ============================
int WeightedGraph::pathCost(const vector<int>& path) const
{
    if (path.empty())
        return INF;                 // "no path" costs infinitely much
    int total = 0;
    for (int i = 0; i + 1 < (int)path.size(); i++) {
        int weight = 0;
        if (!getWeight(path[i], path[i + 1], weight))
            return INF;             // this step is not an edge
        total += weight;
    }
    return total;
}

// ============================ Q5 ============================
// (distance, vertex): pairs are compared by the distance first
typedef pair<int, int> Entry;

PathResult WeightedGraph::dijkstra(int source, int stopAt) const
{
    PathResult result = emptyResult();
    // MIN-heap: greater<> puts the SMALLEST entry on top
    priority_queue<Entry, vector<Entry>, greater<Entry>> heap;
    if (source < 0 || source >= numVertices)
        return result;
    vector<bool> finished(numVertices, false);
    result.dist[source] = 0;
    heap.push(Entry(0, source));
    result.pushes++;
    while (!heap.empty()) {
        int u = heap.top().second;  // the closest vertex in the heap
        heap.pop();
        if (finished[u])
            continue;               // an old entry of a finished vertex
        finished[u] = true;         // dist[u] is final from now on
        result.order.push_back(u);
        if (u == stopAt)
            break;                  // Q6: the destination is finished
        for (const Edge& e : adjList[u]) {
            int v = e.to;
            int viaU = result.dist[u] + e.weight;   // source -> u -> v
            if (!finished[v] && viaU < result.dist[v]) {
                result.dist[v] = viaU;          // relaxation: the way
                result.parent[v] = u;           // through u is shorter
                heap.push(Entry(viaU, v));
                result.pushes++;
            }
        }
    }
    return result;
}

// ============================ Q7 ============================
bool WeightedGraph::hasNegativeWeight() const
{
    for (int u = 0; u < numVertices; u++)
        for (const Edge& e : adjList[u])
            if (e.weight < 0)
                return true;
    return false;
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
