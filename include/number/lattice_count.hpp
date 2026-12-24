#pragma once
#include "floor_sum.hpp"
#include <algorithm>
#include <tuple>
#include <vector>

// 参考并致谢 maspypy/library 的 lattice_point_count。整数横坐标上的上下包络。
namespace cp {
// 半平面 ax+by≤c 的公共格点数，包含边界。无界或空集返回 0。
// |a|,|b|,|c| ≤ 10^9，要求求和中间值和结果能用有符号 128 位表示。O(n log n+n log C)。
inline __int128
lattice_count(const std::vector<std::tuple<long long, long long, long long>> &constraints) {
    using I = __int128;
    using L = long long;
    constexpr L inf = 4000000000000000000LL;
    auto floor = [](I x, I d) -> L {
        assert(d > 0);
        return x / d - (x % d < 0);
    };
    // 将 ax≤b 转为整数区间 [l,r) 的限制。
    auto clip = [&](L &l, L &r, I a, I b) {
        if (a > 0)
            r = std::min(r, floor(b, a) + 1);
        else if (a < 0)
            l = std::max(l, -floor(b, -a));
        else if (b < 0)
            r = l;
    };
    struct Line {
        L a, b, d, start;
    };
    std::vector<Line> up, down;
    L left = -inf, right = inf;
    for (auto [a, b, c] : constraints) {
        if (!b)
            clip(left, right, a, c);
        else
            (b > 0 ? up : down).push_back({-a, c, b > 0 ? b : -b, 0});
    }
    if (left >= right || up.empty() || down.empty())
        return 0;
    // y 和 −y 各自取最小上界。按斜率降序，维护每条线首次占优的整数位置。
    auto build = [&](std::vector<Line> &v) {
        std::sort(v.begin(), v.end(), [](Line x, Line y) {
            I d = I(x.a) * y.d - I(y.a) * x.d;
            return d ? d > 0 : I(x.b) * y.d < I(y.b) * x.d;
        });
        int k = 0;
        for (auto x : v) {
            if (k && x.a * v[k - 1].d == x.d * v[k - 1].a)
                continue;
            while (k) {
                auto y = v[k - 1];
                x.start = -floor(I(y.b) * x.d - I(x.b) * y.d, I(y.a) * x.d - I(x.a) * y.d);
                if (x.start > y.start)
                    break;
                --k;
            }
            if (!k)
                x.start = -inf;
            v[k++] = x;
        }
        v.resize(k);
        v.push_back({0, 0, 1, inf});
    };
    build(up);
    build(down);
    auto sum = [&](Line f, L l, L r) {
        I b = I(f.a) * l + f.b;
        I q = b / f.d;
        return q * (r - l) + floor_sum(r - l, f.d, f.a, b % f.d);
    };
    I ans = 0;
    for (int i = 0, j = 0;;) {
        auto u = up[i], v = down[j];
        L end = std::min(up[i + 1].start, down[j + 1].start);
        L l = std::max({left, u.start, v.start}), r = std::min(right, end);
        // 先限制实数截面非空，再算每列的 floor(上界)+floor(−下界)+1。
        clip(l, r, -I(u.a) * v.d - I(v.a) * u.d, I(u.b) * v.d + I(v.b) * u.d);
        if (l < r) {
            if (l == -inf || r == inf)
                return 0;
            ans += sum(u, l, r) + sum(v, l, r) + (r - l);
        }
        if (end >= right)
            break;
        if (up[i + 1].start == end)
            ++i;
        if (down[j + 1].start == end)
            ++j;
    }
    return ans;
}
} // namespace cp
