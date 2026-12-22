#pragma once
#include <algorithm>
#include <cassert>
#include <functional>
#include <vector>

// 贪心找零的最小反例 · O(n³) 时间，O(n) 空间
// 输入至少含面额 1，其余均为正整数，允许乱序和重复。没有反例返回 −1。最大面额的两倍须在 long long 内。
namespace cp {
inline long long coin_counterexample(std::vector<long long> a) {
    using I = long long;
    std::ranges::sort(a, std::greater<>{});
    a.erase(std::unique(a.begin(), a.end()), a.end());
    assert(!a.empty() && a.back() == 1);
    int n = a.size();
    I best = -1;
    auto greedy = [&](I x) {
        I c = 0;
        for (auto d : a) {
            c += x / d;
            x %= d;
        }
        return c;
    };
    for (int i = 0; i + 1 < n; ++i) {
        I rem = a[i] - 1, used = 0;
        for (int j = i + 1; j < n; ++j) {
            used += rem / a[j];
            rem %= a[j];
            I v = a[i] - 1 - rem + a[j];
            if ((best < 0 || v < best) && greedy(v) > used + 1)
                best = v;
        }
    }
    return best;
}
} // namespace cp
