#ifndef CPG_JOHNSON
#define CPG_JOHNSON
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
#ifndef CPG_DIFFERENCE_CONSTRAINTS
#define CPG_DIFFERENCE_CONSTRAINTS
namespace cp {
// x[v]-x[u] <= w. All vertices start reachable from a virtual source.
struct DifferenceConstraints {
    static constexpr bool directed_only = true;
    struct Edge {
        int u, v;
        long long w;
    };
    int n;
    std::vector<Edge> edges;
    std::vector<__int128> x;
    std::vector<int> cycle;
    void reset(int vertices) { *this = DifferenceConstraints(vertices); }
    explicit DifferenceConstraints(int n) : n(n) {}
    int arc(int u, int v, long long w) { return add(u, v, w); }
    int add(int u, int v, long long w) {
        edges.push_back({u, v, w});
        return (int)edges.size() - 1;
    }
    bool work() {
        x.assign(n, 0);
        cycle.clear();
        if (!n) return true;
        std::vector<int> prev(n, -1);
        int last = -1;
        for (int round = 0; round < n; round++) {
            last = -1;
            for (int i = 0; i < (int)edges.size(); i++) {
                auto [u, v, w] = edges[i];
                if (x[v] > x[u] + w) {
                    x[v] = x[u] + w;
                    prev[v] = i;
                    last = v;
                }
            }
            if (last < 0) return true;
        }
        for (int i = 0; i < n; i++) last = edges[prev[last]].u;
        int u = last;
        do {
            cycle.push_back(prev[u]);
            u = edges[prev[u]].u;
        } while (u != last);
        std::reverse(cycle.begin(), cycle.end());
        return false;
    }
};
} // namespace cp
#endif
namespace cp {
// Reweight once, then query selected rows. All intermediate and final labels are wide.
struct Johnson {
    using W = long long;
    using Wide = __int128;
    static constexpr Wide INF = Wide(1) << 120;
    using Paths = detail::PathResult<Wide, INF>;
    explicit Johnson(int n) : constraints(n), out(n) {}
    void reset(int n) { *this = Johnson(n); }
    int arc(int u, int v, W w = 1) {
        assert(0 <= u && u < constraints.n && 0 <= v && v < constraints.n);
        ready = false;
        constraints.cycle.clear();
        int id = constraints.arc(u, v, w);
        out[u].push_back(id);
        return id;
    }
    void read_arcs(int m, bool weighted = true, int base = 1, std::istream &in = std::cin) {
        detail::read_arcs<W>(*this, m, weighted, base, in);
    }
    bool work() { return ready = constraints.work(); }
    const std::vector<int> &negative_cycle() const { return constraints.cycle; }
    Paths from(int s) const {
        assert(ready);
        const auto &h = constraints.x;
        Paths p(constraints.n);
        detail::heap_dijkstra(p.dist, {s}, [&](int u, auto relax) {
            for (int id : out[u]) {
                const auto &e = constraints.edges[id];
                if (relax(e.v, h[u] + e.w - h[e.v])) {
                    p.par[e.v] = u;
                    p.pe[e.v] = id;
                }
            }
        });
        for (int v = 0; v < constraints.n; v++) if (p.reachable(v)) p.dist[v] += h[v] - h[s];
        return p;
    }
    template <class F> void each_row(F &&visit) const {
        assert(ready);
        for (int s = 0; s < constraints.n; s++) visit(s, from(s));
    }

  private:
    DifferenceConstraints constraints;
    std::vector<std::vector<int>> out;
    bool ready = false;
};
} // namespace cp
#endif
