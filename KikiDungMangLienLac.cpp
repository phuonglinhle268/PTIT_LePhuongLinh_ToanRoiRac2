#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

int t, n, m, s;
int a[105][105];
bool visited[105];
vector<pair<int, int>> edges;

void dfs(int u) {
    visited[u] = true;
    for (int v = 1; v <= n; v++) {
        if (a[u][v] == 1 && !visited[v]) {
            edges.push_back({v, u});
            dfs(v);
        }
    }
}

void bfs(int start) {
    queue<int> q;
    visited[start] = true;
    q.push(start);

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v = 1; v <= n; v++) {
            if (a[u][v] == 1 && !visited[v]) {
                visited[v] = true;
                edges.push_back({v, u});
                q.push(v);
            }
        }
    }
}

int main() {
    cin >> t >> n >> m >> s;

    for (int i = 1; i <= m; i++) {
        int u, v;
        cin >> u >> v;
        a[u][v] = 1;
        a[v][u] = 1;
    }

    if (t == 1) {
        dfs(s);
    } else if (t == 2) {
        bfs(s);
    }

    if ((int)edges.size() < n - 1) {
        cout << 0 << "\n";
    } else {
        sort(edges.begin(), edges.end());
        cout << edges.size() << "\n";
        for (int i = 0; i < (int)edges.size(); i++) {
            cout << edges[i].first << " " << edges[i].second << "\n";
        }
    }

    return 0;
}
