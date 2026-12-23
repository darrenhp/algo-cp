#pragma once
#include "../ds/fenwick.hpp"
#include <tuple>
// 水平与竖直线段交点对数 · O(n log n)
// 水平线段按 {y,from_x,to_x}，竖直线段按 {x,from_y,to_y}。两端均包含，允许端点逆序和零长度。只统计两组之间的相交。
namespace geo {
inline long long
orthogonal_intersections(const std::vector<std::tuple<long long, long long, long long>> &horizontal,
                         const std::vector<std::tuple<long long, long long, long long>> &vertical) {
    using T = long long;
    std::vector<std::tuple<T, int, T, T>> ev;
    std::vector<T> ys;
    for (auto [y, l, r] : horizontal) {
        ys.push_back(y);
        ev.emplace_back(std::min(l, r), -1, y, y);
        ev.emplace_back(std::max(l, r), 1, y, y);
    }
    for (auto [x, l, r] : vertical)
        ev.emplace_back(x, 0, std::min(l, r), std::max(l, r));
    std::ranges::sort(ev);
    std::ranges::sort(ys);
    cp::Fenwick<int> f(ys.size());
    long long ans = 0;
    for (auto [x, t, l, r] : ev) {
        int i = std::lower_bound(ys.begin(), ys.end(), l) - ys.begin();
        if (t)
            f.add(i, -t);
        else
            ans += f.sum(i, std::upper_bound(ys.begin(), ys.end(), r) - ys.begin());
    }
    return ans;
}
} // namespace geo
