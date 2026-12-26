#include <iostream>
#include <queue>

using namespace std;

int n, u, v;
int a[105][105];
bool visited[105];

void bfs(int start) {
    queue<int> q;
    q.push(start);
    visited[start] = true;

    while (!q.empty()) {
        int x = q.front();
        q.pop();

        for (int y = 1; y <= n; y++) {
            if (a[x][y] == 1 && !visited[y]) {
                visited[y] = true;
                q.push(y);
            }
        }
    }
}

int main() {
    cin >> n >> u >> v;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            cin >> a[i][j];
        }
    }

    int res[105];
    int t = 0;

    for (int s = 1; s <= n; s++) {
        if (s == u || s == v) continue;

        for (int i = 1; i <= n; i++) {
            visited[i] = false;
        }
        visited[s] = true;

        bfs(u);

        if (!visited[v]) {
            t++;
            res[t] = s;
        }
    }

    cout << t << "\n";
    if (t > 0) {
        for (int i = 1; i <= t; i++) {
            cout << res[i] << " ";
        }
        cout << "\n";
    }

    return 0;
}
