#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> a(n);
    for (int &x : a) cin >> x;
    vector<vector<int>> f(n, vector<int>(n));
    for (int l = n - 1; l >= 0; --l) {
        f[l][l] = 1;
        for (int r = l + 1; r < n; ++r) {
            int ans = r - l + 1;
            if (a[l] == a[r]) ans = r == l + 1 ? 1 : f[l + 1][r - 1];
            for (int k = l; k < r; ++k) ans = min(ans, f[l][k] + f[k + 1][r]);
            f[l][r] = ans;
        }
    }
    cout << f[0][n - 1] << '\n';
}
