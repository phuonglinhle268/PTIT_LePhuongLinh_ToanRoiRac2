#include <iostream>
#include <vector>
#include <stack>
#include <algorithm>
using namespace std;

int t, n, m, u;
int a[105][105];
bool visited[105];

void dfs(int x) {
    visited[x] = true;

    for (int i = 1; i <= n; i++) {
        // Xét liên thông yếu (coi cung như cạnh vô hướng khi kiểm tra liên thông)
        if ((a[x][i] > 0 || a[i][x] > 0) && !visited[i]) {
            dfs(i);
        }
    }
}

int check_euler() {
    int deg_in[105] = {0};
    int deg_out[105] = {0};

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            deg_out[i] += a[i][j];
            deg_in[j] += a[i][j];
        }
    }

    // Kiểm tra liên thông yếu trên toàn bộ n đỉnh
    for (int i = 1; i <= n; i++) {
        visited[i] = false;
    }

    dfs(1);

    for (int i = 1; i <= n; i++) {
        if (!visited[i]) {
            return 0;
        }
    }

    int equal_deg = 0;
    int out_more = 0;
    int in_more = 0;

    for (int i = 1; i <= n; i++) {
        if (deg_out[i] == deg_in[i]) {
            equal_deg++;
        } else if (deg_out[i] - deg_in[i] == 1) {
            out_more++;
        } else if (deg_in[i] - deg_out[i] == 1) {
            in_more++;
        } else {
            return 0;
        }
    }

    if (equal_deg == n) return 1;
    if (out_more == 1 && in_more == 1 && equal_deg == n - 2) return 2;

    return 0;
}

void find_euler_cycle(int start) {
    stack<int> st;
    vector<int> cycle;

    st.push(start);

    while (!st.empty()) {
        int x = st.top();
        int next_v = -1;

        for (int i = 1; i <= n; i++) {
            if (a[x][i] > 0) {
                next_v = i;
                break;
            }
        }

        if (next_v != -1) {
            // Đồ thị có hướng: chỉ xóa cung đi từ x đến next_v
            a[x][next_v]--;
            st.push(next_v);
        } else {
            cycle.push_back(x);
            st.pop();
        }
    }

    reverse(cycle.begin(), cycle.end());

    for (int i = 0; i < (int)cycle.size(); i++) {
        if (i > 0) cout << " ";
        cout << cycle[i];
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> t;

    if (t == 1) {
        cin >> n >> m;
    } else {
        cin >> n >> m >> u;
    }

    for (int i = 0; i < m; i++) {
        int x, y;
        cin >> x >> y;

        // Đồ thị có hướng: chỉ tăng cung từ x đến y
        a[x][y]++;
    }

    if (t == 1) {
        cout << check_euler();
    } else {
        find_euler_cycle(u);
    }

    return 0;
}