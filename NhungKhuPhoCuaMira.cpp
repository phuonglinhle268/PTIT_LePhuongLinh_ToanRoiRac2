#include <iostream>
#include <algorithm>

using namespace std;

int n;
int a[105][105];
bool visited[105];

int lt = 0;
int tp[105][105]; 
int sz[105];      

void DFS(int u) {
    visited[u] = true;
   
    tp[lt][sz[lt]++] = u;

    for (int v = 1; v <= n; v++) {
        if (a[u][v] == 1 && !visited[v]) {
            DFS(v);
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

    for (int i = 1; i <= n; i++) {
        visited[i] = false;
    }

    for (int i = 1; i <= n; i++) {
        if (!visited[i]) {
            lt++;
            sz[lt] = 0;
            DFS(i);
            sort(tp[lt], tp[lt] + sz[lt]);
        }
    }

    cout << lt << "\n";

    for (int i = 1; i <= lt; i++) {
        for (int j = 0; j < sz[i]; j++) {
            cout << tp[i][j];
            if (j < sz[i] - 1) cout << " ";
        }
        cout << "\n";
    }

    return 0;
}
