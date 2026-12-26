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
