#pragma once
// 随机增量法求最小覆盖圆，随机顺序下期望 O(n)。空集返回空，seed 用于复现打乱顺序。
// 整数点集 p 可用 geo::Polygon<geo::Real> f(p.begin(), p.end()) 转换后传入。
#include "triangle.hpp"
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
