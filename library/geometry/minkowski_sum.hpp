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

// 求子集向量和的最大模平方及一组 0 基下标，允许空集。时间 O(n log n)，空间 O(n)。
// 坐标和、叉积与模平方须在 Wide<T> 范围内。零向量不选，并列时任选一组。
template <class T> std::pair<Wide<T>, std::vector<int>> max_norm_sum(const Polygon<T> &a) {
    using W = Wide<T>;
    using P = Point2d<W>;
    struct Edge {
        P d;
        int id;
        bool selected;
    };
    std::vector<Edge> edges;
    P sum{};
    // 每个线段 [0,v] 先取最低、再取最左端点，另一端沿上半平面方向到达。
    for (int i = 0; i < int(a.size()); ++i) {
        P p{W(a[i].x), W(a[i].y)};
        if (p.x == 0 && p.y == 0)
            continue;
        bool take = p.y < 0 || (p.y == 0 && p.x < 0);
        if (take)
            sum = sum + p;
        edges.push_back({take ? -p : p, i, take});
    }
    std::ranges::sort(edges, [](const Edge &a, const Edge &b) { return a.d.det(b.d) > 0; });
    // 扫过闵可夫斯基和的两条边链。只保存最佳步数，避免每次复制整个集合。
    W best = sum.norm2();
    int step = 0, at = 0;
    for (bool back : {false, true}) {
        for (const auto &e : edges) {
            sum = back ? sum - e.d : sum + e.d;
            ++step;
            if (auto d = sum.norm2(); d > best)
                best = d, at = step;
        }
    }
    int n = edges.size();
    std::vector<int> ids;
    for (int i = 0; i < n; ++i)
        if (edges[i].selected != (i < at && at <= i + n))
            ids.push_back(edges[i].id);
    return {best, ids};
}
}
