#pragma once
// 空间直线、平面、三角形及球。Line3d 用两个不同点构造，Plane 用平面上一点和非零法向量构造。
// 例如 geo::Plane xy{{0,0,0},{0,0,1}}; auto foot = geo::projection(xy,p);
#include "point3d.hpp"
#include <optional>
namespace geo {

struct Line3d {
    Vec3 a, b;
    // 成员接口复用本头文件的自由函数，返回值和边界约定一致。
    Vec3 projection(Vec3 q) const;
    Real distance(Vec3 q) const;
    Real distance(Line3d q) const;
    std::pair<Vec3, Vec3> closest_points(Line3d q) const;
};
struct Plane {
    Vec3 point, normal;
    // 成员接口复用本头文件的自由函数，返回值和边界约定一致。
    Vec3 projection(Vec3 q) const;
    Vec3 reflection(Vec3 q) const;
    Real distance(Vec3 q) const;
    std::optional<Vec3> intersection(Line3d q) const;
    std::optional<Line3d> intersection(Plane q) const;
};
struct Triangle3d {
    Vec3 a, b, c;
    // 成员接口复用本头文件的自由函数，返回值和边界约定一致。
    Real area() const;
    std::optional<Vec3> ray_triangle(Vec3 origin, Vec3 direction) const;
};
// 交圆由圆心、所在平面的单位法向量和半径表示，半径为零表示相切。
struct Circle3d {
    Vec3 center, normal;
    Real r;
};
struct Sphere {
    Vec3 center;
    Real r;
    // 成员接口复用本头文件的自由函数，返回值和边界约定一致。
    Real volume() const;
    bool contains(Vec3 q) const;
    Real overlap_volume(Sphere q) const;
    std::optional<Circle3d> intersection(Sphere q) const;
    std::optional<Circle3d> intersection(Plane q) const;
};
// 求空间点到直线的垂足。
inline Vec3 projection(Line3d l, Vec3 p) {
    auto u = l.b - l.a;
    return l.a + u * (u.dot(p - l.a) / u.norm2());
}
// 减去点到平面的法向分量，得到垂足。镜像点等于两倍垂足坐标减去 p。
inline Vec3 projection(Plane l, Vec3 p) {
    return p - l.normal * (l.normal.dot(p - l.point) / l.normal.norm2());
}
inline Vec3 reflection(Plane l, Vec3 p) { return projection(l, p) * 2 - p; }
inline Real distance(Plane l, Vec3 p) {
    return std::abs(l.normal.dot(p - l.point)) / l.normal.norm();
}
inline Real distance(Line3d l, Vec3 p) { return distance(projection(l, p), p); }
// 求两条空间直线上的最近点对。异面时连接两点的线段为公垂线段，平行时固定第一条线的起点。
inline std::pair<Vec3, Vec3> closest_points(Line3d a, Line3d b) {
    auto u = a.b - a.a, v = b.b - b.a, n = u.cross(v);
    if (!sign(n.norm()))
        return {a.a, projection(b, a.a)};
    auto p = a.a + u * ((b.a - a.a).triple(v, n) / n.norm2());
    return {p, projection(b, p)};
}
inline Real distance(Line3d a, Line3d b) {
    auto [x, y] = closest_points(a, b);
    return distance(x, y);
}
// 平面和直线没有唯一交点时返回空。
inline std::optional<Vec3> intersection(Plane a, Line3d b) {
    auto v = b.b - b.a;
    Real d = v.dot(a.normal);
    if (!sign(d))
        return {};
    return b.a + v * (a.normal.dot(a.point - b.a) / d);
}
// 两平面的法向量叉积给出交线方向。平行或重合时返回空。
inline std::optional<Line3d> intersection(Plane a, Plane b) {
    auto n = a.normal.cross(b.normal);
    if (!sign(n.norm()))
        return {};
    auto p = a.point + n.cross(a.normal) * (b.normal.dot(b.point - a.point) / n.norm2());
    return Line3d{p, p + n};
}
inline Real area(Triangle3d t) { return (t.b - t.a).cross(t.c - t.a).norm() / 2; }
// 求射线 o+t*d (t≥0) 与三角形的交点，d 是方向向量。含边界，平行或共面返回空。
inline std::optional<Vec3> ray_triangle(Vec3 o, Vec3 d, Triangle3d t) {
    auto a = t.b - t.a, b = t.c - t.a, w = o - t.a;
    Real z = a.triple(d, b);
    if (!sign(z))
        return {};
    Real x = w.triple(d, b) / z, y = d.triple(w, a) / z, r = b.triple(w, a) / z;
    if (x < -eps || y < -eps || x + y > 1 + eps || r < -eps)
        return {};
    return o + d * r;
}
inline Real volume(Sphere s) { return 4 * pi * s.r * s.r * s.r / 3; }
// 球半径 r、球冠高 h，要求 0≤h≤2r。
inline Real cap_volume(Real r, Real h) { return pi * h * h * (r - h / 3); }
inline bool contains(Sphere s, Vec3 p) { return distance(s.center, p) <= s.r + eps; }
// 两球相交体积。先处理相离和包含，再沿交圆所在平面分成两个球冠。
inline Real overlap_volume(Sphere a, Sphere b) {
    Real d = distance(a.center, b.center);
    if (d >= a.r + b.r)
        return 0;
    if (d <= std::abs(a.r - b.r))
        return std::min(volume(a), volume(b));
    Real x = (d * d + a.r * a.r - b.r * b.r) / (2 * d);
    return cap_volume(a.r, a.r - x) + cap_volume(b.r, b.r - d + x);
}
// 球面交圆，不相交或两球面重合时返回空。
inline std::optional<Circle3d> intersection(Sphere a, Sphere b) {
    auto u = b.center - a.center;
    Real d = u.norm();
    if (!sign(d) || d > a.r + b.r + eps || d < std::abs(a.r - b.r) - eps)
        return {};
    Real x = (d * d + a.r * a.r - b.r * b.r) / (2 * d);
    return Circle3d{a.center + u * (x / d), u / d, std::sqrt(std::max(0.L, a.r * a.r - x * x))};
}
// 球面与平面的交圆，圆心是球心在平面上的投影。
inline std::optional<Circle3d> intersection(Sphere a, Plane b) {
    Real d = distance(b, a.center);
    if (d > a.r + eps)
        return {};
    return Circle3d{projection(b, a.center), b.normal.normalized(),
                    std::sqrt(std::max(0.L, a.r * a.r - d * d))};
}

inline Vec3 Line3d::projection(Vec3 q) const { return geo::projection(*this, q); }
inline Real Line3d::distance(Vec3 q) const { return geo::distance(*this, q); }
inline Real Line3d::distance(Line3d q) const { return geo::distance(*this, q); }
inline std::pair<Vec3, Vec3> Line3d::closest_points(Line3d q) const {
    return geo::closest_points(*this, q);
}
inline Vec3 Plane::projection(Vec3 q) const { return geo::projection(*this, q); }
inline Vec3 Plane::reflection(Vec3 q) const { return geo::reflection(*this, q); }
inline Real Plane::distance(Vec3 q) const { return geo::distance(*this, q); }
inline std::optional<Vec3> Plane::intersection(Line3d q) const {
    return geo::intersection(*this, q);
}
inline std::optional<Line3d> Plane::intersection(Plane q) const {
    return geo::intersection(*this, q);
}
inline Real Sphere::volume() const { return geo::volume(*this); }
inline bool Sphere::contains(Vec3 q) const { return geo::contains(*this, q); }
inline Real Sphere::overlap_volume(Sphere q) const { return geo::overlap_volume(*this, q); }
inline std::optional<Circle3d> Sphere::intersection(Sphere q) const {
    return geo::intersection(*this, q);
}
inline std::optional<Circle3d> Sphere::intersection(Plane q) const {
    return geo::intersection(*this, q);
}
inline Real Triangle3d::area() const { return geo::area(*this); }
inline std::optional<Vec3> Triangle3d::ray_triangle(Vec3 origin, Vec3 direction) const {
    return geo::ray_triangle(origin, direction, *this);
}
} // namespace geo
