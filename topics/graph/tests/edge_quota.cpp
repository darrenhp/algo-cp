#include "snippets/matching/kuhn_munkres.hpp"
#include "snippets/matching/weighted_bipartite_matching.hpp"
#include <bit>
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
void weighted(int n, int m, const vector<tuple<int, int, long long>> &edges) {
    cp::KM km(n, m);
    cp::WeightedBipartiteMatching g(n, m);
    for (int id = 0; id < int(edges.size()); ++id) {
        auto [u, v, w] = edges[id];
        assert(km.add(u, v, w) == id && g.add(u, v, w) == id);
    }
    vector<long long> best(1);
    for (int s = 1; s < (1 << edges.size()); ++s) {
        int a = 0, b = 0;
        __int128 sum = 0;
        bool ok = true;
        for (int i = 0; i < int(edges.size()); ++i) if (s >> i & 1) {
            auto [u, v, w] = edges[i];
            if ((a >> u & 1) || (b >> v & 1)) ok = false;
            a |= 1 << u;
            b |= 1 << v;
            sum += w;
        }
        if (!ok) continue;
        int k = popcount(unsigned(s));
        if (int(best.size()) <= k) best.resize(k + 1, LLONG_MIN);
        best[k] = max(best[k], (long long)sum);
    }
    auto check = [&](const auto &r) {
        vector<int> l(n, -1), right(m, -1);
        __int128 sum = 0;
        for (int id : r.ids) {
            auto [u, v, w] = edges.at(id);
            assert(l[u] == -1 && right[v] == -1);
            l[u] = v;
            right[v] = u;
            sum += w;
        }
        assert(l == r.match_l && right == r.match_r);
        assert(sum == r.weight && best.at(r.size()) == r.weight);
    };
    auto x = g.work(), y = g.max_cardinality();
    check(x);
    check(y);
    assert(x.weight == *max_element(best.begin(), best.end()));
    assert(y.size() == int(best.size()) - 1 && g.weights() == best);
    for (int k = 0; k <= min(n, m) + 1; ++k) {
        auto r = g.work(k);
        assert(bool(r) == (k < int(best.size())));
        if (r) {
            check(*r);
            assert(r->size() == k);
        }
    }
    auto verify = [&](const cp::KM::Result &r) {
        check(r);
        assert(int(r.lx.size()) == n && int(r.ly.size()) == m);
        __int128 dual = 0;
        for (auto val : r.lx) dual += val;
        for (auto val : r.ly) dual += val;
        assert(dual == r.weight + r.bonus * r.size());
        for (auto [u, v, w] : edges) assert(r.lx[u] + r.ly[v] >= w + r.bonus);
        for (int id : r.ids) {
            auto [u, v, w] = edges[id];
            assert(r.lx[u] + r.ly[v] == w + r.bonus);
        }
    };
    auto free = km.max_weight(), full = km.max_cardinality();
    verify(free);
    verify(full);
    assert(free.weight == x.weight && free.bonus == 0);
    for (int id : free.ids) assert(get<2>(edges[id]) > 0);
    assert(full.size() == y.size() && full.weight == y.weight);
    auto z = km.perfect();
    assert(bool(z) == (y.size() == min(n, m)));
    assert(bool(km.work()) == bool(z));
    if (z) {
        verify(*z);
        assert(z->size() == min(n, m) && z->bonus == 0);
        assert(km.work()->weight == z->weight);
    }
    km.reset(1);
    g.reset(1, 1);
    assert(!km.work() && g.weights() == vector<long long>{0});
    km.add(0, 0, -1);
    g.add(0, 0, -1);
    assert(km.work()->weight == -1 && g.work().weight == 0);
}
int main(int argc, char **argv) {
    if (argc == 2 && string(argv[1]) == "--exhaustive") {
        // For each pair choose absent, -1 or +2.
        for (int mask = 0; mask < 19683; ++mask) {
            vector<tuple<int, int, long long>> e;
            int t = mask;
            for (int i = 0; i < 9; ++i) {
                if (t % 3) e.emplace_back(i / 3, i % 3, t % 3 == 1 ? -1 : 2);
                t /= 3;
            }
            weighted(3, 3, e);
        }
        return 0;
    }
    cp::KM dense(2);
    assert(dense.max_weight().size() == 0 && !dense.perfect());
    dense.add(0, 0, 10);
    dense.add(0, 0, 10);
    dense.add(1, 1, -5);
    assert(dense.max_weight().ids == vector<int>{0});
    assert(dense.perfect()->weight == 5 && dense.max_cardinality().weight == 5);
    dense.add(1, 1, 0);
    assert(dense.max_cardinality().size() == 2 && dense.max_weight().size() == 1);
    dense.reset(3);
    dense.add(0, 0, LLONG_MAX);
    dense.add(1, 1, LLONG_MAX);
    assert(!dense.perfect());
    for (bool cardinality : {true, false}) {
        bool threw = false;
        try {
            if (cardinality) dense.max_cardinality();
            else dense.max_weight();
        } catch (const overflow_error &) {
            threw = true;
        }
        assert(threw);
    }
    cp::WeightedBipartiteMatching huge(3, 3);
    huge.add(0, 0, LLONG_MAX);
    huge.add(1, 1, LLONG_MAX);
    assert(!huge.work(3));
    bool overflow = false;
    try {
        huge.work(2);
    } catch (const overflow_error &) {
        overflow = true;
    }
    assert(overflow);
    weighted(0, 4, {});
    weighted(3, 2, {{0, 0, 4}, {1, 0, -1}, {2, 0, 0}});
    weighted(1, 1, {{0, 0, LLONG_MIN}});
    weighted(2, 2, {{0, 0, LLONG_MAX}, {0, 1, LLONG_MIN}, {1, 0, 0}});
    weighted(2, 2, {{0, 0, 10}, {0, 1, 1}, {1, 0, 2}, {1, 1, -5}});
    weighted(2, 2, {{0, 0, LLONG_MAX}, {1, 1, LLONG_MIN}});
    weighted(2, 2, {{0, 0, 9}, {0, 1, 2}, {1, 0, 1}});
    for (int it = 0; it < 500; ++it) {
        int n = pick(6), m = pick(6);
        vector<tuple<int, int, long long>> e;
        if (n && m) {
            int k = pick(12);
            for (int i = 0; i < k; ++i) e.emplace_back(pick(n), pick(m), pick(17) - 8);
        }
        weighted(n, m, e);
    }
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
