#ifndef CPG_IMPLICIT_GRAPH
#define CPG_IMPLICIT_GRAPH
#include "../detail/dijkstra.hpp"
#include "../detail/path_result.hpp"
#include <deque>
// 隐式图与分层最短路 · 堆 O((n+m) log(n+m+2))，稠密 O(n²)
// 按需枚举状态转移，不存分层图的边。
// 顶点从 0 开始编号。
namespace cp {
// 网格最短路见 graph/grid_graph.hpp 的 GridGraph 示例。用 neighbors 枚举可走的边，无需存邻接表。
// expand(u, emit) 调用 emit(v, 权值, 边号)，后两项默认 1、-1。多源传起点编号数组。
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
}
#endif
