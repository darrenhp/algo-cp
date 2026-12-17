#pragma once
// 求两个严格逆时针凸包的闵可夫斯基和，即所有 a+b 的凸包。
// 例如先对两组散点分别求凸包，再调用 minkowski_sum(h1, h2)。非退化时 O(n+m)。
#include "convex_hull.hpp"
namespace geo {
template <class T> Polygon<T> minkowski_sum(Polygon<T> a, Polygon<T> b) {
    if (a.empty() || b.empty())
        return {};
    // 一侧退化成点或线段时枚举点对和再求凸包。
    if (a.size() < 3 || b.size() < 3) {
        Polygon<T> sums;
        for (auto p : a)
            for (auto q : b)
                sums.push_back(p + q);
        return convex_hull(sums);
    }
    // 把两个起点都转到最低且最左的顶点，使边向量可从同一极角起点归并。
    for (auto p : {&a, &b}) {
        auto start = std::min_element(p->begin(), p->end(), [](auto u, auto v) {
            return u.y != v.y ? u.y < v.y : u.x < v.x;
        });
        std::rotate(p->begin(), start, p->end());
        p->push_back(p->front());
    }
    Polygon<T> out;
    size_t i = 0, j = 0;
    while (i + 1 < a.size() || j + 1 < b.size()) {
        out.push_back(a[i] + b[j]);
        // 同向边同时推进，避免在结果中插入共线中间点。
        int s = i + 1 == a.size()   ? -1
                : j + 1 == b.size() ? 1
                                    : sign((a[i + 1] - a[i]).det(b[j + 1] - b[j]));
        if (s >= 0)
            ++i;
        if (s <= 0)
            ++j;
    }
    std::rotate(out.begin(), std::min_element(out.begin(), out.end()), out.end());
    return out;
}
} // namespace geo
