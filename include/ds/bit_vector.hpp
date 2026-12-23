#pragma once
#include <bit>
#include <cassert>
#include <cstdint>
#include <vector>

// 静态位向量，修改完成后调用 build。rank 查询 [0,i)，O(1)，select 为 O(log n)。
// 参考并致谢 hitonanode/cplib-cpp/data_structure/wavelet_matrix.hpp
namespace cp {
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
        if (i == n)
            return count1();
        return count_cumsum[i / WSIZE] + std::popcount(bits[i / WSIZE] & ((1ULL << (i % WSIZE)) - 1));
    }

    // 第 k 个指定比特的位置，k 从 0 开始，越界返回 n。
    int select(bool b, int k) const {
        if (k < 0)
            return n;
        int l = 0, r = n;
        while (l < r) {
            int m = l + (r - l) / 2;
            if ((b ? rank1(m + 1) : rank0(m + 1)) > k)
                r = m;
            else
                l = m + 1;
        }
        return l;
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

} // namespace cp
