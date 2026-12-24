#pragma once
#include <cassert>
#include <climits>
#include <cstdlib>
#include <algorithm>
#include <vector>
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

// 初始为完整的四邻接无向网格。行列从 0 开始，删边总时间 O(nm log(nm+1))，连通查询 O(1)。
// 参考并致谢 maspypy/library/graph/ds/grid_decremental_connectivity.hpp。
class GridDecrementalConnectivity : public GridGraph {
    UnionFind faces;
    std::vector<int> label, sizes, seen;
    std::vector<unsigned char> removed;

    // 内部小方格按左上角编号，外围共用面 0。
    int face(int x, int y) const {
        if (x < 0 || y < 0 || x >= n - 1 || y >= m - 1)
            return 0;
        return 1 + x * (m - 1) + y;
    }
    bool linked(int u, int v) const {
        if (u > v)
            std::swap(u, v);
        return !(removed[u] & (v - u == m ? 2 : 1));
    }
    void split(int a, int b) {
        // 两端已经断开，轮流各扩展一个点。先完成的一侧至多占原分量的一半。
        int stamp = components();
        std::vector<int> q[2]{{a}, {b}};
        seen[a] = seen[b] = stamp;
        for (int i = 0;; ++i) {
            for (auto &side : q) {
                int u = side[i];
                neighbors(u, [&](int v) {
                    if (seen[v] != stamp && linked(u, v)) {
                        seen[v] = stamp;
                        side.push_back(v);
                    }
                });
                if (i + 1 == int(side.size())) {
                    sizes[label[u]] -= int(side.size());
                    for (int v : side)
                        label[v] = stamp;
                    sizes.push_back(int(side.size()));
                    return;
                }
            }
        }
    }

  public:
    GridDecrementalConnectivity(int h, int w)
        : GridGraph(h, w), faces(h * w), label(h * w), sizes{h * w}, seen(h * w), removed(h * w) {
        assert(h > 0 && w > 0);
    }
    int components() const { return int(sizes.size()); }
    // 分量编号从 0 开始，分裂后较小的一侧获得新编号。
    int component(int x, int y) const { return label[id(x, y)]; }
    int size(int x, int y) const { return sizes[component(x, y)]; }
    bool same(int x, int y, int r, int c) const { return component(x, y) == component(r, c); }
    // 查询两个相邻格之间是否仍有直接通道。
    bool adjacent(int x, int y, int r, int c) const {
        assert(std::abs(x - r) + std::abs(y - c) == 1);
        return linked(id(x, y), id(r, c));
    }
    // 删除相邻两格间的边。仅当连通分量数增加时返回 true，重复删除无效。
    bool cut(int x, int y, int r, int c) {
        if (!adjacent(x, y, r, c))
            return false;
        int a = id(x, y), b = id(r, c);
        bool down = x != r;
        x = std::min(x, r);
        y = std::min(y, c);
        removed[std::min(a, b)] |= down ? 2 : 1;
        // 删边等价于合并两侧的面。两侧原本就是同一个面时，删去的是桥。
        int other = down ? face(x, y - 1) : face(x - 1, y);
        if (faces.unite(face(x, y), other))
            return false;
        split(a, b);
        return true;
    }
};
} // namespace cp
