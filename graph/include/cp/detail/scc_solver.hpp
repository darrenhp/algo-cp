#ifndef CPG_SCC_SOLVER
#define CPG_SCC_SOLVER
// 参考并致谢 hitonanode/cplib-cpp/graph/strongly_connected_components.hpp
#include "arc_input.hpp"
#include "condensation.hpp"
#include <algorithm>
#include <cassert>
#include <vector>

// 用非递归的两遍深搜划分强连通分量。
namespace cp {
struct DirectedGraphSCC : detail::SCCIndex {
    using SCCIndex::SCCIndex;
    void reset(int n) { *this = DirectedGraphSCC(n); }
    Condensation condense() {
        if (scc_num < 0) work();
        return Condensation(to, scc_num, cmp);
    }
    void read_arcs(int m, bool weighted = false, int base = 1, std::istream &in = std::cin) {
        detail::read_arcs<long long>(*this, m, weighted, base, in);
    }

    std::vector<int> DetectCycle() {
        work();
        for (int u = 0; u < V; ++u)
            for (int v : to[u]) if (same(u, v)) {
                if (u == v) return {u};
                std::vector<int> p(V, -1), q{v};
                p[v] = v;
                for (int i = 0; i < (int)q.size() && p[u] < 0; i++) {
                    for (int w : to[q[i]]) if (same(u, w) && p[w] < 0) {
                        p[w] = q[i];
                        q.push_back(w);
                    }
                }
                std::vector<int> cycle{u};
                while (cycle.back() != v) cycle.push_back(p[cycle.back()]);
                std::ranges::reverse(cycle);
                return cycle;
            }
        return {};
    }

    DirectedGraphSCC GenerateTopologicalGraph() {
        if (scc_num < 0) work();
        DirectedGraphSCC newgraph(scc_num);
        for (int s = 0; s < V; s++)
            for (auto t : to[s]) {
                if (cmp[s] != cmp[t]) newgraph.add_edge(cmp[s], cmp[t]);
            }
        return newgraph;
    }
};

using SCC = DirectedGraphSCC;
}
#endif
