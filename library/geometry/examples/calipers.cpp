// 演示从无序整数点集求凸包、找对踵点、选最大面积四边形，并映射回输入编号。
// 输入 n 和 n 对坐标。首行输出对踵点对数量与最小外接平行四边形面积。
// 次行输出最大面积内接四边形的四个原始下标（从 0 开始），凸包不足四点输出 NONE。
// 凸包下标、最远点对与旋转卡壳。以下示例假设 p 是至少含两个点的散点集。
// auto h = geo::convex_hull(p);
// auto [i, j] = geo::furthest_pair_indices(p);  // 原数组下标
// auto box = geo::bounding_boxes(h);
// auto a = geo::area(box.min_area);             // 最小外接矩形面积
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
#include <numeric>
// 分治求平面最近点对，O(n log n) 时间、O(n) 辅助空间。少于两点返回空，允许重复点。
#include <optional>
namespace geo {
template <class T> std::optional<std::pair<Point2d<T>, Point2d<T>>> closest_pair(Polygon<T> p) {
    if (p.size() < 2)
        return {};
    std::ranges::sort(p);
    auto ans = std::make_pair(p[0], p[1]);
    auto best = (p[0] - p[1]).norm2();
    Polygon<T> buf(p.size());
    auto square = [](T x) { return Wide<T>(x) * x; };
    // 进入递归时区间按 x 排序，返回时按 y 排序。必须在递归前保存分割线横坐标。
    auto solve = [&](auto &&self, int l, int r) -> void {
        if (r - l <= 1)
            return;
        int m = std::midpoint(l, r);
        T x = p[m].x;
        self(self, l, m);
        self(self, m, r);
        std::ranges::merge(p.begin() + l, p.begin() + m, p.begin() + m, p.begin() + r,
                           buf.begin(), {}, &Point2d<T>::y, &Point2d<T>::y);
        std::copy_n(buf.begin(), r - l, p.begin() + l);
        // 复用归并缓冲区存放分割线附近的点。已按 y 有序，纵向距离过大时即可停止回看。
        int k = 0;
        for (int i = l; i < r; ++i) {
            if (square(p[i].x - x) >= best)
                continue;
            for (int j = k - 1; j >= 0 && square(p[i].y - buf[j].y) < best; --j) {
                auto d = (p[i] - buf[j]).norm2();
                if (d < best) {
                    best = d;
                    ans = {p[i], buf[j]};
                }
            }
            buf[k++] = p[i];
        }
    };
    solve(solve, 0, p.size());
    return ans;
}
// 直接接受点视图或数组，按输入顺序一次收集，传入 Polygon 时仍使用原有按值重载。
template <std::ranges::input_range R>
    requires (!std::same_as<std::remove_cvref_t<R>, std::vector<std::ranges::range_value_t<R>>>)
auto closest_pair(R &&points) {
    return closest_pair(std::ranges::to<std::vector>(points));
}
}
// 通用旋转卡壳。输入 h 必须是 convex_hull 默认生成的逆时针严格凸包。
// 回调下标均对应 h，若需原始下标可配合 convex_hull_indices 使用。

