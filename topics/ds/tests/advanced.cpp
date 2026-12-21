#include "tests/seed.hpp"
#include "ds/binary_runs.hpp"
#include "ds/parallel_first_true.hpp"
#include "ds/partial_unionfind.hpp"
#include "ds/persistent_affine.hpp"
#include "ds/persistent_treap.hpp"
#include "ds/persistent_unionfind.hpp"
#include "ds/range_add_gcd.hpp"
#include "ds/range_mod.hpp"
#include "ds/rollback_parity.hpp"
#include "ds/time_segment_tree.hpp"
#include <algorithm>
#include <cassert>
#include <numeric>
#include <random>
#include <set>
#include <string>
#include <vector>
using namespace cp;
using namespace std;
using ll = long long;
mt19937 rng(test_seed(438322));
int pick(int n) {
    return rng() % n;
}
pair<int, int> interval(int n) {
    int l = pick(n + 1), r = pick(n + 1);
    return minmax(l, r);
}
void segments(int n) {
    vector<ll> a(n), d(n);
    string s(n, '0');
    for (int i = 0; i < n; ++i) {
        a[i] = pick(100);
        d[i] = pick(100) - 50;
        s[i] += pick(2);
    }
    RangeModulo mod(a);
    RangeAddGCD g(d);
    BinaryRuns runs(s);
    for (int z = 0; z < 400; ++z) {
        auto [l, r] = interval(n);
        if (n && pick(3) == 0) {
            int i = pick(n);
            a[i] = pick(1000);
            mod.set(i, a[i]);
        }
        int m = pick(101) + 1, x = pick(25) - 12, op = pick(3);
        mod.mod(l, r, m);
        g.add(l, r, x);
        if (op == 2)
            runs.flip(l, r);
        else
            runs.assign(l, r, op);
        for (int i = l; i < r; ++i) {
            a[i] %= m;
            d[i] += x;
            s[i] = op == 2 ? (s[i] == '0' ? '1' : '0') : '0' + op;
        }
        tie(l, r) = interval(n);
        assert(mod.sum(l, r) == accumulate(a.begin() + l, a.begin() + r, 0LL));
        ll gcd_value = 0;
        int best[2] = {}, cnt[2] = {};
        for (int i = l; i < r; ++i) {
            gcd_value = gcd(gcd_value, d[i]);
            int b = s[i] - '0';
            cnt[1 - b] = 0;
            best[b] = max(best[b], ++cnt[b]);
        }
        assert(g.gcd(l, r) == gcd_value);
        assert(runs.count(l, r) == count(s.begin() + l, s.begin() + r, '1'));
        for (int b = 0; b < 2; ++b)
            assert(runs.longest(l, r, b) == best[b]);
    }
}
void persistence(int n) {
    constexpr int mod = 97;
    vector<vector<int>> history(1, vector<int>(n)), sets(1);
    for (int &v : history.front())
        v = pick(mod);
    PersistentAffine<mod> t(history.front());
    PersistentTreap<int> h;
    for (int i = 1; i <= 500; i++) {
        int v = pick(2) ? i - 1 : pick(i), w = pick(i);
        auto [l, r] = interval(n);
        if (i % 4 == 0) {
            l = 0;
            r = n;
        }
        auto a = history[v], b = sets[v];
        if (pick(2)) {
            int x = pick(11) - 5, y = pick(31) - 15;
            int index = t.apply(v, l, r, x, y);
            assert(index == i);
            for (int j = l; j < r; ++j)
                a[j] = ((a[j] * x + y) % mod + mod) % mod;
        } else {
            int index = t.copy(v, w, l, r);
            assert(index == i);
            copy(history[w].begin() + l, history[w].begin() + r, a.begin() + l);
        }
        history.push_back(a);
        int key = pick(15) - 7;
        auto pos = lower_bound(b.begin(), b.end(), key);
        if (pick(3)) {
            int index = h.insert(v, key);
            assert(index == i);
            b.insert(pos, key);
        } else {
            int index = h.erase(v, key);
            assert(index == i);
            if (pos != b.end() && *pos == key) b.erase(pos);
        }
        sets.push_back(b);
        for (int j : {i, v, w, pick(i)}) {
            tie(l, r) = interval(n);
            auto &u = history[j];
            auto &s = sets[j];
            assert(t.sum(j, l, r) == accumulate(u.begin() + l, u.begin() + r, 0) % mod);
            assert(h.size(j) == int(s.size()));
            assert(h.rank(j, key) == lower_bound(s.begin(), s.end(), key) - s.begin());
            for (int k = 0; k < int(s.size()); ++k)
                assert(h.kth(j, k) == s[k]);
        }
    }
}
struct Constraint {
    int x, y, bit;
};
void timeline(int n) {
    int ticks = pick(24);
    TimeSegmentTree<Constraint> tree(ticks);
    vector<vector<Constraint>> active(ticks);
    for (int i = 0; i < 30; i++) {
        auto [l, r] = interval(ticks);
        Constraint c{pick(n), pick(n), pick(2)};
        tree.add(l, r, c);
        for (int j = l; j < r; j++)
            active[j].push_back(c);
    }
    RollbackParity d(n);
    d.merge(0, n - 1, n > 1);
    int snap = d.snapshot();
    for (int round = 0; round < 2; round++) {
        int visits = 0;
        tree.run(
            d, [](auto &state, Constraint c) { state.merge(c.x, c.y, c.bit); },
            [&](const auto &state, int time) {
                assert(time == visits);
                ++visits;
                bool possible = false;
                for (int mask = 0; mask < (1 << n); mask++) {
                    auto ok = [&](Constraint c) {
                        return (((mask >> c.x) ^ (mask >> c.y)) & 1) == c.bit;
                    };
                    if (ok({0, n - 1, n > 1}) &&
                        all_of(active[time].begin(), active[time].end(), ok)) {
                        possible = true;
                        break;
                    }
                }
                assert(state.valid() == possible);
            });
        assert(visits == ticks && d.valid() && d.snapshot() == snap);
    }
}
void versions(int n) {
    using Labels = std::vector<int>;
    Labels init(n);
    std::iota(init.begin(), init.end(), 0);
    std::vector<Labels> versions{init}, prefix{init};
    PersistentUnionFind d(n);
    PartialUnionFind h(n);
    auto join = [](Labels a, int x, int y) {
        int from = a[x], to = a[y];
        std::replace(a.begin(), a.end(), from, to);
        return a;
    };
    for (int i = 1; i <= 60; ++i) {
        int x = pick(n), y = pick(n), v = pick(i);
        versions.push_back(join(versions[v], x, y));
        prefix.push_back(join(prefix.back(), x, y));
        int id = d.unite(v, x, y);
        bool changed = h.unite(x, y);
        assert(id == i && h.time() == i && changed == (prefix[i] != prefix[i - 1]));
        for (int k = 0; k < 8; ++k) {
            int t = pick(i + 1), a = pick(n), b = pick(n);
            auto &u = versions[t], &w = prefix[t];
            assert(d.same(t, a, b) == (u[a] == u[b]));
            assert(d.count(t, a) == std::count(u.begin(), u.end(), u[a]));
            assert(d.groups(t) == int(std::set<int>(u.begin(), u.end()).size()));
            assert(h.same(t, a, b) == (w[a] == w[b]));
            assert(h.count(t, a) == std::count(w.begin(), w.end(), w[a]));
            int first = -1;
            for (int s = 0; s <= i; s++) {
                if (prefix[s][a] == prefix[s][b]) {
                    first = s;
                    break;
                }
            }
            assert(h.first_same(a, b) == first);
        }
    }
    h.reset(2);
    assert(h.time() == 0 && h.count(0, 1) == 1 && !h.same(0, 0, 1));
}
void prefixes(int m, int q) {
    std::vector<int> want(q);
    for (int &x : want)
        x = pick(m + 2);
    int t = -1;
    auto got = parallel_first_true(
        m, q, [&] { t = 0; },
        [&](int i) {
            assert(t == i);
            ++t;
        },
        [&](int i) {
            assert(0 <= t && t <= m);
            return t >= want[i];
        });
    assert(got == want);
}
int main() {
    for (int i = 0; i < 120; i++) {
        versions(1 + pick(30));
        prefixes(i % 40, pick(80));
    }
    prefixes(0, 0);
    for (int n = 0; n <= 56; n++) {
        segments(n);
        persistence(n);
    }
    for (int i = 0; i < 400; i++)
        timeline(1 + pick(7));
}
