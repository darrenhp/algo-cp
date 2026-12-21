#ifndef CPG_SHORTEST_DAG
#define CPG_SHORTEST_DAG
#include "../detail/arc_input.hpp"
#include "../detail/dijkstra.hpp"
#include <algorithm>
#include <cassert>
#include <climits>
#include <functional>
#include <numeric>
#include <queue>
#include <utility>
#include <vector>
// 最短路必经点与边 · O((n+m) log(n+m))
// 精确判断哪些点和输入边出现在所有最短路上。
// 顶点从 0 开始编号。读入函数默认按 1 编号，传 base = 0 可读入从 0 开始的数据。
namespace cp {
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
        for (int i = 0; i < (int)edges.size(); i++) {
            auto [u, v, w] = edges[i];
            if (!on_path[i]) continue;
            ++diff[rank[u]];
            --diff[rank[v]];
        }
        std::partial_sum(diff.begin(), diff.end(), diff.begin());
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
}
#endif
