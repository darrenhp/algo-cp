#pragma once
#include "static_top_tree.hpp"
#include <algorithm>
#include <limits>

// 固定树上动态维护启用点之间的最大距离。参考并致谢 ei1333/library/structure/dynamic-tree/diameter.hpp。
namespace cp {
// 交给 StaticTopTreeDP 使用。顶点和边编号从 0 开始，边按插入顺序编号。
// 改 active[u] 后调用 update_vertex(u)，改 weight[i] 后调用 update_edge(i)。
// 边权可负，允许同一点作为两端，无启用点时 diameter 为 −1。所有路径和须在 long long 内且大于最低值。
struct ActiveDiameter {
    using I = long long;
    static constexpr I none = std::numeric_limits<I>::lowest();
    struct Point {
        I arm = none, diameter = -1;
    };
    struct Path {
        I length = 0, first = none, last = none, diameter = -1;
    };
    std::vector<bool> active;
    std::vector<I> weight;
    explicit ActiveDiameter(std::vector<I> edges, bool enabled = true)
        : active(edges.size() + 1, enabled), weight(std::move(edges)) {}

    static I plus(I a, I b) { return a == none || b == none ? none : a + b; }
    // 合并同一连接点的两组分支，跨分支路径只用各自最长的一条臂。
    Point rake(Point a, Point b) const {
        return {std::max(a.arm, b.arm), std::max({a.diameter, b.diameter, plus(a.arm, b.arm)})};
    }
    Point add_edge(Path p, int e) const { return {plus(weight[e], p.first), p.diameter}; }
    Path add_vertex(Point p, int u) const {
        if (active[u])
            p = rake(p, {0, 0});
        return {0, p.arm, p.arm, p.diameter};
    }
    Path vertex(int u) const { return add_vertex({}, u); }
    // 串接主链，分别维护从两端到启用点的最大距离。
    Path compress(Path a, Path b, int e) const {
        I w = weight[e];
        return {a.length + w + b.length, std::max(a.first, plus(a.length + w, b.first)),
                std::max(b.last, plus(w + b.length, a.last)),
                std::max({a.diameter, b.diameter, plus(plus(a.last, w), b.first)})};
    }
};
} // namespace cp
