
// 整数输入的精确几何和浮点误差估计。精确运算使用带溢出检查的 128 位整数。
// auto p = geo::exact_intersection(l1,l2);  // l1、l2 为 Line<long long>
// 若 p 有值，p->x.num 和 p->x.den 分别是横坐标约分后的分子与正分母。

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
} // namespace detail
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

} // namespace geo
