#pragma once
#include "offline_cht.hpp"
#include <cassert>
#include <vector>
namespace cp {
// Minimize sum(length * maximum) for exactly k nonempty segments.
// O(kn log n) time, O(n log n) space (+ O(kn) for cuts).
// Products, intercepts and costs must fit long long.
inline long long max_length_partition(const std::vector<long long> &a, int k,
                                      std::vector<int> *cuts = nullptr) {
    int n = a.size();
    assert(1 <= k && k <= n);
    std::vector<long long> dp(n + 1), m(n), x(n), b(n);
    std::vector<std::pair<int, int>> left(n), right(n);
    std::vector<int> stack;
    long long high = a[0];
    for (int p = 0; p < n; ++p) {
        high = std::max(high, a[p]);
        dp[p + 1] = high * (p + 1);
        m[p] = -p;
        x[p] = p + 1;
        // p is the rightmost maximum of [j,r] iff j in left[p], r in right[p].
        while (!stack.empty() && a[stack.back()] <= a[p]) {
            right[stack.back()].second = p;
            stack.pop_back();
        }
        left[p] = {stack.empty() ? 0 : stack.back() + 1, p + 1};
        right[p] = {p, n};
        stack.push_back(p);
    }
    if (cuts) cuts->assign(k + 1, 0), (*cuts)[k] = n;
    if (k == 1) return dp[n];
    OfflineCHT inner(m, a, OfflineCHT::QueryRanges, left), outer(a, x, OfflineCHT::LineRanges, right);
    std::vector<std::vector<int>> parent(cuts ? k + 1 : 0);
    for (int t = 2; t <= k; ++t) {
        auto j = inner.argmin(dp, t - 1);
        for (int p = t - 1; p < n; ++p) b[p] = dp[j[p]] - a[p] * j[p];
        auto best = outer.argmin(b, t - 1);
        if (cuts) parent[t].resize(n + 1);
        for (int i = t; i <= n; ++i) {
            int p = best[i - 1];
            dp[i] = b[p] + i * a[p];
            if (cuts) parent[t][i] = j[p];
        }
    }
    if (cuts)
        for (int t = k; t >= 2; --t) (*cuts)[t - 1] = parent[t][(*cuts)[t]];
    return dp[n];
}
} // namespace cp
