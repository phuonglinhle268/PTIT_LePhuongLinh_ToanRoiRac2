#include <iostream>

using namespace std;

int t, n;
int a[105][105];
int b[105][105];
bool visited[105];
int num[105], low[105];
int timer = 0;
bool co_cau = false;

void dfs_cau(int u, int p) {
    timer++;
    num[u] = low[u] = timer;
    for (int v = 1; v <= n; v++) {
        if (a[u][v] == 1) {
            if (v == p) continue;
            if (num[v] == 0) {
                dfs_cau(v, u);
                low[u] = min(low[u], low[v]);
                if (low[v] > num[u]) {
                    co_cau = true;
                }
            } else {
                low[u] = min(low[u], num[v]);
            }
        }
    }
}

void dfs_dinh_chieu(int u, int p) {
    visited[u] = true;
    for (int v = 1; v <= n; v++) {
        if (a[u][v] == 1) {
            if (v == p) continue;
            if (!visited[v]) {
                b[u][v] = 1;
                a[u][v] = a[v][u] = 0;
                dfs_dinh_chieu(v, u);
            } else {
                b[u][v] = 1;
                a[u][v] = a[v][u] = 0;
            }
        }
    }
}

int main() {
    cin >> t >> n;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            cin >> a[i][j];
            b[i][j] = 0;
        }
    }

    if (t == 1) {
        dfs_cau(1, 0);
        if (co_cau) {
            cout << 0 << "\n";
        } else {
            cout << 1 << "\n";
        }
    } else if (t == 2) {
        dfs_dinh_chieu(1, 0);
        cout << n << "\n";
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                cout << b[i][j] << " ";
            }
            cout << "\n";
        }
    }

    return 0;
}
