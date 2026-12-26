
#include <iostream>
#include <vector>
#include <stack>
#include <algorithm>
using namespace std;

int t, n, u;
int a[105][105];
bool visited[105];

void dfs(int x) {
    visited[x] = true;

    for (int i = 1; i <= n; i++) {
        if (a[x][i] == 1 && !visited[i]) {
            dfs(i);
        }
    }
}

int check_euler() {
    int deg[105] = {0};
    int odd = 0;

    // Tinh bac cua cac dinh
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            deg[i] += a[i][j];
        }

        if (deg[i] % 2 != 0) {
            odd++;
        }
    }

    // Kiem tra tinh lien thong tren toan bo n dinh
    for (int i = 1; i <= n; i++) {
        visited[i] = false;
    }

    dfs(1);

    for (int i = 1; i <= n; i++) {
        if (!visited[i]) {
            return 0;
        }
    }

    if (odd == 0) return 1;
    if (odd == 2) return 2;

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
            if (a[x][i] == 1) {
                next_v = i;
                break;
            }
        }

        if (next_v != -1) {
            a[x][next_v] = 0;
            a[next_v][x] = 0;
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
        cin >> n;
    } else {
        cin >> n >> u;
    }

    // Doc ma tran ke
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            cin >> a[i][j];
        }
    }

    if (t == 1) {
        cout << check_euler();
    } else {
        find_euler_cycle(u);
    }

    return 0;
}
