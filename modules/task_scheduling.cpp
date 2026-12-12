#include "../include/task_scheduling.h"
#include <iostream>
#include <vector>
#include <queue>
#include <string>
#include <unordered_map>
#include <limits>
#include <cstddef>

using namespace std;


static vector<int> topologicalSort(
    const vector<vector<int>>& adj,
    vector<int> indegree)
{
    int n = adj.size();

    queue<int> q;
    vector<int> order;

    for (int i = 0; i < n; i++)
    {
        if (indegree[i] == 0)
        {
            q.push(i);
        }
    }

    while (!q.empty())
    {
        int current = q.front();
        q.pop();

        order.push_back(current);

        for (int neighbor : adj[current])
        {
            indegree[neighbor]--;

            if (indegree[neighbor] == 0)
            {
                q.push(neighbor);
            }
        }
    }

    return order;
}


static void displayResult(
    const vector<string>& tasks,
    const vector<int>& order)
{
    if (order.size() != tasks.size())
    {
        cout << "Cycle detected.\n";
        cout << "No valid execution order exists.\n";
        return;
    }

    cout << "Valid execution order:\n";

    for (std::size_t i = 0; i < order.size(); i++)
    {
        cout << tasks[order[i]];

        if (i < order.size() - 1)
        {
            cout << " -> ";
        }
    }

    cout << endl;
}


void runTaskScheduling()
{
    int n, m;

    cout << "Enter number of tasks and dependencies:\n";

    if (!(cin >> n >> m) || n <= 0 || m < 0)
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Invalid input.\n";
        return;
    }

    vector<string> tasks(n);
    unordered_map<string, int> taskIndex;

    cout << "Enter task names:\n";

    for (int i = 0; i < n; i++)
    {
        if (!(cin >> tasks[i]))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Invalid input.\n";
            return;
        }

        if (taskIndex.count(tasks[i]) > 0)
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Duplicate task name.\n";
            return;
        }

        taskIndex[tasks[i]] = i;
    }

    vector<vector<int>> adj(n);
    vector<int> indegree(n, 0);

    cout << "Enter dependencies:\n";

    for (int i = 0; i < m; i++)
    {
        string u, v;

        if (!(cin >> u >> v))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Invalid input.\n";
            return;
        }

        if (taskIndex.count(u) == 0 ||
            taskIndex.count(v) == 0)
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Invalid task name.\n";
            return;
        }

        int from = taskIndex[u];
        int to = taskIndex[v];

        adj[from].push_back(to);
        indegree[to]++;
    }

    vector<int> order = topologicalSort(adj, indegree);

    displayResult(tasks, order);
}