#include "seed.hpp"
#include "snippets/dynamic/link_cut.hpp"
#include "snippets/flow/vertex_cut.hpp"
#include "snippets/flow/weighted_bipartite_cover.hpp"
#include "snippets/tree/lazy_hld.hpp"
#include <numeric>
#include <random>
using namespace std;
using W = long long;
mt19937 gen(test_seed(239));
int rnd(int n) {
    return gen() % n;
}

void cuts() {
    int n = 2 + rnd(7);
    cp::VertexCut g(n);
    vector<W> a(n);
    vector<pair<int, int>> es;
    for (int u = 0; u < n; u++) g.set(u, a[u] = rnd(6));
    for (int i = rnd(25); i; i--) {
        int u = rnd(n), v = rnd(n);
        es.emplace_back(u, v);
        if (rnd(2))
            g.arc(u, v);
        else {
            g.add(u, v);
            es.emplace_back(v, u);
        }
    }
    auto separates = [&](int mask) {
        int seen = 1;
        for (int i = 0; i < n; i++)
            for (auto [u, v] : es)
                if ((seen >> u & 1) && !(mask >> v & 1)) seen |= 1 << v;
        return !(seen >> (n - 1));
    };
    W best = LLONG_MAX;
    for (int mask = 0; mask < (1 << (n - 1)); mask += 2)
        if (separates(mask)) {
            W w = 0;
            for (int i = 1; i < n - 1; i++)
                if (mask >> i & 1) w += a[i];
            best = min(best, w);
        }
    auto r = g.work(0, n - 1);
    assert(bool(r) == (best != LLONG_MAX));
    if (!r) return;
    int mask = 0;
    W w = 0;
    for (int i : r->vertices) {
        assert(0 < i && i < n - 1 && !(mask >> i & 1));
        mask |= 1 << i;
        w += a[i];
    }
    assert(separates(mask) && w == best && r->cost == best);
}
void covers() {
    int n = rnd(6), m = rnd(6);
    cp::WeightedBipartiteCover g(n, m);
    vector<W> a(n), b(m);
    for (auto &x : a) x = rnd(7);
    for (auto &x : b) x = rnd(7);
    vector<int> edges;
    if (n && m)
        for (int i = rnd(20); i; i--) {
            int u = rnd(n), v = rnd(m);
            g.add(u, v);
            edges.push_back((1 << u) | (1 << (n + v)));
        }
    auto valid = [&](int mask) {
        for (int e : edges)
            if (!(mask & e)) return false;
        return true;
    };
    auto cost = [&](int mask) {
        W w = 0;
        for (int u = 0; u < n + m; u++)
            if (mask >> u & 1) w += u < n ? a[u] : b[u - n];
        return w;
    };
    auto bits = [&](auto &s) {
        int mask = 0;
        for (int u : s.first) {
            assert(0 <= u && u < n && !(mask >> u & 1));
            mask |= 1 << u;
        }
        for (int v : s.second) {
            assert(0 <= v && v < m && !(mask >> (n + v) & 1));
            mask |= 1 << (n + v);
        }
        return mask;
    };
    int all = (1 << (n + m)) - 1;
    W best = cost(all);
    for (int i = 0; i <= all; i++)
        if (valid(i)) best = min(best, cost(i));
    auto r = g.work(a, b);
    int c = bits(r.cover), d = bits(r.independent);
    assert(valid(c) && (c ^ d) == all && cost(c) == best && best == r.cost &&
           cost(d) == r.independent_weight);
}
template <class Ops> void paths() {
    constexpr int n = 31;
    constexpr bool affine = is_same_v<Ops, cp::RangeAffineSum<97>>;
    constexpr bool assign = is_same_v<Ops, cp::RangeAssignSum> ||
                            is_same_v<Ops, cp::RangeAssignMin> ||
                            is_same_v<Ops, cp::RangeAssignMax>;
    cp::LazyHLD<Ops> h(n);
    cp::PathLinkCut<Ops> t(n);
    for (int i = 1; i < n; i++) {
        h.add(i - 1, i);
        t.link(i - 1, i);
    }
    h.work();
    vector<W> a(n);
    auto norm = [](W x) { return affine ? (x % 97 + 97) % 97 : x; };
    for (int i = 0; i < 2000; i++) {
        int u = rnd(n), v = rnd(n), l = min(u, v), r = max(u, v);
        W x = rnd(401) - 200;
        if (i == 1000) {
            for (auto &z : a) z = rnd(401) - 200;
            h.work(a);
            t.work(a);
            for (auto &z : a) z = norm(z);
        } else if (i % 6 == 1) {
            h.set(u, x);
            t.set(u, x);
            a[u] = norm(x);
        } else if (i % 6 == 2) {
            h.add_value(u, x);
            t.add_value(u, x);
            a[u] = norm(a[u] + x);
        } else if (i % 6 >= 3) {
            W k = affine ? rnd(9) - 4 : !assign;
            if (i % 7 == 0) x = 0;
            if constexpr (affine) {
                h.apply_path(u, v, {k, x});
                t.apply_path(u, v, {k, x});
            } else {
                h.apply_path(u, v, x);
                t.apply_path(u, v, x);
            }
            for (int j = l; j <= r; j++) a[j] = norm(a[j] * k + x);
        }
        W want = norm(accumulate(a.begin() + l, a.begin() + r + 1, 0LL));
        if constexpr (is_same_v<Ops, cp::RangeAddMax> || is_same_v<Ops, cp::RangeAssignMax>)
            want = *max_element(a.begin() + l, a.begin() + r + 1);
        if constexpr (is_same_v<Ops, cp::RangeAddMin> || is_same_v<Ops, cp::RangeAssignMin>)
            want = *min_element(a.begin() + l, a.begin() + r + 1);
        assert(h.prod_path(u, v) == want && t.prod_path(v, u) == want);
    }
}
int main() {
    for (int i = 0; i < 800; i++) {
        cuts();
        covers();
    }
    cp::VertexCut g(3);
    g.add(0, 1);
    g.add(1, 2);
    assert(g.work(0, 2, {0, LLONG_MAX, 0})->cost == LLONG_MAX);
    cp::MaxClosure c(3);
    c.weight = {LLONG_MAX, LLONG_MAX, LLONG_MIN};
    c.imply(0, 2);
    c.imply(1, 2);
    assert(c.work().first == LLONG_MAX - 1);
    cp::LazyHLD<cp::RangeAddMax> h(2, true);
    h.add(0, 1);
    h.work();
    h.apply_path(0, 1, -8);
    assert(h.prod_path(0, 0) == LLONG_MIN && h.prod_path(1, 0) == -8);
    paths<cp::RangeAddMax>();
    paths<cp::RangeAddMin>();
    paths<cp::RangeAssignMax>();
    paths<cp::RangeAssignMin>();
    paths<cp::RangeAssignSum>();
    paths<cp::RangeAffineSum<97>>();
}
