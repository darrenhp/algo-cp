#pragma once
// 圆与多边形交面积、圆覆盖面积、定半径圆最大覆盖点数。
// auto s = geo::circle_coverage(disks);  // s[k] 为至少覆盖 k 次的面积
// 非空时 s[1] 为并面积。恰好 k 次的面积用 s[k]-s[k+1]，最后一项直接取 s.back()。
#include "circle_geometry.hpp"
namespace geo {

// 计算以圆心为首点、a 和 b 为另两点的三角形与圆盘的有向交面积。
inline Real signed_disk_triangle(Circle c, Point a, Point b) {
    Polygon<Real> path{a};
    auto d = b - a;
    if (d.norm2() == 0)
        return 0;
    for (auto p : intersection(c, Line<Real>{a, b}))
        if ((p - a).dot(p - b) < 0)
            path.push_back(p);
    path.push_back(b);
    Real sum = 0;
    // 按交点分段。段中点在圆内时累加三角形，否则累加扇形。
    for (size_t i = 1; i < path.size(); ++i) {
        auto u = path[i - 1] - c.center, v = path[i] - c.center;
        sum += ((u + v) / 2).norm() <= c.r ? u.det(v) / 2 : sector_area(c.r, directed_angle(u, v));
    }
    return sum;
}
// 简单多边形按有向边累加，最后取绝对值。凹多边形也适用，O(n)。
inline Real overlap_area(Circle c, const Polygon<Real> &p) {
    Real sum = 0;
    for (size_t i = 0; i < p.size(); ++i)
        sum += signed_disk_triangle(c, p[i], p[(i + 1) % p.size()]);
    return std::abs(sum);
}
namespace detail {
using Events = std::vector<std::pair<Real, int>>;
// 把跨越 -π 与 π 分界的弧拆到两端，count 记录扫描开始时已有的覆盖数。
inline void add_arc(Events &e, Real mid, Real half, int &count) {
    Real a = mid - half, b = mid + half;
    if (a < -pi) {
        a += 2 * pi;
        ++count;
    }
    if (b > pi) {
        b -= 2 * pi;
        ++count;
    }
    e.emplace_back(a, 1);
    e.emplace_back(b, -1);
}
} // namespace detail
// 逐圆做极角扫描，用格林公式累加每段圆弧对对应层面积的贡献。O(n² log n)。
inline std::vector<Real> circle_coverage(const std::vector<Circle> &disks) {
    std::vector<Real> area(disks.size() + 1);
    for (size_t i = 0; i < disks.size(); ++i) {
        auto a = disks[i];
        if (!a.r)
            continue;
        detail::Events events{{pi, 0}};
        int count = 1;
        for (size_t j = 0; j < disks.size(); ++j)
            if (i != j) {
                auto b = disks[j];
                auto v = b.center - a.center;
                Real d = v.norm();
                if (near(a.center, b.center) && !sign(a.r - b.r)) {
                    // 重合圆按下标依次分配到不同覆盖层，避免同一层重复积分。
                    count += j < i;
                    continue;
                }
                if (d + a.r <= b.r) {
                    ++count;
                    continue;
                }
                if (d >= a.r + b.r || d + b.r <= a.r)
                    continue;
                Real t = std::acos(
                    std::clamp((d * d + a.r * a.r - b.r * b.r) / (2 * d * a.r), -1.L, 1.L));
                detail::add_arc(events, v.arg(), t, count);
            }
        std::sort(events.begin(), events.end());
        Real prev = -pi;
        auto radial = [&](Real t) { return Point{std::cos(t), std::sin(t)} * a.r; };
        for (auto [t, delta] : events) {
            area[count] += sector_area(a.r, t - prev) + a.center.det(radial(t) - radial(prev)) / 2;
            count += delta;
            prev = t;
        }
    }
    return area;
}
inline Real circle_union_area(const std::vector<Circle> &c) {
    return c.empty() ? 0 : circle_coverage(c)[1];
}
// 用半径 r 的闭圆盘覆盖尽可能多的点。固定一个边界点 a，扫描圆心可行角度。
// 同角度先处理进入事件以计入边界，重复点按出现次数计算。O(n² log n)。
inline int maximum_circle_cover(const Polygon<Real> &p, Real r) {
    int best = 0;
    for (auto a : p) {
        detail::Events events;
        int count = 0;
        for (auto b : p) {
            auto v = b - a;
            Real d = v.norm();
            if (!d)
                ++count;
            else if (d <= 2 * r)
                detail::add_arc(events, v.arg(), std::acos(d / (2 * r)), count);
        }
        std::sort(events.begin(), events.end(), [](auto x, auto y) {
            return x.first != y.first ? x.first < y.first : x.second > y.second;
        });
        best = std::max(best, count);
        for (auto e : events) {
            count += e.second;
            best = std::max(best, count);
        }
    }
    return best;
}

} // namespace geo
