
// 计算几何总入口。竞赛中也可单独包含需要的头文件，所有接口都在 geo 命名空间。
// 例如对非空整数点集 p，先求 auto h = geo::convex_hull(p)，再用 geo::diameter2(h) 求直径平方。

// 分治求平面最近点对，O(n log n) 时间、O(n) 辅助空间。少于两点返回空，允许重复点。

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
template <class T> std::optional<std::pair<Point2d<T>, Point2d<T>>> closest_pair(Polygon<T> p) {
    if (p.size() < 2)
        return {};
    std::sort(p.begin(), p.end());
    auto ans = std::make_pair(p[0], p[1]);
    auto best = (p[0] - p[1]).norm2();
    Polygon<T> buf(p.size());
    auto square = [](T x) { return Wide<T>(x) * x; };
    // 进入递归时区间按 x 排序，返回时按 y 排序。必须在递归前保存分割线横坐标。
    auto solve = [&](auto &&self, int l, int r) -> void {
        if (r - l <= 1)
            return;
        int m = (l + r) / 2;
        T x = p[m].x;
        self(self, l, m);
        self(self, m, r);
        std::merge(p.begin() + l, p.begin() + m, p.begin() + m, p.begin() + r, buf.begin(),
                   [](auto a, auto b) { return a.y < b.y; });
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
} // namespace geo


// 求两个严格逆时针凸包的闵可夫斯基和，即所有 a+b 的凸包。
// 例如先对两组散点分别求凸包，再调用 minkowski_sum(h1, h2)。非退化时 O(n+m)。

// Andrew 单调链凸包。散点无需预排序，默认输出可直接用于旋转卡壳和凸包二分。

// 多边形顶点沿边界依次给出，末尾不重复首点。除凸裁剪外，各接口均可用于凹简单多边形。

// 直线、闭线段的相交与距离。Line 的两点必须不同，Segment 允许退化为点。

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
} // namespace geo

namespace geo {
// O(n log n) 排序去重，逆时针输出，起点为字典序最小点。
// keep_collinear 保留边上的共线中间点。全共线时默认仅留两端，开启后按字典序返回。
template <class T> Polygon<T> convex_hull(Polygon<T> p, bool keep_collinear = false) {
    std::sort(p.begin(), p.end());
    p.erase(std::unique(p.begin(), p.end()), p.end());
    if (p.size() < 3)
        return p;
    if (keep_collinear &&
        std::all_of(p.begin(), p.end(), [&](auto q) { return !orient(p.front(), p.back(), q); }))
        return p;
    Polygon<T> h;
    // 两个方向各扫一遍，分别构造下链和上链。每次去掉末点，交给另一条链输出。
    for (int pass = 0; pass < 2; ++pass) {
        auto start = h.size();
        for (auto q : p) {
            while (h.size() >= start + 2 &&
                   orient(h[h.size() - 2], h.back(), q) <= (keep_collinear ? -1 : 0))
                h.pop_back();
            h.push_back(q);
        }
        h.pop_back();
        std::reverse(p.begin(), p.end());
    }
    return h;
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
        int m = (l + r) / 2;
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
} // namespace geo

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
} // namespace geo


// 随机增量法求最小覆盖圆，随机顺序下期望 O(n)。空集返回空，seed 用于复现打乱顺序。
// 整数点集 p 可用 geo::Polygon<geo::Real> f(p.begin(), p.end()) 转换后传入。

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
} // namespace geo

#include <random>

namespace geo {
inline std::optional<Circle> minimum_enclosing_circle(Polygon<Real> p, unsigned seed = 42) {
    if (p.empty())
        return {};
    std::shuffle(p.begin(), p.end(), std::mt19937(seed));
    auto diameter_disk = [](Point a, Point b) { return Circle{(a + b) / 2, distance(a, b) / 2}; };
    Circle c{p[0], 0};
    // 新点落在当前圆外时，它必在新圆的边界上。内层依次固定第二、第三个边界点。
    for (size_t i = 1; i < p.size(); ++i) {
        if (contains(c, p[i]))
            continue;
        c = {p[i], 0};
        for (size_t j = 0; j < i; ++j) {
            if (contains(c, p[j]))
                continue;
            c = diameter_disk(p[i], p[j]);
            for (size_t k = 0; k < j; ++k) {
                if (contains(c, p[k]))
                    continue;
                auto t = circumcircle(p[i], p[j], p[k]);
                if (t) {
                    c = *t;
                } else {
                    // 三点共线时取最长边为直径。
                    c = std::max({diameter_disk(p[i], p[j]), diameter_disk(p[i], p[k]),
                                  diameter_disk(p[j], p[k])},
                                 [](Circle a, Circle b) { return a.r < b.r; });
                }
            }
        }
    }
    return c;
}
} // namespace geo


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
} // namespace geo


// 有向直线左侧为可行区域，包含边界。每条直线由两个不同的点给出。
// auto v = geo::polygon_to_halfplanes(h);  // h 为逆时针凸包
// v.push_back(geo::line_abc(1,0,-3));      // 另含 linear.hpp，增加 x >= 3
// auto region = geo::halfplane_region(v);  // 先看 type，再取 witness 或 vertices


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
} // namespace geo


// 凸包下标、最远点对与旋转卡壳。以下示例假设 p 是至少含两个点的散点集。
// auto h = geo::convex_hull(p);
// auto [i, j] = geo::furthest_pair_indices(p);  // 原数组下标
// auto box = geo::bounding_boxes(h);
// auto a = geo::area(box.min_area);             // 最小外接矩形面积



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
} // namespace geo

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
    std::sort(p.begin(), p.end());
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

} // namespace geo


// 严格逆时针凸包的二分查询，要求至少三个点。构造 O(n)，定位、支撑点、交点和切线查询 O(log n)。
// geo::ConvexPolygon<long long> poly(h);
// int i = poly.support({1, 2});  // h[i] 最大化 x + 2y
// if (poly.locate(q) == geo::Location::Outside) { auto [a,b] = poly.tangents(q); }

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
            int m = (l + r) / 2;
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
                int m = (l + r) / 2;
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
                    int m = (l + r) / 2;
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
                int m = (l + r) / 2;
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

} // namespace geo


// 圆的位置关系、公切线、反演及阿波罗尼斯问题。角度用弧度，涉及反演时基圆半径必须为正。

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


