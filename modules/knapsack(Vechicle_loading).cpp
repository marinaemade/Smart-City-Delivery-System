// Vehicle Loading (0/1 Knapsack using Dynamic Programming)
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include "../include/knapsack(Vechicle_loading).h"
using namespace std;

void Vechicle_Loading_knapsackModule() {
    int n, W;   // n = number of orders, W = truck capacity

    cout << "Enter number of orders: ";
    cin >> n;
    cout << "Enter truck capacity: ";
    cin >> W;
    if (cin.fail() || n < 0 || W < 0) {
        cout << "Invalid input.\n";
        return;
    }

    vector<string> id(n + 1);          // order IDs (1-indexed)
    vector<int> wt(n + 1), pr(n + 1);  // weights and profits

    for (int i = 1; i <= n; i++) {
        cout << "\nOrder " << i << ":\n";
        cout << "ID: ";
        cin >> id[i];
        cout << "Weight: ";
        cin >> wt[i];
        cout << "Profit: ";
        cin >> pr[i];
        if (wt[i] <= 0 || pr[i] < 0) {
            cout << "Invalid order: weight must be positive, profit non-negative.\n";
            return;
        }
    }

    // dp[i][w] = best profit using the first i orders with capacity w
    vector<vector<int>> dp(n + 1, vector<int>(W + 1, 0));

    for (int i = 1; i <= n; i++) {
        for (int w = 0; w <= W; w++) {
            dp[i][w] = dp[i - 1][w];                    // skip order i
            if (wt[i] <= w)                             // take order i if it fits
                dp[i][w] = max(dp[i][w], dp[i - 1][w - wt[i]] + pr[i]);
        }
    }

    // Backtrack to find the selected orders
    vector<string> chosen;
    int w = W, totalWeight = 0;
    for (int i = n; i >= 1; i--) {
        if (dp[i][w] != dp[i - 1][w]) {                 // order i was taken
            chosen.push_back(id[i]);
            w -= wt[i];
            totalWeight += wt[i];
        }
    }
    reverse(chosen.begin(), chosen.end());

    cout << "\nSelected orders:";
    if (chosen.empty()) cout << " None";
    for (const string& s : chosen) cout << " " << s;
    cout << "\nTotal weight: " << totalWeight;
    cout << "\nMaximum profit: " << dp[n][W] << "\n";
}

int main() {
    Vechicle_Loading_knapsackModule();
    return 0;
}
