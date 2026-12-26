#include <iostream>

using namespace std;

int main() {

    int t, n, m;
    cin >> t >> n >> m;

    int deg_vao[105] = {0};
    int deg_ra[105] = {0};
    int c[105][105];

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
        deg_ra[u]++;
        deg_vao[v]++;
        c[u][v] = w;
    }

    if (t == 1) {
        for (int i = 1; i <= n; i++) {
            cout << deg_vao[i] << " " << deg_ra[i] << "\n";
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
