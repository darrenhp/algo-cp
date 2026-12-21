#pragma once
#include "segtree.hpp"
#include "monoid.hpp"
#include <algorithm>
#include <cassert>
#include <vector>

// CUT begin
namespace cp {

// 动态最大子段和 · O(log n) · CP DS
// best(l,r) 要求非空 [l,r)。答案允许为负，区间和需在 long long 内。
// cp::MaxSubarray s({-4, -1, 2, 3});
// assert(s.best(0, 2) == -1);
// s.set(1, 4);
// assert(s.best(0, 4) == 9);
class MaxSubarray {
    using M = MaxSubarrayMonoid<>;
    SegTree<M> t;

  public:
    explicit MaxSubarray(const std::vector<long long> &a) : t(make_segtree<M>(a)) {}
    void set(int i, long long x) { t.set(i, M::leaf(x)); }
    long long best(int l, int r) const {
        assert(l < r);
        return t.prod(l, r).best;
    }
};

} // namespace cp
