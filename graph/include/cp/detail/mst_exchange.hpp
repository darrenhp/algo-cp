#ifndef CPG_MST_EXCHANGE
#define CPG_MST_EXCHANGE
#include "kruskal.hpp"
#include <climits>
#include <optional>
namespace cp::detail {
inline long long mst_cost(__int128 w) {
    assert(LLONG_MIN <= w && w <= LLONG_MAX);
    return (long long)w;
}
// Maximum and strictly second maximum on a tree path, stored as input edge ids.
template <class E> struct MSTExchange {
    struct Top {
        int a = -1, b = -1;
    };
    const std::vector<E> &edges;
    std::vector<int> order, ids, depth, parent_edge;
    std::vector<bool> used;
    std::vector<std::vector<int>> up;
    std::vector<std::vector<Top>> mx;
    long long cost = 0;
    Top merge(Top x, Top y) const {
        for (int i : {y.a, y.b}) if (i >= 0) {
            if (x.a < 0 || edges[i].w > edges[x.a].w) {
                x.b = x.a;
                x.a = i;
            } else if (edges[i].w < edges[x.a].w && (x.b < 0 || edges[i].w > edges[x.b].w))
                x.b = i;
        }
        return x;
    }
    MSTExchange(int n, const std::vector<E> &es)
        : edges(es), order(weight_order(es)), ids(kruskal(n, es, order)) {
        if ((int)ids.size() != n - 1) return;
        depth.resize(n);
        parent_edge.assign(n, -1);
        used.resize(es.size());
        std::vector<std::vector<std::pair<int, int>>> adj(n);
        __int128 sum = 0;
        for (int i : ids) {
            auto [u, v, w] = es[i];
            adj[u].emplace_back(v, i);
            adj[v].emplace_back(u, i);
            sum += w;
            used[i] = true;
        }
        cost = mst_cost(sum);
        int h = 1;
        while ((1LL << h) < n) ++h;
        up.assign(h, std::vector<int>(n));
        mx.assign(h, std::vector<Top>(n));
        std::vector<int> q{0};
        for (int i = 0; i < n; i++) {
            int u = q[i];
            for (auto [v, id] : adj[u]) if (id != parent_edge[u]) {
                depth[v] = depth[u] + 1;
                parent_edge[v] = mx[0][v].a = id;
                up[0][v] = u;
                q.push_back(v);
            }
        }
        for (int j = 1; j < h; j++)
            for (int v = 0; v < n; v++) {
                int p = up[j - 1][v];
                up[j][v] = up[j - 1][p];
                mx[j][v] = merge(mx[j - 1][v], mx[j - 1][p]);
            }
    }
    Top path(int u, int v) const {
        Top ans;
        int h = up.size();
        if (depth[u] < depth[v]) std::swap(u, v);
        auto lift = [&](int &x, int j) {
            ans = merge(ans, mx[j][x]);
            x = up[j][x];
        };
        for (int j = h - 1; j >= 0; j--) if (depth[u] - depth[v] >= (1 << j)) lift(u, j);
        if (u == v) return ans;
        for (int j = h - 1; j >= 0; j--) if (up[j][u] != up[j][v]) {
            lift(u, j);
            lift(v, j);
        }
        lift(u, 0);
        lift(v, 0);
        return ans;
    }
    __int128 exchange(int take, int drop) const {
        return (__int128)cost + edges[take].w - edges[drop].w;
    }
};
} // namespace cp::detail
#endif
