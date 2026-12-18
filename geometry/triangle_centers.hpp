#pragma once
// 三角形构造、中心和判定。除构造函数外，涉及中心或角度的接口都假设三角形非退化。
#include "triangle.hpp"
#include "polygon.hpp"
#include <array>
namespace geo {

template <class T> struct Triangle {
    Point2d<T> a, b, c;
    // 成员接口复用本头文件的自由函数，返回值和边界约定一致。
    Location locate(Point2d<T> q) const;
    std::optional<Circle> incircle() const;
    std::optional<Circle> circumcircle() const;
    Point centroid() const;
    Point orthocenter() const;
    Point fermat_point() const;
};
// 海伦公式，由三边求面积。
inline Real heron(Real a, Real b, Real c) {
    Real s = (a + b + c) / 2;
    return std::sqrt(std::max(0.L, s * (s - a) * (s - b) * (s - c)));
}
// 余弦定理求边 a 对应的角，结果为弧度。
inline Real cosine_angle(Real a, Real b, Real c) {
    return std::acos(std::clamp((b * b + c * c - a * a) / (2 * b * c), -1.L, 1.L));
}
// 已知边 a、对角 A 和另一角 B，用正弦定理求边 b。
inline Real sine_side(Real a, Real A, Real B) { return a * std::sin(B) / std::sin(A); }
// 按对边长 a、b、c 构造三角形，第一点在原点，第二点在正 x 轴上。无解时返回空。
inline std::optional<Triangle<Real>> from_sides(Real a, Real b, Real c) {
    if (a + b <= c || a + c <= b || b + c <= a)
        return {};
    return Triangle<Real>{{}, {c, 0}, Point{b, 0}.rotate(cosine_angle(a, b, c))};
}
// 三个顶点的算术平均为重心。
inline Point centroid(Triangle<Real> t) { return (t.a + t.b + t.c) / 3; }
// 利用欧拉线关系 H = 3G - 2O 求垂心。
inline Point orthocenter(Triangle<Real> t) {
    return centroid(t) * 3 - circumcircle(t.a, t.b, t.c).value().center * 2;
}
// 九点圆圆心为垂心与外心的中点。
inline Circle nine_point_circle(Triangle<Real> t) {
    auto c = circumcircle(t.a, t.b, t.c).value();
    return {(c.center + orthocenter(t)) / 2, c.r / 2};
}
// 返回与边 bc 及另两边延长线相切的旁切圆。
inline Circle excircle(Point a, Point b, Point c) {
    Real x = distance(b, c), y = distance(a, c), z = distance(a, b);
    return {(b * y + c * z - a * x) / (y + z - x), std::abs((b - a).det(c - a)) / (y + z - x)};
}
// 返回 q 对应三个顶点的重心坐标，权重之和为 1。可用于顶点属性插值。
inline std::array<Real, 3> barycentric(Triangle<Real> t, Point q) {
    auto [a, b, c] = t;
    Real d = (b - a).det(c - a);
    return {(b - q).det(c - q) / d, (c - q).det(a - q) / d, (a - q).det(b - q) / d};
}
template <class T> Location locate(Triangle<T> t, Point2d<T> p) {
    return locate(Polygon<T>{t.a, t.b, t.c}, p);
}
inline std::array<Real, 3> sorted_sides(Triangle<Real> t) {
    std::array<Real, 3> s{distance(t.a, t.b), distance(t.b, t.c), distance(t.a, t.c)};
    std::sort(s.begin(), s.end());
    return s;
}
// 按长度排序后比较边长比例，允许镜像。全等还要求最长边相等。
inline bool similar(Triangle<Real> a, Triangle<Real> b) {
    auto u = sorted_sides(a), v = sorted_sides(b);
    return almost_equal(u[0] / u[2], v[0] / v[2]) && almost_equal(u[1] / u[2], v[1] / v[2]);
}
inline bool congruent(Triangle<Real> a, Triangle<Real> b) {
    return similar(a, b) && almost_equal(sorted_sides(a)[2], sorted_sides(b)[2]);
}
// 费马点使到三个顶点的距离和最小。若有角至少 120° 就取该顶点，否则向外作等边三角形求交。
inline Point fermat_point(Triangle<Real> t) {
    auto [a, b, c] = t;
    for (int i = 0; i < 3; ++i) {
        if (angle(b - a, c - a) >= 2 * pi / 3)
            return a;
        std::swap(a, b);
        std::swap(b, c);
    }
    Real r = -orient(a, b, c) * pi / 3;
    return intersection(Line<Real>{c, a + (b - a).rotate(r)}, Line<Real>{a, b + (c - b).rotate(r)})
        .value();
}

template <class T> Location Triangle<T>::locate(Point2d<T> q) const {
    return geo::locate(*this, q);
}
template <class T> std::optional<Circle> Triangle<T>::incircle() const {
    return geo::incircle(Point(a), Point(b), Point(c));
}
template <class T> std::optional<Circle> Triangle<T>::circumcircle() const {
    return geo::circumcircle(Point(a), Point(b), Point(c));
}
template <class T> Point Triangle<T>::centroid() const {
    return geo::centroid(Triangle<Real>{Point(a), Point(b), Point(c)});
}
template <class T> Point Triangle<T>::orthocenter() const {
    return geo::orthocenter(Triangle<Real>{Point(a), Point(b), Point(c)});
}
template <class T> Point Triangle<T>::fermat_point() const {
    return geo::fermat_point(Triangle<Real>{Point(a), Point(b), Point(c)});
}
} // namespace geo
