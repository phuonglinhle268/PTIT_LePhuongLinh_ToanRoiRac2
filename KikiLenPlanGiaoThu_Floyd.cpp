#include <iostream>

using namespace std;

const int INF = 1000000000;

int main() {
    int n;
    cin >> n;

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

    int best_u = -1, best_v = -1;
    int max_d = -1;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            if (i != j && d[i][j] < INF && d[i][j] > max_d) {
                max_d = d[i][j];
                best_u = i;
                best_v = j;
            }
        }
    }

    if (best_u == -1) {
        cout << 0 << "\n";
    } else {
        cout << best_u << " " << best_v << " " << max_d << "\n";
        int cur = best_u;
        while (cur != best_v) {
            cout << cur << " ";
            cur = nxt[cur][best_v];
        }
        cout << best_v << "\n";
    }

    return 0;
}
