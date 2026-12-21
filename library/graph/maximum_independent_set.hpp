#ifndef CPG_GRAPH_MAXIMUM_INDEPENDENT_SET_HPP
#define CPG_GRAPH_MAXIMUM_INDEPENDENT_SET_HPP
// Adapted from hitonanode/cplib-cpp/graph/maximum_independent_set.hpp
#include <bitset>
#include <cassert>
#include <vector>

namespace cp {
// Exact search on a simple graph. Duplicate edges are harmless, loops are ignored.
template <int BS = 64> struct maximum_independent_set {
    using Mask = std::bitset<BS>;
    int V = 0, nret = 0;
    Mask ret;
    std::vector<Mask> conn;

    explicit maximum_independent_set(int n = 0) { reset(n); }
    maximum_independent_set(const std::vector<std::vector<int>> &g)
        : maximum_independent_set(int(g.size())) {
        for (int u = 0; u < V; ++u)
            for (int v : g[u]) add(u, v);
        work();
    }
    void reset(int n) {
        assert(0 <= n && n <= BS);
        V = n;
        conn.assign(n, {});
        ret.reset();
        nret = 0;
    }
    void add(int u, int v) {
        assert(0 <= u && u < V && 0 <= v && v < V);
        if (u == v) return;
        conn[u].set(v);
        conn[v].set(u);
    }
    int work() {
        Mask left;
        for (int u = 0; u < V; ++u) left.set(u);
        ret.reset();
        nret = 0;
        search(left, {});
        return nret;
    }
    std::vector<int> vertices() const {
        std::vector<int> ans;
        for (int u = 0; u < V; ++u) if (ret[u]) ans.push_back(u);
        return ans;
    }

  private:
    // An independent set uses at most one vertex from each covering clique.
    bool can_improve(Mask left, int size) const {
        for (int u = 0; u < V; ++u) if (left[u]) {
            if (++size > nret) return true;
            left.reset(u);
            Mask next = left & conn[u];
            for (int v = u + 1; v < V; ++v) if (next[v]) {
                left.reset(v);
                next &= conn[v];
            }
        }
        return false;
    }
    void search(Mask left, Mask chosen) {
        while (int(left.count() + chosen.count()) > nret) {
            int pivot = -1, degree = -1;
            for (int u = 0; u < V; ++u) if (left[u]) {
                int d = (left & conn[u]).count();
                // A leaf can replace its only neighbor in an optimal solution.
                if (d <= 1) {
                    chosen.set(u);
                    left.reset(u);
                    left &= ~conn[u];
                    pivot = -1;
                    break;
                }
                if (d > degree) {
                    degree = d;
                    pivot = u;
                }
            }
            if (left.none()) {
                nret = chosen.count();
                ret = chosen;
                return;
            }
            if (pivot < 0) continue;
            if (!can_improve(left, chosen.count())) return;
            left.reset(pivot);
            search(left & ~conn[pivot], Mask(chosen).set(pivot));
            // Exclude the pivot in the next iteration.
        }
    }
};

// Compatibility adapter for callers using an integer result mask.
struct maximum_independent_set_int_based {
    int V, nret;
    unsigned long long ret;
    std::vector<unsigned long long> conn;
    maximum_independent_set_int_based(const std::vector<std::vector<int>> &g) : V(g.size()) {
        maximum_independent_set<> solver(g);
        nret = solver.nret;
        ret = solver.ret.to_ullong();
        for (const auto &row : solver.conn) conn.push_back(row.to_ullong());
    }
};
template <int N = 64> using MaximumIndependentSet = maximum_independent_set<N>;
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
