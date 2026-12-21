#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, p, k;
    cin >> n >> p >> k;
    vector<int> score(n), order(n);
    for (int &x : score) cin >> x;
    vector<vector<int>> skill(n, vector<int>(p));
    for (auto &r : skill)
        for (int &x : r) cin >> x;
    iota(order.begin(), order.end(), 0);
    sort(order.begin(), order.end(), [&](int u, int v) { return score[u] > score[v]; });
    vector<long long> f(1 << p, -1);
    f[0] = 0;
    for (int i = 0; i < n; ++i) {
        int u = order[i];
        for (int s = (1 << p) - 1; s >= 0; --s)
            if (f[s] >= 0) {
                for (int j = 0; j < p; ++j)
                    if (!(s >> j & 1)) {
                        int t = s | (1 << j);
                        f[t] = max(f[t], f[s] + skill[u][j]);
                    }
                if (i - __builtin_popcount(s) < k) f[s] += score[u];
            }
    }
    cout << f.back() << '\n';
}
