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
