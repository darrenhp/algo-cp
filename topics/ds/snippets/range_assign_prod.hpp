#pragma once
#include "segtree.hpp"
#include <cassert>
#include <iterator>
#include <map>
#include <vector>

// CUT begin
namespace cp {
// 任意幺半群的区间覆盖与有序聚合。每段只在左端点存整段的积。
// struct M {
//     using S = int;
//     static int op(int a, int b) { return a + b; }
//     static int e() { return 0; }
// };
// cp::RangeAssignProd<M> s({1, 2, 3});
// s.assign(0, 2, 4);
// assert(s.prod(0, 3) == 11);
template <class M> class RangeAssignProd {
    using S = typename M::S;
    int n;
    std::map<int, S> cuts;
    SegTree<M> tree;
    static S power(S x, int k) {
        S ans = M::e();
        for (; k; k >>= 1) {
            if (k & 1) ans = M::op(ans, x);
            if (k > 1) x = M::op(x, x);
        }
        return ans;
    }
    // 保留未覆盖的左右碎片。哨兵 n 只用于定位右端点。
    auto split(int i) {
        auto r = cuts.lower_bound(i);
        if (r->first == i) return r;
        auto l = std::prev(r);
        tree.set(l->first, power(l->second, i - l->first));
        tree.set(i, power(l->second, r->first - i));
        return cuts.emplace_hint(r, i, l->second);
    }

  public:
    explicit RangeAssignProd(const std::vector<S> &a) : n(a.size()), tree(a) {
        for (int i = 0; i < n; i++) {
            cuts.emplace_hint(cuts.end(), i, a[i]);
        }
        cuts.emplace_hint(cuts.end(), n, M::e());
    }
    void assign(int l, int r, S x) {
        assert(0 <= l && l <= r && r <= n);
        if (l == r) return;
        auto a = split(l), b = split(r);
        for (auto i = std::next(a); i != b;) {
            tree.set(i->first, M::e());
            i = cuts.erase(i);
        }
        a->second = x;
        tree.set(l, power(x, r - l));
    }
    S prod(int l, int r) const {
        assert(0 <= l && l <= r && r <= n);
        if (l == r) return M::e();
        auto a = cuts.upper_bound(l), b = std::prev(cuts.lower_bound(r));
        if (a->first >= r) return power(std::prev(a)->second, r - l);
        S x = power(std::prev(a)->second, a->first - l), y = power(b->second, r - b->first);
        return M::op(M::op(x, tree.prod(a->first, b->first)), y);
    }
};
} // namespace cp
