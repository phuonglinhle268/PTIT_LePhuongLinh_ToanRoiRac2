#include <iostream>

using namespace std;

const int INF = 1000000000;

int main() {
    int n, m, k;
    cin >> n >> m >> k;

    int d[105][105], nxt[105][105];
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            d[i][j] = (i == j) ? 0 : INF;
            nxt[i][j] = 0;
        }
    }

    for (int i = 1; i <= m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        if (w < d[u][v]) {
            d[u][v] = w;
            nxt[u][v] = v;
            d[v][u] = w;
            nxt[v][u] = u;
        }
    }

    for (int mid = 1; mid <= n; mid++) {
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                if (d[i][mid] < INF && d[mid][j] < INF && d[i][mid] + d[mid][j] < d[i][j]) {
                    d[i][j] = d[i][mid] + d[mid][j];
                    nxt[i][j] = nxt[i][mid];
                }
            }
        }
    }

    for (int q = 1; q <= k; q++) {
        int u, v;
        cin >> u >> v;
        if (d[u][v] == INF) {
            cout << 0 << "\n";
        } else {
            cout << d[u][v] << "\n";
            int cur = u;
            while (cur != v) {
                cout << cur << " ";
                cur = nxt[cur][v];
            }
            cout << v << "\n";
        }
    }

    return 0;
}
