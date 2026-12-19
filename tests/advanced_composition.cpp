#include "tests/seed.hpp"
#include "snippets/actions.hpp"
#include "snippets/dynamic_lazy_segtree.hpp"
#include "snippets/monoid.hpp"
#include "snippets/rectangle_add_sum.hpp"
#include "snippets/rollback_weighted_dsu.hpp"
#include "snippets/segtree.hpp"
#include "snippets/sortable_segtree.hpp"
#include "snippets/time_segment_tree.hpp"
#include "snippets/tropical_matrix.hpp"
#include <algorithm>
#include <numeric>
#include <random>
#include <tuple>
std::mt19937 gen(test_seed(21003100));
int pick(int n) {
    return gen() % n;
}
void ordered(int n) {
    using M = cp::AffineMonoid<>;
    std::vector<int> keys(n), order(n);
    std::iota(order.begin(), order.end(), 0);
    std::vector<M::S> v(n);
    for (int i = 0; i < n; i++) {
        keys[i] = pick(8);
        v[i] = {pick(8), pick(10)};
    }
    cp::SortableSegTree<M> t(keys, v, gen());
    for (int j = 0; j < 600; j++) {
        int l = pick(n + 1), r = pick(n + 1);
        if (l > r) std::swap(l, r);
        int op = pick(5);
        if (op < 2) {
            bool rev = op == 1;
            t.sort(l, r, rev);
            std::sort(order.begin() + l, order.begin() + r, [&](int a, int b) {
                return (std::tie(keys[a], a) < std::tie(keys[b], b)) != rev && a != b;
            });
        } else if (op == 2 && n) {
            int i = pick(n), x = order[i];
            keys[x] = pick(8);
            v[x] = {pick(8), pick(10)};
            t.set(i, keys[x], v[x]);
        } else {
            int x = pick(55), val = x;
            for (int i = l; i < r; i++)
                val = v[order[i]](val);
            assert(t.prod(l, r)(x) == val);
        }
        if (n) {
            int i = pick(n), id = order[i];
            assert(t.get(i) == std::make_pair(keys[id], v[id]));
        }
    }
}
void dynamic(int n) {
    using A = cp::AffineSumAction<>;
    cp::DynamicLazySegTree<A> t(-32, n - 32);
    std::vector<long long> a(n);
    for (int j = 0; j < 350; j++) {
        int l = pick(n + 1), r = pick(n + 1);
        if (l > r) std::swap(l, r);
        if (pick(2)) {
            A::F f{pick(3) - 1, pick(17) - 8};
            t.apply(l - 32, r - 32, f);
            for (int i = l; i < r; i++)
                a[i] = a[i] * f.a + f.b;
        } else {
            int before = t.node_count();
            auto s = t.prod(l - 32, r - 32);
            assert(s.len == r - l && s.sum == std::accumulate(a.begin() + l, a.begin() + r, 0LL));
            assert(before == t.node_count());
        }
    }
}
void plane() {
    cp::RectangleAddSum<> t;
    std::vector<std::array<int, 5>> changes, queries;
    for (int i = 0; i < 90; i++) {
        int l = pick(25) - 13, d = pick(25) - 13, r = l + pick(12), u = d + pick(12),
            w = pick(17) - 8;
        if (pick(2)) {
            t.add(l, r, d, u, w);
            changes.push_back({l, r, d, u, w});
        } else {
            t.add_query(l, r, d, u);
            queries.push_back({l, r, d, u, 0});
        }
    }
    auto ans = t.solve();
    assert(t.solve() == ans);
    for (int i = 0; i < int(queries.size()); i++) {
        auto [l, r, d, u, _] = queries[i];
        long long want = 0;
        for (auto [a, b, c, e, w] : changes)
            want += w * std::max(0, std::min(r, b) - std::max(l, a)) *
                    std::max(0, std::min(u, e) - std::max(d, c));
        assert(ans[i] == want);
    }
}
void constraints(int n) {
    std::vector<int> potential(n), label(n);
    std::iota(label.begin(), label.end(), 0);
    for (int &x : potential)
        x = pick(100);
    cp::RollbackWeightedDSU<> d(n);
    for (int j = 0; j < 160; j++) {
        int s = d.snapshot();
        auto old = label;
        for (int i = 0; i < 4; i++) {
            int x = pick(n), y = pick(n), a = label[x], b = label[y];
            bool ok = d.merge(x, y, potential[y] - potential[x]);
            assert(ok);
            std::replace(label.begin(), label.end(), a, b);
        }
        int saved = d.snapshot();
        d.merge(0, 0, 1);
        int bad = d.snapshot();
        d.merge(0, 0, 2);
        d.rollback(bad);
        assert(!d.valid());
        d.rollback(saved);
        assert(d.valid());
        if (pick(2)) {
            d.rollback(s);
            label = old;
        }
        int x = pick(n), y = pick(n);
        auto z = d.diff(x, y);
        assert(bool(z) == (label[x] == label[y]));
        if (z) assert(*z == potential[y] - potential[x]);
    }
}
void dp(int n) {
    using M = cp::MaxPlus<2>;
    auto leaf = [](int x) {
        auto m = M::zero();
        m[0][0] = m[1][0] = 0;
        m[0][1] = x;
        return m;
    };
    std::vector<int> a(n);
    cp::SegTree<M> t(std::vector<M::S>(n, leaf(0)));
    for (int j = 0; j < 200; j++) {
        int k = pick(n);
        a[k] = pick(40) - 20;
        t.set(k, leaf(a[k]));
        long long x = 0, y = 0;
        for (int v : a) {
            auto z = std::max(x, y + v);
            y = x;
            x = z;
        }
        auto m = t.all_prod();
        assert(std::max(m[0][0], m[0][1]) == x);
    }
}
int main() {
    using Small = cp::AffineSumAction<int>;
    cp::DynamicLazySegTree<Small> small(1, 5);
    small.apply(1, 5, Small::assign(3));
    assert(small.all_prod().sum == 12);
    for (int n = 0; n < 60; ++n) {
        ordered(n);
        dynamic(n);
        plane();
        if (n) {
            constraints(n);
            dp(n);
        }
    }
    using A = cp::AffineSumAction<>;
    constexpr long long N = 1000000000000LL;
    cp::DynamicLazySegTree<A> t(-N, N);
    t.apply(-N, N, A::assign(2));
    assert(t.prod(-1, 1).sum == 4 && t.node_count() == 1);
    t.apply(-3, 5, A::add(4));
    assert(t.all_prod().sum == 4 * N + 32 && t.get(5).sum == 2);
    cp::DynamicLazySegTree<cp::FlipInversions> f(0, 10);
    f.apply(0, 4, true);
    assert(f.all_prod().inv == 24);
    cp::TimeSegmentTree<int> time(3);
    time.add(0, 2, 1);
    time.add(1, 3, 2);
    cp::RollbackWeightedDSU<> d(2);
    time.run(
        d, [](auto &s, int v) { s.merge(0, 1, v); },
        [](const auto &s, int i) { assert(s.valid() == (i != 1)); });
    assert(!d.diff(0, 1));
}
