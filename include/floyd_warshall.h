#ifndef FLOYD_WARSHALL_H
#define FLOYD_WARSHALL_H
#include <vector>
#include <string>

using namespace std;



const int INF = 1000000000;
struct Road {
	string from, to;
	int cost;
};

vector<vector<int>> floydwarshall(const vector<string>& names, vector<Road>& roads);

void printMatrix(const vector<string>& names, const vector<vector<int>>& dist);

void runfloydwarshallModule();

#endif
