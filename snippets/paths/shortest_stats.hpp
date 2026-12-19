#ifndef CPG_SHORTEST_STATS
#define CPG_SHORTEST_STATS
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
// Count shortest walks by edge sequence. Zero-cost cycles can make the count infinite.
template <int Mod = 1000000007> struct ShortestStats {
    static_assert(Mod > 0);
    using W = long long;
    struct Arc {
        int to, id;
        W w;
    };
    struct Result : ImplicitGraph::Paths {
        std::vector<int> ways, min_edges, max_edges;
        std::vector<bool> infinite;
        explicit Result(ImplicitGraph::Paths p)
            : ImplicitGraph::Paths(std::move(p)), ways(dist.size()), min_edges(dist.size(), -1),
              max_edges(dist.size(), -1), infinite(dist.size()) {}
    };
    int n, m = 0;
    std::vector<std::vector<Arc>> adj;
    explicit ShortestStats(int n) : n(n), adj(n) {}
    void reset(int n) { *this = ShortestStats(n); }
    int arc(int u, int v, W w = 1) {
        assert(0 <= u && u < n && 0 <= v && v < n && w >= 0);
        adj[u].push_back({v, m, w});
        return m++;
    }
    void read_arcs(int m, bool weighted = true, int base = 1, std::istream &in = std::cin) {
        detail::read_arcs<W>(*this, m, weighted, base, in);
    }
    auto work(int s) const { return solve(*this, s); }
    // Accept cp::Graph directly without copying arcs. Undirected edges count in both directions.
    template <class G> static Result solve(const G &g, int s) {
        Result a(ImplicitGraph(g.n).dijkstra(s, [&](int u, auto emit) {
            for (auto e : g.adj[u]) emit(e.to, e.w, e.id);
        }));
        auto tight = [&](int u, auto e) { return a.reachable(e.to) && a[e.to] - a[u] == e.w; };
        // BFS on tight arcs gives minimum hops even inside zero-weight SCCs.
        std::vector<int> deg(g.n), q{s};
        a.min_edges[s] = 0;
        for (int i = 0; i < (int)q.size(); i++) {
            int u = q[i];
            for (auto e : g.adj[u]) if (tight(u, e)) {
                int v = e.to;
                ++deg[v];
                if (a.min_edges[v] < 0) {
                    a.min_edges[v] = a.min_edges[u] + 1;
                    a.par[v] = u;
                    a.pe[v] = e.id;
                    q.push_back(v);
                }
            }
        }
        // Kahn leaves exactly the vertices reachable from a tight cycle.
        q.clear();
        a.ways[s] = 1 % Mod;
        a.max_edges[s] = 0;
        if (!deg[s]) q.push_back(s);
        for (int i = 0; i < (int)q.size(); i++) {
            int u = q[i];
            for (auto e : g.adj[u]) if (tight(u, e)) {
                int v = e.to;
                a.ways[v] = (W(a.ways[v]) + a.ways[u]) % Mod;
                a.max_edges[v] = std::max(a.max_edges[v], a.max_edges[u] + 1);
                if (!--deg[v]) q.push_back(v);
            }
        }
        for (int v = 0; v < g.n; v++) if (deg[v]) {
            a.infinite[v] = true;
            a.ways[v] = a.max_edges[v] = -1;
        }
        return a;
    }
};
} // namespace cp
#endif
