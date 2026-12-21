#include "seed.hpp"
#include "snippets/core/graph.hpp"
#include "snippets/paths/k_shortest_path.hpp"
#include "snippets/paths/k_shortest_walk.hpp"
#include "snippets/paths/replacement_paths.hpp"
#include <random>
using namespace std;
using W = long long;
mt19937 gen(test_seed(17002100));
int pick(int n) {
    return gen() % n;
}
struct E {
    int u, v;
    W w;
    bool both;
};
struct Instance {
    int n, s, t;
    vector<E> a;
    vector<vector<pair<int, int>>> adj;
    Instance(int n) : n(n), s(pick(n)), t(pick(n)), adj(n) {}
    void add(int u, int v, W w, bool both) {
        int id = a.size();
        a.push_back({u, v, w, both});
        adj[u].push_back({v, id});
        if (both && v != u) adj[v].push_back({u, id});
    }
    template <class R> void check(const R &r, int i, bool simple, int skip = -1) {
        auto p = r.path(i), ids = r.edge_path(i);
        assert(p.size() == ids.size() + 1 && p.front() == s && p.back() == t);
        if (simple) assert(set<int>(p.begin(), p.end()).size() == p.size());
        W cost = 0;
        for (int j = 0; j < (int)ids.size(); j++) {
            assert(ids[j] != skip);
            auto [u, v, w, both] = a.at(ids[j]);
            assert((p[j] == u && p[j + 1] == v) || (both && p[j] == v && p[j + 1] == u));
            cost += w;
        }
        assert(cost == r[i]);
    }
    void simple() {
        cp::KShortestPath g(n);
        for (auto [u, v, w, b] : a)
            if (b)
                g.add(u, v, w);
            else
                g.arc(u, v, w);
        vector<W> costs;
        auto dfs = [&](auto &&self, int u, int mask, W d) -> void {
            if (u == t) {
                costs.push_back(d);
                return;
            }
            for (auto [v, id] : adj[u])
                if (!(mask >> v & 1)) self(self, v, mask | (1 << v), d + a[id].w);
        };
        dfs(dfs, s, 1 << s, 0);
        sort(costs.begin(), costs.end());
        int k = pick(13);
        if ((int)costs.size() > k) costs.resize(k);
        auto r = g.index(s, t, k);
        assert(r.dist == costs && g.work(s, t, k) == costs);
        g.reset(0);
        set<vector<int>> seen;
        for (int i = 0; i < (int)costs.size(); i++) {
            check(r, i, true);
            assert(seen.insert(r.edge_path(i)).second);
        }
    }
    void walks() {
        cp::KShortestWalk g(n);
        for (auto [u, v, w, b] : a) g.arc(u, v, w);
        int k = pick(15);
        vector<W> costs;
        vector<int> cnt(n);
        cp::detail::MinHeap<W> q;
        q.emplace(0, s);
        while (!q.empty() && (int)costs.size() < k) {
            auto [d, u] = q.top();
            q.pop();
            if (cnt[u]++ >= k) continue;
            if (u == t) costs.push_back(d);
            for (auto [v, id] : adj[u]) q.emplace(d + a[id].w, v);
        }
        auto r = g.index(s, t, k);
        assert(r.dist == costs && g.work(s, t, k) == costs);
        g.reset(0);
        set<vector<int>> seen;
        for (int i = 0; i < (int)costs.size(); i++) {
            check(r, i, false);
            assert(seen.insert(r.edge_path(i)).second);
        }
    }
    void replacements() {
        cp::Graph g(n);
        for (auto [u, v, w, b] : a) g.add(u, v, w);
        auto r = g.undirected<cp::ReplacementPaths>().work(s, t);
        for (int skip = -1; skip < (int)a.size(); skip++) {
            vector<W> d(n, LLONG_MAX);
            d[s] = 0;
            for (int j = 1; j < n; j++)
                for (int u = 0; u < n; u++)
                    if (d[u] != LLONG_MAX)
                        for (auto [v, id] : adj[u])
                            if (id != skip) d[v] = min(d[v], d[u] + a[id].w);
            if (skip == -1) {
                assert(r.original == d[t]);
                continue;
            }
            assert(r[skip] == d[t]);
            if (r.reachable(skip))
                check(r, skip, true, skip);
            else
                assert(r.path(skip).empty() && r.edge_path(skip).empty());
        }
    }
};
int main() {
    for (int it = 0; it < 2400; it++) {
        int n = 1 + pick(8);
        Instance und(n), mix(n), dir(n);
        for (int j = pick(18); j; j--) {
            int u = pick(n), v = pick(n), w = pick(5);
            und.add(u, v, w, true);
            mix.add(u, v, w, pick(2));
            dir.add(u, v, w, false);
        }
        und.replacements();
        mix.simple();
        dir.walks();
    }
    cp::AdjGraph<int> old(3);
    old.add(1, 0, 2);
    old.add(2, 1, 3);
    auto a = cp::k_shortest_path(old, 0, 2, INT_MAX);
    assert(a.size() == 1 && a.front().first == 5);
    cp::ReplacementPaths g(3);
    g.add(0, 2, 1);
    g.add(0, 1, LLONG_MAX - 5);
    g.add(1, 2, 4);
    assert(g.work(0, 2)[0] == LLONG_MAX - 1);
    cp::KShortestWalk w(1);
    w.arc(0, 0, 0);
    auto trace = w.index(0, 0, 100000);
    assert(trace.dist.size() == 100000 && trace.edge_path(99999).size() == 99999);
    g.reset(200000);
    for (int i = 1; i < 200000; i++) g.add(i - 1, i, 0);
    g.add(0, 199999, 2);
    auto r = g.work(0, 199999);
    assert(r[0] == 2 && r[199999] == 0 && r.edge_path(199999).size() == 199999);
}
