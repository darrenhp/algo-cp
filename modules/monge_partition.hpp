#pragma once
#include "smawk.hpp"
#include <cassert>
#include <vector>

namespace cp {
// Exactly k nonempty segments, cost(j,i) for [j,i). Complete Monge cost.
// O(kn) time, O(n) space, or O(kn) space to return k+1 boundaries.
template <class T, class Cost>
T monge_partition(int n, int k, Cost &&cost, std::vector<int> *cuts = nullptr) {
    assert(1 <= k && k <= n);
    std::vector<T> dp(n+1);
    std::vector<std::vector<int>> parent(cuts ? k+1 : 0);
    for (int i = 1; i <= n; ++i) dp[i] = cost(0, i);
    for (int t = 2; t <= k; ++t) {
        int m = n-t+1;
        auto value = [&](int r, int c) { return dp[c+t-1] + cost(c+t-1, r+t); };
        auto opt = smawk_argmin(m, m, [&](int r, int x, int y) {
            return x <= r && value(r, x) < value(r, y);
        });
        for (int r = m-1; r >= 0; --r) dp[r+t] = value(r, opt[r]);
        if (cuts) parent[t].swap(opt);
    }
    if (cuts) {
        cuts->assign(k+1, 0);
        (*cuts)[k] = n;
        for (int t = k; t >= 2; --t)
            (*cuts)[t-1] = parent[t][(*cuts)[t]-t] + t-1;
    }
    return dp[n];
}
} // namespace cp
