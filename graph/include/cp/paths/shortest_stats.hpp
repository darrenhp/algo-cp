#ifndef CPG_SHORTEST_STATS
#define CPG_SHORTEST_STATS
#include "../detail/arc_input.hpp"
#include "implicit_graph.hpp"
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
