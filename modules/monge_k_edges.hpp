#pragma once
#include "aliens.hpp"
#include "larsch.hpp"
#include <cassert>
#include <utility>
#include <vector>

namespace cp {
// Minimum cost of exactly k edges from 0 to n in a complete Monge DAG.
// [lo,hi] must bracket a supporting penalty; all penalized costs must fit.
template <class Cost>
long long monge_k_edges(int n, int k, Cost &&cost, long long lo, long long hi) {
    assert(1 <= k && k <= n);
    std::vector<std::pair<long long, int>> dp(n + 1);
    return aliens(k, lo, hi, [&](long long p) {
        auto value = [&](int j, int i) {
            return std::make_pair(dp[j].first + cost(j, i) + p, dp[j].second + 1);
        };
        larsch(n, value, [&](int i, int j) { dp[i] = value(j, i); });
        return dp[n];
    });
}
} // namespace cp
