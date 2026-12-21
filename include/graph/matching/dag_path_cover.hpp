#ifndef CPG_DAG_PATH_COVER
#define CPG_DAG_PATH_COVER
#include "../detail/hopcroft_karp.hpp"
#include <cassert>

// DAG 最小路径覆盖 · 一次二分图匹配
// 用最少的点不相交有向路径恰好覆盖每个顶点一次。
// 顶点从 0 开始编号。
namespace cp {

struct DAGPathCover {
    int n;
    std::vector<std::pair<int, int>> edges;
    void reset(int vertices) { *this = DAGPathCover(vertices); }
    explicit DAGPathCover(int n) : n(n) {}
    void arc(int u, int v) { edges.emplace_back(u, v); }
    std::vector<std::vector<int>> work() const {
        std::vector<std::vector<int>> g(n);
        std::vector<int> pred(n, -1), succ(n, -1), d;
        for (auto [u, v] : edges) g[u].push_back(v);
        detail::hopcroft_karp(g, succ, pred, d);
        std::vector<std::vector<int>> paths;
        int count = 0;
        for (int s = 0; s < n; s++) if (pred[s] == -1) {
            paths.emplace_back();
            for (int u = s; u != -1; u = succ[u]) {
                paths.back().push_back(u);
                ++count;
            }
        }
        assert(count == n);
        return paths;
    }
};
}
#endif
