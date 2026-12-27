#include "tests/seed.hpp"
#include "ds/affine_sum.hpp"
#include "ds/beats.hpp"
#include "ds/bit2d.hpp"
#include "ds/blocks.hpp"
#include "ds/cdq.hpp"
#include "ds/chairman.hpp"
#include "ds/dynamic_kth.hpp"
#include "ds/fast_set.hpp"
#include "ds/fenwick.hpp"
#include "ds/history_max.hpp"
#include "ds/inversions.hpp"
#include "ds/kinetic.hpp"
#include "ds/max_subarray.hpp"
#include "ds/meldable_heap.hpp"
#include "ds/merge_seg.hpp"
#include "ds/odt.hpp"
#include "ds/parallel_bs.hpp"
#include "ds/persistent_trie.hpp"
#include "ds/range_fenwick.hpp"
#include "ds/rollback_mo.hpp"
#include "ds/top_k.hpp"
#include "ds/treap.hpp"
#include "ds/wavelet_matrix.hpp"
#include "ds/weighted_dsu.hpp"
#include <numeric>
#include <random>
#include <set>
using namespace cp;
using namespace std;
using ll = long long;
mt19937 gen(test_seed(21003000));
int pick(int n) {
    return gen() % n;
}
pair<int, int> interval(int n) {
    int l = pick(n);
    return {l, l + 1 + pick(n - l)};
}
void versions(int n) {
    vector<int> a(n);
    for (auto &x : a)
        x = pick(11) - 5;
    Chairman<int> p(a);
    WaveletMatrix<int> w(a);
    StaticRangeInversion<int> inv(a);
    RangeKthSmallest offline(a);
    vector<int> want;
    for (int j = 0; j < 100; j++) {
        auto [l, r] = interval(n);
        int k = pick(r - l), x = pick(15) - 7;
        vector<int> b(a.begin() + l, a.begin() + r);
        int pairs = 0;
        for (int u = l; u < r; u++) {
            for (int v = u + 1; v < r; v++)
                pairs += a[u] > a[v];
        }
        assert(inv.get(l, r) == pairs);
        sort(b.begin(), b.end());
        assert(p.kth(l, r, k) == b[k] && w.kth_smallest(l, r, k) == make_pair(true, b[k]));
        int c = lower_bound(b.begin(), b.end(), x) - b.begin();
        assert(p.count_less(l, r, x) == c && w.range_freq(l, r, x) == c);
        auto [lo, prev] = w.prev_value(l, r, x);
        auto [hi, next] = w.next_value(l, r, x);
        assert(lo == (c > 0) && (!lo || prev == b[c - 1]));
        assert(hi == (c < int(b.size())) && (!hi || next == b[c]));
        assert(!w.kth_smallest(l, r, -1).first && !w.kth_largest(l, r, r - l).first);
        offline.add_query(l, r, k);
        want.push_back(b[k]);
    }
    auto got = offline.solve();
    for (int j = 0; j < 100; j++)
        assert(a[got[j]] == want[j]);
}
void tags(int n) {
    vector<ll> a(n), h(n), v(n), b(n), c(n);
    HistoryMax t(a);
    AffineSum<> f(a);
    using B = RangeChminChmaxAddRangeSum<ll, (1LL << 60)>;
    B::SegTreeBase beats(vector<B::S>(n, B::leaf(0)));
    RangeFenwick<ll> bit(n);
    SortedBlocks<ll> blocks(a);
    IntervalMap<ll> runs(n, 0);
    vector<ll> colors(n);
    for (int j = 0; j < 300; j++) {
        auto [l, r] = interval(n);
        ll x = pick(41) - 20, y = pick(7) - 3;
        bool cover = pick(2);
        int kind = pick(3);
        if (cover)
            t.assign(l, r, x);
        else
            t.add(l, r, x);
        f.apply(l, r, y, x);
        runs.assign(l, r, x);
        beats.apply(l, r, kind == 0 ? B::chmin(x) : kind == 1 ? B::chmax(x) : B::add(x));
        bit.add(l, r, x);
        blocks.add(l, r, x);
        for (int i = l; i < r; i++) {
            a[i] = cover ? x : a[i] + x;
            h[i] = max(h[i], a[i]);
            colors[i] = x;
            v[i] = ((v[i] * y + x) % 998244353 + 998244353) % 998244353;
            b[i] = kind == 0 ? min(b[i], x) : kind == 1 ? max(b[i], x) : b[i] + x;
            c[i] += x;
        }
        tie(l, r) = interval(n);
        assert(t.history(l, r) == *max_element(h.begin() + l, h.begin() + r));
        assert(t.max(l, r) == *max_element(a.begin() + l, a.begin() + r));
        auto sum = [&](auto &w) {
            return accumulate(w.begin() + l, w.begin() + r, 0LL);
        };
        assert(f.sum(l, r) == sum(v) % 998244353);
        assert(beats.prod(l, r).sum == sum(b));
        assert(bit.sum(l, r) == sum(c));
        assert(blocks.count_less(l, r, x) ==
               count_if(c.begin() + l, c.begin() + r, [&](ll z) { return z < x; }));
        ll total = 0;
        runs.visit(l, r, [&](int u, int v, ll val) { total += (v - u) * val; });
        assert(total == sum(colors));
    }
}
void sequence(int n) {
    SequenceTreap t;
    vector<ll> a;
    for (int j = 0; j < 200; j++) {
        int i = pick(a.size() + 1), x = pick(13) - 6;
        t.insert(i, x);
        a.insert(a.begin() + i, x);
        auto [l, r] = interval(a.size());
        reverse(a.begin() + l, a.begin() + r);
        t.reverse(l, r);
        if (pick(2)) {
            i = pick(a.size());
            a.erase(a.begin() + i);
            t.erase(i);
        }
        assert(t.size() == int(a.size()));
        if (a.empty()) continue;
        tie(l, r) = interval(a.size());
        assert(t.sum(l, r) == accumulate(a.begin() + l, a.begin() + r, 0LL));
    }
    a.assign(n, -5);
    MaxSubarray s(a);
    for (int j = 0; j < 100; j++) {
        int i = pick(n);
        a[i] = pick(11) - 5;
        s.set(i, a[i]);
        auto [l, r] = interval(n);
        ll cur = 0, best = -100;
        for (int k = l; k < r; k++) {
            cur = max(0LL, cur) + a[k];
            best = max(best, cur);
        }
        assert(s.best(l, r) == best);
    }
}
void counts(int n) {
    vector<array<int, 3>> pts(n);
    for (auto &p : pts) {
        for (int &x : p)
            x = pick(5) - 2;
    }
    auto ans = dominance(pts);
    for (int i = 0; i < n; ++i) {
        int c = -1;
        for (auto p : pts)
            c += p[0] <= pts[i][0] && p[1] <= pts[i][1] && p[2] <= pts[i][2];
        assert(ans[i] == c);
    }
    MergeSeg s(n);
    Fenwick<int> f(n);
    vector<int> v;
    int a = 0, b = 0;
    for (int i = 0; i < 100; i++) {
        int x = pick(n);
        v.push_back(x);
        f.add(x, 1);
        if (i % 2)
            a = s.add(a, x);
        else
            b = s.add(b, x);
    }
    a = s.meld(a, b);
    sort(v.begin(), v.end());
    for (int i = 0; i < 100; i++)
        assert(f.kth(i) == v[i] && s.kth(a, i) == v[i]);
    assert(f.kth(100) == n && f.kth(-1) == n);
}
void heap_test() {
    MeldableHeap<int, true> h;
    int p = 0;
    for (int i = 0; i < 300; ++i) {
        int old = p;
        p = h.push(p, pick(50));
        assert(int(h.size(old)) == i);
    }
    for (auto u : h.pool) {
        if (u.size) {
            assert(h.pool[u.l].dist >= h.pool[u.r].dist);
            assert(u.dist == 1 + h.pool[u.r].dist);
        }
    }
    while (p) {
        int last = h.top(p);
        p = h.pop(p);
        if (p) assert(last >= h.top(p));
    }
}
void grid() {
    vector<vector<ll>> a(7, vector<ll>(11));
    for (auto &row : a) {
        for (auto &x : row)
            x = pick(20);
    }
    Fenwick2DRangeSum<ll> t(a);
    for (int k = 0; k < 1000; k++) {
        auto [i, j] = interval(7);
        auto [l, r] = interval(11);
        ll x = pick(11) - 5;
        t.add_rect(i, l, j, r, x);
        for (int u = i; u < j; u++) {
            for (int v = l; v < r; v++)
                a[u][v] += x;
        }
        tie(i, j) = interval(7);
        tie(l, r) = interval(11);
        ll total = 0;
        for (int u = i; u < j; u++) {
            for (int v = l; v < r; v++)
                total += a[u][v];
        }
        assert(t.sum(i, l, j, r) == total);
    }
}
void advanced(int n) {
    vector<pair<ll, ll>> lines(n);
    vector<int> a(n);
    PersistentTrie<12> trie;
    for (auto &[x, y] : lines) {
        x = pick(201) - 100;
        y = pick(3001) - 1500;
    }
    KineticMin tree(lines);
    int time = 0;
    for (int &x : a) {
        x = pick(n);
        trie.push(x);
    }
    RollbackMo mo(a);
    vector<int> want;
    for (int k = 0; k < 100; k++) {
        auto [l, r] = interval(n);
        if (pick(3) == 0) {
            int i = pick(n);
            auto &[x, y] = lines[i];
            x = pick(51) - 25;
            y = pick(501) - 250;
            tree.set(i, x, y);
        }
        time += pick(9);
        tree.advance(time);
        int best = 0;
        unsigned val = 0, x = pick(4096);
        ll low = 1LL << 60;
        for (int i = l; i < r; i++) {
            low = min(low, lines[i].first * time + lines[i].second);
            val = max(val, x ^ a[i]);
            for (int j = l; j < i; j++) {
                if (a[i] == a[j]) best = max(best, i - j);
            }
        }
        assert(tree.get(l, r) == low);
        assert(trie.max_xor(l, r, x) == val);
        mo.add_range(l, r);
        want.push_back(best);
    }
    assert(mo.solve() == want);
}
void updates(int n) {
    vector<int> a(n), want;
    for (auto &x : a)
        x = pick(n);
    DynamicKth<int> d(a);
    SmallestSum<int> s(0);
    WeightedDSU<ll> u(n);
    MergeSeg m(n);
    int p = 0;
    for (int x : a) {
        p = m.add(p, x);
        s.insert(x);
    }
    for (int i = 1; i < n; i++) {
        assert(!u.diff(i, 0).first);
        assert(u.merge(i, i - 1, a[i - 1] - a[i]));
        assert(u.same(0, i) && u.count(i) == i + 1);
        assert(u.weight(i) - u.weight(0) == a[i] - a[0]);
        assert(u.diff(0, i).second == a[i] - a[0]);
        assert(!u.merge(0, i, a[i] - a[0] + 1));
    }
    u.reset(n);
    assert(u.count(0) == 1 && u.weight(0) == 0);
    for (int z = 0; z < 150; z++) {
        auto [l, r] = interval(n);
        int k = pick(n + 2);
        auto sorted = a;
        sort(sorted.begin(), sorted.end());
        s.set_k(k);
        assert(s.sum() == accumulate(sorted.begin(), sorted.begin() + min(k, n), 0LL));
        if (pick(2)) {
            int pos = pick(n), x = pick(n);
            assert(s.erase(a[pos]));
            s.insert(x);
            a[pos] = x;
            d.set(pos, x);
        } else {
            k = pick(r - l);
            d.query(l, r, k);
            sorted = a;
            sort(sorted.begin() + l, sorted.begin() + r);
            want.push_back(sorted[l + k]);
        }
        int q = m.split(p, l, r);
        assert(m.size(p) + m.size(q) == n);
        for (int t = 0; t < m.size(p); t++) {
            int x = m.kth(p, t);
            assert(x < l || x >= r);
        }
        for (int t = 0; t < m.size(q); t++) {
            int x = m.kth(q, t);
            assert(l <= x && x < r);
        }
        p = m.meld(p, q);
    }
    assert(d.solve() == want && d.solve() == want);
}
int main() {
    for (int n = 1; n <= 80; n++) {
        versions(n);
        advanced(n);
        updates(n);
        tags(n);
        sequence(n);
        counts(n);
    }
    heap_test();
    grid();
    FastSet fs(8193);
    set<int> s;
    for (int j = 0; j < 10000; j++) {
        int i = pick(8193);
        if (pick(2)) {
            fs.insert(i);
            s.insert(i);
        } else {
            fs.erase(i);
            s.erase(i);
        }
        int x = pick(8193);
        auto a = s.lower_bound(x), b = s.upper_bound(x);
        assert(fs.next(x) == (a == s.end() ? 8193 : *a));
        assert(fs.prev(x) == (b == s.begin() ? -1 : *prev(b)));
    }
}
