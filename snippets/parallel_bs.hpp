#pragma once
#include <cassert>
#include <algorithm>
#include <vector>

// CUT begin
// 整体二分求排名 · O((n+q) log² n) · hitonanode/cplib-cpp/data_structure/range_kth_smallest_offline.hpp
// k 从 0 开始，区间 [l,r)。solve 返回原数组下标，需再取值。
// std::vector<int> a{4,1,2};
// range_kth_smallest s(a);
// s.add_query(0,3,1);
// assert(a[s.solve()[0]]==2);
// 0-indexed KthOfflineBIT (binary indexed tree / Fenwick tree) (i : [0, len))
template <class T> struct KthOfflineBIT {
    int n;
    std::vector<T> data;
    KthOfflineBIT(int len = 0) : n(len), data(len) {}
    void reset() { std::fill(data.begin(), data.end(), T(0)); }
    void add(int pos, T v) { // a[pos] += v
        pos++;
        while (pos > 0 and pos <= n) data[pos - 1] += v, pos += pos & -pos;
    }
    T sum(int k) const { // a[0] + ... + a[k - 1]
        T res = 0;
        while (k > 0) res += data[k - 1], k -= k & -k;
        return res;
    }

    T sum(int l, int r) const { return sum(r) - sum(l); } // a[l] + ... + a[r - 1]

    template <class OStream> friend OStream &operator<<(OStream &os, const KthOfflineBIT &bit) {
        T prv = 0;
        os << '[';
        for (int i = 1; i <= bit.n; i++) {
            T now = bit.sum(i);
            os << now - prv << ',', prv = now;
        }
        return os << ']';
    }
};
#include <algorithm>
#include <numeric>
#include <vector>

// Offline solver to find k-th smallest elements in continuous subsequences
// - Problem statement: <https://judge.yosupo.jp/problem/range_kth_smallest>
// - Complexity: O((N + Q) log² N)
struct range_kth_smallest {
    int N;
    std::vector<int> idx;
    std::vector<int> QL, QR, QK;
    template <typename T> range_kth_smallest(const std::vector<T> A) : N(A.size()) {
        idx.resize(N);
        std::iota(idx.begin(), idx.end(), 0);
        std::sort(idx.begin(), idx.end(), [&](int l, int r) { return A[l] < A[r]; });
    }

    // Add a query to find (k + 1)-th smallest value in [l, r)
    void add_query(int l, int r, int k) {
        assert(l >= 0 and l <= r and r <= N);
        assert(r - l > k);
        QL.push_back(l), QR.push_back(r), QK.push_back(k);
    }

    // Solve all queries: ret[q] = (position of the K[q]-th smallest element in [L[q], R[q]))
    std::vector<int> _ret_arg;
    std::vector<int> solve() {
        const int Q = QL.size();
        std::vector<int> lo(Q, 0), hi(Q, N);
        std::vector<std::vector<int>> vs(N);
        while (true) {
            bool stop = true;
            for (int q = 0; q < Q; q++) {
                if (lo[q] + 1 < hi[q]) {
                    stop = false;
                    vs[(lo[q] + hi[q]) / 2].emplace_back(q);
                }
            }
            if (stop) break;
            KthOfflineBIT<int> bit(N);
            for (int t = 0; t < N; t++) {
                for (auto q : vs[t])
                    (bit.sum(QR[q]) - bit.sum(QL[q]) <= QK[q] ? lo[q] : hi[q]) = t;
                bit.add(idx[t], 1);
                vs[t].clear();
            }
        }
        _ret_arg.resize(Q);
        for (int i = 0; i < Q; i++) _ret_arg[i] = idx[lo[i]];
        return _ret_arg;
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
