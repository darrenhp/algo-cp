#pragma once
// 补充直线的一般式、平分线和射线。射线从 a 出发经过 b，要求 a != b。
#include "line.hpp"
namespace geo {

template <class T> bool collinear(Point2d<T> a, Point2d<T> b, Point2d<T> c) {
    return !orient(a, b, c);
}
// 由 ax + by + c = 0 构造有向直线，左侧满足 ax + by + c >= 0。a、b 不同时为零。
inline Line<Real> line_abc(Real a, Real b, Real c) {
    Point n{a, b};
    auto p = n * (-c / n.norm2());
    return {p, p - n.rot90()};
}
// 线段 ab 的垂直平分线，要求端点不同。
inline Line<Real> perpendicular_bisector(Point a, Point b) {
    auto m = (a + b) / 2;
    return {m, m + (b - a).rot90()};
}
// 角 aob 的内角平分线，顶点 o 必须与两端点不同。平角时取 oa 的左法线。
inline Line<Real> angle_bisector(Point a, Point o, Point b) {
    auto u = (a - o).normalized(), v = (b - o).normalized();
    return {o, o + (near(u, -v) ? u.rot90() : u + v)};
}
template <class T> struct Ray {
    Point2d<T> a, b;
    // 成员接口复用本头文件的自由函数，返回值和边界约定一致。
    bool contains(Point2d<T> q) const;
    Polygon<Real> intersection(Segment<T> q) const;
    Real distance(Point2d<T> q) const;
    Real distance(Segment<T> q) const;
    Real distance(Ray<T> q) const;
    bool intersects(Segment<T> q) const;
    bool intersects(Ray<T> q) const;
};
template <class T> bool contains(Ray<T> r, Point2d<T> p) {
    return !orient(r.a, r.b, p) && sign((r.b - r.a).dot(p - r.a)) >= 0;
}
template <class T> Real distance(Ray<T> r, Point2d<T> p) {
    return (r.b - r.a).dot(p - r.a) <= 0 ? distance(p, r.a) : distance(Line<T>{r.a, r.b}, p);
}
// 非平行时用叉积符号检查两条射线的交点参数是否都非负，避免除法。
template <class T> bool intersects(Ray<T> r, Ray<T> s) {
    auto u = r.b - r.a, v = s.b - s.a, w = s.a - r.a;
    int d = sign(u.det(v));
    return d ? sign(w.det(v)) * d >= 0 && sign(w.det(u)) * d >= 0
             : contains(r, s.a) || contains(s, r.a);
}
template <class T> bool intersects(Ray<T> r, Segment<T> s) {
    return intersects(Line<T>{r.a, r.b}, s) &&
           (s.a == s.b ? contains(r, s.a)
                       : intersects(r, Ray<T>{s.a, s.b}) && intersects(r, Ray<T>{s.b, s.a}));
}
template <class T> Real distance(Ray<T> r, Ray<T> s) {
    return intersects(r, s) ? 0 : std::min(distance(r, s.a), distance(s, r.a));
}
template <class T> Real distance(Ray<T> r, Segment<T> s) {
    return intersects(r, s) ? 0 : std::min({distance(r, s.a), distance(r, s.b), distance(s, r.a)});
}

template <class T> bool intersects(Line<T> l, Ray<T> r) {
    int a = orient(l.a, l.b, r.a), d = sign((l.b - l.a).det(r.b - r.a));
    return !a || a * d < 0;
}
template <class T> Real distance(Line<T> l, Ray<T> r) {
    return intersects(l, r) ? 0 : distance(l, r.a);
}
// 射线与线段求交，重叠部分按原线段的方向返回端点。
template <class T> Polygon<Real> intersection(Ray<T> r, Segment<T> s) {
    if (!intersects(r, s))
        return {};
    if (auto p = intersection(Line<T>{r.a, r.b}, Line<T>{s.a, s.b}))
        return {*p};
    Point a = Point(contains(r, s.a) ? s.a : r.a), b = Point(contains(r, s.b) ? s.b : r.a);
    return a == b ? Polygon<Real>{a} : Polygon<Real>{a, b};
}
template <class T> bool Ray<T>::contains(Point2d<T> q) const { return geo::contains(*this, q); }
template <class T> Polygon<Real> Ray<T>::intersection(Segment<T> q) const {
    return geo::intersection(*this, q);
}
template <class T> Real Ray<T>::distance(Point2d<T> q) const { return geo::distance(*this, q); }
template <class T> Real Ray<T>::distance(Segment<T> q) const { return geo::distance(*this, q); }
template <class T> Real Ray<T>::distance(Ray<T> q) const { return geo::distance(*this, q); }
template <class T> bool Ray<T>::intersects(Segment<T> q) const { return geo::intersects(*this, q); }
template <class T> bool Ray<T>::intersects(Ray<T> q) const { return geo::intersects(*this, q); }
} // namespace geo
