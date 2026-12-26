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
