#ifndef CPG_KRUSKAL_TREE
#define CPG_KRUSKAL_TREE
#include <algorithm>
#include <cassert>
#include <climits>
#include <numeric>
#include <tuple>
#include <vector>
namespace cp {
struct KruskalTree {
    using W = long long;
    int n;
    std::vector<std::tuple<W, int, int>> edges;
    std::vector<W> weight;
    std::vector<int> size;
    std::vector<std::vector<int>> up;
    void reset(int vertices) { *this = KruskalTree(vertices); }
    explicit KruskalTree(int n) : n(n) {}
    void add(int u, int v, W w) { edges.emplace_back(w, u, v); }
    void work() {
        std::sort(edges.begin(), edges.end());
        weight.assign(n, LLONG_MIN);
        size.assign(n, 1);
        std::vector<int> p(n), par(n);
        std::iota(p.begin(), p.end(), 0);
        par = p;
        auto root = [&](int u) {
            while (u != p[u]) {
                p[u] = p[p[u]];
                u = p[u];
            }
            return u;
        };
        for (auto [w, u, v] : edges) {
            u = root(u);
            v = root(v);
            if (u == v) continue;
            int x = p.size();
            weight.push_back(w);
            size.push_back(size[u] + size[v]);
            p[u] = p[v] = par[u] = par[v] = x;
            p.push_back(x);
            par.push_back(x);
        }
        up = {par};
        for (int k = 1; (1LL << k) < (int)p.size(); k++) {
            up.push_back(par);
            for (int i = 0; i < (int)p.size(); i++) up[k][i] = up[k - 1][up[k - 1][i]];
        }
    }
    // Component containing u after all edges of weight <= w have arrived.
    int component(int u, W w) const {
        for (int i = (int)up.size() - 1; i >= 0; --i) if (weight[up[i][u]] <= w) u = up[i][u];
        return u;
    }
};
} // namespace cp
#endif
