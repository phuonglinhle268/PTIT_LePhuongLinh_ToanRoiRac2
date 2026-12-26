#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int n;
int a[105][105];
int parent[105];

struct Edge {
    int u, v, w;
};

int find_root(int u) {
    while (parent[u] != u) {
        parent[u] = parent[parent[u]];
        u = parent[u];
    }
    return u;
}

bool cmp(Edge x, Edge y) {
    if (x.w != y.w) {
        return x.w > y.w;
    }
    return make_pair(x.u, x.v) < make_pair(y.u, y.v);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;

    for (int i = 1; i <= n; i++) {
        parent[i] = i;
        for (int j = 1; j <= n; j++) {
            cin >> a[i][j];
        }
    }

    vector<Edge> all_edges;

    for (int i = 1; i <= n; i++) {
        for (int j = i + 1; j <= n; j++) {
            if (a[i][j] > 0 && a[i][j] < 10000) {
                all_edges.push_back({i, j, a[i][j]});
            }
        }
    }

    sort(all_edges.begin(), all_edges.end(), cmp);

    long long total_weight = 0;
    int count = 0;

    vector<Edge> edges;

    for (int i = 0; i < (int)all_edges.size(); i++) {
        int u = all_edges[i].u;
        int v = all_edges[i].v;
        int w = all_edges[i].w;

        int ru = find_root(u);
        int rv = find_root(v);

        if (ru != rv) {
            parent[rv] = ru;
            total_weight += w;
            count++;
            edges.push_back({u, v, w});

            if (count == n - 1) {
                break;
            }
        }
    }

    if (count < n - 1) {
        cout << 0 << "\n";
    } else {
        cout << total_weight << "\n";

        for (int i = 0; i < (int)edges.size(); i++) {
            cout << edges[i].u << " "
                 << edges[i].v << " "
                 << edges[i].w << "\n";
        }
    }

    return 0;
}