#include <iostream>

using namespace std;

//d�ng Dijkstra

const int INF = 1000000000;

int main() {
    int n, s;
    cin >> n >> s;

    int c[105][105];
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            cin >> c[i][j];
        }
    }

    int d[105], trace[105];
    bool used[105];
    for (int i = 1; i <= n; i++) {
        d[i] = INF;
        trace[i] = 0;
        used[i] = false;
    }

    d[s] = 0;

    for (int step = 1; step <= n; step++) {
        int u = -1;
        int min_d = INF;
        for (int i = 1; i <= n; i++) {
            if (!used[i] && d[i] < min_d) {
                min_d = d[i];
                u = i;
            }
        }

        if (u == -1) break;
        used[u] = true;

        for (int v = 1; v <= n; v++) {
            if (!used[v] && c[u][v] > 0 && c[u][v] < 10000) {
                if (d[u] + c[u][v] < d[v]) {
                    d[v] = d[u] + c[u][v];
                    trace[v] = u;
                }
            }
        }
    }

    int t = -1;
    int max_d = -1;
    for (int i = 1; i <= n; i++) {
        if (i != s && d[i] < INF && d[i] > max_d) {
            max_d = d[i];
            t = i;
        }
    }

    if (t == -1) {
        cout << 0 << "\n";
    } else {
        cout << t << " " << max_d << "\n";
        int path[105], len = 0;
        for (int v = t; v != 0; v = trace[v]) {
            path[++len] = v;
        }
        for (int i = len; i >= 1; i--) {
            cout << path[i] << " ";
        }
        cout << "\n";
    }

    return 0;
}



// #include <iostream>
// #include <cstdio>

// using namespace std;

// const int INF = 1000000000;

// int main() {
//     FILE* f = fopen("DN.INP", "r");
//     if (f != nullptr) {
//         fclose(f);
//         freopen("DN.INP", "r", stdin);
//         freopen("DN.OUT", "w", stdout);
//     }

//     ios::sync_with_stdio(false);
//     cin.tie(nullptr);

//     int n, s;
//     cin >> n >> s;

//     int c[105][105];
//     for (int i = 1; i <= n; i++) {
//         for (int j = 1; j <= n; j++) {
//             cin >> c[i][j];
//         }
//     }

//     int d[105], trace[105];
//     bool used[105];
//     for (int i = 1; i <= n; i++) {
//         d[i] = INF;
//         trace[i] = 0;
//         used[i] = false;
//     }

//     d[s] = 0;

//     for (int step = 1; step <= n; step++) {
//         int u = -1;
//         int min_d = INF;
//         for (int i = 1; i <= n; i++) {
//             if (!used[i] && d[i] < min_d) {
//                 min_d = d[i];
//                 u = i;
//             }
//         }

//         if (u == -1) break;
//         used[u] = true;

//         for (int v = 1; v <= n; v++) {
//             if (!used[v] && c[u][v] > 0 && c[u][v] < 10000) {
//                 if (d[u] + c[u][v] < d[v]) {
//                     d[v] = d[u] + c[u][v];
//                     trace[v] = u;
//                 }
//             }
//         }
//     }

//     int t = -1;
//     int max_d = -1;
//     for (int i = 1; i <= n; i++) {
//         if (i != s && d[i] < INF && d[i] > max_d) {
//             max_d = d[i];
//             t = i;
//         }
//     }

//     if (t == -1) {
//         cout << 0 << "\n";
//     } else {
//         cout << t << " " << max_d << "\n";
//         int path[105], len = 0;
//         for (int v = t; v != 0; v = trace[v]) {
//             path[++len] = v;
//         }
//         for (int i = len; i >= 1; i--) {
//             if (i < len) cout << " ";
//             cout << path[i];
//         }
//         cout << "\n";
//     }

//     return 0;
// }