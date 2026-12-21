
// 圆与多边形交面积、圆覆盖面积、定半径圆最大覆盖点数。
// auto s = geo::circle_coverage(disks);  // s[k] 为至少覆盖 k 次的面积
// 非空时 s[1] 为并面积。恰好 k 次的面积用 s[k]-s[k+1]，最后一项直接取 s.back()。

// 圆的位置关系、公切线、反演及阿波罗尼斯问题。角度用弧度，涉及反演时基圆半径必须为正。

// 二维圆 Circle{center,r}，半径非负。contains 判断闭圆盘包含，intersection 求圆周交点。

// 直线、闭线段的相交与距离。Line 的两点必须不同，Segment 允许退化为点。

// 二维点与向量。整数坐标用 IPoint，浮点坐标用 Point，构造交点前可用 Point(p) 显式转换。
#include <algorithm>
#include <cassert>
#include <cmath>
#include <iostream>
#include <type_traits>
#include <vector>
#include <utility>
#include <cstdint>

namespace geo {
using Real = long double;
inline Real eps = 1e-12L;
// 整数点积、叉积和模平方先扩宽再乘。坐标加减仍用 T，需确保中间差值不溢出。
template <class T>
using Wide = std::conditional_t<std::is_floating_point_v<T>, Real,
                                std::conditional_t<std::is_integral_v<T>, __int128_t, T>>;
// 浮点数按绝对误差 eps 判零，整数精确比较。
template <class T> int sign(T x) {
    if constexpr (std::is_floating_point_v<T>)
        return (x > eps) - (x < -eps);
    return (x > 0) - (x < 0);
}

template <class T> struct Point2d {
    T x{}, y{};
    Point2d() = default;
    Point2d(T x, T y) : x(x), y(y) {}
    explicit operator Point2d<Real>() const { return {Real(x), Real(y)}; }
    // 字典序和相等判断均精确比较，保证排序和去重一致。浮点近似相等用 near。
    bool operator<(Point2d p) const { return x != p.x ? x < p.x : y < p.y; }
    bool operator==(Point2d p) const { return x == p.x && y == p.y; }
    bool operator!=(Point2d p) const { return !(*this == p); }
    Point2d operator+(Point2d p) const { return {x + p.x, y + p.y}; }
    Point2d operator-(Point2d p) const { return {x - p.x, y - p.y}; }
    Point2d operator-() const { return {-x, -y}; }
    Point2d operator*(T k) const { return {x * k, y * k}; }
    // 向量相乘按复数乘法计算。点积用 dot，二维叉积用 det。
    Point2d operator*(Point2d p) const { return {x * p.x - y * p.y, x * p.y + y * p.x}; }
    Point2d operator/(Point2d p) const { return (*this * Point2d{p.x, -p.y}) / T(p.norm2()); }
    Point2d operator/(T k) const {
        static_assert(std::is_floating_point_v<T>);
        return {x / k, y / k};
    }
    // 逆时针旋转 90 度。normalized 要求向量非零，rotate 的角度单位为弧度。
    Point2d rot90() const { return {-y, x}; }
    Wide<T> dot(Point2d p) const { return Wide<T>(x) * p.x + Wide<T>(y) * p.y; }
    Wide<T> det(Point2d p) const { return Wide<T>(x) * p.y - Wide<T>(y) * p.x; }
    Wide<T> norm2() const { return dot(*this); }
    Real norm() const { return std::sqrt(Real(norm2())); }
    Real arg() const { return std::atan2(Real(y), Real(x)); }
    Point2d<Real> normalized() const {
        assert(norm() > 0);
        return Point2d<Real>(*this) / norm();
    }
    Point2d<Real> rotate(Real angle) const {
        auto c = std::cos(angle), s = std::sin(angle);
        return {x * c - y * s, x * s + y * c};
    }
    friend std::istream &operator>>(std::istream &in, Point2d &p) { return in >> p.x >> p.y; }
    friend std::ostream &operator<<(std::ostream &out, Point2d p) {
        return out << p.x << ' ' << p.y;
    }
    // 成员接口复用本头文件的自由函数，返回值和边界约定一致。
    Real distance(Point2d<T> q) const;
    Real angle(Point2d<T> q) const;
    Real directed_angle(Point2d<T> q) const;
    int orient(Point2d<T> b, Point2d<T> c) const;
    int ccw(Point2d<T> b, Point2d<T> c) const;
};
using Point = Point2d<Real>;
using IPoint = Point2d<long long>;
template <class T> using Polygon = std::vector<Point2d<T>>;
// 判断 c 在有向直线 a→b 的哪一侧，左侧为 1，右侧为 -1，共线为 0。
template <class T> int orient(Point2d<T> a, Point2d<T> b, Point2d<T> c) {
    return sign((b - a).det(c - a));
}
template <class T> Real distance(Point2d<T> a, Point2d<T> b) { return (b - a).norm(); }
inline bool near(Point a, Point b) { return distance(a, b) <= eps; }

// 极角按 (-π, π] 排序，同向时短向量在前，零向量排在正 x 轴方向的最前面。
template <class T> bool argument_less(Point2d<T> a, Point2d<T> b) {
    auto group = [](Point2d<T> v) {
        return v.y < 0 ? 0 : v.y == 0 && v.x >= 0 ? 1 : v.y > 0 ? 2 : 3;
    };
    if (group(a) != group(b))
        return group(a) < group(b);
    return a.det(b) ? a.det(b) > 0 : a.norm2() < b.norm2();
}
template <class T> void sort_by_argument(Polygon<T> &p) {
    std::sort(p.begin(), p.end(), argument_less<T>);
}
inline constexpr Real pi = 3.141592653589793238462643383279502884L;
// 取绝对容差和相对容差中较大者，适合比较量级不同的浮点数。
inline bool almost_equal(Real a, Real b, Real rel = eps, Real absolute = eps) {
    return std::abs(a - b) <= std::max(absolute, rel * std::max(std::abs(a), std::abs(b)));
}
// 从非零向量 a 转到 b 的有向角，逆时针为正。angle 取其绝对值。
template <class T> Real directed_angle(Point2d<T> a, Point2d<T> b) {
    return std::atan2(Real(a.det(b)), Real(a.dot(b)));
}
template <class T> Real angle(Point2d<T> a, Point2d<T> b) { return std::abs(directed_angle(a, b)); }
// 五分类。左右同 orient，共线时在 a 后方为 2，越过 b 为 -2，在线段上为 0。要求 a != b。
template <class T> int ccw(Point2d<T> a, Point2d<T> b, Point2d<T> c) {
    if (int s = orient(a, b, c))
        return s;
    if (sign((b - a).dot(c - a)) < 0)
        return 2;
    return sign((c - a).norm2() - (b - a).norm2()) > 0 ? -2 : 0;
}
template <class T> Real Point2d<T>::distance(Point2d<T> q) const { return geo::distance(*this, q); }
template <class T> Real Point2d<T>::angle(Point2d<T> q) const { return geo::angle(*this, q); }
template <class T> Real Point2d<T>::directed_angle(Point2d<T> q) const {
    return geo::directed_angle(*this, q);
}
template <class T> int Point2d<T>::orient(Point2d<T> b, Point2d<T> c) const {
    return geo::orient(*this, b, c);
}
template <class T> int Point2d<T>::ccw(Point2d<T> b, Point2d<T> c) const {
    return geo::ccw(*this, b, c);
}
} // namespace geo

