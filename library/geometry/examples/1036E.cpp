// 逐条加入线段。题目排除共线，只需扣掉已经出现过的整数交点。
// 同一个格点可能有多条旧线段经过，在当前线段内只扣一次。
// 整数输入的精确几何和浮点误差估计。精确运算使用带溢出检查的 128 位整数。
// auto p = geo::exact_intersection(l1,l2);  // l1、l2 为 Line<long long>
// 若 p 有值，p->x.num 和 p->x.den 分别是横坐标约分后的分子与正分母。
// 直线、闭线段的相交与距离。Line 的两点必须不同，Segment 允许退化为点。
// 二维点与向量。整数坐标用 IPoint，浮点坐标用 Point，构造交点前可用 Point(p) 显式转换。
#include <algorithm>
#include <cassert>
#include <cmath>
#include <compare>
#include <numbers>
#include <ranges>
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
    constexpr Point2d(T x, T y) : x(x), y(y) {}
    explicit operator Point2d<Real>() const { return {Real(x), Real(y)}; }
    // 字典序和相等判断均精确比较，保证排序和去重一致。浮点近似相等用 near。
    constexpr auto operator<=>(const Point2d &) const = default;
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
    constexpr Wide<T> dot(Point2d p) const { return Wide<T>(x) * p.x + Wide<T>(y) * p.y; }
    constexpr Wide<T> det(Point2d p) const { return Wide<T>(x) * p.y - Wide<T>(y) * p.x; }
    constexpr Wide<T> norm2() const { return dot(*this); }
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
    std::ranges::sort(p, argument_less<T>);
}
inline constexpr Real pi = std::numbers::pi_v<Real>;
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
}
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
}
#include <stdexcept>
#include <limits>
namespace geo {

// 中间结果超出有符号 128 位范围时抛出 std::overflow_error，包括约分前的乘积。
struct CheckedInt {
    using I = __int128_t;
    I v;
    CheckedInt(I x = 0) : v(x) {}
    static CheckedInt check(bool overflow, const I &x) {
        if (overflow)
            throw std::overflow_error("geometry determinant");
        return x;
    }
    CheckedInt operator+(CheckedInt b) const {
        I x;
        bool bad = __builtin_add_overflow(v, b.v, &x);
        return check(bad, x);
    }
    CheckedInt operator-(CheckedInt b) const {
        I x;
        bool bad = __builtin_sub_overflow(v, b.v, &x);
        return check(bad, x);
    }
    CheckedInt operator*(CheckedInt b) const {
        I x;
        bool bad = __builtin_mul_overflow(v, b.v, &x);
        return check(bad, x);
    }
};
// 分母统一为正，零分母抛出 std::domain_error。
struct Rational {
    using I = __int128_t;
    I num, den;
    Rational(I n = 0, I d = 1) {
        if (!d)
            throw std::domain_error("zero denominator");
        if (d < 0) {
            d = (CheckedInt(0) - d).v;
            n = (CheckedInt(0) - n).v;
        }
        I a = d, b = n % d;
        if (b < 0)
            b = -b;
        while (b) {
            I r = a % b;
            a = b;
            b = r;
        }
        num = n / a;
        den = d / a;
    }
    explicit operator Real() const { return Real(num) / den; }
    Rational operator+(Rational b) const {
        return {(CheckedInt(num) * b.den + CheckedInt(den) * b.num).v, (CheckedInt(den) * b.den).v};
    }
    Rational operator-(Rational b) const {
        return {(CheckedInt(num) * b.den - CheckedInt(den) * b.num).v, (CheckedInt(den) * b.den).v};
    }
    Rational operator*(Rational b) const {
        return {(CheckedInt(num) * b.num).v, (CheckedInt(den) * b.den).v};
    }
    Rational operator/(Rational b) const { return *this * Rational(b.den, b.num); }
    bool operator==(Rational b) const { return num == b.num && den == b.den; }
    bool operator!=(Rational b) const { return !(*this == b); }
    bool operator<(Rational b) const {
        return (CheckedInt(num) * b.den).v < (CheckedInt(b.num) * den).v;
    }
};
inline int sign(Rational x) { return sign(x.num); }
using RationalPoint = Point2d<Rational>;
namespace detail {
struct ExactVector {
    CheckedInt x, y;
    ExactVector(IPoint a, IPoint b) : x(CheckedInt(a.x) - b.x), y(CheckedInt(a.y) - b.y) {}
    CheckedInt det(ExactVector b) const { return x * b.y - y * b.x; }
    CheckedInt norm2() const { return x * x + y * y; }
};
}
// 先扩宽坐标再相减，返回值约定与 orient 相同。
inline int exact_orient(IPoint a, IPoint b, IPoint c) {
    return sign(detail::ExactVector(b, a).det({c, a}).v);
}
// 要求 a,b,c 不共线。p 在外接圆内部、圆上、外部分别返回 1、0、-1，不受顶点方向影响。
inline int incircle_sign(IPoint a, IPoint b, IPoint c, IPoint p) {
    detail::ExactVector u(a, p), v(b, p), w(c, p);
    return exact_orient(a, b, c) *
           sign((u.norm2() * v.det(w) + v.norm2() * w.det(u) + w.norm2() * u.det(v)).v);
}
// 两直线交点保留为有理数。平行或重合时返回空。
inline std::optional<RationalPoint> exact_intersection(Line<long long> a, Line<long long> b) {
    detail::ExactVector u(a.b, a.a), v(b.b, b.a), w(b.a, a.a);
    auto d = u.det(v), t = w.det(v);
    if (!d.v)
        return {};
    return RationalPoint{{(d * a.a.x + t * u.x).v, d.v}, {(d * a.a.y + t * u.y).v, d.v}};
}
// 记录浮点估计值及绝对误差，支持四则运算。假设无上溢和下溢，误差估计仅供判断精度。
struct Measured {
    Real value, error;
    Measured(Real x, Real e = 0) : value(x), error(e) {}
    static Measured result(Real x, Real e) {
        return {x, e + (std::abs(x) + e) * 8 * std::numeric_limits<Real>::epsilon()};
    }
    Measured operator+(Measured b) const { return result(value + b.value, error + b.error); }
    Measured operator-(Measured b) const { return result(value - b.value, error + b.error); }
    Measured operator*(Measured b) const {
        return result(value * b.value,
                      std::abs(value) * b.error + std::abs(b.value) * error + error * b.error);
    }
    Measured operator/(Measured b) const {
        if (std::abs(b.value) <= b.error)
            throw std::domain_error("uncertain denominator");
        Real q = value / b.value;
        return result(q, (error + std::abs(q) * b.error) / (std::abs(b.value) - b.error));
    }
    // 误差范围包含零时符号不确定，返回空，调用方可改用精确计算。
    std::optional<int> certain_sign() const {
        if (std::abs(value) <= error)
            return {};
        return (value > 0) - (value < 0);
    }
};


// 二维点附带绝对误差。叉积符号不确定时，请用原始整数坐标重新判定。
struct MeasuredPoint {
    Measured x, y;
    MeasuredPoint operator+(MeasuredPoint p) const { return {x+p.x, y+p.y}; }
    MeasuredPoint operator-(MeasuredPoint p) const { return {x-p.x, y-p.y}; }
    MeasuredPoint operator*(MeasuredPoint p) const { return {x*p.x-y*p.y, x*p.y+y*p.x}; }
    MeasuredPoint conj() const { return {x, Measured(0)-y}; }
    Measured dot(MeasuredPoint p) const { return x*p.x+y*p.y; }
    Measured cross(MeasuredPoint p) const { return x*p.y-y*p.x; }
    MeasuredPoint operator/(MeasuredPoint p) const {
        auto z = *this * p.conj();
        auto d = p.dot(p);
        return {z.x/d, z.y/d};
    }
};
}
// 简单多边形工具。顶点按边界顺序给出，首尾不重复。格点计数要求整数坐标。
// 三角形构造、中心和判定。除构造函数外，涉及中心或角度的接口都假设三角形非退化。
// 三角形外接圆和内切圆。三点共线时返回空，调用前可用 if (auto c = circumcircle(a,b,c0)) 检查。
// 二维圆 Circle{center,r}，半径非负。contains 判断闭圆盘包含，intersection 求圆周交点。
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
        return pi * r * r;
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
}
namespace geo {
// 平移到 a 为原点，联立两条垂直平分线求外心。接近共线时结果对误差敏感。
inline std::optional<Circle> circumcircle(Point a, Point b, Point c) {
    auto u = b - a, v = c - a;
    Real d = u.det(v);
    if (d == 0)
        return {};
    auto w = (u * v.norm2() - v * u.norm2()).rot90() / (2 * d);
    return Circle{a + w, w.norm()};
}
// 按各顶点对边长加权得到内心，半径为二倍面积除以周长。
inline std::optional<Circle> incircle(Point a, Point b, Point c) {
    if (!orient(a, b, c))
        return {};
    Real x = distance(b, c), y = distance(c, a), z = distance(a, b);
    return Circle{(a * x + b * y + c * z) / (x + y + z),
                  std::abs((b - a).det(c - a)) / (x + y + z)};
}
}
// 多边形顶点沿边界依次给出，末尾不重复首点。除凸裁剪外，各接口均可用于凹简单多边形。
namespace geo {
enum class Location { Outside, Boundary, Inside };
// 有符号二倍面积，逆时针为正。以首点为原点做三角形面积的代数和。
template <class T> Wide<T> area2(const Polygon<T> &p) {
    Wide<T> sum = 0;
    for (size_t i = 1; i + 1 < p.size(); ++i)
        sum += (p[i] - p[0]).det(p[i + 1] - p[0]);
    return sum;
}
template <class T> Real area(const Polygon<T> &p) { return std::abs(Real(area2(p))) / 2; }
// 按有向面积加权求均匀薄片的重心，面积为零时返回空。
template <class T> std::optional<Point> centroid(const Polygon<T> &p) {
    auto s = area2(p);
    if (!sign(s))
        return {};
    Point g;
    for (size_t i = 1; i + 1 < p.size(); ++i) {
        auto a = p[i] - p[0], b = p[i + 1] - p[0];
        g = g + (Point(a) + Point(b)) * a.det(b);
    }
    return Point(p[0]) + g / (3.L * s);
}
// 射线法 O(n)。先判断边界，再用左闭右开的纵坐标区间避免顶点被重复计数。
template <class T> Location locate(const Polygon<T> &p, Point2d<T> q) {
    bool in = false;
    for (size_t i = 0; i < p.size(); ++i) {
        auto a = p[i], b = p[(i + 1) % p.size()];
        if (contains(Segment<T>{a, b}, q))
            return Location::Boundary;
        if (a.y > b.y)
            std::swap(a, b);
        if (a.y <= q.y && q.y < b.y && orient(a, b, q) > 0)
            in = !in;
    }
    return in ? Location::Inside : Location::Outside;
}
// O(n) 保留凸多边形在有向直线 l 左侧及线上的部分。结果可以是空集、点或线段。
template <class T> Polygon<Real> convex_cut(const Polygon<T> &p, Line<T> l) {
    Polygon<Real> out;
    for (size_t i = 0; i < p.size(); ++i) {
        auto a = p[i], b = p[(i + 1) % p.size()];
        int x = orient(l.a, l.b, a), y = orient(l.a, l.b, b);
        if (x >= 0)
            out.push_back(Point(a));
        if (x * y < 0) {
            auto q = intersection(l, Line<T>{a, b});
            if (q && (out.empty() || !near(out.back(), *q)))
                out.push_back(*q);
        }
    }
    if (out.size() > 1 && near(out.front(), out.back()))
        out.pop_back();
    return out;
}

// 按 clip 的每条边依次裁剪 region。clip 须逆时针且面积非零。
// 若两者都是正面积凸多边形，可用 halfplane.hpp 中的 convex_intersection_linear 加速。
inline Polygon<Real> convex_intersection(Polygon<Real> region, const Polygon<Real> &clip) {
    assert(area2(clip) > 0);
    for (size_t i = 0; i < clip.size() && !region.empty(); ++i) {
        region = convex_cut(region, Line<Real>{clip[i], clip[(i + 1) % clip.size()]});
    }
    return region;
}
}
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
    std::ranges::sort(s);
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
}
// 补充直线的一般式、平分线和射线。射线从 a 出发经过 b，要求 a != b。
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
}
#include <numeric>
namespace geo {

// 周长包含最后一点回到首点的边。
template <class T> Real perimeter(const Polygon<T> &p) {
    Real sum = 0;
    for (size_t i = 0; i < p.size(); ++i)
        sum += distance(p[i], p[(i + 1) % p.size()]);
    return sum;
}
// 假设输入简单。strict=true 时不允许连续三点共线。
template <class T> bool is_convex(const Polygon<T> &p, bool strict = false) {
    int s = sign(area2(p));
    if (!s)
        return false;
    for (size_t i = 0; i < p.size(); ++i)
        if (orient(p[i], p[(i + 1) % p.size()], p[(i + 2) % p.size()]) * s < int(strict))
            return false;
    return true;
}
// O(n²) 检查非相邻边相交、相邻边折返和零长度边。
template <class T> bool is_simple(const Polygon<T> &p) {
    int n = p.size();
    if (n < 3)
        return false;
    for (int i = 0; i < n; ++i) {
        auto a = p[i], b = p[(i + 1) % n], c = p[(i + 2) % n];
        if (a == b || (!orient(a, b, c) && (a - b).dot(c - b) > 0))
            return false;
        for (int j = i + 2; j < n; ++j)
            if ((i || j != n - 1) && intersects(Segment<T>{a, b}, Segment<T>{p[j], p[(j + 1) % n]}))
                return false;
    }
    return true;
}
// 线段上的格点数，包含两端。重合端点只算一次。
inline long long lattice_points(IPoint a, IPoint b) { return std::gcd(b.x - a.x, b.y - a.y) + 1; }
// Pick 定理。auto [inside,boundary] = geo::pick(p) 分别给出内部、边界格点数。
inline std::pair<__int128_t, __int128_t> pick(const Polygon<long long> &p) {
    __int128_t b = 0, s = area2(p);
    for (size_t i = 0; i < p.size(); ++i)
        b += lattice_points(p[i], p[(i + 1) % p.size()]) - 1;
    return {((s < 0 ? -s : s) - b + 2) / 2, b};
}
// 耳切法 O(n²)。对无孔简单多边形输出 n-2 个三角形，元素为三个原始下标。
// 可用 for (auto [i,j,k] : geo::triangulate(p)) 依次读取三角形 p[i],p[j],p[k]。
template <class T> std::vector<std::array<int, 3>> triangulate(const Polygon<T> &p) {
    int n = p.size(), s = sign(area2(p));
    assert(s);
    std::vector<int> l(n), r(n), count(n);
    for (int i = 0; i < n; ++i) {
        l[i] = (i + n - 1) % n;
        r[i] = (i + 1) % n;
    }
    auto inside = [&](int i, int j) {
        if (j == i || j == l[i] || j == r[i])
            return false;
        auto a = p[l[i]], b = p[i], c = p[r[i]], q = p[j];
        return orient(a, b, q) * s >= 0 && orient(b, c, q) * s >= 0 && orient(c, a, q) * s >= 0;
    };
    // 缓存每个候选耳内或边界上的其他顶点数。删除耳后仅需重算相邻两项。
    auto update = [&](int i) {
        count[i] = 0;
        for (int j = 0; j < n; ++j)
            if (l[j] >= 0)
                count[i] += inside(i, j);
    };
    for (int i = 0; i < n; ++i)
        update(i);
    std::vector<std::array<int, 3>> out;
    for (int k = n; k > 2; --k) {
        int i = 0;
        while (i < n && (l[i] < 0 || count[i] || orient(p[l[i]], p[i], p[r[i]]) != s))
            ++i;
        if (i == n)
            return {};
        int a = l[i], b = r[i];
        out.push_back({a, i, b});
        for (int j = 0; j < n; ++j)
            if (l[j] >= 0)
                count[j] -= inside(j, i);
        r[a] = b;
        l[b] = a;
        l[i] = -1;
        update(a);
        update(b);
    }
    return out;
}
// 直线与多边形的交段。参数为从 line.a 沿单位方向量取的有向距离，可能为负。
// 按交点切分后用中点测试，包含重合边，不输出孤立接触点。O(n²)。
inline std::vector<std::pair<Real, Real>> line_intervals(const Polygon<Real> &p, Line<Real> line) {
    auto u = (line.b - line.a).normalized();
    std::vector<Real> xs;
    for (size_t i = 0; i < p.size(); ++i)
        for (auto q : intersection(line, Segment<Real>{p[i], p[(i + 1) % p.size()]}))
            xs.push_back((q - line.a).dot(u));
    std::ranges::sort(xs);
    std::vector<std::pair<Real, Real>> out;
    for (size_t i = 1; i < xs.size(); ++i) {
        Real a = xs[i - 1], b = xs[i];
        if (a < b && locate(p, line.a + u * ((a + b) / 2)) != Location::Outside)
            out.emplace_back(a, b);
    }
    return out;
}
// 累加所有交段的实际长度。
inline Real intersection_length(const Polygon<Real> &p, Line<Real> line) {
    Real sum = 0;
    for (auto x : line_intervals(p, line))
        sum += x.second - x.first;
    return sum;
}

}
#include <set>
int main() {
    int n;
    std::cin >> n;
    std::vector<geo::Segment<long long>> s(n);
    long long ans = 0;
    for (int i = 0; i < n; ++i) {
        auto &a = s[i];
        std::cin >> a.a >> a.b;
        ans += geo::lattice_points(a.a, a.b);
        std::set<geo::IPoint> seen;
        for (int j = 0; j < i; ++j) {
            auto b = s[j];
            if (!geo::intersects(a, b))
                continue;
            auto p = geo::exact_intersection({a.a, a.b}, {b.a, b.b});
            if (p && p->x.den == 1 && p->y.den == 1)
                seen.emplace(static_cast<long long>(p->x.num), static_cast<long long>(p->y.num));
        }
        ans -= static_cast<long long>(seen.size());
    }
    std::cout << ans << '\n';
}
