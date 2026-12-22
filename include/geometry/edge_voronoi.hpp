#pragma once
#include <cassert>
#include <cmath>
#include <vector>
#include "point2d.hpp"

// 凸多边形边 Voronoi 图 · 单个区域 O(n²)，全部 O(n³)
// 严格凸多边形按逆时针排列，不重复首点。第 i 条边从点 i 到下一点，编号从 0 开始。浮点并列边界可由多个区域共享。
namespace geo {
inline Polygon<Real> edge_voronoi_cell(const Polygon<Real> &p, int i) {
    int n = p.size();
    assert(n >= 3 && 0 <= i && i < n);
    auto normal = [&](int j) { return (p[(j + 1) % n] - p[j]).rot90().normalized(); };
    Point ni = normal(i);
    Polygon<Real> a = p;
    for (int j = 0; j < n && !a.empty(); ++j)
        if (i != j) {
            auto nj = normal(j);
            auto diff = [&](Point x) {
                auto z = ni.dot(x - p[i]) - nj.dot(x - p[j]);
                return std::abs(z) <= eps ? Real(0) : z;
            };
            Polygon<Real> b;
            for (int k = 0; k < int(a.size()); ++k) {
                auto u = a[k], v = a[(k + 1) % a.size()];
                auto x = diff(u), y = diff(v);
                if (x <= 0)
                    b.push_back(u);
                if ((x < 0 && y > 0) || (x > 0 && y < 0))
                    b.push_back(u + (v - u) * (x / (x - y)));
            }
            a.swap(b);
        }
    return a;
}
inline std::vector<Polygon<Real>> edge_voronoi(const Polygon<Real> &p) {
    std::vector<Polygon<Real>> out;
    for (int i = 0; i < int(p.size()); ++i)
        out.push_back(edge_voronoi_cell(p, i));
    return out;
}
} // namespace geo
