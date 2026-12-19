#ifndef CPG_EI_GRAPH_GRAPH_TEMPLATE_HPP
#define CPG_EI_GRAPH_GRAPH_TEMPLATE_HPP
// Adapted from ei1333/library/graph/graph-template.hpp (Unlicense)
#include <cstddef>
#include <iostream>
#include <vector>
namespace cp {
template <typename T = int> struct Edge {
    int from, to;
    T cost;
    int idx;

    Edge() = default;

    Edge(int from, int to, T cost = 1, int idx = -1) : from(from), to(to), cost(cost), idx(idx) {}

    operator int() const { return to; }
};

template <typename T = int> struct AdjGraph {
    std::vector<std::vector<Edge<T>>> g;
    int es = 0;

    AdjGraph() = default;

    void reset(int vertices) { *this = AdjGraph(vertices); }
    explicit AdjGraph(int n) : g(n), es(0) {}

    std::size_t size() const { return g.size(); }

    void add_directed_edge(int from, int to, T cost = 1) {
        g[from].emplace_back(from, to, cost, es++);
    }

    void add_edge(int from, int to, T cost = 1) {
        g[from].emplace_back(from, to, cost, es);
        g[to].emplace_back(to, from, cost, es++);
    }

    void add(int u, int v, T w = 1) { add_edge(u, v, w); }
    void arc(int u, int v, T w = 1) { add_directed_edge(u, v, w); }

    inline std::vector<Edge<T>> &operator[](const int &k) { return g[k]; }

    inline const std::vector<Edge<T>> &operator[](const int &k) const { return g[k]; }
};

template <typename T = int> using Edges = std::vector<Edge<T>>;
} // namespace cp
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
#include <cassert>
#ifndef CPG_EI_GRAPH_OTHERS_TOPOLOGICAL_SORT_HPP
#define CPG_EI_GRAPH_OTHERS_TOPOLOGICAL_SORT_HPP
// Adapted from ei1333/library/graph/others/topological-sort.hpp (Unlicense)
#include <stack>
#include <vector>
namespace cp {
/**
 * @brief Topological Sort(トポロジカルソート)
 *
 */
template <typename T> std::vector<int> topological_sort(const AdjGraph<T> &g) {
    const int N = (int)g.size();
    std::vector<int> deg(N);
    for (int i = 0; i < N; i++) {
        for (auto &to : g[i]) ++deg[to];
    }
    std::stack<int> st;
    for (int i = 0; i < N; i++) {
        if (deg[i] == 0) st.emplace(i);
    }
    std::vector<int> ord;
    while (!st.empty()) {
        auto p = st.top();
        st.pop();
        ord.emplace_back(p);
        for (auto &to : g[p]) {
            if (--deg[to] == 0) st.emplace(to);
        }
    }
    return ord;
}
} // namespace cp
#endif
#ifndef CPG_EI_GRAPH_OTHERS_OFFLINE_DAG_REACHABILITY_HPP
#define CPG_EI_GRAPH_OTHERS_OFFLINE_DAG_REACHABILITY_HPP
// Adapted from ei1333/library/graph/others/offline-dag-reachability.hpp (Unlicense)
#include <algorithm>
#include <cstdint>
#include <utility>
#include <vector>
namespace cp {
/**
 * @brief Offline Dag Reachability(DAGの到達可能性クエリ)
 *
 */

template <class T>
std::vector<int> offline_dag_reachability(const AdjGraph<T> &g, const detail::ReachQueries &qs) {
    auto order = topological_sort(g);
    assert(order.size() == g.size());
    return detail::dag_batch(g, order, qs);
}
// General directed graphs. Query endpoints always use original vertex ids.
template <class T>
std::vector<int> offline_reachability(const AdjGraph<T> &g, detail::ReachQueries qs) {
    return Condensation::solve(g).reachable(std::move(qs));
}
} // namespace cp
#endif
