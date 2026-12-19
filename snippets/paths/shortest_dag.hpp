#ifndef CPG_SHORTEST_DAG
#define CPG_SHORTEST_DAG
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
#include <algorithm>
#include <cassert>
#include <climits>
#include <functional>
#include <numeric>
#include <queue>
#include <utility>
#include <vector>
namespace cp {
// Positive directed weights only. Criticality is determined without hashing or path counts.
struct ShortestDAG {
    using W = long long;
    static constexpr W INF = LLONG_MAX / 4;
    struct Edge {
        int u, v;
        W w;
    };
    int n;
    std::vector<Edge> edges;
    std::vector<bool> on_path, mandatory, mandatory_edge;
    void reset(int vertices) { *this = ShortestDAG(vertices); }
    explicit ShortestDAG(int n) : n(n) {}
    void read_arcs(int m, bool weighted = true, int base = 1, std::istream &in = std::cin) {
        cp::detail::read_arcs<W>(*this, m, weighted, base, in);
    }
    int arc(int u, int v, W w) {
        assert(0 < w && w < INF);
        edges.push_back({u, v, w});
        return (int)edges.size() - 1;
    }
    std::vector<W> dist(int source, bool rev) const {
        std::vector<std::vector<int>> adj(n);
        for (int i = 0; i < (int)edges.size(); ++i) adj[rev ? edges[i].v : edges[i].u].push_back(i);
        std::vector<W> d(n, INF);
        detail::heap_dijkstra(d, {source}, [&](int u, auto relax) {
            for (int i : adj[u]) {
                const auto &e = edges[i];
                relax(rev ? e.u : e.v, e.w);
            }
        });
        return d;
    }
    W work(int s, int t) {
        on_path.assign(edges.size(), false);
        mandatory_edge = on_path;
        mandatory.assign(n, false);
        // Positive weights make settlement order topological for tight edges.
        std::vector<std::vector<int>> out(n);
        for (int i = 0; i < (int)edges.size(); i++) out[edges[i].u].push_back(i);
        std::vector<W> a(n, INF);
        std::vector<int> ord;
        detail::heap_dijkstra(
            a, {s},
            [&](int u, auto relax) {
                ord.push_back(u);
                for (int i : out[u]) relax(edges[i].v, edges[i].w);
            },
            t);
        if (a[t] == INF) return INF;
        ord.push_back(t);
        std::vector<bool> good(n, false);
        good[t] = true;
        for (auto it = ord.rbegin(); it != ord.rend(); ++it) {
            int u = *it;
            for (int i : out[u]) {
                auto [_, v, w] = edges[i];
                if (good[v] && a[u] + w == a[v]) on_path[i] = good[u] = true;
            }
        }
        std::vector<int> rank(n), diff(n + 1);
        int count = 0;
        for (int u : ord) if (good[u]) rank[u] = count++;
        // Every s-t path crosses each prefix cut exactly once.
        for (int i = 0; i < (int)edges.size(); i++) {
            auto [u, v, w] = edges[i];
            if (!on_path[i]) continue;
            ++diff[rank[u]];
            --diff[rank[v]];
        }
        std::partial_sum(diff.begin(), diff.end(), diff.begin());
        // At vertex v, subtract the edges ending at v from the previous cut.
        std::vector<int> incoming(n);
        for (int i = 0; i < (int)edges.size(); i++) if (on_path[i]) {
            auto [u, v, w] = edges[i];
            ++incoming[v];
            mandatory_edge[i] = diff[rank[u]] == 1;
        }
        mandatory[s] = true;
        for (int v : ord) if (good[v] && v != s) mandatory[v] = diff[rank[v] - 1] == incoming[v];
        return a[t];
    }
};
} // namespace cp
#endif
