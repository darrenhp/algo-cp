#ifndef CPG_GOMORY_HU
#define CPG_GOMORY_HU
#include "maxflow.hpp"

// 参考并致谢 hitonanode/cplib-cpp
#include <tuple>
// 最小割树 · n − 1 次最大流
// 用一棵加权树表示无向图任意两点间的最小割值。
// 顶点从 0 开始编号。
namespace cp {
struct GomoryHu {
    using W = long long;
    int n;
    std::vector<std::tuple<int, int, W>> edges;
    void reset(int vertices) { *this = GomoryHu(vertices); }
    explicit GomoryHu(int n) : n(n) {}
    void add(int u, int v, W w) {
        if (u != v) edges.emplace_back(u, v, w);
    }
    // 树上两点间的最小边权等于原图中这两点的最小割。
    std::vector<std::tuple<int, int, W>> work() const {
        std::vector<int> p(n);
        std::vector<W> cost(n);
        for (int u = 1; u < n; u++) {
            int v = p[u];
            Dinic<W> f(n);
            for (auto [x, y, w] : edges) {
                f.add_edge(x, y, w);
                f.add_edge(y, x, w);
            }
            cost[u] = f.flow(u, v);
            auto side = f.min_cut(u);
            for (int j = 1; j < n; j++) if (j != u && p[j] == v && side[j]) p[j] = u;
            if (side[p[v]]) {
                p[u] = p[v];
                p[v] = u;
                std::swap(cost[u], cost[v]);
            }
        }
        std::vector<std::tuple<int, int, W>> t;
        for (int i = 1; i < n; i++) t.emplace_back(i, p[i], cost[i]);
        return t;
    }
};
}
#endif
