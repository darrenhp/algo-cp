#pragma once
#include <algorithm>
#include <bit>
#include <cassert>
#include <vector>

// 下标从 0 开始，区间 [l,r) 左闭右开。
namespace cp {

// 猫树（不交稀疏表，Disjoint Sparse Table / DST） · O(1) 查询
// 参考并致谢 hitonanode/cplib-cpp/sparse_table/disjoint_sparse_table.hpp
// 查询非空 [l,r)，单点直接返回。预处理时间和空间 O(n log n)。
// cp::DisjointSparseTable<M> 使用 M::S 和 M::op。
// cp::DisjointSparseTableBase<int,
// +[](int a, int b) {
// return a + b;
// }>
// s({3, 5, 2});
// assert(s.prod(0, 3) == 10);
// 参考 https://discuss.codechef.com/t/tutorial-disjoint-sparse-table/17404
// 参考 https://drken1215.hatenablog.com/entry/2018/09/08/162600
template <class S, S (*op)(S, S)> struct DisjointSparseTableBase {
    int N = 0;
    unsigned sz = 1; // 最外层块长，仅用于分层，不补齐数组。
    std::vector<std::vector<S>> d;
    DisjointSparseTableBase() = default;
    DisjointSparseTableBase(const std::vector<S> &seq) : N(seq.size()), sz(std::bit_ceil(unsigned(N))) {
        if (!N) return;
        d.push_back(seq);
        for (unsigned half = 2; half < sz; half *= 2) {
            auto &row = d.emplace_back(seq);
            for (unsigned mid = half; mid < unsigned(N); mid += 2 * half) {
                // 左半块从右往左积累后缀，右半块从左往右积累前缀。
                for (unsigned j = mid - 1; j > mid - half; --j)
                    row[j - 1] = op(seq[j - 1], row[j]);
                unsigned end = std::min(mid + half, unsigned(N));
                for (unsigned j = mid + 1; j < end; ++j)
                    row[j] = op(row[j - 1], seq[j]);
            }
        }
    }
    S prod(int l, int r) const {
        assert(0 <= l && l < r && r <= N);
        if (l + 1 == r) return d[0][l];
        int h = std::bit_width(unsigned(l ^ (r - 1))) - 1;
        return op(d[h][l], d[h][r - 1]);
    }
};

template <class M> using DisjointSparseTable = DisjointSparseTableBase<typename M::S, M::op>;

}
