#pragma once
#include <bit>
#include <cassert>
#include <random>
#include <vector>

// 集合包含区间加与单点查询 · 空间 O(2ⁿ)，单次最坏 O(2ⁿ)，随机基下固定操作期望 O((4/3)ⁿ)
// 集合用低 n 位表示，0≤n≤25，lo⊆hi，两端均包含。T 支持加减和零初始化。随机性只影响速度，可传种子复现。
namespace cp {
template <class T> class SubsetInterval {
    unsigned direct = 0, zero = 0, one = 0;
    std::vector<T> data;

  public:
    explicit SubsetInterval(int n, unsigned seed = std::random_device{}()) {
        assert(n >= 0 && n <= 25);
        data.resize(1u << n);
        std::mt19937 gen(seed);
        for (int i = 0; i < n; ++i) {
            int j = std::uniform_int_distribution<int>(0, 2)(gen);
            (j == 0 ? direct : j == 1 ? zero : one) |= 1u << i;
        }
    }
    void add(unsigned lo, unsigned hi, T value) {
        assert(!(lo & ~hi) && hi < data.size());
        // 三组基依次为 (0,1)、(任意,0)、(任意,1)。
        unsigned neg = (zero & lo) | (one & ~hi);
        unsigned bits = (direct & (lo ^ hi)) | neg;
        unsigned base = (direct & lo) | (zero & ~hi) | (one & lo);
        for (unsigned s = bits;; s = (s - 1) & bits) {
            if (std::popcount(s & neg) % 2)
                data[base | s] -= value;
            else
                data[base | s] += value;
            if (!s)
                break;
        }
    }
    T get(unsigned mask) const {
        assert(mask < data.size());
        T ans{};
        unsigned bits = (zero & ~mask) | (one & mask);
        for (unsigned s = bits;; s = (s - 1) & bits) {
            ans += data[(mask & direct) | s];
            if (!s)
                break;
        }
        return ans;
    }
};
} // namespace cp
