#include "seed.hpp"
#include "snippets/dynamic/edge_link_cut.hpp"
#include "snippets/matching/quota_matching.hpp"
#include <numeric>
#include <random>
#include <string>
#include <tuple>
using namespace std;
mt19937 rng(test_seed(15002100));
int pick(int n) {
    return rng() % n;
}
void quota() {
    int n = 1 + pick(4), m = 1 + pick(4), k = pick(11);
    cp::QuotaMatching g(n, m);
    vector<pair<int, int>> bounds;
    for (int i = 0; i < n + m; i++) {
        int lo = pick(2), hi = lo + pick(3);
        bounds.emplace_back(lo, hi);
        if (i < n)
            g.set_left(i, lo, hi);
        else
            g.set_right(i - n, lo, hi);
    }
    vector<tuple<int, int, int>> offers;
    for (int i = 0; i < k; i++) {
        int u = pick(n), v = pick(m), w = pick(13) - 6;
        offers.emplace_back(u, v, w);
        assert(g.add(u, v, w) == i);
    }
    auto score = [&](int mask) {
        vector<int> d(n + m);
        int w = 0;
        for (int i = 0; i < k; i++)
            if (mask >> i & 1) {
                auto [u, v, c] = offers[i];
                d[u]++;
                d[n + v]++;
                w += c;
            }
        for (int i = 0; i < n + m; i++)
            if (d[i] < bounds[i].first || d[i] > bounds[i].second) return INT_MAX;
        return w;
    };
    vector<int> best(k + 2, INT_MAX);
    for (int mask = 0; mask < 1 << k; mask++) {
        int i = __builtin_popcount(mask);
        best[i] = min(best[i], score(mask));
    }
    for (int i = -1; i <= k + 1; i++) {
        int w = i < 0 ? *min_element(best.begin(), best.end()) : best[i];
        auto r = i < 0 ? g.work() : g.work(i);
        assert(bool(r) == (w != INT_MAX));
        if (!r) continue;
        int mask = 0;
        for (int id : r->ids) {
            assert(0 <= id && id < k && !(mask >> id & 1));
            mask |= 1 << id;
        }
        assert((i < 0 || __builtin_popcount(mask) == i) && r->cost == w && score(mask) == w);
    }
}
template <class Ops> void dynamic_edges() {
    constexpr int n = 13;
    cp::EdgeLinkCut<Ops> t(n);
    vector<vector<int>> adj(n, vector<int>(n, -1));
    vector<long long> w;
    vector<pair<int, int>> ends;
    for (int it = 0; it < 5000; it++) {
        int u = pick(n), v = pick(n);
        vector<int> par(n, -1), q{u};
        par[u] = u;
        for (int i = 0; i < (int)q.size(); i++)
            for (int j = 0; j < n; j++)
                if (adj[q[i]][j] != -1 && par[j] < 0) {
                    par[j] = q[i];
                    q.push_back(j);
                }
        assert(t.same(u, v) == (par[v] != -1));
        long long x = pick(21) - 10;
        if (par[v] == -1) {
            int id = t.link(u, v, x);
            assert(id == (int)w.size());
            adj[u][v] = adj[v][u] = id;
            w.push_back(x);
            ends.emplace_back(u, v);
            continue;
        }
        vector<int> ids;
        long long ans = Ops::identity();
        for (int a = v; a != u; a = par[a]) {
            int id = adj[a][par[a]];
            ids.push_back(id);
            ans = Ops::merge(w[id], ans);
        }
        assert(t.prod_path(u, v) == ans && t.dist(v, u) == (int)ids.size());
        assert(t.jump(v, u, ids.size()) == u && t.jump(u, v, ids.size() + 1) == -1);
        assert(t.link(u, v, x) == -1);
        if (ids.empty()) {
            t.apply_path(u, v, x);
            continue;
        }
        int id = ids[pick(ids.size())];
        assert(t.get(id) == w[id]);
        if (it % 4 == 0) {
            assert(t.cut(id) && !t.contains(id) && !t.cut(id));
            auto [a, b] = ends[id];
            adj[a][b] = adj[b][a] = -1;
        } else if (it % 4 == 1)
            t.set(id, w[id] = x);
        else {
            t.apply_path(v, u, x);
            for (int i : ids) w[i] = Ops::apply(x, w[i], 1);
        }
    }
    t.reset(n);
    assert(!t.contains(0) && t.link(1, 2, 1) == 0);
}
struct Concat {
    using S = string;
    static S identity() { return {}; }
    static S merge(const S &a, const S &b) { return a + b; }
};
int main() {
    cp::EdgeLinkCut<Concat> paths(4);
    int first = paths.link(1, 0, "a");
    paths.link(1, 2, "b");
    paths.link(3, 2, "c");
    assert(paths.prod_path(0, 3) == "abc" && paths.prod_path(3, 0) == "cba");
    assert(paths.jump(3, 0, 1) == 2 && paths.jump(0, 3, 1) == 1);
    assert(paths.cut(first));
    int fresh = paths.link(0, 3, "d");
    assert(fresh != first && !paths.cut(first) && paths.prod_path(0, 1) == "dcb");
    for (int i = 0; i < 350; i++) quota();
    dynamic_edges<cp::RangeAddSum>();
    dynamic_edges<cp::RangeAssignSum>();
    dynamic_edges<cp::RangeAddMax>();
    cp::EdgeLinkCut<cp::RangeAffineSum<11>> t(3);
    int id = t.link(0, 1, -3);
    t.link(1, 2, 4);
    t.apply_path(2, 0, {3, -1});
    assert(t.prod_path(0, 2) == 1 && t.get(id) == 1);
    cp::QuotaMatching g(1, 1);
    g.add(0, 0, LLONG_MIN);
    assert(g.work()->cost == LLONG_MIN);
}