// 圆与多边形交面积、圆覆盖面积、定半径圆最大覆盖点数。
// auto s = geo::circle_coverage(disks);  // s[k] 为至少覆盖 k 次的面积
// 非空时 s[1] 为并面积。恰好 k 次的面积用 s[k]-s[k+1]，最后一项直接取 s.back()。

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


// 三角形构造、中心和判定。除构造函数外，涉及中心或角度的接口都假设三角形非退化。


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


// 简单多边形工具。顶点按边界顺序给出，首尾不重复。格点计数要求整数坐标。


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
    std::sort(xs.begin(), xs.end());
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

} // namespace geo


// 多边形并面积和内部可见图。一般算法适合中小规模，输入全为逆时针凸多边形时优先用 convex_union_area。

#include <queue>
namespace geo {

// 将所有顶点和边交点的横坐标作为分界。每一条带内并集截长是一次函数，
// 故中线截长乘条带宽度即为精确积分。总边数 E，最坏 O(E³ log E)。
inline Real polygon_union_area(const std::vector<Polygon<Real>> &polys) {
    std::vector<Segment<Real>> edges;
    std::vector<Real> x;
    for (auto &p : polys)
        for (size_t i = 0; i < p.size(); ++i) {
            edges.push_back({p[i], p[(i + 1) % p.size()]});
            x.push_back(p[i].x);
        }
    for (size_t i = 0; i < edges.size(); ++i)
        for (size_t j = 0; j < i; ++j)
            for (auto q : intersection(edges[i], edges[j]))
                x.push_back(q.x);
    std::sort(x.begin(), x.end());
    Real sum = 0;
    for (size_t k = 1; k < x.size(); ++k) {
        if (x[k] == x[k - 1])
            continue;
        Real m = (x[k] + x[k - 1]) / 2;
        std::vector<std::pair<Real, int>> events;
        for (auto &p : polys) {
            std::vector<Real> y;
            for (size_t i = 0; i < p.size(); ++i) {
                auto a = p[i], b = p[(i + 1) % p.size()];
                if ((a.x < m) != (b.x < m))
                    y.push_back(a.y + (b.y - a.y) * (m - a.x) / (b.x - a.x));
            }
            std::sort(y.begin(), y.end());
            for (size_t i = 0; i < y.size(); ++i)
                events.emplace_back(y[i], i % 2 ? -1 : 1);
        }
        std::sort(events.begin(), events.end());
        Real last = 0;
        int count = 0;
        for (auto [v, d] : events) {
            if (count)
                sum += (v - last) * (x[k] - x[k - 1]);
            count += d;
            last = v;
        }
    }
    return sum;
}
using VisibilityGraph = std::vector<std::vector<std::pair<int, Real>>>;
// 在含边界的简单多边形内部求最短路。a、b 均须在区域内，编号分别为 0 和 1。
// auto g = geo::visibility_graph(p,a,b); auto d = geo::shortest_path(g);
// 两点间整条线段都在区域内时连边，建图最坏 O(n⁴)。
inline VisibilityGraph visibility_graph(const Polygon<Real> &p, Point a, Point b) {
    Polygon<Real> v{a, b};
    v.insert(v.end(), p.begin(), p.end());
    VisibilityGraph g(v.size());
    for (int i = 0; i < int(v.size()); ++i)
        for (int j = 0; j < i; ++j) {
            Real d = distance(v[i], v[j]), len = 0;
            if (d)
                for (auto [l, r] : line_intervals(p, {v[i], v[j]}))
                    len += std::max(0.L, std::min(d, r) - std::max(0.L, l));
            if (almost_equal(len, d)) {
                g[i].emplace_back(j, d);
                g[j].emplace_back(i, d);
            }
        }
    return g;
}
// Dijkstra 求非负权图上的最短距离，不可达时返回正无穷。
inline Real shortest_path(const VisibilityGraph &g, int s = 0, int t = 1) {
    std::vector<Real> d(g.size(), INFINITY);
    using E = std::pair<Real, int>;
    std::priority_queue<E, std::vector<E>, std::greater<E>> q;
    q.emplace(d[s] = 0, s);
    while (!q.empty()) {
        auto [x, i] = q.top();
        q.pop();
        if (x > d[i])
            continue;
        for (auto [j, w] : g[i])
            if (x + w < d[j])
                q.emplace(d[j] = x + w, j);
    }
    return d[t];
}

// 逆时针凸多边形面积并。沿每条边积分未被其他多边形覆盖的部分，O(E² log E)。
inline Real convex_union_area(const std::vector<Polygon<Real>> &polys) {
    Real sum = 0;
    for (size_t i = 0; i < polys.size(); ++i) {
        auto &p = polys[i];
        for (size_t k = 0; k < p.size(); ++k) {
            Point a = p[k], b = p[(k + 1) % p.size()], d = b - a;
            // 把每个凸多边形覆盖当前边的部分表示为 [0,1] 上的参数区间。同向重合边只保留下标较小者。
            std::vector<std::pair<Real, Real>> cover;
            for (size_t j = 0; j < polys.size(); ++j)
                if (j != i && !polys[j].empty()) {
                    auto &q = polys[j];
                    Real lo = 0, hi = 1;
                    for (size_t t = 0; t < q.size(); ++t) {
                        Point x = q[t], u = q[(t + 1) % q.size()] - x;
                        Real r = u.det(x - a), v = u.det(d);
                        if (!sign(v)) {
                            if (sign(r) > 0 || (!sign(r) && u.dot(d) > 0 && i < j)) {
                                hi = 0;
                                break;
                            }
                        } else if (v > 0)
                            lo = std::max(lo, r / v);
                        else
                            hi = std::min(hi, r / v);
                    }
                    if (lo < hi)
                        cover.emplace_back(lo, hi);
                }
            std::sort(cover.begin(), cover.end());
            Real end = 0, len = 0;
            for (auto [l, r] : cover) {
                len += std::max(0.L, l - end);
                end = std::max(end, r);
            }
            sum += a.det(b) * (len + 1 - end);
        }
    }
    return std::abs(sum) / 2;
}
} // namespace geo


// 轴对齐矩形扫描线。输入顺序为左下角、右上角，忽略宽或高非正的矩形。
// std::vector<geo::Box<long long>> boxes{{0,0,2,2},{1,0,3,2}};
// auto u = geo::rectangle_union(boxes,2);  // 面积 6，周长 10，u.at_least[2] 为 2

