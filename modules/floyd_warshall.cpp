#include "../include/floyd_warshall.h"
#include <iostream>
#include <map>
#include <algorithm>
#include <iomanip>
#include <vector>
#include <set>

using namespace std;

vector<vector<int>> floydwarshall(const vector<string>& names, vector<Road>& roads) {
	int n = names.size();
	map<string, int> index;
	for (int i = 0; i < n; i++) {
		index[names[i]] = i;
	}

	vector<vector<int>> dist(n, vector<int>(n, INF));

	for (int i = 0; i < n; i++) {
		dist[i][i] = 0;

	}

	for (const Road& r : roads) {
		int u = index[r.from];
		int v = index[r.to];
		if (r.cost < dist[u][v]) {
			dist[u][v] = r.cost;
			dist[v][u] = r.cost;
		}
	}

	for (int k = 0; k < n; k++) {
		for (int i = 0; i < n; i++) {
			if (dist[i][k] == INF)
				continue;
			for (int j = 0; j < n; j++) {
				if (dist[k][j] == INF)
					continue;
				if (dist[i][k] + dist[k][j] < dist[i][j])
					dist[i][j] = dist[i][k] + dist[k][j];
			}
		}
	}
	return dist;
}

void printMatrix(const vector<string>& names, const vector<vector<int>>& dist) {
	int n = names.size();
	size_t w = 3;
	for (const string& s : names)
		w = max(w, s.size());
	w += 2;
	cout << setw(w) << ' ';
	for (int j = 0; j < n; j++)
		cout << setw(w) << names[j];
	cout << '\n';

	for (int i = 0; i < n; i++) {
		cout << setw(w) << names[i];
		for (int j = 0; j < n; j++) {
			if (dist[i][j] == INF)
				cout << setw(w) << "INF";
			else cout << setw(w) << dist[i][j];
		}
		cout << "\n";
	}
}

void runfloydwarshallModule() {
	int n, m;
	cout << "Enter number of locations and number of roads : ";
	if (!(cin >> n >> m) || n <= 0 || m < 0) {
		cout << "Invalid input.location must be more than 0 and roads must be more than or equal zero.\n";
		cin.clear();
		cin.ignore(10000, '\n');
		return;
	}
	vector<string> names(n);
	map<string, int> seen;
	cout << "Enter " << n << "location names : ";
	for (int i = 0; i < n; i++) {
		cin >> names[i];
		if (seen.count(names[i])) {
			cout << "ivalid input : duplicate location name " << names[i] << ".\n";
			return;
		}
		seen[names[i]] = i;
	}

	vector<Road> roads(m);
	cout << "Enter " << m << "roads(from to cost), one per line : \n";
	for (int i = 0; i < m; i++) {
		cin >> roads[i].from >> roads[i].to >> roads[i].cost;
		if (!cin) {
			cout << " Invalid road input.\n";
			cin.clear();
			cin.ignore(10000, '\n');
			return;
		}
		if (!seen.count(roads[i].from) || !seen.count(roads[i].to)) {
			cout << "Invalid input : unknown location in road" << i + 1 << '\n';
			return;
		}
		if (roads[i].cost < 0) {
			cout << "Invalid input; road cost must be non - negative.\n";
			return;
		}
	}

	vector<vector<int>> dist = floydwarshall(names, roads);
	cout << "\nFloyd Warshall Matrix \n";
	printMatrix(names, dist);


}
