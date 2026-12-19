#include "bipartite_cover.hpp"
#include <cassert>

#ifndef CPG_DAG_PATH_COVER
#define CPG_DAG_PATH_COVER
namespace cp {

// Vertex-disjoint path cover of a DAG, including singleton paths.
struct DAGPathCover {
    int n;
    std::vector<std::pair<int, int>> edges;
    void reset(int vertices) { *this = DAGPathCover(vertices); }
    explicit DAGPathCover(int n) : n(n) {}
    void arc(int u, int v) { edges.emplace_back(u, v); }
    std::vector<std::vector<int>> work() const {
        BipartiteFlow g(n, n);
        for (auto [u, v] : edges) g.add_edge(u, v);
        g.max_matching();
        std::vector<std::vector<int>> paths;
        int count = 0;
        for (int s = 0; s < n; s++) if (g.match_r[s] == -1) {
            paths.emplace_back();
            for (int u = s; u != -1; u = g.match_l[u]) {
                paths.back().push_back(u);
                ++count;
            }
        }
        assert(count == n);
        return paths;
    }
};
} // namespace cp
#endif
