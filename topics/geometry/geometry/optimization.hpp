#pragma once
// 迭代近似求几何中位数和最小面积覆盖椭圆。每轮 O(n)，iterations 为迭代上限。
#include "point2d.hpp"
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
