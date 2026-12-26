#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int INF = 10000;

int n, s;
int c[105][105];
bool in_mst[105];
int min_w[105];
int parent[105];

int main() {
    cin >> n >> s;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            cin >> c[i][j];
        }
        min_w[i] = INF;
        parent[i] = -1;
        in_mst[i] = false;
    }

    min_w[s] = 0;
    long long total_weight = 0;
    int count = 0;
    vector<pair<int, int>> edges;

    for (int step = 1; step <= n; step++) {
        int u = -1;
        int best = INF;
        for (int i = 1; i <= n; i++) {
            if (!in_mst[i] && min_w[i] < best) {
                best = min_w[i];
                u = i;
            }
        }

        if (u == -1) {
            break;
        }

        in_mst[u] = true;
        count++;
        if (u != s) {
            total_weight += best;
            edges.push_back({u, parent[u]});
        }

        for (int v = 1; v <= n; v++) {
            if (!in_mst[v] && c[u][v] > 0 && c[u][v] < min_w[v]) {
                min_w[v] = c[u][v];
                parent[v] = u;
            }
        }
    }

    if (count < n) {
        cout << 0 << "\n";
    } else {
        sort(edges.begin(), edges.end());
        cout << total_weight << "\n";
        for (int i = 0; i < (int)edges.size(); i++) {
            cout << edges[i].first << " " << edges[i].second << "\n";
        }
    }

    return 0;
}
