#include <iostream>

using namespace std;

const int INF = 1000000000;

int main() {
    int n, k;
    cin >> n >> k;

    int d[105][105], nxt[105][105];
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            int w;
            cin >> w;
            if (i == j) {
                d[i][j] = 0;
                nxt[i][j] = 0;
            } else if (w > 0 && w < 10000) {
                d[i][j] = w;
                nxt[i][j] = j;
            } else {
                d[i][j] = INF;
                nxt[i][j] = 0;
            }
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
