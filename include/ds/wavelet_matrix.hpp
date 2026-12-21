#pragma once
#include <algorithm>
#include <bit>
#include <cassert>
#include <cstdint>
#include <utility>
#include <vector>

// 数组模式下标从 0 开始，点集用原始横坐标 [xl,xr)，index_ 接口使用从 0 开始的离散下标。
namespace cp {

// 小波矩阵 · O(log n) 查询
// 参考并致谢 hitonanode/cplib-cpp/data_structure/wavelet_matrix.hpp
// k 从 0 开始，第 k 小、大及前驱后继返回 {是否存在, 值}。range_freq(l,r,y) 统计 [l,r) 中严格小于 y 的项。
// cp::WaveletMatrix<int> w(std::vector<int>{5, 1, 5, 2});
// assert(w.kth_smallest(1, 4, 1).second == 2 && w.range_freq(0, 4, 5) == 2);
template <class Int> class WaveletMatrix {

    class BitVector {
        static constexpr int WSIZE = 64;
        int n = 0;
        int cnt0 = 0;
        std::vector<uint64_t> bits;
        std::vector<int> count_cumsum;

      public:
        BitVector(int n_) : n(n_), cnt0(n_) {
            assert(n >= 0);
            bits.assign((n + WSIZE - 1) / WSIZE, 0);
        }

        int size() const { return n; }

        void set(int i) {
            assert(0 <= i and i < n);
            bits[i / WSIZE] |= (1ULL << (i % WSIZE));
        }

        void reset(int i) {
            assert(0 <= i and i < n);
            bits[i / WSIZE] &= ~(1ULL << (i % WSIZE));
        }

        void build() {
            cnt0 = n;
            for (int i = 0; i < (int)bits.size(); ++i)
                cnt0 -= std::popcount(bits[i]);
            count_cumsum.assign(bits.size(), 0);
            for (int i = 1; i < (int)bits.size(); ++i) {
                count_cumsum[i] = count_cumsum[i - 1] + std::popcount(bits[i - 1]);
            }
        }

        int count0() const { return cnt0; }

        int count1() const { return n - cnt0; }

        bool access(int i) const {
            assert(0 <= i and i < n);
            return bits[i / WSIZE] & (1ULL << (i % WSIZE));
        }

        // 前 i 位中 0 的个数
        int rank0(int i) const {
            assert(0 <= i and i <= n);
            return i - rank1(i);
        }

        // 前 i 位中 1 的个数
        int rank1(int i) const {
            assert(0 <= i and i <= n);
            if (i == n) return count1();
            return count_cumsum[i / WSIZE] +
                   std::popcount(bits[i / WSIZE] & ((1ULL << (i % WSIZE)) - 1));
        }

        int sorted_pos(int i) const { return access(i) ? (rank1(i) + count0()) : rank0(i); }

        template <class OStream> friend OStream &operator<<(OStream &os, const BitVector &bv) {
            os << "BitVector[" << bv.n << "]: ";
            for (int i = 0; i < bv.n; ++i) {
                os << (bv.bits[i / WSIZE] & (1ULL << (i % WSIZE)) ? '1' : '0');
            }
            os << " (cnt0: " << bv.cnt0 << ")";
            return os;
        }
    };

    std::vector<BitVector> bits;

    std::vector<std::pair<Int, Int>> points;
    std::vector<Int> distinct_ys;

    int to_index_x(Int x) const {
        return std::lower_bound(points.cbegin(), points.cend(), std::make_pair(x, Int{}),
                                [](const auto &l, const auto &r) { return l.first < r.first; }) -
               points.cbegin();
    }

    int to_index_y(Int y) const {
        return std::lower_bound(distinct_ys.cbegin(), distinct_ys.cend(), y) - distinct_ys.cbegin();
    }

    bool is_built() const { return !bits.empty(); }

  public:
    WaveletMatrix() = default;

    WaveletMatrix(const std::vector<Int> &ys) {
        for (int x = 0; x < (int)ys.size(); ++x) {
            add_point(x, ys[x]);
        }
        build();
    }

    void add_point(Int x, Int y) {
        assert(bits.empty());
        points.emplace_back(x, y);
        distinct_ys.emplace_back(y);
    }

    void build() {
        std::sort(points.begin(), points.end());
        points.erase(std::unique(points.begin(), points.end()), points.end());

        std::sort(distinct_ys.begin(), distinct_ys.end());
        distinct_ys.erase(std::unique(distinct_ys.begin(), distinct_ys.end()), distinct_ys.end());

        int d = 1;
        while ((1 << d) < (int)distinct_ys.size())
            ++d;
        bits.assign(d, BitVector(N()));

        std::vector<int> a;
        for (auto p : points)
            a.push_back(to_index_y(p.second));
        auto nxt = a;

        for (int d = D() - 1; d >= 0; --d) {
            for (int i = 0; i < N(); ++i) {
                if ((a[i] >> d) & 1) bits[d].set(i);
            }
            bits[d].build();

            for (int i = 0; i < N(); ++i)
                nxt[bits[d].sorted_pos(i)] = a[i];

            std::swap(a, nxt);
        }
    }

    int N() const { return points.size(); }

    int D() const { return bits.size(); }

    int index_access(int i) const {
        assert(0 <= i and i < N());
        assert(is_built());

        int ret = 0;
        for (int d = D() - 1; d >= 0; --d) {
            ret |= (int)bits[d].access(i) << d;
            i = bits[d].sorted_pos(i);
        }
        return ret;
    }

    Int access(int i) const {
        assert(0 <= i and i < N());
        assert(is_built());
        return distinct_ys.at(index_access(i));
    }

    void index_apply(int i, auto callback) const {
        assert(0 <= i and i < N());
        assert(is_built());

        for (int d = D() - 1; d >= 0; --d) {
            i = bits[d].sorted_pos(i);
            callback(d, i);
        }
    }

    void apply(Int x, Int y, auto callback) const {
        const int i = std::lower_bound(points.cbegin(), points.cend(), std::make_pair(x, y)) -
                      points.cbegin();
        assert(i < N() and points[i] == std::make_pair(x, y));
        index_apply(i, callback);
    }

    void index_prod(int l, int r, int yr, auto callback) const {
        assert(0 <= l and l <= r and r <= N());
        assert(0 <= yr and yr <= (int)distinct_ys.size());
        assert(is_built());

        if (yr & (1 << D())) {
            const int d = D() - 1;
            const int l0 = bits[d].rank0(l), r0 = bits[d].rank0(r);
            callback(d, l0, r0);
            const int l1 = bits[d].rank1(l) + bits[d].count0();
            const int r1 = bits[d].rank1(r) + bits[d].count0();
            callback(d, l1, r1);
            return;
        }

        for (int d = D() - 1; d >= 0; --d) {
            if (l == r) break;
            const int l0 = bits[d].rank0(l), r0 = bits[d].rank0(r);
            if ((yr >> d) & 1) {
                callback(d, l0, r0);
                // l = bits[d].rank1(l) + bits[d].count0();
                l += bits[d].count0() - l0;
                // r = bits[d].rank1(r) + bits[d].count0();
                r += bits[d].count0() - r0;
            } else {
                l = l0;
                r = r0;
            }
        }
    }

    void prod(Int xl, Int xr, Int yr, auto callback) const {
        index_prod(to_index_x(xl), to_index_x(xr), to_index_y(yr), callback);
    }

    int index_kth_smallest(int l, int r, int k) const {
        assert(0 <= l and l <= r and r <= N());
        assert(0 <= k and k < r - l);
        assert(is_built());

        int ret = 0;
        for (int d = D() - 1; d >= 0; --d) {
            const int l0 = bits[d].rank0(l), r0 = bits[d].rank0(r);
            if (k < r0 - l0) {
                l = l0;
                r = r0;
            } else {
                k -= r0 - l0;
                ret |= 1 << d;
                l = bits[d].rank1(l) + bits[d].count0();
                r = bits[d].rank1(r) + bits[d].count0();
            }
        }

        return ret;
    }

    int index_kth_largest(int l, int r, int k) const {
        assert(0 <= l and l <= r and r <= N());
        assert(0 <= k and k < r - l);
        return index_kth_smallest(l, r, (r - l - 1) - k);
    }

    // 统计 [l,r) 中严格小于上界的元素个数。
    int index_range_freq(int l, int r, int upper_bound) const {
        assert(0 <= l and l <= r and r <= N());
        assert(is_built());
        if (upper_bound <= 0) return 0;
        if (upper_bound >= (int)distinct_ys.size()) return r - l;

        int ret = 0;
        for (int d = D() - 1; d >= 0; --d) {
            const int l0 = bits[d].rank0(l), r0 = bits[d].rank0(r);
            if ((upper_bound >> d) & 1) {
                ret += r0 - l0;
                l = bits[d].rank1(l) + bits[d].count0();
                r = bits[d].rank1(r) + bits[d].count0();
            } else {
                l = l0;
                r = r0;
            }
        }

        return ret;
    }

    // 在 [xl,xr) 中查第 k 小的 y，从 0 开始，重复值分别计数。
    std::pair<bool, Int> kth_smallest(Int xl, Int xr, int k) const {
        const int l = to_index_x(xl), r = to_index_x(xr);
        if (k < 0 or k >= r - l) return {false, 0};
        return {true, distinct_ys.at(index_kth_smallest(l, r, k))};
    }

    // 在 [xl,xr) 中查第 k 大的 y，从 0 开始，重复值分别计数。
    std::pair<bool, Int> kth_largest(Int xl, Int xr, int k) const {
        const int l = to_index_x(xl), r = to_index_x(xr);
        if (k < 0 or k >= r - l) return {false, 0};
        return {true, distinct_ys.at(index_kth_largest(l, r, k))};
    }

    // 统计横坐标在 [xl,xr) 且纵坐标小于 yr 的点。
    int range_freq(Int xl, Int xr, Int yr) const {
        return index_range_freq(to_index_x(xl), to_index_x(xr), to_index_y(yr));
    }

    // 返回从 0 开始的离散排名，无解为 -1。在 [l,r) 中查找严格小于上界的最大值。
    int index_prev_value(int l, int r, int upper_bound) const {
        assert(0 <= l and l <= r and r <= N());
        assert(is_built());
        if (upper_bound <= 0) return -1;

        const int n = index_range_freq(l, r, upper_bound);
        if (n == 0) return -1;
        return index_kth_smallest(l, r, n - 1);
    }

    // 横坐标在 [xl,xr) 且小于 yr 的最大纵坐标。
    std::pair<bool, Int> prev_value(Int xl, Int xr, Int yr) const {
        const int l = to_index_x(xl), r = to_index_x(xr), ub = to_index_y(yr);
        const auto idx = index_prev_value(l, r, ub);
        if (idx == -1) return {false, 0};
        return {true, distinct_ys.at(idx)};
    }

    // 返回从 0 开始的离散排名，无解为 -1。在 [l,r) 中查找不小于下界的最小值。
    int index_next_value(int l, int r, int lower_bound) const {
        assert(0 <= l and l <= r and r <= N());
        assert(is_built());
        if (lower_bound >= (int)distinct_ys.size()) return -1;
        const int n = index_range_freq(l, r, lower_bound);
        if (n >= r - l) return -1;
        return index_kth_smallest(l, r, n);
    }

    // 横坐标在 [xl,xr) 且不小于 yl 的最小纵坐标。
    std::pair<bool, Int> next_value(Int l, Int r, Int yl) const {
        const int xl = to_index_x(l), xr = to_index_x(r), yl_idx = to_index_y(yl);
        const auto idx = index_next_value(xl, xr, yl_idx);
        if (idx == -1) return {false, 0};
        return {true, distinct_ys.at(idx)};
    }
};
/* 用法示例
WaveletMatrix<int> wm;

wm.build();
vector tmp(wm.D(), BIT<T>(wm.N()));
wm.apply(i, j, [&](int d, int idx) { tmp[d].add(idx, wx); });  // 单点加
T ret{};
wm.prod(l, r, u, [&](int d, int l0, int r0) { ret += tmp[d].sum(l0, r0); }); // 区间和
*/

}
