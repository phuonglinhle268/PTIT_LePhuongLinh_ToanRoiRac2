#include <iostream>
#include <queue>

using namespace std;

int n;
int a[105][105];
bool visited[105];

void bfs(int s) {
    queue<int> q;
    q.push(s);
    visited[s] = true;

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (int v = 1; v <= n; v++) {
            if (a[u][v] == 1 && !visited[v]) {
                visited[v] = true;
                q.push(v);
            }
        }
    }
}

int dem_lt(int bo_qua) {
    for (int i = 1; i <= n; i++) {
        visited[i] = false;
    }
    if (bo_qua != 0) {
        visited[bo_qua] = true;
    }
    int lt = 0;
    for (int i = 1; i <= n; i++) {
        if (!visited[i]) {
            lt++;
            bfs(i);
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

    int lt_goc = dem_lt(0);
    int tru[105];
    int t = 0;

    for (int i = 1; i <= n; i++) {
        if (dem_lt(i) > lt_goc) {
            t++;
            tru[t] = i;
        }
    }

    cout << t << "\n";
    if (t > 0) {
        for (int i = 1; i <= t; i++) {
            cout << tru[i] << " ";
        }
        cout << "\n";
    }

    return 0;
}
