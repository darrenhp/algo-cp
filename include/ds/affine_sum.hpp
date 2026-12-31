#pragma once
#include "range_segtree.hpp"

namespace cp {
// @brief AffineSum · 取模懒线段树 · 区间加乘赋值与求和
// 下标从 0 开始，区间 [l,r)。默认模 998244353，初值和修改参数可以为负数。
// cp::AffineSum<> t(std::vector{1, 2, 3});
// t.add(0, 3, 3); t.mul(1, 3, 2); assert(t.sum(0, 2) == 14);
template <int Mod = 998244353> class AffineSum : public RangeSegTree<long long, Mod> {
    static_assert(Mod > 1);

  public:
    using RangeSegTree<long long, Mod>::RangeSegTree;
    // 对 [l,r) 内的每项执行 x ← a*x+b，与 affine(l,r,a,b) 等价。
    void apply(int l, int r, long long a, long long b) { this->affine(l, r, a, b); }
};
}
