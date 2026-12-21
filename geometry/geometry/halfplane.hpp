#pragma once
// 有向直线左侧为可行区域，包含边界。每条直线由两个不同的点给出。
// auto v = geo::polygon_to_halfplanes(h);  // h 为逆时针凸包
// v.push_back(geo::line_abc(1,0,-3));      // 另含 linear.hpp，增加 x >= 3
// auto region = geo::halfplane_region(v);  // 先看 type，再取 witness 或 vertices
#include "polygon.hpp"
#include "circle.hpp"
#include <deque>
#include <random>
namespace geo {

template <class T> using HalfPlane = Line<T>;
using Planes = std::vector<HalfPlane<Real>>;
inline bool direction_less(Point u, Point v) {
    auto half = [](Point a) { return a.y < 0 || (a.y == 0 && a.x < 0); };
    return half(u) != half(v) ? half(u) < half(v) : u.det(v) > 0;
}
inline bool plane_less(Line<Real> a, Line<Real> b) { return direction_less(a.b - a.a, b.b - b.a); }
// 将多边形各条非零边转化为有向直线。凹多边形取这些半平面的交得到多边形核。
template <class T> Planes polygon_to_halfplanes(const Polygon<T> &p) {
    Planes v;
    for (size_t i = 0; i < p.size(); ++i)
        if (p[i] != p[(i + 1) % p.size()])
            v.push_back({Point(p[i]), Point(p[(i + 1) % p.size()])});
    return v;
}
// 双端队列求有界交。空集和无界都返回空数组，需区分时用 halfplane_region。
// 默认 O(n log n)。按 plane_less 排好序后可传 ordered=true，降为 O(n)。
inline Polygon<Real> halfplane_intersection(Planes v, bool ordered = false) {
    if (!ordered)
        std::sort(v.begin(), v.end(), plane_less);
    // 同向平行线只保留左侧约束更严格的一条。
    Planes lines;
    for (auto l : v) {
        auto d = l.b - l.a;
        if (!lines.empty()) {
            auto last = lines.back();
            auto u = last.b - last.a;
            if (!sign(d.det(u)) && d.dot(u) > 0) {
                if (orient(last.a, last.b, l.a) > 0)
                    lines.back() = l;
                continue;
            }
        }
        lines.push_back(l);
    }
    std::deque<Line<Real>> q;
    auto outside = [](auto a, auto b, auto l) {
        auto x = intersection(a, b);
        return x && orient(l.a, l.b, *x) < 0;
    };
    // 若当前直线排除了队首或队尾的交点，就弹出相应边，直到两端都满足新约束。
    for (auto l : lines) {
        while (q.size() > 1 && outside(q[q.size() - 2], q.back(), l))
            q.pop_back();
        while (q.size() > 1 && outside(q[0], q[1], l))
            q.pop_front();
        if (!q.empty() && sign((q.back().b - q.back().a).det(l.b - l.a)) <= 0)
            return {};
        q.push_back(l);
    }
    // 队列闭合时首尾也要互相检查，删除不再贡献边界的直线。
    while (q.size() > 2 && outside(q[q.size() - 2], q.back(), q.front()))
        q.pop_back();
    while (q.size() > 2 && outside(q[0], q[1], q.back()))
        q.pop_front();
    if (q.size() < 3)
        return {};
    Polygon<Real> out;
    for (size_t i = 0; i < q.size(); ++i) {
        auto a = q[i], b = q[(i + 1) % q.size()];
        if (sign((a.b - a.a).det(b.b - b.a)) <= 0)
            return {};
        auto p = *intersection(a, b);
        if (out.empty() || !near(out.back(), p))
            out.push_back(p);
    }
    if (out.size() > 1 && near(out.front(), out.back()))
        out.pop_back();
    return out;
}
// 逆时针凸多边形的边已按极角循环有序，只需移动起点。
inline Planes ordered_planes(const Polygon<Real> &p) {
    auto v = polygon_to_halfplanes(p);
    std::rotate(v.begin(), std::min_element(v.begin(), v.end(), plane_less), v.end());
    return v;
}
// 归并两个正面积逆时针凸多边形的边，再求有序半平面交，O(n+m)。
inline Polygon<Real> convex_intersection_linear(const Polygon<Real> &a, const Polygon<Real> &b) {
    auto x = ordered_planes(a), y = ordered_planes(b);
    Planes v;
    std::merge(x.begin(), x.end(), y.begin(), y.end(), std::back_inserter(v), plane_less);
    return halfplane_intersection(v, true);
}
// 逆时针简单多边形的核，其中每个点都能看到多边形内的全部点。
inline Polygon<Real> polygon_kernel(const Polygon<Real> &p) {
    return halfplane_intersection(polygon_to_halfplanes(p));
}
// 正面积逆时针凸多边形最大内切圆。各边向内平移 r 后仍有公共点，则半径 r 可行。
// 二分半径，每轮 O(n)。返回近似圆心及半径。
inline Circle maximum_incircle(const Polygon<Real> &p, int iterations = 70) {
    auto v = ordered_planes(p);
    Circle ans{p[0], 0};
    Real hi = 0;
    for (auto x : p)
        hi = std::max(hi, distance(p[0], x));
    while (iterations--) {
        Real r = (hi + ans.r) / 2;
        auto shifted = v;
        for (auto &l : shifted) {
            auto u = (l.b - l.a).rot90().normalized() * r;
            l.a = l.a + u;
            l.b = l.b + u;
        }
        auto h = halfplane_intersection(shifted, true);
        if (h.empty())
            hi = r;
        else
            ans = {h[0], r};
    }
    return ans;
}

// 随机增量求可行点。若新约束排除了离原点最近的可行点，新最优点就在新边界上。
inline std::optional<Point> feasible_point(Planes v, unsigned seed = 42) {
    std::shuffle(v.begin(), v.end(), std::mt19937(seed));
    Point p{};
    for (size_t i = 0; i < v.size(); ++i) {
        auto [a, b] = v[i];
        if (orient(a, b, p) >= 0)
            continue;
        auto d = b - a;
        // 把边界写成 a+t*d，将之前所有约束化成对 t 的上下界。
        Real lo = -INFINITY, hi = INFINITY;
        for (size_t j = 0; j < i; ++j) {
            auto u = v[j].b - v[j].a;
            Real k = u.det(d), rhs = u.det(v[j].a - a);
            if (!sign(k)) {
                if (sign(rhs) > 0)
                    return {};
                continue;
            }
            if (k > 0)
                lo = std::max(lo, rhs / k);
            else
                hi = std::min(hi, rhs / k);
        }
        if (lo > hi + eps)
            return {};
        p = a + d * std::max(lo, std::min(hi, -a.dot(d) / d.norm2()));
    }
    return p;
}
enum class RegionType { Empty, Bounded, Unbounded };
struct HalfplaneRegion {
    RegionType type;
    std::optional<Point> witness;
    Polygon<Real> vertices;
};
// 空集没有可行点。无界时只给可行点，有界时另给顶点序列。
inline HalfplaneRegion halfplane_region(Planes v) {
    auto p = feasible_point(v);
    if (!p)
        return {RegionType::Empty, {}, {}};
    std::sort(v.begin(), v.end(), plane_less);
    // 方向间的最大空隙至少为 π 时，存在可以无限延伸的可行方向。
    Real gap = 2 * pi;
    if (!v.empty()) {
        gap = 0;
        auto arg = [](Line<Real> l) {
            Real a = (l.b - l.a).arg();
            return a < 0 ? a + 2 * pi : a;
        };
        for (size_t i = 0; i < v.size(); ++i)
            gap = std::max(gap, (i + 1 == v.size() ? arg(v.front()) + 2 * pi : arg(v[i + 1])) -
                                    arg(v[i]));
    }
    if (gap >= pi - eps)
        return {RegionType::Unbounded, p, {}};
    return {RegionType::Bounded, p, halfplane_intersection(v, true)};
}
} // namespace geo
