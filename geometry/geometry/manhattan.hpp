#pragma once
// 曼哈顿距离、最近邻和最小生成树。使用 long long，需确保坐标的和、差及距离不溢出。
#include "point2d.hpp"
#include <numeric>
#include <tuple>
namespace geo {

inline long long manhattan(IPoint a, IPoint b) { return std::abs(a.x - b.x) + std::abs(a.y - b.y); }
inline long long chebyshev(IPoint a, IPoint b) {
    return std::max(std::abs(a.x - b.x), std::abs(a.y - b.y));
}
// 映射到 (x+y,x-y) 后，原曼哈顿距离等于新坐标的切比雪夫距离。
inline IPoint manhattan_transform(IPoint p) { return {p.x + p.y, p.x - p.y}; }
// O(n) 求变换后包围盒的最大边长。
inline long long manhattan_diameter(const Polygon<long long> &p) {
    if (p.empty())
        return 0;
    auto a = manhattan_transform(p[0]), b = a;
    for (auto q : p) {
        auto [x, y] = manhattan_transform(q);
        a.x = std::min(a.x, x);
        a.y = std::min(a.y, y);
        b.x = std::max(b.x, x);
        b.y = std::max(b.y, y);
    }
    return chebyshev(a, b);
}
using WeightedEdge = std::tuple<long long, int, int>;
// 以交换坐标和取反遍历八个扇区，保留每点在各扇区的最近邻。
// 在 x'≥x 且 y'-x'≥y-x 的扇区，只需最小化 x'+y'。
inline std::vector<WeightedEdge> manhattan_candidates(Polygon<long long> p) {
    std::vector<WeightedEdge> edges;
    int n = p.size();
    std::vector<int> ids(n);
    std::iota(ids.begin(), ids.end(), 0);
    for (int pass = 0; pass < 8; ++pass) {
        std::sort(ids.begin(), ids.end(), [&](int i, int j) { return p[j] < p[i]; });
        std::vector<long long> z;
        for (auto a : p)
            z.push_back(a.x - a.y);
        std::sort(z.begin(), z.end());
        std::vector<int> bit(n + 1, -1);
        // 按 x 降序扫描，树状数组在离散化的 x-y 前缀中维护 x+y 最小的点。
        auto better = [&](int i, int j) {
            return j < 0 || (i >= 0 && p[i].x + p[i].y < p[j].x + p[j].y) ? i : j;
        };
        for (int i : ids) {
            int k = std::lower_bound(z.begin(), z.end(), p[i].x - p[i].y) - z.begin() + 1;
            int best = -1;
            for (int j = k; j; j -= j & -j)
                best = better(bit[j], best);
            if (best >= 0)
                edges.emplace_back(manhattan(p[i], p[best]), i, best);
            for (int j = k; j <= n; j += j & -j)
                bit[j] = better(i, bit[j]);
        }
        for (auto &a : p) {
            if (pass % 2)
                a.x = -a.x;
            else
                std::swap(a.x, a.y);
        }
    }
    return edges;
}
// O(n log n) 返回每点的另一个最近邻下标，单点集对应 -1。
inline std::vector<int> manhattan_nearest(const Polygon<long long> &p) {
    std::vector<int> ans(p.size(), -1);
    for (auto [w, i, j] : manhattan_candidates(p)) {
        for (int t = 0; t < 2; ++t) {
            if (ans[i] < 0 || manhattan(p[i], p[ans[i]]) > w)
                ans[i] = j;
            std::swap(i, j);
        }
    }
    return ans;
}
// 在候选边上跑 Kruskal，O(n log n)。可用 for (auto [w,i,j] : geo::manhattan_mst(p))
// 枚举树边，w 是距离，i 和 j 是原始下标。
inline std::vector<WeightedEdge> manhattan_mst(const Polygon<long long> &p) {
    auto edges = manhattan_candidates(p);
    std::sort(edges.begin(), edges.end());
    std::vector<WeightedEdge> out;
    std::vector<int> parent(p.size(), -1);
    auto root = [&](int x) {
        while (parent[x] >= 0)
            x = parent[x];
        return x;
    };
    for (auto [w, i, j] : edges) {
        int a = root(i), b = root(j);
        if (a == b)
            continue;
        if (parent[a] > parent[b])
            std::swap(a, b);
        parent[a] += parent[b];
        parent[b] = a;
        out.emplace_back(w, i, j);
    }
    return out;
}

} // namespace geo
