#pragma once
#include <algorithm>
#include <cassert>
#include <numeric>
#include <utility>
#include <vector>
// 分组后最大化最小组和 · O(n 2ⁿ log(总和+2))
// 下标从 0 开始，元素非负，1≤k≤n<31，合计须在 long long 内。空间 O(2ⁿ)，限小规模。
namespace cp {
inline long long maxmin_partition(const std::vector<long long> &a, int k) {
    int n = a.size();
    assert(1 <= k && k <= n && n < 31);
    long long l = 0, r = std::accumulate(a.begin(), a.end(), 0LL) / k;
    auto good = [&](long long b) {
        std::vector<std::pair<int, long long>> dp(1 << n);
        for (int s = 0; s < (1 << n); ++s) {
            auto [done, x] = dp[s];
            if (done >= k)
                return true;
            for (int i = 0; i < n; i++)
                if (!(s >> i & 1)) {
                    auto &v = dp[s | 1 << i];
                    auto y = x + a[i];
                    v = std::max(v, y >= b ? std::pair(done + 1, 0LL) : std::pair(done, y));
                }
        }
        return false;
    };
    while (l < r) {
        auto m = std::midpoint(r, l);
        if (good(m))
            l = m;
        else
            r = m - 1;
    }
    return l;
}
} // namespace cp
