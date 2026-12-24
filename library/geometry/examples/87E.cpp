// 三个祭坛的重心为 q 等价于 3q 落在三个城市的闵可夫斯基和内，边界也有效。
// 求两个严格逆时针凸包的闵可夫斯基和，即所有 a+b 的凸包。
// 例如先对两组散点分别求凸包，再调用 minkowski_sum(h1, h2)。非退化时 O(n+m)。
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
namespace geo {
template <class T> Polygon<T> minkowski_sum(Polygon<T> a, Polygon<T> b) {
    if (a.empty() || b.empty())
        return {};
    // 一侧退化成点或线段时枚举点对和再求凸包。
    if (a.size() < 3 || b.size() < 3) {
        Polygon<T> sums;
        for (auto p : a)
            for (auto q : b)
                sums.push_back(p + q);
        return convex_hull(sums);
    }
    // 把两个起点都转到最低且最左的顶点，使边向量可从同一极角起点归并。
    for (auto p : {&a, &b}) {
        auto start = std::min_element(p->begin(), p->end(), [](auto u, auto v) {
            return u.y != v.y ? u.y < v.y : u.x < v.x;
        });
        std::rotate(p->begin(), start, p->end());
        p->push_back(p->front());
    }
    Polygon<T> out;
    size_t i = 0, j = 0;
    while (i + 1 < a.size() || j + 1 < b.size()) {
        out.push_back(a[i] + b[j]);
        // 同向边同时推进，避免在结果中插入共线中间点。
        int s = i + 1 == a.size()   ? -1
                : j + 1 == b.size() ? 1
                                    : sign((a[i + 1] - a[i]).det(b[j + 1] - b[j]));
        if (s >= 0)
            ++i;
        if (s <= 0)
            ++j;
    }
    std::rotate(out.begin(), std::min_element(out.begin(), out.end()), out.end());
    return out;
}

// 求子集向量和的最大模平方及一组 0 基下标，允许空集。时间 O(n log n)，空间 O(n)。
// 坐标和、叉积与模平方须在 Wide<T> 范围内。零向量不选，并列时任选一组。
template <class T> std::pair<Wide<T>, std::vector<int>> max_norm_sum(const Polygon<T> &a) {
    using W = Wide<T>;
    using P = Point2d<W>;
    struct Edge {
        P d;
        int id;
        bool selected;
    };
    std::vector<Edge> edges;
    P sum{};
    // 每个线段 [0,v] 先取最低、再取最左端点，另一端沿上半平面方向到达。
    for (int i = 0; i < int(a.size()); ++i) {
        P p{W(a[i].x), W(a[i].y)};
        if (p.x == 0 && p.y == 0)
            continue;
        bool take = p.y < 0 || (p.y == 0 && p.x < 0);
        if (take)
            sum = sum + p;
        edges.push_back({take ? -p : p, i, take});
    }
    std::ranges::sort(edges, [](const Edge &a, const Edge &b) { return a.d.det(b.d) > 0; });
    // 扫过闵可夫斯基和的两条边链。只保存最佳步数，避免每次复制整个集合。
    W best = sum.norm2();
    int step = 0, at = 0;
    for (bool back : {false, true}) {
        for (const auto &e : edges) {
            sum = back ? sum - e.d : sum + e.d;
            ++step;
            if (auto d = sum.norm2(); d > best)
                best = d, at = step;
        }
    }
    int n = edges.size();
    std::vector<int> ids;
    for (int i = 0; i < n; ++i)
        if (edges[i].selected != (i < at && at <= i + n))
            ids.push_back(edges[i].id);
    return {best, ids};
}
}
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    geo::Polygon<long long> sum;
    for (int city = 0; city < 3; ++city) {
        int n;
        std::cin >> n;
        geo::Polygon<long long> p(n);
        for (auto &v : p)
            std::cin >> v;
        if (!city)
            sum = std::move(p);
        else
            sum = geo::minkowski_sum(std::move(sum), std::move(p));
    }
    int m;
    std::cin >> m;
    while (m--) {
        geo::IPoint q;
        std::cin >> q;
        std::cout << (geo::locate_convex(sum, q * 3) == geo::Location::Outside ? "NO\n" : "YES\n");
    }
}
