#include "tests/seed.hpp"
#include "snippets/actions.hpp"
#include "snippets/binary_trie.hpp"
#include "snippets/disjoint_sparse_table.hpp"
#include "snippets/fenwick.hpp"
#include "snippets/lazy_segtree.hpp"
#include "snippets/monoid.hpp"
#include "snippets/range_assign_prod.hpp"
#include "snippets/range_parallel_unionfind.hpp"
#include "snippets/rollback_lazy_segtree.hpp"
#include "snippets/segtree.hpp"
#include "snippets/swag.hpp"
#include "snippets/time_segment_tree.hpp"
#include "snippets/top_k.hpp"
#include "snippets/undo_unionfind.hpp"
#include <algorithm>
#include <numeric>
#include <random>
#include <ranges>
#include <sstream>

std::mt19937 rng(test_seed(21003000));
int pick(int n) {
    return rng() % n;
}
void composition(int n) {
    using M = cp::AffineMonoid<>;
    std::vector<M::S> a(n);
    auto random = []() {
        return M::S{pick(20), pick(20)};
    };
    for (auto &x : a)
        x = random();
    cp::SegTree<M> seg(a);
    cp::RangeAssignProd<M> run(a);
    cp::DisjointSparseTable<M> st(a);
    cp::Swag<M> q;
    for (auto x : a)
        q.push(x);
    for (int l = 0; l < n; l++) {
        auto y = M::e();
        for (int r = l; r < n; r++) {
            y = M::op(y, a[r]);
            assert(st.prod(l, r + 1) == y);
        }
        assert(q.fold_all() == y && q.pop() == a[l]);
    }
    assert(q.fold_all() == M::e());
    for (int step = 0; step < 300; ++step) {
        int l = pick(n + 1), r = pick(n + 1);
        if (l > r) std::swap(l, r);
        if (pick(2)) {
            auto x = random();
            run.assign(l, r, x);
            for (int i = l; i < r; i++)
                seg.set(i, a[i] = x);
        } else {
            int x = pick(100), y = x;
            for (int i = l; i < r; i++)
                y = a[i](y);
            assert(seg.prod(l, r)(x) == y && run.prod(l, r)(x) == y);
        }
    }
}
void rollback(int n) {
    using A = cp::AffineSumAction<>;
    std::vector<long long> a(n);
    std::vector<A::S> v(n, A::leaf(0));
    cp::RollbackLazySegTree<A> r(v);
    cp::LazySegTree<A> t(v);
    for (int step = 0; step < 160; ++step) {
        int l = pick(n + 1), h = pick(n + 1);
        if (l > h) std::swap(l, h);
        auto s = r.snapshot();
        A::F f{pick(3) - 1, pick(13) - 6};
        r.apply(l, h, f);
        if (pick(3) == 0)
            r.rollback(s);
        else {
            t.apply(l, h, f);
            for (int i = l; i < h; i++)
                a[i] = a[i] * f.a + f.b;
        }
        auto snap = r.snapshot();
        for (int k = 0; k < 4; k++) {
            l = pick(n + 1);
            h = pick(n + 1);
            if (l > h) std::swap(l, h);
            long long ans = std::accumulate(a.begin() + l, a.begin() + h, 0LL);
            assert(r.prod(l, h).sum == ans && t.prod(l, h).sum == ans);
        }
        assert(r.snapshot() == snap);
    }
    r.rollback(0);
    assert(r.all_prod().sum == 0);
}
void parallel(int n) {
    cp::RangeParallelUnionFind d(n);
    std::vector<int> label(n), sizes(n, 1);
    std::iota(label.begin(), label.end(), 0);
    int groups = n;
    for (int j = 0; j < 60; j++) {
        int k = pick(n + 1), a = pick(n - k + 1), b = pick(n - k + 1), before = groups;
        for (int i = 0; i < k; ++i) {
            int x = label[a + i], y = label[b + i];
            if (x != y) {
                --groups;
                std::replace(label.begin(), label.end(), x, y);
            }
        }
        int merges = d.unite(a, b, k, [&](int x, int y) {
            sizes[x] += sizes[y];
            sizes[y] = 0;
        });
        assert(merges == before - groups && d.groups() == groups);
        for (int i = 0; i < n; i++) {
            assert(sizes[d.find(i)] == d.count(i) &&
                   d.count(i) == std::count(label.begin(), label.end(), label[i]));
            assert(d.same(i, 0) == (label[i] == label[0]));
        }
    }
}
void multiset_test() {
    cp::SmallestSum<int> t(0);
    cp::BinaryTrie<int> trie(5);
    std::vector<int> a;
    for (int j = 0; j < 1200; j++) {
        int x = pick(32);
        if (pick(2)) {
            t.insert(x);
            trie.insert(x);
            a.insert(std::lower_bound(a.begin(), a.end(), x), x);
        } else {
            auto it = std::find(a.begin(), a.end(), x);
            bool found = it != a.end();
            assert(t.erase(x) == found && trie.erase_one(x) == found);
            if (found) a.erase(it);
        }
        int k = pick(a.size() + 3);
        t.set_k(k);
        k = std::min(k, int(a.size()));
        assert(t.sum() == std::accumulate(a.begin(), a.begin() + k, 0LL));
        assert(t.sum_rest() == std::accumulate(a.begin() + k, a.end(), 0LL));
        assert(t.left_max() == (k ? std::optional(a[k - 1]) : std::nullopt));
        assert(t.right_min() == (k < int(a.size()) ? std::optional(a[k]) : std::nullopt));
        int y = pick(34);
        assert(trie.size() == int(a.size()));
        assert(trie.count_less_xor(x, y) ==
               std::count_if(a.begin(), a.end(), [&](int z) { return (z ^ x) < y; }));
    }
}
void range_inputs() {
    using M = cp::SumMonoid<int>;
    using A = cp::AffineSumAction<>;
    auto odd = std::views::iota(1, 8) | std::views::filter([](int x) { return x % 2 == 1; });
    auto lazy = cp::make_lazy_segtree<A>(odd);
    lazy.apply(1, 3, A::add(2));
    assert(lazy.all_prod().sum == 20);

    std::istringstream input("4 7 2");
    int prev = 0, calls = 0;
    auto diff = cp::make_segtree<M>(std::views::istream<int>(input), [&](int x) {
        ++calls;
        return x - std::exchange(prev, x);
    });
    assert(calls == 3 && diff.prod(0, 2) == 7 && diff.all_prod() == 2);

    struct Item {
        int value;
    };
    Item items[] = {{3}, {5}};
    auto t = cp::make_segtree<M>(items, &Item::value);
    assert(t.all_prod() == 8);
    auto empty = cp::make_lazy_segtree<A>(std::views::empty<int>);
    assert(empty.all_prod().len == 0);
}
// 没有默认构造函数和单位元，不能用补齐的空值参与合并。
struct Span {
    int l, r;
    Span(int l, int r) : l(l), r(r) {}
    static Span op(Span a, Span b) {
        assert(a.r == b.l);
        return {a.l, b.r};
    }
};
void cat_tree() {
    using Table = cp::disj_sparse_table<Span, Span::op>;
    for (int n : {1, 2, 3, 7, 8, 9, 31, 32, 33, 257}) {
        std::vector<Span> a;
        for (int i = 0; i < n; ++i)
            a.emplace_back(i, i + 1);
        Table t(a);
        for (int l = 0; l < n; ++l) {
            for (int r = l + 1; r <= n; ++r) {
                auto got = t.prod(l, r);
                assert(got.l == l && got.r == r);
            }
        }
    }
}
int main() {
    cat_tree();
    range_inputs();
    for (int n = 0; n <= 55; n++) {
        composition(n);
        rollback(n);
        parallel(n);
    }
    multiset_test();
    using M = cp::ProductMonoid<cp::SumMonoid<int>, cp::MaxMonoid<int>>;
    cp::MonoidBIT<M> t(3);
    t.apply(1, {2, 2});
    t.apply(2, {5, 5});
    assert(t.prefix(3) == M::S(7, 5));
    using R = cp::ReverseMonoid<cp::AffineMonoid<>>;
    assert(R::op({2, 1}, {3, 4})(5) == 39);
    cp::TimeSegmentTree<int> timeline(4);
    timeline.add(0, 3, 2);
    timeline.add(1, 2, 5);
    using A = cp::AffineSumAction<>;
    cp::RollbackLazySegTree<A> s(std::vector<A::S>(3, A::leaf(1)));
    timeline.run(
        s, [](auto &x, int y) { x.apply(1, 3, A::add(y)); },
        [](const auto &x, int i) {
            assert(x.all_prod().sum == (i == 1 ? 17 : i == 3 ? 3 : 7));
        });
    assert(s.snapshot() == 0);
    cp::UndoUnionFind d(6);
    timeline.run(
        d, [](auto &x, int y) { x.unite(0, y); },
        [](const auto &x, int i) { assert(x.same(0, 2) == (i < 3) && x.same(0, 5) == (i == 1)); });
    assert(!d.snapshot());
}
