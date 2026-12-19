#ifndef CPG_GRAPH
#define CPG_GRAPH
#include "../detail/arc_input.hpp"
#include "../detail/dijkstra.hpp"
#include "../detail/kruskal.hpp"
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
    struct Paths {
        std::vector<W> dist;
        std::vector<int> par, pe;
        bool to_target;
        explicit Paths(int n, bool reverse = false)
            : dist(n, INF), par(n, -1), pe(n, -1), to_target(reverse) {}
        bool reachable(int v) const { return dist[v] != INF; }
        std::vector<int> edge_path(int v) const {
            std::vector<int> ids;
            while (pe[v] != -1) {
                ids.push_back(pe[v]);
                v = par[v];
            }
            if (!to_target) std::reverse(ids.begin(), ids.end());
            return ids;
        }
        std::vector<int> path(int v) const {
            std::vector<int> a;
            if (dist[v] != INF)
                for (; v != -1; v = par[v]) a.push_back(v);
            if (!to_target) std::reverse(a.begin(), a.end());
            return a;
        }
    };
    // bfs ignores edge weights. bfs01 requires weights in {0,1}.
    Paths bfs01(const std::vector<int> &sources) const { return bfs(sources, true); }
    Paths bfs(const std::vector<int> &sources, bool binary = false) const {
        Paths p(n);
        std::deque<int> q;
        for (int s : sources) if (p.dist[s] == INF) {
            p.dist[s] = 0;
            q.push_back(s);
        }
        std::vector<bool> done(n);
        while (!q.empty()) {
            int u = q.front();
            q.pop_front();
            if (done[u]) continue;
            done[u] = true;
            for (auto [v, i, w] : adj[u]) {
                if (!binary) w = 1;
                assert(w == 0 || w == 1);
                if (p.dist[v] <= p.dist[u] + w) continue;
                p.dist[v] = p.dist[u] + w;
                p.par[v] = u;
                p.pe[v] = i;
                if (w)
                    q.push_back(v);
                else
                    q.push_front(v);
            }
        }
        return p;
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
        Paths p(n, reverse);
        detail::heap_dijkstra(p.dist, sources, [&](int u, auto relax) {
            for (auto [v, id, w] : g[u]) if (relax(v, w)) {
                p.par[v] = u;
                p.pe[v] = id;
            }
        });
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
