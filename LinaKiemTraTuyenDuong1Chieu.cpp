#include <iostream>

using namespace std;

int n;
int a[105][105];
bool visited[105];

void dfs(int u) {
    visited[u] = true;
    for (int v = 1; v <= n; v++) {
        if (a[u][v] == 1 && !visited[v]) {
            dfs(v);
        }
    }
}

void dfs_vo_huong(int u) {
    visited[u] = true;
    for (int v = 1; v <= n; v++) {
        if ((a[u][v] == 1 || a[v][u] == 1) && !visited[v]) {
            dfs_vo_huong(v);
        }
    }
}

int dem_dinh_da_tham() {
    int dem = 0;
    for (int i = 1; i <= n; i++) {
        if (visited[i]) dem++;
    }
    return dem;
}

void reset_visited() {
    for (int i = 1; i <= n; i++) {
        visited[i] = false;
    }
}

int main() {

    cin >> n;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            cin >> a[i][j];
        }
    }

    bool manh = true;
    for (int i = 1; i <= n; i++) {
        reset_visited();
        dfs(i);
        if (dem_dinh_da_tham() < n) {
            manh = false;
            break;
        }
    }

    if (manh) {
        cout << 1 << "\n";
        return 0;
    }

    reset_visited();
    dfs_vo_huong(1);
    if (dem_dinh_da_tham() == n) {
        cout << 2 << "\n";
    } else {
        cout << 0 << "\n";
    }

    return 0;
}
