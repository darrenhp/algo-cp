#include "tests/seed.hpp"
#include "ds/binary_lifting.hpp"
#include "ds/monoid.hpp"
#include "ds/dual_segtree.hpp"
#include "ds/dynamic_bitset.hpp"
#include "ds/dynamic_segtree.hpp"
#include "ds/fenwick.hpp"
#include "ds/interval_set.hpp"
#include "ds/lazy_segtree.hpp"
#include "ds/lazy_treap.hpp"
#include "ds/line_container.hpp"
#include "ds/monotone_cht.hpp"
#include "ds/ordered_treap.hpp"
#include "ds/persistent_array.hpp"
#include "ds/persistent_lazy_segtree.hpp"
#include "ds/range_distinct.hpp"
#include "ds/range_mex.hpp"
#include "ds/range_xor_basis.hpp"
#include "ds/rollback_array.hpp"
#include "ds/rollback_xor_basis.hpp"
#include "ds/xor_basis.hpp"
#include <numeric>
#include <random>
#include <set>
#include <string>
using namespace cp;
using namespace std;
using ll = long long;
mt19937 gen(test_seed(63085));
int pick(int n) {
    return gen() % n;
}

void jumping() {
    BinaryLifting cycle({1, 2, 0});
    assert(cycle.jump(0, UINT64_MAX) == 0);
    using U = std::uint64_t;
    BinaryLifting<SumMonoid<U>> steps({1, 2, 0}, {1, 1, 1});
    assert(steps.jump(-1, UINT64_MAX) == -1);
    assert(steps.prod(-1, UINT64_MAX) == 0);
    for (U k : {U(0), U(1), U(1) << 63, UINT64_MAX - 1, UINT64_MAX}) {
        assert(steps.prod(0, k) == k);
        assert(steps.jump(0, k) == int(k % 3));
        assert(steps.first_true(0, UINT64_MAX, [&](U s) { return s >= k; }) == make_pair(true, k));
        assert(steps.max_right(0, UINT64_MAX, [&](U s) { return s <= k; }) == k);
    }
    BinaryLifting<SumMonoid<U>> terminal({1, -1}, {1, 1});
    assert(terminal.first_true(0, UINT64_MAX, [](U s) { return s == 2; }) == make_pair(true, U(2)));
    assert(!terminal.first_true(0, UINT64_MAX, [](U s) { return s > 2; }).first);
    assert(terminal.max_right(0, UINT64_MAX, [](U) { return true; }) == 2);
    auto word = make_binary_lifting<string>({1, 2, 0}, {"a", "bc", "D"}, plus<string>{}, "");
    assert(word.prod(0, 5) == "abcDabc");
    for (int n = 1; n <= 35; n++) {
        vector<int> to(n), w(n);
        for (int i = 0; i < n; i++) {
            to[i] = i + 1 < n ? i + 1 : -1;
            w[i] = pick(9);
        }
        BinaryLifting jump(to);
        auto d = make_binary_lifting(to, w, plus<int>{}, 0);
        for (int z = 0; z < 250; z++) {
            int v = pick(n), limit = pick(64), target = pick(n + 3), budget = pick(100);
            int k = min(n - v, limit), s = 0, ok = 0;
            for (int i = 0; i < k; i++) {
                s += w[v + i];
                ok += s <= budget;
            }
            assert(d.prod(v, limit) == s);
            assert(d.jump(v, limit) == (v + k == n ? -1 : v + k));
            assert(jump.jump(v, limit) == d.jump(v, limit));
            assert(d.max_right(v, limit, [&](int x) { return x <= budget; }) == unsigned(ok));
            auto hit = d.first_true(v, limit, [&](int x) { return x > budget; });
            if (ok < k)
                assert(hit.first && hit.second == unsigned(ok + 1));
            else
                assert(!hit.first);
            auto first = jump.first_true(v, limit, [&](int i) { return i >= target; });
            if (target < n && target <= v + limit)
                assert(first.first && first.second == unsigned(max(0, target - v)));
            else
                assert(!first.first);
        }
    }
}

