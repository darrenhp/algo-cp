#pragma once
#include "point2d.hpp"
// 整数斜率的凸共轭分段 · O(n log n)
// 返回 {l,r,点}，负责斜率 [l,r)。两端用 ±2¹⁰⁰ 表示无穷，坐标绝对值不超过 10¹⁸。传 true 改求最小值。
namespace geo {
struct SupportInterval {
    __int128 l, r;
    Point2d<long long> point;
};
inline std::vector<SupportInterval> fenchel(Polygon<long long> p, bool minimum = false) {
    using W = __int128;
    constexpr W inf = W(1) << 100;
    if (minimum)
        for (auto &v : p) {
            v.x = -v.x;
            v.y = -v.y;
        }
    std::ranges::sort(p);
    std::vector<SupportInterval> v;
    for (auto b : p) {
        if (!v.empty() && v.back().point.x == b.x)
            continue;
        W l = -inf;
        while (!v.empty()) {
            auto a = v.back().point;
            W dx = b.x - a.x, dy = b.y - a.y;
            W start = dy / dx - (dy % dx < 0) + 1;
            if (start > v.back().l) {
                l = v.back().r = start;
                break;
            }
            v.pop_back();
        }
        v.push_back({l, inf, b});
    }
    if (minimum)
        for (auto &t : v) {
            t.point.x = -t.point.x;
            t.point.y = -t.point.y;
        }
    return v;
}
} // namespace geo
