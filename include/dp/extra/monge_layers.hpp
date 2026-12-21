#pragma once
#include <cassert>
#include <vector>
#include "../smawk.hpp"

// 枚举 Monge 图各层最短路 · O(kn)
// 恰好使用 d 条边的最优解只从上一层可达的前驱转移，逐层用 SMAWK 找最小值。
// 点从 0 开始。返回下标 d-1 对应恰好 d 条边。只允许 i<j，边权满足 Monge 性质。
namespace cp {
// 顶点 [0,n)，仅允许 i<j 的边。返回恰好使用 1 到 k 条边从 0 到 n-1 的各层答案。
// weight(i,j) 满足 Monge 不等式，代价和须能由 T 表示。
template <class T, class F> std::vector<T> monge_layers(int n, int k, F weight) {
    assert(0 <= k && k < n);
    std::vector<T> ans, dp(n);
    if (!k)
        return ans;
    for (int i = 1; i < n; ++i)
        dp[i] = weight(0, i);
    ans.push_back(dp.back());
    for (int d = 2; d <= k; ++d) {
        auto best = smawk_argmin(n - d, n - d, [&](int j, int a, int b) {
            if (a > j)
                return false;
            if (b > j)
                return true;
            return dp[a + d - 1] + weight(a + d - 1, j + d) < dp[b + d - 1] + weight(b + d - 1, j + d);
        });
        for (int j = n - 1; j >= d; --j) {
            int i = best[j - d] + d - 1;
            dp[j] = dp[i] + weight(i, j);
        }
        ans.push_back(dp.back());
    }
    return ans;
}
} // namespace cp
