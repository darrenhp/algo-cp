

#include <algorithm>
#include <bit>
#include <cassert>
#include <vector>

// CUT begin
namespace cp {

// 通用前缀树状数组 · O(log n) · CP DS
// op 须结合且可交换，e 为单位元。apply 是合并，prefix(r) 查 [0,r)。max_right 要求谓词先真后假。
// cp::MonoidBIT<M> 使用可交换幺半群的 S、op、e。
// cp::FenwickMonoid<int, [](int a, int b) { return (a > b ? a : b); },
//                   []() {
//                       return 0;
//                   }>
//     t(5);
// t.apply(1, 4);
// t.apply(1, 2);
// assert(t.prefix(3) == 4 && t.max_right([](int x) { return x < 4; }) == 1);
namespace detail {
// 统一用 0-based 块编号，r 是前缀长度。
template <class Visit> void fenwick_up(int i, int n, Visit visit) {
    for (; i < n; i |= i + 1)
        visit(i);
}
template <class Visit> void fenwick_down(int r, Visit visit) {
    for (; r; r &= r - 1)
        visit(r - 1);
}
} // namespace detail

template <class T, auto op, auto e> class FenwickMonoid {
  protected:
    int n;
    std::vector<T> bit;

  public:
    explicit FenwickMonoid(int n) : n(n), bit(n + 1, e()) {}
    explicit FenwickMonoid(const std::vector<T> &a) : FenwickMonoid(int(a.size())) {
        for (int i = 1; i <= n; ++i) {
            bit[i] = op(bit[i], a[i - 1]);
            int p = i + (i & -i);
            if (p <= n) bit[p] = op(bit[p], bit[i]);
        }
    }
    int size() const { return n; }
    void reset() { std::fill(bit.begin(), bit.end(), e()); }
    void apply(int i, T v) {
        assert(0 <= i && i < n);
        detail::fenwick_up(i, n, [&](int j) { bit[j + 1] = op(bit[j + 1], v); });
    }
    T prefix(int r) const {
        assert(0 <= r && r <= n);
        T ans = e();
        detail::fenwick_down(r, [&](int j) { ans = op(ans, bit[j + 1]); });
        return ans;
    }
    template <class Pred> int max_right(Pred f) const {
        int p = 0;
        T x = e();
        assert(f(x));
        for (int d = std::bit_floor(unsigned(n)); d; d >>= 1) {
            if (p + d <= n) {
                T y = op(x, bit[p + d]);
                if (f(y)) {
                    x = y;
                    p += d;
                }
            }
        }
        return p;
    }
};

template <class M> using MonoidBIT = FenwickMonoid<typename M::S, M::op, M::e>;

// 树状数组与前缀二分 · O(log n) · CP DS
// 下标和 k 从 0 开始，sum(l,r) 查 [l,r)。kth 要求频数非负，越界返回 n。
// cp::Fenwick<long long> f(4);
// f.add(0, 2);
// f.add(3, 1);
// assert(f.sum(0) == 0 && f.sum(0, 1) == 2);
// assert(f.kth(0) == 0 && f.kth(2) == 3 && f.kth(3) == 4);
namespace detail {
template <class T> T fenwick_add(T a, const T &b) {
    a += b;
    return a;
}
template <class T> T fenwick_zero() {
    return T{};
}
} // namespace detail

template <class T>
struct Fenwick : FenwickMonoid<T, detail::fenwick_add<T>, detail::fenwick_zero<T>> {
    using Base = FenwickMonoid<T, detail::fenwick_add<T>, detail::fenwick_zero<T>>;
    using Base::Base;
    using Base::bit;
    using Base::n;
    void add(int i, T x) { this->apply(i, x); }
    T sum(int r) const { return this->prefix(r); }
    T sum(int l, int r) const {
        assert(l <= r);
        return sum(r) - sum(l);
    }
    int kth(T k) const {
        if (k < T{}) return n;
        return this->max_right([&](const T &x) { return x <= k; });
    }
};

template <class T> Fenwick(const std::vector<T> &) -> Fenwick<T>;

} // namespace cp


#include <cassert>
#include <vector>

// CUT begin
namespace cp {

// 对每个询问求最小满足前缀长度 t ∈ [0,m]，无解为 m+1。
// 每轮 reset() 回到空前缀，apply(i) 追加第 i 个事件（从 0 开始）。
// check(q) 对前缀长度单调不降，不改变逻辑状态。额外空间 O(m+q)。
// int sum = 0, a[] = {2, 3}, need[] = {0, 3, 6};
// auto ans = cp::parallel_first_true(
//     2, 3, [&] { sum = 0; }, [&](int i) { sum += a[i]; }, [&](int j) { return sum >= need[j]; });
// assert((ans == std::vector<int>{0, 2, 3}));
template <class Reset, class Apply, class Check>
std::vector<int> parallel_first_true(int m, int q, Reset reset, Apply apply, Check check) {
    assert(m >= 0 && q >= 0);
    std::vector<int> lo(q, 0), hi(q, m + 1), head(m + 1, -1), next(q);
    while (true) {
        int last = -1;
        for (int i = 0; i < q; ++i) {
            if (lo[i] == hi[i]) continue;
            int mid = lo[i] + (hi[i] - lo[i]) / 2;
            next[i] = head[mid];
            head[mid] = i;
            if (mid > last) last = mid;
        }
        if (last < 0) return lo;
        reset();
        for (int t = 0; t <= last; ++t) {
            if (t) apply(t - 1);
            for (int i = head[t]; i != -1; i = next[i]) {
                if (check(i))
                    hi[i] = t;
                else
                    lo[i] = t + 1;
            }
            head[t] = -1;
        }
    }
}

} // namespace cp

#include <algorithm>
#include <cassert>
#include <numeric>
#include <vector>

// CUT begin
namespace cp {

// 整体二分求排名 · O((n+q) log² n) ·
// hitonanode/cplib-cpp/data_structure/range_kth_smallest_offline.hpp k 从 0 开始，区间 [l,r)。solve
// 返回原数组下标，需再取值。
// std::vector<int> a{4, 1, 2};
// cp::range_kth_smallest s(a);
// s.add_query(0, 3, 1);
// assert(a[s.solve()[0]] == 2);
// Offline solver to find k-th smallest elements in continuous subsequences
// - Problem statement: <https://judge.yosupo.jp/problem/range_kth_smallest>
// - Complexity: O((N + Q) log² N)
struct range_kth_smallest {
    int N;
    std::vector<int> idx;
    std::vector<int> QL, QR, QK;
    template <typename T> range_kth_smallest(const std::vector<T> &A) : N(A.size()) {
        idx.resize(N);
        std::ranges::iota(idx, 0);
        std::ranges::sort(idx, [&](int l, int r) { return A[l] < A[r]; });
    }

    // Add a query to find (k + 1)-th smallest value in [l, r)
    void add_query(int l, int r, int k) {
        assert(l >= 0 and l <= r and r <= N);
        assert(0 <= k && k < r - l);
        QL.push_back(l);
        QR.push_back(r);
        QK.push_back(k);
    }

    // Solve all queries: ret[q] = (position of the K[q]-th smallest element in [L[q], R[q]))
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

} // namespace cp