namespace geo {

template <class T> struct Box {
    T x1, y1, x2, y2;
};
using Rectangle = Box<Real>;
template <class T> struct BoxUnion {
    T area = 0, perimeter = 0;
    std::vector<T> at_least;
};
using RectangleUnion = BoxUnion<Real>;
// 同时求并面积、周长、至少 j 重覆盖面积 (1 ≤ j ≤ k)。O(kn log n) 时间，O(kn) 空间。
template <class T = Real>
BoxUnion<Wide<T>> rectangle_union(const std::vector<Box<T>> &boxes, int k = 1) {
    assert(k >= 1);
    struct Event {
        T x, a, b;
        int delta;
    };
    std::vector<Event> events;
    std::vector<T> y;
    for (auto [a, b, c, d] : boxes)
        if (a < c && b < d) {
            events.push_back({a, b, d, 1});
            events.push_back({c, b, d, -1});
            y.push_back(b);
            y.push_back(d);
        }
    BoxUnion<Wide<T>> ans;
    ans.at_least.resize(k + 1);
    if (events.empty())
        return ans;
    std::sort(y.begin(), y.end());
    y.erase(std::unique(y.begin(), y.end()), y.end());
    // 同一横坐标先加后删，避免把矩形之间共用的竖边算入外周长。
    std::sort(events.begin(), events.end(),
              [](auto a, auto b) { return a.x != b.x ? a.x < b.x : a.delta > b.delta; });
    // cover 为整段覆盖数。parts 为覆盖区间段数，左右端的覆盖标记用于合并相邻段。
    struct Node {
        int cover = 0, parts = 0;
        bool left = false, right = false;
    };
    int n = y.size() - 1;
    std::vector<Node> tree(4 * n + 4);
    std::vector<T> lengths(tree.size() * (k + 1));
    // len(i,j) 表示节点 i 内至少覆盖 j 次的长度，不含祖先节点的整段贡献。
    auto len = [&](int i, int j) -> T & { return lengths[size_t(i) * (k + 1) + j]; };
    auto update = [&](auto &&self, int i, int l, int r, Event e) -> void {
        if (y[r] <= e.a || y[l] >= e.b)
            return;
        auto &t = tree[i];
        int a = i * 2, b = a + 1;
        if (e.a <= y[l] && y[r] <= e.b)
            t.cover += e.delta;
        else {
            int m = (l + r) / 2;
            self(self, a, l, m, e);
            self(self, b, m, r, e);
        }
        for (int j = 1; j <= k; ++j) {
            // 整段已经贡献 cover 次，只需向两个子区间查询剩余次数。
            int w = j - t.cover;
            len(i, j) = w <= 0 ? y[r] - y[l] : r - l == 1 ? 0 : len(a, w) + len(b, w);
        }
        if (t.cover || r - l == 1) {
            t.parts = t.left = t.right = t.cover > 0;
        } else {
            t.left = tree[a].left;
            t.right = tree[b].right;
            t.parts = tree[a].parts + tree[b].parts - (tree[a].right && tree[b].left);
        }
    };
    T prev = events[0].x;
    // 每个连通段贡献上下两条水平边，竖边贡献等于单次更新前后总覆盖长度之差的绝对值。
    for (auto e : events) {
        for (int j = 1; j <= k; ++j)
            ans.at_least[j] += Wide<T>(len(1, j)) * (e.x - prev);
        ans.perimeter += Wide<T>(2) * tree[1].parts * (e.x - prev);
        T old = len(1, 1);
        update(update, 1, 0, n, e);
        ans.perimeter += std::abs(len(1, 1) - old);
        prev = e.x;
    }
    ans.area = ans.at_least[1];
    return ans;
}

} // namespace geo


// 曼哈顿距离、最近邻和最小生成树。使用 long long，需确保坐标的和、差及距离不溢出。

#include <numeric>
#include <tuple>
namespace geo {

inline long long manhattan(IPoint a, IPoint b) { return std::abs(a.x - b.x) + std::abs(a.y - b.y); }
inline long long chebyshev(IPoint a, IPoint b) {
    return std::max(std::abs(a.x - b.x), std::abs(a.y - b.y));
}
// 映射到 (x+y,x-y) 后，原曼哈顿距离等于新坐标的切比雪夫距离。
inline IPoint manhattan_transform(IPoint p) { return {p.x + p.y, p.x - p.y}; }
// O(n) 求变换后包围盒的最大边长。
inline long long manhattan_diameter(const Polygon<long long> &p) {
    if (p.empty())
        return 0;
    auto a = manhattan_transform(p[0]), b = a;
    for (auto q : p) {
        auto [x, y] = manhattan_transform(q);
        a.x = std::min(a.x, x);
        a.y = std::min(a.y, y);
        b.x = std::max(b.x, x);
        b.y = std::max(b.y, y);
    }
    return chebyshev(a, b);
}
using WeightedEdge = std::tuple<long long, int, int>;
// 以交换坐标和取反遍历八个扇区，保留每点在各扇区的最近邻。
// 在 x'≥x 且 y'-x'≥y-x 的扇区，只需最小化 x'+y'。
inline std::vector<WeightedEdge> manhattan_candidates(Polygon<long long> p) {
    std::vector<WeightedEdge> edges;
    int n = p.size();
    std::vector<int> ids(n);
    std::iota(ids.begin(), ids.end(), 0);
    for (int pass = 0; pass < 8; ++pass) {
        std::sort(ids.begin(), ids.end(), [&](int i, int j) { return p[j] < p[i]; });
        std::vector<long long> z;
        for (auto a : p)
            z.push_back(a.x - a.y);
        std::sort(z.begin(), z.end());
        std::vector<int> bit(n + 1, -1);
        // 按 x 降序扫描，树状数组在离散化的 x-y 前缀中维护 x+y 最小的点。
        auto better = [&](int i, int j) {
            return j < 0 || (i >= 0 && p[i].x + p[i].y < p[j].x + p[j].y) ? i : j;
        };
        for (int i : ids) {
            int k = std::lower_bound(z.begin(), z.end(), p[i].x - p[i].y) - z.begin() + 1;
            int best = -1;
            for (int j = k; j; j -= j & -j)
                best = better(bit[j], best);
            if (best >= 0)
                edges.emplace_back(manhattan(p[i], p[best]), i, best);
            for (int j = k; j <= n; j += j & -j)
                bit[j] = better(i, bit[j]);
        }
        for (auto &a : p) {
            if (pass % 2)
                a.x = -a.x;
            else
                std::swap(a.x, a.y);
        }
    }
    return edges;
}
// O(n log n) 返回每点的另一个最近邻下标，单点集对应 -1。
inline std::vector<int> manhattan_nearest(const Polygon<long long> &p) {
    std::vector<int> ans(p.size(), -1);
    for (auto [w, i, j] : manhattan_candidates(p)) {
        for (int t = 0; t < 2; ++t) {
            if (ans[i] < 0 || manhattan(p[i], p[ans[i]]) > w)
                ans[i] = j;
            std::swap(i, j);
        }
    }
    return ans;
}
// 在候选边上跑 Kruskal，O(n log n)。可用 for (auto [w,i,j] : geo::manhattan_mst(p))
// 枚举树边，w 是距离，i 和 j 是原始下标。
inline std::vector<WeightedEdge> manhattan_mst(const Polygon<long long> &p) {
    auto edges = manhattan_candidates(p);
    std::sort(edges.begin(), edges.end());
    std::vector<WeightedEdge> out;
    std::vector<int> parent(p.size(), -1);
    auto root = [&](int x) {
        while (parent[x] >= 0)
            x = parent[x];
        return x;
    };
    for (auto [w, i, j] : edges) {
        int a = root(i), b = root(j);
        if (a == b)
            continue;
        if (parent[a] > parent[b])
            std::swap(a, b);
        parent[a] += parent[b];
        parent[b] = a;
        out.emplace_back(w, i, j);
    }
    return out;
}

} // namespace geo