#include <optional>

namespace geo {
template <class T> struct Segment;
template <class T> struct Line {
    Point2d<T> a, b;
    // 成员接口复用本头文件的自由函数，返回值和边界约定一致。
    Point projection(Point2d<T> q) const;
    Point reflection(Point2d<T> q) const;
    Real distance(Point2d<T> q) const;
    Real distance(Line<T> q) const;
    bool parallel(Line<T> q) const;
    bool perpendicular(Line<T> q) const;
    std::optional<Point> intersection(Line<T> q) const;
    bool intersects(Segment<T> q) const;
    Polygon<Real> intersection(Segment<T> q) const;
};
template <class T> struct Segment {
    Point2d<T> a, b;
    // 成员接口复用本头文件的自由函数，返回值和边界约定一致。
    bool contains(Point2d<T> q) const;
    bool intersects(Segment<T> q) const;
    Polygon<Real> intersection(Segment<T> q) const;
    Real distance(Point2d<T> q) const;
    Real distance(Segment<T> q) const;
    Real length() const;
};

// 含两个端点。共线后通过点积判断 p 是否夹在两端之间。
template <class T> bool contains(Segment<T> s, Point2d<T> p) {
    if (s.a == s.b) {
        if constexpr (std::is_floating_point_v<T>)
            return distance(p, s.a) <= eps;
        else
            return p == s.a;
    }
    return !orient(s.a, s.b, p) && sign((p - s.a).dot(p - s.b)) <= 0;
}
// 用跨立试验判断严格相交，另查端点接触、重叠和退化线段。
template <class T> bool intersects(Segment<T> s, Segment<T> t) {
    int a = orient(s.a, s.b, t.a), b = orient(s.a, s.b, t.b);
    int c = orient(t.a, t.b, s.a), d = orient(t.a, t.b, s.b);
    return (a * b < 0 && c * d < 0) || (!a && contains(s, t.a)) || (!b && contains(s, t.b)) ||
           (!c && contains(t, s.a)) || (!d && contains(t, s.b));
}
// 两直线有唯一交点时返回浮点坐标，平行或重合时返回空。
template <class T> std::optional<Point> intersection(Line<T> s, Line<T> t) {
    auto u = s.b - s.a, v = t.b - t.a;
    auto d = u.det(v);
    if (!sign(d))
        return {};
    return Point(s.a) + Point(u) * (Real((t.a - s.a).det(v)) / d);
}
// 闭线段求交。返回空、单个交点，或重合区间按字典序排列的两个端点。
template <class T> Polygon<Real> intersection(Segment<T> s, Segment<T> t) {
    if (!intersects(s, t))
        return {};
    Polygon<T> ends;
    for (auto p : {s.a, s.b, t.a, t.b})
        if (contains(s, p) && contains(t, p))
            ends.push_back(p);
    if (ends.empty()) {
        auto p = intersection(Line<T>{s.a, s.b}, Line<T>{t.a, t.b});
        return p ? Polygon<Real>{*p} : Polygon<Real>{};
    }
    auto [a, b] = std::minmax_element(ends.begin(), ends.end());
    if (*a == *b)
        return {Point(*a)};
    return {Point(*a), Point(*b)};
}
// 求 p 在无限长直线上的垂足，投影参数可以超出 [0,1]。
template <class T> Point projection(Line<T> l, Point2d<T> p) {
    auto v = l.b - l.a;
    assert(v.norm2() > 0);
    return Point(l.a) + Point(v) * (Real(v.dot(p - l.a)) / v.norm2());
}
// 求 p 关于直线 l 的对称点。
template <class T> Point reflection(Line<T> l, Point2d<T> p) {
    return projection(l, p) * 2 - Point(p);
}
template <class T> Real distance(Line<T> l, Point2d<T> p) {
    auto v = l.b - l.a;
    assert(v.norm2() > 0);
    return std::abs(Real(v.det(p - l.a))) / v.norm();
}
// 垂足在线段外时，最近点是端点。
template <class T> Real distance(Segment<T> s, Point2d<T> p) {
    auto v = s.b - s.a;
    if (v.dot(p - s.a) <= 0)
        return distance(p, s.a);
    if (v.dot(p - s.b) >= 0)
        return distance(p, s.b);
    return distance(Line<T>{s.a, s.b}, p);
}
template <class T> Real distance(Segment<T> s, Segment<T> t) {
    if (intersects(s, t))
        return 0;
    return std::min({distance(s, t.a), distance(s, t.b), distance(t, s.a), distance(t, s.b)});
}
// 平行包含重合，垂直用方向向量的点积判断。
template <class T> bool parallel(Line<T> a, Line<T> b) { return !sign((a.b - a.a).det(b.b - b.a)); }
template <class T> bool perpendicular(Line<T> a, Line<T> b) {
    return !sign((a.b - a.a).dot(b.b - b.a));
}
template <class T> Real distance(Line<T> a, Line<T> b) {
    return parallel(a, b) ? distance(a, b.a) : 0;
}
template <class T> bool intersects(Line<T> l, Segment<T> s) {
    return orient(l.a, l.b, s.a) * orient(l.a, l.b, s.b) <= 0;
}
// 直线与闭线段求交，整段重合时返回线段两端。
template <class T> Polygon<Real> intersection(Line<T> l, Segment<T> s) {
    if (!intersects(l, s))
        return {};
    if (s.a == s.b)
        return {Point(s.a)};
    if (auto p = intersection(l, Line<T>{s.a, s.b}))
        return {*p};
    return {Point(s.a), Point(s.b)};
}

template <class T> Point Line<T>::projection(Point2d<T> q) const {
    return geo::projection(*this, q);
}
template <class T> Point Line<T>::reflection(Point2d<T> q) const {
    return geo::reflection(*this, q);
}
template <class T> Real Line<T>::distance(Point2d<T> q) const { return geo::distance(*this, q); }
template <class T> Real Line<T>::distance(Line<T> q) const { return geo::distance(*this, q); }
template <class T> bool Line<T>::parallel(Line<T> q) const { return geo::parallel(*this, q); }
template <class T> bool Line<T>::perpendicular(Line<T> q) const {
    return geo::perpendicular(*this, q);
}
template <class T> std::optional<Point> Line<T>::intersection(Line<T> q) const {
    return geo::intersection(*this, q);
}
template <class T> bool Line<T>::intersects(Segment<T> q) const {
    return geo::intersects(*this, q);
}
template <class T> Polygon<Real> Line<T>::intersection(Segment<T> q) const {
    return geo::intersection(*this, q);
}
template <class T> bool Segment<T>::contains(Point2d<T> q) const { return geo::contains(*this, q); }
template <class T> bool Segment<T>::intersects(Segment<T> q) const {
    return geo::intersects(*this, q);
}
template <class T> Polygon<Real> Segment<T>::intersection(Segment<T> q) const {
    return geo::intersection(*this, q);
}
template <class T> Real Segment<T>::distance(Point2d<T> q) const { return geo::distance(*this, q); }
template <class T> Real Segment<T>::distance(Segment<T> q) const { return geo::distance(*this, q); }
template <class T> Real Segment<T>::length() const { return geo::distance(a, b); }
} // namespace geo

