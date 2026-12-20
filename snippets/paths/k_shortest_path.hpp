#ifndef CPG_K_SHORTEST_PATH
#define CPG_K_SHORTEST_PATH
#ifndef CPG_EI_GRAPH_GRAPH_TEMPLATE_HPP
#define CPG_EI_GRAPH_GRAPH_TEMPLATE_HPP
// Adapted from ei1333/library/graph/graph-template.hpp (Unlicense)
#include <cstddef>
#include <iostream>
#include <vector>
namespace cp {
template <typename T = int> struct Edge {
    int from, to;
    T cost;
    int idx;

    Edge() = default;

    Edge(int from, int to, T cost = 1, int idx = -1) : from(from), to(to), cost(cost), idx(idx) {}

    operator int() const { return to; }
};

template <typename T = int> struct AdjGraph {
    std::vector<std::vector<Edge<T>>> g;
    int es = 0;

    AdjGraph() = default;

    void reset(int vertices) { *this = AdjGraph(vertices); }
    explicit AdjGraph(int n) : g(n), es(0) {}

    std::size_t size() const { return g.size(); }

    void add_directed_edge(int from, int to, T cost = 1) {
        g[from].emplace_back(from, to, cost, es++);
    }

    void add_edge(int from, int to, T cost = 1) {
        g[from].emplace_back(from, to, cost, es);
        g[to].emplace_back(to, from, cost, es++);
    }

    void add(int u, int v, T w = 1) { add_edge(u, v, w); }
    void arc(int u, int v, T w = 1) { add_directed_edge(u, v, w); }

    inline std::vector<Edge<T>> &operator[](const int &k) { return g[k]; }

    inline const std::vector<Edge<T>> &operator[](const int &k) const { return g[k]; }
};

template <typename T = int> using Edges = std::vector<Edge<T>>;
} // namespace cp
#endif
#ifndef CPG_ARC_INPUT
#define CPG_ARC_INPUT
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
#include <limits>
#include <ranges>
#include <set>
namespace cp {
// Yen. Original interface adapted from ei1333/library (Unlicense). A path is identified
// by its edge ids, so parallel edges are distinct even on an undirected graph.
template <class T>
std::vector<std::pair<T, std::vector<int>>> k_shortest_path(const AdjGraph<T> &g, int s, int t,
                                                            int k) {
    using Route = std::pair<T, std::vector<int>>;
    constexpr T INF = std::numeric_limits<T>::max();
    if (k <= 0) return {};
    if (s == t) return {{0, {}}};
    int n = g.size();
    std::vector<int> other(g.es), ban(g.es, -1);
    std::vector<T> weight(g.es);
    for (const auto &row : g.g)
        for (auto e : row) {
            assert(e.cost >= 0);
            other[e.idx] = e.from ^ e.to;
            weight[e.idx] = e.cost;
        }
    std::vector<bool> blocked(n);
    std::vector<Route> ans;
    std::set<Route> candidates;
    auto spur = [&](int u, T base, const std::vector<int> &prefix, int step) {
        std::vector<T> d(n, INF);
        std::vector<int> par(n, -1), pe(n, -1);
        detail::heap_dijkstra(
            d, {u},
            [&](int v, auto relax) {
                for (auto e : g[v])
                    if (!blocked[e.to] && ban[e.idx] != step && relax(e.to, e.cost)) {
                        par[e.to] = v;
                        pe[e.to] = e.idx;
                    }
            },
            t);
        if (d[t] >= INF - base) return;
        auto ids = prefix;
        for (int x = t; x != u; x = par[x]) ids.push_back(pe[x]);
        std::ranges::reverse(ids | std::views::drop(prefix.size()));
        candidates.emplace(base + d[t], std::move(ids));
    };
    int step = 0;
    spur(s, 0, {}, step);
    while (!candidates.empty()) {
        ans.push_back(std::move(candidates.extract(candidates.begin()).value()));
        if ((int)ans.size() == k) break;
        std::fill(blocked.begin(), blocked.end(), false);
        std::vector<int> prefix, matching;
        for (int i = 0; i < (int)ans.size(); i++) matching.push_back(i);
        int u = s;
        T base = 0;
        for (int id : ans.back().second) {
            ++step;
            int cnt = 0;
            // Forbid the next edge of every answer sharing this prefix.
            for (int i : matching) {
                int e = ans[i].second[prefix.size()];
                ban[e] = step;
                if (e == id) matching[cnt++] = i;
            }
            matching.resize(cnt);
            spur(u, base, prefix, step);
            blocked[u] = true;
            prefix.push_back(id);
            base += weight[id];
            u ^= other[id];
        }
    }
    return ans;
}
struct KShortestPath {
    using W = long long;
    struct Index {
        int source;
        std::vector<W> dist;
        std::vector<std::vector<int>> ids;
        std::vector<int> other;
        W operator[](int i) const { return dist[i]; }
        const std::vector<int> &edge_path(int i) const { return ids[i]; }
        std::vector<int> path(int i) const {
            std::vector<int> a{source};
            for (int id : ids[i]) a.push_back(a.back() ^ other[id]);
            return a;
        }
    };
    explicit KShortestPath(int n) : g(n) {}
    void reset(int n) { *this = KShortestPath(n); }
    int arc(int u, int v, W w = 1) {
        g.arc(u, v, w);
        return g.es - 1;
    }
    int add(int u, int v, W w = 1) {
        g.add(u, v, w);
        return g.es - 1;
    }
    void read_arcs(int m, bool weighted = true, int base = 1, std::istream &in = std::cin) {
        detail::read_arcs<W>(*this, m, weighted, base, in);
    }
    std::vector<W> work(int s, int t, int k) const {
        std::vector<W> a;
        for (auto &r : k_shortest_path(g, s, t, k)) a.push_back(r.first);
        return a;
    }
    Index index(int s, int t, int k) const {
        Index a{s, {}, {}, std::vector<int>(g.es)};
        for (auto &row : g.g)
            for (auto e : row) a.other[e.idx] = e.from ^ e.to;
        for (auto &[d, ids] : k_shortest_path(g, s, t, k)) {
            a.dist.push_back(d);
            a.ids.push_back(std::move(ids));
        }
        return a;
    }

  private:
    AdjGraph<W> g;
};
} // namespace cp
#endif
