#pragma once
#include <vector>

// Week 10: a graph with a WEIGHT on every edge, stored as adjacency
// lists. An unweighted graph is the special case "every weight is 1".
const int INF = 1000000000;         // "no path": more than any distance

struct Edge
{
    int to;                         // the neighbour
    int weight;                     // the cost of going there
};

// Everything one search finds out about ONE source vertex
struct PathResult
{
    std::vector<int> dist;          // dist[v]: source -> v, INF = no path
    std::vector<int> parent;        // parent[v]: vertex before v, or -1
    std::vector<int> order;         // the vertices in the order they left
                                    // the queue / the heap
    int pushes;                     // insertions into the queue / heap
};

class WeightedGraph
{
private:
    int  numVertices;
    int  numEdges;
    bool directed;                  // false = undirected
    std::vector<std::vector<Edge>> adjList;     // adjList[u]: from u

    PathResult emptyResult() const; // dist INF, parent -1, pushes 0

public:
    WeightedGraph(int vertices, bool isDirected);

    bool addEdge(int source, int destination, int weight);
    bool getWeight(int source, int destination, int& weight) const;
    int  vertexCount() const;
    int  edgeCount() const;
    void display() const;           // 0: 1(4) 2(1) = to 1 costs 4, ...

    PathResult bfs(int source) const;                       // Q1
    std::vector<int> pathTo(const PathResult& result,
                            int destination) const;         // Q2
    int  countComponents() const;                           // Q3
    int  pathCost(const std::vector<int>& path) const;      // Q4
    PathResult dijkstra(int source, int stopAt = -1) const; // Q5, Q6
    bool hasNegativeWeight() const;                         // Q7
};