namespace geo {
// 每条有向边 i→(i+1)%n 调用一次 visit(i,j)，j 为与该边距离最大的顶点。
// 若对面是平行边，j 取沿逆时针方向遇到的第一个端点。少于三个点时不调用。
// 例如 rotating_calipers(h, [&](int i,int j){ ... }); 可逐边计算宽度。
template <class T, class Visit> void rotating_calipers(const Polygon<T> &h, Visit visit) {
    int n = h.size();
    if (n < 3)
        return;
    for (int i = 0, j = 1; i < n; ++i) {
        auto e = h[(i + 1) % n] - h[i];
        // 叉积增量等于高的增量乘边长。对踵点随支撑边转动而单调前进。
        while (e.det(h[(j + 1) % n] - h[j]) > 0)
            j = (j + 1) % n;
        visit(i, j);
    }
}

// 多指针版。directions 中每个非零向量 (x,y) 表示相对当前边 e 的固定方向
// x*e + y*e.rot90()。visit(i,ids) 收到各方向点积最大的顶点下标，引用仅当次有效。
// 例如传入 {{-1,0},{1,0},{0,1}}，即可同时取得左右和上方支撑点。
// m 个方向共 O(mn) 时间、O(m) 空间，至少三个顶点才调用回调。
template <class T, class Visit>
void multi_calipers(const Polygon<T> &h, const Polygon<T> &directions, Visit visit) {
    int n = h.size();
    if (n < 3)
        return;
    std::vector<int> ids(directions.size());
    for (int i = 0; i < n; ++i) {
        auto e = h[(i + 1) % n] - h[i];
        for (size_t k = 0; k < ids.size(); ++k) {
            T x = directions[k].x, y = directions[k].y;
            assert(x != 0 || y != 0);
            auto delta = [&](int a, int b) {
                auto v = h[b] - h[a];
                return e.dot(v) * x + e.det(v) * y;
            };
            int &j = ids[k];
            if (!i)
                for (int t = 1; t < n; ++t)
                    if (delta(j, t) > 0)
                        j = t;
            while (delta(j, (j + 1) % n) > 0)
                j = (j + 1) % n;
        }
        visit(i, std::as_const(ids));
    }
}

// 枚举所有能被一对平行支撑线分别接触的顶点对，含平行边的四种端点组合。
// 每对只返回一次且 i<j。按第一个下标分桶可在线性时间去重。
template <class T> std::vector<std::pair<int, int>> antipodal_pairs(const Polygon<T> &h) {
    int n = h.size();
    if (n == 2)
        return {{0, 1}};
    std::vector<std::vector<int>> buckets(n);
    rotating_calipers(h, [&](int i, int j) {
        int k = (i + 1) % n, t = (j + 1) % n;
        bool tie = !sign((h[k] - h[i]).det(h[t] - h[j]));
        for (int a : {i, k}) {
            buckets[std::min(a, j)].push_back(std::max(a, j));
            if (tie)
                buckets[std::min(a, t)].push_back(std::max(a, t));
        }
    });
    std::vector<std::pair<int, int>> out;
    std::vector<int> seen(n, -1);
    for (int i = 0; i < n; ++i)
        for (int j : buckets[i])
            if (i != j && seen[j] != i) {
                seen[j] = i;
                out.emplace_back(i, j);
            }
    return out;
}
}
#include <map>
namespace geo {

// 返回与 convex_hull 顺序一致的原始下标，重复坐标取第一次出现的位置。
template <class T> std::vector<int> convex_hull_indices(const Polygon<T> &p, bool keep = false) {
    std::map<Point2d<T>, int> index;
    for (int i = 0; i < int(p.size()); ++i)
        index.emplace(p[i], i);
    std::vector<int> ids;
    for (auto q : convex_hull(p, keep))
        ids.push_back(index.at(q));
    return ids;
}
// 按字典序从小到大返回严格下凸链，upper 为 true 时改取上凸链。
template <class T> Polygon<T> hull_chain(Polygon<T> p, bool upper = false) {
    std::ranges::sort(p);
    p.erase(std::unique(p.begin(), p.end()), p.end());
    Polygon<T> h;
    for (auto q : p) {
        while (h.size() > 1 && orient(h[h.size() - 2], h.back(), q) * (upper ? -1 : 1) <= 0)
            h.pop_back();
        h.push_back(q);
    }
    return h;
}
// 将点对映射回输入。两点重合时选用两个不同下标，要求输入中有足够的副本。
template <class T>
std::pair<int, int> pair_indices(const Polygon<T> &p, std::pair<Point2d<T>, Point2d<T>> pair) {
    int a = std::find(p.begin(), p.end(), pair.first) - p.begin();
    int b = std::find(p.begin() + (pair.first == pair.second ? a + 1 : 0), p.end(), pair.second) -
            p.begin();
    return {a, b};
}
// 散点最近点对的下标，O(n log n)，要求至少两个点。
template <class T> std::pair<int, int> closest_pair_indices(const Polygon<T> &p) {
    assert(p.size() >= 2);
    return pair_indices(p, *closest_pair(p));
}
// 非空严格逆时针凸包的最远点对，O(n)。散点请先求凸包。
template <class T> std::pair<Point2d<T>, Point2d<T>> furthest_pair(const Polygon<T> &h) {
    int n = h.size();
    assert(n);
    auto ans = std::make_pair(h.front(), h.back());
    auto best = (ans.first - ans.second).norm2();
    rotating_calipers(h, [&](int i, int j) {
        int k = (i + 1) % n;
        for (int t : {i, k})
            if (auto d = (h[t] - h[j]).norm2(); d > best) {
                best = d;
                ans = {h[t], h[j]};
            }
    });
    return ans;
}
// 接收散点，内部求凸包后将最远点对映射回原数组，O(n log n)。
template <class T> std::pair<int, int> furthest_pair_indices(const Polygon<T> &p) {
    assert(p.size() >= 2);
    return pair_indices(p, furthest_pair(convex_hull(p)));
}
// width 为凸包最小宽度。另两个字段分别存面积、周长最小的矩形的四个顶点。
struct BoundingBoxes {
    Real width;
    Polygon<Real> min_area, min_perimeter;
};
// 在非空严格逆时针凸包上同时求三种最优值，O(n)。点或线段返回宽度 0 的退化矩形。
template <class T> BoundingBoxes bounding_boxes(const Polygon<T> &h) {
    int n = h.size();
    assert(n);
    if (n < 3) {
        Polygon<Real> box{Point(h.front()), Point(h.back()), Point(h.back()), Point(h.front())};
        return {0, box, box};
    }
    BoundingBoxes ans{INFINITY, {}, {}};
    Real area_best = INFINITY, sum_best = INFINITY;
    multi_calipers(h, {{-1, 0}, {1, 0}, {0, 1}}, [&](int i, const auto &ids) {
        auto e = h[(i + 1) % n] - h[i];
        // 以 h[i] 为原点，矩形在边方向的投影为 [x,y]，在左法向的投影为 [0,z]。
        Real x = e.dot(h[ids[0]] - h[i]) / e.norm(), y = e.dot(h[ids[1]] - h[i]) / e.norm();
        Real z = e.det(h[ids[2]] - h[i]) / e.norm();
        ans.width = std::min(ans.width, z);
        auto u = e.normalized(), v = u.rot90(), o = Point(h[i]);
        auto box = [&]() {
            return Polygon<Real>{o + u * x, o + u * y, o + u * y + v * z, o + u * x + v * z};
        };
        if ((y - x) * z < area_best) {
            area_best = (y - x) * z;
            ans.min_area = box();
        }
        if (y - x + z < sum_best) {
            sum_best = y - x + z;
            ans.min_perimeter = box();
        }
    });
    return ans;
}
// 两个非空严格凸包的最近、最远距离。将距离问题转化为原点到 A + (-B) 的距离。
// 原点在差集内时最小距离为 0。两凸包都非退化时为 O(n+m)。
template <class T> std::pair<Real, Real> convex_distances(const Polygon<T> &a, Polygon<T> b) {
    assert(!a.empty() && !b.empty());
    for (auto &x : b)
        x = -x;
    auto h = minkowski_sum(a, b);
    Real lo = INFINITY, hi = 0;
    for (size_t i = 0; i < h.size(); ++i) {
        lo = std::min(lo, distance(Segment<T>{h[i], h[(i + 1) % h.size()]}, Point2d<T>{}));
        hi = std::max(hi, h[i].norm());
    }
    return {locate_convex(h, Point2d<T>{}) == Location::Outside ? lo : 0, hi};
}

}
// 在严格逆时针凸包 h 中选顶点，最大化内接多边形面积。返回逆时针下标和二倍面积。
// 例如 if (auto t = geo::maximum_area_triangle(h)) std::cout << geo::Real(t->area2)/2;
// 若希望保留整数精度，可直接使用 t->area2 进行比较。

