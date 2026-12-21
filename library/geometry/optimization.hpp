
// 迭代近似求几何中位数和最小面积覆盖椭圆。每轮 O(n)，iterations 为迭代上限。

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
