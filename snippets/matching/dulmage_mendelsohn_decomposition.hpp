#ifndef CPG_GRAPH_DULMAGE_MENDELSOHN_DECOMPOSITION_HPP
#define CPG_GRAPH_DULMAGE_MENDELSOHN_DECOMPOSITION_HPP
// hitonanode/cplib-cpp/graph/dulmage_mendelsohn_decomposition.hpp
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
        for (int u : roots) if (left[u] < 0) q.push_back(u), d[u] = 0;
        int last = n;
        for (int i = 0; i < (int)q.size() && d[q[i]] <= last; i++) {
            int u = q[i];
            for (int v : g[u]) {
                int w = right[v];
                if (w < 0)
                    last = d[u];
                else if (d[w] < 0)
                    d[w] = d[u] + 1, q.push_back(w);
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
#include <utility>
#include <vector>

// Bipartite matching of undirected bipartite graph (Hopcroft-Karp)
// https://ei1333.github.io/luzhiled/snippets/graph/hopcroft-karp.html
// Complexity: O((V + E)sqrtV)
// int solve(): enumerate maximum number of matching / return -1 (if graph is not bipartite)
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
                    color[nxt] = !c, q.push_back(nxt);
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
namespace cp {
using ::BipartiteMatching;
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

#ifndef CPG_GRAPH_STRONGLY_CONNECTED_COMPONENTS_HPP
#define CPG_GRAPH_STRONGLY_CONNECTED_COMPONENTS_HPP
// hitonanode/cplib-cpp/graph/strongly_connected_components.hpp
#include <algorithm>
#include <cassert>
#include <vector>

// CUT begin
// Directed graph library to find strongly connected components （強連結成分分解）
// 0-indexed directed graph
// Complexity: O(V + E)
struct DirectedGraphSCC {
    int V; // # of Vertices
    std::vector<std::vector<int>> to, from;
    std::vector<int> used; // Only true/false
    std::vector<int> vs, cmp;
    int scc_num = -1;

    DirectedGraphSCC(int V = 0) : V(V), to(V), from(V), cmp(V) {}

    void arc(int u, int v) { add_edge(u, v); }
    int work() { return FindStronglyConnectedComponents(); }
    bool same(int u, int v) const {
        assert(scc_num >= 0);
        return cmp[u] == cmp[v];
    }
    void reset(int n) { *this = DirectedGraphSCC(n); }

    void add_edge(int from_, int to_) {
        assert(from_ >= 0 and from_ < V and to_ >= 0 and to_ < V);
        scc_num = -1;
        to[from_].push_back(to_);
        from[to_].push_back(from_);
    }

    // Detect strongly connected components and return # of them.
    // Also, assign each vertex `v` the scc id `cmp[v]` (0-indexed)
    int FindStronglyConnectedComponents() {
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
                    int w = to[v][next[v]++];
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

// 2-SAT solver: Find a solution for  `(Ai v Aj) ^ (Ak v Al) ^ ... = true`
// - `nb_sat_vars`: Number of variables
// - Considering a graph with `2 * nb_sat_vars` vertices
// - Vertices [0, nb_sat_vars) means `Ai`
// - vertices [nb_sat_vars, 2 * nb_sat_vars) means `not Ai`
struct SATSolver : DirectedGraphSCC {
    void reset(int variables) { *this = SATSolver(variables); }
    int nb_sat_vars;
    std::vector<int> solution;
    SATSolver(int nb_variables = 0)
        : DirectedGraphSCC(nb_variables * 2), nb_sat_vars(nb_variables), solution(nb_sat_vars) {}
    void clause(int x, bool a, int y, bool b) { add_x_or_y_constraint(a, x, b, y); }
    bool work() { return run(); }
    void add_x_or_y_constraint(bool is_x_true, int x, bool is_y_true, int y) {
        assert(x >= 0 and x < nb_sat_vars);
        assert(y >= 0 and y < nb_sat_vars);
        if (!is_x_true) x += nb_sat_vars;
        if (!is_y_true) y += nb_sat_vars;
        add_edge((x + nb_sat_vars) % (nb_sat_vars * 2), y);
        add_edge((y + nb_sat_vars) % (nb_sat_vars * 2), x);
    }
    // Solve the 2-SAT problem. If no solution exists, return `false`.
    // Otherwise, dump one solution to `solution` and return `true`.
    bool run() {
        FindStronglyConnectedComponents();
        for (int i = 0; i < nb_sat_vars; i++) {
            if (cmp[i] == cmp[i + nb_sat_vars]) return false;
            solution[i] = cmp[i] > cmp[i + nb_sat_vars];
        }
        return true;
    }
};
namespace cp {
using SCC = ::DirectedGraphSCC;
using TwoSat = ::SATSolver;
} // namespace cp
#endif



#include <cassert>
#include <utility>
#include <vector>

// Dulmage–Mendelsohn (DM) decomposition （DM 分解）
// return: [(W+0, W-0), (W+1,W-1),...,(W+(k+1), W-(k+1))]
//         : sequence of pair (left vetrices, right vertices)
//         - |W+0| < |W-0| or both empty
//         - |W+i| = |W-i| (i = 1, ..., k)
//         - |W+(k+1)| > |W-(k+1)| or both empty
//         - W is topologically sorted
// Example:
// (2, 2, [(0,0), (0,1), (1,0)]) => [([],[]),([0,],[1,]),([1,],[0,]),([],[]),]
// Complexity: O(N + (N + M) sqrt(N))
// Verified: https://yukicoder.me/problems/no/1615
inline std::vector<std::pair<std::vector<int>, std::vector<int>>>
dulmage_mendelsohn(int L, int R, const std::vector<std::pair<int, int>> &edges) {
    for (auto p : edges) {
        assert(0 <= p.first and p.first < L);
        assert(0 <= p.second and p.second < R);
    }

    BipartiteMatching bm(L + R);
    for (auto p : edges) bm.add_edge(p.first, L + p.second);
    bm.solve();

    DirectedGraphSCC scc(L + R);
    for (auto p : edges) scc.add_edge(p.first, L + p.second);
    for (int l = 0; l < L; ++l) {
        if (bm.match[l] >= L) scc.add_edge(bm.match[l], l);
    }

    int nscc = scc.FindStronglyConnectedComponents();
    std::vector<int> cmp_map(nscc, -2);

    std::vector<int> vis(L + R), st;
    for (int c = 0; c < 2; ++c) {
        std::vector<std::vector<int>> to(L + R);
        auto color = [&L](int x) { return x >= L; };
        for (auto p : edges) {
            int u = p.first, v = L + p.second;
            if (color(u) != c) std::swap(u, v);
            to[u].push_back(v);
            if (bm.match[u] == v) to[v].push_back(u);
        }
        for (int i = 0; i < L + R; ++i) {
            if (bm.match[i] >= 0 or color(i) != c or vis[i]) continue;
            vis[i] = 1, st = {i};
            while (!st.empty()) {
                int now = st.back();
                cmp_map[scc.cmp[now]] = c - 1;
                st.pop_back();
                for (int nxt : to[now]) {
                    if (!vis[nxt]) vis[nxt] = 1, st.push_back(nxt);
                }
            }
        }
    }

    int nset = 1;
    for (int n = 0; n < nscc; ++n) {
        if (cmp_map[n] == -2) cmp_map[n] = nset++;
    }
    for (auto &x : cmp_map) {
        if (x == -1) x = nset;
    }
    nset++;

    std::vector<std::pair<std::vector<int>, std::vector<int>>> groups(nset);

    for (int l = 0; l < L; ++l) {
        if (bm.match[l] < 0) continue;
        int c = cmp_map[scc.cmp[l]];
        groups[c].first.push_back(l);
        groups[c].second.push_back(bm.match[l] - L);
    }
    for (int l = 0; l < L; ++l) {
        if (bm.match[l] >= 0) continue;
        int c = cmp_map[scc.cmp[l]];
        groups[c].first.push_back(l);
    }
    for (int r = 0; r < R; ++r) {
        if (bm.match[L + r] >= 0) continue;
        int c = cmp_map[scc.cmp[L + r]];
        groups[c].second.push_back(r);
    }

    return groups;
}
namespace cp {
using ::dulmage_mendelsohn;
} // namespace cp
#endif
