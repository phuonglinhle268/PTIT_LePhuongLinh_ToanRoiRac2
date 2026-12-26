#include <iostream>
#include <algorithm>
#include <cstdio>

using namespace std;

const int INF = 1000000000;

int n, u;
int c[105][105];

bool visited[105];
int path[105], best_path[105];

int min_cost = INF;

// Tính cận dưới cho các cạnh còn lại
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

            if (mn >= 10000) {
                return INF;
            }

            sum += mn;
        }
    }

    return sum;
}

void backtrack(int k, int current_cost) {
    int current = path[k - 1];

    // Đã thăm hết n đỉnh
    if (k == n) {
        if (c[current][u] < 10000) {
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

    // Cắt nhánh
    int bound = lower_bound(current);
    if (bound >= INF || current_cost + bound >= min_cost) {
        return;
    }

    // Duyệt các đỉnh kề chưa thăm theo thứ tự tăng dần
    for (int v = 1; v <= n; v++) {
        if (!visited[v] && c[current][v] < 10000) {
            visited[v] = true;
            path[k] = v;

            backtrack(k + 1, current_cost + c[current][v]);

            visited[v] = false;
        }
    }
}

int main() {
    // Nếu có file CT.INP thì đọc/ghi file, nếu không thì dùng stdin/stdout
    FILE* f = fopen("CT.INP", "r");
    if (f != nullptr) {
        fclose(f);
        freopen("CT.INP", "r", stdin);
        freopen("CT.OUT", "w", stdout);
    }

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> u;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            cin >> c[i][j];
        }
    }

    // Trường hợp chỉ có 1 đỉnh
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