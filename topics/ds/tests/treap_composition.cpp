#include "tests/seed.hpp"
#include "ds/persistent_treap.hpp"
#include "ds/lazy_treap.hpp"
#include "ds/treap.hpp"
#include <algorithm>
#include <climits>
#include <random>
#include <vector>

template <class Compare> void ordered(unsigned seed) {
    std::mt19937 rng(seed);
    Compare cmp;
    cp::OrderedTreap<int, Compare> t(seed);
    cp::PersistentTreap<int, Compare> h(seed);
    std::vector<std::vector<int>> history(1);
    int peak = 0;
    for (int i = 1; i <= 2000; ++i) {
        int parent = i - 1;
        auto a = history.back();
        int val = int(rng() % 41) - 20;
        if (i % 79 == 0) val = INT_MIN;
        if (i % 113 == 0) val = INT_MAX;
        auto it = std::lower_bound(a.begin(), a.end(), val, cmp);
        if (rng() % 2) {
            t.insert(val);
            int next = h.insert(parent, val);
            assert(next == i);
            a.insert(it, val);
        } else {
            bool found = it != a.end() && *it == val;
            int nodes = h.node_count();
            bool removed = t.erase(val);
            int next = h.erase(parent, val);
            assert(next == i && found == removed);
            if (found)
                a.erase(it);
            else
                assert(nodes == h.node_count());
        }
        history.push_back(a);
        int distinct = 0;
        for (int j = 0; j < int(a.size()); ++j)
            distinct += (!j || a[j - 1] != a[j]);
        peak = std::max(peak, distinct);
        assert(t.node_count() == peak);
        int nodes = h.node_count();
        for (int v : {i, int(rng() % i)}) {
            const auto &b = history[v];
            int lo = std::lower_bound(b.begin(), b.end(), val, cmp) - b.begin();
            int hi = std::upper_bound(b.begin(), b.end(), val, cmp) - b.begin();
            auto at = [&](int k) -> std::optional<int> {
                if (k == int(b.size())) return {};
                return b[k];
            };
            int k = b.empty() ? 0 : int(rng() % b.size());
            assert(h.size(v) == int(b.size()) && h.rank(v, val) == lo &&
                   h.rank_upper(v, val) == hi);
            assert(h.count(v, val) == hi - lo && h.lower_bound(v, val) == at(lo) &&
                   h.upper_bound(v, val) == at(hi));
            if (!b.empty()) assert(h.kth(v, k) == b[k]);
            if (v == i) {
                assert(t.size() == int(b.size()) && t.rank(val) == lo && t.rank_upper(val) == hi);
                assert(t.count(val) == hi - lo && t.lower_bound(val) == at(lo) &&
                       t.upper_bound(val) == at(hi));
                if (!b.empty()) assert(t.kth(k) == b[k]);
            }
        }
        assert(nodes == h.node_count());
    }
    for (int i = 0; i < 300; ++i) {
        int src = rng() % history.size();
        int fork = h.fork(src);
        int dst = h.insert(fork, INT_MAX);
        assert(h.count(dst, INT_MAX) == h.count(src, INT_MAX) + 1);
        for (int k = 0; k < int(history[src].size()); ++k)
            assert(h.kth(src, k) == history[src][k] && h.kth(fork, k) == history[src][k]);
    }
}
template <bool shared> void sequence(unsigned seed) {
    using A = cp::FlipInversions;
    using Tree = cp::ImplicitTreap<A, shared>;
    std::mt19937 rng(seed);
    std::vector<int> a(32);
    std::vector<A::S> leaves;
    for (auto &x : a) {
        x = rng() % 2;
        leaves.push_back(A::leaf(x));
    }
    Tree t(leaves, seed);
    auto check = [&](const Tree &u, const std::vector<int> &b) {
        int n = int(b.size());
        assert(u.size() == n);
        int l = rng() % (n + 1), r = rng() % (n + 1);
        if (l > r) std::swap(l, r);
        long long ones = 0, zeros = 0, inv = 0;
        for (int i = l; i < r; ++i) {
            if (b[i])
                ++ones;
            else {
                ++zeros;
                inv += ones;
            }
        }
        auto s = u.prod(l, r);
        auto rev = u.prod_reverse(l, r);
        assert(s.ones == ones && s.zeros == zeros && s.inv == inv);
        assert(rev.ones == ones && rev.zeros == zeros && rev.inv == ones * zeros - inv);
        for (int i = 0; i < n; ++i)
            assert(u.get(i).ones == b[i]);
    };
    for (int step = 0; step < 1500; ++step) {
        auto prev = t;
        auto old = a;
        int n = t.size();
        int l = rng() % (n + 1), r = rng() % (n + 1);
        if (l > r) std::swap(l, r);
        int i = n ? rng() % n : 0;
        int x = rng() % 2;
        switch (n ? rng() % 6 : 0) {
        case 0:
            t.insert(l, A::leaf(x));
            a.insert(a.begin() + l, x);
            break;
        case 1: {
            auto removed = t.erase(i);
            assert(removed.ones == a[i]);
            a.erase(a.begin() + i);
            break;
        }
        case 2:
            t.set(i, A::leaf(x));
            a[i] = x;
            break;
        case 3:
            t.reverse(l, r);
            std::reverse(a.begin() + l, a.begin() + r);
            break;
        case 4:
            t.apply(l, r, true);
            for (int j = l; j < r; ++j)
                a[j] ^= 1;
            break;
        case 5: {
            int k = rng() % (n - (r - l) + 1);
            t.move_range(l, r, k);
            std::vector<int> block(a.begin() + l, a.begin() + r);
            a.erase(a.begin() + l, a.begin() + r);
            a.insert(a.begin() + k, block.begin(), block.end());
            break;
        }
        }
        check(t, a);
        check(prev, old);
        if (rng() % 17 == 0) {
            t = prev;
            a = old;
        }
    }
}
int main() {
    struct Key {
        int x, y;
        auto operator<=>(const Key &) const = default;
    };
    cp::OrderedTreap<Key> points(42);
    points.insert({1, 2});
    points.insert({1, 1});
    points.insert({1, 2});
    assert(points.rank({1, 2}) == 1 && points.rank_upper({1, 2}) == 3);
    assert(points.erase({1, 2}) && points.count({1, 2}) == 1);
    int calls = 0;
    auto cmp = [&](int a, int b) { ++calls; return b <=> a; };
    cp::PersistentTreap<int, decltype(cmp)> versions(42, cmp);
    int v = versions.insert(0, 4);
    int w = versions.insert(v, 4);
    assert(calls == 1);
    assert(versions.count(v, 4) == 1 && versions.count(w, 4) == 2);
    assert(versions.kth(versions.insert(w, 7), 0) == 7);
    cp::SequenceTreap a({1, 2, 3});
    a.move_range(0, 1, 2);
    assert(a.sum(0, 2) == 5 && a.get(2) == 1);
    cp::LazyTreap<7> b({-1, 2, 3});
    b.apply(0, 3, -2, -1);
    b.move_range(1, 3, 0);
    b.set(1, -2);
    assert(b.get(0) == 2 && b.get(1) == 5 && b.sum(0, 3) == 1);
    unsigned seed = test_seed(20261220);
    sequence<false>(seed);
    sequence<true>(seed);
    ordered<std::less<int>>(seed);
    ordered<std::greater<int>>(seed);
}
