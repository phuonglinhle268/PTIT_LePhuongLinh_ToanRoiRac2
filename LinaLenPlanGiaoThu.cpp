#include <iostream>

using namespace std;

const int INF = 1000000000;

int main() {
    int n, m, s, t;
    cin >> n >> m >> s >> t;

    int c[105][105];
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            c[i][j] = (i == j) ? 0 : 10000;
        }
    }

    for (int i = 1; i <= m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        if (w < c[u][v]) {
            c[u][v] = w;
            c[v][u] = w;
        }
    }

    int d[105], trace[105];
    bool used[105];
    for (int i = 1; i <= n; i++) {
        d[i] = INF;
        trace[i] = 0;
        used[i] = false;
    }

    d[s] = 0;

    for (int step = 1; step <= n; step++) {
        int u = -1;
        int min_d = INF;
        for (int i = 1; i <= n; i++) {
            if (!used[i] && d[i] < min_d) {
                min_d = d[i];
                u = i;
            }
        }

        if (u == -1) break;
        used[u] = true;

        for (int v = 1; v <= n; v++) {
            if (!used[v] && c[u][v] > 0 && c[u][v] < 10000) {
                if (d[u] + c[u][v] < d[v]) {
                    d[v] = d[u] + c[u][v];
                    trace[v] = u;
                }
            }
        }
    }

    if (d[t] == INF) {
        cout << 0 << "\n";
    } else {
        cout << d[t] << "\n";
        int path[105], len = 0;
        for (int v = t; v != 0; v = trace[v]) {
            path[++len] = v;
        }
        for (int i = len; i >= 1; i--) {
            cout << path[i] << " ";
        }
        cout << "\n";
    }

    return 0;
}
