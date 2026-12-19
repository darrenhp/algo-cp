#ifndef CP_DP_PARTITION_HPP
#define CP_DP_PARTITION_HPP
#include <cassert>
#include <vector>

namespace cp {
// cost[mask] for one nonempty block. Return minima for every subset.
template <class T>
std::vector<T> partition_min(const std::vector<T> &cost) {
    int n = cost.size();
    assert(n > 0 && !(n & (n - 1)));
    auto dp = cost;
    dp[0] = T{};
    for (int s = 1; s < n; ++s) {
        int rest = s & (s - 1);
        for (int t = rest; t; t = (t - 1) & rest) {
            T x = dp[t] + cost[s ^ t];
            if (x < dp[s]) dp[s] = x;
        }
    }
    return dp;
}
} // namespace cp
#endif
