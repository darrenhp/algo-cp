#ifndef CP_DP_AND_SEGMENTS_HPP
#define CP_DP_AND_SEGMENTS_HPP
#include <algorithm>
#include <cassert>
#include <tuple>
#include <vector>

// 按位拆分与末次零位置 · B(n+m)
// 给出多条区间按位与约束，统计可行数组。
namespace cp {
template <class T>
T and_segments(int n, int B, const std::vector<std::tuple<int, int, unsigned>> &rules) {
    assert(n >= 0 && 0 <= B && B <= 32);
    for (auto [l, r, x] : rules) {
        assert(0 <= l && l < r && r <= n);
        if (B < 32 && (x >> B)) return T{};
    }
    T ans = 1;
    for (int b = 0; b < B; ++b) {
        std::vector<int> force(n + 1), limit(n + 1);
        for (auto [l, r, x] : rules) {
            if ((x >> b) & 1)
                ++force[l], --force[r];
            else
                limit[r] = std::max(limit[r], l + 1);
        }
        std::vector<T> f(n + 1);
        T total = f[0] = 1;
        int first = 0, active = 0;
        for (int i = 1; i <= n; ++i) {
            active += force[i - 1];
            if (!active) {
                f[i] = total;
                total += f[i];
            }
            while (first < limit[i]) total -= f[first++];
        }
        ans *= total;
    }
    return ans;
}
}
#endif
