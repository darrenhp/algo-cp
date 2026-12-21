#pragma once
// 三角形外接圆和内切圆。三点共线时返回空，调用前可用 if (auto c = circumcircle(a,b,c0)) 检查。
#include "circle.hpp"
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
