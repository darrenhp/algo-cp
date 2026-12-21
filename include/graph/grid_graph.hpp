#pragma once
#include <cassert>
#include <climits>
#include <utility>
#include "../ds/unionfind.hpp"

// 网格图与网格并查集 · 邻居枚举 O(1)
// 用行优先编号把网格点映射到一维，按需生成四邻域或八邻域，直接复用并查集。
// 行列、顶点从 0 开始。障碍的判断放在回调内。
namespace cp {
// 行列、顶点从 0 编号。neighbors 默认枚举四邻域，传 true 枚举八邻域。
struct GridGraph {
    int n, m;
    GridGraph(int n, int m) : n(n), m(m) { assert(n >= 0 && m >= 0 && 1LL * n * m <= INT_MAX); }
    int id(int x, int y) const {
        assert(0 <= x && x < n && 0 <= y && y < m);
        return x * m + y;
    }
    std::pair<int, int> position(int v) const {
        assert(0 <= v && v < n * m);
        return {v / m, v % m};
    }
    void neighbors(int v, auto visit, bool diagonal = false) const {
        auto [x, y] = position(v);
        for (int i = -1; i <= 1; ++i)
            for (int j = -1; j <= 1; ++j)
                if ((i || j) && (diagonal || !i || !j) && 0 <= x + i && x + i < n && 0 <= y + j &&
                    y + j < m)
                    visit(id(x + i, y + j));
    }
};
struct GridUnionFind : GridGraph {
    UnionFind uf;
    GridUnionFind(int n, int m) : GridGraph(n, m), uf(n * m) {}
    bool unite(int x, int y, int a, int b) { return uf.unite(id(x, y), id(a, b)); }
    bool same(int x, int y, int a, int b) { return uf.same(id(x, y), id(a, b)); }
};
} // namespace cp
