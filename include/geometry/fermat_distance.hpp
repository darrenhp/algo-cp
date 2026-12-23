#pragma once
#include <algorithm>
#include <cmath>
#include "point2d.hpp"

// 三点距离和最小值 · O(1)
// 返回距离和，不返回坐标。使用浮点坐标，整数点可先转成 Point。
namespace geo {
inline Real fermat_distance(Point a, Point b, Point c) {
    Real x = distance(a, b), y = distance(b, c), z = distance(c, a);
    if (x > z)
        std::swap(x, z);
    if (y > z)
        std::swap(y, z);
    if (z * z >= x * x + y * y + x * y)
        return x + y;
    Real twice = std::abs((b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x));
    return std::sqrt((x * x + y * y + z * z) / 2 + std::sqrt(Real(3)) * twice);
}
} // namespace geo
