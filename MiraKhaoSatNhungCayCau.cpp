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

int dem_lt() {
    for (int i = 1; i <= n; i++) {
        visited[i] = false;
    }
    int lt = 0;
    for (int i = 1; i <= n; i++) {
        if (!visited[i]) {
            lt++;
            dfs(i);
        }
    }
    return lt;
}

int main() {
    cin >> n;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            cin >> a[i][j];
        }
    }

    int lt_goc = dem_lt();
    int u_cau[10005], v_cau[10005];
    int c = 0;

    for (int i = 1; i <= n; i++) {
        for (int j = i + 1; j <= n; j++) {
            if (a[i][j] == 1) {
                a[i][j] = 0;
                a[j][i] = 0;

                if (dem_lt() > lt_goc) {
                    c++;
                    u_cau[c] = i;
                    v_cau[c] = j;
                }

                a[i][j] = 1;
                a[j][i] = 1;
            }
        }
    }

    cout << c << "\n";
    for (int i = 1; i <= c; i++) {
        cout << u_cau[i] << " " << v_cau[i] << "\n";
    }

    return 0;
}
