#include "Labs.h"
#include "../Graph/WeightedGraph.h"
#include <iostream>
#include <iomanip>
#include <vector>
using namespace std;

// Builds a graph from triples: { 0,1,4,  0,2,1 } = 0-1 (4) and 0-2 (1)
WeightedGraph w10Graph(int vertices, bool isDirected,
    const vector<int>& edges)
{
    WeightedGraph g(vertices, isDirected);
    for (int i = 0; i + 2 < (int)edges.size(); i += 3)
        g.addEdge(edges[i], edges[i + 1], edges[i + 2]);
    return g;
}

// One output line: a label, then the numbers in columns of width 5.
// INF ("no path") is printed as text.
void w10Row(const char* label, const vector<int>& values)
{
    cout << label;
    for (int x : values) {
        if (x == INF)
            cout << "  INF";
        else
            cout << setw(5) << x;
    }
    cout << endl;
}

// A path as 0 -> 2 -> 1; an empty path is printed as "no path"
void w10Path(const char* label, const vector<int>& path)
{
    cout << label;
    if (path.empty())
        cout << " no path";
    for (int i = 0; i < (int)path.size(); i++)
        cout << (i == 0 ? " " : " -> ") << path[i];
    cout << endl;
}

void runWeek10()
{
    cout << "--- Week 10: Graph Algorithms ---" << endl;
    cout << boolalpha;

    // ---------- Q1: breadth-first search ----------
    // metro: 7 stations, every connection counts 1
    WeightedGraph metro = w10Graph(7, false,
        { 0,1,1,  0,2,1,  1,3,1,  2,3,1,  3,4,1,  4,5,1,  5,6,1 });
    cout << "[Q1] metro: " << metro.vertexCount() << " stations, "
        << metro.edgeCount() << " connections" << endl;
    metro.display();
    PathResult from0 = metro.bfs(0);
    PathResult from3 = metro.bfs(3);
    w10Row("[Q1] bfs(0) order :", from0.order);
    w10Row("[Q1] bfs(3) order :", from3.order);
    w10Row("[Q1]        vertex:", { 0, 1, 2, 3, 4, 5, 6 });
    w10Row("[Q1] bfs(0) dist  :", from0.dist);
    w10Row("[Q1] bfs(3) dist  :", from3.dist);

    // ---------- Q2: from the parents to the path ----------
    w10Row("[Q2] bfs(0) parent:", from0.parent);
    w10Row("[Q2] bfs(3) parent:", from3.parent);
    vector<int> path = metro.pathTo(from0, 6);
    w10Path("[Q2] path 0 to 6:", path);
    path = metro.pathTo(from3, 0);
    w10Path("[Q2] path 3 to 0:", path);
    path = metro.pathTo(from0, 0);
    w10Path("[Q2] path 0 to 0:", path);

    // ---------- Q3: no path, connected components ----------
    // parts: the metro without 3-4, plus a lonely station 7
    WeightedGraph parts = w10Graph(8, false,
        { 0,1,1,  0,2,1,  1,3,1,  2,3,1,  4,5,1,  5,6,1 });
    PathResult part0 = parts.bfs(0);
    cout << "[Q3] parts: " << parts.vertexCount() << " stations, "
        << parts.edgeCount() << " connections" << endl;
    w10Row("[Q3] bfs(0) order :", part0.order);
    w10Row("[Q3]        vertex:", { 0, 1, 2, 3, 4, 5, 6, 7 });
    w10Row("[Q3] bfs(0) dist  :", part0.dist);
    path = parts.pathTo(part0, 6);
    w10Path("[Q3] path 0 to 6:", path);
    int metroParts = metro.countComponents();
    int partsParts = parts.countComponents();
    cout << "[Q3] components: metro " << metroParts << ", parts "
        << partsParts << endl;

    // ---------- Q4: weighted edges ----------
    // roads: 6 cities, the weight of a road is its length in km
    WeightedGraph roads = w10Graph(6, false,
        { 0,1,4,  0,2,1,  1,2,2,  1,3,5,  2,3,8,  2,4,10,  3,4,2,
          3,5,6,  4,5,3 });
    cout << "[Q4] roads: " << roads.vertexCount() << " cities, "
        << roads.edgeCount() << " roads" << endl;
    roads.display();
    PathResult hops = roads.bfs(0);
    path = roads.pathTo(hops, 5);
    int cost = roads.pathCost(path);
    w10Path("[Q4] bfs path 0 to 5:", path);
    w10Row("[Q4] cost of the bfs path:", { cost });
    int costA = roads.pathCost({ 0, 2, 4, 5 });
    int costB = roads.pathCost({ 0, 2, 1, 3, 4, 5 });
    int costC = roads.pathCost({ 0, 3, 5 });
    w10Row("[Q4] cost of 0-2-4-5, 0-2-1-3-4-5, 0-3-5:",
        { costA, costB, costC });

    // ---------- Q5: Dijkstra's algorithm ----------
    PathResult best = roads.dijkstra(0);
    w10Row("[Q5] dijkstra(0) order :", best.order);
    w10Row("[Q5]             vertex:", { 0, 1, 2, 3, 4, 5 });
    w10Row("[Q5]             dist  :", best.dist);
    w10Row("[Q5]             parent:", best.parent);
    path = roads.pathTo(best, 5);
    cost = roads.pathCost(path);
    w10Path("[Q5] path 0 to 5:", path);
    w10Row("[Q5] cost of this path:", { cost });
    PathResult back = roads.dijkstra(5);
    w10Row("[Q5] dijkstra(5) dist  :", back.dist);

    // ---------- Q6: early exit, unit weights, counting ----------
    PathResult early = roads.dijkstra(0, 1);
    w10Row("[Q6] dijkstra(0), stop at 1: order :", early.order);
    w10Row("[Q6]                         dist  :", early.dist);
    PathResult unit = metro.dijkstra(0);
    bool same = (unit.dist == from0.dist);
    w10Row("[Q6] metro, dijkstra(0) dist  :", unit.dist);
    cout << "[Q6] metro: same distances as bfs(0)? " << same << endl;
    cout << "[Q6] pushes  metro: bfs " << from0.pushes << ", dijkstra "
        << unit.pushes << "   roads: bfs " << hops.pushes
        << ", dijkstra " << best.pushes << endl;

    // ---------- Q7: negative weights ----------
    // flights: one-way, the weight is the price; 2 -> 1 PAYS you 4
    WeightedGraph flights = w10Graph(4, true,
        { 0,1,2,  0,2,5,  2,1,-4,  1,3,1 });
    bool negRoads = roads.hasNegativeWeight();
    bool negFlights = flights.hasNegativeWeight();
    cout << "[Q7] negative weight? roads " << negRoads << ", flights "
        << negFlights << endl;
    flights.display();
    PathResult cheap = flights.dijkstra(0);
    w10Row("[Q7] dijkstra(0) order :", cheap.order);
    w10Row("[Q7]             dist  :", cheap.dist);
    path = flights.pathTo(cheap, 3);
    w10Path("[Q7] path 0 to 3:", path);
    int viaTwo = flights.pathCost({ 0, 2, 1 });
    int viaTwoToThree = flights.pathCost({ 0, 2, 1, 3 });
    w10Row("[Q7] cost of 0-2-1 and 0-2-1-3:", { viaTwo, viaTwoToThree });
}
