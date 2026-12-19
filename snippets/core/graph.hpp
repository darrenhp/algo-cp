#ifndef CPG_GRAPH
#define CPG_GRAPH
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
        for (auto &[u, v] : qs) {
            u = id[u];
            v = id[v];
        }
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
#ifndef CPG_KRUSKAL
#define CPG_KRUSKAL
#ifndef CPG_EI_STRUCTURE_UNION_FIND_UNION_FIND_HPP
#define CPG_EI_STRUCTURE_UNION_FIND_UNION_FIND_HPP
// Adapted from ei1333/library/structure/union-find/union-find.hpp (Unlicense)
#include <cstddef>
namespace cp {
struct UnionFind {
    std::vector<int> data;

    UnionFind() = default;

    explicit UnionFind(std::size_t sz) : data(sz, -1) {}

    bool unite(int x, int y) {
        x = find(x);
        y = find(y);
        if (x == y) return false;
        if (data[x] > data[y]) std::swap(x, y);
        data[x] += data[y];
        data[y] = x;
        return true;
    }

    int find(int k) {
        if (data[k] < 0) return (k);
        return data[k] = find(data[k]);
    }

    int size(int k) { return -data[find(k)]; }

    bool same(int x, int y) { return find(x) == find(y); }

    std::vector<std::vector<int>> groups() {
        int n = (int)data.size();
        std::vector<std::vector<int>> ret(n);
        for (int i = 0; i < n; i++) {
            ret[find(i)].emplace_back(i);
        }
        ret.erase(std::remove_if(ret.begin(), ret.end(),
                                 [&](const std::vector<int> &v) { return v.empty(); }),
                  ret.end());
        return ret;
    }
};
} // namespace cp
#endif
namespace cp::detail {
template <class E> std::vector<int> weight_order(const std::vector<E> &edges) {
    std::vector<int> ids(edges.size());
    std::iota(ids.begin(), ids.end(), 0);
    std::sort(ids.begin(), ids.end(), [&](int i, int j) {
        return edges[i].w != edges[j].w ? edges[i].w < edges[j].w : i < j;
    });
    return ids;
}
template <class E>
std::vector<int> kruskal(int n, const std::vector<E> &edges, const std::vector<int> &order) {
    UnionFind uf(n);
    std::vector<int> ids;
    for (int i : order) if (uf.unite(edges[i].u, edges[i].v)) ids.push_back(i);
    return ids;
}
struct MSTInput {
    using W = long long;
    struct Edge {
        int u, v;
        W w;
    };
    int n;
    std::vector<Edge> edges;
    explicit MSTInput(int n) : n(n) { assert(n > 0); }
    void reset(int vertices) {
        assert(vertices > 0);
        n = vertices;
        edges.clear();
    }
    void read_edges(int m, int base = 1, std::istream &in = std::cin) {
        for (int i = 0; i < m; i++) {
            int u, v;
            W w;
            if (!(in >> u >> v >> w)) return;
            add(u - base, v - base, w);
        }
    }
    int add(int u, int v, W w = 1) {
        assert(0 <= u && u < n && 0 <= v && v < n);
        edges.push_back({u, v, w});
        return (int)edges.size() - 1;
    }
};
} // namespace cp::detail
#endif
#ifndef CPG_IMPLICIT_GRAPH
#define CPG_IMPLICIT_GRAPH
#ifndef CPG_DIJKSTRA
#define CPG_DIJKSTRA
#include <functional>
#include <queue>
namespace cp::detail {
template <class W>
using MinHeap = std::priority_queue<std::pair<W, int>, std::vector<std::pair<W, int>>,
                                    std::greater<std::pair<W, int>>>;

// d starts at infinity. Each settled vertex is scanned once. Updating parents
// only on strict improvements prevents cycles even along zero-cost arcs.
template <class W, class Heap = MinHeap<W>, class Scan>
void heap_dijkstra(std::vector<W> &d, const std::vector<int> &sources, Scan scan, int target = -1) {
    Heap q;
    for (int s : sources) {
        assert(0 <= s && s < (int)d.size());
        if (d[s] == 0) continue;
        d[s] = 0;
        q.emplace(0, s);
    }
    while (!q.empty()) {
        auto [du, u] = q.top();
        q.pop();
        if (d[u] != du) continue;
        if (u == target) break;
        scan(u, [&](int v, W w) {
            assert(w >= 0);
            if (d[v] <= du || w >= d[v] - du) return false;
            d[v] = du + w;
            q.emplace(d[v], v);
            return true;
        });
    }
}
} // namespace cp::detail
#endif
#ifndef CPG_PATH_RESULT
#define CPG_PATH_RESULT
#include <climits>
namespace cp::detail {
// A missing transition label never truncates the vertex path.
template <class W = long long, W Inf = LLONG_MAX / 4> struct PathResult {
    static constexpr W INF = Inf;
    std::vector<W> dist;
    std::vector<int> par, pe;
    bool to_target;
    explicit PathResult(int n, bool reverse = false)
        : dist(n, INF), par(n, -1), pe(n, -1), to_target(reverse) {}
    W operator[](int v) const { return dist[v]; }
    bool reachable(int v) const { return dist[v] != INF; }
    std::vector<int> path(int v) const {
        std::vector<int> a;
        if (reachable(v))
            for (; v != -1; v = par[v]) a.push_back(v);
        if (!to_target) std::reverse(a.begin(), a.end());
        return a;
    }
    std::vector<int> edge_path(int v) const {
        std::vector<int> a;
        for (; par[v] != -1; v = par[v]) a.push_back(pe[v]);
        if (!to_target) std::reverse(a.begin(), a.end());
        return a;
    }
};
} // namespace cp::detail
#endif
#include <deque>
namespace cp {
// expand(u,emit) enumerates transitions with emit(v,weight,id). Labels are optional.
struct ImplicitGraph {
    using W = long long;
    using Paths = detail::PathResult<>;
    static constexpr W INF = Paths::INF;
    int n;
    explicit ImplicitGraph(int n) : n(n) {}
    void reset(int vertices) { n = vertices; }
    template <class F> Paths dijkstra(const std::vector<int> &sources, F &&expand) const {
        Paths p(n);
        detail::heap_dijkstra(p.dist, sources, [&](int u, auto relax) {
            expand(u, [&](int v, W w = 1, int id = -1) {
                assert(0 <= v && v < n);
                if (relax(v, w)) {
                    p.par[v] = u;
                    p.pe[v] = id;
                }
            });
        });
        return p;
    }
    template <class F> Paths dijkstra(int s, F &&expand) const {
        return dijkstra(std::vector<int>{s}, expand);
    }
    template <class F> Paths bfs01(const std::vector<int> &sources, F &&expand) const {
        Paths p(n);
        std::deque<int> q;
        std::vector<bool> done(n);
        for (int s : sources) {
            assert(0 <= s && s < n);
            if (!p.reachable(s)) {
                p.dist[s] = 0;
                q.push_back(s);
            }
        }
        while (!q.empty()) {
            int u = q.front();
            q.pop_front();
            if (done[u]) continue;
            done[u] = true;
            expand(u, [&](int v, W w = 1, int id = -1) {
                assert(0 <= v && v < n && (w == 0 || w == 1));
                if (p[v] <= p[u] + w) return;
                p.dist[v] = p[u] + w;
                p.par[v] = u;
                p.pe[v] = id;
                if (w)
                    q.push_back(v);
                else
                    q.push_front(v);
            });
        }
        return p;
    }
    template <class F> Paths bfs01(int s, F &&expand) const {
        return bfs01(std::vector<int>{s}, expand);
    }
    // O(n^2) calls, O(n) space. cost(u,v) returns INF for missing arcs.
    template <class F> Paths dense(int s, F &&cost) const {
        assert(0 <= s && s < n);
        Paths p(n);
        std::vector<bool> done(n);
        p.dist[s] = 0;
        for (;;) {
            int u = -1;
            for (int v = 0; v < n; v++)
                if (!done[v] && p.reachable(v) && (u < 0 || p[v] < p[u])) u = v;
            if (u < 0) break;
            done[u] = true;
            for (int v = 0; v < n; v++) if (!done[v] && p[v] > p[u]) {
                W w = cost(u, v);
                assert(w >= 0);
                if (w < p[v] - p[u]) {
                    p.dist[v] = p[u] + w;
                    p.par[v] = u;
                }
            }
        }
        return p;
    }
};
} // namespace cp
#endif
namespace cp {
// 0-based. add = undirected, arc = directed. Both return the original edge id.
struct Graph {
    using W = long long;
    static constexpr W INF = LLONG_MAX / 4;
    struct Edge {
        int u, v;
        W w;
    };
    struct Arc {
        int to, id;
        W w;
    };
    int n, directed_count = 0;
    std::vector<Edge> edges;
    std::vector<std::vector<Arc>> adj;
    explicit Graph(int n) : n(n), adj(n) {}
    void reset(int vertices) { *this = Graph(vertices); }
    // Append m edges. Convert input labels to 0-based during extraction.
    void read(int m, bool weighted = false, bool directed = false, int base = 1,
              std::istream &in = std::cin) {
        if (directed) return read_arcs(m, weighted, base, in);
        for (int i = 0; i < m; i++) {
            int u, v;
            W w = 1;
            if (!(in >> u >> v) || (weighted && !(in >> w))) return;
            add(u - base, v - base, w);
        }
    }
    void read_arcs(int m, bool weighted = true, int base = 1, std::istream &in = std::cin) {
        detail::read_arcs<W>(*this, m, weighted, base, in);
    }
    void read_tree(std::istream &in = std::cin, int base = 1) {
        read(n - 1, false, false, base, in);
    }
    // Replay original edges once, in input order. The target owns its state.
    // A two-argument target intentionally drops weights (e.g. SCC or Lowlink).
    template <class Target> Target directed() const
        requires requires(int n) { Target(n); } &&
                 (requires(Target &t, W w) { t.arc(0, 0, w); } || requires(Target &t) { t.arc(0, 0); })
    {
        assert(directed_count == (int)edges.size());
        Target t(n);
        for (auto [u, v, w] : edges) {
            if constexpr (requires { t.arc(u, v, w); })
                t.arc(u, v, w);
            else
                t.arc(u, v);
        }
        return t;
    }
    // Some legacy add() methods insert a single arc. Never silently drop the reverse edge.
    template <class Target> Target undirected() const
        requires requires(int n) { Target(n); } && (!requires { requires Target::directed_only; }) &&
                 (requires(Target &t, W w) { t.add(0, 0, w); } || requires(Target &t) { t.add(0, 0); })
    {
        assert(directed_count == 0);
        Target t(n);
        for (auto [u, v, w] : edges) {
            if constexpr (requires { t.add(u, v, w); })
                t.add(u, v, w);
            else
                t.add(u, v);
        }
        return t;
    }
    template <class Tree> Tree tree(int root = 0) const {
        assert((int)edges.size() == n - 1);
        auto t = undirected<Tree>();
        t.work(root);
        return t;
    }
    // Initial values are indexed by vertex, independently of edge weights.
    template <class Tree, class S> Tree tree(const std::vector<S> &values, int root = 0) const {
        assert((int)edges.size() == n - 1 && (int)values.size() == n);
        auto t = undirected<Tree>();
        t.work(values, root);
        return t;
    }
    // Use the input edge weights with an edge-mode TreeRanges specialization.
    template <class Tree> Tree edge_tree(int root = 0) const {
        assert(directed_count == 0 && (int)edges.size() == n - 1);
        Tree t(n, true);
        for (auto [u, v, w] : edges) t.add(u, v);
        t.work_edges(edges, root);
        return t;
    }
    int size() const { return n; }
    const auto &operator[](int u) const { return adj[u]; }
    int arc(int u, int v, W w = 1) {
        assert(0 <= u && u < n && 0 <= v && v < n);
        ++directed_count;
        int i = edges.size();
        edges.push_back({u, v, w});
        adj[u].push_back({v, i, w});
        return i;
    }
    int add(int u, int v, W w = 1) {
        int i = arc(u, v, w);
        --directed_count;
        adj[v].push_back({u, i, w});
        return i;
    }
    using Paths = ImplicitGraph::Paths;
    Paths bfs01(const std::vector<int> &sources) const { return bfs(sources, true); }
    Paths bfs(const std::vector<int> &sources, bool binary = false) const {
        return ImplicitGraph(n).bfs01(sources, [&](int u, auto emit) {
            for (auto [v, id, w] : adj[u]) emit(v, binary ? w : 1, id);
        });
    }
    Paths bfs(int s) const { return bfs(std::vector<int>{s}); }
    Paths bfs01(int s) const { return bfs({s}, true); }
    Paths dijkstra(const std::vector<int> &sources) const { return search(adj, sources, false); }
    Paths dijkstra(int s) const { return dijkstra(std::vector<int>{s}); }
    // One backward run. path(u) and edge_path(u) are in original u -> target order.
    Paths dijkstra_to(const std::vector<int> &targets) const {
        std::vector<std::vector<Arc>> incoming(n);
        for (int u = 0; u < n; u++)
            for (auto [v, id, w] : adj[u]) incoming[v].push_back({u, id, w});
        return search(incoming, targets, true);
    }
    Paths dijkstra_to(int t) const { return dijkstra_to(std::vector<int>{t}); }

