#include "tests/seed.hpp"
#include "snippets/history_beats.hpp"
#include "snippets/actions.hpp"
#include "snippets/persistent_dynamic_segtree.hpp"
#include "snippets/range_add_gcd.hpp"
#include "snippets/fractional_cascading.hpp"
#include <random>
#include <climits>
using namespace std;
int main() {
    mt19937 rng(test_seed(706413));
    using T = long long;
    for (int n = 0; n <= 40; n++) {
        vector<T> a(n), w(n);
        vector<unsigned> b(n);
        for (auto &x : a)
            x = int(rng() % 13) - 6;
        for (auto &x : w)
            x = int(rng() % 101) - 50;
        for (auto &x : b)
            x = rng();
        cp::HistoryBeats h(a);
        auto peak = a, keys = a;
        cp::FractionalCascading<T> fc(keys, w);
        cp::RangeAddGCD gcd_tree(a);
        auto g = a;
        using A = cp::BitwiseBeatsAction;
        auto bits = cp::make_beats<A>(b);
        for (int it = 0; it < 1500; ++it) {
            int l = rng() % (n + 1), r = rng() % (n + 1);
            if (l > r) swap(l, r);
            if (it % 5 == 0) {
                l = 0;
                r = n;
            }
            T x = int(rng() % 25) - 12;
            unsigned mask = rng();
            bool add = rng() % 2;
            if (add)
                h.add(l, r, x);
            else
                h.chmin(l, r, x);
            if (add)
                bits.apply(l, r, A::bit_or(mask));
            else
                bits.apply(l, r, A::bit_and(mask));
            gcd_tree.add(l, r, x);
            for (int i = l; i < r; i++) {
                a[i] = add ? a[i] + x : min(a[i], x);
                peak[i] = max(peak[i], a[i]);
                b[i] = add ? b[i] | mask : b[i] & mask;
                g[i] += x;
            }
            if (it % 4) continue;
            l = rng() % (n + 1);
            r = rng() % (n + 1);
            if (l > r) swap(l, r);
            T sum = 0, d = 0;
            pair<int, T> lt{}, le{};
            auto res = A::e();
            for (int i = l; i < r; i++) {
                if (keys[i] < x) {
                    lt.first++;
                    lt.second += w[i];
                }
                if (keys[i] <= x) {
                    le.first++;
                    le.second += w[i];
                }
                sum += a[i];
                d = gcd(d, g[i]);
                assert(gcd_tree.get(i) == g[i]);
                res = A::op(res, A::leaf(b[i]));
            }
            assert(fc.less(l, r, x) == lt && fc.leq(l, r, x) == le &&
                   fc.count(l, r, x) == le.first - lt.first);
            assert(gcd_tree.gcd(l, r) == d && h.sum(l, r) == sum);
            auto z = bits.prod(l, r);
            assert(z.sum == res.sum && z.lo == res.lo && z.hi == res.hi && z.all == res.all &&
                   z.any == res.any);
            if (l < r) {
                assert(h.max(l, r) == *max_element(a.begin() + l, a.begin() + r));
                assert(h.history(l, r) == *max_element(peak.begin() + l, peak.begin() + r));
            }
        }
    }
    using M = cp::AffineMonoid<>;
    cp::PersistentDynamicSegTree<M> t(LLONG_MIN, LLONG_MAX);
    vector<T> idx = {LLONG_MIN, -99, -1, 0, 1, 100, LLONG_MAX - 1, LLONG_MAX};
    vector<vector<M::S>> versions(1, vector<M::S>(7));
    for (int k = 1; k <= 3000; k++) {
        int v = rng() % k, u = rng() % k, l = rng() % 7, r = rng() % 8;
        if (l > r) swap(l, r);
        auto a = versions[v];
        if (rng() % 2) {
            a[l] = {int(rng() % 10), int(rng() % 10)};
            int id = t.set(v, idx[l], a[l]);
            assert(id == k);
        } else {
            copy(versions[u].begin() + l, versions[u].begin() + r, a.begin() + l);
            int id = t.copy_range(v, u, idx[l], idx[r]);
            assert(id == k);
        }
        versions.push_back(a);
        int cnt = t.node_count();
        for (int id : {v, u, k}) {
            auto f = M::e();
            for (int i = 0; i < 7; i++) {
                assert(t.get(id, idx[i]) == versions[id][i]);
                if (l <= i && i < r) f = M::op(f, versions[id][i]);
            }
            assert(t.prod(id, idx[l], idx[r]) == f);
        }
        assert(t.node_count() == cnt);
    }
}
