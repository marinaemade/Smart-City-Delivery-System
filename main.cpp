#include <iostream>

using namespace std;

int main() {
    int choice;

    do {
        cout << "\n===== Smart City Delivery System =====\n";
        cout << "1. Dijkstra\n";
        cout << "2. Floyd-Warshall\n";
        cout << "3. Minimum Spanning Tree\n";
        cout << "4. Task Scheduling\n";
        cout << "5. 0/1 Knapsack\n";
        cout << "0. Exit\n";
        cout << "Choose an option: ";

        cin >> choice;

        switch (choice) {
            case 1:
                // Call Dijkst
                break;
            case 2:
                runfloydwarshallModule();
                break;
            case 3:
                 minSpanTree();
                break;
            case 4:
                // Call Task Scheduling
                break;
            case 5:
                // Call Knapsack
                break;
            case 0:
                cout << "Exiting...\n";
                break;
            default:
                cout << "Invalid choice.\n";
        }

    } while (choice != 0);

    return 0;
}
