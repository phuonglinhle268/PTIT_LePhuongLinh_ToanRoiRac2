#include <iostream>
#include <algorithm>
#include <cstdio>
using namespace std;

const int INF = 1000000000;
const int NO_EDGE = 10000;

int n, m, u;
int c[105][105];

bool visited[105];
int path[105], best_path[105];

int min_cost = INF;

// Tinh can duoi cho cac canh con lai
int lower_bound(int current) {
    int sum = 0;

    for (int i = 1; i <= n; i++) {
        if (i == current || !visited[i]) {
            int mn = INF;

            for (int j = 1; j <= n; j++) {
                if ((j == u || !visited[j]) && i != j) {
                    mn = min(mn, c[i][j]);
                }
            }

            if (mn >= NO_EDGE) {
                return INF;
            }

            sum += mn;
        }
    }

    return sum;
}

void backtrack(int k, int current_cost) {
    int current = path[k - 1];

    // Da tham het n dinh
    if (k == n) {
        if (c[current][u] < NO_EDGE) {
            int total = current_cost + c[current][u];

            if (total < min_cost) {
                min_cost = total;

                for (int i = 0; i < n; i++) {
                    best_path[i] = path[i];
                }
            }
        }

        return;
    }

    // Cat nhanh
    int bound = lower_bound(current);

    if (bound >= INF || current_cost + bound >= min_cost) {
        return;
    }

    // Duyet dinh theo thu tu tang dan
    for (int v = 1; v <= n; v++) {
        if (!visited[v] && c[current][v] < NO_EDGE) {
            visited[v] = true;
            path[k] = v;

            backtrack(k + 1, current_cost + c[current][v]);

            visited[v] = false;
        }
    }
}

int main() {
    // Neu co file CT.INP thi doc/ghi file, neu khong thi dung ban phim/man hinh
    FILE* f = fopen("CT.INP", "r");
    if (f != nullptr) {
        fclose(f);
        freopen("CT.INP", "r", stdin);
        freopen("CT.OUT", "w", stdout);
    }

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m >> u;

    // Khoi tao ma tran: chua co canh nao
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            c[i][j] = (i == j) ? 0 : NO_EDGE;
        }
    }

    // Doc danh sach canh (vo huong)
    for (int i = 0; i < m; i++) {
        int a, b, w;
        cin >> a >> b >> w;

        c[a][b] = min(c[a][b], w);
        c[b][a] = min(c[b][a], w);
    }

    // Truong hop chi co 1 dinh
    if (n == 1) {
        cout << 0 << '\n';
        return 0;
    }

    visited[u] = true;
    path[0] = u;

    backtrack(1, 0);

    if (min_cost == INF) {
        cout << 0 << '\n';
    } else {
        cout << min_cost << '\n';

        for (int i = 0; i < n; i++) {
            if (i > 0) cout << ' ';
            cout << best_path[i];
        }

        cout << '\n';
    }

    return 0;
}