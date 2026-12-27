#ifndef CPG_TREE_SUM
#define CPG_TREE_SUM
#include "../detail/tree_ranges.hpp"
#include "../../ds/range_fenwick.hpp"
// 重链剖分 · O(log² n)
// 把路径拆成有序区间，支持路径与子树加和。
// 顶点从 0 开始编号。点路径含两端，剖分后的连续区间为 [l,r)。
namespace cp {
namespace detail {
struct FenwickRanges {
    using S = long long;
    using F = S;
    RangeFenwick<S> bit;
    static S identity() { return 0; }
    static S merge(S x, S y) { return x + y; }
    void build(const std::vector<S> &a) { bit = RangeFenwick<S>(a); }
    void apply(int l, int r, F x) { bit.add(l, r, x); }
    S prod(int l, int r, bool) const { return r == l + 1 ? bit.get(l) : bit.sum(l, r); }
    void set(int i, S x) { bit.set(i, x); }
};
}
using TreeSum = TreeRanges<detail::FenwickRanges>;
}
#endif