// 静态二维 KD 树。平均构造 O(n log n)，最近邻查询最坏 O(n)。
// geo::KDTree<long long> tree(p);
// int j = tree.nearest(p[i],i);  // 排除自己，允许其他点和它重合

#include <numeric>
namespace geo {

template <class T> class KDTree {
    using P = Point2d<T>;
    Polygon<T> p;
    std::vector<int> id;
    // 按 x 和 y 交替取中位数，排列下标以保留输入点的编号。
    void build(int l, int r, bool y) {
        if (l >= r)
            return;
        int m = (l + r) / 2;
        std::nth_element(id.begin() + l, id.begin() + m, id.begin() + r,
                         [&](int i, int j) { return y ? p[i].y < p[j].y : p[i].x < p[j].x; });
        build(l, m, !y);
        build(m + 1, r, !y);
    }

  public:
    explicit KDTree(Polygon<T> a) : p(std::move(a)), id(p.size()) {
        std::iota(id.begin(), id.end(), 0);
        build(0, id.size(), false);
    }
    // 返回与 q 欧氏距离最小的原始下标，无可选点时返回 -1。
    int nearest(P q, int exclude = -1) const {
        int ans = -1;
        Wide<T> best = 0;
        auto search = [&](auto &&self, int l, int r, bool y) -> void {
            if (l >= r)
                return;
            int m = (l + r) / 2, i = id[m];
            auto v = q - p[i];
            if (i != exclude && (ans < 0 || v.norm2() < best)) {
                ans = i;
                best = v.norm2();
            }
            // 先搜索与 q 同侧的子树。到分割面的距离是另一侧所有距离的下界。
            Wide<T> d = y ? v.y : v.x;
            self(self, d < 0 ? l : m + 1, d < 0 ? m : r, !y);
            if (ans < 0 || d * d < best)
                self(self, d < 0 ? m + 1 : l, d < 0 ? r : m, !y);
        };
        search(search, 0, id.size(), false);
        return ans;
    }
};

} // namespace geo


// 整数输入的精确几何和浮点误差估计。精确运算使用带溢出检查的 128 位整数。
// auto p = geo::exact_intersection(l1,l2);  // l1、l2 为 Line<long long>
// 若 p 有值，p->x.num 和 p->x.den 分别是横坐标约分后的分子与正分母。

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


// 三维点和向量。空间构造统一使用 Vec3，即 Point3d<Real>。整数运算不会自动扩宽。

namespace geo {

template <class T> struct Point3d {
    T x{}, y{}, z{};
    Point3d operator+(Point3d b) const { return {x + b.x, y + b.y, z + b.z}; }
    Point3d operator-(Point3d b) const { return {x - b.x, y - b.y, z - b.z}; }
    Point3d operator-() const { return {-x, -y, -z}; }
    Point3d operator*(T k) const { return {x * k, y * k, z * k}; }
    Point3d operator/(T k) const { return {x / k, y / k, z / k}; }
    // 点积用于投影，叉积得到右手定则确定的法向量。
    T dot(Point3d b) const { return x * b.x + y * b.y + z * b.z; }
    Point3d cross(Point3d b) const {
        return {y * b.z - z * b.y, z * b.x - x * b.z, x * b.y - y * b.x};
    }
    // 混合积等于有向平行六面体体积，绝对值除以 6 得四面体体积。
    T triple(Point3d b, Point3d c) const { return dot(b.cross(c)); }
    T norm2() const { return dot(*this); }
    Real norm() const { return std::sqrt(Real(norm2())); }
    Point3d normalized() const {
        static_assert(std::is_floating_point_v<T>);
        assert(norm());
        return *this / norm();
    }
    friend std::istream &operator>>(std::istream &in, Point3d &p) {
        return in >> p.x >> p.y >> p.z;
    }
    friend std::ostream &operator<<(std::ostream &out, Point3d p) {
        return out << p.x << " " << p.y << " " << p.z;
    }
};
using Vec3 = Point3d<Real>;
inline Real distance(Vec3 a, Vec3 b) { return (a - b).norm(); }
// Rodrigues 公式。绕经过原点的非零轴 axis 按右手定则旋转 t 弧度。
// 绕过点 a 的轴旋转时使用 a + rotate(p-a,axis,t)。
inline Vec3 rotate(Vec3 p, Vec3 axis, Real t) {
    auto u = axis.normalized();
    return p * std::cos(t) + u.cross(p) * std::sin(t) + u * (u.dot(p) * (1 - std::cos(t)));
}
// 球心为原点时两条非零半径方向所对的较短大圆弧长，默认单位球。
inline Real great_circle(Vec3 a, Vec3 b, Real radius = 1) {
    return radius * std::atan2(a.cross(b).norm(), a.dot(b));
}

} // namespace geo


// 空间直线、平面、三角形及球。Line3d 用两个不同点构造，Plane 用平面上一点和非零法向量构造。
// 例如 geo::Plane xy{{0,0,0},{0,0,1}}; auto foot = geo::projection(xy,p);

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


// 三维增量凸包、多面体性质与最小覆盖球。输入 p 为 std::vector<geo::Vec3>。
// auto faces = geo::convex_hull3d(p);
// if (!faces.empty()) { auto body = geo::polyhedron(p,faces); }  // 面积、体积、重心

