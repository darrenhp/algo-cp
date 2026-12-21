#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int tests;
    cin >> tests;
    while (tests--) {
        int n, m;
        cin >> n >> m;
        vector<vector<int>> a(n, vector<int>(m));
        vector<int> high(m), order(m);
        for (auto &r : a)
            for (int j = 0; j < m; ++j) {
                cin >> r[j];
                high[j] = max(high[j], r[j]);
            }
        iota(order.begin(), order.end(), 0);
        partial_sort(order.begin(), order.begin() + min(n, m), order.end(),
                     [&](int x, int y) { return high[x] > high[y]; });
        int N = 1 << n;
        vector<int> f(N), sum(N);
        for (int j = 0; j < min(n, m); ++j) {
            vector<int> best(N);
            for (int rot = 0; rot < n; ++rot)
                for (int s = 1; s < N; ++s) {
                    int i = (__builtin_ctz(s) + rot) % n;
                    sum[s] = sum[s & (s - 1)] + a[i][order[j]];
                    best[s] = max(best[s], sum[s]);
                }
            for (int s = N - 1; s; --s)
                for (int t = s; t; t = (t - 1) & s) f[s] = max(f[s], f[s ^ t] + best[t]);
        }
        cout << f.back() << '\n';
    }
}
