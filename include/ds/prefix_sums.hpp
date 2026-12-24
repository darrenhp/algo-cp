#pragma once
#include <cassert>
#include <vector>

namespace cp {
// 静态前缀和。T 为累加类型，所有区间均从 0 开始、左闭右开。
template <class T = long long> struct PrefixSum {
    std::vector<T> p;
    template <class U> explicit PrefixSum(const std::vector<U> &a) : p(a.size() + 1) {
        for (int i = 0; i < int(a.size()); ++i)
            p[i + 1] = p[i] + a[i];
    }
    T sum(int l, int r) const {
        assert(0 <= l && l <= r && r < int(p.size()));
        return p[r] - p[l];
    }
};

template <class T = long long> struct PrefixSum2D {
    std::vector<std::vector<T>> p;
    template <class U>
    explicit PrefixSum2D(const std::vector<std::vector<U>> &a)
        : p(a.size() + 1, std::vector<T>(a.empty() ? 1 : a[0].size() + 1)) {
        for (int i = 0; i < int(a.size()); ++i) {
            assert(a[i].size() + 1 == p[0].size());
            T row{};
            for (int j = 0; j < int(a[i].size()); ++j) {
                row += a[i][j];
                p[i + 1][j + 1] = p[i][j + 1] + row;
            }
        }
    }
    // 行 [u,d)，列 [l,r)。空矩形返回 0。
    T sum(int u, int d, int l, int r) const {
        assert(0 <= u && u <= d && d < int(p.size()));
        assert(0 <= l && l <= r && r < int(p[0].size()));
        return (p[d][r] - p[u][r]) - (p[d][l] - p[u][l]);
    }
};

// 第 i 项为去掉下标 i 后的有序乘积，支持不可交换幺半群。总共 O(n) 次合并。
template <class M> auto all_except(const std::vector<typename M::S> &a) {
    int n = a.size();
    std::vector<typename M::S> ans(n, M::e());
    for (int i = 1; i < n; ++i)
        ans[i] = M::op(ans[i - 1], a[i - 1]);
    auto right = M::e();
    for (int i = n - 1; i >= 0; --i) {
        ans[i] = M::op(ans[i], right);
        right = M::op(a[i], right);
    }
    return ans;
}
} // namespace cp