#include <array>
#include <map>
#include <numeric>
#include <random>
namespace geo {

using Face = std::array<int, 3>;
// 返回外向三角面，每个面存三个原始下标。少于四点或全部共面时返回空，最坏 O(n² log n)。
inline std::vector<Face> convex_hull3d(const std::vector<Vec3> &p) {
    int n = p.size();
    if (n < 4)
        return {};
    std::vector<int> order(n);
    std::iota(order.begin(), order.end(), 0);
    for (int i = 1; i <= 3; ++i) {
        // 依次选离首点、已选直线、已选平面最远的点，构成非退化初始四面体。
        auto norm = [&](int j) {
            auto u = p[order[j]] - p[0];
            if (i == 1)
                return u.norm();
            auto v = p[order[1]] - p[0];
            if (i == 2)
                return u.cross(v).norm();
            return std::abs(u.triple(v, p[order[2]] - p[0]));
        };
        for (int j = i + 1; j < n; ++j)
            if (norm(j) > norm(i))
                std::swap(order[i], order[j]);
        if (!sign(norm(i)))
            return {};
    }
    // 初始四面体的重心始终在凸包内部，可用来统一面朝向。
    Vec3 center{};
    for (int i = 0; i < 4; ++i)
        center = center + p[order[i]] / 4;
    auto side = [&](Face f, Vec3 q) {
        auto [a, b, c] = f;
        return (p[b] - p[a]).triple(p[c] - p[a], q - p[a]);
    };
    std::vector<Face> faces;
    for (int i = 0; i < 4; ++i) {
        Face f{order[i], order[(i + 1) % 4], order[(i + 2) % 4]};
        if (side(f, center) > 0)
            std::swap(f[0], f[1]);
        faces.push_back(f);
    }
    for (int i = 4; i < n; ++i) {
        int t = order[i];
        std::vector<Face> keep;
        // 删除新点可见的面。同一内部边的两个相反方向抵消，剩余轮廓边分别与新点连成面。
        std::map<std::pair<int, int>, int> horizon;
        for (auto f : faces) {
            if (sign(side(f, p[t])) <= 0) {
                keep.push_back(f);
                continue;
            }
            for (int j = 0; j < 3; ++j) {
                int a = f[j], b = f[(j + 1) % 3];
                if (!horizon.erase({b, a}))
                    horizon[{a, b}] = 1;
            }
        }
        for (auto &e : horizon)
            keep.push_back({e.first.first, e.first.second, t});
        faces.swap(keep);
    }
    return faces;
}
struct SolidProperties {
    Real area, volume;
    Vec3 centroid;
};
// 要求三角网格闭合、方向一致、体积非零。以 p[0] 为公共顶点分解成有向四面体，再按体积加权求重心。
inline SolidProperties polyhedron(const std::vector<Vec3> &p, const std::vector<Face> &faces) {
    Real s = 0, v = 0;
    Vec3 g{};
    for (auto [i, j, k] : faces) {
        auto a = p[i] - p[0], b = p[j] - p[0], c = p[k] - p[0];
        Real w = a.triple(b, c);
        v += w;
        g = g + (a + b + c) * w;
        s += area(Triangle3d{a, b, c});
    }
    assert(v != 0);
    return {s, std::abs(v) / 6, p[0] + g / (4 * v)};
}
namespace detail {
// 由一至四个边界点构造球。两点取直径，三点取所在平面的外接圆，四点解外接球。
inline std::optional<Sphere> through(const std::vector<Vec3> &p) {
    Vec3 a = p[0], w{};
    if (p.size() == 1)
        return Sphere{a, 0};
    auto u = p[1] - a;
    if (p.size() == 2)
        w = u / 2;
    else {
        auto v = p[2] - a, n = p.size() == 4 ? p[3] - a : u.cross(v);
        Real d = u.triple(v, n);
        if (d == 0)
            return {};
        w = (v.cross(n) * u.norm2() + n.cross(u) * v.norm2() +
             u.cross(v) * (p.size() == 4 ? n.norm2() : 0)) /
            (2 * d);
    }
    return Sphere{a + w, w.norm()};
}
// 边界点退化时，枚举子集并选能覆盖所有边界点的最小球。
inline Sphere boundary_ball(const std::vector<Vec3> &p) {
    if (auto s = through(p))
        return *s;
    Sphere best{{}, INFINITY};
    for (int m = 1; m < (1 << p.size()); ++m) {
        std::vector<Vec3> subset;
        for (size_t j = 0; j < p.size(); ++j)
            if (m >> j & 1)
                subset.push_back(p[j]);
        auto s = through(subset);
        if (s && s->r < best.r &&
            std::all_of(p.begin(), p.end(), [&](Vec3 a) { return contains(*s, a); }))
            best = *s;
    }
    return best;
}
} // namespace detail
// 随机增量法，空集返回空。每遇到球外点就固定它为边界点并重算此前的点，递归至多固定四点。
inline std::optional<Sphere> minimum_enclosing_sphere(std::vector<Vec3> p, unsigned seed = 42) {
    if (p.empty())
        return {};
    std::shuffle(p.begin(), p.end(), std::mt19937(seed));
    std::vector<Vec3> boundary;
    auto solve = [&](auto &&self, int n) -> Sphere {
        Sphere s = boundary.empty() ? Sphere{{}, -1} : detail::boundary_ball(boundary);
        if (boundary.size() == 4)
            return s;
        for (int i = 0; i < n; ++i)
            if (!contains(s, p[i])) {
                boundary.push_back(p[i]);
                s = self(self, i);
                boundary.pop_back();
            }
        return s;
    };
    return solve(solve, p.size());
}

} // namespace geo


// 二维 Delaunay 三角剖分、有限窗口内的 Voronoi 图与欧氏最小生成树。
// auto faces = geo::delaunay(p);  // p 为去重后的浮点点集
// auto cells = geo::voronoi(p,window);  // cells[i] 对应第 i 个站点，可直接求面积



