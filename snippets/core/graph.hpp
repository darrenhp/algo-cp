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
#ifndef CPG_KRUSKAL
#define CPG_KRUSKAL
#ifndef CPG_EI_STRUCTURE_UNION_FIND_UNION_FIND_HPP
#define CPG_EI_STRUCTURE_UNION_FIND_UNION_FIND_HPP
// Adapted from ei1333/library/structure/union-find/union-find.hpp (Unlicense)
#include <algorithm>
#include <cstddef>
#include <utility>
#include <vector>
namespace cp {
struct UnionFind {
    std::vector<int> data;

    UnionFind() = default;

    explicit UnionFind(std::size_t sz) : data(sz, -1) {}

    bool unite(int x, int y) {
        x = find(x), y = find(y);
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
#include <cassert>
#include <iostream>
#include <numeric>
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
#include <cassert>
#include <functional>
#include <queue>
#include <utility>
#include <vector>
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
#include <algorithm>
#include <climits>
#include <vector>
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
                if (relax(v, w)) p.par[v] = u, p.pe[v] = id;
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
            if (!p.reachable(s)) p.dist[s] = 0, q.push_back(s);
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
                if (w < p[v] - p[u]) p.dist[v] = p[u] + w, p.par[v] = u;
            }
        }
        return p;
    }
};
} // namespace cp
#endif
#include <algorithm>
#include <cassert>
#include <climits>
#include <deque>
#include <functional>
#include <iostream>
#include <numeric>
#include <queue>
#include <utility>
#include <vector>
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
    template <class Target> Target directed() const {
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
    template <class Target> Target undirected() const {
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
