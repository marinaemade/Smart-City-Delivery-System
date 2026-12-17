#include "../include/dijkstra.h"

#include <iostream>
#include <vector>
#include <queue>
#include <string>
#include <algorithm>
#include <limits>

using namespace std;

namespace {

struct Edge {
    int destination;
    int cost;
};

typedef pair<int, int> Node; // first = distance, second = location index

} // namespace

void runDijkstra() {

    int n, m;

    cout << "Enter number of locations and roads: ";
    if (!(cin >> n >> m) || n <= 0 || m < 0) {
        cout << "Invalid graph size.\n";
        return;
    }

    vector<string> names(n);
    cout << "Enter location names: ";
    for (int i = 0; i < n; i++) {
        cin >> names[i];
    }

    vector<vector<Edge>> graph(n);

    cout << "Enter roads (from to cost), one per line:\n";
    for (int i = 0; i < m; i++) {

        string from, to;
        int cost;

        if (!(cin >> from >> to >> cost)) {
            cout << "Invalid road input.\n";
            return;
        }

        int u = -1, v = -1;
        for (int j = 0; j < n; j++) {
            if (names[j] == from) u = j;
            if (names[j] == to) v = j;
        }

        if (u == -1 || v == -1 || cost < 0) {
            cout << "Invalid road. Please enter valid locations "
                 << "and a non-negative cost.\n";
            return;
        }

        graph[u].push_back({v, cost});
        graph[v].push_back({u, cost});
    }

    string warehouse, destination;
    cout << "Enter warehouse and destination: ";
    if (!(cin >> warehouse >> destination)) {
        cout << "Invalid warehouse or destination input.\n";
        return;
    }

    int source = -1, target = -1;
    for (int i = 0; i < n; i++) {
        if (names[i] == warehouse) source = i;
        if (names[i] == destination) target = i;
    }

    if (source == -1 || target == -1) {
        cout << "Invalid warehouse or destination.\n";
        return;
    }

    const int INF = numeric_limits<int>::max();

    vector<int> dist(n, INF);
    vector<int> parent(n, -1);

    priority_queue<Node, vector<Node>, greater<Node>> pq;

    dist[source] = 0;
    pq.push({0, source});

    while (!pq.empty()) {

        int currentDist = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if (currentDist != dist[u]) continue;

        for (const Edge& edge : graph[u]) {

            int v = edge.destination;
            int weight = edge.cost;

            if (currentDist > INF - weight) continue;

            int newDist = currentDist + weight;

            if (newDist < dist[v]) {
                dist[v] = newDist;
                parent[v] = u;
                pq.push({newDist, v});
            }
        }
    }

    cout << "Dijkstra from " << warehouse << ":\n";

    for (int i = 0; i < n; i++) {
        cout << names[i] << ": ";
        if (dist[i] == INF) cout << "INF";
        else cout << dist[i];

        if (i != n - 1) cout << " ";
    }
    cout << "\n";

    if (dist[target] == INF) {

        cout << "Path to " << destination << ": No path\n";

    } else {

        vector<int> path;
        for (int cur = target; cur != -1; cur = parent[cur]) {
            path.push_back(cur);
        }
        reverse(path.begin(), path.end());

        cout << "Path to " << destination << ": ";
        for (int i = 0; i < (int)path.size(); i++) {
            cout << names[path[i]];
            if (i != (int)path.size() - 1) cout << " -> ";
        }
        cout << "\n";

        cout << "Total cost: " << dist[target] << "\n";
    }
}