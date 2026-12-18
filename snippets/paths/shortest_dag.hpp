#ifndef CPG_SHORTEST_DAG
#define CPG_SHORTEST_DAG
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
    explicit ShortestDAG(int n) : n(n) {}
    int arc(int u, int v, W w) {
        assert(0 < w && w < INF);
        edges.push_back({u, v, w});
        return (int)edges.size() - 1;
    }
    std::vector<W> dist(int s, bool rev) const {
        using P = std::pair<W, int>;
        std::vector<std::vector<P>> g(n);
        for (auto [u, v, w] : edges) {
            if (rev)
                std::swap(u, v);
            g[u].emplace_back(w, v);
        }
        std::vector<W> d(n, INF);
        d[s] = 0;
        std::priority_queue<P, std::vector<P>, std::greater<P>> q;
        q.emplace(0, s);
        while (!q.empty()) {
            auto [x, u] = q.top();
            q.pop();
            if (x != d[u])
                continue;
            for (auto [w, v] : g[u])
                if (x + w < d[v]) {
                    d[v] = x + w;
                    q.emplace(d[v], v);
                }
        }
        return d;
    }
    W work(int s, int t) {
        auto a = dist(s, false), b = dist(t, true);
        on_path.assign(edges.size(), false);
        mandatory_edge = on_path;
        mandatory.assign(n, false);
        if (a[t] == INF)
            return INF;
        std::vector<int> ord, rank(n), diff(n + 1);
        for (int i = 0; i < n; i++)
            if (a[i] + b[i] == a[t])
                ord.push_back(i);
        std::sort(ord.begin(), ord.end(), [&](int u, int v) { return a[u] < a[v]; });
        for (int i = 0; i < (int)ord.size(); i++)
            rank[ord[i]] = i;
        // Every s-t path crosses each prefix cut exactly once.
        for (int i = 0; i < (int)edges.size(); i++) {
            auto [u, v, w] = edges[i];
            if (a[u] + w + b[v] != a[t])
                continue;
            on_path[i] = true;
            ++diff[rank[u]];
            --diff[rank[v]];
        }
        std::partial_sum(diff.begin(), diff.end(), diff.begin());
        // At vertex v, subtract the edges ending at v from the previous cut.
        std::vector<int> incoming(n);
        for (int i = 0; i < (int)edges.size(); i++)
            if (on_path[i]) {
                auto [u, v, w] = edges[i];
                ++incoming[v];
                mandatory_edge[i] = diff[rank[u]] == 1;
            }
        mandatory[s] = true;
        for (int v : ord)
            if (v != s)
                mandatory[v] = diff[rank[v] - 1] == incoming[v];
        return a[t];
    }
};
} // namespace cp
#endif
