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