namespace geo {
enum class CircleRelation { Separate, ExternalTouch, Cross, InternalTouch, Contained, Coincident };
struct Circle {
    Point center;
    Real r;
    // 成员接口复用本头文件的自由函数，返回值和边界约定一致。
    bool contains(Point q) const;
    int relation(Point q) const;
    int relation(Line<Real> q) const;
    CircleRelation relation(Circle q) const;
    Polygon<Real> intersection(Line<Real> q) const;
    Polygon<Real> intersection(Segment<Real> q) const;
    std::optional<Polygon<Real>> intersection(Circle q) const;
    Real overlap_area(Circle q) const;
    Polygon<Real> tangent_points(Point q) const;
};
inline bool contains(Circle c, Point p) { return distance(c.center, p) <= c.r + eps; }
// 先求垂足，再向直线两侧各移动半弦长。相切只返回一个点。
inline Polygon<Real> intersection(Circle c, Line<Real> l) {
    auto p = projection(l, c.center);
    auto d = distance(l, c.center);
    int s = sign(c.r - d);
    if (s < 0)
        return {};
    if (!s)
        return {p};
    auto v = (l.b - l.a).normalized() * std::sqrt((c.r - d) * (c.r + d));
    return {p - v, p + v};
}
// 圆周重合且有无穷多个交点时返回 nullopt。无交点返回有值的空数组。
inline std::optional<Polygon<Real>> intersection(Circle a, Circle b) {
    auto v = b.center - a.center;
    Real d = v.norm();
    if (!sign(d)) {
        if (sign(a.r - b.r))
            return Polygon<Real>{};
        if (a.r == 0 && b.r == 0)
            return Polygon<Real>{a.center};
        return std::nullopt;
    }
    if (sign(d - a.r - b.r) > 0 || sign(d - std::abs(a.r - b.r)) < 0)
        return Polygon<Real>{};
    Real x = (d + (a.r - b.r) * (a.r + b.r) / d) / 2;
    auto p = a.center + v * (x / d);
    if (!sign(d - a.r - b.r) || !sign(d - std::abs(a.r - b.r)))
        return Polygon<Real>{p};
    auto u = v.rot90() * (std::sqrt(std::max(0.L, (a.r - x) * (a.r + x))) / d);
    return Polygon<Real>{p - u, p + u};
}
// 求两圆盘的公共面积。先处理外离和包含，再相加两个弓形面积。
inline Real overlap_area(Circle a, Circle b) {
    Real d = distance(a.center, b.center), r = std::min(a.r, b.r), R = std::max(a.r, b.r);
    if (d >= r + R)
        return 0;
    if (d <= R - r)
        return std::acos(-1.L) * r * r;
    auto cap = [&](Real x, Real y) {
        Real t = std::acos(std::clamp((d * d + x * x - y * y) / (2 * d * x), -1.L, 1.L));
        return x * x * (t - std::sin(t) * std::cos(t));
    };
    return cap(r, R) + cap(R, r);
}
// 从点 p 向圆作切线，返回圆上的切点。正半径圆的内部点没有切点。
inline Polygon<Real> tangent_points(Circle c, Point p) {
    auto v = p - c.center;
    Real d = v.norm();
    if (sign(d - c.r) < 0)
        return {};
    if (!sign(d - c.r) || !c.r)
        return {c.center + v * (d ? c.r / d : 0)};
    auto u = v * (c.r / d);
    auto a = c.center + u * (c.r / d), b = u.rot90() * (std::sqrt((d - c.r) * (d + c.r)) / d);
    return {a - b, a + b};
}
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

inline bool Circle::contains(Point q) const { return geo::contains(*this, q); }
inline int Circle::relation(Point q) const { return geo::relation(*this, q); }
inline int Circle::relation(Line<Real> q) const { return geo::relation(*this, q); }
inline CircleRelation Circle::relation(Circle q) const { return geo::relation(*this, q); }
inline Polygon<Real> Circle::intersection(Line<Real> q) const {
    return geo::intersection(*this, q);
}
inline Polygon<Real> Circle::intersection(Segment<Real> q) const {
    return geo::intersection(*this, q);
}
inline std::optional<Polygon<Real>> Circle::intersection(Circle q) const {
    return geo::intersection(*this, q);
}
inline Real Circle::overlap_area(Circle q) const { return geo::overlap_area(*this, q); }
inline Polygon<Real> Circle::tangent_points(Point q) const { return geo::tangent_points(*this, q); }
} // namespace geo