struct S {
    ll sum, len;
};
struct F {
    ll a, b;
};
S combine(S l, S r) {
    return {l.sum + r.sum, l.len + r.len};
}
S empty_node() {
    return {0, 0};
}
S apply_node(F f, S u) {
    return {f.a * u.sum + u.len * f.b, u.len};
}
ll apply_value(F f, ll x) {
    return f.a * x + f.b;
}
F compose(F f, F g) {
    return {f.a * g.a, f.a * g.b + f.b};
}
F identity_f() {
    return {1, 0};
}
void check_ranges(int n) {
    vector<ll> a(n);
    cp::LazySegTreeBase<S, combine, empty_node, F, apply_node, compose, identity_f> t(
        vector<S>(n, {0, 1}));
    DualSegTree<ll, F, apply_value, compose, identity_f> dual(a);
    DynamicSegTree<ll, [](ll x, ll y) { return x + y; },
                   []() {
                       return 0LL;
                   }>
        sparse(-1000000000000LL, 1000000000000LL);
    FenwickMonoid<int, [](int x, int y) { return max(x, y); },
                  []() {
                      return 0;
                  }>
        ft(n);
    vector<int> b(n);
    for (int z = 0; z < 160; z++) {
        int l = pick(n + 1), r = pick(n + 1);
        if (l > r) swap(l, r);
        F f{pick(2), pick(8)};
        t.apply(l, r, f);
        dual.apply(l, r, f);
        for (int i = l; i < r; i++) {
            a[i] = apply_value(f, a[i]);
            sparse.set(i - 10, a[i]);
        }
        l = pick(n + 1);
        r = pick(n + 1);
        if (l > r) swap(l, r);
        ll s = accumulate(a.begin() + l, a.begin() + r, 0LL);
        assert(t.prod(l, r).sum == s && sparse.prod(l - 10, r - 10) == s);
        int i = pick(n), x = pick(100);
        assert(dual.get(i) == a[i] && t.get(i).sum == a[i]);
        int p = l, q = r;
        ll u = 0, v = 0;
        while (p < n && u + a[p] <= x)
            u += a[p++];
        while (q && v + a[q - 1] <= x)
            v += a[--q];
        assert(t.max_right(l, [&](S a) { return a.sum <= x; }) == p);
        assert(t.min_left(r, [&](S a) { return a.sum <= x; }) == q);
        b[i] = max(b[i], x);
        ft.apply(i, x);
        assert(ft.prefix(r) == (r ? *max_element(b.begin(), b.begin() + r) : 0));
    }
}
void versions(int n) {
    PersistentLazySegTree<> t(n);
    PersistentArray<int> a(n, 0);
    RollbackArray<int> undo(n, 0);
    vector<vector<ll>> vals(1, vector<ll>(n));
    vector<vector<int>> points(1, vector<int>(n));
    for (int z = 1; z <= 180; z++) {
        int l = pick(n), r = l + pick(n - l + 1), x = pick(51) - 25, v = pick(z);
        vals.push_back(vals[v]);
        points.push_back(points[v]);
        for (int i = l; i < r; i++)
            vals.back()[i] += x;
        points.back()[l] = x;
        assert(t.add(v, l, r, x) == z && a.set(v, l, x) == z);
        int s = undo.snapshot();
        undo.set(l, x);
        undo.set(l, x + 1);
        assert(undo.get(l) == x + 1);
        undo.rollback(s);
        assert(undo.get(l) == 0);
        v = pick(z + 1);
        assert(a.get(v, l) == points[v][l]);
        assert(t.sum(v, l, r) == accumulate(vals[v].begin() + l, vals[v].begin() + r, 0LL));
    }
}
void bases() {
    XorBasis<> full;
    for (int i = 0; i < 64; i++)
        full.insert(uint64_t(1) << i);
    assert(full.kth(UINT64_MAX) == make_pair(true, UINT64_MAX));
    assert(!full.kth_nonempty(UINT64_MAX).first);
    assert(full.kth_positive(UINT64_MAX - 1).second == UINT64_MAX);
    XorBasis<> zero;
    assert(!zero.kth_nonempty(0).first && zero.kth(0).first);
    zero.insert(0);
    full.merge(zero);
    assert(full.kth_nonempty(UINT64_MAX) == make_pair(true, UINT64_MAX));
    XorBasis<> a1, a2;
    a1.insert(3);
    a2.insert(3);
    a1.merge(a2);
    assert(a1.kth_nonempty(0) == make_pair(true, uint64_t(0)));
    for (int z = 0; z < 200; z++) {
        RangeXorBasis<8> p;
        RollbackXorBasis<8> u;
        vector<int> a;
        for (int i = 0; i < 10; i++) {
            a.push_back(pick(256));
            p.push(a.back());
        }
        for (int l = 0; l < 10; l++) {
            int snap = u.snapshot();
            XorBasis<8> b;
            set<int> possible{0}, nonempty;
            for (int r = l; r < 10; r++) {
                b.insert(a[r]);
                u.insert(a[r]);
                auto copy = possible;
                for (int x : copy) {
                    possible.insert(x ^ a[r]);
                    nonempty.insert(x ^ a[r]);
                }
                assert(p.max_xor(l, r + 1) == *possible.rbegin() &&
                       u.max_xor() == *possible.rbegin());
                int k = 0;
                for (int x : possible)
                    assert(b.kth(k++) == make_pair(true, uint64_t(x)));
                assert(!b.kth(k).first);
                k = 0;
                for (int x : nonempty)
                    assert(b.kth_nonempty(k++) == make_pair(true, uint64_t(x)));
                assert(!b.kth_nonempty(k).first);
                k = 0;
                for (int x : possible)
                    if (x) assert(b.kth_positive(k++) == make_pair(true, uint64_t(x)));
                assert(!b.kth_positive(k).first);
            }
            u.rollback(snap);
            assert(u.max_xor() == 0);
        }
    }
    for (int n : {1, 63, 64, 65, 127, 128, 129, 500}) {
        DynamicBitset t(n);
        t.set(0);
        vector<int> a(n);
        a[0] = 1;
        for (int k : {64, 3, 1, 127, 0, 5, 63, 71, 128}) {
            t.shift_or(k);
            for (int i = n - 1; i >= k; --i)
                a[i] |= a[i - k];
            assert(t.count() == accumulate(a.begin(), a.end(), 0));
            int p = n;
            for (int i = n - 1; i >= 0; i--) {
                if (a[i]) p = i;
                assert(t.next(i) == p && t.test(i) == bool(a[i]));
            }
        }
    }
}
void order() {
    OrderedTreap<int> t;
    LazyTreap<101> v;
    IntervalSet intervals;
    vector<int> a, b;
    set<int> covered;
    for (int z = 0; z < 2000; z++) {
        int x = pick(41) - 20, y = pick(41) - 20;
        if (x > y) swap(x, y);
        if (pick(2) || a.empty()) {
            t.insert(x);
            a.insert(lower_bound(a.begin(), a.end(), x), x);
            intervals.insert(x, y);
            for (int i = x; i < y; i++)
                covered.insert(i);
        } else {
            auto it = find(a.begin(), a.end(), x);
            assert(t.erase(x) == (it != a.end()));
            if (it != a.end()) a.erase(it);
            intervals.erase(x, y);
            for (int i = x; i < y; i++)
                covered.erase(i);
        }
        assert(intervals.size() == ll(covered.size()));
        int j = x;
        while (covered.count(j))
            ++j;
        assert(intervals.next_missing(x) == j);
        assert(t.size() == int(a.size()) &&
               t.rank(y) == lower_bound(a.begin(), a.end(), y) - a.begin());
        if (!a.empty()) {
            int i = pick(a.size());
            assert(t.kth(i) == a[i]);
        }
        int i = pick(b.size() + 1);
        v.insert(i, x);
        b.insert(b.begin() + i, (101 + x) % 101);
        int l = pick(b.size()), r = l + pick(b.size() - l + 1);
        v.apply(l, r, x, y);
        for (int k = l; k < r; k++)
            b[k] = ((b[k] * x + y) % 101 + 101) % 101;
        v.reverse(0, r);
        reverse(b.begin(), b.begin() + r);
        assert(v.sum(l, r) == accumulate(b.begin() + l, b.begin() + r, 0) % 101);
        if (pick(2)) {
            v.erase(l);
            b.erase(b.begin() + l);
        }
    }
}
void hulls() {
    for (int z = 0; z < 100; z++) {
        MonotoneCHT m;
        LineContainer h;
        vector<pair<ll, ll>> lines, sorted;
        int slope = 40;
        for (int i = 0; i < 100; i++) {
            ll a = pick(40) - 20, b = pick(801) - 400;
            h.add_line(a, b);
            lines.emplace_back(a, b);
            slope -= pick(3);
            m.add_line(slope, b);
            sorted.emplace_back(slope, b);
            auto brute = [](auto &v, ll x) {
                ll y = 1LL << 60;
                for (auto [a, b] : v)
                    y = min(y, a * x + b);
                return y;
            };
            int x = pick(151) - 75;
            assert(h.get(x) == brute(lines, x));
            assert(m.get(i) == brute(sorted, i) && m.pop_min(i - 50) == brute(sorted, i - 50));
        }
    }
}
void offline(int n) {
    vector<int> a(n), mex, distinct;
    for (int &x : a)
        x = pick(12) - 2;
    vector<pair<int, int>> qs;
    for (int l = 0; l <= n; l++) {
        for (int r = l; r <= n; r++) {
            qs.emplace_back(l, r);
            set<int> s(a.begin() + l, a.begin() + r);
            int k = 0;
            while (s.count(k))
                k++;
            mex.push_back(k);
            distinct.push_back(s.size());
        }
    }
    assert(range_mex(a, qs) == mex && range_distinct(a, qs) == distinct);
}
int main() {
    jumping();
    order();
    bases();
    hulls();
    offline(0);
    for (int n = 1; n <= 40; n++) {
        check_ranges(n);
        versions(n);
        offline(n);
    }
}
