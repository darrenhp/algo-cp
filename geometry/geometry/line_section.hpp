#pragma once
// 整数简单多边形与无限直线的公共长度，含边界。O(n log n) 时间，O(n) 空间。
// 例如 geo::intersection_length(p, geo::Line<long long>{{0,0},{1,0}}) 求 x 轴截长。
// 定点小数可先统一放大到整数，最后将长度除以放大倍数。
#include "line.hpp"
namespace geo {
template <class T, std::enable_if_t<std::is_integral_v<T>, int> = 0>
Real intersection_length(const Polygon<T> &p, Line<T> line) {
    auto d = line.b - line.a;
    assert(d.norm2() > 0);
    std::vector<Real> crossings;
    std::vector<std::pair<Real, Real>> intervals;
    for (size_t i = 0; i < p.size(); ++i) {
        auto a = p[i] - line.a, b = p[(i + 1) % p.size()] - line.a;
        auto x = d.det(a), y = d.det(b);
        // 将恰好在线上的顶点统一归入非正侧。穿越顶点计一次，相切计零或两次。
        if ((x > 0) != (y > 0)) {
            // 参数 t 满足 t*d 在 ab 上。叉积在整数域计算，最后才做除法。
            crossings.push_back(Real(a.det(b)) / Real(y - x));
        } else if (!x && !y) {
            // 与直线重合的边单独保留，之后取并，避免遗漏或重复计数。
            Real l = Real(a.dot(d)) / d.norm2(), r = Real(b.dot(d)) / d.norm2();
            intervals.emplace_back(std::min(l, r), std::max(l, r));
        }
    }
    std::sort(crossings.begin(), crossings.end());
    for (size_t i = 1; i < crossings.size(); i += 2)
        intervals.emplace_back(crossings[i - 1], crossings[i]);
    std::sort(intervals.begin(), intervals.end());
    Real len = 0, end = -INFINITY;
    for (auto [l, r] : intervals) {
        len += std::max(0.L, r - std::max(end, l));
        end = std::max(end, r);
    }
    return len * d.norm();
}
} // namespace geo