  private:
    Paths search(const std::vector<std::vector<Arc>> &g, const std::vector<int> &sources,
                 bool reverse) const {
        auto p = ImplicitGraph(n).dijkstra(sources, [&](int u, auto emit) {
            for (auto [v, id, w] : g[u]) emit(v, w, id);
        });
        p.to_target = reverse;
        return p;
    }

  public:
    Condensation scc() const { return Condensation::solve(adj); }
    std::vector<int> topo() const {
        std::vector<int> deg(n), a;
        for (auto &row : adj)
            for (auto e : row) ++deg[e.to];
        for (int u = 0; u < n; ++u) if (!deg[u]) a.push_back(u);
        for (int i = 0; i < (int)a.size(); ++i)
            for (auto e : adj[a[i]]) if (!--deg[e.to]) a.push_back(e.to);
        return a; // size < n iff cyclic
    }
    // Undirected only. Returns a minimum spanning forest and original edge ids.
    std::pair<W, std::vector<int>> mst() const {
        assert(!directed_count);
        auto ids = detail::kruskal(n, edges, detail::weight_order(edges));
        __int128 sum = 0;
        for (int i : ids) sum += edges[i].w;
        assert(LLONG_MIN <= sum && sum <= LLONG_MAX);
        return {W(sum), std::move(ids)};
    }
    // Read the original undirected edge list in place. The result owns its data.
    template <class Algorithm> auto solve_undirected() const {
        assert(n > 0 && !directed_count);
        return Algorithm::solve(n, edges);
    }
    Graph subgraph(const std::vector<int> &ids) const {
        assert(!directed_count);
        Graph g(n);
        for (int i : ids) {
            auto [u, v, w] = edges[i];
            g.add(u, v, w);
        }
        return g;
    }
};
} // namespace cp
#endif