namespace geo {

// 提升到抛物面，取三维凸包下表面的投影，返回逆时针三角形下标。最坏 O(n² log n)。
// 全共圆时从一个顶点作扇形剖分，共线时返回空。坐标过大时建议先平移缩放。
inline std::vector<Face> delaunay(const Polygon<Real> &p) {
    std::vector<Vec3> lift;
    for (auto a : p) {
        auto u = a - p[0];
        lift.push_back({u.x, u.y, u.norm2()});
    }
    std::vector<Face> out;
    auto faces = convex_hull3d(lift);
    if (faces.empty()) {
        auto h = convex_hull_indices(p);
        for (size_t i = 2; i < h.size(); ++i)
            out.push_back({h[0], h[i - 1], h[i]});
    } else
        for (auto [i, j, k] : faces)
            if (orient(p[i], p[j], p[k]) < 0)
                out.push_back({i, k, j});
    return out;
}
// 以凸多边形 window 为初始区域，逐条垂直平分线裁剪，只保留靠近当前站点的一侧。
// 窗口 m 个顶点、站点 n 个，最坏 O(n²(n+m))。重合站点会得到相同区域。
inline std::vector<Polygon<Real>> voronoi(const Polygon<Real> &p, const Polygon<Real> &window) {
    std::vector<Polygon<Real>> cells(p.size(), window);
    for (size_t i = 0; i < p.size(); ++i)
        for (size_t j = 0; j < p.size(); ++j)
            if (i != j && p[i] != p[j]) {
                cells[i] = convex_cut(cells[i], perpendicular_bisector(p[i], p[j]));
            }
    return cells;
}
// 稠密 Prim，O(n²) 时间、O(n) 辅助空间。返回树边端点下标，允许重合和共线。
inline std::vector<std::pair<int, int>> euclidean_mst(const Polygon<Real> &p) {
    int n = p.size();
    std::vector<int> parent(n, -1);
    std::vector<bool> used(n);
    std::vector<Real> d(n, INFINITY);
    std::vector<std::pair<int, int>> edges;
    for (int t = 0; t < n; ++t) {
        int i = -1;
        for (int j = 0; j < n; ++j)
            if (!used[j] && (i < 0 || d[j] < d[i]))
                i = j;
        if (t)
            edges.emplace_back(i, parent[i]);
        used[i] = true;
        for (int j = 0; j < n; ++j)
            if (auto w = (p[j] - p[i]).norm2(); w < d[j]) {
                d[j] = w;
                parent[j] = i;
            }
    }
    return edges;
}

} // namespace geo


// 增量凸包、支持删除的凸包、凸包分层和凸多边形三角剖分 DP。
// geo::DynamicHull<long long> ds; ds.insert({1,2}); ds.insert({2,3});
// ds.erase({1,2}); auto h = ds.hull();  // 删除后首次取凸包时重建

#include <set>
#include <map>
namespace geo {

// 仅插入时分别维护上下严格凸链。被新点淘汰的顶点不会再次出现，插入均摊 O(log n)。
template <class T> class IncrementalHull {
    using P = Point2d<T>;
    std::set<P> chains[2];
    static void add(std::set<P> &c, P p, int s) {
        auto [it, fresh] = c.insert(p);
        if (!fresh)
            return;
        // 若中间点破坏当前链的转向或与邻点共线，它不再是严格凸包顶点。
        auto bad = [&](auto i) {
            return i != c.begin() && std::next(i) != c.end() &&
                   orient(*std::prev(i), *i, *std::next(i)) * s <= 0;
        };
        if (bad(it)) {
            c.erase(it);
            return;
        }
        while (it != c.begin() && bad(std::prev(it)))
            c.erase(std::prev(it));
        while (std::next(it) != c.end() && bad(std::next(it)))
            c.erase(std::next(it));
    }

  public:
    void insert(P p) {
        add(chains[0], p, 1);
        add(chains[1], p, -1);
    }
    Polygon<T> hull() const {
        auto &l = chains[0];
        auto &r = chains[1];
        Polygon<T> out(l.begin(), l.end());
        if (r.size() > 2)
            out.insert(out.end(), std::next(r.rbegin()), std::prev(r.rend()));
        return out;
    }
};
// 保留所有输入点及其重复次数。删除后首次查询 O(n log n)，无删除时输出 O(h)。
template <class T> class DynamicHull {
    using P = Point2d<T>;
    std::multiset<P> points;
    IncrementalHull<T> current;
    bool dirty = false;

  public:
    void insert(P p) {
        points.insert(p);
        if (!dirty)
            current.insert(p);
    }
    // 只删除一个副本，若点不存在则返回 false。
    bool erase(P p) {
        auto i = points.find(p);
        if (i == points.end())
            return false;
        points.erase(i);
        dirty = true;
        return true;
    }
    Polygon<T> hull() {
        if (dirty) {
            current = {};
            for (auto p : points)
                current.insert(p);
            dirty = false;
        }
        return current.hull();
    }
};
// 逐层剥离边界上所有点，按原始下标返回从 1 开始的层号。重复点在同一层。
template <class T> std::vector<int> convex_layers(const Polygon<T> &p) {
    std::map<Point2d<T>, std::vector<int>> live;
    std::vector<int> layer(p.size());
    for (size_t i = 0; i < p.size(); ++i)
        live[p[i]].push_back(i);
    for (int k = 1; !live.empty(); ++k) {
        Polygon<T> q;
        for (auto &e : live)
            q.push_back(e.first);
        for (auto a : convex_hull(q, true)) {
            for (int i : live[a])
                layer[i] = k;
            live.erase(a);
        }
    }
    return layer;
}
// 最小代价三角剖分。cost(a,b,c) 接收三个顶点，总代价为各三角形代价之和。
// 按区间长度递增，枚举与边 (i,j) 构成三角形的第三点 k。O(n³) 时间，O(n²) 空间。
template <class T, class Cost> Real convex_triangulation_dp(const Polygon<T> &p, Cost cost) {
    int n = p.size();
    if (n < 3)
        return 0;
    std::vector<std::vector<Real>> dp(n, std::vector<Real>(n));
    for (int len = 2; len < n; ++len)
        for (int i = 0; i + len < n; ++i) {
            int j = i + len;
            dp[i][j] = INFINITY;
            for (int k = i + 1; k < j; ++k)
                dp[i][j] = std::min(dp[i][j], dp[i][k] + dp[k][j] + cost(p[i], p[k], p[j]));
        }
    return dp[0][n - 1];
}

} // namespace geo


// 线段相交扫描、极角排序和旋转扫描线。方向比较建议使用整数坐标。

