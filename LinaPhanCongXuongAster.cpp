#include <iostream>
#include <queue>
#include <algorithm>

using namespace std;

int n, s, t;
int c[210][210];
int f[210][210];
int trace[210];

bool bfs() {
    for (int i = 1; i <= t; i++) {
        trace[i] = 0;
    }

    queue<int> q;
    q.push(s);
    trace[s] = -1;

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (int v = 1; v <= t; v++) {
            if (trace[v] == 0 && c[u][v] - f[u][v] > 0) {
                trace[v] = u;
                if (v == t) {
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

    s = 2 * n + 1;
    t = 2 * n + 2;

    for (int i = 1; i <= t; i++) {
        for (int j = 1; j <= t; j++) {
            c[i][j] = 0;
            f[i][j] = 0;
        }
    }

    for (int i = 1; i <= n; i++) {
        c[s][i] = 1;
        c[n + i][t] = 1;
    }

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            int val;
            cin >> val;
            if (val == 1) {
                c[i][n + j] = 1;
            }
        }
    }

    int max_flow = 0;

    while (bfs()) {
        int delta = 1000000000;
        for (int v = t; v != s; v = trace[v]) {
            int u = trace[v];
            delta = min(delta, c[u][v] - f[u][v]);
        }

        for (int v = t; v != s; v = trace[v]) {
            int u = trace[v];
            f[u][v] += delta;
            f[v][u] -= delta;
        }

        max_flow += delta;
    }

    cout << max_flow << "\n";

    if (max_flow > 0) {
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                if (c[i][n + j] > 0 && f[i][n + j] > 0) {
                    cout << i << " " << j << "\n";
                }
            }
        }
    }

    return 0;
}
