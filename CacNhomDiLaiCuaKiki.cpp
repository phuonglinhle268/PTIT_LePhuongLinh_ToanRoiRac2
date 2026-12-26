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
