#pragma once
#include "point2d.hpp"
// 凸多边形动态规划的有向边序 · O(n² log n)
// 点互异，下标 0 基，偏角范围 (−π,π]。闭合时还要检查至少使用三条边。坐标差和点积不能溢出。
namespace geo {
template <class T> std::vector<std::pair<int, int>> convex_dp_order(const Polygon<T> &p) {
    std::vector<std::pair<int, int>> e;
    for (int i = 0; i < int(p.size()); i++)
        for (int j = 0; j < int(p.size()); j++)
            if (i != j)
                e.emplace_back(i, j);
    std::ranges::sort(e, [&](auto a, auto b) {
        auto u = p[a.second] - p[a.first], v = p[b.second] - p[b.first];
        if (!u.det(v) && u.dot(v) > 0)
            return u.dot(p[a.second] - p[b.second]) > 0;
        return argument_less(u, v);
    });
    return e;
}
} // namespace geo
