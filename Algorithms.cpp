#include "Algorithms.h"
#include <queue>
#include <algorithm>
#include <limits>
#include <functional>
#include <tuple>
#include <utility>

using namespace std;

using AdjList = vector<vector<pair<int, long long>>>;

// Build an adjacency list for an undirected graph
static AdjList buildAdjList(const Graph& graph) {
    AdjList adj(graph.names.size());

    for (const Edge& edge : graph.edges) {
        adj[edge.u].push_back({edge.v, edge.weight});
        adj[edge.v].push_back({edge.u, edge.weight});
    }

    return adj;
}

// Prim's algorithm
MSTResult minimumSpanningTree(const Graph& graph) {
    int n = static_cast<int>(graph.names.size());
    AdjList adj = buildAdjList(graph);

    vector<bool> visited(n, false);
    vector<Edge> selectedEdges;
    long long totalWeight = 0;

    using Item = tuple<long long, int, int>;

    priority_queue<Item, vector<Item>, greater<Item>> pq;

    visited[0] = true;

    for (const auto& [v, weight] : adj[0]) {
        pq.push({weight, 0, v});
    }

    while (!pq.empty() &&
           selectedEdges.size() < graph.names.size() - 1) {

        auto [weight, u, v] = pq.top();
        pq.pop();

        if (visited[v]) {
            continue;
        }

        visited[v] = true;
        selectedEdges.push_back({u, v, weight});
        totalWeight += weight;

        for (const auto& [next, nextWeight] : adj[v]) {
            if (!visited[next]) {
                pq.push({nextWeight, v, next});
            }
        }
    }

    if (selectedEdges.size() != graph.names.size() - 1) {
        return {false, 0, {}};
    }

    return {true, totalWeight, selectedEdges};
}

// Dijkstra's algorithm
PathResult shortestPath(const Graph& graph,
                        int source, int target) {

    if (source == target) {
        return {true, 0, {source}};
    }

    int n = static_cast<int>(graph.names.size());
    AdjList adj = buildAdjList(graph);

    const long long INF = numeric_limits<long long>::max();

    vector<long long> dist(n, INF);
    vector<int> parent(n, -1);
    vector<bool> reached(n, false);

    using Item = pair<long long, int>;

    priority_queue<Item, vector<Item>, greater<Item>> pq;

    dist[source] = 0;
    reached[source] = true;
    pq.push({0, source});

    while (!pq.empty()) {
        auto [currentDist, u] = pq.top();
        pq.pop();

        if (currentDist != dist[u]) {
            continue;
        }

        if (u == target) {
            break;
        }

        for (const auto& [v, weight] : adj[u]) {

            if (currentDist > INF - weight) {
                continue;
            }

            long long newDist = currentDist + weight;

            if (!reached[v] || newDist < dist[v]) {
                dist[v] = newDist;
                reached[v] = true;
                parent[v] = u;

                pq.push({newDist, v});
            }
        }
    }

    if (!reached[target]) {
        return {false, 0, {}};
    }

    vector<int> path;

    for (int v = target; v != -1; v = parent[v]) {
        path.push_back(v);
    }

    reverse(path.begin(), path.end());

    return {true, dist[target], path};
}
