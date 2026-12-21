#pragma once
#include "fenwick.hpp"
#include "parallel_first_true.hpp"
#include <algorithm>
#include <cassert>
#include <numeric>
#include <vector>

// 区间 [l,r) 从 0 开始，重复值分别计数，排名要求 0 ≤ k < r-l。
namespace cp {

// 整体二分求排名 · O((n+q) log² n) ·
// 参考并致谢 hitonanode/cplib-cpp/data_structure/range_kth_smallest_offline.hpp
// 返回原数组下标，需再取值。
// std::vector<int> a{4, 1, 2};
// cp::RangeKthSmallest s(a);
// s.add_query(0, 3, 1);
// assert(a[s.solve()[0]] == 2);
// 参考 https://judge.yosupo.jp/problem/range_kth_smallest
// 复杂度 O((N + Q) log² N)
struct RangeKthSmallest {
    int N;
    std::vector<int> idx;
    std::vector<int> QL, QR, QK;
    template <typename T> RangeKthSmallest(const std::vector<T> &A) : N(A.size()) {
        idx.resize(N);
        std::ranges::iota(idx, 0);
        std::ranges::sort(idx, [&](int l, int r) { return A[l] < A[r]; });
    }

    void add_query(int l, int r, int k) {
        assert(l >= 0 and l <= r and r <= N);
        assert(0 <= k && k < r - l);
        QL.push_back(l);
        QR.push_back(r);
        QK.push_back(k);
    }

    std::vector<int> _ret_arg;
    std::vector<int> solve() {
        Fenwick<int> bit(N);
        _ret_arg = parallel_first_true(
            N, QL.size(), [&] { bit.reset(); }, [&](int i) { bit.add(idx[i], 1); },
            [&](int q) { return bit.sum(QL[q], QR[q]) > QK[q]; });
        // 首次超过 k 的前缀长度 t 对应第 t-1 个激活的原下标。
        for (int &t : _ret_arg)
            t = idx[t - 1];
        return _ret_arg;
    }
};

}
