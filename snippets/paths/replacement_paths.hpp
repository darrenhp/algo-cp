#ifndef CPG_REPLACEMENT_PATHS
#define CPG_REPLACEMENT_PATHS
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
#include <algorithm>
#include <climits>
#include <tuple>
namespace cp {
// One independent edge deletion per query. Undirected, nonnegative weights.
struct ReplacementPaths {
    using W = long long;
    static constexpr W INF = LLONG_MAX;
    struct Arc {
        int to, id;
        W w;
    };
    struct Detour {
        int u = -1, v = -1, id = -1;
    };
    struct Result {
        W original = INF;
        std::vector<W> dist;
        std::vector<Detour> via;
        std::vector<int> par, pe, next, ne;
        int target;
        W operator[](int id) const { return dist[id]; }
        bool reachable(int id) const { return dist[id] != INF; }
        std::vector<int> path(int id) const { return restore(id, false); }
        std::vector<int> edge_path(int id) const { return restore(id, true); }

      private:
        std::vector<int> restore(int id, bool edges) const {
            std::vector<int> a;
            if (!reachable(id)) return a;
            auto [u, v, e] = via[id];
            for (int x = e < 0 ? target : u; x != -1; x = par[x])
                if (!edges || pe[x] >= 0) a.push_back(edges ? pe[x] : x);
            std::reverse(a.begin(), a.end());
            if (e >= 0 && edges) a.push_back(e);
            for (int x = v; x != -1; x = next[x])
                if (!edges || ne[x] >= 0) a.push_back(edges ? ne[x] : x);
            return a;
        }
    };
    explicit ReplacementPaths(int n) : g(n) {}
    void reset(int n) { *this = ReplacementPaths(n); }
    int add(int u, int v, W w = 1) {
        assert(w >= 0);
        g[u].push_back({v, m, w});
        g[v].push_back({u, m, w});
        return m++;
    }
    Result work(int s, int t) const {
        int n = g.size();
        Result r;
        r.target = t;
        r.via.resize(m);
        r.dist.assign(m, INF);
        // Break zero-weight ties by hop count. Every simple path has fewer than n edges.
        using D = __int128;
        constexpr D inf = D(1) << 120;
        auto cost = [&](W w) { return D(w) * n + 1; };
        auto decode = [&](D x) { return x / n >= INF ? INF : W(x / n); };
        auto run = [&](int root, std::vector<int> &p, std::vector<int> &id,
                       std::vector<int> *order) {
            std::vector<D> d(n, inf);
            p.assign(n, -1);
            id.assign(n, -1);
            detail::heap_dijkstra(d, {root}, [&](int u, auto relax) {
                if (order) order->push_back(u);
                for (auto e : g[u]) if (relax(e.to, cost(e.w))) {
                    p[e.to] = u;
                    id[e.to] = e.id;
                }
            });
            return d;
        };
        std::vector<int> order;
        auto ds = run(s, r.par, r.pe, &order);
        if (ds[t] == inf) return r;
        r.original = decode(ds[t]);
        r.dist.assign(m, r.original);
        if (s == t) return r;
        auto dt = run(t, r.next, r.ne, nullptr);
        std::vector<int> route, pos(n, -1);
        std::vector<bool> on(m);
        for (int v = t; v != -1; v = r.par[v]) route.push_back(v);
        std::reverse(route.begin(), route.end());
        for (int i = 0; i < (int)route.size(); i++) {
            int v = route[i];
            pos[v] = i;
            if (i) {
                on[r.pe[v]] = true;
                r.next[route[i - 1]] = v;
                r.ne[route[i - 1]] = r.pe[v];
            }
        }
        // pos is the attachment to the s-tree path. The t-tree attachment cannot
        // lie earlier: otherwise swapping the two branches shortens one of them.
        for (int u : order) if (pos[u] < 0) pos[u] = pos[r.par[u]];
        std::vector<std::vector<std::pair<int, Arc>>> start(route.size());
        for (int u : order)
            for (auto e : g[u])
                if (!on[e.id] && pos[u] < pos[e.to]) start[pos[u]].emplace_back(u, e);
        using Item = std::tuple<D, int, int, int>;
        std::priority_queue<Item, std::vector<Item>, std::greater<Item>> q;
        for (int i = 0; i + 1 < (int)route.size(); i++) {
            for (auto [u, e] : start[i]) q.emplace(ds[u] + cost(e.w) + dt[e.to], u, e.to, e.id);
            while (!q.empty() && pos[std::get<2>(q.top())] <= i) q.pop();
            int id = r.pe[route[i + 1]];
            r.dist[id] = INF;
            if (!q.empty()) {
                auto [d, u, v, e] = q.top();
                r.dist[id] = decode(d);
                r.via[id] = {u, v, e};
            }
        }
        return r;
    }

  private:
    int m = 0;
    std::vector<std::vector<Arc>> g;
};
} // namespace cp
#endif
