#pragma once
#include <algorithm>
#include <vector>
#include <cassert>
#include "point2d.hpp"

// 整数斜率下凸包与点对和的最小斜率 · 整数下凸包 O(n log n)，两条下链合并 O(n+m)
// lower_integer_hull 接收非空散点，返回横坐标递增的折线。min_slope_sum 要求两条非空下凸链横坐标严格递增，和向量横坐标恒正。输入坐标绝对值不超过 10¹²。
namespace geo {
inline std::vector<IPoint> lower_integer_hull(std::vector<IPoint> p) {
    assert(!p.empty());
    std::ranges::sort(p);
    std::vector<IPoint> h;
    for (auto v : p) {
        if (!h.empty() && v.x == h.back().x)
            continue;
        while (h.size() > 1 && orient(h[h.size() - 2], h.back(), v) <= 0)
            h.pop_back();
        h.push_back(v);
    }
    if (h.size() == 1)
        return h;
    using I = __int128;
    std::vector<IPoint> out{h.front()};
    int j = 0;
    I slope = 0, intercept = 0;
    bool ready = false;
    for (int i = 1; i < int(h.size()); ++i) {
        auto d = h[i] - h[i - 1];
        long long low = d.y / d.x - (d.y % d.x < 0);
        for (I k : {low, low + 1}) {
            if (ready && k <= slope)
                continue;
            auto at = [&](int t) { return h[t].y - k * h[t].x; };
            while (j + 1 < int(h.size()) && at(j + 1) <= at(j))
                ++j;
            I b = at(j);
            if (ready) {
                I x = (intercept - b) / (k - slope);
                if (x > out.back().x && x < h.back().x)
                    out.push_back({(long long)x, (long long)(k * x + b)});
            }
            slope = k;
            intercept = b;
            ready = true;
        }
    }
    out.push_back(h.back());
    return out;
}
inline IPoint min_slope_sum(const std::vector<IPoint> &a, const std::vector<IPoint> &b) {
    assert(!a.empty() && !b.empty() && a[0].x + b[0].x > 0);
    auto less = [](IPoint u, IPoint v) { return __int128(u.y) * v.x < __int128(v.y) * u.x; };
    int i = 0, j = 0, n = a.size(), m = b.size();
    auto ans = a[0] + b[0];
    while (i + 1 < n || j + 1 < m) {
        if (j + 1 == m || (i + 1 < n && less(a[i + 1] - a[i], b[j + 1] - b[j])))
            ++i;
        else
            ++j;
        auto p = a[i] + b[j];
        if (less(p, ans))
            ans = p;
    }
    return ans;
}
} // namespace geo
