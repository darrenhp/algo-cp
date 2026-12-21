#include "tests/seed.hpp"
#include "ds/actions.hpp"
#include "ds/lazy_segtree.hpp"
#include "ds/monoid.hpp"
#include "ds/treap.hpp"
#include "ds/range_mode.hpp"
#include "ds/rollback_li_chao.hpp"
#include "ds/time_segment_tree.hpp"
#include "ds/xor_segtree.hpp"
#include <algorithm>
#include <climits>
#include <map>
#include <random>

std::mt19937 gen(test_seed(31002100));
int pick(int n) {
    return gen() % n;
}
void sequence() {
    using A = cp::FlipInversions;
    std::vector<int> init(53);
    std::vector<A::S> data;
    for (int &x : init) {
        x = pick(2);
        data.push_back(A::leaf(x));
    }
    std::vector<cp::PersistentSequence<A>> trees;
    trees.emplace_back(data);
    std::vector<std::vector<int>> versions{init};
    for (int i = 1; i < 5000; i++) {
        int v = pick(5) ? i - 1 : pick(i);
        auto t = trees[v];
        auto a = versions[v];
        int n = a.size(), l = pick(n + 1), r = pick(n + 1);
        if (l > r) std::swap(l, r);
        int op = pick(5);
        if (!n || op == 0) {
            int x = pick(2);
            t.insert(l, A::leaf(x));
            a.insert(a.begin() + l, x);
        } else if (op == 1) {
            int j = pick(n);
            auto old = t.erase(j);
            assert(old.ones == a[j]);
            a.erase(a.begin() + j);
        } else if (op == 2) {
            t.reverse(l, r);
            std::reverse(a.begin() + l, a.begin() + r);
        } else if (op == 3) {
            t.apply(l, r, true);
            for (int j = l; j < r; ++j)
                a[j] ^= 1;
        } else {
            int j = pick(n);
            a[j] = pick(2);
            t.set(j, A::leaf(a[j]));
        }
        versions.push_back(a);
        trees.push_back(std::move(t));
        for (int h : {v, i, pick(i)}) {
            const auto &a = versions[h];
            const auto &t = trees[h];
            assert(t.size() == int(a.size()));
            int l = pick(t.size() + 1), r = pick(t.size() + 1);
            if (l > r) std::swap(l, r);
            int inv = 0, ones = 0;
            for (int j = l; j < r; j++) {
                if (a[j])
                    ones++;
                else
                    inv += ones;
            }
            auto z = t.prod(l, r);
            assert(z.inv == inv && z.ones == ones && z.zeros == r - l - ones);
            if (l < r) assert(t.get(l).ones == a[l]);
        }
    }
}
void permuted() {
    using M = cp::AffineMonoid<>;
    for (int n = 1; n <= 256; n *= 2) {
        std::vector<M::S> a(n);
        for (auto &x : a)
            x = {pick(9), pick(15)};
        for (int b = 1; b <= n; b *= 2) {
            cp::XorSegTree<M> t(a, b);
            for (int j = 0; j < 400; j++) {
                int l = pick(n + 1), r = pick(n + 1), m = pick(n);
                if (l > r) std::swap(l, r);
                int p = pick(n);
                a[p] = {pick(14), pick(16)};
                t.set(p, a[p]);
                int x = 3;
                for (int i = l; i < r; i++)
                    x = a[i ^ m](x);
                assert(t.prod(l, r, m)(3) == x);
            }
        }
    }
}
void mode() {
    for (int n = 1; n <= 130; n++) {
        std::vector<int> a(n);
        for (int &x : a)
            x = pick(n % 23 + 1) - 10;
        cp::RangeMode<int> t(a);
        for (int l = 0; l < n; l++) {
            std::map<int, int> freq;
            int best = 0;
            for (int r = l; r < n; r++) {
                best = std::max(best, ++freq[a[r]]);
                auto [x, c] = t.query(l, r + 1);
                assert(c == best && freq[x] == c);
            }
        }
    }
}
template <bool Max> void hull() {
    using I = long long;
    std::vector<I> xs{-9, -7, -2, -1, 0, 1, 2, 5, 9, 9, LLONG_MAX, LLONG_MIN};
    cp::RollbackLiChao<Max> t(xs);
    struct Line {
        I l, r, a, b;
        bool full;
    };
    std::vector<Line> lines;
    std::vector<int> snaps;
    for (int i = 0; i < 1300; i++) {
        if (!lines.empty() && pick(4) == 0) {
            int k = pick(lines.size());
            t.rollback(snaps[k]);
            lines.resize(k);
            snaps.resize(k);
        } else {
            int l = pick(18) - 9, r = pick(18) - 9;
            if (l > r) std::swap(l, r);
            I a = pick(23) - 11, b = pick(41) - 20;
            if (i % 117 == 0) a = LLONG_MIN;
            bool full = pick(3) == 1;
            snaps.push_back(t.snapshot());
            lines.push_back({l, r, a, b, full});
            if (full)
                t.add_line(a, b);
            else
                t.add_segment(l, r, a, b);
        }
        for (I x : xs) {
            std::optional<__int128> ans;
            for (auto [l, r, a, b, full] : lines) {
                if (full || (l <= x && x < r)) {
                    __int128 v = __int128(a) * x + b;
                    if (!ans || (Max ? v > *ans : v < *ans)) ans = v;
                }
            }
            auto [ok, value] = t.get(x);
            assert(ok == bool(ans) && (!ok || value == *ans));
        }
    }
    t.rollback(0);
    assert(!t.get(0).first);
    cp::TimeSegmentTree<int> time(4);
    time.add(0, 3, 5);
    time.add(1, 2, -3);
    time.run(
        t, [](auto &h, int a) { h.add_line(a, 0); },
        [](const auto &h, int i) {
            if (i == 3)
                assert(!h.get(1).first);
            else
                assert(h.get(1).first && h.get(1).second == (i == 1 && !Max ? -3 : 5));
        });
    assert(t.snapshot() == 0);
}
void actions() {
    using A = cp::AffineMinMaxAction<cp::MinMaxMonoid<long long>>;
    cp::PersistentSequence<A> t({A::leaf(-2), A::leaf(4), A::leaf(6)});
    auto old = t;
    t.apply(0, 3, A::multiply(-2));
    t.apply(0, 2, A::add(9));
    t.reverse(0, 3);
    assert(t.all_prod() == A::S(-12, 13) && old.all_prod() == A::S(-2, 6));
    using M = cp::MaxSubarrayMonoid<>;
    using B = cp::AssignAction<M>;
    cp::LazySegTree<B> u(std::vector<B::S>(8, B::leaf(M::leaf(1))));
    u.apply(1, 7, M::leaf(-3));
    u.apply(2, 5, M::leaf(4));
    assert(u.all_prod().value.best == 12);
    cp::XorSegTree<cp::XorMonoid<int>> x({1, 2, 3, 4});
    assert(x.prod(0, 2, 2) == 7);
}
int main() {
    sequence();
    permuted();
    mode();
    hull<true>();
    hull<false>();
    actions();
}