#include <variant>
namespace geo {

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

namespace geo {

// 计算以圆心为首点、a 和 b 为另两点的三角形与圆盘的有向交面积。
inline Real signed_disk_triangle(Circle c, Point a, Point b) {
    Polygon<Real> path{a};
    auto d = b - a;
    if (d.norm2() == 0)
        return 0;
    for (auto p : intersection(c, Line<Real>{a, b}))
        if ((p - a).dot(p - b) < 0)
            path.push_back(p);
    path.push_back(b);
    Real sum = 0;
    // 按交点分段。段中点在圆内时累加三角形，否则累加扇形。
    for (size_t i = 1; i < path.size(); ++i) {
        auto u = path[i - 1] - c.center, v = path[i] - c.center;
        sum += ((u + v) / 2).norm() <= c.r ? u.det(v) / 2 : sector_area(c.r, directed_angle(u, v));
    }
    return sum;
}
// 简单多边形按有向边累加，最后取绝对值。凹多边形也适用，O(n)。
inline Real overlap_area(Circle c, const Polygon<Real> &p) {
    Real sum = 0;
    for (size_t i = 0; i < p.size(); ++i)
        sum += signed_disk_triangle(c, p[i], p[(i + 1) % p.size()]);
    return std::abs(sum);
}
namespace detail {
using Events = std::vector<std::pair<Real, int>>;
// 把跨越 -π 与 π 分界的弧拆到两端，count 记录扫描开始时已有的覆盖数。
inline void add_arc(Events &e, Real mid, Real half, int &count) {
    Real a = mid - half, b = mid + half;
    if (a < -pi) {
        a += 2 * pi;
        ++count;
    }
    if (b > pi) {
        b -= 2 * pi;
        ++count;
    }
    e.emplace_back(a, 1);
    e.emplace_back(b, -1);
}
} // namespace detail
// 逐圆做极角扫描，用格林公式累加每段圆弧对对应层面积的贡献。O(n² log n)。
inline std::vector<Real> circle_coverage(const std::vector<Circle> &disks) {
    std::vector<Real> area(disks.size() + 1);
    for (size_t i = 0; i < disks.size(); ++i) {
        auto a = disks[i];
        if (!a.r)
            continue;
        detail::Events events{{pi, 0}};
        int count = 1;
        for (size_t j = 0; j < disks.size(); ++j)
            if (i != j) {
                auto b = disks[j];
                auto v = b.center - a.center;
                Real d = v.norm();
                if (near(a.center, b.center) && !sign(a.r - b.r)) {
                    // 重合圆按下标依次分配到不同覆盖层，避免同一层重复积分。
                    count += j < i;
                    continue;
                }
                if (d + a.r <= b.r) {
                    ++count;
                    continue;
                }
                if (d >= a.r + b.r || d + b.r <= a.r)
                    continue;
                Real t = std::acos(
                    std::clamp((d * d + a.r * a.r - b.r * b.r) / (2 * d * a.r), -1.L, 1.L));
                detail::add_arc(events, v.arg(), t, count);
            }
        std::sort(events.begin(), events.end());
        Real prev = -pi;
        auto radial = [&](Real t) { return Point{std::cos(t), std::sin(t)} * a.r; };
        for (auto [t, delta] : events) {
            area[count] += sector_area(a.r, t - prev) + a.center.det(radial(t) - radial(prev)) / 2;
            count += delta;
            prev = t;
        }
    }
    return area;
}
inline Real circle_union_area(const std::vector<Circle> &c) {
    return c.empty() ? 0 : circle_coverage(c)[1];
}
// 用半径 r 的闭圆盘覆盖尽可能多的点。固定一个边界点 a，扫描圆心可行角度。
// 同角度先处理进入事件以计入边界，重复点按出现次数计算。O(n² log n)。
inline int maximum_circle_cover(const Polygon<Real> &p, Real r) {
    int best = 0;
    for (auto a : p) {
        detail::Events events;
        int count = 0;
        for (auto b : p) {
            auto v = b - a;
            Real d = v.norm();
            if (!d)
                ++count;
            else if (d <= 2 * r)
                detail::add_arc(events, v.arg(), std::acos(d / (2 * r)), count);
        }
        std::sort(events.begin(), events.end(), [](auto x, auto y) {
            return x.first != y.first ? x.first < y.first : x.second > y.second;
        });
        best = std::max(best, count);
        for (auto e : events) {
            count += e.second;
            best = std::max(best, count);
        }
    }
    return best;
}

} // namespace geo
