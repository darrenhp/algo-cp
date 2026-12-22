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
// 最短路另取 graph/paths/implicit_graph.hpp。a 为字符网格，起点可通行，墙为 '#'。
// cp::GridGraph g(h, w);
// cp::ImplicitGraph graph(h * w);
// auto expand = [&](int u, auto emit) {
//     g.neighbors(u, [&](int v) {
//         auto [x, y] = g.position(v);
//         if (a[x][y] != '#') emit(v, 1);
//     });
// };
// auto res = graph.bfs01(g.id(sx, sy), expand);
// int t = g.id(tx, ty);
// auto d = res.reachable(t) ? res[t] : -1;
// 权为 0 或 1 用 bfs01，一般非负权用 dijkstra，修改 emit 的第二个参数即可。
// 多源传 vector<int> 起点编号。res.path(t) 返回编号序列，用 g.position 转坐标，不可达为空。
// 无向建图先过滤两端的墙，再只加 u < v 的边。按题意选择以下模板。
// · GridUnionFind 用于逐格开放。新格只和已开放的邻居合并。
// · BipartiteMatching 求最多铺多少块骨牌。四邻域按 (x+y)%2 二分，八邻域不保证二分。
// · Lowlink 求割点和桥，找封锁后会切断连通区域的格子或通道。
// · Dinic 求最小封路代价。把格子 v 拆成 2*v 和 2*v+1，内部边容量为封路代价。
// · 有向移动要保留方向，不能按 u < v 过滤。用 SCC 找单向门或传送带下互相可达的区域。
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
