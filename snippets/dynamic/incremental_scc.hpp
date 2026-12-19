#ifndef CPG_GRAPH_INCREMENTAL_SCC_HPP
#define CPG_GRAPH_INCREMENTAL_SCC_HPP
// hitonanode/cplib-cpp/graph/incremental_scc.hpp
#include <algorithm>
#include <tuple>
#include <utility>
#include <vector>

#ifndef CPG_SCC_INDEX
#define CPG_SCC_INDEX
#include <cassert>
#include <vector>
namespace cp::detail {
template <class E> int endpoint(const E &e) {
    if constexpr (requires { e.to; })
        return e.to;
    else
        return e;
}
// Iterative Kosaraju adapted from hitonanode/cplib-cpp/graph/strongly_connected_components.hpp.
template <class Adj>
int scc_ids(const Adj &to, const std::vector<std::vector<int>> &from, std::vector<int> &cmp,
            std::vector<int> &vs, std::vector<int> &used) {
    int V = to.size(), scc_num;
    // Keep a cursor for every vertex, as a recursive DFS would.
    used.assign(V, false);
    vs.clear();
    std::vector<int> next(V), stack;
    for (int u = 0; u < V; u++) if (!used[u]) {
        stack.push_back(u);
        used[u] = true;
        while (!stack.empty()) {
            int v = stack.back();
            if (next[v] == (int)to[v].size()) {
                vs.push_back(v);
                stack.pop_back();
            } else {
                int w = endpoint(to[v][next[v]++]);
                if (!used[w]) {
                    used[w] = true;
                    stack.push_back(w);
                }
            }
        }
    }
    cmp.assign(V, -1);
    scc_num = 0;
    for (auto it = vs.rbegin(); it != vs.rend(); ++it) if (cmp[*it] == -1) {
        cmp[*it] = scc_num;
        stack.push_back(*it);
        while (!stack.empty()) {
            int v = stack.back();
            stack.pop_back();
            for (int w : from[v]) if (cmp[w] == -1) {
                cmp[w] = scc_num;
                stack.push_back(w);
            }
        }
        ++scc_num;
    }
    return scc_num;
}

struct SCCIndex {
    int V; // # of Vertices
    std::vector<std::vector<int>> to, from;
    std::vector<int> used; // Only true/false
    std::vector<int> vs, cmp;
    int scc_num = -1;

    SCCIndex(int V = 0) : V(V), to(V), from(V), cmp(V) {}

    void arc(int u, int v, long long = 1) { add_edge(u, v); }
    int work() { return FindStronglyConnectedComponents(); }
    bool same(int u, int v) const {
        assert(scc_num >= 0);
        return cmp[u] == cmp[v];
    }

    void add_edge(int from_, int to_) {
        assert(from_ >= 0 and from_ < V and to_ >= 0 and to_ < V);
        scc_num = -1;
        to[from_].push_back(to_);
        from[to_].push_back(from_);
    }

    // Detect strongly connected components and return # of them.
    // Also, assign each vertex `v` the scc id `cmp[v]` (0-indexed)
    int FindStronglyConnectedComponents() {
        return scc_num = detail::scc_ids(to, from, cmp, vs, used);
    }
    int operator[](int v) const {
        assert(scc_num >= 0);
        return cmp[v];
    }
};
} // namespace cp::detail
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

// edges[i] = (s, t) means that the edge (s, t) is added at i-th tick.
// Return the earliest tick when the edge (s, t) is included in a cycle.
// If the edge (s, t) is never included in a cycle or s == t, return M.
// Complexity: O(M log M), where M = edges.size()
// Verified: https://codeforces.com/contest/1989/submission/268026664
namespace cp {
inline std::vector<int> incremental_scc(const std::vector<std::pair<int, int>> &edges) {
    int N = 1;
    for (auto [s, t] : edges) N = std::max({N, s + 1, t + 1});

    const int M = edges.size();

    std::vector<int> ret(M, M);

    std::vector<int> compressed_idx(N, -1);

    using Edges = std::vector<std::tuple<int, int, int>>;

    auto rec = [&](auto &&self, const Edges &e, int tl, int tr) -> void {
        if (e.empty() or tl + 1 == tr) return;

        int n = 0;
        for (const auto &[tick, s, t] : e) {
            if (compressed_idx.at(s) == -1) compressed_idx.at(s) = n++;
            if (compressed_idx.at(t) == -1) compressed_idx.at(t) = n++;
        }

        const int tmid = (tl + tr) / 2;

        detail::SCCIndex scc(n);
        for (const auto &[tick, s, t] : e) {
            if (tick < tmid) scc.add_edge(compressed_idx.at(s), compressed_idx.at(t));
        }
        scc.work();

        Edges left, right;

        for (const auto &[tick, s, t] : e) {
            const int sc = compressed_idx.at(s), tc = compressed_idx.at(t);
            if (tick < tmid and scc.cmp.at(sc) == scc.cmp.at(tc)) {
                ret.at(tick) = tmid - 1;
                left.emplace_back(tick, sc, tc);
            } else {
                right.emplace_back(tick, scc.cmp.at(sc), scc.cmp.at(tc));
            }
        }

        for (auto [_, s, t] : e) compressed_idx.at(s) = compressed_idx.at(t) = -1;

        self(self, left, tl, tmid);
        self(self, right, tmid, tr);
    };

    Edges init;
    init.reserve(M);
    for (int tick = 0; tick < M; ++tick) {
        if (auto [s, t] = edges.at(tick); s != t) init.emplace_back(tick, s, t);
    }

    rec(rec, init, 0, M + 1);

    return ret;
}
} // namespace cp
#endif