namespace geo {
template <class T> struct InscribedPolygon {
    std::vector<int> indices;
    Wide<T> area2;
};
namespace detail {
// 固定首点 i，依次枚举倒数第二个顶点 j。最后一个顶点 k 在剩余弧上单调前进。
// visit(j,k,s) 中 s 是三角形 ijk 的二倍面积，整轮 O(n)。
template <class T, class Visit> void last_triangle(const Polygon<T> &h, int i, Visit visit) {
    int n = h.size();
    for (int j = i + 1, k = i + 2; j + 1 < n; ++j) {
        k = std::max(k, j + 1);
        auto score = [&](int t) { return (h[j] - h[i]).det(h[t] - h[i]); };
        while (k + 1 < n && score(k + 1) > score(k))
            ++k;
        visit(j, k, score(k));
    }
}
}
// O(n²) 枚举第一、第二个顶点，卡壳维护第三个顶点。不足三点返回空。
template <class T> std::optional<InscribedPolygon<T>> maximum_area_triangle(const Polygon<T> &h) {
    std::optional<InscribedPolygon<T>> ans;
    for (int i = 0; i + 2 < int(h.size()); ++i)
        detail::last_triangle(h, i, [&](int j, int k, auto s) {
            if (!ans || s > ans->area2)
                ans = InscribedPolygon<T>{{i, j, k}, s};
        });
    return ans;
}
// O(n²) 枚举对角线 i→j，分别维护两侧面积最大的三角形。不足四点返回空。
template <class T>
std::optional<InscribedPolygon<T>> maximum_area_quadrilateral(const Polygon<T> &h) {
    std::optional<InscribedPolygon<T>> ans;
    for (int i = 0; i + 3 < int(h.size()); ++i) {
        int t = i + 1;
        detail::last_triangle(h, i, [&](int j, int k, auto s) {
            if (j == i + 1)
                return;
            auto score = [&](int a) { return (h[a] - h[i]).det(h[j] - h[i]); };
            while (t + 1 < j && score(t + 1) > score(t))
                ++t;
            s += score(t);
            if (!ans || s > ans->area2)
                ans = InscribedPolygon<T>{{i, t, j, k}, s};
        });
    }
    return ans;
}
// 最大面积内接 k 边形。k=3,4 走上面的专用算法，其余使用扇形 DP 和最后一步卡壳。
// 一般情形 O(k n³) 时间、O(kn) 空间，适合中小凸包。k 不在 [3,n] 时返回空。
template <class T>
std::optional<InscribedPolygon<T>> maximum_area_polygon(const Polygon<T> &h, int k) {
    int n = h.size();
    if (k < 3 || k > n)
        return {};
    if (k == 3)
        return maximum_area_triangle(h);
    if (k == 4)
        return maximum_area_quadrilateral(h);
    std::optional<InscribedPolygon<T>> ans;
    for (int i = 0; i + k <= n; ++i) {
        // 固定最小下标 i。dp[j] 表示当前选点数下以 j 结尾的最优二倍面积。
        // 初始只选 i,j 两点，面积为 0。每次追加一个顶点并记录最优前驱。
        std::vector<Wide<T>> dp(n);
        std::vector<std::vector<int>> parent(k, std::vector<int>(n, -1));
        for (int cnt = 3; cnt < k; ++cnt) {
            std::vector<Wide<T>> next(n);
            for (int j = i + cnt - 1; j <= n - 1 - (k - cnt); ++j) {
                for (int t = i + cnt - 2; t < j; ++t) {
                    auto s = dp[t] + (h[t] - h[i]).det(h[j] - h[i]);
                    if (parent[cnt][j] < 0 || s > next[j]) {
                        next[j] = s;
                        parent[cnt][j] = t;
                    }
                }
            }
            dp.swap(next);
        }
        // 给定倒数第二点后，最后一块三角形的最优顶点与此前的选择无关。
        detail::last_triangle(h, i, [&](int j, int last, auto s) {
            if (j < i + k - 2)
                return;
            s += dp[j];
            if (ans && s <= ans->area2)
                return;
            std::vector<int> v(k);
            v[0] = i;
            v[k - 1] = last;
            for (int cnt = k - 1; cnt >= 2; --cnt) {
                v[cnt - 1] = j;
                j = parent[cnt][j];
            }
            ans = InscribedPolygon<T>{std::move(v), s};
        });
    }
    return ans;
}
}
// 凸包的支撑线应用。输入均为 convex_hull 默认生成的严格逆时针凸包。
#include <numeric>
// 严格逆时针凸包的二分查询，要求至少三个点。构造 O(n)，定位、支撑点、交点和切线查询 O(log n)。
// geo::ConvexPolygon<long long> poly(h);
// int i = poly.support({1, 2});  // h[i] 最大化 x + 2y
namespace geo {

template <class T> class ConvexPolygon {
    using P = Point2d<T>;
    Polygon<T> h;
    int n, start = 0;
    P edge(int i) const { return h[(i + 1) % n] - h[i]; }
    static bool less_dir(P u, P v) {
        auto second = [](P p) { return p.y < 0 || (p.y == 0 && p.x < 0); };
        return second(u) != second(v) ? second(u) < second(v) : u.det(v) > 0;
    }

  public:
    explicit ConvexPolygon(Polygon<T> p) : h(std::move(p)), n(h.size()) {
        assert(n >= 3);
        for (int i = 1; i < n; ++i)
            if (less_dir(edge(i), edge(start)))
                start = i;
    }
    const Polygon<T> &vertices() const { return h; }
    // 以下统计接口直接读取内部顶点，均为 O(n)，不复制凸包。
    Wide<T> area2() const { return geo::area2(h); }
    Real area() const { return geo::area(h); }
    Wide<T> diameter2() const { return geo::diameter2(h); }
    std::optional<Point> centroid() const { return geo::centroid(h); }
    Location locate(P q) const { return locate_convex(h, q); }
    // 在按极角排列的边向量中二分 d 的左法向，找到点积由增转减的顶点。
    int support(P d) const {
        int l = 0, r = n;
        while (l < r) {
            int m = std::midpoint(l, r);
            if (less_dir(edge((start + m) % n), d.rot90()))
                l = m + 1;
            else
                r = m;
        }
        return (start + l) % n;
    }
    // 与直线相交，返回零、一或两个点。若整条边重合，返回该边两端。
    Polygon<Real> intersect(Line<T> line) const {
        auto normal = (line.b - line.a).rot90();
        int a = support(normal), b = support(-normal);
        auto side = [&](int i) { return orient(line.a, line.b, h[i % n]); };
        if (side(a) < 0 || side(b) > 0)
            return {};
        for (int i : {a, b})
            if (!side(i)) {
                for (int j : {(i + 1) % n, (i + n - 1) % n})
                    if (!side(j))
                        return {Point(h[i]), Point(h[j])};
                return {Point(h[i])};
            }
        // 沿法向的两个极值点将边界分成两条单调链，各自二分过线的位置。
        auto hit = [&](int l, int r) {
            if (r < l)
                r += n;
            while (r - l > 1) {
                int m = std::midpoint(l, r);
                if (side(m) == side(l))
                    l = m;
                else
                    r = m;
            }
            return side(r) ? *intersection(line, Line<T>{h[l % n], h[r % n]}) : Point(h[r % n]);
        };
        return {hit(a, b), hit(b, a)};
    }
    // 仅接受严格外点，返回两条切线的接触顶点下标。
    std::pair<int, int> tangents(P q) const {
        assert(locate(q) == Location::Outside);
        auto visible = [&](int i) { return orient(h[i % n], h[(i + 1) % n], q) < 0; };
        // 在以顶点 0 为中心的扇形中找到一条可见边。
        int a = 0;
        if (!visible(0)) {
            if (visible(n - 1))
                a = n - 1;
            else {
                int l = 1, r = n - 1;
                while (r - l > 1) {
                    int m = std::midpoint(l, r);
                    if (orient(h[0], h[m], q) >= 0)
                        l = m;
                    else
                        r = m;
                }
                a = l;
            }
        }
        int b = support(h[0] - q);
        if (visible(b))
            b = (b + n - 1) % n;
        assert(visible(a) && !visible(b));
        // 可见边在环上构成连续区间，其两端就是切点。
        auto transition = [&](int l, int r) {
            if (r < l)
                r += n;
            while (r - l > 1) {
                int m = std::midpoint(l, r);
                if (visible(m) == visible(l))
                    l = m;
                else
                    r = m;
            }
            return r % n;
        };
        return {transition(b, a), transition(a, b)};
    }
};

}
#include <array>
namespace geo {
// 最小面积外接平行四边形。返回四个逆时针浮点顶点，面积可直接用 area(box)。
// 例如 auto box = geo::minimum_area_parallelogram(geo::convex_hull(p));
// 空集返回空，点或线段返回重复端点。O(n²) 时间，O(n) 辅助空间。
template <class T> Polygon<Real> minimum_area_parallelogram(const Polygon<T> &h) {
    int n = h.size();
    if (!n)
        return {};
    if (n < 3)
        return {Point(h.front()), Point(h.back()), Point(h.back()), Point(h.front())};
    // 最优解两组对边各有一条可贴紧凸包边。先求每个候选方向的支撑带宽度乘边长。
    std::vector<Wide<T>> span(n);
    auto edge = [&](int i) { return h[(i + 1) % n] - h[i]; };
    rotating_calipers(h, [&](int i, int j) { span[i] = edge(i).det(h[j] - h[i]); });
    Real best = INFINITY;
    Polygon<Real> box;
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j) {
            auto u = edge(i), v = edge(j);
            Real det = u.det(v);
            if (det == 0)
                continue;
            // 两条带相交的面积为宽度之积除以夹角正弦，约去两条边长。
            Real score = Real(span[i]) * Real(span[j]) / std::abs(det);
            if (score >= best)
                continue;
            best = score;
            auto p = Point(h[i]) + Point(u) * (Real((h[j] - h[i]).det(v)) / det);
            auto a = Point(u) * (-Real(span[j]) / det), b = Point(v) * (Real(span[i]) / det);
            if (det > 0)
                std::swap(a, b);
            box = {p, p + a, p + a + b, p + b};
        }
    return box;
}