#include <set>
#include <numeric>
namespace geo {

// Shamos–Hoey 扫描线，O(n log n) 返回任意一对相交线段的下标，无交返回空。端点接触也算相交。
template <class T> std::optional<std::pair<int, int>> any_intersection(std::vector<Segment<T>> s) {
    using P = Point2d<T>;
    std::vector<std::pair<P, int>> events;
    for (int i = 0; i < int(s.size()); ++i) {
        auto &e = s[i];
        if (e.b < e.a)
            std::swap(e.a, e.b);
        events.emplace_back(e.a, -i - 1);
        events.emplace_back(e.b, i);
    }
    std::sort(events.begin(), events.end());
    // 在较晚出现的左端点处比较纵向顺序。竖直线段从下端点插入。
    auto less = [&](int i, int j) {
        auto a = s[i], b = s[j];
        if (a.a == b.a)
            return i < j;
        if (a.a.x == b.a.x)
            return a.a.y < b.a.y;
        int d = a.a < b.a ? orient(a.a, a.b, b.a) : -orient(b.a, b.b, a.a);
        return d ? d > 0 : i < j;
    };
    std::set<int, decltype(less)> active(less);
    // 只检查新成为邻居的线段。插入时检查两侧，删除时检查两侧之间。
    for (auto event : events) {
        int id = event.second;
        if (id < 0) {
            int i = -id - 1;
            auto it = active.insert(i).first;
            if (it != active.begin() && intersects(s[i], s[*std::prev(it)]))
                return std::pair{i, *std::prev(it)};
            if (std::next(it) != active.end() && intersects(s[i], s[*std::next(it)]))
                return std::pair{i, *std::next(it)};
        } else {
            auto it = active.find(id);
            if (it != active.begin() && std::next(it) != active.end()) {
                int a = *std::prev(it), b = *std::next(it);
                if (intersects(s[a], s[b]))
                    return std::pair{a, b};
            }
            active.erase(it);
        }
    }
    return {};
}
// 返回绕中心按极角递增的原始下标，不改变输入点序。
template <class T> std::vector<int> angular_order(const Polygon<T> &p, Point2d<T> center) {
    std::vector<int> order(p.size());
    std::iota(order.begin(), order.end(), 0);
    std::sort(order.begin(), order.end(),
              [&](int a, int b) { return argument_less(p[a] - center, p[b] - center); });
    return order;
}
// 点必须互不重合。投影方向转过半圈，按角度枚举所有相邻交换，O(n² log n)。
// geo::rotating_swaps(p, [&](const auto& order,int a,int b){ ... });
// 回调发生在交换前，order[a] 和 order[b] 为原始点号。不要修改 order 或长期保存其引用。
template <class T, class Callback> void rotating_swaps(const Polygon<T> &p, Callback visit) {
    struct Event {
        Point2d<T> dir;
        int i, j;
    };
    std::vector<Event> events;
    int n = p.size();
    std::vector<int> order(n), pos(n);
    std::iota(order.begin(), order.end(), 0);
    std::sort(order.begin(), order.end(),
              [&](int i, int j) { return p[i].y != p[j].y ? p[i].y < p[j].y : p[i].x < p[j].x; });
    for (int i = 0; i < n; ++i) {
        pos[order[i]] = i;
        for (int j = i + 1; j < n; ++j)
            events.push_back({p[order[j]] - p[order[i]], order[i], order[j]});
    }
    std::sort(events.begin(), events.end(), [](auto a, auto b) {
        auto d = a.dir.det(b.dir);
        return d ? d > 0 : a.i != b.i ? a.i < b.i : a.j < b.j;
    });
    for (size_t l = 0, r; l < events.size(); l = r) {
        r = l;
        std::set<int> affected;
        while (r < events.size() && !events[l].dir.det(events[r].dir)) {
            auto e = events[r++];
            affected.insert(pos[e.i]);
            affected.insert(pos[e.j]);
        }
        // 相同角度下，分别反转每组投影重合的连续区间。整批完成后才是新的投影顺序。
        while (!affected.empty()) {
            int i = *affected.begin(), j;
            j = i + 1;
            while (j < n && !events[l].dir.det(p[order[j]] - p[order[i]]))
                ++j;
            affected.erase(affected.begin(), affected.lower_bound(j));
            for (int k = j - 1; k > i; --k)
                for (int a = i; a < k; ++a) {
                    int b = a + 1;
                    visit(order, a, b);
                    std::swap(order[a], order[b]);
                    pos[order[a]] = a;
                    pos[order[b]] = b;
                }
        }
    }
}

} // namespace geo


// 将线段交点作为顶点拆边，构造平面图的半边与边界游走。两两求交，适合中小规模。
// auto g = geo::arrangement(segments);
// int id = g.locate_face(q);  // id >= 0 时用 g.walks[id] 访问对应边界

#include <set>
#include <map>
namespace geo {

struct Arrangement {
    // 每条无向边有两条半边。twin 指反向半边，next 沿左侧区域的边界前进。
    struct HalfEdge {
        int from, to, twin, next, walk;
    };
    Polygon<Real> vertices;
    std::vector<HalfEdge> edges;
    std::vector<Polygon<Real>> walks;
    // 返回包含 p 的面积最小的正向边界编号，外部返回 -1。非连通图的多个边界不会自动合并成一个带孔面。
    int locate_face(Point p) const {
        int best = -1;
        for (int i = 0; i < int(walks.size()); ++i)
            if (area2(walks[i]) > 0 && locate(walks[i], p) != Location::Outside &&
                (best < 0 || area(walks[i]) < area(walks[best])))
                best = i;
        return best;
    }
};
inline Arrangement arrangement(const std::vector<Segment<Real>> &s) {
    Arrangement g;
    std::vector<std::vector<int>> adj;
    std::multimap<Real, int> by_x;
    // 先按横坐标缩小搜索范围，再按距离容差合并同一交点。
    auto vertex = [&](Point p) {
        for (auto it = by_x.lower_bound(p.x - eps); it != by_x.end() && it->first <= p.x + eps;
             ++it)
            if (near(g.vertices[it->second], p))
                return it->second;
        int k = g.vertices.size();
        g.vertices.push_back(p);
        adj.emplace_back();
        by_x.emplace(p.x, k);
        return k;
    };
    std::set<std::pair<int, int>> used;
    for (auto e : s) {
        Polygon<Real> points{e.a, e.b};
        for (auto f : s)
            for (auto p : intersection(e, f))
                points.push_back(p);
        std::sort(points.begin(), points.end(),
                  [&](Point a, Point b) { return (a - e.a).norm2() < (b - e.a).norm2(); });
        int a = vertex(e.a);
        for (auto p : points) {
            int b = vertex(p);
            if (a != b && used.emplace(std::min(a, b), std::max(a, b)).second) {
                int i = g.edges.size();
                adj[a].push_back(i);
                adj[b].push_back(i + 1);
                g.edges.push_back({a, b, i + 1, -1, -1});
                g.edges.push_back({b, a, i, -1, -1});
            }
            a = b;
        }
    }
    // 出边按极角排序。沿入边到达顶点后，取其反向边的顺时针相邻边以保持区域在左侧。
    for (auto &ids : adj) {
        auto dir = [&](int i) {
            auto e = g.edges[i];
            return g.vertices[e.to] - g.vertices[e.from];
        };
        std::sort(ids.begin(), ids.end(),
                  [&](int i, int j) { return argument_less(dir(i), dir(j)); });
        for (size_t k = 0; k < ids.size(); ++k)
            g.edges[ids[k] ^ 1].next = ids[(k + ids.size() - 1) % ids.size()];
    }
    for (int i = 0; i < int(g.edges.size()); ++i)
        if (g.edges[i].walk < 0) {
            Polygon<Real> walk;
            for (int j = i; g.edges[j].walk < 0; j = g.edges[j].next) {
                g.edges[j].walk = g.walks.size();
                walk.push_back(g.vertices[g.edges[j].from]);
            }
            g.walks.push_back(walk);
        }
    return g;
}

} // namespace geo


