#include <iostream>
#include <vector>

using namespace std;

const int INF = 1000000000;

int n, m, u;
int c[105][105];
bool visited[105];
int path[105];
int best_path[105];
int min_cost = INF;
int c_min = INF;

void branch_and_bound(int step, int current_cost) {
    if (current_cost + (n - step + 1) * c_min >= min_cost) {
        return;
    }

    int prev = path[step - 1];
    if (step == n) {
        if (c[prev][u] < 10000) {
            int total = current_cost + c[prev][u];
            if (total < min_cost) {
                min_cost = total;
                for (int i = 0; i < n; i++) {
                    best_path[i] = path[i];
                }
            }
        }
        return;
    }

    for (int v = 1; v <= n; v++) {
        if (c[prev][v] < 10000 && !visited[v]) {
            visited[v] = true;
            path[step] = v;
            branch_and_bound(step + 1, current_cost + c[prev][v]);
            visited[v] = false;
        }
    }
}

int main() {
    cin >> n >> m >> u;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            if (i == j) {
                c[i][j] = 0;
            } else {
                c[i][j] = 10000;
            }
        }
    }

    for (int i = 1; i <= m; i++) {
        int x, y, w;
        cin >> x >> y >> w;
        if (w < c[x][y]) {
            c[x][y] = w;
            c[y][x] = w;
        }
        if (x != y && w < c_min) {
            c_min = w;
        }
    }

    if (c_min == INF) {
        cout << 0 << "\n";
        return 0;
    }

    visited[u] = true;
    path[0] = u;
    branch_and_bound(1, 0);

    if (min_cost == INF) {
        cout << 0 << "\n";
    } else {
        cout << min_cost << "\n";
        for (int i = 0; i < n; i++) {
            cout << best_path[i];
            if (i + 1 < n) {
                cout << " ";
            }
        }
        cout << "\n";
    }

    return 0;
}
