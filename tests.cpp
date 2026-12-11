#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "Algorithms.h"

#include <vector>
#include <limits>
#include <set>
#include <algorithm>

using namespace std;

// Find an edge in the original graph
static bool findEdge(const Graph& graph, int u, int v,
                     long long& weight) {
    for (const Edge& e : graph.edges) {
        if ((e.u == u && e.v == v) ||
            (e.u == v && e.v == u)) {
            weight = e.weight;
            return true;
        }
    }
    return false;
}

// Check MST legality
static void checkMST(const Graph& graph,
                     const MSTResult& result) {
    REQUIRE(result.exists);

    int n = static_cast<int>(graph.names.size());

    REQUIRE(result.selectedEdges.size() ==
            graph.names.size() - 1);

    vector<int> component(n);

    for (int i = 0; i < n; i++) {
        component[i] = i;
    }

    set<pair<int, int>> usedEdges;
    long long sum = 0;

    for (const Edge& e : result.selectedEdges) {
        REQUIRE(e.u >= 0);
        REQUIRE(e.u < n);
        REQUIRE(e.v >= 0);
        REQUIRE(e.v < n);

        long long weight = 0;

        REQUIRE(findEdge(graph, e.u, e.v, weight));
        CHECK(weight == e.weight);

        pair<int, int> key = {
            min(e.u, e.v), max(e.u, e.v)
        };

        CHECK(usedEdges.insert(key).second);

        // An edge inside one component creates a cycle
        REQUIRE(component[e.u] != component[e.v]);

        int oldComponent = component[e.v];
        int newComponent = component[e.u];

        for (int& c : component) {
            if (c == oldComponent) {
                c = newComponent;
            }
        }

        sum += e.weight;
    }

    for (int i = 0; i < n; i++) {
        CHECK(component[i] == component[0]);
    }

    CHECK(sum == result.totalWeight);
}

// Check shortest path legality
static void checkPath(const Graph& graph,
                      const PathResult& result,
                      int source, int target) {
    REQUIRE(result.exists);
    REQUIRE_FALSE(result.vertices.empty());

    CHECK(result.vertices.front() == source);
    CHECK(result.vertices.back() == target);

    set<int> visited;
    long long sum = 0;

    for (int v : result.vertices) {
        REQUIRE(v >= 0);
        REQUIRE(static_cast<size_t>(v) <
                graph.names.size());

        CHECK(visited.insert(v).second);
    }

    for (size_t i = 1; i < result.vertices.size(); i++) {
        long long weight = 0;

        REQUIRE(findEdge(graph,
                         result.vertices[i - 1],
                         result.vertices[i],
                         weight));

        sum += weight;
    }

    CHECK(sum == result.totalWeight);
}

// Independent exhaustive search of simple paths
static void enumeratePaths(
    const Graph& graph,
    int current,
    int target,
    vector<bool>& visited,
    long long distance,
    long long& best,
    bool& found) {

    if (current == target) {
        if (!found || distance < best) {
            best = distance;
            found = true;
        }
        return;
    }

    visited[current] = true;

    for (const Edge& e : graph.edges) {
        int next = -1;

        if (e.u == current) {
            next = e.v;
        } else if (e.v == current) {
            next = e.u;
        }

        if (next != -1 && !visited[next]) {
            if (distance <=
                numeric_limits<long long>::max() -
                e.weight) {

                enumeratePaths(
                    graph, next, target, visited,
                    distance + e.weight, best, found
                );
            }
        }
    }

    visited[current] = false;
}

// Compare Dijkstra with the independent checker
static void checkOptimalPath(const Graph& graph,
                             int source, int target) {
    REQUIRE(graph.names.size() <= 5);

    vector<bool> visited(graph.names.size(), false);

    long long best = 0;
    bool found = false;

    enumeratePaths(graph, source, target,
                   visited, 0, best, found);

    PathResult result =
        shortestPath(graph, source, target);

    REQUIRE(result.exists == found);

    if (found) {
        CHECK(result.totalWeight == best);
        checkPath(graph, result, source, target);
    } else {
        CHECK(result.totalWeight == 0);
        CHECK(result.vertices.empty());
    }
}

TEST_CASE("Sample graph") {
    Graph graph = {
        {"A", "B", "C", "D"},
        {
            {0, 1, 2},
            {1, 2, 2},
            {0, 2, 3},
            {2, 3, 1},
            {0, 3, 9},
            {1, 3, 7}
        }
    };

    MSTResult mst = minimumSpanningTree(graph);

    checkMST(graph, mst);
    CHECK(mst.totalWeight == 5);

    PathResult path = shortestPath(graph, 0, 3);

    checkPath(graph, path, 0, 3);
    CHECK(path.totalWeight == 4);

    checkOptimalPath(graph, 0, 3);
}

TEST_CASE("Single vertex graph") {
    Graph graph = {{"A"}, {}};

    MSTResult mst = minimumSpanningTree(graph);

    checkMST(graph, mst);
    CHECK(mst.totalWeight == 0);
    CHECK(mst.selectedEdges.empty());

    PathResult path = shortestPath(graph, 0, 0);

    checkPath(graph, path, 0, 0);
    CHECK(path.totalWeight == 0);
    CHECK(path.vertices.size() == 1);

    checkOptimalPath(graph, 0, 0);
}

TEST_CASE("Disconnected graph - different components") {
    Graph graph = {
        {"A", "B", "C", "D"},
        {{0, 1, 3}, {2, 3, 4}}
    };

    MSTResult mst = minimumSpanningTree(graph);

    CHECK_FALSE(mst.exists);
    CHECK(mst.totalWeight == 0);
    CHECK(mst.selectedEdges.empty());

    checkOptimalPath(graph, 0, 2);
}

TEST_CASE("Disconnected graph - same component") {
    Graph graph = {
        {"A", "B", "C", "D"},
        {{0, 1, 3}, {2, 3, 4}}
    };

    MSTResult mst = minimumSpanningTree(graph);

    CHECK_FALSE(mst.exists);
    CHECK(mst.totalWeight == 0);
    CHECK(mst.selectedEdges.empty());

    PathResult path = shortestPath(graph, 0, 1);

    checkPath(graph, path, 0, 1);
    CHECK(path.totalWeight == 3);

    checkOptimalPath(graph, 0, 1);
}

TEST_CASE("Multiple optimal solutions") {
    Graph graph = {
        {"A", "B", "C", "D"},
        {
            {0, 1, 1},
            {1, 3, 1},
            {0, 2, 1},
            {2, 3, 1}
        }
    };

    MSTResult mst = minimumSpanningTree(graph);

    checkMST(graph, mst);
    CHECK(mst.totalWeight == 3);

    PathResult path = shortestPath(graph, 0, 3);

    checkPath(graph, path, 0, 3);
    CHECK(path.totalWeight == 2);

    checkOptimalPath(graph, 0, 3);
}

TEST_CASE("Indirect path shorter than direct edge") {
    Graph graph = {
        {"A", "B", "C"},
        {
            {0, 1, 2},
            {1, 2, 3},
            {0, 2, 10}
        }
    };

    MSTResult mst = minimumSpanningTree(graph);

    checkMST(graph, mst);
    CHECK(mst.totalWeight == 5);

    PathResult path = shortestPath(graph, 0, 2);

    checkPath(graph, path, 0, 2);
    CHECK(path.totalWeight == 5);
    CHECK(path.vertices.size() == 3);

    checkOptimalPath(graph, 0, 2);
}
