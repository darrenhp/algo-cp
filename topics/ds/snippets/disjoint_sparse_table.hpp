#pragma once
#include <algorithm>
#include <bit>
#include <cassert>
#include <vector>

// CUT begin
namespace cp {

// 猫树（不交稀疏表，Disjoint Sparse Table / DST） · O(1) 查询 · hitonanode/cplib-cpp/sparse_table/disjoint_sparse_table.hpp
// 查询非空 [l,r)，单点直接返回。预处理时间和空间 O(n log n)。
// cp::DisjointSparseTable<M> 使用 M::S 和 M::op。
// cp::disj_sparse_table<int,
//                       +[](int a, int b) {
//                           return a + b;
//                       }>
//     s({3, 5, 2});
// assert(s.prod(0, 3) == 10);
// Disjoint sparse table
// https://discuss.codechef.com/t/tutorial-disjoint-sparse-table/17404
// https://drken1215.hatenablog.com/entry/2018/09/08/162600
// Complexity: O(NlogN) for precalculation, O(1) per query
// - prod(l, r): return op(x_l, ..., x_{r - 1})
template <class S, S (*op)(S, S)> struct disj_sparse_table {
    int N = 0;
    unsigned sz = 1; // 最外层块长，仅用于分层，不补齐数组。
    std::vector<std::vector<S>> d;
    disj_sparse_table() = default;
    disj_sparse_table(const std::vector<S> &seq) : N(seq.size()), sz(std::bit_ceil(unsigned(N))) {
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
/*
MIT License

Copyright (c) 2019 Ryotaro Sato

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/

template <class M> using DisjointSparseTable = disj_sparse_table<typename M::S, M::op>;

} // namespace cp
