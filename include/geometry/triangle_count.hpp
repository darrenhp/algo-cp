#pragma once
#include <algorithm>
#include <array>
#include <cassert>
#include <numeric>
#include <ranges>
#include <vector>
#include "point2d.hpp"
#include "../ds/fenwick.hpp"

// 三角形内点批量计数 · 预处理 O(n² log n)，查询 O(1)
// 点编号从 0 开始，重复顶点或共线时返回 0。坐标差需在 long long 内，叉积需在有符号 128 位内。空间 O(n²)。
namespace geo {
class TriangleCount {
    std::vector<IPoint> p;
    std::vector<int> rank;
    std::vector<std::vector<int>> below, on;

  public:
    explicit TriangleCount(const std::vector<IPoint> &pts)
        : p(pts), rank(p.size()), below(p.size(), std::vector<int>(p.size())), on(below) {
        int n = p.size();
        std::vector<int> id(n);
        std::iota(id.begin(), id.end(), 0);
        std::ranges::sort(id, {}, [&](int i) { return pts[i]; });
        for (int i = 0; i < n; ++i) {
            rank[id[i]] = i;
            p[i] = pts[id[i]];
            assert(!i || p[i - 1] != p[i]);
        }
        for (int i = 0; i < n; ++i) {
            std::iota(id.begin(), id.end(), 0);
            auto cross = [&](int a, int b) { return (p[a] - p[i]).det(p[b] - p[i]); };
            std::sort(id.begin() + i + 1, id.end(), [&](int a, int b) { return cross(a, b) > 0; });
            std::vector<int> r(n);
            int k = 0;
            for (int j = i + 1; j < n; ++j) {
                if (j > i + 1 && cross(id[j - 1], id[j]))
                    ++k;
                r[id[j]] = k;
            }
            cp::Fenwick<int> bit(k + 1);
            for (int j = i + 1; j < n; ++j) {
                below[i][j] = bit.sum(r[j]);
                on[i][j] = bit.sum(r[j], r[j] + 1);
                bit.add(r[j], 1);
            }
        }
    }
    int inside(int a, int b, int c) const {
        std::array<int, 3> s{rank.at(a), rank.at(b), rank.at(c)};
        std::ranges::sort(s);
        auto [i, j, k] = s;
        auto d = (p[j] - p[i]).det(p[k] - p[i]);
        if (!d)
            return 0;
        int delta = below[i][k] - below[i][j] - below[j][k];
        return d > 0 ? delta - 1 - on[i][j] - on[j][k] : -delta - on[i][k];
    }
};
} // namespace geo
