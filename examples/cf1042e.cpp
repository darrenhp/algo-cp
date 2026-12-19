#include <algorithm>
#include <iostream>
#include <tuple>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    const long long mod = 998244353;
    int n, m;
    cin >> n >> m;
    vector<tuple<int, int, int>> cells;
    for (int i = 1; i <= n; ++i)
        for (int j = 1, x; j <= m; ++j) {
            cin >> x;
            cells.emplace_back(x, i, j);
        }
    int r, c;
    cin >> r >> c;
    sort(cells.begin(), cells.end());
    vector<long long> inv(n * m + 1);
    inv[1] = 1;
    for (int i = 2; i <= n * m; ++i) inv[i] = mod - mod / i * inv[mod % i] % mod;
    long long sx = 0, sy = 0, base = 0;
    vector<long long> f(n * m);
    for (int l = 0; l < n * m;) {
        int t = l;
        while (t < n * m && get<0>(cells[t]) == get<0>(cells[l])) {
            auto [v, x, y] = cells[t];
            long long sum = base - 2 * (sx * x + sy * y) + 1LL * l * (x * x + y * y);
            f[t] = (sum % mod + mod) * inv[l] % mod;
            if (x == r && y == c) {
                cout << f[t] << '\n';
                return 0;
            }
            ++t;
        }
        for (int i = l; i < t; ++i) {
            auto [v, x, y] = cells[i];
            sx += x;
            sy += y;
            base = (base + f[i] + x * x + y * y) % mod;
        }
        l = t;
    }
}
