#include "maxflow.hpp"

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
#ifndef CPG_GOMORY_HU
#define CPG_GOMORY_HU
#include <tuple>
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
    // Minimum edge weight on a tree path equals the pairwise min-cut.
    std::vector<std::tuple<int, int, W>> work() const {
        std::vector<int> p(n);
        std::vector<W> cost(n);
        for (int u = 1; u < n; u++) {
            int v = p[u];
            mf_graph<W> f(n);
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
} // namespace cp
#endif
