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

