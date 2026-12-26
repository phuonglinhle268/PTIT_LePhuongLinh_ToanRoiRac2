# PTIT - Toan Roi Rac 2

```cpp
// ==================== AmiCacDiemThenChot.cpp ====================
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

// ==================== AmiDiHetCacTuyenDuong.cpp ====================

#include <iostream>
#include <vector>
#include <stack>
#include <algorithm>
using namespace std;

int t, n, u;
int a[105][105];
bool visited[105];

void dfs(int x) {
    visited[x] = true;

    for (int i = 1; i <= n; i++) {
        if (a[x][i] == 1 && !visited[i]) {
            dfs(i);
        }
    }
}

int check_euler() {
    int deg[105] = {0};
    int odd = 0;

    // Tinh bac cua cac dinh
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            deg[i] += a[i][j];
        }

        if (deg[i] % 2 != 0) {
            odd++;
        }
    }

    // Kiem tra tinh lien thong tren toan bo n dinh
    for (int i = 1; i <= n; i++) {
        visited[i] = false;
    }

    dfs(1);

    for (int i = 1; i <= n; i++) {
        if (!visited[i]) {
            return 0;
        }
    }

    if (odd == 0) return 1;
    if (odd == 2) return 2;

    return 0;
}

void find_euler_cycle(int start) {
    stack<int> st;
    vector<int> cycle;

    st.push(start);

    while (!st.empty()) {
        int x = st.top();
        int next_v = -1;

        for (int i = 1; i <= n; i++) {
            if (a[x][i] == 1) {
                next_v = i;
                break;
            }
        }

        if (next_v != -1) {
            a[x][next_v] = 0;
            a[next_v][x] = 0;
            st.push(next_v);
        } else {
            cycle.push_back(x);
            st.pop();
        }
    }

    reverse(cycle.begin(), cycle.end());

    for (int i = 0; i < (int)cycle.size(); i++) {
        if (i > 0) cout << " ";
        cout << cycle[i];
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> t;

    if (t == 1) {
        cin >> n;
    } else {
        cin >> n >> u;
    }

    // Doc ma tran ke
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            cin >> a[i][j];
        }
    }

    if (t == 1) {
        cout << check_euler();
    } else {
        find_euler_cycle(u);
    }

    return 0;
}

// ==================== AmiDungMangLienLac.cpp ====================
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

int t, n, s;
int a[105][105];
bool visited[105];
vector<pair<int, int>> edges;

void dfs(int u) {
    visited[u] = true;
    for (int v = 1; v <= n; v++) {
        if (a[u][v] == 1 && !visited[v]) {
            edges.push_back({v, u});
            dfs(v);
        }
    }
}

void bfs(int start) {
    queue<int> q;
    visited[start] = true;
    q.push(start);

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v = 1; v <= n; v++) {
            if (a[u][v] == 1 && !visited[v]) {
                visited[v] = true;
                edges.push_back({v, u});
                q.push(v);
            }
        }
    }
}

int main() {
    cin >> t >> n >> s;

    for (int i = 1; i <= n; i++) {
        int k;
        cin >> k;
        for (int j = 1; j <= k; j++) {
            int v;
            cin >> v;
            a[i][v] = 1;
            a[v][i] = 1;
        }
    }

    if (t == 1) {
        dfs(s);
    } else if (t == 2) {
        bfs(s);
    }

    if ((int)edges.size() < n - 1) {
        cout << 0 << "\n";
    } else {
        sort(edges.begin(), edges.end());
        cout << edges.size() << "\n";
        for (int i = 0; i < (int)edges.size(); i++) {
            cout << edges[i].first << " " << edges[i].second << "\n";
        }
    }

    return 0;
}

// ==================== AmiGheDuCacDiemHen.cpp ====================
#include <iostream>
#include <vector>

using namespace std;

int n, u;
int a[105][105];
bool visited[105];
int path[105];
vector<vector<int>> cycles;

void backtrack(int step) {
    int prev = path[step - 1];
    if (step == n) {
        if (a[prev][u] == 1) {
            vector<int> c;
            for (int i = 0; i < n; i++) {
                c.push_back(path[i]);
            }
            c.push_back(u);
            cycles.push_back(c);
        }
        return;
    }

    for (int v = 1; v <= n; v++) {
        if (a[prev][v] == 1 && !visited[v]) {
            visited[v] = true;
            path[step] = v;
            backtrack(step + 1);
            visited[v] = false;
        }
    }
}

int main() {
    cin >> n >> u;

    for (int i = 1; i <= n; i++) {
        int k;
        cin >> k;
        for (int j = 1; j <= k; j++) {
            int v;
            cin >> v;
            a[i][v] = 1;
        }
    }

    visited[u] = true;
    path[0] = u;
    backtrack(1);

    cout << cycles.size() << "\n";
    for (int i = 0; i < (int)cycles.size(); i++) {
        for (int j = 0; j < (int)cycles[i].size(); j++) {
            cout << cycles[i][j];
            if (j + 1 < (int)cycles[i].size()) {
                cout << " ";
            }
        }
        cout << "\n";
    }

    return 0;
}

// ==================== AmiLenPlanGiaoThu.cpp ====================
#include <iostream>

using namespace std;

const int INF = 1000000000;

int main() {
    int n, m, s, t;
    cin >> n >> m >> s >> t;

    int eu[20005], ev[20005], ew[20005];
    int e_cnt = 0;

    for (int i = 1; i <= m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        e_cnt++;
        eu[e_cnt] = u;
        ev[e_cnt] = v;
        ew[e_cnt] = w;
        e_cnt++;
        eu[e_cnt] = v;
        ev[e_cnt] = u;
        ew[e_cnt] = w;
    }

    int d[105], trace[105];
    for (int i = 1; i <= n; i++) {
        d[i] = 0;
        trace[i] = 0;
    }

    bool neg_cycle = false;
    for (int step = 1; step <= n; step++) {
        bool updated = false;
        for (int i = 1; i <= e_cnt; i++) {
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
        for (int i = 1; i <= e_cnt; i++) {
            if (d[eu[i]] < INF && d[eu[i]] + ew[i] < d[ev[i]]) {
                d[ev[i]] = d[eu[i]] + ew[i];
                trace[ev[i]] = eu[i];
            }
        }
    }

    if (d[t] == INF) {
        cout << 0 << "\n";
    } else {
        cout << d[t] << "\n";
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

// ==================== AmiLenPlanGiaoThu_Floyd.cpp ====================
#include <iostream>

using namespace std;

const int INF = 1000000000;

int main() {
    int n, m;
    cin >> n >> m;

    int d[105][105], nxt[105][105];
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            d[i][j] = (i == j) ? 0 : INF;
            nxt[i][j] = 0;
        }
    }

    for (int i = 1; i <= m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        if (w < d[u][v]) {
            d[u][v] = w;
            nxt[u][v] = v;
        }
    }

    for (int mid = 1; mid <= n; mid++) {
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                if (d[i][mid] < INF && d[mid][j] < INF && d[i][mid] + d[mid][j] < d[i][j]) {
                    d[i][j] = d[i][mid] + d[mid][j];
                    nxt[i][j] = nxt[i][mid];
                }
            }
        }
    }

    int best_u = -1, best_v = -1;
    int max_d = -1;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            if (i != j && d[i][j] < INF && d[i][j] > max_d) {
                max_d = d[i][j];
                best_u = i;
                best_v = j;
            }
        }
    }

    if (best_u == -1) {
        cout << 0 << "\n";
    } else {
        cout << best_u << " " << best_v << " " << max_d << "\n";
        int cur = best_u;
        while (cur != best_v) {
            cout << cur << " ";
            cur = nxt[cur][best_v];
        }
        cout << best_v << "\n";
    }

    return 0;
}

// ==================== AmiSoTayKetNoi.cpp ====================
#include <iostream>

using namespace std;

int main() {
    int t, n;
    cin >> t >> n;

    int a[105][105];
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            cin >> a[i][j];
        }
    }

    if (t == 1) {
        for (int i = 1; i <= n; i++) {
            int bac = 0;
            for (int j = 1; j <= n; j++) {
                bac += a[i][j];
            }
            cout << bac << " ";
        }
    } 
    else if (t == 2) {
        int u[5005], v[5005];
        int m = 0;


        for (int i = 1; i <= n; i++) {
            for (int j = i + 1; j <= n; j++) {
                if (a[i][j] == 1) {
                    m++;
                    u[m] = i;
                    v[m] = j;
                }
            }
        }

        cout << n << " " << m << "\n";

        for (int i = 1; i <= m; i++) {
            cout << u[i] << " " << v[i] << "\n";
        }
    }

    return 0;
}

// ==================== AmiSoTayKetNoi_2.cpp ====================
#include <iostream>

using namespace std;

int main() {
    int t, n;
    cin >> t >> n;

    int c[105][105];
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            cin >> c[i][j];
        }
    }

    if (t == 1) {
        for (int i = 1; i <= n; i++) {
            int bac = 0;
            for (int j = 1; j <= n; j++) {
                if (i != j && c[i][j] > 0 && c[i][j] < 10000) {
                    bac++;
                }
            }
            cout << bac << " ";
        }
    } 
    else if (t == 2) {
        int u[5005], v[5005], w[5005];
        int m = 0;

        for (int i = 1; i <= n; i++) {
            for (int j = i + 1; j <= n; j++) {
                if (c[i][j] > 0 && c[i][j] < 10000) {
                    m++;
                    u[m] = i;
                    v[m] = j;
                    w[m] = c[i][j];
                }
            }
        }

        cout << n << " " << m << "\n";

        for (int i = 1; i <= m; i++) {
            cout << u[i] << " " << v[i] << " " << w[i] << "\n";
        }
    }

    return 0;
}

// ==================== AmiTimDuongOAster.cpp ====================
#include <iostream>
#include <queue>

using namespace std;

int t, n, u, v;
int a[105][105];
bool visited[105];
int parent[105];

void BFS(int start) {
    queue<int> q;
    visited[start] = true;
    q.push(start);

    while (!q.empty()) {
        int x = q.front();
        q.pop();

        for (int y = 1; y <= n; y++) {
            if (a[x][y] == 1 && !visited[y]) {
                visited[y] = true;
                parent[y] = x;
                q.push(y);
            }
        }
    }
}

int main() {
    cin >> t >> n >> u >> v;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            cin >> a[i][j];
        }
    }

    if (t == 1) {
        int dem = 0;
        for (int k = 1; k <= n; k++) {
            if (a[u][k] == 1 && a[k][v] == 1) {
                dem++;
            }
        }
        cout << dem;
    } 
    else if (t == 2) {
        for (int i = 1; i <= n; i++) {
            visited[i] = false;
            parent[i] = 0;
        }

        BFS(u);

        if (!visited[v]) {
            cout << 0;
        } else {
            int path[105];
            int cnt = 0;
            int curr = v;
            while (curr != 0) {
                path[cnt++] = curr;
                curr = parent[curr];
            }
            for (int i = cnt - 1; i >= 0; i--) {
                cout << path[i] << " ";
            }
        }
    }

    return 0;
}

// ==================== CacNhomDiLaiCuaKiki.cpp ====================
#include <iostream>
#include <vector>
#include <stack>
#include <algorithm>

using namespace std;

int n;
int a[105][105];
int num[105], low[105];
bool in_stack[105];
int timer = 0;
stack<int> st;
vector<vector<int>> sccs;

void dfs(int u) {
    timer++;
    num[u] = low[u] = timer;
    st.push(u);
    in_stack[u] = true;

    for (int v = 1; v <= n; v++) {
        if (a[u][v] == 1) {
            if (num[v] == 0) {
                dfs(v);
                low[u] = min(low[u], low[v]);
            } else if (in_stack[v]) {
                low[u] = min(low[u], num[v]);
            }
        }
    }

    if (low[u] == num[u]) {
        vector<int> comp;
        while (true) {
            int v = st.top();
            st.pop();
            in_stack[v] = false;
            comp.push_back(v);
            if (v == u) {
                break;
            }
        }
        sort(comp.begin(), comp.end());
        sccs.push_back(comp);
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
        if (num[i] == 0) {
            dfs(i);
        }
    }

    sort(sccs.begin(), sccs.end());

    cout << sccs.size() << "\n";
    for (int i = 0; i < (int)sccs.size(); i++) {
        for (int j = 0; j < (int)sccs[i].size(); j++) {
            cout << sccs[i][j];
            if (j + 1 < (int)sccs[i].size()) {
                cout << " ";
            }
        }
        cout << "\n";
    }

    return 0;
}

// ==================== ChuyenGheThamTietKiem_Lina.cpp ====================
#include <iostream>
#include <algorithm>
#include <cstdio>

using namespace std;

const int INF = 1000000000;

int n, u;
int c[105][105];

bool visited[105];
int path[105], best_path[105];

int min_cost = INF;

// Tính cận dưới cho các cạnh còn lại
int lower_bound(int current) {
    int sum = 0;

    for (int i = 1; i <= n; i++) {
        if (i == current || !visited[i]) {
            int mn = INF;

            for (int j = 1; j <= n; j++) {
                if ((j == u || !visited[j]) && i != j) {
                    mn = min(mn, c[i][j]);
                }
            }

            if (mn >= 10000) {
                return INF;
            }

            sum += mn;
        }
    }

    return sum;
}

void backtrack(int k, int current_cost) {
    int current = path[k - 1];

    // Đã thăm hết n đỉnh
    if (k == n) {
        if (c[current][u] < 10000) {
            int total = current_cost + c[current][u];

            if (total < min_cost) {
                min_cost = total;

                for (int i = 0; i < n; i++) {
                    best_path[i] = path[i];
                }
            }
        }
        return;
    }

    // Cắt nhánh
    int bound = lower_bound(current);
    if (bound >= INF || current_cost + bound >= min_cost) {
        return;
    }

    // Duyệt các đỉnh kề chưa thăm theo thứ tự tăng dần
    for (int v = 1; v <= n; v++) {
        if (!visited[v] && c[current][v] < 10000) {
            visited[v] = true;
            path[k] = v;

            backtrack(k + 1, current_cost + c[current][v]);

            visited[v] = false;
        }
    }
}

int main() {
    // Nếu có file CT.INP thì đọc/ghi file, nếu không thì dùng stdin/stdout
    FILE* f = fopen("CT.INP", "r");
    if (f != nullptr) {
        fclose(f);
        freopen("CT.INP", "r", stdin);
        freopen("CT.OUT", "w", stdout);
    }

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> u;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            cin >> c[i][j];
        }
    }

    // Trường hợp chỉ có 1 đỉnh
    if (n == 1) {
        cout << 0 << '\n';
        return 0;
    }

    visited[u] = true;
    path[0] = u;

    backtrack(1, 0);

    if (min_cost == INF) {
        cout << 0 << '\n';
    } else {
        cout << min_cost << '\n';

        for (int i = 0; i < n; i++) {
            if (i > 0) cout << ' ';
            cout << best_path[i];
        }
        cout << '\n';
    }

    return 0;
}

// ==================== ChuyenGheThamTietKiem_Mira.cpp ====================
#include <iostream>
#include <algorithm>
#include <cstdio>
using namespace std;

const int INF = 1000000000;

int n, u;
int c[105][105];

bool visited[105];
int path[105], best_path[105];

int min_cost = INF;

// Tinh can duoi cho cac canh con lai
int lower_bound(int current) {
    int sum = 0;

    for (int i = 1; i <= n; i++) {
        if (i == current || !visited[i]) {
            int mn = INF;

            for (int j = 1; j <= n; j++) {
                if ((j == u || !visited[j]) && i != j) {
                    mn = min(mn, c[i][j]);
                }
            }

            if (mn >= 10000) {
                return INF;
            }

            sum += mn;
        }
    }

    return sum;
}

void backtrack(int k, int current_cost) {
    int current = path[k - 1];

    // Da tham het n dinh
    if (k == n) {
        if (c[current][u] < 10000) {
            int total = current_cost + c[current][u];

            if (total < min_cost) {
                min_cost = total;

                for (int i = 0; i < n; i++) {
                    best_path[i] = path[i];
                }
            }
        }

        return;
    }

    // Cat nhanh
    int bound = lower_bound(current);

    if (bound >= INF || current_cost + bound >= min_cost) {
        return;
    }

    // Duyet dinh theo thu tu tang dan
    for (int v = 1; v <= n; v++) {
        if (!visited[v] && c[current][v] < 10000) {
            visited[v] = true;
            path[k] = v;

            backtrack(k + 1, current_cost + c[current][v]);

            visited[v] = false;
        }
    }
}

int main() {
    // Neu co file CT.INP thi doc/ghi file, neu khong thi dung ban phim/man hinh
    FILE* f = fopen("CT.INP", "r");
    if (f != nullptr) {
        fclose(f);
        freopen("CT.INP", "r", stdin);
        freopen("CT.OUT", "w", stdout);
    }

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> u;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            cin >> c[i][j];
        }
    }

    // Truong hop chi co 1 dinh
    if (n == 1) {
        cout << 0 << '\n';
        return 0;
    }

    visited[u] = true;
    path[0] = u;

    backtrack(1, 0);

    if (min_cost == INF) {
        cout << 0 << '\n';
    } else {
        cout << min_cost << '\n';

        for (int i = 0; i < n; i++) {
            if (i > 0) cout << ' ';
            cout << best_path[i];
        }

        cout << '\n';
    }

    return 0;
}

// ==================== ChuyenGheThamTietKiem_Nori.cpp ====================
#include <iostream>
#include <vector>

using namespace std;

const int INF = 1000000000;

int n, m, u;
int c[105][105];
bool visited[105];
int path[105];
int best_path[105];
int min_cost = INF;
int c_min = INF;

void branch_and_bound(int step, int current_cost) {
    if (current_cost + (n - step + 1) * c_min >= min_cost) {
        return;
    }

    int prev = path[step - 1];
    if (step == n) {
        if (c[prev][u] < 10000) {
            int total = current_cost + c[prev][u];
            if (total < min_cost) {
                min_cost = total;
                for (int i = 0; i < n; i++) {
                    best_path[i] = path[i];
                }
            }
        }
        return;
    }

    for (int v = 1; v <= n; v++) {
        if (c[prev][v] < 10000 && !visited[v]) {
            visited[v] = true;
            path[step] = v;
            branch_and_bound(step + 1, current_cost + c[prev][v]);
            visited[v] = false;
        }
    }
}

int main() {
    cin >> n >> m >> u;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            if (i == j) {
                c[i][j] = 0;
            } else {
                c[i][j] = 10000;
            }
        }
    }

    for (int i = 1; i <= m; i++) {
        int x, y, w;
        cin >> x >> y >> w;
        if (w < c[x][y]) {
            c[x][y] = w;
            c[y][x] = w;
        }
        if (x != y && w < c_min) {
            c_min = w;
        }
    }

    if (c_min == INF) {
        cout << 0 << "\n";
        return 0;
    }

    visited[u] = true;
    path[0] = u;
    branch_and_bound(1, 0);

    if (min_cost == INF) {
        cout << 0 << "\n";
    } else {
        cout << min_cost << "\n";
        for (int i = 0; i < n; i++) {
            cout << best_path[i];
            if (i + 1 < n) {
                cout << " ";
            }
        }
        cout << "\n";
    }

    return 0;
}

// ==================== ChuyenGheThamTietKiem_Taro.cpp ====================
#include <iostream>
#include <algorithm>
#include <cstdio>
using namespace std;

const int INF = 1000000000;
const int NO_EDGE = 10000;

int n, m, u;
int c[105][105];

bool visited[105];
int path[105], best_path[105];

int min_cost = INF;

// Tinh can duoi cho cac canh con lai
int lower_bound(int current) {
    int sum = 0;

    for (int i = 1; i <= n; i++) {
        if (i == current || !visited[i]) {
            int mn = INF;

            for (int j = 1; j <= n; j++) {
                if ((j == u || !visited[j]) && i != j) {
                    mn = min(mn, c[i][j]);
                }
            }

            if (mn >= NO_EDGE) {
                return INF;
            }

            sum += mn;
        }
    }

    return sum;
}

void backtrack(int k, int current_cost) {
    int current = path[k - 1];

    // Da tham het n dinh
    if (k == n) {
        if (c[current][u] < NO_EDGE) {
            int total = current_cost + c[current][u];

            if (total < min_cost) {
                min_cost = total;

                for (int i = 0; i < n; i++) {
                    best_path[i] = path[i];
                }
            }
        }

        return;
    }

    // Cat nhanh
    int bound = lower_bound(current);

    if (bound >= INF || current_cost + bound >= min_cost) {
        return;
    }

    // Duyet dinh theo thu tu tang dan
    for (int v = 1; v <= n; v++) {
        if (!visited[v] && c[current][v] < NO_EDGE) {
            visited[v] = true;
            path[k] = v;

            backtrack(k + 1, current_cost + c[current][v]);

            visited[v] = false;
        }
    }
}

int main() {
    // Neu co file CT.INP thi doc/ghi file, neu khong thi dung ban phim/man hinh
    FILE* f = fopen("CT.INP", "r");
    if (f != nullptr) {
        fclose(f);
        freopen("CT.INP", "r", stdin);
        freopen("CT.OUT", "w", stdout);
    }

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m >> u;

    // Khoi tao ma tran: chua co canh nao
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            c[i][j] = (i == j) ? 0 : NO_EDGE;
        }
    }

    // Doc danh sach canh (vo huong)
    for (int i = 0; i < m; i++) {
        int a, b, w;
        cin >> a >> b >> w;

        c[a][b] = min(c[a][b], w);
        c[b][a] = min(c[b][a], w);
    }

    // Truong hop chi co 1 dinh
    if (n == 1) {
        cout << 0 << '\n';
        return 0;
    }

    visited[u] = true;
    path[0] = u;

    backtrack(1, 0);

    if (min_cost == INF) {
        cout << 0 << '\n';
    } else {
        cout << min_cost << '\n';

        for (int i = 0; i < n; i++) {
            if (i > 0) cout << ' ';
            cout << best_path[i];
        }

        cout << '\n';
    }

    return 0;
}

// ==================== KikiCacDiemThenChot.cpp ====================
#include <iostream>

using namespace std;

int n;
int a[105][105];
bool visited[105];

void dfs(int u) {
    visited[u] = true;
    for (int v = 1; v <= n; v++) {
        if (a[u][v] == 1 && !visited[v]) {
            dfs(v);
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
            dfs(i);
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

// ==================== KikiDungMangLienLac.cpp ====================
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

int t, n, m, s;
int a[105][105];
bool visited[105];
vector<pair<int, int>> edges;

void dfs(int u) {
    visited[u] = true;
    for (int v = 1; v <= n; v++) {
        if (a[u][v] == 1 && !visited[v]) {
            edges.push_back({v, u});
            dfs(v);
        }
    }
}

void bfs(int start) {
    queue<int> q;
    visited[start] = true;
    q.push(start);

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v = 1; v <= n; v++) {
            if (a[u][v] == 1 && !visited[v]) {
                visited[v] = true;
                edges.push_back({v, u});
                q.push(v);
            }
        }
    }
}

int main() {
    cin >> t >> n >> m >> s;

    for (int i = 1; i <= m; i++) {
        int u, v;
        cin >> u >> v;
        a[u][v] = 1;
        a[v][u] = 1;
    }

    if (t == 1) {
        dfs(s);
    } else if (t == 2) {
        bfs(s);
    }

    if ((int)edges.size() < n - 1) {
        cout << 0 << "\n";
    } else {
        sort(edges.begin(), edges.end());
        cout << edges.size() << "\n";
        for (int i = 0; i < (int)edges.size(); i++) {
            cout << edges[i].first << " " << edges[i].second << "\n";
        }
    }

    return 0;
}

// ==================== KikiGheDuCacDiemHen.cpp ====================
#include <iostream>
#include <vector>

using namespace std;

int n, m, u;
int a[105][105];
bool visited[105];
int path[105];
vector<vector<int>> cycles;

void backtrack(int step) {
    int prev = path[step - 1];
    if (step == n) {
        if (a[prev][u] == 1) {
            vector<int> c;
            for (int i = 0; i < n; i++) {
                c.push_back(path[i]);
            }
            c.push_back(u);
            cycles.push_back(c);
        }
        return;
    }

    for (int v = 1; v <= n; v++) {
        if (a[prev][v] == 1 && !visited[v]) {
            visited[v] = true;
            path[step] = v;
            backtrack(step + 1);
            visited[v] = false;
        }
    }
}

int main() {
    cin >> n >> m >> u;

    for (int i = 1; i <= m; i++) {
        int x, y;
        cin >> x >> y;
        a[x][y] = 1;
    }

    visited[u] = true;
    path[0] = u;
    backtrack(1);

    cout << cycles.size() << "\n";
    for (int i = 0; i < (int)cycles.size(); i++) {
        for (int j = 0; j < (int)cycles[i].size(); j++) {
            cout << cycles[i][j];
            if (j + 1 < (int)cycles[i].size()) {
                cout << " ";
            }
        }
        cout << "\n";
    }

    return 0;
}

// ==================== KikiLenPlanGiaoThu.cpp ====================
#include <iostream>

using namespace std;

const int INF = 1000000000;

//Bellman�Ford

int main() {
    int n, s, t;
    cin >> n >> s >> t;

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

    if (d[t] == INF) {
        cout << 0 << "\n";
    } else {
        cout << d[t] << "\n";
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

// ==================== KikiLenPlanGiaoThu_Floyd.cpp ====================
#include <iostream>

using namespace std;

const int INF = 1000000000;

int main() {
    int n;
    cin >> n;

    int d[105][105], nxt[105][105];
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            int w;
            cin >> w;
            if (i == j) {
                d[i][j] = 0;
                nxt[i][j] = 0;
            } else if (w > 0 && w < 10000) {
                d[i][j] = w;
                nxt[i][j] = j;
            } else {
                d[i][j] = INF;
                nxt[i][j] = 0;
            }
        }
    }

    for (int mid = 1; mid <= n; mid++) {
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                if (d[i][mid] < INF && d[mid][j] < INF && d[i][mid] + d[mid][j] < d[i][j]) {
                    d[i][j] = d[i][mid] + d[mid][j];
                    nxt[i][j] = nxt[i][mid];
                }
            }
        }
    }

    int best_u = -1, best_v = -1;
    int max_d = -1;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            if (i != j && d[i][j] < INF && d[i][j] > max_d) {
                max_d = d[i][j];
                best_u = i;
                best_v = j;
            }
        }
    }

    if (best_u == -1) {
        cout << 0 << "\n";
    } else {
        cout << best_u << " " << best_v << " " << max_d << "\n";
        int cur = best_u;
        while (cur != best_v) {
            cout << cur << " ";
            cur = nxt[cur][best_v];
        }
        cout << best_v << "\n";
    }

    return 0;
}

// ==================== KikiPhanCongXuongAster.cpp ====================
#include <iostream>
#include <vector>
#include <queue>

using namespace std;

const int INF = 1000000000;

struct Edge {
    int to, cap, flow, cost, rev;
};

int n, m;
int S, T;
vector<Edge> adj[205];
int dist_arr[205];
int parent_v[205];
int parent_e[205];
bool in_queue[205];

void add_edge(int u, int v, int cap, int cost) {
    Edge a = {v, cap, 0, cost, (int)adj[v].size()};
    Edge b = {u, 0, 0, -cost, (int)adj[u].size()};
    adj[u].push_back(a);
    adj[v].push_back(b);
}

bool find_augmenting_path() {
    for (int i = 0; i <= T; i++) {
        dist_arr[i] = INF;
        parent_v[i] = -1;
        parent_e[i] = -1;
        in_queue[i] = false;
    }

    queue<int> q;
    dist_arr[S] = 0;
    q.push(S);
    in_queue[S] = true;

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        in_queue[u] = false;

        for (int i = 0; i < (int)adj[u].size(); i++) {
            Edge &e = adj[u][i];
            if (e.cap - e.flow > 0 && dist_arr[u] + e.cost < dist_arr[e.to]) {
                dist_arr[e.to] = dist_arr[u] + e.cost;
                parent_v[e.to] = u;
                parent_e[e.to] = i;
                if (!in_queue[e.to]) {
                    q.push(e.to);
                    in_queue[e.to] = true;
                }
            }
        }
    }

    return dist_arr[T] != INF;
}

int main() {
    cin >> n >> m;

    S = 0;
    T = 2 * n + 1;

    for (int i = 1; i <= n; i++) {
        add_edge(S, i, 1, 0);
    }

    for (int i = 1; i <= n; i++) {
        add_edge(n + i, T, 1, 0);
    }

    for (int i = 1; i <= m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        add_edge(u, n + v, 1, -w);
    }

    int k = 0; 
    int s = 0; 
    
    while (find_augmenting_path()) {
        int curr = T;
        while (curr != S) {
            int prev = parent_v[curr];
            int idx = parent_e[curr];
            adj[prev][idx].flow += 1;
            int rev_idx = adj[prev][idx].rev;
            adj[curr][rev_idx].flow -= 1;
            curr = prev;
        }
        k += 1;
        s += -dist_arr[T]; 
    }

    cout << k << " " << s << "\n";

    for (int u = 1; u <= n; u++) {
        for (int i = 0; i < (int)adj[u].size(); i++) {
            Edge &e = adj[u][i];
            if (e.to >= n + 1 && e.to <= 2 * n && e.flow == 1) {
                cout << u << " " << (e.to - n) << " " << (-e.cost) << "\n";
                break;
            }
        }
    }

    return 0;
}

// ==================== KikiSoTayKetNoi.cpp ====================
#include <iostream>

using namespace std;

int main() {
    int t, n;
    cin >> t >> n;

    int a[105][105] = {0};
    int bac[105] = {0};

    for (int i = 1; i <= n; i++) {
        int k;
        cin >> k;
        bac[i] = k;
        for (int j = 1; j <= k; j++) {
            int v;
            cin >> v;
            a[i][v] = 1;
        }
    }

    if (t == 1) {
        for (int i = 1; i <= n; i++) {
            cout << bac[i] << " ";
        }
    } 
    else if (t == 2) {
        cout << n << "\n";
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                cout << a[i][j] << " ";
            }
            cout << "\n";
        }
    }

    return 0;
}

// ==================== KikiTimDuongOAster.cpp ====================
#include <iostream>

using namespace std;

int t, n, u, v;
int a[105][105];
bool visited[105];
int parent[105];

void DFS(int x) {
    visited[x] = true;
    for (int y = 1; y <= n; y++) {
        if (a[x][y] == 1 && !visited[y]) {
            parent[y] = x;
            DFS(y);
        }
    }
}

int main() {
    cin >> t >> n >> u >> v;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            cin >> a[i][j];
        }
    }

    if (t == 1) {
        int dem = 0;
        for (int k = 1; k <= n; k++) {
            if (a[u][k] == 1 && a[k][v] == 1) {
                dem++;
            }
        }
        cout << dem;
    } 
    else if (t == 2) {
        for (int i = 1; i <= n; i++) {
            visited[i] = false;
            parent[i] = 0;
        }

        DFS(u);

        if (!visited[v]) {
            cout << 0;
        } else {
            int path[105];
            int cnt = 0;
            int curr = v;
            while (curr != 0) {
                path[cnt++] = curr;
                curr = parent[curr];
            }
            for (int i = cnt - 1; i >= 0; i--) {
                cout << path[i] << " ";
            }
        }
    }

    return 0;
}

// ==================== LinaDiHetCacTuyenDuong.cpp ====================
#include <iostream>
#include <vector>
#include <stack>
#include <algorithm>
using namespace std;

int t, n, m, u;
int a[105][105];
bool visited[105];

void dfs(int x) {
    visited[x] = true;

    for (int i = 1; i <= n; i++) {
        // Xét liên thông yếu (coi cung như cạnh vô hướng khi kiểm tra liên thông)
        if ((a[x][i] > 0 || a[i][x] > 0) && !visited[i]) {
            dfs(i);
        }
    }
}

int check_euler() {
    int deg_in[105] = {0};
    int deg_out[105] = {0};

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            deg_out[i] += a[i][j];
            deg_in[j] += a[i][j];
        }
    }

    // Kiểm tra liên thông yếu trên toàn bộ n đỉnh
    for (int i = 1; i <= n; i++) {
        visited[i] = false;
    }

    dfs(1);

    for (int i = 1; i <= n; i++) {
        if (!visited[i]) {
            return 0;
        }
    }

    int equal_deg = 0;
    int out_more = 0;
    int in_more = 0;

    for (int i = 1; i <= n; i++) {
        if (deg_out[i] == deg_in[i]) {
            equal_deg++;
        } else if (deg_out[i] - deg_in[i] == 1) {
            out_more++;
        } else if (deg_in[i] - deg_out[i] == 1) {
            in_more++;
        } else {
            return 0;
        }
    }

    if (equal_deg == n) return 1;
    if (out_more == 1 && in_more == 1 && equal_deg == n - 2) return 2;

    return 0;
}

void find_euler_cycle(int start) {
    stack<int> st;
    vector<int> cycle;

    st.push(start);

    while (!st.empty()) {
        int x = st.top();
        int next_v = -1;

        for (int i = 1; i <= n; i++) {
            if (a[x][i] > 0) {
                next_v = i;
                break;
            }
        }

        if (next_v != -1) {
            // Đồ thị có hướng: chỉ xóa cung đi từ x đến next_v
            a[x][next_v]--;
            st.push(next_v);
        } else {
            cycle.push_back(x);
            st.pop();
        }
    }

    reverse(cycle.begin(), cycle.end());

    for (int i = 0; i < (int)cycle.size(); i++) {
        if (i > 0) cout << " ";
        cout << cycle[i];
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> t;

    if (t == 1) {
        cin >> n >> m;
    } else {
        cin >> n >> m >> u;
    }

    for (int i = 0; i < m; i++) {
        int x, y;
        cin >> x >> y;

        // Đồ thị có hướng: chỉ tăng cung từ x đến y
        a[x][y]++;
    }

    if (t == 1) {
        cout << check_euler();
    } else {
        find_euler_cycle(u);
    }

    return 0;
}

// ==================== LinaDiQuaCacDiemBatBuoc.cpp ====================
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

// ==================== LinaKiemTraTuyenDuong1Chieu.cpp ====================
#include <iostream>

using namespace std;

int n;
int a[105][105];
bool visited[105];

void dfs(int u) {
    visited[u] = true;
    for (int v = 1; v <= n; v++) {
        if (a[u][v] == 1 && !visited[v]) {
            dfs(v);
        }
    }
}

void dfs_vo_huong(int u) {
    visited[u] = true;
    for (int v = 1; v <= n; v++) {
        if ((a[u][v] == 1 || a[v][u] == 1) && !visited[v]) {
            dfs_vo_huong(v);
        }
    }
}

int dem_dinh_da_tham() {
    int dem = 0;
    for (int i = 1; i <= n; i++) {
        if (visited[i]) dem++;
    }
    return dem;
}

void reset_visited() {
    for (int i = 1; i <= n; i++) {
        visited[i] = false;
    }
}

int main() {

    cin >> n;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            cin >> a[i][j];
        }
    }

    bool manh = true;
    for (int i = 1; i <= n; i++) {
        reset_visited();
        dfs(i);
        if (dem_dinh_da_tham() < n) {
            manh = false;
            break;
        }
    }

    if (manh) {
        cout << 1 << "\n";
        return 0;
    }

    reset_visited();
    dfs_vo_huong(1);
    if (dem_dinh_da_tham() == n) {
        cout << 2 << "\n";
    } else {
        cout << 0 << "\n";
    }

    return 0;
}

// ==================== LinaLenPlanGiaoThu.cpp ====================
#include <iostream>

using namespace std;

const int INF = 1000000000;

int main() {
    int n, m, s, t;
    cin >> n >> m >> s >> t;

    int c[105][105];
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            c[i][j] = (i == j) ? 0 : 10000;
        }
    }

    for (int i = 1; i <= m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        if (w < c[u][v]) {
            c[u][v] = w;
            c[v][u] = w;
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

    if (d[t] == INF) {
        cout << 0 << "\n";
    } else {
        cout << d[t] << "\n";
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

// ==================== LinaLenPlanGiaoThu_Floyd.cpp ====================
#include <iostream>

using namespace std;

const int INF = 1000000000;

int main() {
    int n, k;
    cin >> n >> k;

    int d[105][105], nxt[105][105];
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            int w;
            cin >> w;
            if (i == j) {
                d[i][j] = 0;
                nxt[i][j] = 0;
            } else if (w > 0 && w < 10000) {
                d[i][j] = w;
                nxt[i][j] = j;
            } else {
                d[i][j] = INF;
                nxt[i][j] = 0;
            }
        }
    }

    for (int mid = 1; mid <= n; mid++) {
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                if (d[i][mid] < INF && d[mid][j] < INF && d[i][mid] + d[mid][j] < d[i][j]) {
                    d[i][j] = d[i][mid] + d[mid][j];
                    nxt[i][j] = nxt[i][mid];
                }
            }
        }
    }

    for (int q = 1; q <= k; q++) {
        int u, v;
        cin >> u >> v;
        if (d[u][v] == INF) {
            cout << 0 << "\n";
        } else {
            cout << d[u][v] << "\n";
            int cur = u;
            while (cur != v) {
                cout << cur << " ";
                cur = nxt[cur][v];
            }
            cout << v << "\n";
        }
    }

    return 0;
}

// ==================== LinaPhanCongXuongAster.cpp ====================
#include <iostream>
#include <queue>
#include <algorithm>

using namespace std;

int n, s, t;
int c[210][210];
int f[210][210];
int trace[210];

bool bfs() {
    for (int i = 1; i <= t; i++) {
        trace[i] = 0;
    }

    queue<int> q;
    q.push(s);
    trace[s] = -1;

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (int v = 1; v <= t; v++) {
            if (trace[v] == 0 && c[u][v] - f[u][v] > 0) {
                trace[v] = u;
                if (v == t) {
                    return true;
                }
                q.push(v);
            }
        }
    }

    return false;
}

int main() {
    cin >> n;

    s = 2 * n + 1;
    t = 2 * n + 2;

    for (int i = 1; i <= t; i++) {
        for (int j = 1; j <= t; j++) {
            c[i][j] = 0;
            f[i][j] = 0;
        }
    }

    for (int i = 1; i <= n; i++) {
        c[s][i] = 1;
        c[n + i][t] = 1;
    }

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            int val;
            cin >> val;
            if (val == 1) {
                c[i][n + j] = 1;
            }
        }
    }

    int max_flow = 0;

    while (bfs()) {
        int delta = 1000000000;
        for (int v = t; v != s; v = trace[v]) {
            int u = trace[v];
            delta = min(delta, c[u][v] - f[u][v]);
        }

        for (int v = t; v != s; v = trace[v]) {
            int u = trace[v];
            f[u][v] += delta;
            f[v][u] -= delta;
        }

        max_flow += delta;
    }

    cout << max_flow << "\n";

    if (max_flow > 0) {
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                if (c[i][n + j] > 0 && f[i][n + j] > 0) {
                    cout << i << " " << j << "\n";
                }
            }
        }
    }

    return 0;
}

// ==================== LinaSoTayKetNoi.cpp ====================
#include <iostream>

using namespace std;

int main() {
    int t, n;
    cin >> t >> n;

    int a[105][105];
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            cin >> a[i][j];
        }
    }

    if (t == 1) {
        for (int i = 1; i <= n; i++) {
            int deg_vao = 0;
            int deg_ra = 0;

            for (int j = 1; j <= n; j++) {
                deg_vao += a[j][i];
                deg_ra += a[i][j];
            }

            cout << deg_vao << " " << deg_ra << "\n";
        }
    } 
    else if (t == 2) {
        int u[10005], v[10005];
        int m = 0;

        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                if (a[i][j] == 1) {
                    m++;
                    u[m] = i;
                    v[m] = j;
                }
            }
        }

        cout << n << " " << m << "\n";

        for (int i = 1; i <= m; i++) {
            cout << u[i] << " " << v[i] << "\n";
        }
    }

    return 0;
}

// ==================== LinaSoTayKetNoi_2.cpp ====================
#include <iostream>

using namespace std;

int main() {
    int t, n, m;
    cin >> t >> n >> m;

    int c[105][105];
    int bac[105] = {0};

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            if (i == j) {
                c[i][j] = 0;
            } else {
                c[i][j] = 10000;
            }
        }
    }

    for (int i = 1; i <= m; i++) {
        int u, v, w;
        cin >> u >> v >> w;

        c[u][v] = w;
        c[v][u] = w;

        bac[u]++;
        bac[v]++;
    }

    if (t == 1) {
        for (int i = 1; i <= n; i++) {
            cout << bac[i] << " ";
        }
    } 
    else if (t == 2) {
        cout << n << "\n";

        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                cout << c[i][j] << " ";
            }
            cout << "\n";
        }
    }

    return 0;
}

// ==================== MangKetNoiMaxCuaAmi.cpp ====================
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

// ==================== MangKetNoiMaxCuaKiki.cpp ====================

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int n, m, s;
int a[105][105];
bool in_mst[105];
int max_w[105];
int parent[105];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m >> s;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            a[i][j] = -1;
        }

        max_w[i] = -1;
        parent[i] = -1;
        in_mst[i] = false;
    }

    for (int i = 1; i <= m; i++) {
        int u, v, w;
        cin >> u >> v >> w;

        a[u][v] = w;
        a[v][u] = w;
    }

    max_w[s] = 0;

    long long total_weight = 0;
    int count = 0;

    vector<pair<int, int>> edges;

    for (int step = 1; step <= n; step++) {
        int u = -1;

        // Chọn đỉnh có cạnh nối lớn nhất
        for (int i = 1; i <= n; i++) {
            if (in_mst[i] || max_w[i] == -1) {
                continue;
            }

            if (u == -1 || max_w[i] > max_w[u] ||
                (max_w[i] == max_w[u] &&
                 make_pair(i, parent[i]) <
                 make_pair(u, parent[u]))) {
                u = i;
            }
        }

        if (u == -1) break;

        in_mst[u] = true;
        count++;

        if (u != s) {
            total_weight += max_w[u];
            edges.push_back({u, parent[u]});
        }

        // Cập nhật các đỉnh chưa thuộc cây
        for (int v = 1; v <= n; v++) {
            if (!in_mst[v] && a[u][v] != -1) {
                if (a[u][v] > max_w[v] ||
                    (a[u][v] == max_w[v] &&
                     (parent[v] == -1 || u < parent[v]))) {
                    max_w[v] = a[u][v];
                    parent[v] = u;
                }
            }
        }
    }

    if (count < n) {
        cout << 0 << "\n";
    } else {
        sort(edges.begin(), edges.end());

        cout << total_weight << "\n";

        for (int i = 0; i < (int)edges.size(); i++) {
            cout << edges[i].first << " "
                 << edges[i].second << "\n";
        }
    }

    return 0;
}

// ==================== MangKetNoiMaxCuaMira.cpp ====================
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

// ==================== MangKetNoiMaxCuaSora.cpp ====================

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int n, s;
int a[105][105];
bool in_mst[105];
int max_w[105];
int parent[105];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> s;

    // Đọc ma trận trọng số
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            cin >> a[i][j];
        }

        max_w[i] = -1;
        parent[i] = -1;
        in_mst[i] = false;
    }

    max_w[s] = 0;

    long long total_weight = 0;
    int count = 0;

    vector<pair<int, int>> edges;

    // Prim tìm cây khung lớn nhất
    for (int step = 1; step <= n; step++) {
        int u = -1;

        // Chọn đỉnh có cạnh nối lớn nhất
        for (int i = 1; i <= n; i++) {
            if (in_mst[i] || max_w[i] == -1) {
                continue;
            }

            if (u == -1 || max_w[i] > max_w[u] ||
                (max_w[i] == max_w[u] &&
                 make_pair(i, parent[i]) <
                 make_pair(u, parent[u]))) {
                u = i;
            }
        }

        // Không còn đỉnh có thể nối vào cây
        if (u == -1) break;

        in_mst[u] = true;
        count++;

        if (u != s) {
            total_weight += max_w[u];
            edges.push_back({u, parent[u]});
        }

        // Cập nhật trọng số lớn nhất
        for (int v = 1; v <= n; v++) {
            if (!in_mst[v] && a[u][v] != 10000) {
                if (a[u][v] > max_w[v] ||
                    (a[u][v] == max_w[v] &&
                     (parent[v] == -1 || u < parent[v]))) {
                    max_w[v] = a[u][v];
                    parent[v] = u;
                }
            }
        }
    }

    // Kiểm tra đồ thị liên thông
    if (count < n) {
        cout << 0 << "\n";
    } else {
        // Sắp xếp cạnh theo thứ tự từ điển
        sort(edges.begin(), edges.end());

        cout << total_weight << "\n";

        for (int i = 0; i < (int)edges.size(); i++) {
            cout << edges[i].first << " "
                 << edges[i].second << "\n";
        }
    }

    return 0;
}

// ==================== MangKetNoiTIetKiem_Lina.cpp ====================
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

// ==================== MangKetNoiTIetKiem_Mira.cpp ====================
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

// ==================== MangKetNoiTIetKiem_Nori.cpp ====================
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Edge {
    int u, v, w;
};

int n, m, s;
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
    cin >> n >> m >> s;

    vector<Edge> edges;
    for (int i = 1; i <= m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        edges.push_back({u, v, w});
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

// ==================== MangKetNoiTIetKiem_Taro.cpp ====================
#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdio>

using namespace std;

const int INF = 1000000000;

int n, m, s;
int a[105][105];
bool in_mst[105];
int min_w[105];
int parent[105];

int main() {
    FILE* f = fopen("CK.INP", "r");
    if (f != nullptr) {
        fclose(f);
        freopen("CK.INP", "r", stdin);
        freopen("CK.OUT", "w", stdout);
    }

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m >> s;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            a[i][j] = INF;
        }

        min_w[i] = INF;
        parent[i] = -1;
        in_mst[i] = false;
    }

    for (int i = 1; i <= m; i++) {
        int u, v, w;
        cin >> u >> v >> w;

        if (w < a[u][v]) {
            a[u][v] = w;
            a[v][u] = w;
        }
    }

    min_w[s] = 0;

    long long total_weight = 0;
    int count = 0;

    vector<pair<int, int>> edges;

    for (int step = 1; step <= n; step++) {
        int u = -1;

        // Chọn đỉnh có cạnh nối nhỏ nhất
        for (int i = 1; i <= n; i++) {
            if (in_mst[i] || min_w[i] == INF) {
                continue;
            }

            if (u == -1 || min_w[i] < min_w[u] ||
                (min_w[i] == min_w[u] &&
                 make_pair(i, parent[i]) <
                 make_pair(u, parent[u]))) {
                u = i;
            }
        }

        if (u == -1) break;

        in_mst[u] = true;
        count++;

        if (u != s) {
            total_weight += min_w[u];
            edges.push_back({u, parent[u]});
        }

        // Cập nhật các đỉnh chưa thuộc cây
        for (int v = 1; v <= n; v++) {
            if (!in_mst[v] && a[u][v] < INF) {
                if (a[u][v] < min_w[v] ||
                    (a[u][v] == min_w[v] &&
                     (parent[v] == -1 || u < parent[v]))) {
                    min_w[v] = a[u][v];
                    parent[v] = u;
                }
            }
        }
    }

    if (count < n) {
        cout << 0 << "\n";
    } else {
        sort(edges.begin(), edges.end());

        cout << total_weight << "\n";

        for (int i = 0; i < (int)edges.size(); i++) {
            cout << edges[i].first << " "
                 << edges[i].second << "\n";
        }
    }

    return 0;
}

// ==================== MiraDiHetCacTuyenDuong.cpp ====================
#include <iostream>
#include <vector>
#include <stack>
#include <algorithm>
using namespace std;

int t, n, m, u;
int a[105][105];
bool visited[105];

void dfs(int x) {
    visited[x] = true;

    for (int i = 1; i <= n; i++) {
        if (a[x][i] > 0 && !visited[i]) {
            dfs(i);
        }
    }
}

int check_euler() {
    int deg[105] = {0};
    int odd = 0;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            deg[i] += a[i][j];
        }

        if (deg[i] % 2 != 0) {
            odd++;
        }
    }

    // Kiểm tra liên thông trên toàn bộ n đỉnh
    for (int i = 1; i <= n; i++) {
        visited[i] = false;
    }

    dfs(1);

    for (int i = 1; i <= n; i++) {
        if (!visited[i]) {
            return 0;
        }
    }

    if (odd == 0) return 1;
    if (odd == 2) return 2;

    return 0;
}

void find_euler_cycle(int start) {
    stack<int> st;
    vector<int> cycle;

    st.push(start);

    while (!st.empty()) {
        int x = st.top();
        int next_v = -1;

        for (int i = 1; i <= n; i++) {
            if (a[x][i] > 0) {
                next_v = i;
                break;
            }
        }

        if (next_v != -1) {
            a[x][next_v]--;
            a[next_v][x]--;
            st.push(next_v);
        } else {
            cycle.push_back(x);
            st.pop();
        }
    }

    reverse(cycle.begin(), cycle.end());

    for (int i = 0; i < (int)cycle.size(); i++) {
        if (i > 0) cout << " ";
        cout << cycle[i];
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> t;

    if (t == 1) {
        cin >> n >> m;
    } else {
        cin >> n >> m >> u;
    }

    for (int i = 0; i < m; i++) {
        int x, y;
        cin >> x >> y;

        a[x][y]++;
        a[y][x]++;
    }

    if (t == 1) {
        cout << check_euler();
    } else {
        find_euler_cycle(u);
    }

    return 0;
}

// ==================== MiraKhaoSatNhungCayCau.cpp ====================
#include <iostream>

using namespace std;

int n;
int a[105][105];
bool visited[105];

void dfs(int u) {
    visited[u] = true;
    for (int v = 1; v <= n; v++) {
        if (a[u][v] == 1 && !visited[v]) {
            dfs(v);
        }
    }
}

int dem_lt() {
    for (int i = 1; i <= n; i++) {
        visited[i] = false;
    }
    int lt = 0;
    for (int i = 1; i <= n; i++) {
        if (!visited[i]) {
            lt++;
            dfs(i);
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

    int lt_goc = dem_lt();
    int u_cau[10005], v_cau[10005];
    int c = 0;

    for (int i = 1; i <= n; i++) {
        for (int j = i + 1; j <= n; j++) {
            if (a[i][j] == 1) {
                a[i][j] = 0;
                a[j][i] = 0;

                if (dem_lt() > lt_goc) {
                    c++;
                    u_cau[c] = i;
                    v_cau[c] = j;
                }

                a[i][j] = 1;
                a[j][i] = 1;
            }
        }
    }

    cout << c << "\n";
    for (int i = 1; i <= c; i++) {
        cout << u_cau[i] << " " << v_cau[i] << "\n";
    }

    return 0;
}

// ==================== MiraLenPlanGiaoThu.cpp ====================
#include <iostream>

using namespace std;

const int INF = 1000000000;

int main() {
    int n, m, s, t;
    cin >> n >> m >> s >> t;

    int eu[10005], ev[10005], ew[10005];
    for (int i = 1; i <= m; i++) {
        cin >> eu[i] >> ev[i] >> ew[i];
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

    if (d[t] == INF) {
        cout << 0 << "\n";
    } else {
        cout << d[t] << "\n";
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

// ==================== MiraSoTayKetNoi.cpp ====================
#include <iostream>

using namespace std;

int main() {
    int t, n;
    cin >> t >> n;

    int a[105][105];
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            cin >> a[i][j];
        }
    }

    if (t == 1) {
        for (int i = 1; i <= n; i++) {
            int bac = 0;
            for (int j = 1; j <= n; j++) {
                bac += a[i][j];
            }
            cout << bac << " ";
        }
    } 
    else if (t == 2) {
        cout << n << "\n";

        for (int i = 1; i <= n; i++) {
            int ke[105];
            int k = 0;

            for (int j = 1; j <= n; j++) {
                if (a[i][j] == 1) {
                    ke[k++] = j;
                }
            }

            cout << k;
            for (int j = 0; j < k; j++) {
                cout << " " << ke[j];
            }
            cout << "\n";
        }
    }

    return 0;
}

// ==================== MiraSoTayKetNoi_2.cpp ====================
#include <iostream>

using namespace std;

int main() {
    int t, n;
    cin >> t >> n;

    int a[105][105];
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            cin >> a[i][j];
        }
    }

    if (t == 1) {
        for (int i = 1; i <= n; i++) {
            int deg_vao = 0;
            int deg_ra = 0;
            for (int j = 1; j <= n; j++) {
                deg_vao += a[j][i];
                deg_ra += a[i][j];
            }
            cout << deg_vao << " " << deg_ra << "\n";
        }
    } 
    else if (t == 2) {
        int b[105][10005] = {0};
        int m = 0;

        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                if (a[i][j] == 1) {
                    m++;
                    b[i][m] = 1;   
                    b[j][m] = -1; 
                }
            }
        }

        cout << n << " " << m << "\n";

        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= m; j++) {
                cout << b[i][j] << " ";
            }
            cout << "\n";
        }
    }

    return 0;
}

// ==================== MiraVanChuyenQuaAster.cpp ====================
#include <iostream>
#include <queue>
#include <algorithm>

using namespace std;

int n;
int c[105][105];
int f[105][105];
int trace[105];

bool bfs() {
    for (int i = 1; i <= n; i++) {
        trace[i] = 0;
    }

    queue<int> q;
    q.push(1);
    trace[1] = -1;

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (int v = 1; v <= n; v++) {
            if (trace[v] == 0 && c[u][v] - f[u][v] > 0) {
                trace[v] = u;
                if (v == n) {
                    return true;
                }
                q.push(v);
            }
        }
    }

    return false;
}

int main() {
    cin >> n;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            int w;
            cin >> w;
            if (i != j && w > 0 && w < 10000) {
                c[i][j] = w;
            } else {
                c[i][j] = 0;
            }
            f[i][j] = 0;
        }
    }

    int max_flow = 0;

    while (bfs()) {
        int delta = 1000000000;
        for (int v = n; v != 1; v = trace[v]) {
            int u = trace[v];
            delta = min(delta, c[u][v] - f[u][v]);
        }

        for (int v = n; v != 1; v = trace[v]) {
            int u = trace[v];
            f[u][v] += delta;
            f[v][u] -= delta;
        }

        max_flow += delta;
    }

    cout << max_flow << "\n";

    if (max_flow > 0) {
        int m = 0;
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                if (c[i][j] > 0 && f[i][j] > 0) {
                    m++;
                }
            }
        }

        cout << m << "\n";

        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                if (c[i][j] > 0 && f[i][j] > 0) {
                    cout << i << " " << j << " " << f[i][j] << "\n";
                }
            }
        }
    }

    return 0;
}

// ==================== NhungKhuPhoCuaMira.cpp ====================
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

// ==================== NhungKhuPhoCuaNori.cpp ====================
#include <iostream>
#include <algorithm>

using namespace std;

int n, m;
int a[105][105];
bool visited[105];
int tp[105][105];
int sz[105];

void dfs(int u, int k) {
    visited[u] = true;
    sz[k]++;
    tp[k][sz[k]] = u;

    for (int v = 1; v <= n; v++) {
        if (a[u][v] == 1 && !visited[v]) {
            dfs(v, k);
        }
    }
}

int main() {

    cin >> n >> m;
    for (int i = 1; i <= m; i++) {
        int u, v;
        cin >> u >> v;
        a[u][v] = 1;
        a[v][u] = 1; 
    }

    int lt = 0;
    for (int i = 1; i <= n; i++) {
        if (!visited[i]) {
            lt++;
            dfs(i, lt);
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

// ==================== NhungKhuPhoCuaTaro.cpp ====================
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

// ==================== NoriGheDuCacDiemHen.cpp ====================
#include <iostream>
#include <vector>

using namespace std;

int n, u;
int a[105][105];
bool visited[105];
int path[105];
vector<vector<int>> cycles;

void backtrack(int step) {
    int prev = path[step - 1];
    if (step == n) {
        if (a[prev][u] == 1) {
            vector<int> c;
            for (int i = 0; i < n; i++) {
                c.push_back(path[i]);
            }
            c.push_back(u);
            cycles.push_back(c);
        }
        return;
    }

    for (int v = 1; v <= n; v++) {
        if (a[prev][v] == 1 && !visited[v]) {
            visited[v] = true;
            path[step] = v;
            backtrack(step + 1);
            visited[v] = false;
        }
    }
}

int main() {
    cin >> n >> u;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            cin >> a[i][j];
        }
    }

    visited[u] = true;
    path[0] = u;
    backtrack(1);

    cout << cycles.size() << "\n";
    for (int i = 0; i < (int)cycles.size(); i++) {
        for (int j = 0; j < (int)cycles[i].size(); j++) {
            cout << cycles[i][j];
            if (j + 1 < (int)cycles[i].size()) {
                cout << " ";
            }
        }
        cout << "\n";
    }

    return 0;
}

// ==================== NoriLenPlanGiaoThu.cpp ====================
#include <iostream>

using namespace std;

const int INF = 1000000000;

int main() {
    int n, m, s, t;
    cin >> n >> m >> s >> t;

    int c[105][105];
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            c[i][j] = (i == j) ? 0 : 10000;
        }
    }

    for (int i = 1; i <= m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        if (w < c[u][v]) {
            c[u][v] = w;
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

    if (d[t] == INF) {
        cout << 0 << "\n";
    } else {
        cout << d[t] << "\n";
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

// ==================== NoriLenPlanGiaoThu_Floyd.cpp ====================
#include <iostream>

using namespace std;

const int INF = 1000000000;

int main() {
    int n, m, k;
    cin >> n >> m >> k;

    int d[105][105], nxt[105][105];
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            d[i][j] = (i == j) ? 0 : INF;
            nxt[i][j] = 0;
        }
    }

    for (int i = 1; i <= m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        if (w < d[u][v]) {
            d[u][v] = w;
            nxt[u][v] = v;
            d[v][u] = w;
            nxt[v][u] = u;
        }
    }

    for (int mid = 1; mid <= n; mid++) {
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                if (d[i][mid] < INF && d[mid][j] < INF && d[i][mid] + d[mid][j] < d[i][j]) {
                    d[i][j] = d[i][mid] + d[mid][j];
                    nxt[i][j] = nxt[i][mid];
                }
            }
        }
    }

    for (int q = 1; q <= k; q++) {
        int u, v;
        cin >> u >> v;
        if (d[u][v] == INF) {
            cout << 0 << "\n";
        } else {
            cout << d[u][v] << "\n";
            int cur = u;
            while (cur != v) {
                cout << cur << " ";
                cur = nxt[cur][v];
            }
            cout << v << "\n";
        }
    }

    return 0;
}

// ==================== NoriPhanCongXuongAster.cpp ====================
#include <iostream>
#include <queue>
#include <algorithm>

using namespace std;

int n, m, s, t;
int c[210][210];
int f[210][210];
int trace[210];

bool bfs() {
    for (int i = 1; i <= t; i++) {
        trace[i] = 0;
    }

    queue<int> q;
    q.push(s);
    trace[s] = -1;

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (int v = 1; v <= t; v++) {
            if (trace[v] == 0 && c[u][v] - f[u][v] > 0) {
                trace[v] = u;
                if (v == t) {
                    return true;
                }
                q.push(v);
            }
        }
    }

    return false;
}

int main() {
    cin >> n >> m;

    s = 2 * n + 1;
    t = 2 * n + 2;

    for (int i = 1; i <= t; i++) {
        for (int j = 1; j <= t; j++) {
            c[i][j] = 0;
            f[i][j] = 0;
        }
    }

    for (int i = 1; i <= n; i++) {
        c[s][i] = 1;
        c[n + i][t] = 1;
    }

    for (int i = 1; i <= m; i++) {
        int u, v;
        cin >> u >> v;
        c[u][n + v] = 1;
    }

    int max_flow = 0;

    while (bfs()) {
        int delta = 1000000000;
        for (int v = t; v != s; v = trace[v]) {
            int u = trace[v];
            delta = min(delta, c[u][v] - f[u][v]);
        }

        for (int v = t; v != s; v = trace[v]) {
            int u = trace[v];
            f[u][v] += delta;
            f[v][u] -= delta;
        }

        max_flow += delta;
    }

    cout << max_flow << "\n";

    if (max_flow > 0) {
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                if (c[i][n + j] > 0 && f[i][n + j] > 0) {
                    cout << i << " " << j << "\n";
                }
            }
        }
    }

    return 0;
}

// ==================== NoriSoTayKetNoi.cpp ====================
#include <iostream>

using namespace std;

int main(){
	int t, n;
	cin >> t >> n;
	
	int a[105][105];
	for(int i=1; i<=n; i++){
		for(int j=1; j<=n; j++){
			cin >> a[i][j];
		}
	}
	
	if(t==1){
		for(int i=1; i<=n; i++){
			int deg_vao = 0;
			int deg_ra = 0;
			
			for(int j=1; j<=n; j++){
				deg_vao += a[j][i];
				deg_ra += a[i][j];
			}
			cout << deg_vao << " " << deg_ra << "\n";
		}
	}
	else if(t==2){
		cout << n << "\n";
		
		for (int i=1; i<=n; i++){
			int ke[105];
			int k=0;
			
			for(int j=1; j<=n; j++){
				if(a[i][j] == 1){
					ke[k++] = j;
				}
			}
			cout << k;
			
			for(int j=0; j < k; j++){
				cout << " " << ke[j];
			}
			cout << "\n";
		}
	}
	return 0;
}

// ==================== NoriSoTayKetNoi_2.cpp ====================
#include <iostream>

using namespace std;

int main() {

    int t, n;
    cin >> t >> n;

    int c[105][105];
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            cin >> c[i][j];
        }
    }

    if (t == 1) {
        for (int i = 1; i <= n; i++) {
            int deg_vao = 0;
            int deg_ra = 0;
            for (int j = 1; j <= n; j++) {
             
                if (c[j][i] > 0 && c[j][i] < 10000) {
                    deg_vao++;
                }
                if (c[i][j] > 0 && c[i][j] < 10000) {
                    deg_ra++;
                }
            }
            cout << deg_vao << " " << deg_ra << "\n";
        }
    } 
    else if (t == 2) {
        int u[10005], v[10005], w[10005];
        int m = 0;

        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                if (c[i][j] > 0 && c[i][j] < 10000) {
                    m++;
                    u[m] = i;
                    v[m] = j;
                    w[m] = c[i][j];
                }
            }
        }

        cout << n << " " << m << "\n";

        for (int i = 1; i <= m; i++) {
            cout << u[i] << " " << v[i] << " " << w[i] << "\n";
        }
    }

    return 0;
}

// ==================== NoriToChucDuong1Chieu.cpp ====================
#include <iostream>

using namespace std;

int t, n;
int a[105][105];
int b[105][105];
bool visited[105];
int num[105], low[105];
int timer = 0;
bool co_cau = false;

void dfs_cau(int u, int p) {
    timer++;
    num[u] = low[u] = timer;
    for (int v = 1; v <= n; v++) {
        if (a[u][v] == 1) {
            if (v == p) continue;
            if (num[v] == 0) {
                dfs_cau(v, u);
                low[u] = min(low[u], low[v]);
                if (low[v] > num[u]) {
                    co_cau = true;
                }
            } else {
                low[u] = min(low[u], num[v]);
            }
        }
    }
}

void dfs_dinh_chieu(int u, int p) {
    visited[u] = true;
    for (int v = 1; v <= n; v++) {
        if (a[u][v] == 1) {
            if (v == p) continue;
            if (!visited[v]) {
                b[u][v] = 1;
                a[u][v] = a[v][u] = 0;
                dfs_dinh_chieu(v, u);
            } else {
                b[u][v] = 1;
                a[u][v] = a[v][u] = 0;
            }
        }
    }
}

int main() {
    cin >> t >> n;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            cin >> a[i][j];
            b[i][j] = 0;
        }
    }

    if (t == 1) {
        dfs_cau(1, 0);
        if (co_cau) {
            cout << 0 << "\n";
        } else {
            cout << 1 << "\n";
        }
    } else if (t == 2) {
        dfs_dinh_chieu(1, 0);
        cout << n << "\n";
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                cout << b[i][j] << " ";
            }
            cout << "\n";
        }
    }

    return 0;
}

// ==================== SoraDungMangLienLac.cpp ====================
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

int t, n, s;
int a[105][105];
bool visited[105];
vector<pair<int, int>> edges;

void dfs(int u) {
    visited[u] = true;
    for (int v = 1; v <= n; v++) {
        if (a[u][v] == 1 && !visited[v]) {
            edges.push_back({v, u});
            dfs(v);
        }
    }
}

void bfs(int start) {
    queue<int> q;
    visited[start] = true;
    q.push(start);

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v = 1; v <= n; v++) {
            if (a[u][v] == 1 && !visited[v]) {
                visited[v] = true;
                edges.push_back({v, u});
                q.push(v);
            }
        }
    }
}

int main() {
    cin >> t >> n >> s;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            cin >> a[i][j];
        }
    }

    if (t == 1) {
        dfs(s);
    } else if (t == 2) {
        bfs(s);
    }

    if ((int)edges.size() < n - 1) {
        cout << 0 << "\n";
    } else {
        sort(edges.begin(), edges.end());
        cout << edges.size() << "\n";
        for (int i = 0; i < (int)edges.size(); i++) {
            cout << edges[i].first << " " << edges[i].second << "\n";
        }
    }

    return 0;
}

// ==================== SoraGheDuCacDiemHen.cpp ====================
#include <iostream>
#include <vector>

using namespace std;

int n, m, u;
int a[105][105];
bool visited[105];
int path[105];
vector<vector<int>> cycles;

void backtrack(int step) {
    int prev = path[step - 1];
    if (step == n) {
        if (a[prev][u] == 1) {
            vector<int> c;
            for (int i = 0; i < n; i++) {
                c.push_back(path[i]);
            }
            c.push_back(u);
            cycles.push_back(c);
        }
        return;
    }

    for (int v = 1; v <= n; v++) {
        if (a[prev][v] == 1 && !visited[v]) {
            visited[v] = true;
            path[step] = v;
            backtrack(step + 1);
            visited[v] = false;
        }
    }
}

int main() {
    cin >> n >> m >> u;

    for (int i = 1; i <= m; i++) {
        int x, y;
        cin >> x >> y;
        a[x][y] = 1;
        a[y][x] = 1;
    }

    visited[u] = true;
    path[0] = u;
    backtrack(1);

    cout << cycles.size() << "\n";
    for (int i = 0; i < (int)cycles.size(); i++) {
        for (int j = 0; j < (int)cycles[i].size(); j++) {
            cout << cycles[i][j];
            if (j + 1 < (int)cycles[i].size()) {
                cout << " ";
            }
        }
        cout << "\n";
    }

    return 0;
}

// ==================== SoraKiemTraTuyenDuong1Chieu.cpp ====================
#include <bits/stdc++.h>
using namespace std;

int n;
int a[105][105];
bool visited[105];

bool bfs(int mode)
{
    memset(visited, false, sizeof(visited));

    queue<int> q;
    q.push(1);
    visited[1] = true;

    int cnt = 1;

    while (!q.empty())
    {
        int u = q.front();
        q.pop();

        for (int v = 1; v <= n; v++)
        {
            bool connected = false;

            if (mode == 1)
                connected = a[u][v];
            else if (mode == 2)
                connected = a[v][u];
            else
                connected = a[u][v] || a[v][u];

            if (connected && !visited[v])
            {
                visited[v] = true;
                q.push(v);
                cnt++;
            }
        }
    }

    return cnt == n;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;

    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= n; j++)
        {
            cin >> a[i][j];
        }
    }

    if (bfs(1) && bfs(2))
    {
        cout << 1 << '\n';
    }
    else if (bfs(3))
    {
        cout << 2 << '\n';
    }
    else
    {
        cout << 0 << '\n';
    }

    return 0;
}

// ==================== SoraLenPlanGiaoThu.cpp ====================
#include <iostream>

using namespace std;

//d�ng floyd

const int INF = 1000000000;

int main() {
    int n, m, k;
    cin >> n >> m >> k;

    int d[105][105], nxt[105][105];
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            d[i][j] = (i == j) ? 0 : INF;
            nxt[i][j] = 0;
        }
    }

    for (int i = 1; i <= m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        if (w < d[u][v]) {
            d[u][v] = w;
            nxt[u][v] = v;
        }
    }

    for (int mid = 1; mid <= n; mid++) {
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                if (d[i][mid] < INF && d[mid][j] < INF && d[i][mid] + d[mid][j] < d[i][j]) {
                    d[i][j] = d[i][mid] + d[mid][j];
                    nxt[i][j] = nxt[i][mid];
                }
            }
        }
    }

    for (int q = 1; q <= k; q++) {
        int u, v;
        cin >> u >> v;
        if (d[u][v] == INF) {
            cout << 0 << "\n";
        } else {
            cout << d[u][v] << "\n";
            int cur = u;
            while (cur != v) {
                cout << cur << " ";
                cur = nxt[cur][v];
            }
            cout << v << "\n";
        }
    }

    return 0;
}

// ==================== SoraLenPlanGiaoThu_Dijkstra.cpp ====================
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

// ==================== SoraPhanCongXuongAster.cpp ====================
#include <iostream>
#include <vector>
#include <queue>

using namespace std;

const int INF = 1000000000;

struct Edge{
	int to, cap, flow, cost, rev;
};

int n;
int S, T;
vector<Edge> adj[205];
int dist_arr[205];
int parent_v[205];
int parent_e[205];
bool in_queue[205];

void add_edge(int u, int v, int cap, int cost){
	Edge a = {v, cap, 0, cost, (int)adj[v].size()};
	Edge b = {u, 0, 0, -cost, (int)adj[u].size()};
	adj[u].push_back(a);
	adj[v].push_back(b);
}

bool find_augmenting_path(){
	for(int i = 0; i <= T; i++){
		dist_arr[i] = INF;
		parent_v[i] = -1;
		parent_e[i] = -1;
		in_queue[i] = false;
	}
	
	queue<int> q;
	dist_arr[S] = 0;
	q.push(S);
	in_queue[S] = true;
	
	while (!q.empty()){
		int u = q.front();
        q.pop();
        in_queue[u] = false;

        for (int i = 0; i < (int)adj[u].size(); i++) {
            Edge &e = adj[u][i];
            if (e.cap - e.flow > 0 && dist_arr[u] + e.cost < dist_arr[e.to]) {
                dist_arr[e.to] = dist_arr[u] + e.cost;
                parent_v[e.to] = u;
                parent_e[e.to] = i;
                if (!in_queue[e.to]) {
                    q.push(e.to);
                    in_queue[e.to] = true;
                }
            }
        }
	}
	return dist_arr[T] != INF;
}

int main() {
    cin >> n;

    S = 0;
    T = 2 * n + 1;

    for (int i = 1; i <= n; i++) {
        add_edge(S, i, 1, 0);
    }

    for (int i = 1; i <= n; i++) {
        add_edge(n + i, T, 1, 0);
    }

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            int w;
            cin >> w;
            
            if (w > 0) {
                add_edge(i, n + j, 1, -w);
            }
        }
    }

    int k = 0; 
    int s = 0; 
    
    while (find_augmenting_path()) {
        int curr = T;
        while (curr != S) {
            int prev = parent_v[curr];
            int idx = parent_e[curr];
            adj[prev][idx].flow += 1;
            int rev_idx = adj[prev][idx].rev;
            adj[curr][rev_idx].flow -= 1;
            curr = prev;
        }
        k += 1;
        s += -dist_arr[T];
    }

    cout << k << " " << s << "\n";

    for (int u = 1; u <= n; u++) {
        for (int i = 0; i < (int)adj[u].size(); i++) {
            Edge &e = adj[u][i];
            if (e.to >= n + 1 && e.to <= 2 * n && e.flow == 1) {
                cout << u << " " << (e.to - n) << " " << (-e.cost) << "\n";
                break;
            }
        }
    }

    return 0;
}

// ==================== SoraSoTayKetNoi.cpp ====================
#include <iostream>

using namespace std;

int main() {
    int t, n;
    cin >> t >> n;

    int a[105][105];
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            cin >> a[i][j];
        }
    }

    if (t == 1) {
        for (int i = 1; i <= n; i++) {
            int bac = 0;
            for (int j = 1; j <= n; j++) {
                bac += a[i][j];
            }
            cout << bac << " ";
        }
    } 
    else if (t == 2) {
        int b[105][5005] = {0};
        int m = 0;
        
        for (int i = 1; i <= n; i++) {
            for (int j = i + 1; j <= n; j++) {
                if (a[i][j] == 1) {
                    m++;
                    
                    b[i][m] = 1;
                    b[j][m] = 1;
                }
            }
        }

        cout << n << " " << m << "\n";

        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= m; j++) {
                cout << b[i][j] << " ";
            }
            cout << "\n";
        }
    }

    return 0;
}

// ==================== SoraSoTayKetNoi_2.cpp ====================
#include <iostream>

using namespace std;

int main() {

    int t, n, m;
    cin >> t >> n >> m;

    int deg_vao[105] = {0};
    int deg_ra[105] = {0};
    int c[105][105];

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            if (i == j) {
                c[i][j] = 0;
            } else {
                c[i][j] = 10000;
            }
        }
    }

    for (int i = 1; i <= m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        deg_ra[u]++;
        deg_vao[v]++;
        c[u][v] = w;
    }

    if (t == 1) {
        for (int i = 1; i <= n; i++) {
            cout << deg_vao[i] << " " << deg_ra[i] << "\n";
        }
    } 
    else if (t == 2) {
        cout << n << "\n";
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                cout << c[i][j] << " ";
            }
            cout << "\n";
        }
    }

    return 0;
}

// ==================== SoraToChucDuong1Chieu.cpp ====================
#include <iostream>
#include <algorithm>

using namespace std;

int t, n, m;
int a[105][105];
int b[105][105];
bool visited[105];
int num[105], low[105];
int timer = 0;
bool co_cau = false;

void dfs_cau(int u, int p) {
    timer++;
    num[u] = low[u] = timer;
    for (int v = 1; v <= n; v++) {
        if (a[u][v] == 1) {
            if (v == p) continue;
            if (num[v] == 0) {
                dfs_cau(v, u);
                low[u] = min(low[u], low[v]);
                if (low[v] > num[u]) {
                    co_cau = true;
                }
            } else {
                low[u] = min(low[u], num[v]);
            }
        }
    }
}

void dfs_dinh_chieu(int u, int p) {
    visited[u] = true;
    for (int v = 1; v <= n; v++) {
        if (a[u][v] == 1) {
            if (v == p) continue;
            if (!visited[v]) {
                b[u][v] = 1;
                a[u][v] = a[v][u] = 0;
                dfs_dinh_chieu(v, u);
            } else {
                b[u][v] = 1;
                a[u][v] = a[v][u] = 0;
            }
        }
    }
}

int main() {
    cin >> t >> n >> m;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            a[i][j] = 0;
            b[i][j] = 0;
        }
    }

    for (int i = 1; i <= m; i++) {
        int u, v;
        cin >> u >> v;
        a[u][v] = 1;
        a[v][u] = 1;
    }

    if (t == 1) {
        dfs_cau(1, 0);
        if (co_cau || timer < n) {
            cout << 0 << "\n";
        } else {
            cout << 1 << "\n";
        }
    } else if (t == 2) {
        dfs_dinh_chieu(1, 0);
        cout << n << " " << m << "\n";
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                if (b[i][j] == 1) {
                    cout << i << " " << j << "\n";
                }
            }
        }
    }

    return 0;
}

// ==================== TaroDiHetCacTuyenDuong.cpp ====================
#include <iostream>
#include <vector>
#include <stack>
#include <algorithm>
using namespace std;

int t, n, u;
int a[105][105];
bool visited[105];

void dfs(int x) {
    visited[x] = true;

    for (int i = 1; i <= n; i++) {
        // Xét liên thông yếu (coi cung như cạnh vô hướng khi kiểm tra liên thông)
        if ((a[x][i] > 0 || a[i][x] > 0) && !visited[i]) {
            dfs(i);
        }
    }
}

int check_euler() {
    int deg_in[105] = {0};
    int deg_out[105] = {0};

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            deg_out[i] += a[i][j];
            deg_in[j] += a[i][j];
        }
    }

    // Kiểm tra liên thông yếu trên toàn bộ n đỉnh
    for (int i = 1; i <= n; i++) {
        visited[i] = false;
    }

    dfs(1);

    for (int i = 1; i <= n; i++) {
        if (!visited[i]) {
            return 0;
        }
    }

    int equal_deg = 0;
    int out_more = 0;
    int in_more = 0;

    for (int i = 1; i <= n; i++) {
        if (deg_out[i] == deg_in[i]) {
            equal_deg++;
        } else if (deg_out[i] - deg_in[i] == 1) {
            out_more++;
        } else if (deg_in[i] - deg_out[i] == 1) {
            in_more++;
        } else {
            return 0;
        }
    }

    if (equal_deg == n) return 1;
    if (out_more == 1 && in_more == 1 && equal_deg == n - 2) return 2;

    return 0;
}

void find_euler_cycle(int start) {
    stack<int> st;
    vector<int> cycle;

    st.push(start);

    while (!st.empty()) {
        int x = st.top();
        int next_v = -1;

        for (int i = 1; i <= n; i++) {
            if (a[x][i] > 0) {
                next_v = i;
                break;
            }
        }

        if (next_v != -1) {
            // Đồ thị có hướng: chỉ xóa cung đi từ x đến next_v
            a[x][next_v]--;
            st.push(next_v);
        } else {
            cycle.push_back(x);
            st.pop();
        }
    }

    reverse(cycle.begin(), cycle.end());

    for (int i = 0; i < (int)cycle.size(); i++) {
        if (i > 0) cout << " ";
        cout << cycle[i];
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> t;

    if (t == 1) {
        cin >> n;
    } else {
        cin >> n >> u;
    }

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            cin >> a[i][j];
        }
    }

    if (t == 1) {
        cout << check_euler();
    } else {
        find_euler_cycle(u);
    }

    return 0;
}

// ==================== TaroDiQuaCacDiemBatBuoc.cpp ====================
#include <iostream>

using namespace std;

int n, u, v;
int a[105][105];
bool visited[105];

void dfs(int x) {
    visited[x] = true;
    for (int y = 1; y <= n; y++) {
        if (a[x][y] == 1 && !visited[y]) {
            dfs(y);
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

        dfs(u);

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

// ==================== TaroLenPlanGiaoThu.cpp ====================
#include <iostream>

using namespace std;

const int INF = 1000000000;

int main() {
    int n, s, t;
    cin >> n >> s >> t;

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

    if (d[t] == INF) {
        cout << 0 << "\n";
    } else {
        cout << d[t] << "\n";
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

// ==================== TaroLenPlanGiaoThu_Bellman_Ford.cpp ====================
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

// ==================== TaroSoTayKetNoi.cpp ====================
#include <iostream>
using namespace std;

int main(){
	int t, n, m;
	cin >> t >> n >> m;
	
	int a[105][105] = {0};
	int bac[105] = {0};
	
	for (int i=1; i <= m; i++){
		int u, v;
		cin >> u >> v;
		
		a[u][v] = 1;
		a[v][u] = 1;
		
		bac[u]++;
		bac[v]++;
	}
	if (t==1){
		for(int i=1; i <= n; i++){
			cout << bac[i] << " ";
		}
	}
	else if(t==2){
		cout << n << "\n";
		
		for(int i=1; i<= n; i++){
			for(int j=1; j <= n; j++){
				cout << a[i][j] << " ";
			}
			cout << "\n";
		}
	}
	return 0;
}

// ==================== TaroSoTayKetNoi_2.cpp ====================
#include <iostream>

using namespace std;

int main() {
    int t, n;
    cin >> t >> n;

    int a[105][105] = {0};
    int deg_vao[105] = {0};
    int deg_ra[105] = {0};

    for (int i = 1; i <= n; i++) {
        int k;
        cin >> k;
        deg_ra[i] = k;

        for (int j = 1; j <= k; j++) {
            int v;
            cin >> v;
            a[i][v] = 1;
            deg_vao[v]++;
        }
    }

    if (t == 1) {
        for (int i = 1; i <= n; i++) {
            cout << deg_vao[i] << " " << deg_ra[i] << "\n";
        }
    } 
    else if (t == 2) {
        cout << n << "\n";

        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                cout << a[i][j] << " ";
            }
            cout << "\n";
        }
    }

    return 0;
}

// ==================== TaroVanChuyenQuaAster.cpp ====================
#include <iostream>
#include <queue>
#include <algorithm>

using namespace std;

int n, m;
int c[105][105];
int f[105][105];
int trace[105];

bool bfs() {
    for (int i = 1; i <= n; i++) {
        trace[i] = 0;
    }

    queue<int> q;
    q.push(1);
    trace[1] = -1;

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (int v = 1; v <= n; v++) {
            if (trace[v] == 0 && c[u][v] - f[u][v] > 0) {
                trace[v] = u;
                if (v == n) {
                    return true;
                }
                q.push(v);
            }
        }
    }

    return false;
}

int main() {
    cin >> n >> m;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            c[i][j] = 0;
            f[i][j] = 0;
        }
    }

    for (int i = 1; i <= m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        c[u][v] += w;
    }

    int max_flow = 0;

    while (bfs()) {
        int delta = 1000000000;
        for (int v = n; v != 1; v = trace[v]) {
            int u = trace[v];
            delta = min(delta, c[u][v] - f[u][v]);
        }

        for (int v = n; v != 1; v = trace[v]) {
            int u = trace[v];
            f[u][v] += delta;
            f[v][u] -= delta;
        }

        max_flow += delta;
    }

    cout << max_flow << "\n";

    if (max_flow > 0) {
        int cnt = 0;
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                if (c[i][j] > 0 && f[i][j] > 0) {
                    cnt++;
                }
            }
        }

        cout << cnt << "\n";

        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                if (c[i][j] > 0 && f[i][j] > 0) {
                    cout << i << " " << j << " " << f[i][j] << "\n";
                }
            }
        }
    }

    return 0;
}

```
