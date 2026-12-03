#include <iostream>
#include <vector>
#include <queue>
#include <utility>
#include <functional>
#include <optional>
#include <limits>
#include <stdexcept>
#include <cassert>

using namespace std;

// Graphs in tasks 1, 2 and 4 are undirected adjacency lists
// Each edge is listed at both endpoints; a self-loop is listed twice
// Vertices are numbered from 0 to graph.size() - 1
using Graph = vector<vector<int>>;
using WeightedGraph = vector<vector<pair<int, int>>>; // neighbor, weight

// 1. Cycle detection by DFS: O(V + E) time and O(V) space
// visited neighbor other than the incoming edge closes a cycle
bool cycleDfs(const Graph& graph, int vertex, int parent, vector<bool>& visited)
{
    visited[vertex] = true;
    bool skippedParentEdge = false;
    for (int neighbor : graph[vertex])
    {
        if (neighbor == parent && !skippedParentEdge)
        {
            skippedParentEdge = true;
            continue;
        }
        if (visited[neighbor] || cycleDfs(graph, neighbor, vertex, visited))
            return true;
    }
    return false;
}

bool hasCycle(const Graph& graph)
{
    vector<bool> visited(graph.size(), false);
    for (size_t i = 0; i < graph.size(); i++)
    {
        if (!visited[i] && cycleDfs(graph, static_cast<int>(i), -1, visited))
            return true;
    }
    return false;
}

// 2. A nonempty undirected graph is a tree exactly when it is connected
// and has no cycle. O(V + E) time and O(V) space
bool isTree(const Graph& graph)
{
    if (graph.empty()) return false;
    vector<bool> visited(graph.size(), false);
    if (cycleDfs(graph, 0, -1, visited)) return false;
    for (bool seen : visited)
        if (!seen) return false;
    return true;
}

// 3. Dijkstra for directed or undirected graphs with nonnegative weights
// the min-heap selects the smallest tentative distance; stale entries are skipped
// O(V + E log(E + 1)) time and O(V + E) space with this lazy heap
// for simple graphs this is O((V + E) log(V + 1)). nullopt means unreachable
vector<optional<long long>> dijkstra(const WeightedGraph& graph, int source)
{
    if (source < 0 || static_cast<size_t>(source) >= graph.size())
        throw out_of_range("Invalid source vertex");
    for (const auto& edges : graph)
        for (const auto& edge : edges)
            if (edge.second < 0)
                throw invalid_argument("Dijkstra requires nonnegative weights");

    vector<optional<long long>> distance(graph.size());
    using Entry = pair<long long, int>;
    priority_queue<Entry, vector<Entry>, greater<Entry>> heap;
    distance[source] = 0;
    heap.emplace(0, source);
    while (!heap.empty())
    {
        auto [currentDistance, vertex] = heap.top();
        heap.pop();
        if (currentDistance != *distance[vertex]) continue;
        for (const auto& [neighbor, weight] : graph[vertex])
        {
            if (currentDistance > numeric_limits<long long>::max() - weight)
                throw overflow_error("Distance is too large");
            long long candidate = currentDistance + weight;
            if (!distance[neighbor] || candidate < *distance[neighbor])
            {
                distance[neighbor] = candidate;
                heap.emplace(candidate, neighbor);
            }
        }
    }
    return distance;
}

// 4 BFS two-coloring: O(V + E) time and O(V) space
// every edge must join opposite colors; start BFS in each component
bool isBipartite(const Graph& graph)
{
    vector<int> color(graph.size(), -1);
    queue<int> nodes;
    for (size_t i = 0; i < graph.size(); i++)
    {
        if (color[i] != -1) continue;
        color[i] = 0;
        nodes.push(static_cast<int>(i));
        while (!nodes.empty())
        {
            int vertex = nodes.front();
            nodes.pop();
            for (int neighbor : graph[vertex])
            {
                if (color[neighbor] == -1)
                {
                    color[neighbor] = 1 - color[vertex];
                    nodes.push(neighbor);
                }
                else if (color[neighbor] == color[vertex])
                    return false;
            }
        }
    }
    return true;
}

int main()
{
    // 1
    Graph tree = {{1, 2}, {0, 3}, {0}, {1}};
    Graph triangle = {{1, 2}, {0, 2}, {0, 1}};
    Graph disconnectedCycle = {{}, {2, 3}, {1, 3}, {1, 2}};
    assert(!hasCycle(tree));
    assert(hasCycle(triangle));
    assert(hasCycle(disconnectedCycle));
    assert(hasCycle({{0, 0}}));
    assert(hasCycle({{1, 1}, {0, 0}}));
    assert(!hasCycle({}));

    // 2
    assert(isTree(tree));
    assert(isTree({{}}));
    assert(!isTree(triangle));
    assert(!isTree({{}, {}}));
    assert(!isTree({}));

    // 3
    WeightedGraph graph = {{{1, 10}, {2, 1}}, {{3, 1}},
                           {{1, 2}, {3, 10}}, {}, {}};
    auto distances = dijkstra(graph, 0);
    assert(distances[0] == 0 && distances[1] == 3);
    assert(distances[2] == 1 && distances[3] == 4);
    assert(!distances[4]);
    assert(dijkstra({{{1, 0}}, {}}, 0)[1] == 0);
    bool negativeWeight = false;
    try { dijkstra({{{0, -1}}}, 0); }
    catch (const invalid_argument&) { negativeWeight = true; }
    assert(negativeWeight);
    bool invalidSource = false;
    try { dijkstra({}, 0); }
    catch (const out_of_range&) { invalidSource = true; }
    assert(invalidSource);

    // 4
    assert(isBipartite(tree));
    assert(isBipartite({{1, 3}, {0, 2}, {1, 3}, {0, 2}}));
    assert(!isBipartite(triangle));
    assert(!isBipartite(disconnectedCycle));
    assert(!isBipartite({{0, 0}}));
    assert(isBipartite({}));

    cout << "All tests passed!" << endl;
    return 0;
}
