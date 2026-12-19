#ifndef CPG_GRAPH_BIPARTITE_MATCHING_HPP
#define CPG_GRAPH_BIPARTITE_MATCHING_HPP
// hitonanode/cplib-cpp/graph/bipartite_matching.hpp
#ifndef CPG_HOPCROFT_KARP
#define CPG_HOPCROFT_KARP
#include <algorithm>
#include <utility>
#include <vector>

namespace cp::detail {
// left and right can alias when the partitions use disjoint vertex numbers.
// Keep a valid initial matching. On exit d marks alternating reachability.
inline int hopcroft_karp(const std::vector<std::vector<int>> &g, std::vector<int> &left,
                         std::vector<int> &right, std::vector<int> &d,
                         const std::vector<int> &color = {}) {
    int n = g.size(), size = 0;
    std::vector<int> roots, q, next(n), path;
    for (int u = 0; u < n; u++) if (color.empty() || !color[u]) {
        roots.push_back(u);
        size += left[u] >= 0;
    }
    for (;;) {
        q.clear();
        d.assign(n, -1);
        for (int u : roots) if (left[u] < 0) {
            q.push_back(u);
            d[u] = 0;
        }
        int last = n;
        for (int i = 0; i < (int)q.size() && d[q[i]] <= last; i++) {
            int u = q[i];
            for (int v : g[u]) {
                int w = right[v];
                if (w < 0)
                    last = d[u];
                else if (d[w] < 0) {
                    d[w] = d[u] + 1;
                    q.push_back(w);
                }
            }
        }
        if (last == n) return size;
        std::fill(next.begin(), next.end(), 0);
        for (int s : roots) if (left[s] < 0) {
            path = {s};
            while (!path.empty()) {
                int u = path.back();
                if (next[u] == (int)g[u].size()) {
                    d[u] = -1;
                    path.pop_back();
                    continue;
                }
                int v = g[u][next[u]++], w = right[v];
                if (w >= 0) {
                    if (d[u] < last && d[w] == d[u] + 1) path.push_back(w);
                    continue;
                }
                if (d[u] != last) continue;
                // The previous match of each left vertex leads back to its parent.
                for (auto it = path.rbegin(); it != path.rend(); ++it) {
                    right[v] = *it;
                    std::swap(left[*it], v);
                    d[*it] = -1;
                }
                ++size;
                break;
            }
        }
    }
}
} // namespace cp::detail
#endif
#include <cassert>
#include <iostream>

// Bipartite matching of undirected bipartite graph (Hopcroft-Karp)
// https://ei1333.github.io/luzhiled/snippets/graph/hopcroft-karp.html
// Complexity: O((V + E)sqrtV)
// int solve(): enumerate maximum number of matching / return -1 (if graph is not bipartite)
namespace cp {
struct BipartiteMatching {
    int V = 0;
    std::vector<std::vector<int>> to; // Adjacency list
    std::vector<int> dist;            // dist[i] = (Distance from i'th node)
    std::vector<int> match;           // match[i] = (Partner of i'th node) or -1 (No partner)
    std::vector<int> color;
    BipartiteMatching() = default;
    BipartiteMatching(int V_) : V(V_), to(V_), match(V_, -1), color(V_, -1) {}

    void add(int u, int v) { add_edge(u, v); }
    void add_edge(int u, int v) {
        assert(u >= 0 and u < V and v >= 0 and v < V);
        to[u].push_back(v);
        to[v].push_back(u);
    }

    bool _color_bfs(int root) {
        color[root] = 0;
        std::vector<int> q{root};
        int lq = 0;
        while (lq < int(q.size())) {
            int now = q[lq++], c = color[now];
            for (auto nxt : to[now]) {
                if (color[nxt] == -1) {
                    color[nxt] = !c;
                    q.push_back(nxt);
                } else if (color[nxt] == c) {
                    return false;
                }
            }
        }
        return true;
    }

    auto work() { return solve(); }
    void reset(int n) { *this = BipartiteMatching(n); }
    std::vector<std::pair<int, int>> pairs() const {
        std::vector<std::pair<int, int>> ans;
        for (int i = 0; i < V; i++) if (i < match[i]) ans.emplace_back(i, match[i]);
        return ans;
    }
    int solve() {
        // New edges can join components with incompatible former colorings.
        match.assign(V, -1);
        dist.clear();
        color.assign(V, -1);
        for (int i = 0; i < V; i++) {
            if (color[i] == -1 and !_color_bfs(i)) return -1;
        }
        return cp::detail::hopcroft_karp(to, match, match, dist, color);
    }
    // After a successful work(), take unreachable left and reachable right vertices.
    std::vector<int> min_vertex_cover() const {
        assert((int)dist.size() == V);
        std::vector<int> ans;
        for (int u = 0; u < V; u++)
            if (!color[u] ? dist[u] < 0 : match[u] >= 0 && dist[match[u]] >= 0) ans.push_back(u);
        return ans;
    }
    std::vector<int> max_independent_set() const {
        std::vector<bool> covered(V);
        for (int u : min_vertex_cover()) covered[u] = true;
        std::vector<int> ans;
        for (int u = 0; u < V; u++) if (!covered[u]) ans.push_back(u);
        return ans;
    }

    template <class OStream> friend OStream &operator<<(OStream &os, const BipartiteMatching &bm) {
        os << "{N=" << bm.V << ':';
        for (int i = 0; i < bm.V; i++) {
            if (bm.match[i] > i) os << '(' << i << '-' << bm.match[i] << "),";
        }
        return os << '}';
    }
};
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
