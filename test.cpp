#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <algorithm>
using namespace std;

vector<vector<int>> campus(7);

pair<vector<int>, vector<int>> BFS(int start, int destination) {
    queue<vector<int>> q;
    vector<bool> visited(7, false);
    vector<int> traversal;

    q.push({start});

    while (!q.empty()) {
        vector<int> path = q.front();
        q.pop();

        int current = path.back();

        if (!visited[current]) {
            visited[current] = true;
            traversal.push_back(current);

            if (current == destination) {
                return {path, traversal};
            }

            for (int neighbor : campus[current]) {
                if (!visited[neighbor]) {
                    vector<int> newPath = path;
                    newPath.push_back(neighbor);
                    q.push(newPath);
                }
            }
        }
    }

    return {{}, traversal};
}

pair<vector<int>, vector<int>> DFS(int start, int destination) {
    stack<vector<int>> s;
    vector<bool> visited(7, false);
    vector<int> traversal;

    s.push({start});

    while (!s.empty()) {
        vector<int> path = s.top();
        s.pop();

        int current = path.back();

        if (!visited[current]) {
            visited[current] = true;
            traversal.push_back(current);

            if (current == destination) {
                return {path, traversal};
            }

            for (int i = campus[current].size() - 1; i >= 0; i--) {
                int neighbor = campus[current][i];

                if (!visited[neighbor]) {
                    vector<int> newPath = path;
                    newPath.push_back(neighbor);
                    s.push(newPath);
                }
            }
        }
    }

    return {{}, traversal};
}

void displayPath(vector<int> path) {
    for (int i = 0; i < path.size(); i++) {
        cout << path[i];

        if (i != path.size() - 1)
            cout << " -> ";
    }
    cout << endl;
}

int main() {
    campus[0] = {1, 2};
    campus[1] = {0, 3, 4};
    campus[2] = {0, 5};
    campus[3] = {1, 6};
    campus[4] = {1, 6};
    campus[5] = {2, 6};
    campus[6] = {3, 4, 5};

    int start, destination;

    cout << "Campus Buildings: 0 to 6" << endl;

    cout << "Enter source building: ";
    cin >> start;

    cout << "Enter destination building: ";
    cin >> destination;

    if (start < 0 || start >= 7 || destination < 0 || destination >= 7) {
        cout << "Invalid building number." << endl;
        return 0;
    }

    auto bfsResult = BFS(start, destination);
    auto dfsResult = DFS(start, destination);

    cout << "\n--- BFS Result ---" << endl;

    cout << "Traversal Sequence: ";
    displayPath(bfsResult.second);

    if (!bfsResult.first.empty()) {
        cout << "Evacuation Path: ";
        displayPath(bfsResult.first);
        cout << "Number of Edges: " << bfsResult.first.size() - 1 << endl;
    } else {
        cout << "No evacuation route found." << endl;
    }

    cout << "\n--- DFS Result ---" << endl;

    cout << "Traversal Sequence: ";
    displayPath(dfsResult.second);

    if (!dfsResult.first.empty()) {
        cout << "Evacuation Path: ";
        displayPath(dfsResult.first);
        cout << "Number of Edges: " << dfsResult.first.size() - 1 << endl;
    } else {
        cout << "No evacuation route found." << endl;
    }

    cout << "\n--- Path Comparison ---" << endl;

    if (bfsResult.first.empty() && dfsResult.first.empty()) {
        cout << "No evacuation route exists." << endl;
    } else if (dfsResult.first.empty() ||
               (!bfsResult.first.empty() &&
                bfsResult.first.size() < dfsResult.first.size())) {
        cout << "BFS finds the shorter path." << endl;
    } else if (bfsResult.first.empty() ||
               dfsResult.first.size() < bfsResult.first.size()) {
        cout << "DFS finds the shorter path." << endl;
    } else {
        cout << "Both algorithms find paths of equal length." << endl;
    }

    cout << "BFS always finds the shortest path in an unweighted graph." << endl;

    return 0;
}
