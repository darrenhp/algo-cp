#pragma once
#include "aliens.hpp"
#include "larsch.hpp"
#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>

namespace cp {
// Exactly k edges from 0 to n in a complete integer Monge DAG.
// [lo,hi] must contain a supporting penalty. Costs and penalized DP fit long long.
// O(n log(hi-lo+2)) time, O(n) space, including optional reconstruction.
template <class Cost>
long long monge_k_edges(int n, int k, Cost &&cost, long long lo, long long hi,
                        std::vector<int> *cuts = nullptr) {
    assert(1 <= k && k <= n);
    std::vector<std::pair<long long, int>> dp(n + 1);
    std::vector<int> parent;
    auto solve = [&](long long p, int sign = 1) {
        auto value = [&](int j, int i) {
            auto w = __int128(dp[j].first) + cost(j, i) + p;
            return std::make_pair(static_cast<long long>(w), dp[j].second + sign);
        };
        larsch(n, value, [&](int i, int j) {
            dp[i] = value(j, i);
            if (!parent.empty()) parent[i] = j;
        });
        return dp[n];
    };
    auto result = aliens_search(k, lo, hi, solve);
    if (!cuts) return result.first;
    parent.resize(n + 1);
    auto path = [&](int sign) {
        solve(result.second, sign);
        std::vector<int> v{n};
        while (v.back()) v.push_back(parent[v.back()]);
        std::reverse(v.begin(), v.end());
        return v;
    };
    // A and B are penalized optima with the fewest and most edges.
    // Swap tails where B's edge nests in A's. Monge keeps both paths optimal.
    auto a = path(1);
    if (int(a.size()) != k + 1) {
        auto b = path(-1);
        int d = int(b.size()) - 1 - k, i = 0;
        assert(d >= 0 && int(a.size()) <= k);
        while (a[i + 1] < b[i + d + 1]) ++i;
        a.resize(i + 1);
        a.insert(a.end(), b.begin() + i + d + 1, b.end());
    }
    *cuts = std::move(a);
    return result.first;
}
} // namespace cp