struct HullTangent {
    int first, second;
    bool inner;
};
// 两个严格分离、各至少三点的凸包。返回两条外公切线与两条内公切线。
// 对每个结果 t，用 Line<T>{a[t.first],b[t.second]} 取直线。inner 为真表示两凸包分居两侧。
// 切线与边重合时任选一个接触顶点。对 b 预处理，再逐点二分，O(m+n log m)。
template <class T>
std::vector<HullTangent> common_tangents(const Polygon<T> &a, const Polygon<T> &b) {
    int n = a.size(), m = b.size();
    assert(n >= 3 && m >= 3);
    ConvexPolygon<T> poly(b);
    std::array<bool, 4> used{};
    std::vector<HullTangent> out;
    for (int i = 0; i < n; ++i) {
        auto [left, right] = poly.tangents(a[i]);
        for (int j : {left, right}) {
            auto side = [&](const auto &p, int k, int size) {
                int x = orient(a[i], b[j], p[(k + 1) % size]);
                int y = orient(a[i], b[j], p[(k + size - 1) % size]);
                return x * y < 0 ? 0 : x ? x : y;
            };
            // 凸性保证只需检查接触点相邻的两条边。两侧符号唯一标识四种公切线。
            int x = side(a, i, n), y = side(b, j, m);
            if (!x || !y)
                continue;
            int key = 2 * (x > 0) + (y > 0);
            if (!used[key]) {
                used[key] = true;
                out.push_back({i, j, x != y});
            }
        }
    }
    return out;
}
}
#include <iomanip>

int main() {
    int n;
    if (!(std::cin >> n))
        return 0;
    geo::Polygon<long long> p(n), h;
    for (auto &q : p)
        std::cin >> q;

    auto ids = geo::convex_hull_indices(p);
    for (int i : ids)
        h.push_back(p[i]);

    auto box = geo::minimum_area_parallelogram(h);
    std::cout << geo::antipodal_pairs(h).size() << ' ' << std::fixed << std::setprecision(9)
              << geo::area(box) << '\n';
    auto quad = geo::maximum_area_quadrilateral(h);
    if (!quad) {
        std::cout << "NONE\n";
        return 0;
    }
    for (int j = 0; j < 4; ++j)
        std::cout << ids[quad->indices[j]] << (j == 3 ? '\n' : ' ');
}
