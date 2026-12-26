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
