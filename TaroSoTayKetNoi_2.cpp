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
