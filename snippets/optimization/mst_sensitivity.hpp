#ifndef CPG_MST_SENSITIVITY
#define CPG_MST_SENSITIVITY
#ifndef CPG_MST_EXCHANGE
#define CPG_MST_EXCHANGE
#ifndef CPG_KRUSKAL
#define CPG_KRUSKAL
#ifndef CPG_EI_STRUCTURE_UNION_FIND_UNION_FIND_HPP
#define CPG_EI_STRUCTURE_UNION_FIND_UNION_FIND_HPP
// Adapted from ei1333/library/structure/union-find/union-find.hpp (Unlicense)
#include <algorithm>
#include <cstddef>
#include <utility>
#include <vector>
namespace cp {
struct UnionFind {
    std::vector<int> data;

    UnionFind() = default;

    explicit UnionFind(std::size_t sz) : data(sz, -1) {}

    bool unite(int x, int y) {
        x = find(x);
        y = find(y);
        if (x == y) return false;
        if (data[x] > data[y]) std::swap(x, y);
        data[x] += data[y];
        data[y] = x;
        return true;
    }

    int find(int k) {
        if (data[k] < 0) return (k);
        return data[k] = find(data[k]);
    }

    int size(int k) { return -data[find(k)]; }

    bool same(int x, int y) { return find(x) == find(y); }

    std::vector<std::vector<int>> groups() {
        int n = (int)data.size();
        std::vector<std::vector<int>> ret(n);
        for (int i = 0; i < n; i++) {
            ret[find(i)].emplace_back(i);
        }
        ret.erase(std::remove_if(ret.begin(), ret.end(),
                                 [&](const std::vector<int> &v) { return v.empty(); }),
                  ret.end());
        return ret;
    }
};
} // namespace cp
#endif
#include <cassert>
#include <iostream>
#include <numeric>
namespace cp::detail {
template <class E> std::vector<int> weight_order(const std::vector<E> &edges) {
    std::vector<int> ids(edges.size());
    std::iota(ids.begin(), ids.end(), 0);
    std::sort(ids.begin(), ids.end(), [&](int i, int j) {
        return edges[i].w != edges[j].w ? edges[i].w < edges[j].w : i < j;
    });
    return ids;
}
template <class E>
std::vector<int> kruskal(int n, const std::vector<E> &edges, const std::vector<int> &order) {
    UnionFind uf(n);
    std::vector<int> ids;
    for (int i : order) if (uf.unite(edges[i].u, edges[i].v)) ids.push_back(i);
    return ids;
}
struct MSTInput {
    using W = long long;
    struct Edge {
        int u, v;
        W w;
    };
    int n;
    std::vector<Edge> edges;
    explicit MSTInput(int n) : n(n) { assert(n > 0); }
    void reset(int vertices) {
        assert(vertices > 0);
        n = vertices;
        edges.clear();
    }
    void read_edges(int m, int base = 1, std::istream &in = std::cin) {
        for (int i = 0; i < m; i++) {
            int u, v;
            W w;
            if (!(in >> u >> v >> w)) return;
            add(u - base, v - base, w);
        }
    }
    int add(int u, int v, W w = 1) {
        assert(0 <= u && u < n && 0 <= v && v < n);
        edges.push_back({u, v, w});
        return (int)edges.size() - 1;
    }
};
} // namespace cp::detail
#endif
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
namespace cp {
struct MSTSensitivity : detail::MSTInput {
    using MSTInput::MSTInput;
    struct Result {
        W cost;
        std::vector<int> ids;
        std::vector<std::optional<W>> force, ban;
        // For each input edge, the edge to swap with it, or -1 if impossible.
        std::vector<int> partner;
    };
    template <class E> static std::optional<Result> solve(int n, const std::vector<E> &edges) {
        detail::MSTExchange t(n, edges);
        if (t.up.empty()) return std::nullopt;
        Result ans{t.cost, std::move(t.ids), {}, {}, {}};
        ans.force.resize(edges.size());
        ans.ban.resize(edges.size());
        ans.partner.assign(edges.size(), -1);
        for (int i : ans.ids) ans.force[i] = t.cost;
        // Process non-tree edges cheapest first. Contract each tree edge as soon
        // as its cheapest replacement is found, even across subsequent paths.
        std::vector<int> skip(n);
        std::iota(skip.begin(), skip.end(), 0);
        auto find = [&](int u) {
            while (skip[u] != u) u = skip[u] = skip[skip[u]];
            return u;
        };
        for (int i : t.order) if (!t.used[i]) {
            ans.ban[i] = t.cost;
            auto [u, v, w] = edges[i];
            if (u == v) continue;
            int drop = t.path(u, v).a;
            ans.force[i] = detail::mst_cost(t.exchange(i, drop));
            ans.partner[i] = drop;
            u = find(u);
            v = find(v);
            while (u != v) {
                if (t.depth[u] < t.depth[v]) std::swap(u, v);
                int j = t.parent_edge[u];
                ans.ban[j] = detail::mst_cost(t.exchange(i, j));
                ans.partner[j] = i;
                u = skip[u] = find(t.up[0][u]);
            }
        }
        return ans;
    }
    auto work() const { return solve(n, edges); }
};
} // namespace cp
#endif
