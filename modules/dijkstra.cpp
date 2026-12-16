#include "dijkstra.h"

#include <iostream>
#include <vector>
#include <queue>
#include <string>
#include <algorithm>
#include <limits>

using namespace std;

// Represents one road connecting two locations.
struct Edge {
    int destination;
    int cost;
};

// Represents a location in the priority queue.
typedef pair<int, int> Node;
// first = distance, second = location index

void runDijkstra() {

    int n, m;

    cout << "\n===== Dijkstra Shortest Path =====\n";

    // Read the number of locations and roads.
    cout << "Enter number of locations and roads: ";
    cin >> n >> m;

    if (n <= 0 || m < 0) {
        cout << "Invalid graph size.\n";
        return;
    }

    // Store location names and their corresponding indices.
    vector<string> names(n);

    // Map each location name to its index.
    // We use a vector-based lookup to avoid requiring extra headers.
    for (int i = 0; i < n; i++) {
        cout << "Enter location " << i + 1 << ": ";
        cin >> names[i];
    }

    // Build an undirected weighted graph using an adjacency list.
    vector<vector<Edge>> graph(n);

    cout << "Enter roads (from to cost):\n";

    for (int i = 0; i < m; i++) {

        string from, to;
        int cost;

        cin >> from >> to >> cost;

        // Find the indices of the two locations.
        int u = -1, v = -1;

        for (int j = 0; j < n; j++) {
            if (names[j] == from) u = j;
            if (names[j] == to) v = j;
        }

        // Validate the road.
        if (u == -1 || v == -1 || cost < 0) {
            cout << "Invalid road. Please enter valid locations "
                 << "and a non-negative cost.\n";
            return;
        }

        // Add the road in both directions because the graph is undirected.
        graph[u].push_back({v, cost});
        graph[v].push_back({u, cost});
    }

    string warehouse, destination;

    cout << "Enter warehouse and destination: ";
    cin >> warehouse >> destination;

    int source = -1, target = -1;

    // Convert warehouse and destination names into indices.
    for (int i = 0; i < n; i++) {
        if (names[i] == warehouse) source = i;
        if (names[i] == destination) target = i;
    }

    if (source == -1 || target == -1) {
        cout << "Invalid warehouse or destination.\n";
        return;
    }

    // INF represents an unreachable location.
    const int INF = numeric_limits<int>::max();

    // Initialize all distances to INF.
    vector<int> dist(n, INF);

    // parent stores the previous location in the shortest path.
    // It is used later to reconstruct the path.
    vector<int> parent(n, -1);

    // Min-priority queue:
    // Always processes the location with the smallest known distance.
    priority_queue<Node, vector<Node>, greater<Node>> pq;

    // Distance from the warehouse to itself is zero.
    dist[source] = 0;
    pq.push({0, source});

    // Dijkstra's algorithm.
    while (!pq.empty()) {

        // Get the location with the smallest distance.
        int currentDist = pq.top().first;
        int u = pq.top().second;

        pq.pop();

        // Ignore outdated queue entries.
        if (currentDist != dist[u]) {
            continue;
        }

        // Explore all neighboring locations.
        for (const Edge& edge : graph[u]) {

            int v = edge.destination;
            int weight = edge.cost;

            // Avoid integer overflow when calculating distances.
            if (currentDist > INF - weight) {
                continue;
            }

            // Calculate the new possible distance.
            int newDist = currentDist + weight;

            // Update if a shorter path is found.
            if (newDist < dist[v]) {

                dist[v] = newDist;

                // Remember the previous location for path reconstruction.
                parent[v] = u;

                // Add the updated distance to the priority queue.
                pq.push({newDist, v});
            }
        }
    }

    // Display shortest distances from the selected warehouse.
    cout << "\nDijkstra from " << warehouse << ":\n";

    for (int i = 0; i < n; i++) {

        cout << names[i] << ": ";

        if (dist[i] == INF) {
            cout << "INF";
        } else {
            cout << dist[i];
        }

        if (i != n - 1) {
            cout << " ";
        }
    }

    cout << "\n";

    // Check whether the selected destination is reachable.
    if (dist[target] == INF) {

        cout << "Path to " << destination << ": No path\n";

    } else {

        // Reconstruct the shortest path using the parent array.
        vector<int> path;

        int current = target;

        while (current != -1) {
            path.push_back(current);
            current = parent[current];
        }

        // Reverse the path because we built it backwards.
        reverse(path.begin(), path.end());

        // Display the shortest path.
        cout << "Path to " << destination << ": ";

        for (int i = 0; i < (int)path.size(); i++) {

            cout << names[path[i]];

            if (i != (int)path.size() - 1) {
                cout << " -> ";
            }
        }

        cout << "\n";

        // Display the total shortest distance.
        cout << "Total cost: " << dist[target] << "\n";
    }
}
