#ifndef CPG_GRAPH_STRONGLY_CONNECTED_COMPONENTS_HPP
#define CPG_GRAPH_STRONGLY_CONNECTED_COMPONENTS_HPP
// Keep both historical entry points, cp::SCC and cp::TwoSat.
#ifndef CPG_TWO_SAT
#define CPG_TWO_SAT
// Adapted from hitonanode/cplib-cpp/graph/strongly_connected_components.hpp.
#ifndef CPG_SCC_SOLVER
#define CPG_SCC_SOLVER
// hitonanode/cplib-cpp/graph/strongly_connected_components.hpp
#ifndef CPG_ARC_INPUT
#define CPG_ARC_INPUT
#include <iostream>
namespace cp::detail {
template <class W, class Graph>
void read_arcs(Graph &g, int m, bool weighted, int base, std::istream &in) {
    for (int i = 0; i < m; i++) {
        int u, v;
        W w = 1;
        if (!(in >> u >> v) || (weighted && !(in >> w))) return;
        g.arc(u - base, v - base, w);
    }
}
} // namespace cp::detail
#endif
#ifndef CPG_CONDENSATION
#define CPG_CONDENSATION
#ifndef CPG_REACHABILITY
#define CPG_REACHABILITY
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <utility>
#include <vector>
namespace cp::detail {
using ReachQueries = std::vector<std::pair<int, int>>;
// Deduplicate query endpoints. Reverse propagation reads successors, so no reverse graph is needed.
template <class Adj>
std::vector<int> dag_batch(const Adj &g, const std::vector<int> &order,
                           const ReachQueries &queries) {
    int n = order.size(), q = queries.size();
    std::vector<int> rank(n), ans(q), left(n, -1), right(n, -1);
    for (int i = 0; i < n; i++) rank[order[i]] = i;
    int a = 0, b = 0;
    for (int i = 0; i < q; i++) {
        auto [u, v] = queries[i];
        assert(0 <= u && u < n && 0 <= v && v < n);
        if (rank[u] >= rank[v]) {
            ans[i] = u == v;
            continue;
        }
        if (left[u] < 0) left[u] = a++;
        if (right[v] < 0) right[v] = b++;
    }
    bool rev = b < a;
    int k = std::min(a, b);
    if (!k) return ans;
    std::vector<int> head(k, -1), next(q);
    for (int i = 0; i < q; i++) {
        auto [u, v] = queries[i];
        if (rank[u] >= rank[v]) continue;
        int j = rev ? right[v] : left[u];
        next[i] = head[j];
        head[j] = i;
    }
    std::vector<std::uint64_t> bits(n);
    for (int l = 0; l < k; l += 64) {
        int r = std::min(l + 64, k);
        std::fill(bits.begin(), bits.end(), 0);
        for (int j = l; j < r; j++) {
            auto [u, v] = queries[head[j]];
            bits[rev ? v : u] = std::uint64_t(1) << (j - l);
        }
        if (rev) {
            for (int i = n - 1; i >= 0; i--) {
                int u = order[i];
                for (int v : g[u]) bits[u] |= bits[v];
            }
        } else {
            for (int u : order)
                if (bits[u])
                    for (int v : g[u]) bits[v] |= bits[u];
        }
        for (int j = l; j < r; j++)
            for (int i = head[j]; i != -1; i = next[i]) {
                auto [u, v] = queries[i];
                ans[i] = (bits[rev ? u : v] >> (j - l)) & 1;
            }
    }
    return ans;
}
} // namespace cp::detail
#endif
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
#include <numeric>
namespace cp {
// Owns the partition and a simple DAG, independent of later input mutations.
struct Condensation {
    using Rows = std::vector<std::vector<int>>;
    int operator[](int u) const { return id[u]; }
    int count() const { return out.size(); }
    bool same(int u, int v) const { return id[u] == id[v]; }
    const Rows &groups() const & { return members; }
    Rows groups() && { return std::move(members); }
    const Rows &dag() const & { return out; }
    Rows dag() && { return std::move(out); }
    std::vector<int> sources() const {
        std::vector<bool> incoming(count());
        for (auto &row : out)
            for (int v : row) incoming[v] = true;
        std::vector<int> ans;
        for (int u = 0; u < count(); u++) if (!incoming[u]) ans.push_back(u);
        return ans;
    }
    std::vector<int> sinks() const {
        std::vector<int> ans;
        for (int u = 0; u < count(); u++) if (out[u].empty()) ans.push_back(u);
        return ans;
    }
    template <class T = long long, class V> std::vector<T> sum(const std::vector<V> &a) const {
        assert(a.size() == id.size());
        std::vector<T> ans(count());
        for (int u = 0; u < (int)id.size(); u++) ans[id[u]] += a[u];
        return ans;
    }
    std::vector<int> reachable(detail::ReachQueries qs) const {
        for (auto &[u, v] : qs) u = id[u], v = id[v];
        std::vector<int> order(count());
        std::iota(order.begin(), order.end(), 0);
        return detail::dag_batch(out, order, qs);
    }
    template <class Adj> static Condensation solve(const Adj &adj) {
        std::vector<int> cmp;
        int n = adj.size(), k;
        {
            Rows from(n);
            for (int u = 0; u < n; u++)
                for (const auto &e : adj[u]) from[detail::endpoint(e)].push_back(u);
            std::vector<int> vs, used;
            k = detail::scc_ids(adj, from, cmp, vs, used);
        }
        return Condensation(adj, k, std::move(cmp));
    }
    template <class Adj>
    Condensation(const Adj &adj, int k, std::vector<int> ids)
        : id(std::move(ids)), members(k), out(k) {
        for (int u = 0; u < (int)id.size(); u++) members[id[u]].push_back(u);
        std::vector<int> stamp(k, -1);
        for (int i = 0; i < k; i++)
            for (int u : members[i])
                for (const auto &e : adj[u]) {
                    int j = id[detail::endpoint(e)];
                    if (i == j || stamp[j] == i) continue;
                    stamp[j] = i;
                    out[i].push_back(j);
                }
    }

