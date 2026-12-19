#ifndef CPG_SCC_SOLVER
#define CPG_SCC_SOLVER
// hitonanode/cplib-cpp/graph/strongly_connected_components.hpp
#include "arc_input.hpp"
#include "condensation.hpp"
#include <algorithm>
#include <cassert>
#include <vector>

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

    // An internal arc u->v and any return path v->u form a cycle.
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
                std::reverse(cycle.begin(), cycle.end());
                return cycle;
            }
        return {};
    }

    // After calling `FindStronglyConnectedComponents()`, generate a new graph by uniting all
    // vertices belonging to the same component(The resultant graph is DAG).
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
} // namespace cp
#endif

/*
MIT License

Copyright (c) 2019 Ryotaro Sato

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/
