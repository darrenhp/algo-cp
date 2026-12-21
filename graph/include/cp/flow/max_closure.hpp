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

#ifndef CPG_MAX_CLOSURE
#define CPG_MAX_CLOSURE
#include "maxflow.hpp"
#include <climits>
namespace cp {

// Picking u forces picking v. Only the optimum must fit in signed 64 bits.
struct MaxClosure {
    using W = long long;
    int n;
    std::vector<W> weight;
    std::vector<std::pair<int, int>> deps;
    void reset(int vertices) { *this = MaxClosure(vertices); }
    explicit MaxClosure(int n) : n(n), weight(n) {}
    void set(int u, W w) { weight[u] = w; }
    int node(W w) {
        weight.push_back(w);
        return n++;
    }
    void imply(int u, int v) {
        assert(0 <= u && u < n && 0 <= v && v < n);
        deps.emplace_back(u, v);
    }
    // A project earns its profit when selected and needs every prerequisite.
    int project(W profit, const std::vector<int> &prerequisites) {
        int u = node(profit);
        for (int v : prerequisites) imply(u, v);
        return u;
    }
    std::pair<W, std::vector<int>> work() const {
        assert((int)weight.size() == n);
        using Cap = __int128;
        Dinic<Cap> f(n + 2);
        Cap total = 0;
        for (int i = 0; i < n; i++) {
            Cap w = weight[i];
            if (w > 0) {
                f.arc(n, i, w);
                total += w;
            }
            if (w < 0) f.arc(i, n + 1, -w);
        }
        for (auto [u, v] : deps) if (u != v) f.arc(u, v, total + 1);
        Cap value = total - f.flow(n, n + 1);
        assert(value <= LLONG_MAX);
        // Residual source side is the smallest minimum cut. If value=0 it is empty.
        auto side = f.min_cut(n);
        std::vector<int> picked;
        for (int i = 0; i < n; i++) if (side[i]) picked.push_back(i);
        return {W(value), std::move(picked)};
    }
};
} // namespace cp
#endif
