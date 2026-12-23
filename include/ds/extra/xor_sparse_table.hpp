#pragma once
#include <algorithm>
#include <bit>
#include <cassert>
#include <vector>
#include <utility>
#include "../monoid.hpp"

// 下标异或置换的静态区间积 · 预处理时间和空间 O(n log n)，查询 O(log n)
// n 为正的 2 的幂，mask 在 [0,n)，下标从 0 开始，查询 [l,r)，空区间返回 M::e()。
namespace cp {
template <class M> class XorSparseTable {
    using S = typename M::S;
    std::vector<std::vector<S>> t;

  public:
    explicit XorSparseTable(std::vector<S> a) {
        int n = a.size();
        assert(std::has_single_bit(unsigned(n)));
        t.push_back(std::move(a));
        for (int h = 1; h < n; h *= 2) {
            std::vector<S> b;
            b.reserve(n);
            for (int i = 0; i < n; ++i)
                b.push_back(M::op(t.back()[i], t.back()[i ^ h]));
            t.push_back(std::move(b));
        }
    }
    S prod(int l, int r, int mask) const {
        int n = t[0].size();
        assert(0 <= l && l <= r && r <= n && 0 <= mask && mask < n);
        S ans = M::e();
        while (l < r) {
            unsigned len = std::bit_floor(unsigned(r - l));
            if (l)
                len = std::min(len, unsigned(l & -l));
            ans = M::op(ans, t[std::countr_zero(len)][l ^ mask]);
            l += len;
        }
        return ans;
    }
};
} // namespace cp
