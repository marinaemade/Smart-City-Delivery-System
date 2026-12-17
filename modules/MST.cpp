#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <limits>
#include "../include/MST.h"

using namespace std;

namespace {

struct Edge {
    int u, v, weight;
};

vector<int> parent_;
vector<int> rank_;

int findSet(int x) {
    if (parent_[x] != x)
        parent_[x] = findSet(parent_[x]);
    return parent_[x];
}

void unionSets(int x, int y) {
    int rx = findSet(x), ry = findSet(y);
    if (rx == ry) return;
    if (rank_[rx] < rank_[ry])      parent_[rx] = ry;
    else if (rank_[rx] > rank_[ry]) parent_[ry] = rx;
    else { parent_[ry] = rx; rank_[rx]++; }
}

int getLocIndex(const vector<string>& locations, const string& name) {
    for (size_t i = 0; i < locations.size(); i++)
        if (locations[i] == name) return (int)i;
    return -1;
}

bool compEdges(const Edge& a, const Edge& b) {
    return a.weight < b.weight;
}

void discardLine() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

} // namespace

void minSpanTree() {
    int numLocations, candidateLinks;
    cout << "Enter number of locations and candidate links: ";
    cin >> numLocations >> candidateLinks;

    if (!cin || numLocations <= 0 || candidateLinks < 0) {
        discardLine();
        cout << "Invalid input.\n";
        return;
    }

    vector<string> locations(numLocations);
    bool bad = false;
    string errorMsg;
    cout << "Enter location names: ";
    for (int i = 0; i < numLocations; i++) {
        cin >> locations[i];
        if (!cin) {
            discardLine();
            cout << "Invalid location.\n";
            return;
        }
        for (int j = 0; j < i; j++)
            if (locations[i] == locations[j] && !bad) {
                bad = true;
                errorMsg = "Duplicate location names.";
            }
    }

    vector<Edge> edges;
    cout << "Enter links (from to cost), one per line:\n";
    for (int i = 0; i < candidateLinks; i++) {
        string from, to;
        int cost;
        cin >> from >> to >> cost;
        if (!cin) {
            discardLine();
            cout << "Invalid link input.\n";
            return;
        }
        int u = getLocIndex(locations, from);
        int v = getLocIndex(locations, to);
        if (u == -1 || v == -1) {
            if (!bad) {
                bad = true;
                errorMsg = "Unknown location in link.";
            }
            continue;
        }
        edges.push_back({u, v, cost});
    }

    if (bad) {
        cout << errorMsg << "\n";
        return;
    }

    sort(edges.begin(), edges.end(), compEdges);

    parent_.assign(numLocations, 0);
    rank_.assign(numLocations, 0);
    for (int i = 0; i < numLocations; i++) parent_[i] = i;

    vector<Edge> mst;
    long long totalCost = 0;
    for (size_t i = 0; i < edges.size(); i++) {
        if (findSet(edges[i].u) != findSet(edges[i].v)) {
            mst.push_back(edges[i]);
            totalCost += edges[i].weight;
            unionSets(edges[i].u, edges[i].v);
        }
        if ((int)mst.size() == numLocations - 1) break;
    }

    if ((int)mst.size() != numLocations - 1) {
        cout << "No spanning tree exists.\n";
        cout << "The network is disconnected.\n";
        return;
    }

    cout << "Selected MST edges:\n";
    for (size_t i = 0; i < mst.size(); i++)
        cout << locations[mst[i].u] << " - " << locations[mst[i].v]
             << " : " << mst[i].weight << "\n";
    cout << "Total installation cost: " << totalCost << "\n";
}