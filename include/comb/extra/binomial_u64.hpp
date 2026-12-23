#pragma once
#include <cassert>
#include <bit>
#include <cstdint>
#include <vector>
// 模 2⁶⁴ 的组合数 · 预处理 O(N)，单次 O(1)
// 先对上界 N 建表，查询 0≤n≤N，k 越界返回零。返回值为无符号整数。
namespace cp {
class BinomialU64 {
    using U = std::uint64_t;
    std::vector<U> odd, rev;
    static unsigned unit(unsigned x) { return x >> std::countr_zero(x); }

  public:
    explicit BinomialU64(int n) : odd(n + 1, 1), rev(n + 1, 1) {
        for (int i = 1; i <= n; i++)
            odd[i] = odd[i - 1] * unit(i);
        U x = 1;
        // 每次使 1−odd[n]·x 的有效零位数翻倍。
        for (int i = 0; i < 6; i++)
            x *= 2 - odd[n] * x;
        rev[n] = x;
        for (int i = n; i > 0; i--)
            rev[i - 1] = rev[i] * unit(i);
    }
    U C(int n, int k) const {
        assert(0 <= n && n < int(odd.size()));
        if (k < 0 || k > n)
            return 0;
        int e = std::popcount(unsigned(k)) + std::popcount(unsigned(n - k)) - std::popcount(unsigned(n));
        return odd[n] * rev[k] * rev[n - k] << e;
    }
};
} // namespace cp
