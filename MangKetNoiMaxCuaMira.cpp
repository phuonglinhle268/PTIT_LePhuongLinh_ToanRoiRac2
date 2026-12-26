#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdio>

using namespace std;

struct Edge {
    int u, v, w;
};

int n, m;
int parent[105];

// Sap xep: trong so giam dan, roi den u, v tang dan
bool cmp(const Edge &x, const Edge &y) {
    if (x.w != y.w) return x.w > y.w;
    if (x.u != y.u) return x.u < y.u;
    return x.v < y.v;
}

// Tim goc cua tap chua x
int find_root(int x) {
    while (parent[x] != x) {
        parent[x] = parent[parent[x]];
        x = parent[x];
    }
    return x;
}

int main() {
    // Neu co file CK.INP thi doc/ghi file, neu khong thi dung ban phim/man hinh
    FILE* f = fopen("CK.INP", "r");
    if (f != nullptr) {
        fclose(f);
        freopen("CK.INP", "r", stdin);
        freopen("CK.OUT", "w", stdout);
    }

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;

    vector<Edge> edges(m);

    for (int i = 0; i < m; i++) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
    }

    // Ban dau moi dinh la mot tap rieng
    for (int i = 1; i <= n; i++) {
        parent[i] = i;
    }

    sort(edges.begin(), edges.end(), cmp);

    long long total_weight = 0;
    vector<Edge> tree;

    for (int i = 0; i < m && (int)tree.size() < n - 1; i++) {
        int root_u = find_root(edges[i].u);
        int root_v = find_root(edges[i].v);

        // Chi chon canh khong tao chu trinh
        if (root_u != root_v) {
            parent[root_u] = root_v;
            total_weight += edges[i].w;
            tree.push_back(edges[i]);
        }
    }

    if ((int)tree.size() < n - 1) {
        cout << 0 << '\n';
    } else {
        cout << total_weight << '\n';

        for (int i = 0; i < (int)tree.size(); i++) {
            cout << tree[i].u << ' '
                 << tree[i].v << ' '
                 << tree[i].w << '\n';
        }
    }

    return 0;
}