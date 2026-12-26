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

