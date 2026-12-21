#pragma once
#include "segtree.hpp"
#include "monoid.hpp"
#include <cassert>
#include <numeric>
#include <vector>

// CUT begin
namespace cp {

// 差分树同时维护和与最大公约数，区间加与区间 GCD 均 O(log n)。
// cp::RangeAddGCD t({6, 9, 15});
// t.add(1, 3, 3);
// assert(t.gcd(0, 3) == 6);
class RangeAddGCD {
    using I = long long;
    using M = ProductMonoid<SumMonoid<I>, GcdMonoid<I>>;
    int n;
    SegTree<M> t;
    static M::S leaf(I x) { return {x, std::gcd(x, 0LL)}; }
    void update(int i, I d) { t.set(i, leaf(t.get(i).first + d)); }

  public:
    explicit RangeAddGCD(const std::vector<I> &a)
        : n(a.size()), t(make_segtree<M>(a, [prev = 0LL](I x) mutable {
              I delta = x - prev;
              prev = x;
              return leaf(delta);
          })) {}
    void add(int l, int r, I d) {
        assert(0 <= l && l <= r && r <= n);
        if (l == r) return;
        update(l, d);
        if (r < n) update(r, -d);
    }
    I get(int i) const {
        assert(0 <= i && i < n);
        return t.prod(0, i + 1).first;
    }
    I gcd(int l, int r) const {
        assert(0 <= l && l <= r && r <= n);
        if (l == r) return 0;
        return std::gcd(get(l), t.prod(l + 1, r).second);
    }
};

} // namespace cp
