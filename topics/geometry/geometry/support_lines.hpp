#pragma once
// 凸包的支撑线应用。输入均为 convex_hull 默认生成的严格逆时针凸包。
#include "rotating_calipers.hpp"
#include "convex_polygon.hpp"
#include <array>
namespace geo {
// 最小面积外接平行四边形。返回四个逆时针浮点顶点，面积可直接用 area(box)。
// 例如 auto box = geo::minimum_area_parallelogram(geo::convex_hull(p));
// 空集返回空，点或线段返回重复端点。O(n²) 时间，O(n) 辅助空间。
template <class T> Polygon<Real> minimum_area_parallelogram(const Polygon<T> &h) {
    int n = h.size();
    if (!n)
        return {};
    if (n < 3)
        return {Point(h.front()), Point(h.back()), Point(h.back()), Point(h.front())};
    // 最优解两组对边各有一条可贴紧凸包边。先求每个候选方向的支撑带宽度乘边长。
    std::vector<Wide<T>> span(n);
    auto edge = [&](int i) { return h[(i + 1) % n] - h[i]; };
    rotating_calipers(h, [&](int i, int j) { span[i] = edge(i).det(h[j] - h[i]); });
    Real best = INFINITY;
    Polygon<Real> box;
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j) {
            auto u = edge(i), v = edge(j);
            Real det = u.det(v);
            if (det == 0)
                continue;
            // 两条带相交的面积为宽度之积除以夹角正弦，约去两条边长。
            Real score = Real(span[i]) * Real(span[j]) / std::abs(det);
            if (score >= best)
                continue;
            best = score;
            auto p = Point(h[i]) + Point(u) * (Real((h[j] - h[i]).det(v)) / det);
            auto a = Point(u) * (-Real(span[j]) / det), b = Point(v) * (Real(span[i]) / det);
            if (det > 0)
                std::swap(a, b);
            box = {p, p + a, p + a + b, p + b};
        }
    return box;
}

struct HullTangent {
    int first, second;
    bool inner;
};
// 两个严格分离、各至少三点的凸包。返回两条外公切线与两条内公切线。
// 对每个结果 t，用 Line<T>{a[t.first],b[t.second]} 取直线。inner 为真表示两凸包分居两侧。
// 切线与边重合时任选一个接触顶点。对 b 预处理，再逐点二分，O(m+n log m)。
template <class T>
std::vector<HullTangent> common_tangents(const Polygon<T> &a, const Polygon<T> &b) {
    int n = a.size(), m = b.size();
    assert(n >= 3 && m >= 3);
    ConvexPolygon<T> poly(b);
    std::array<bool, 4> used{};
    std::vector<HullTangent> out;
    for (int i = 0; i < n; ++i) {
        auto [left, right] = poly.tangents(a[i]);
        for (int j : {left, right}) {
            auto side = [&](const auto &p, int k, int size) {
                int x = orient(a[i], b[j], p[(k + 1) % size]);
                int y = orient(a[i], b[j], p[(k + size - 1) % size]);
                return x * y < 0 ? 0 : x ? x : y;
            };
            // 凸性保证只需检查接触点相邻的两条边。两侧符号唯一标识四种公切线。
            int x = side(a, i, n), y = side(b, j, m);
            if (!x || !y)
                continue;
            int key = 2 * (x > 0) + (y > 0);
            if (!used[key]) {
                used[key] = true;
                out.push_back({i, j, x != y});
            }
        }
    }
    return out;
}
} // namespace geo
