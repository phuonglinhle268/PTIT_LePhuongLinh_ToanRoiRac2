#include <iostream>
#include <queue>
#include <algorithm>

using namespace std;

int n;
int c[105][105];
int f[105][105];
int trace[105];

bool bfs() {
    for (int i = 1; i <= n; i++) {
        trace[i] = 0;
    }

    queue<int> q;
    q.push(1);
    trace[1] = -1;

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (int v = 1; v <= n; v++) {
            if (trace[v] == 0 && c[u][v] - f[u][v] > 0) {
                trace[v] = u;
                if (v == n) {
                    return true;
                }
                q.push(v);
            }
        }
    }

    return false;
}

int main() {
    cin >> n;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            int w;
            cin >> w;
            if (i != j && w > 0 && w < 10000) {
                c[i][j] = w;
            } else {
                c[i][j] = 0;
            }
            f[i][j] = 0;
        }
    }

    int max_flow = 0;

    while (bfs()) {
        int delta = 1000000000;
        for (int v = n; v != 1; v = trace[v]) {
            int u = trace[v];
            delta = min(delta, c[u][v] - f[u][v]);
        }

        for (int v = n; v != 1; v = trace[v]) {
            int u = trace[v];
            f[u][v] += delta;
            f[v][u] -= delta;
        }

        max_flow += delta;
    }

    cout << max_flow << "\n";

    if (max_flow > 0) {
        int m = 0;
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                if (c[i][j] > 0 && f[i][j] > 0) {
                    m++;
                }
            }
        }

        cout << m << "\n";

        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                if (c[i][j] > 0 && f[i][j] > 0) {
                    cout << i << " " << j << " " << f[i][j] << "\n";
                }
            }
        }
    }

    return 0;
}
