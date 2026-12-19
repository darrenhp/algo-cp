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

#ifndef CPG_MAX_CLOSURE
#define CPG_MAX_CLOSURE
namespace cp {

// Picking u forces picking v. Sum of absolute weights must fit in signed 64 bits.
struct MaxClosure {
    using W = long long;
    int n;
    std::vector<W> weight;
    std::vector<std::pair<int, int>> deps;
    void reset(int vertices) { *this = MaxClosure(vertices); }
    explicit MaxClosure(int n) : n(n), weight(n) {}
    void imply(int u, int v) { deps.emplace_back(u, v); }
    std::pair<W, std::vector<int>> work() const {
        mf_graph<W> f(n + 2);
        W total = 0;
        for (int i = 0; i < n; i++) {
            W w = weight[i];
            if (w > 0) {
                f.add_edge(n, i, w);
                total += w;
            }
            if (w < 0) f.add_edge(i, n + 1, -w);
        }
        for (auto [u, v] : deps) if (u != v) f.add_edge(u, v, total);
        W value = total - f.flow(n, n + 1);
        // Residual source side is the smallest minimum cut. If value=0 it is empty.
        auto side = f.min_cut(n);
        std::vector<int> picked;
        for (int i = 0; i < n; i++) if (side[i]) picked.push_back(i);
        return {value, picked};
    }
};
} // namespace cp
#endif
