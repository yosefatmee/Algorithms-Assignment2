#include "Algorithms.h"
#include <iostream>
#include <algorithm>
#include <map>
#include <utility>

using namespace std;

int main() {
    int n, m;
    cin >> n >> m;

    Graph graph;
    map<string, int> ids;

    // Read building names
    for (int i = 0; i < n; i++) {
        string name;
        cin >> name;

        graph.names.push_back(name);
        ids[name] = i;
    }

    // Read graph edges
    for (int i = 0; i < m; i++) {
        string u, v;
        long long weight;

        cin >> u >> v >> weight;

        graph.edges.push_back({
            ids[u], ids[v], weight
        });
    }

    // Read source and target
    string source, target;
    cin >> source >> target;

    // Run both algorithms
    MSTResult mst = minimumSpanningTree(graph);

    PathResult path = shortestPath(
        graph, ids[source], ids[target]
    );

    // Print MST result
    cout << "MST\n";

    if (!mst.exists) {
        cout << "NONE\n";
    } else {
        for (Edge& edge : mst.selectedEdges) {
            if (graph.names[edge.u] >
                graph.names[edge.v]) {
                swap(edge.u, edge.v);
            }
        }

        sort(mst.selectedEdges.begin(),
             mst.selectedEdges.end(),
             [&](const Edge& a, const Edge& b) {
                 if (a.weight != b.weight) {
                     return a.weight < b.weight;
                 }

                 if (graph.names[a.u] !=
                     graph.names[b.u]) {
                     return graph.names[a.u] <
                            graph.names[b.u];
                 }

                 return graph.names[a.v] <
                        graph.names[b.v];
             });

        cout << mst.totalWeight << " "
             << mst.selectedEdges.size() << "\n";

        for (const Edge& edge : mst.selectedEdges) {
            cout << graph.names[edge.u] << " "
                 << graph.names[edge.v] << " "
                 << edge.weight << "\n";
        }
    }

    // Print Dijkstra result
    cout << "DIJKSTRA\n";

    if (!path.exists) {
        cout << "NO_PATH\n";
    } else {
        cout << path.totalWeight << " "
             << path.vertices.size() - 1 << "\n";

        for (size_t i = 0; i < path.vertices.size(); i++) {
            if (i > 0) {
                cout << " ";
            }

            cout << graph.names[path.vertices[i]];
        }

        cout << "\n";
    }

    return 0;
}
