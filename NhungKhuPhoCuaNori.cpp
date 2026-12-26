#include <iostream>
#include <algorithm>

using namespace std;

int n, m;
int a[105][105];
bool visited[105];
int tp[105][105];
int sz[105];

void dfs(int u, int k) {
    visited[u] = true;
    sz[k]++;
    tp[k][sz[k]] = u;

    for (int v = 1; v <= n; v++) {
        if (a[u][v] == 1 && !visited[v]) {
            dfs(v, k);
        }
    }
}

int main() {

    cin >> n >> m;
    for (int i = 1; i <= m; i++) {
        int u, v;
        cin >> u >> v;
        a[u][v] = 1;
        a[v][u] = 1; 
    }

    int lt = 0;
    for (int i = 1; i <= n; i++) {
        if (!visited[i]) {
            lt++;
            dfs(i, lt);
            sort(tp[lt] + 1, tp[lt] + sz[lt] + 1);
        }
    }

    cout << lt << "\n";
    for (int i = 1; i <= lt; i++) {
        for (int j = 1; j <= sz[i]; j++) {
            cout << tp[i][j] << " ";
        }
        cout << "\n";
    }

    return 0;
}
