#include <iostream>
#include <vector>
#include <iomanip>
#include <climits>
using namespace std;

const int INF = INT_MAX;

// Global variables
int n;
vector<vector<int>> cost;
vector<bool> visited;
vector<int> currentPath, bestPath;
int bestCost = INF;

// Find the minimum outgoing edge from a city
int firstMin(int i) {
    int minVal = INF;

    for (int j = 0; j < n; j++) {
        if (i != j && cost[i][j] < minVal)
            minVal = cost[i][j];
    }

    return minVal;
}

// Find the second minimum outgoing edge from a city
int secondMin(int i) {
    int first = INF, second = INF;

    for (int j = 0; j < n; j++) {
        if (i == j)
            continue;

        if (cost[i][j] <= first) {
            second = first;
            first = cost[i][j];
        }
        else if (cost[i][j] < second) {
            second = cost[i][j];
        }
    }

    return second;
}

// Branch and Bound function
void TSPRec(int currentCost, int bound, int level) {

    // All cities have been visited
    if (level == n) {

        // Return to starting city
        if (cost[currentPath[level - 1]][currentPath[0]] != INF) {

            int totalCost =
                currentCost +
                cost[currentPath[level - 1]][currentPath[0]];

            if (totalCost < bestCost) {
                bestCost = totalCost;
                bestPath = currentPath;
                bestPath.push_back(currentPath[0]);
            }
        }

        return;
    }

    // Try every unvisited city
    for (int next = 0; next < n; next++) {

        if (!visited[next] &&
            cost[currentPath[level - 1]][next] != INF) {

            int previousCity = currentPath[level - 1];

            int newCost =
                currentCost +
                cost[previousCity][next];

            int newBound = bound;

            // Calculate new bound
            if (level == 1) {
                newBound -=
                    (firstMin(previousCity) + firstMin(next)) / 2;
            }
            else {
                newBound -=
                    (secondMin(previousCity) + firstMin(next)) / 2;
            }

            // Branch and Bound pruning
            if (newCost + newBound < bestCost) {

                currentPath[level] = next;
                visited[next] = true;

                TSPRec(newCost, newBound, level + 1);

                // Backtracking
                visited[next] = false;
            }
        }
    }
}

// Start Branch and Bound
void solveTSP() {

    int bound = 0;

    // Initial lower bound
    for (int i = 0; i < n; i++) {
        bound += firstMin(i) + secondMin(i);
    }

    bound = (bound + 1) / 2;

    visited[0] = true;
    currentPath[0] = 0;

    TSPRec(0, bound, 1);
}

int main() {

    cout << "Enter number of cities: ";
    cin >> n;

    cost.resize(n, vector<int>(n));
    visited.resize(n, false);
    currentPath.resize(n);

    cout << "\nEnter the cost matrix:\n";
    cout << "(Enter -1 for no direct path)\n\n";

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {

            int x;
            cin >> x;

            if (i == j || x == -1)
                cost[i][j] = INF;
            else
                cost[i][j] = x;
        }
    }

    solveTSP();

    cout << "\nOptimal Tour: ";

    for (int city : bestPath) {
        cout << char('A' + city);

        if (city != bestPath.back())
            cout << " -> ";
    }

    cout << "\nMinimum Cost: " << bestCost << endl;

    // Path verification
    cout << "\nPath Verification:\n";

    for (int i = 0; i < n; i++) {

        int u = bestPath[i];
        int v = bestPath[i + 1];

        cout << "  "
             << char('A' + u)
             << " -> "
             << char('A' + v)
             << ": cost = "
             << cost[u][v]
             << endl;
    }

    return 0;
}