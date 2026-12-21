#ifndef CP_DP_EXTREMUM_PARTITION_HPP
#define CP_DP_EXTREMUM_PARTITION_HPP
#include <functional>
#include <vector>

// 单调栈划分转移区间 · n
// 每段只看最小元素的位置，求划分后的最大总收益。
namespace cp {
template <class T, class Key, class Reward, class Extreme = std::less<>, class Better = std::greater<>>
std::vector<T> extremum_partition(const std::vector<Key> &keys, Reward reward, Extreme extreme = {},
                                  Better better = {}) {
    struct Block {
        int i;
        T base, best;
    };
    std::vector<Block> st;
    std::vector<T> dp(keys.size() + 1);
    for (int i = 0; i < int(keys.size()); ++i) {
        T base = dp[i];
        while (!st.empty() && !extreme(keys[st.back().i], keys[i])) {
            if (better(st.back().base, base)) base = st.back().base;
            st.pop_back();
        }
        T x = base + reward(i);
        if (!st.empty() && better(st.back().best, x)) x = st.back().best;
        st.push_back({i, base, x});
        dp[i + 1] = x;
    }
    return dp;
}
}
#endif
