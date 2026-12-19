#ifndef CPG_NEAREST
#define CPG_NEAREST
#ifndef CPG_TREE_INPUT
#define CPG_TREE_INPUT
#include <iostream>
namespace cp::detail {
template <class Tree> void read_tree(Tree &t, int n, std::istream &in, int base) {
    for (int i = 1; i < n; ++i) {
        int u, v;
        if (!(in >> u >> v)) return;
        t.add(u - base, v - base);
    }
}
} // namespace cp::detail
#endif
#include <algorithm>
#include <cassert>
#include <climits>
#include <set>
#include <utility>
#include <vector>
namespace cp {
// Centroid tree with toggles. Nonnegative edge lengths.
struct NearestMarked {
    using W = long long;
    using Row = std::vector<std::pair<int, W>>;
    int n;
    std::vector<Row> g, path;
    std::vector<int> par, sz;
    std::vector<bool> blocked, on;
    std::vector<std::multiset<W>> bag;
    explicit NearestMarked(int n) : n(n), g(n), path(n), par(n), sz(n), blocked(n), on(n), bag(n) {}
    void reset(int vertices) { *this = NearestMarked(vertices); }
    void read_tree(std::istream &in = std::cin, int base = 1) {
        detail::read_tree(*this, n, in, base);
    }
    void add(int u, int v, W w = 1) {
        assert(w >= 0);
        g[u].emplace_back(v, w);
        g[v].emplace_back(u, w);
    }
    // Rebuild from scratch. All vertices start inactive.
    void work(int r = 0) {
        assert(0 <= r && r < n);
        blocked.assign(n, false);
        on.assign(n, false);
        for (auto &row : path) row.clear();
        for (auto &b : bag) b.clear();
        decompose(r);
    }

  private:
    void decompose(int r) {
        std::vector<int> a{r};
        par[r] = -1;
        for (int i = 0; i < (int)a.size(); ++i) {
            int u = a[i];
            sz[u] = 1;
            for (auto [v, w] : g[u]) if (!blocked[v] && v != par[u]) {
                par[v] = u;
                a.push_back(v);
            }
        }
        int c = r;
        for (int i = (int)a.size() - 1; i >= 0; --i) {
            int u = a[i];
            if (2 * sz[u] > (int)a.size()) {
                c = u;
                break;
            }
            sz[par[u]] += sz[u];
        }
        a = {c};
        par[c] = -1;
        path[c].emplace_back(c, 0);
        for (int i = 0; i < (int)a.size(); ++i) {
            int u = a[i];
            for (auto [v, w] : g[u]) if (!blocked[v] && v != par[u]) {
                par[v] = u;
                a.push_back(v);
                path[v].emplace_back(c, path[u].back().second + w);
            }
        }
        blocked[c] = true;
        for (auto [v, w] : g[c]) if (!blocked[v]) decompose(v);
    }

  public:
    void set(int u, bool active) {
        if (on[u] == active) return;
        on[u] = active;
        for (auto [c, d] : path[u]) {
            if (active)
                bag[c].insert(d);
            else
                bag[c].erase(bag[c].find(d));
        }
    }
    W query(int u) const {
        W res = LLONG_MAX;
        for (auto [c, d] : path[u]) if (!bag[c].empty()) {
            W best = *bag[c].begin();
            if (d < res - best) res = d + best;
        }
        return res == LLONG_MAX ? -1 : res;
    }
};
} // namespace cp
#endif
