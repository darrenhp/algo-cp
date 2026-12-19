#ifndef CPG_PERSISTENT_DSU
#define CPG_PERSISTENT_DSU
#include <algorithm>
#include <cassert>
#include <climits>
#include <utility>
#include <vector>
namespace cp {
// Only the latest version can be modified. Each unite creates one new version.
struct PersistentDSU {
    int time = 0;
    std::vector<int> par, when;
    std::vector<std::vector<std::pair<int, int>>> history;
    void reset(int vertices) { *this = PersistentDSU(vertices); }
    explicit PersistentDSU(int n) : par(n, -1), when(n, INT_MAX), history(n, {{0, 1}}) {}
    int root(int u, int t) const {
        assert(t >= 0 && t <= time);
        while (when[u] <= t) u = par[u];
        return u;
    }
    bool same(int u, int v, int t) const { return root(u, t) == root(v, t); }
    int size(int u, int t) const {
        const auto &a = history[root(u, t)];
        return (std::upper_bound(a.begin(), a.end(), std::make_pair(t, INT_MAX)) - 1)->second;
    }
    int unite(int u, int v) {
        u = root(u, time);
        v = root(v, time);
        ++time;
        if (u == v) return time;
        if (par[u] > par[v]) std::swap(u, v);
        par[u] += par[v];
        par[v] = u;
        when[v] = time;
        history[u].emplace_back(time, -par[u]);
        return time;
    }
};
} // namespace cp
#endif