  private:
    std::vector<int> id;
    Rows members, out;
};
} // namespace cp
#endif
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


namespace cp {
struct SATSolver : DirectedGraphSCC {
    int nb_sat_vars, conflict = -1;
    std::vector<int> solution;
    SATSolver(int n = 0) : DirectedGraphSCC(2 * n), nb_sat_vars(n), solution(n) {}
    void reset(int n) { *this = SATSolver(n); }
    // (x == a) or (y == b)
    void clause(int x, bool a, int y, bool b) { imply(x, !a, y, b); }
    void add_x_or_y_constraint(bool a, int x, bool b, int y) { clause(x, a, y, b); }
    void imply(int x, bool a, int y, bool b) { implication(literal(x, a), literal(y, b)); }
    void force(int x, bool a = true) { clause(x, a, x, a); }
    void equal(int x, int y) {
        imply(x, true, y, true);
        imply(y, true, x, true);
    }
    void different(int x, int y) {
        clause(x, true, y, true);
        clause(x, false, y, false);
    }
    // A prefix flag means some preceding variable is true. Only forward implications
    // are needed; a satisfying assignment can always choose the exact prefix OR.
    void at_most_one(const std::vector<int> &vars) {
        int k = vars.size();
        if (k < 2) return;
        int prev = literal(vars[0], true);
        for (int i = 1; i < k; i++) {
            int x = literal(vars[i], true);
            implication(prev, neg(x));
            if (i + 1 == k) break;
            int next = V;
            V += 2;
            to.resize(V);
            from.resize(V);
            implication(prev, next);
            implication(x, next);
            prev = next;
        }
    }
    bool work() { return run(); }
    bool run() {
        FindStronglyConnectedComponents();
        conflict = -1;
        solution.resize(nb_sat_vars);
        for (int i = 0; i < nb_sat_vars; i++) {
            if (cmp[i] == cmp[i + nb_sat_vars]) {
                conflict = i;
                solution.clear();
                return false;
            }
            solution[i] = cmp[i] > cmp[i + nb_sat_vars];
        }
        return true;
    }

  private:
    int literal(int x, bool a) const {
        assert(0 <= x && x < nb_sat_vars);
        return a ? x : x + nb_sat_vars;
    }
    int neg(int x) const {
        if (x >= 2 * nb_sat_vars) return x ^ 1;
        return x < nb_sat_vars ? x + nb_sat_vars : x - nb_sat_vars;
    }
    void implication(int a, int b) {
        add_edge(a, b);
        if (neg(b) != a) add_edge(neg(b), neg(a));
    }
};
using TwoSat = SATSolver;
} // namespace cp
#endif


#endif
