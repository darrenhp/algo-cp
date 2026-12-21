// 固定最近蓝点 b，最优半径等于圆心到 b 的距离。圆内有红点 r 等价于
// 圆心在垂直平分线的 r 侧（含边界）。裁剪后距离是凸函数，最大值在顶点取得。
#include <numeric>
// Andrew 单调链凸包。散点无需预排序，默认输出可直接用于旋转卡壳和凸包二分。
// 多边形顶点沿边界依次给出，末尾不重复首点。除凸裁剪外，各接口均可用于凹简单多边形。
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
namespace geo {
// O(n log n) 排序去重，逆时针输出，起点为字典序最小点。
// keep_collinear 保留边上的共线中间点。全共线时默认仅留两端，开启后按字典序返回。
template <class T> Polygon<T> convex_hull(Polygon<T> p, bool keep_collinear = false) {
    std::ranges::sort(p);
    p.erase(std::unique(p.begin(), p.end()), p.end());
    if (p.size() < 3)
        return p;
    if (keep_collinear &&
        std::ranges::all_of(p, [&](auto q) { return !orient(p.front(), p.back(), q); }))
        return p;
    Polygon<T> h;
    // 两个方向各扫一遍，分别构造下链和上链。每次去掉末点，交给另一条链输出。
    auto chain = [&](auto &&points) {
        auto start = h.size();
        for (auto q : points) {
            while (h.size() >= start + 2 &&
                   orient(h[h.size() - 2], h.back(), q) <= (keep_collinear ? -1 : 0))
                h.pop_back();
            h.push_back(q);
        }
        h.pop_back();
    };
    chain(p);
    chain(p | std::views::reverse);
    return h;
}
// 直接接受点视图或数组，按输入顺序一次收集，传入 Polygon 时仍使用原有按值重载。
template <std::ranges::input_range R>
    requires (!std::same_as<std::remove_cvref_t<R>, std::vector<std::ranges::range_value_t<R>>>)
auto convex_hull(R &&points, bool keep_collinear = false) {
    return convex_hull(std::ranges::to<std::vector>(points), keep_collinear);
}
// 对默认严格凸包做 O(log n) 点定位。先判断首点两条边，再二分包含 q 的扇形。
template <class T> Location locate_convex(const Polygon<T> &h, Point2d<T> q) {
    if (h.size() < 3)
        return locate(h, q);
    int l = 1, r = int(h.size()) - 1;
    int a = orient(h[0], h[l], q), b = orient(h[0], h[r], q);
    if (a < 0 || b > 0)
        return Location::Outside;
    if (!a || !b)
        return contains(Segment<T>{h[0], h[a ? r : l]}, q) ? Location::Boundary : Location::Outside;
    while (r - l > 1) {
        int m = std::midpoint(l, r);
        if (orient(h[0], h[m], q) >= 0)
            l = m;
        else
            r = m;
    }
    int s = orient(h[l], h[r], q);
    return s < 0 ? Location::Outside : s ? Location::Inside : Location::Boundary;
}
// 旋转卡壳求严格凸包的直径平方，O(n)。少于两个点时返回 0。
template <class T> Wide<T> diameter2(const Polygon<T> &h) {
    int n = h.size();
    if (n < 2)
        return 0;
    if (n == 2)
        return (h[1] - h[0]).norm2();
    Wide<T> best = 0;
    for (int i = 0, j = 1; i < n; ++i) {
        int k = (i + 1) % n;
        auto edge = h[k] - h[i];
        // 对边 i→k，若下一个顶点离边更远则推进 j。边转动一圈时 j 只需沿凸包前进。
        while (edge.det(h[(j + 1) % n] - h[j]) > 0)
            j = (j + 1) % n;
        best = std::max({best, (h[i] - h[j]).norm2(), (h[k] - h[j]).norm2()});
    }
    return best;
}
}
// 有向直线左侧为可行区域，包含边界。每条直线由两个不同的点给出。
// auto v = geo::polygon_to_halfplanes(h);  // h 为逆时针凸包
// v.push_back(geo::line_abc(1,0,-3));      // 另含 linear.hpp，增加 x >= 3
// auto region = geo::halfplane_region(v);  // 先看 type，再取 witness 或 vertices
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
#include <iomanip>

int main() {
    using namespace geo;
    int n, m;
    std::cin >> n >> m;
    Polygon<Real> red(n), blue(m);
    for (auto &p : red)
        std::cin >> p;
    for (auto &p : blue)
        std::cin >> p;
    // 凸包外或边界上的红点存在分离直线，沿外法线可以无限增大半径。
    auto hull = convex_hull(blue);
    for (auto r : red)
        if (locate_convex(hull, r) != Location::Inside) {
            std::cout << "-1\n";
            return 0;
        }

    // 有限解的候选顶点是三个输入点的外心。整数非共线三角形面积至少 1/2，
    // 边长小于 15000，由 R=abc/(4S) 得半径小于 2e12，故窗口不会截掉最优解。
    constexpr Real w = 4e12L;
    const auto window = polygon_to_halfplanes(Polygon<Real>{{-w, -w}, {w, -w}, {w, w}, {-w, w}});
    Real best = 0;
    for (auto b : blue) {
        auto constraints = window;
        for (auto q : blue)
            if (q != b)
                constraints.push_back(perpendicular_bisector(b, q));
        auto cell = halfplane_intersection(std::move(constraints));
        for (auto r : red)
            for (auto c : convex_cut(cell, perpendicular_bisector(r, b)))
                best = std::max(best, distance(c, b));
    }
    std::cout << std::setprecision(16) << best << '\n';
}
