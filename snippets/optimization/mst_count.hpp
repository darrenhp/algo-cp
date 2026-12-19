#ifndef CPG_MST_COUNT
#define CPG_MST_COUNT
#ifndef CPG_MST_LAYERS
#define CPG_MST_LAYERS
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
        x = find(x), y = find(y);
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
namespace cp::detail {
// Contract strictly cheaper edges. Each layer is a multigraph with local vertex ids.
struct LayerEdge {
    int u, v, id;
};
template <class E, class F> bool mst_layers(int n, const std::vector<E> &edges, F visit) {
    auto order = weight_order(edges);
    UnionFind uf(n);
    std::vector<int> local(n, -1), roots;
    std::vector<LayerEdge> layer;
    int components = n;
    auto index = [&](int u) {
        if (local[u] < 0) local[u] = roots.size(), roots.push_back(u);
        return local[u];
    };
    for (int l = 0, r; l < (int)order.size(); l = r) {
        roots.clear();
        layer.clear();
        for (r = l; r < (int)order.size() && edges[order[r]].w == edges[order[l]].w; r++) {
            int i = order[r], u = uf.find(edges[i].u), v = uf.find(edges[i].v);
            if (u != v) layer.push_back({index(u), index(v), i});
        }
        if (!layer.empty()) visit((int)roots.size(), layer);
        for (int u : roots) local[u] = -1;
        for (auto [u, v, id] : layer) components -= uf.unite(roots[u], roots[v]);
        if (components == 1) break;
    }
    return components == 1;
}
} // namespace cp::detail
#endif
#ifndef CPG_MATRIX_TREE
#define CPG_MATRIX_TREE
#ifndef CPG_DETERMINANT
#define CPG_DETERMINANT
#include <utility>
#include <vector>
namespace cp::detail {
using CountMatrix = std::vector<std::vector<long long>>;
// P is prime. Keep all entries normalized before products, including negative Laplacians.
template <int P> long long determinant(CountMatrix a) {
    static_assert(P >= 2);
    int n = a.size();
    for (auto &row : a)
        for (auto &x : row) x = (x % P + P) % P;
    long long ans = 1;
    for (int i = 0; i < n; i++) {
        int k = i;
        while (k < n && !a[k][i]) k++;
        if (k == n) return 0;
        if (i != k) {
            a[i].swap(a[k]);
            ans = P - ans;
        }
        long long x = a[i][i], inv = 1;
        ans = ans * x % P;
        for (int b = P - 2; b; b >>= 1, x = x * x % P) if (b & 1) inv = inv * x % P;
        for (int r = i + 1; r < n; r++) if (a[r][i]) {
            long long f = a[r][i] * inv % P;
            for (int j = i + 1; j < n; j++) a[r][j] = (a[r][j] + P - f * a[i][j] % P) % P;
        }
    }
    return ans;
}
template <int P> long long principal_minor(const CountMatrix &a, const std::vector<int> &keep) {
    CountMatrix b;
    b.reserve(keep.size());
    for (int i : keep) {
        auto &row = b.emplace_back();
        row.reserve(keep.size());
        for (int j : keep) row.push_back(a[i][j]);
    }
    return determinant<P>(std::move(b));
}
} // namespace cp::detail
#endif
#include <cassert>
#include <utility>
#include <vector>
namespace cp {
// Weighted spanning tree and rooted forest sums modulo a prime.
template <int P = 998244353> struct MatrixTree {
    using W = long long;
    int n;
    std::vector<std::vector<W>> a;
    void reset(int vertices) { *this = MatrixTree(vertices); }
    explicit MatrixTree(int n) : n(n), a(n, std::vector<W>(n)) {}
    // Directed arcs point toward the root. Reverse input arcs for outward trees.
    void arc(int u, int v, W w = 1) {
        w = (w % P + P) % P;
        a[u][u] = (a[u][u] + w) % P;
        a[u][v] = (a[u][v] + P - w) % P;
    }
    void add(int u, int v, W w = 1) {
        arc(u, v, w);
        arc(v, u, w);
    }
    W work(int root = 0) const { return n ? forest({root}) : 1; }
    // Each component contains exactly one prescribed root.
    W forest(const std::vector<int> &roots) const {
        std::vector<bool> drop(n);
        for (int v : roots) {
            assert(0 <= v && v < n && !drop[v]);
            drop[v] = true;
        }
        std::vector<int> keep;
        for (int i = 0; i < n; i++) if (!drop[i]) keep.push_back(i);
        return detail::principal_minor<P>(a, keep);
    }
};
} // namespace cp
#endif
namespace cp {
// P must be prime. Parallel edges represent distinct choices.
template <int P = 998244353> struct MSTCount : detail::MSTInput {
    using MSTInput::MSTInput;
    template <class E> static W solve(int n, const std::vector<E> &edges) {
        W ans = 1;
        bool connected = detail::mst_layers(n, edges, [&](int k, const auto &layer) {
            if (layer.size() == 1 || !ans) return;
            UnionFind uf(k);
            for (auto [u, v, id] : layer) uf.unite(u, v);
            std::vector<std::vector<int>> groups(k);
            std::vector<int> index(k), size(k);
            for (int i = 0; i < k; i++) index[i] = size[uf.find(i)]++;
            for (int i = 0; i < (int)layer.size(); i++) groups[uf.find(layer[i].u)].push_back(i);
            for (int r = 0; r < k; r++) if ((int)groups[r].size() >= size[r] && size[r]) {
                MatrixTree<P> t(size[r]);
                for (int i : groups[r]) {
                    auto [u, v, id] = layer[i];
                    t.add(index[u], index[v]);
                }
                ans = ans * t.work() % P;
            }
        });
        return connected ? ans : 0;
    }
    W work() const { return solve(n, edges); }
};
} // namespace cp
#endif
