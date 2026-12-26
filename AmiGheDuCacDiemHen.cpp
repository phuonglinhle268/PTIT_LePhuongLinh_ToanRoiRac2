#include <iostream>
#include <vector>

using namespace std;

int n, u;
int a[105][105];
bool visited[105];
int path[105];
vector<vector<int>> cycles;

void backtrack(int step) {
    int prev = path[step - 1];
    if (step == n) {
        if (a[prev][u] == 1) {
            vector<int> c;
            for (int i = 0; i < n; i++) {
                c.push_back(path[i]);
            }
            c.push_back(u);
            cycles.push_back(c);
        }
        return;
    }

    for (int v = 1; v <= n; v++) {
        if (a[prev][v] == 1 && !visited[v]) {
            visited[v] = true;
            path[step] = v;
            backtrack(step + 1);
            visited[v] = false;
        }
    }
}

int main() {
    cin >> n >> u;

    for (int i = 1; i <= n; i++) {
        int k;
        cin >> k;
        for (int j = 1; j <= k; j++) {
            int v;
            cin >> v;
            a[i][v] = 1;
        }
    }

    visited[u] = true;
    path[0] = u;
    backtrack(1);

    cout << cycles.size() << "\n";
    for (int i = 0; i < (int)cycles.size(); i++) {
        for (int j = 0; j < (int)cycles[i].size(); j++) {
            cout << cycles[i][j];
            if (j + 1 < (int)cycles[i].size()) {
                cout << " ";
            }
        }
        cout << "\n";
    }

    return 0;
}
