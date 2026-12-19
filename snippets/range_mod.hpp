#pragma once
#include "segtree.hpp"
#include "monoid.hpp"
#include <algorithm>
#include <cassert>
#include <vector>

// CUT begin
namespace cp {

// 非负数组，区间取模、区间和与单点赋值。每次真正取模至少将该数减半。
// cp::RangeModulo t({9, 4, 12});
// t.mod(0, 2, 5);
// assert(t.sum(0, 3) == 20);
class RangeModulo {
    using I = long long;
    using M = ProductMonoid<SumMonoid<I>, MaxMonoid<I>>;
    SegTree<M> t;
    static M::S leaf(I x) {
        assert(x >= 0);
        return {x, x};
    }

  public:
    explicit RangeModulo(const std::vector<I> &a) : t(make_segtree<M>(a, leaf)) {}
    void set(int i, I x) { t.set(i, leaf(x)); }
    void mod(int l, int r, I x) {
        assert(x > 0);
        if (t.prod(l, r).second < x) return;
        while (l < r) {
            l = t.max_right(l, [x](M::S s) { return s.second < x; });
            if (l >= r) break;
            set(l, t.get(l).first % x);
            ++l;
        }
    }
    I sum(int l, int r) const { return t.prod(l, r).first; }
};

} // namespace cp