// 迭代近似求几何中位数和最小面积覆盖椭圆。每轮 O(n)，iterations 为迭代上限。

#include <optional>
namespace geo {

// 修正 Weiszfeld 法求到所有点距离之和最小的位置。要求非空，重复点按重数计入。
inline Point geometric_median(const Polygon<Real> &p, int iterations = 1000) {
    assert(!p.empty());
    Point x{};
    for (auto q : p)
        x = x + q / Real(p.size());
    while (iterations--) {
        Point g{};
        int m = 0;
        Real sum = 0;
        for (auto q : p) {
            Real d = distance(x, q);
            if (d <= eps) {
                ++m;
                continue;
            }
            g = g + (q - x) / d;
            sum += 1 / d;
        }
        // 若当前迭代点与 m 个输入点重合，这些点能抵消大小不超过 m 的合力，避免除以零。
        if (g.norm() <= m + eps)
            break;
        Point step = g * ((1 - m / g.norm()) / sum);
        x = x + step;
        if (step.norm() <= eps)
            break;
    }
    return x;
}
// 二次型以 center 为原点，evaluate(p) ≤ 1 表示点在椭圆内或边界上。
struct Ellipse {
    Point center;
    Real xx, xy, yy;
    Real evaluate(Point p) const {
        auto [x, y] = p - center;
        return xx * x * x + 2 * xy * x * y + yy * y * y;
    }
    Real area() const { return pi / std::sqrt(xx * yy - xy * xy); }
};
// Khachiyan 迭代。点集需含三个不共线的点，协方差矩阵退化时返回空。
// 例如 if (auto e = geo::enclosing_ellipse(p)) 可用 e->area() 读取近似面积。
inline std::optional<Ellipse> enclosing_ellipse(const Polygon<Real> &p, int iterations = 5000,
                                                Real tol = 1e-5L) {
    if (p.size() < 3)
        return {};
    std::vector<Real> w(p.size(), 1.L / p.size());
    for (int step = 0;; ++step) {
        Point c{};
        for (size_t i = 0; i < p.size(); ++i)
            c = c + p[i] * w[i];
        Real a = 0, b = 0, d = 0;
        for (size_t i = 0; i < p.size(); ++i) {
            auto [x, y] = p[i] - c;
            a += w[i] * x * x;
            b += w[i] * x * y;
            d += w[i] * y * y;
        }
        Real det = a * d - b * b;
        if (det <= 0)
            return {};
        Ellipse e{c, d / det, -b / det, a / det};
        size_t j = 0;
        Real high = 0;
        for (size_t i = 0; i < p.size(); ++i)
            if (auto v = e.evaluate(p[i]); v > high) {
                high = v;
                j = i;
            }
        // 停止时按当前最大二次型值调整尺度，让最远点落在边界上。
        if (high <= 2 + tol || step >= iterations) {
            e.xx /= high;
            e.xy /= high;
            e.yy /= high;
            return e;
        }
        // 增加最远点的权重，其余权重等比例缩小，保持权重之和为 1。
        Real t = (high - 2) / (3 * high);
        for (auto &x : w)
            x *= 1 - t;
        w[j] += t;
    }
}

} // namespace geo



// 凸包的支撑线应用。输入均为 convex_hull 默认生成的严格逆时针凸包。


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
} // namespace geo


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
} // namespace detail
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
} // namespace geo


// 整数简单多边形与无限直线的公共长度，含边界。O(n log n) 时间，O(n) 空间。
// 例如 geo::intersection_length(p, geo::Line<long long>{{0,0},{1,0}}) 求 x 轴截长。
// 定点小数可先统一放大到整数，最后将长度除以放大倍数。

namespace geo {
template <class T, std::enable_if_t<std::is_integral_v<T>, int> = 0>
Real intersection_length(const Polygon<T> &p, Line<T> line) {
    auto d = line.b - line.a;
    assert(d.norm2() > 0);
    std::vector<Real> crossings;
    std::vector<std::pair<Real, Real>> intervals;
    for (size_t i = 0; i < p.size(); ++i) {
        auto a = p[i] - line.a, b = p[(i + 1) % p.size()] - line.a;
        auto x = d.det(a), y = d.det(b);
        // 将恰好在线上的顶点统一归入非正侧。穿越顶点计一次，相切计零或两次。
        if ((x > 0) != (y > 0)) {
            // 参数 t 满足 t*d 在 ab 上。叉积在整数域计算，最后才做除法。
            crossings.push_back(Real(a.det(b)) / Real(y - x));
        } else if (!x && !y) {
            // 与直线重合的边单独保留，之后取并，避免遗漏或重复计数。
            Real l = Real(a.dot(d)) / d.norm2(), r = Real(b.dot(d)) / d.norm2();
            intervals.emplace_back(std::min(l, r), std::max(l, r));
        }
    }
    std::sort(crossings.begin(), crossings.end());
    for (size_t i = 1; i < crossings.size(); i += 2)
        intervals.emplace_back(crossings[i - 1], crossings[i]);
    std::sort(intervals.begin(), intervals.end());
    Real len = 0, end = -INFINITY;
    for (auto [l, r] : intervals) {
        len += std::max(0.L, r - std::max(end, l));
        end = std::max(end, r);
    }
    return len * d.norm();
}
} // namespace geo

