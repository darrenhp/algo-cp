#ifndef CP_DP_PARTITION_HPP
#define CP_DP_PARTITION_HPP
#include <cassert>
#include <functional>
#include <vector>

namespace cp {
// cost[mask] for one nonempty block. Return optima for all subsets.
// Optionally reconstruct the full set as disjoint nonempty masks.
template <class T, class Better>
std::vector<T> partition_opt(const std::vector<T> &cost, Better better, std::vector<int> *blocks = nullptr) {
    int n = cost.size();
    assert(n > 0 && !(n & (n - 1)));
    auto dp = cost;
    dp[0] = T{};
    std::vector<int> next(blocks ? n : 0);
    for (int s = 1; s < n; ++s) {
        int rest = s & (s - 1);
        for (int t = rest; t; t = (t - 1) & rest) {
            T x = dp[t] + cost[s ^ t];
            if (better(x, dp[s])) {
                dp[s] = x;
                if (blocks) next[s] = t;
            }
        }
    }
    if (blocks) {
        blocks->clear();
        for (int s = n - 1; s; s = next[s]) blocks->push_back(s ^ next[s]);
    }
    return dp;
}

template <class T>
std::vector<T> partition_min(const std::vector<T> &cost, std::vector<int> *blocks = nullptr) {
    return partition_opt(cost, std::less<>{}, blocks);
}
template <class T>
std::vector<T> partition_max(const std::vector<T> &cost, std::vector<int> *blocks = nullptr) {
    return partition_opt(cost, std::greater<>{}, blocks);
}
} // namespace cp
#endif
