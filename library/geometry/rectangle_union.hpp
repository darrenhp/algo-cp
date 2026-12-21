
// 轴对齐矩形扫描线。输入顺序为左下角、右上角，忽略宽或高非正的矩形。
// std::vector<geo::Box<long long>> boxes{{0,0,2,2},{1,0,3,2}};
// auto u = geo::rectangle_union(boxes,2);  // 面积 6，周长 10，u.at_least[2] 为 2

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
