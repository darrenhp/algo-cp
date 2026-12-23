#pragma once
#include <algorithm>
#include <array>
#include <bit>
#include <cassert>
#include <cstdint>
#include <span>
#include <vector>
// 静态权重与位掩码点积 · 建表 O(2ᴮ ⌈n/B⌉)，查询 O(1+(r−l)/B)
// 下标 0 基，区间 [l,r)。掩码按低位在先的 uint64_t 数组传入，块大小 1≤B≤16。所有部分和须在 T 内。
namespace cp {
template <class T, int B = 8> class BitWeight {
    static_assert(0 < B && B <= 16);
    int n;
    std::vector<std::array<T, 1 << B>> s;

  public:
    explicit BitWeight(const std::vector<T> &a) : n(a.size()), s((n + B - 1) / B) {
        for (int i = 0; i < n; i += B)
            for (int m = 1; m < (1 << B); m++) {
                int j = i + std::countr_zero(unsigned(m));
                s[i / B][m] = s[i / B][m & (m - 1)] + (j < n ? a[j] : T{});
            }
    }
    T sum(const std::vector<std::uint64_t> &bits, int l, int r) const {
        assert(0 <= l && l <= r && r <= n && int(bits.size()) >= (n + 63) / 64);
        T ans{};
        for (int i = l / B * B; i < r; i += B) {
            int d = i % 64, b = i / 64;
            auto x = bits[b] >> d;
            if (d + B > 64 && b + 1 < int(bits.size()))
                x |= bits[b + 1] << (64 - d);
            int mask = (1 << std::min(r - i, B)) - (1 << std::max(0, l - i));
            ans += s[i / B][x & mask];
        }
        return ans;
    }
};
} // namespace cp
