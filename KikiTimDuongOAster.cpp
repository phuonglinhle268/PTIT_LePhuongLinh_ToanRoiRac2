#include <iostream>

using namespace std;

int t, n, u, v;
int a[105][105];
bool visited[105];
int parent[105];

void DFS(int x) {
    visited[x] = true;
    for (int y = 1; y <= n; y++) {
        if (a[x][y] == 1 && !visited[y]) {
            parent[y] = x;
            DFS(y);
        }
    }
}

int main() {
    cin >> t >> n >> u >> v;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            cin >> a[i][j];
        }
    }

    if (t == 1) {
        int dem = 0;
        for (int k = 1; k <= n; k++) {
            if (a[u][k] == 1 && a[k][v] == 1) {
                dem++;
            }
        }
        cout << dem;
    } 
    else if (t == 2) {
        for (int i = 1; i <= n; i++) {
            visited[i] = false;
            parent[i] = 0;
        }

        DFS(u);

        if (!visited[v]) {
            cout << 0;
        } else {
            int path[105];
            int cnt = 0;
            int curr = v;
            while (curr != 0) {
                path[cnt++] = curr;
                curr = parent[curr];
            }
            for (int i = cnt - 1; i >= 0; i--) {
                cout << path[i] << " ";
            }
        }
    }

    return 0;
}

