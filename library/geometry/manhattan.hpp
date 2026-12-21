
// 曼哈顿距离、最近邻和最小生成树。使用 long long，需确保坐标的和、差及距离不溢出。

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
