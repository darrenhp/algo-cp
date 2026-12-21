#pragma once
#include <cassert>
#include <deque>
#include <limits>
#include <utility>
#include <vector>

// CUT begin
namespace cp {
// 持久化序列，根 0 表示空序列。按叶子数量平衡，旧根可以继续使用。
// cp::WeightBalancedTree<cp::SumMonoid<int>> t;
// int a = t.build({1, 2, 3}), b = t.insert(a, 1, 7);
// assert(t.prod(b, 0, 2) == 8 && t.size(a) == 3);
template <class M> class WeightBalancedTree {
    using S = typename M::S;
    struct Node {
        int l, r, n;
        S value;
    };
    std::deque<Node> pool{{0, 0, 0, M::e()}};
    int leaf(S x) {
        pool.push_back({0, 0, 1, x});
        return int(pool.size()) - 1;
    }
    int node(int a, int b) {
        assert(a && b && size(a) <= std::numeric_limits<int>::max() - size(b));
        assert(size(a) <= 3LL * size(b) && size(b) <= 3LL * size(a));
        pool.push_back({a, b, size(a) + size(b), M::op(pool[a].value, pool[b].value)});
        return int(pool.size()) - 1;
    }
    int balance(int a, int b) {
        if (size(a) > 3LL * size(b)) {
            int x = pool[a].l, y = pool[a].r;
            if (size(y) < 2LL * size(x)) return node(x, node(y, b));
            return node(node(x, pool[y].l), node(pool[y].r, b));
        }
        if (size(b) > 3LL * size(a)) {
            int x = pool[b].l, y = pool[b].r;
            if (size(x) < 2LL * size(y)) return node(node(a, x), y);
            return node(node(a, pool[x].l), node(pool[x].r, y));
        }
        return node(a, b);
    }
    int build(const std::vector<S> &a, int l, int r) {
        if (l == r) return 0;
        if (l + 1 == r) return leaf(a[l]);
        int m = l + (r - l) / 2;
        return node(build(a, l, m), build(a, m, r));
    }

  public:
    int size(int p) const { return pool[p].n; }
    int build(const std::vector<S> &v) { return build(v, 0, int(v.size())); }
    int concat(int a, int b) {
        if (!a || !b) return a ? a : b;
        if (size(a) > 3LL * size(b)) return balance(pool[a].l, concat(pool[a].r, b));
        if (size(b) > 3LL * size(a)) return balance(concat(a, pool[b].l), pool[b].r);
        return node(a, b);
    }
    std::pair<int, int> split(int p, int k) {
        assert(0 <= k && k <= size(p));
        if (!k) return {0, p};
        if (k == size(p)) return {p, 0};
        int a = pool[p].l, b = pool[p].r;
        if (k == size(a)) return {a, b};
        if (k < size(a)) {
            auto [x, y] = split(a, k);
            return {x, concat(y, b)};
        }
        auto [x, y] = split(b, k - size(a));
        return {concat(a, x), y};
    }
    int insert(int p, int i, S x) {
        auto [l, r] = split(p, i);
        return concat(concat(l, leaf(x)), r);
    }
    int erase(int p, int i) {
        assert(0 <= i && i < size(p));
        if (size(p) == 1) return 0;
        int a = pool[p].l, b = pool[p].r;
        if (i < size(a)) return concat(erase(a, i), b);
        return concat(a, erase(b, i - size(a)));
    }
    int set(int p, int i, S x) {
        assert(0 <= i && i < size(p));
        if (size(p) == 1) return leaf(x);
        int a = pool[p].l, b = pool[p].r;
        if (i < size(a)) return node(set(a, i, x), b);
        return node(a, set(b, i - size(a), x));
    }
    S prod(int p, int l, int r) const {
        assert(0 <= l && l <= r && r <= size(p));
        if (l == r) return M::e();
        if (!l && r == size(p)) return pool[p].value;
        int a = pool[p].l, b = pool[p].r, k = size(a);
        if (r <= k) return prod(a, l, r);
        if (l >= k) return prod(b, l - k, r - k);
        return M::op(prod(a, l, k), prod(b, 0, r - k));
    }
    S get(int p, int i) const {
        assert(0 <= i && i < size(p));
        return prod(p, i, i + 1);
    }
};
} // namespace cp
