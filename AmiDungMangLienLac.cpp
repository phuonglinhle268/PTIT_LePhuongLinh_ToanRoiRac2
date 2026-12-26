#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

int t, n, s;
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
    cin >> t >> n >> s;

    for (int i = 1; i <= n; i++) {
        int k;
        cin >> k;
        for (int j = 1; j <= k; j++) {
            int v;
            cin >> v;
            a[i][v] = 1;
            a[v][i] = 1;
        }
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
