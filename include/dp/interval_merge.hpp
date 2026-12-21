#ifndef CP_DP_INTERVAL_MERGE_HPP
#define CP_DP_INTERVAL_MERGE_HPP
#include <cassert>
#include <vector>

// 区间合并与括号匹配 · n³
// 最后一次操作把两个相邻区间合成一个。
// 下标从 0 开始，merge(l,k,r) 合并 [l,k) 与 [k,r)。
namespace cp {
template <class T, class Merge>
T interval_merge(int n, Merge merge, std::vector<std::vector<int>> *split = nullptr) {
    assert(n >= 0);
    std::vector<std::vector<T>> dp(n + 1, std::vector<T>(n + 1));
    if (split) split->assign(n + 1, std::vector<int>(n + 1, -1));
    for (int len = 2; len <= n; ++len)
        for (int r = len; r <= n; ++r) {
            int l = r - len, arg = l + 1;
            auto eval = [&](int k) { return dp[l][k] + dp[k][r] + merge(l, k, r); };
            auto best = eval(arg);
            for (int k = l + 2; k < r; ++k) {
                auto x = eval(k);
                if (x < best) best = x, arg = k;
            }
            dp[l][r] = best;
            if (split) (*split)[l][r] = arg;
        }
    return dp[0][n];
}
}
#endif
