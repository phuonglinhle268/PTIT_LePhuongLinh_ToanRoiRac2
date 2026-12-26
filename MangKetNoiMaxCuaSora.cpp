
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int n, s;
int a[105][105];
bool in_mst[105];
int max_w[105];
int parent[105];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> s;

    // Đọc ma trận trọng số
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            cin >> a[i][j];
        }

        max_w[i] = -1;
        parent[i] = -1;
        in_mst[i] = false;
    }

    max_w[s] = 0;

    long long total_weight = 0;
    int count = 0;

    vector<pair<int, int>> edges;

    // Prim tìm cây khung lớn nhất
    for (int step = 1; step <= n; step++) {
        int u = -1;

        // Chọn đỉnh có cạnh nối lớn nhất
        for (int i = 1; i <= n; i++) {
            if (in_mst[i] || max_w[i] == -1) {
                continue;
            }

            if (u == -1 || max_w[i] > max_w[u] ||
                (max_w[i] == max_w[u] &&
                 make_pair(i, parent[i]) <
                 make_pair(u, parent[u]))) {
                u = i;
            }
        }

        // Không còn đỉnh có thể nối vào cây
        if (u == -1) break;

        in_mst[u] = true;
        count++;

        if (u != s) {
            total_weight += max_w[u];
            edges.push_back({u, parent[u]});
        }

        // Cập nhật trọng số lớn nhất
        for (int v = 1; v <= n; v++) {
            if (!in_mst[v] && a[u][v] != 10000) {
                if (a[u][v] > max_w[v] ||
                    (a[u][v] == max_w[v] &&
                     (parent[v] == -1 || u < parent[v]))) {
                    max_w[v] = a[u][v];
                    parent[v] = u;
                }
            }
        }
    }

    // Kiểm tra đồ thị liên thông
    if (count < n) {
        cout << 0 << "\n";
    } else {
        // Sắp xếp cạnh theo thứ tự từ điển
        sort(edges.begin(), edges.end());

        cout << total_weight << "\n";

        for (int i = 0; i < (int)edges.size(); i++) {
            cout << edges[i].first << " "
                 << edges[i].second << "\n";
        }
    }

    return 0;
}
