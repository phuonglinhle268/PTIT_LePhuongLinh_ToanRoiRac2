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
