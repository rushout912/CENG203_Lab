#include "Graph.h"
#include <iostream>
#include <iomanip>
#include <queue>                    // std::queue for Kahn's method (Q6)
using namespace std;

Graph::Graph(int vertices, bool isDirected)
{
    numVertices = vertices;
    numEdges = 0;
    directed = isDirected;
    adjList.resize(vertices);       // one empty list per vertex
}

// ============================ Q1 ============================
bool Graph::addEdge(int source, int destination)
{
    if (source < 0 || source >= numVertices ||
        destination < 0 || destination >= numVertices)
        return false;               // no such vertex
    if (source == destination)
        return false;               // no loops in this course
    for (int v : adjList[source])
        if (v == destination)
            return false;           // the edge is already there
    adjList[source].push_back(destination);
    if (!directed)
        adjList[destination].push_back(source);     // and back
    numEdges++;
    return true;
}

// ============================ Q2 ============================
int Graph::outDegree(int v) const
{
    return (int)adjList[v].size();  // the length of v's own list
}

int Graph::inDegree(int v) const
{
    int count = 0;
    for (int u = 0; u < numVertices; u++)       // every list ...
        for (int w : adjList[u])                // ... every entry
            if (w == v)
                count++;
    return count;
}

// ============================ Q3 ============================
vector<vector<int>> Graph::toMatrix() const
{
    vector<vector<int>> m(numVertices, vector<int>(numVertices, 0));
    for (int u = 0; u < numVertices; u++)
        for (int v : adjList[u])
            m[u][v] = 1;            // row = from, column = to
    return m;
}

bool Graph::hasEdge(int source, int destination) const
{
    if (source < 0 || source >= numVertices)
        return false;
    for (int v : adjList[source])   // walks ONE list: O(out-degree)
        if (v == destination)
            return true;
    return false;
}

// ============================ Q4 ============================
bool Graph::cycleFromDirected(int v, vector<bool>& visited,
    vector<bool>& onStack) const
{
    visited[v] = true;
    onStack[v] = true;              // v is on the current DFS path
    for (int w : adjList[v]) {
        if (onStack[w])
            return true;            // an edge back into the path
        if (!visited[w] && cycleFromDirected(w, visited, onStack))
            return true;
    }
    onStack[v] = false;             // v is finished: off the path
    return false;
}

bool Graph::hasCycle() const
{
    vector<bool> visited(numVertices, false);
    vector<bool> onStack(numVertices, false);
    for (int v = 0; v < numVertices; v++)       // every start vertex
        if (!visited[v] && cycleFromDirected(v, visited, onStack))
            return true;
    return false;
}

bool Graph::isDAG() const
{
    return directed && !hasCycle();
}

// ============================ Q5 ============================
bool Graph::cycleFromUndirected(int v, int parent,
    vector<bool>& visited) const
{
    visited[v] = true;
    for (int w : adjList[v]) {
        if (w == parent)
            continue;               // the edge we just came along
        if (visited[w])
            return true;            // a second way to w: a cycle
        if (cycleFromUndirected(w, v, visited))
            return true;
    }
    return false;
}

bool Graph::hasCycleUndirected() const
{
    vector<bool> visited(numVertices, false);
    for (int v = 0; v < numVertices; v++)       // every component
        if (!visited[v] && cycleFromUndirected(v, -1, visited))
            return true;
    return false;
}

// ============================ Q6 ============================
bool Graph::topologicalSort(vector<int>& order) const
{
    order.clear();
    if (!directed)
        return false;               // only for directed graphs
    vector<int> inDeg(numVertices, 0);
    for (int u = 0; u < numVertices; u++)
        for (int v : adjList[u])
            inDeg[v]++;             // all in-degrees in one pass
    queue<int> ready;               // in-degree 0: nothing is missing
    for (int v = 0; v < numVertices; v++)
        if (inDeg[v] == 0)
            ready.push(v);
    while (!ready.empty()) {
        int u = ready.front();
        ready.pop();
        order.push_back(u);
        for (int v : adjList[u]) {
            inDeg[v]--;             // u is done: one prerequisite less
            if (inDeg[v] == 0)
                ready.push(v);
        }
    }
    return (int)order.size() == numVertices;    // false: a cycle
}

// ============================ Q7 ============================
bool Graph::removeEdge(int source, int destination)
{
    if (!hasEdge(source, destination))
        return false;
    adjList[source].remove(destination);
    if (!directed)
        adjList[destination].remove(source);    // and back
    numEdges--;
    return true;
}

// ============================ given ============================
int Graph::vertexCount() const
{
    return numVertices;
}

int Graph::edgeCount() const
{
    return numEdges;
}

bool Graph::isDirected() const
{
    return directed;
}

void Graph::display() const
{
    for (int v = 0; v < numVertices; v++) {
        cout << setw(4) << v << ":";
        for (int w : adjList[v])
            cout << " " << w;
        cout << endl;
    }
}

void Graph::printDegrees() const
{
    cout << "  vertex  out  in  out+in" << endl;
    for (int v = 0; v < numVertices; v++) {
        int out = outDegree(v);
        int in = inDegree(v);
        cout << setw(8) << v << setw(5) << out << setw(4) << in
            << setw(8) << out + in << endl;
    }
}

void Graph::printMatrix() const
{
    vector<vector<int>> m = toMatrix();
    cout << "     ";
    for (int v = 0; v < numVertices; v++)
        cout << setw(3) << v;
    cout << endl;
    for (int u = 0; u < numVertices; u++) {
        cout << setw(4) << u << ":";
        for (int v = 0; v < numVertices; v++) {
            bool inside = u < (int)m.size() && v < (int)m[u].size();
            cout << setw(3) << (inside ? m[u][v] : 0);  // safe size
        }
        cout << endl;
    }
}
