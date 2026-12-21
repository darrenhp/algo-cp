
// 三维增量凸包、多面体性质与最小覆盖球。输入 p 为 std::vector<geo::Vec3>。
// auto faces = geo::convex_hull3d(p);
// if (!faces.empty()) { auto body = geo::polyhedron(p,faces); }  // 面积、体积、重心

// 空间直线、平面、三角形及球。Line3d 用两个不同点构造，Plane 用平面上一点和非零法向量构造。
// 例如 geo::Plane xy{{0,0,0},{0,0,1}}; auto foot = geo::projection(xy,p);

// 三维点和向量。空间构造统一使用 Vec3，即 Point3d<Real>。整数运算不会自动扩宽。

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
