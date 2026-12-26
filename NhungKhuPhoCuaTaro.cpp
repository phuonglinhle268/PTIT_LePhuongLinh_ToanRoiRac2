#include <iostream>
#include <queue>
#include <algorithm>

using namespace std;

int n;
int a[105][105];
bool visited[105];
int tp[105][105]; 
int sz[105];      

void bfs(int s, int k) {
    queue<int> q;
    q.push(s);
    visited[s] = true;

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        sz[k]++;
        tp[k][sz[k]] = u;

        for (int v = 1; v <= n; v++) {
            if (a[u][v] == 1 && !visited[v]) {
                visited[v] = true;
                q.push(v);
            }
        }
    }
}

int main() {

    cin >> n;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            cin >> a[i][j];
        }
    }

    int lt = 0;
    for (int i = 1; i <= n; i++) {
        if (!visited[i]) {
            lt++;
            bfs(i, lt);
            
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
