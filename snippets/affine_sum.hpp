#pragma once
#include "lazy_segtree.hpp"
#include "actions.hpp"
#include <cassert>
#include <vector>

// CUT begin
namespace cp {

// 区间仿射与求和 · O(log n) · CP DS
// apply(l,r,a,b) 作用于 [l,r)，默认模数 998244353，可通过模板参数指定其他模数。
// cp::AffineSum<> s({1, 2, 3});
// s.apply(0, 3, 1, 3);
// s.apply(1, 3, 2, 0);
// assert(s.sum(0, 2) == 14);
template <int MOD = 998244353> class AffineSum {
    using T = long long;
    using A = ModAffineSumAction<MOD>;
    LazySegTree<A> t;
    static int norm(T x) { return int((x % MOD + MOD) % MOD); }

  public:
    explicit AffineSum(const std::vector<T> &v)
        : t(make_lazy_segtree<A>(v, [](T x) { return A::leaf(norm(x)); })) {}
    void apply(int l, int r, T a, T b) { t.apply(l, r, {norm(a), norm(b)}); }
    T sum(int l, int r) { return t.prod(l, r).sum; }
};

} // namespace cp
