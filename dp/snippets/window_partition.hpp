#ifndef CP_DP_WINDOW_PARTITION_HPP
#define CP_DP_WINDOW_PARTITION_HPP
#include <cassert>
#include <functional>
#include <vector>
namespace cp {
// Exactly k nonempty segments. cost(l,r) may move a shared window to [l,r).
// Leftmost optimal cuts must be nondecreasing within each layer.
// O(kn log n) endpoint moves, O(n) memory (+ O(kn) for cuts).
template <class T, class Cost, class Better = std::less<T>>
T window_partition(int n, int k, Cost &&cost, std::vector<int> *cuts = nullptr, Better better = {}) {
    assert(1 <= k && k <= n);
    std::vector<T> dp(n + 1), next(n + 1);
    std::vector<std::vector<int>> parent(cuts ? k + 1 : 0);
    for (int i = 1; i <= n; ++i) dp[i] = cost(0, i);
    for (int t = 2; t <= k; ++t) {
        if (cuts) parent[t].resize(n + 1);
        auto solve = [&](auto &self, int l, int r, int a, int b) -> void {
            if (l > r) return;
            int i = (l + r) / 2, j = a;
            next[i] = dp[a] + cost(a, i);
            for (int p = a + 1; p <= b && p < i; ++p) {
                T v = dp[p] + cost(p, i);
                if (better(v, next[i])) next[i] = v, j = p;
            }
            if (cuts) parent[t][i] = j;
            self(self, l, i - 1, a, j);
            self(self, i + 1, r, j, b);
        };
        solve(solve, t, n, t - 1, n - 1);
        dp.swap(next);
    }
    if (cuts) {
        cuts->assign(k + 1, 0);
        (*cuts)[k] = n;
        for (int t = k; t >= 2; --t) (*cuts)[t - 1] = parent[t][(*cuts)[t]];
    }
    return dp[n];
}
} // namespace cp
#endif
