#pragma once
// 圆的位置关系、公切线、反演及阿波罗尼斯问题。角度用弧度，涉及反演时基圆半径必须为正。
#include "circle.hpp"
#include <variant>
namespace geo {

enum class CircleRelation { Separate, ExternalTouch, Cross, InternalTouch, Contained, Coincident };
// 用圆心距与半径和、半径差的绝对值比较，区分外离、外切、相交、内切、内含和重合。
inline CircleRelation relation(Circle a, Circle b) {
    Real d = distance(a.center, b.center);
    int x = sign(d - a.r - b.r), y = sign(d - std::abs(a.r - b.r));
    using R = CircleRelation;
    if (!sign(d) && !y)
        return R::Coincident;
    return x > 0   ? R::Separate
           : !x    ? R::ExternalTouch
           : y > 0 ? R::Cross
           : !y    ? R::InternalTouch
                   : R::Contained;
}
// 点在圆内、圆上、圆外依次为 -1、0、1。直线对应相交、相切、外离。
inline int relation(Circle c, Point p) { return sign(distance(c.center, p) - c.r); }
inline int relation(Circle c, Line<Real> l) { return sign(distance(l, c.center) - c.r); }
// 求圆周和闭线段的交点，端点也计入。
inline Polygon<Real> intersection(Circle c, Segment<Real> s) {
    if (s.a == s.b)
        return relation(c, s.a) ? Polygon<Real>{} : Polygon<Real>{s.a};
    Polygon<Real> out;
    for (auto q : intersection(c, Line<Real>{s.a, s.b}))
        if (contains(s, q))
            out.push_back(q);
    return out;
}
// 按有向圆心角 t 计算扇形面积，减去三角形得到弓形面积。
inline Real sector_area(Real r, Real t) { return r * r * t / 2; }
inline Real circular_segment_area(Real r, Real t) { return sector_area(r, t - std::sin(t)); }
// 两圆公切线。重合时返回 nullopt，无公切线时返回空数组。
// 例如 if (auto ls = geo::common_tangents(a,b)) 可遍历 *ls 取得各条直线。
inline std::optional<std::vector<Line<Real>>> common_tangents(Circle a, Circle b) {
    std::vector<Line<Real>> out;
    auto v = b.center - a.center;
    Real d = v.norm();
    if (!sign(d)) {
        if (!sign(a.r - b.r))
            return {};
        return out;
    }
    // 两圆心到切线的有向距离同号时为外公切线，异号时为内公切线。
    for (int s : {1, -1}) {
        if (s < 0 && (!a.r || !b.r))
            continue;
        Real x = (a.r - s * b.r) / d;
        if (sign(std::abs(x) - 1) > 0)
            continue;
        Real y = std::sqrt(std::max(0.L, 1 - x * x));
        for (int t : {1, -1}) {
            auto u = (v * x + v.rot90() * (y * t)) / d;
            auto p = a.center + u * a.r;
            out.push_back({p, p + u.rot90()});
            if (!sign(y))
                break;
        }
    }
    return out;
}
// 反演点与原点位于从圆心出发的同一射线上，到圆心的距离乘积为 r²。p 不能是圆心。
inline Point invert(Circle c, Point p) {
    auto v = p - c.center;
    assert(v.norm2() > 0);
    return c.center + v * (c.r * c.r / v.norm2());
}
// 反演结果可能是圆或直线。可用 std::get_if<geo::Circle>(&result) 判断并取圆。
using GeneralCircle = std::variant<Line<Real>, Circle>;
// 第二个圆经过反演中心时映为直线，否则仍是圆。要求被反演圆半径为正。
inline GeneralCircle invert(Circle c, Circle a) {
    auto v = a.center - c.center;
    Real d = v.norm2() - a.r * a.r;
    if (!sign(d)) {
        auto p = c.center + v * (c.r * c.r / (2 * v.norm2()));
        return Line<Real>{p, p + v.rot90()};
    }
    Real k = c.r * c.r / d;
    return Circle{c.center + v * k, std::abs(k) * a.r};
}
// 过反演中心的直线保持不变，其余直线变为经过反演中心的圆。
inline GeneralCircle invert(Circle c, Line<Real> l) {
    auto p = projection(l, c.center);
    if (near(p, c.center))
        return l;
    auto q = invert(c, p);
    return Circle{(q + c.center) / 2, distance(q, c.center) / 2};
}
// 求距离比 |x-a| / |x-b| = k 的轨迹。要求 a != b 且 k > 0，k 为 1 时得到垂直平分线。
inline GeneralCircle apollonius_locus(Point a, Point b, Real k) {
    if (!sign(k - 1)) {
        auto p = (a + b) / 2;
        return Line<Real>{p, p + (b - a).rot90()};
    }
    return Circle{(a - b * (k * k)) / (1 - k * k), distance(a, b) * k / std::abs(1 - k * k)};
}
// 求与给定三圆相切的正半径圆，要求三圆心不共线。
// 例如 apollonius({a,0},{b,0},{c,0}) 给出过三点的圆。
inline std::vector<Circle> apollonius(Circle a, Circle b, Circle c) {
    std::vector<Circle> out;
    auto u = b.center - a.center, v = c.center - a.center;
    Real d = u.det(v);
    assert(d != 0);
    auto solve = [&](Real x, Real y) { return (u * y - v * x).rot90() / d; };
    auto p =
        solve((u.norm2() + a.r * a.r - b.r * b.r) / 2, (v.norm2() + a.r * a.r - c.r * c.r) / 2);
    // 枚举三个半径的符号以表示内切或外切。方程相减后圆心为 a.center+p+q*R，再解半径的一元二次方程。
    for (int mask = 0; mask < 8; ++mask) {
        Real r = mask & 1 ? -a.r : a.r, s = mask & 2 ? -b.r : b.r, t = mask & 4 ? -c.r : c.r;
        auto q = solve(r - s, r - t);
        Real A = q.norm2() - 1, B = p.dot(q) - r, C = p.norm2() - r * r, D = B * B - A * C;
        if (sign(D) < 0 || (!sign(A) && !sign(B)))
            continue;
        for (int i : {1, -1}) {
            Real R = sign(A) ? (-B + i * std::sqrt(std::max(0.L, D))) / A : -C / (2 * B);
            if (R <= eps)
                continue;
            Circle z{a.center + p + q * R, R};
            if (std::none_of(out.begin(), out.end(), [&](Circle x) {
                    return near(x.center, z.center) && almost_equal(x.r, R);
                }))
                out.push_back(z);
        }
    }
    return out;
}

} // namespace geo
