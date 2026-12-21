#pragma once
// 二维 Delaunay 三角剖分、有限窗口内的 Voronoi 图与欧氏最小生成树。
// auto faces = geo::delaunay(p);  // p 为去重后的浮点点集
// auto cells = geo::voronoi(p,window);  // cells[i] 对应第 i 个站点，可直接求面积
#include "polyhedron.hpp"
#include "calipers.hpp"
#include "linear.hpp"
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
