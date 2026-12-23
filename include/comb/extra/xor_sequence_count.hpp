#pragma once
#include <bit>
#include <cassert>
#include <cstdint>
#include "../modint.hpp"

// 指定异或和的有界序列计数 · O(log limit · log(n+1))
// n 和 limit 非负，空序列的异或是 0。使用奇质数模，要求 M 支持 pow 和除法。
namespace cp {
template <class M = mint> M xor_sequence_count(long long n, std::uint64_t limit, std::uint64_t x) {
    assert(n >= 0);
    if (!n)
        return M(x == 0);
    M ans = 0;
    while (limit) {
        auto h = std::bit_floor(limit);
        if (std::bit_floor(x) > h)
            break;
        bool high = x >= h;
        limit -= h;
        M a = M(h), b = M(limit);
        M total = ((a + b).pow(n) + (high ? -1 : 1) * (a - b).pow(n)) / 2;
        bool all = high == bool(n & 1);
        if (all)
            total -= b.pow(n);
        ans += total / a;
        if (!all)
            break;
        x &= h - 1;
    }
    return ans;
}
} // namespace cp
