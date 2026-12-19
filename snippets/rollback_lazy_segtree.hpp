#pragma once
#include <cassert>
#include <cstddef>
#include <utility>
#include <vector>

// CUT begin
namespace cp {
// A 与 LazySegTree 使用相同作用规则。查询只携带祖先标记，不写历史。
// auto snap = t.snapshot();
// t.apply(l, r, f);
// t.rollback(snap);
template <class A> class RollbackLazySegTree {
    using S = typename A::S;
    using F = typename A::F;
    struct Node {
        S val = A::e();
        F tag = A::id();
    };
    int n;
    std::vector<Node> d;
    std::vector<std::pair<int, Node>> history;
    void build(int p, int l, int r, const std::vector<S> &a) {
        if (r - l == 1) {
            d[p].val = a[l];
            return;
        }
        int m = (l + r) / 2;
        build(p * 2, l, m, a);
        build(p * 2 + 1, m, r, a);
        d[p].val = A::op(d[p * 2].val, d[p * 2 + 1].val);
    }
    void update(int p, int l, int r, int a, int b, F f, F carry) {
        history.emplace_back(p, d[p]);
        auto &u = d[p];
        if (b <= l || r <= a || (a <= l && r <= b)) {
            if (a <= l && r <= b) carry = A::composition(f, carry);
            u.val = A::mapping(carry, u.val);
            u.tag = A::composition(carry, u.tag);
            return;
        }
        int m = (l + r) / 2;
        carry = A::composition(carry, u.tag);
        update(p * 2, l, m, a, b, f, carry);
        update(p * 2 + 1, m, r, a, b, f, carry);
        u = {A::op(d[p * 2].val, d[p * 2 + 1].val), A::id()};
    }
    S query(int p, int l, int r, int a, int b, F carry) const {
        if (b <= l || r <= a) return A::e();
        if (a <= l && r <= b) return A::mapping(carry, d[p].val);
        int m = (l + r) / 2;
        carry = A::composition(carry, d[p].tag);
        return A::op(query(p * 2, l, m, a, b, carry), query(p * 2 + 1, m, r, a, b, carry));
    }

  public:
    explicit RollbackLazySegTree(const std::vector<S> &a) : n(a.size()), d(4 * n + 1) {
        if (n) build(1, 0, n, a);
    }
    std::size_t snapshot() const { return history.size(); }
    void rollback(std::size_t k) {
        assert(k <= history.size());
        while (history.size() > k) {
            auto &[p, u] = history.back();
            d[p] = u;
            history.pop_back();
        }
    }
    void apply(int l, int r, F f) {
        assert(0 <= l && l <= r && r <= n);
        if (l < r) update(1, 0, n, l, r, f, A::id());
    }
    S prod(int l, int r) const {
        assert(0 <= l && l <= r && r <= n);
        return l == r ? A::e() : query(1, 0, n, l, r, A::id());
    }
    S all_prod() const { return n ? d[1].val : A::e(); }
};
} // namespace cp
