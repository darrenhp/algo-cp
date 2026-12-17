#pragma once
// 三维点和向量。空间构造统一使用 Vec3，即 Point3d<Real>。整数运算不会自动扩宽。
#include "point2d.hpp"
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
