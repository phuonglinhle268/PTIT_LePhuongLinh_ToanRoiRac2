#include <iostream>

using namespace std;

const int INF = 1000000000;

int main() {
    int n, s;
    cin >> n >> s;

    int eu[10005], ev[10005], ew[10005];
    int m = 0;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            int x;
            cin >> x;
            if (i != j && x != 10000 && x != 0) {
                m++;
                eu[m] = i;
                ev[m] = j;
                ew[m] = x;
            }
        }
    }

    int d[105], trace[105];
    for (int i = 1; i <= n; i++) {
        d[i] = 0;
        trace[i] = 0;
    }

    bool neg_cycle = false;
    for (int step = 1; step <= n; step++) {
        bool updated = false;
        for (int i = 1; i <= m; i++) {
            if (d[eu[i]] + ew[i] < d[ev[i]]) {
                d[ev[i]] = d[eu[i]] + ew[i];
                updated = true;
            }
        }
        if (step == n && updated) {
            neg_cycle = true;
        }
    }

    if (neg_cycle) {
        cout << -1 << "\n";
        return 0;
    }

    for (int i = 1; i <= n; i++) {
        d[i] = INF;
        trace[i] = 0;
    }
    d[s] = 0;

    for (int step = 1; step <= n - 1; step++) {
        for (int i = 1; i <= m; i++) {
            if (d[eu[i]] < INF && d[eu[i]] + ew[i] < d[ev[i]]) {
                d[ev[i]] = d[eu[i]] + ew[i];
                trace[ev[i]] = eu[i];
            }
        }
    }

    int t = -1;
    int max_d = -INF;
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
