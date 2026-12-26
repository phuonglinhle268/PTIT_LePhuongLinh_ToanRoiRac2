#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Edge {
    int u, v, w;
};

int n;
int parent[105];

bool cmp(const Edge &a, const Edge &b) {
    if (a.w != b.w) {
        return a.w < b.w;
    }
    if (a.u != b.u) {
        return a.u < b.u;
    }
    return a.v < b.v;
}

int find_set(int x) {
    if (parent[x] == x) {
        return x;
    }
    return parent[x] = find_set(parent[x]);
}

bool union_sets(int a, int b) {
    a = find_set(a);
    b = find_set(b);
    if (a == b) {
        return false;
    }
    parent[b] = a;
    return true;
}

int main() {
    cin >> n;

    vector<Edge> edges;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            int w;
            cin >> w;
            if (i < j && w > 0 && w < 10000) {
                edges.push_back({i, j, w});
            }
        }
    }

    sort(edges.begin(), edges.end(), cmp);

    for (int i = 1; i <= n; i++) {
        parent[i] = i;
    }

    vector<Edge> mst;
    long long total_weight = 0;

    for (int i = 0; i < (int)edges.size(); i++) {
        if (union_sets(edges[i].u, edges[i].v)) {
            mst.push_back(edges[i]);
            total_weight += edges[i].w;
            if ((int)mst.size() == n - 1) {
                break;
            }
        }
    }

    if ((int)mst.size() < n - 1) {
        cout << 0 << "\n";
    } else {
        cout << total_weight << "\n";
        for (int i = 0; i < (int)mst.size(); i++) {
            cout << mst[i].u << " " << mst[i].v << " " << mst[i].w << "\n";
        }
    }

    return 0;
}
