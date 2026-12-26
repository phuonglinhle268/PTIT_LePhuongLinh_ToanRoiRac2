#include <iostream>

using namespace std;

int main() {
    int t, n, m;
    cin >> t >> n >> m;

    int c[105][105];
    int bac[105] = {0};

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
        int u, v, w;
        cin >> u >> v >> w;

        c[u][v] = w;
        c[v][u] = w;

        bac[u]++;
        bac[v]++;
    }

    if (t == 1) {
        for (int i = 1; i <= n; i++) {
            cout << bac[i] << " ";
        }
    } 
    else if (t == 2) {
        cout << n << "\n";

        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                cout << c[i][j] << " ";
            }
            cout << "\n";
        }
    }

    return 0;
}
