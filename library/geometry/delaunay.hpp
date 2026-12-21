
// 二维 Delaunay 三角剖分、有限窗口内的 Voronoi 图与欧氏最小生成树。
// auto faces = geo::delaunay(p);  // p 为去重后的浮点点集
// auto cells = geo::voronoi(p,window);  // cells[i] 对应第 i 个站点，可直接求面积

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


// 凸包下标、最远点对与旋转卡壳。以下示例假设 p 是至少含两个点的散点集。
// auto h = geo::convex_hull(p);
// auto [i, j] = geo::furthest_pair_indices(p);  // 原数组下标
// auto box = geo::bounding_boxes(h);
// auto a = geo::area(box.min_area);             // 最小外接矩形面积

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


// 分治求平面最近点对，O(n log n) 时间、O(n) 辅助空间。少于两点返回空，允许重复点。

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
