#pragma once
#include <vector>
#include <cassert>
#include <utility>

// 等步长子序列区间和 · 建表 O(n)，查询 O(1)
// 步长 d 为正。sum(k,l,r) 统计 [l,r) 中 i mod d=k 的项，0≤k<d，下标从 0 开始。
namespace cp {
template <class T> class StepSum {
    std::vector<T> a;
    int d;

  public:
    StepSum(std::vector<T> v, int step) : a(std::move(v)), d(step) {
        assert(d > 0);
        for (int i = d; i < int(a.size()); ++i)
            a[i] += a[i - d];
    }
    T sum(int k, int l, int r) const {
        assert(0 <= k && k < d && 0 <= l && l <= r && r <= int(a.size()));
        auto prefix = [&](int i) { return i <= k ? T{} : a[k + (i - 1 - k) / d * d]; };
        return prefix(r) - prefix(l);
    }
};
} // namespace cp
