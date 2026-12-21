#pragma once
#include "persistent_lazy_segtree.hpp"
#include "actions.hpp"
#include <vector>

// CUT begin
namespace cp {

// 可持久化仿射变换与同下标区间复制，O(log n) 时间与新增空间。版本 0 为初始数组。
// cp::PersistentAffine<> t({1, 2, 3});
// int a = t.apply(0, 0, 3, 2, 1);
// int b = t.copy(a, 0, 1, 3);
// assert(t.sum(b, 0, 3) == 8 && t.sum(a, 0, 3) == 15);
template <int MOD = 998244353> class PersistentAffine {
    using A = ModAffineSumAction<MOD>;
    using S = typename A::S;
    PersistentLazySegTree<A> t;
    static int norm(long long x) { return int((x % MOD + MOD) % MOD); }
    static std::vector<S> leaves(const std::vector<int> &v) {
        std::vector<S> result;
        result.reserve(v.size());
        for (int x : v)
            result.push_back(A::leaf(norm(x)));
        return result;
    }

  public:
    explicit PersistentAffine(const std::vector<int> &v) : t(leaves(v)) {}
    int apply(int v, int l, int r, long long a, long long b) {
        return t.apply(v, l, r, {norm(a), norm(b)});
    }
    int copy(int dst, int src, int l, int r) { return t.copy_range(dst, src, l, r); }
    int sum(int v, int l, int r) const { return t.prod(v, l, r).sum; }
};
} // namespace cp
