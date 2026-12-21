#pragma once
// 多边形并面积和内部可见图。一般算法适合中小规模，输入全为逆时针凸多边形时优先用 convex_union_area。
#include "simple_polygon.hpp"
#include <queue>
namespace geo {

// 将所有顶点和边交点的横坐标作为分界。每一条带内并集截长是一次函数，
// 故中线截长乘条带宽度即为精确积分。总边数 E，最坏 O(E³ log E)。
inline Real polygon_union_area(const std::vector<Polygon<Real>> &polys) {
    std::vector<Segment<Real>> edges;
    std::vector<Real> x;
    for (auto &p : polys)
        for (size_t i = 0; i < p.size(); ++i) {
            edges.push_back({p[i], p[(i + 1) % p.size()]});
            x.push_back(p[i].x);
        }
    for (size_t i = 0; i < edges.size(); ++i)
        for (size_t j = 0; j < i; ++j)
            for (auto q : intersection(edges[i], edges[j]))
                x.push_back(q.x);
    std::sort(x.begin(), x.end());
    Real sum = 0;
    for (size_t k = 1; k < x.size(); ++k) {
        if (x[k] == x[k - 1])
            continue;
        Real m = (x[k] + x[k - 1]) / 2;
        std::vector<std::pair<Real, int>> events;
        for (auto &p : polys) {
            std::vector<Real> y;
            for (size_t i = 0; i < p.size(); ++i) {
                auto a = p[i], b = p[(i + 1) % p.size()];
                if ((a.x < m) != (b.x < m))
                    y.push_back(a.y + (b.y - a.y) * (m - a.x) / (b.x - a.x));
            }
            std::sort(y.begin(), y.end());
            for (size_t i = 0; i < y.size(); ++i)
                events.emplace_back(y[i], i % 2 ? -1 : 1);
        }
        std::sort(events.begin(), events.end());
        Real last = 0;
        int count = 0;
        for (auto [v, d] : events) {
            if (count)
                sum += (v - last) * (x[k] - x[k - 1]);
            count += d;
            last = v;
        }
    }
    return sum;
}
using VisibilityGraph = std::vector<std::vector<std::pair<int, Real>>>;
// 在含边界的简单多边形内部求最短路。a、b 均须在区域内，编号分别为 0 和 1。
// auto g = geo::visibility_graph(p,a,b); auto d = geo::shortest_path(g);
// 两点间整条线段都在区域内时连边，建图最坏 O(n⁴)。
inline VisibilityGraph visibility_graph(const Polygon<Real> &p, Point a, Point b) {
    Polygon<Real> v{a, b};
    v.insert(v.end(), p.begin(), p.end());
    VisibilityGraph g(v.size());
    for (int i = 0; i < int(v.size()); ++i)
        for (int j = 0; j < i; ++j) {
            Real d = distance(v[i], v[j]), len = 0;
            if (d)
                for (auto [l, r] : line_intervals(p, {v[i], v[j]}))
                    len += std::max(0.L, std::min(d, r) - std::max(0.L, l));
            if (almost_equal(len, d)) {
                g[i].emplace_back(j, d);
                g[j].emplace_back(i, d);
            }
        }
    return g;
}
// Dijkstra 求非负权图上的最短距离，不可达时返回正无穷。
inline Real shortest_path(const VisibilityGraph &g, int s = 0, int t = 1) {
    std::vector<Real> d(g.size(), INFINITY);
    using E = std::pair<Real, int>;
    std::priority_queue<E, std::vector<E>, std::greater<E>> q;
    q.emplace(d[s] = 0, s);
    while (!q.empty()) {
        auto [x, i] = q.top();
        q.pop();
        if (x > d[i])
            continue;
        for (auto [j, w] : g[i])
            if (x + w < d[j])
                q.emplace(d[j] = x + w, j);
    }
    return d[t];
}

// 逆时针凸多边形面积并。沿每条边积分未被其他多边形覆盖的部分，O(E² log E)。
inline Real convex_union_area(const std::vector<Polygon<Real>> &polys) {
    Real sum = 0;
    for (size_t i = 0; i < polys.size(); ++i) {
        auto &p = polys[i];
        for (size_t k = 0; k < p.size(); ++k) {
            Point a = p[k], b = p[(k + 1) % p.size()], d = b - a;
            // 把每个凸多边形覆盖当前边的部分表示为 [0,1] 上的参数区间。同向重合边只保留下标较小者。
            std::vector<std::pair<Real, Real>> cover;
            for (size_t j = 0; j < polys.size(); ++j)
                if (j != i && !polys[j].empty()) {
                    auto &q = polys[j];
                    Real lo = 0, hi = 1;
                    for (size_t t = 0; t < q.size(); ++t) {
                        Point x = q[t], u = q[(t + 1) % q.size()] - x;
                        Real r = u.det(x - a), v = u.det(d);
                        if (!sign(v)) {
                            if (sign(r) > 0 || (!sign(r) && u.dot(d) > 0 && i < j)) {
                                hi = 0;
                                break;
                            }
                        } else if (v > 0)
                            lo = std::max(lo, r / v);
                        else
                            hi = std::min(hi, r / v);
                    }
                    if (lo < hi)
                        cover.emplace_back(lo, hi);
                }
            std::sort(cover.begin(), cover.end());
            Real end = 0, len = 0;
            for (auto [l, r] : cover) {
                len += std::max(0.L, l - end);
                end = std::max(end, r);
            }
            sum += a.det(b) * (len + 1 - end);
        }
    }
    return std::abs(sum) / 2;
}
} // namespace geo
