#include "tests/seed.hpp"
#include "snippets/persistent_dynamic_segtree.hpp"
#include "snippets/persistent_unionfind.hpp"
#include "snippets/actions.hpp"
#include "snippets/monoid.hpp"
#include <random>
#include <string>

int main() {
    using namespace cp;
    PersistentArray<std::string> a(8, "initial");
    int first = a.set_pair(0, 7, "right", 6, "left");
    // [6,8) 两叶共用三个内部节点。
    assert(a.node_count() == 5 && a.get(first, 6) == "left" && a.get(first, 7) == "right");
    int next = a.set_pair(first, 6, "one", 6, "two");
    assert(a.get(next, 6) == "two" && a.get(0, 6) == "initial" && a.get(next, 7) == "right");
    int before = a.node_count(), id = a.fork(first);
    assert(a.get(id, 6) == "left" && a.node_count() == before);
    PersistentUnionFind d(8);
    int u = d.unite(0, 6, 7);
    assert(d.node_count() == 5);
    int v = d.unite(u, 7, 6);
    assert(v == u + 1 && d.node_count() == 5 && d.groups(v) == 7 && d.groups(0) == 8);

    using A = IndexedAffineAction<>;
    std::mt19937 rng(test_seed(66321));
    for (int n = 1; n <= 33; ++n) {
        int base = -n / 2;
        PersistentLazySegTree<A> t(base, base + n);
        std::vector<std::vector<long long>> all(1, std::vector<long long>(n));
        for (int k = 1; k <= 500; ++k) {
            int dst = rng() % k, src = rng() % k, l = rng() % (n + 1), r = rng() % (n + 1);
            if (l > r) std::swap(l, r);
            if (k % 6 == 0) {
                l = 0;
                r = n;
            }
            auto b = all[dst];
            int newv;
            if (k % 5 == 0) {
                int i = rng() % n;
                b[i] = int(rng() % 99) - 40;
                newv = t.set(dst, base + i, A::leaf(base + i, b[i]));
            } else if (k % 3 == 1) {
                newv = t.copy_range(dst, src, base + l, base + r);
                std::copy(all[src].begin() + l, all[src].begin() + r, b.begin() + l);
            } else {
                A::F f{int(rng() % 3) - 1, int(rng() % 5) - 2, int(rng() % 17) - 8};
                newv = t.apply(dst, base + l, base + r, f);
                for (int i = l; i < r; ++i)
                    b[i] = f.mul * b[i] + f.slope * (base + i) + f.bias;
            }
            assert(newv == k && t.versions() == k + 1);
            all.push_back(b);
            int cnt = t.node_count();
            for (int check : {dst, src, k}) {
                auto &vals = all[check];
                int i = rng() % n;
                assert(t.get(check, base + i).sum == vals[i]);
                assert(t.prod(check, base + l, base + r).sum ==
                       std::accumulate(vals.begin() + l, vals.begin() + r, 0LL));
                assert(t.prod(check, base, base + n).sum ==
                       std::accumulate(vals.begin(), vals.end(), 0LL));
            }
            assert(cnt == t.node_count());
        }
        int cnt = t.node_count();
        t.fork(1);
        t.apply(1, base, base + n, A::id());
        t.copy_range(1, 2, base, base + n);
        assert(cnt == t.node_count());
    }
    // 有序聚合：交换左右函数会改变答案。此规则没有 initial。
    using M = AffineMonoid<>;
    using B = AssignAction<M>;
    PersistentLazySegTree<B> f(std::vector<B::S>(4, B::leaf(M::e())));
    int x = f.apply(0, 0, 4, M::S{2, 1}), y = f.apply(0, 0, 4, M::S{3, 4});
    int z = f.copy_range(x, y, 1, 3);
    assert(f.prod(z, 0, 4).value(1) == 87);
    assert(f.prod(x, 0, 4).value(1) == 31);
    using Rule = ModAffineSumAction<>;
    std::vector<Rule::S> leaves;
    for (int i = 1; i <= 8; ++i)
        leaves.push_back(Rule::leaf(i));
    PersistentLazySegTree<Rule> lab(leaves);
    int left = lab.apply(0, 0, 8, Rule::add(4)), right = lab.apply(0, 0, 8, Rule::multiply(2));
    for (int src : {0, right}) {
        int nodes = lab.node_count();
        int id = lab.copy_range(left, src, 2, 6);
        assert(lab.node_count() - nodes == (src ? 7 : 5));
        assert(lab.prod(id, 0, 8).sum == (src ? 70 : 52));
    }
    PersistentLazySegTree<> empty(0);
    assert(empty.sum(empty.add(0, 0, 0, 5), 0, 0) == 0);
}
