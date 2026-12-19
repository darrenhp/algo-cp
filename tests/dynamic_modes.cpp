#include "seed.hpp"
#include "snippets/core/graph.hpp"
#include "snippets/dynamic/expiry_connectivity.hpp"
#include "snippets/dynamic/incremental_mst.hpp"
#include "snippets/dynamic/offline_connectivity.hpp"
#include "snippets/tree/lazy_hld.hpp"
#include "snippets/tree/tree_mo_updates.hpp"
#include <algorithm>
#include <random>
#include <string>
using namespace cp;
using namespace std;
mt19937 rng(test_seed(3554074));
int pick(int n) {
    return rng() % n;
}
struct Text {
    using S = string;
    using F = char;
    static S identity() { return {}; }
    static S merge(const S &a, const S &b) { return a + b; }
    static S apply(F c, const S &, int len) { return string(len, c); }
    static F compose(F newer, F) { return newer; }
};
void paths(int n) {
    Graph g(n);
    for (int u = 1; u < n; u++) g.add(u, pick(u));
    vector<string> a(n, "0");
    auto h = g.tree<LazyHLD<Text>>(a);
    auto l = g.tree<PathLinkCut<Text>>(a);
    for (int i = 0; i < 90; i++) {
        int u = pick(n), v = pick(n);
        char c = 'a' + pick(10);
        if (i % 3 == 0)
            l.set(u, string(1, c)), h.set(u, string(1, c));
        else
            l.apply_path(u, v, c), h.apply_path(u, v, c);
        u = pick(n);
        v = pick(n);
        assert(as_const(l).get(u) == h.get(u));
        assert(l.prod_path(u, v) == h.prod_path(u, v));
        assert(l.prod_path(v, u) == h.prod_path(v, u));
    }
    l.work(a);
    assert(l.prod_path(0, n - 1) == string(h.dist(0, n - 1) + 1, '0'));
    auto t = g.tree<TreeMoUpdates<>>(pick(n));
    vector<int> initial(n), values(n);
    vector<vector<int>> expected[2];
    for (int i = 0; i < 100; i++) {
        int u = pick(n), v = pick(n);
        if (pick(2))
            t.set(u, values[u] = pick(100));
        else {
            int id = t.query(u, v);
            for (int e : {0, 1}) {
                assert(id == (int)expected[e].size());
                vector<int> state(n, -1);
                for (int k = 0; k <= t.dist(u, v); k++) {
                    int x = t.jump(u, v, k);
                    if (!e || x != t.lca(u, v)) state[x] = values[x];
                }
                expected[e].push_back(state);
            }
        }
    }
    for (int e : {0, 1, 0}) {
        vector<int> active(n, -1), seen(expected[e].size());
        t.run(
            initial,
            [&](int u, int c) {
                assert(active[u] == -1);
                active[u] = c;
            },
            [&](int u, int c) {
                assert(active[u] == c);
                active[u] = -1;
            },
            [&](int i) {
                assert(active == expected[e].at(i));
                seen[i]++;
            },
            e);
        assert(count(active.begin(), active.end(), -1) == n);
        for (int k : seen) assert(k == 1);
    }
    t.clear_queries();
    assert(t.query(0, 0) == 0);
}
void forests(int n) {
    IncrementalMST f(n);
    Graph g(n);
    int q = 30;
    ExpiryConnectivity a(n, q);
    OfflineConnectivity b(n, q);
    for (int i = 0; i < 60; i++) {
        int u = pick(n), v = pick(n), w = pick(13) - 6;
        int id = f.add(u, v, w);
        assert(id == g.add(u, v, w));
        auto [sum, ids] = g.mst();
        sort(ids.begin(), ids.end());
        assert(f.cost() == sum && f.ids() == ids && f.components() == n - (int)ids.size());
        assert(f.connected() == (ids.size() + 1 == n));
        auto tree = g.subgraph(ids);
        auto p = tree.bfs(u);
        assert(f.same(u, v) == p.reachable(v));
        int j = -1;
        for (int k : p.edge_path(v)) {
            int x = ids[k];
            if (j < 0 || make_pair(g.edges[x].w, x) > make_pair(g.edges[j].w, j)) j = x;
        }
        assert(f.max_edge(u, v) == j);
        int l = pick(q + 1), r = pick(q + 1);
        if (l > r) swap(l, r);
        a.add(l, r, u, v);
        b.add(l, r, u, v);
    }
    vector<RollbackDSU> states;
    b.work([&](int, const auto &d) { states.push_back(d); });
    for (int k = 0; k < 2; k++)
        a.work([&](int i, const auto &d) {
            assert(d.components == states[i].components);
            for (int u = 0; u < n; u++)
                for (int v = 0; v < n; v++) assert(d.same(u, v) == states[i].same(u, v));
        });
}
int main() {
    for (int i = 0; i < 120; i++) {
        forests(1 + pick(10));
        paths(1 + pick(16));
    }
    IncrementalMST f(2);
    f.add(0, 1, LLONG_MAX);
    f.add(1, 0, LLONG_MIN);
    assert(f.cost() == LLONG_MIN && f.contains(1) && !f.contains(0));
}
