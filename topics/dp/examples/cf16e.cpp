#include <iomanip>
#include <iostream>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<vector<double>> p(n, vector<double>(n));
    for (auto &r : p)
        for (double &x : r) cin >> x;
    vector<double> f(1 << n);
    f.back() = 1;
    for (int s = (1 << n) - 1; s; --s) {
        int k = __builtin_popcount(s);
        if (k < 2) continue;
        double mass = 2 * f[s] / (k * (k - 1));
        for (int x = s; x; x &= x - 1) {
            int i = __builtin_ctz(x);
            for (int y = s ^ (1 << i); y; y &= y - 1) {
                int j = __builtin_ctz(y);
                f[s ^ (1 << j)] += mass * p[i][j];
            }
        }
    }
    cout << fixed << setprecision(12);
    for (int i = 0; i < n; ++i) cout << f[1 << i] << (i + 1 == n ? '\n' : ' ');
}
