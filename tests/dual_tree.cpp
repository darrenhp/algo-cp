#include "seed.hpp"
#include "snippets/structure/cactus.hpp"
#include "snippets/structure/planar_dual.hpp"
#include "snippets/tree/distance_histogram.hpp"
#include "snippets/tree/tree_convolution.hpp"
#include <random>
using namespace std;
mt19937 gen(test_seed(18002100));
int pick(int n) {
    return gen() % n;
}
void cactus() {
    int n = 1 + pick(12);
    cp::Cactus g(n);
    vector<pair<int, int>> es;
    auto add = [&](int u, int v) {
        g.add(u, v, pick(4));
        es.emplace_back(u, v);
    };
    for (int i = 1; i < n;) {
        int start = pick(i), u = start, k = 1 + pick(min(n - i, 4));
        for (int j = 0; j < k; j++) {
            add(u, i);
            u = i++;
        }
        if (k > 1 || pick(2)) add(u, start);
    }
    vector<long long> w(n);
    for (auto &x : w) x = pick(17) - 6;
    auto score = [&](int mask) {
        for (auto [u, v] : es)
            if ((mask >> u & 1) && (mask >> v & 1)) return -1LL;
        long long s = 0;
        for (int i = 0; i < n; i++)
            if (mask >> i & 1) s += w[i];
        return s;
    };
    long long best = 0;
    for (int i = 0; i < (1 << n); i++) best = max(best, score(i));
    for (int r : {0, pick(n)}) {
        assert(g.work(r));
        auto a = g.independent_set(w);
        int mask = 0;
        for (int v : a.vertices) {
            assert(!(mask >> v & 1));
            mask |= 1 << v;
        }
        assert(a.weight == best && score(mask) == best);
    }
}
void planar() {
    int n = 9;
    cp::PlanarDual g(n);
    vector<cp::PlanarDual::Point> p;
    vector<tuple<int, int, int>> es;
    auto add = [&](int u, int v) {
        int w = pick(10);
        if (pick(2)) swap(u, v);
        g.add(u, v, w);
        es.emplace_back(u, v, w);
    };
    for (int i = 0; i < n; i++) {
        p.emplace_back(i % 3, i / 3);
        if (i % 3) add(i, i - 1);
        if (i >= 3 && (!(i % 3) || pick(2))) add(i, i - 3);
        if (i >= 3 && i % 3 && pick(2)) add(i, i - 4);
    }
    assert(g.embed(p) && g.faces() == int(es.size()) - n + 2);
    vector<int> count(es.size());
    for (int i = 0; i < g.faces(); i++)
        for (int id : g.boundary(i)) {
            auto [l, r] = g.sides(id);
            assert(i == l || i == r);
            count[id]++;
        }
    for (int x : count) assert(x == 2);
    for (int s = 0; s < n; s++)
        for (int t = s + 1; t < n; t++) {
            auto cut = g.min_cut(s, t);
            if (!cut) {
                assert(s == 4 || t == 4);
                continue;
            }
            int best = INT_MAX;
            for (int mask = 0; mask < (1 << n); mask++)
                if ((mask >> s & 1) && !(mask >> t & 1)) {
                    int c = 0;
                    for (auto [u, v, w] : es)
                        if ((mask >> u ^ mask >> v) & 1) c += w;
                    best = min(best, c);
                }
            int cost = 0, seen = 1 << s;
            vector<bool> removed(es.size());
            for (int id : cut->ids) {
                assert(!removed.at(id));
                removed[id] = true;
                cost += get<2>(es[id]);
            }
            for (int j = 0; j < n; j++)
                for (int i = 0; i < (int)es.size(); i++)
                    if (!removed[i]) {
                        auto [u, v, w] = es[i];
                        int bits = (1 << u) | (1 << v);
                        if (seen & bits) seen |= bits;
                    }
            assert(!(seen >> t & 1) && cost == best && cut->cost == cost);
        }
}
void conv(int n, bool chain, int k) {
    cp::TreeConvolution g(n);
    cp::DistanceHistogram hist(n);
    vector<int> a(n), b(k);
    for (auto &x : a) x = int(gen());
    for (auto &x : b) x = int(gen());
    for (int i = 1; i < n; i++) {
        int u = chain ? i - 1 : pick(i);
        g.add(i, u);
        hist.add(i, u);
    }
    auto r = g.work(a, b);
    vector<long long> cnt(n);
    for (int s = 0; s < n; s++) {
        vector<int> d(n, -1), q{s};
        d[s] = 0;
        long long sum = 0;
        for (int i = 0; i < n; i++) {
            int u = q[i];
            if (d[u] < k) sum = (sum + 1LL * a[u] * b[d[u]]) % g.P;
            if (u > s) cnt[d[u]]++;
            for (int v : g.g[u])
                if (d[v] < 0) d[v] = d[u] + 1, q.push_back(v);
        }
        assert(r[s] == (sum + g.P) % g.P);
    }
    assert(hist.work() == cnt);
}
int main() {
    for (int i = 0; i < 700; i++) cactus();
    for (int i = 0; i < 80; i++) planar();
    cp::PlanarDual g(2);
    g.add(0, 1, 2);
    g.add(1, 0, 3);
    g.add(0, 1, 5);
    assert(!g.work({{0, 1, 2}, {0, 1, 2}}));
    assert(!g.work({{0, 1, 1}, {2, 1, 0}}));
    assert(g.work({{0, 1, 2}, {2, 1, 0}}) && g.min_cut(0, 1)->cost == 10);
    g.reset(1);
    assert(g.work({{}}) && g.faces() == 1 && g.boundary(0).empty());
    g.reset(4);
    g.add(0, 1);
    g.add(2, 3);
    assert(!g.work({{0}, {0}, {1}, {1}}));
    for (int i = 0; i < 100; i++) conv(1 + pick(240), i % 2, pick(280));
    for (int n : {1, 64, 65, 66, 129, 257, 1001}) conv(n, true, n);
    cp::Cactus c(200000);
    for (int i = 1; i < 200000; i++) c.add(i - 1, i);
    assert(c.work() && c.independent_set(vector<long long>(200000, 1)).weight == 100000);
}
