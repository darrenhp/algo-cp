#pragma once
#include <bit>
#include <cassert>
#include <utility>
#include <cstdint>

// Fibonacci 数列与快速倍增 · O(log n) 时间，O(1) 额外空间
// F(0)=0，F(1)=1。返回相邻两项，整数类型需保证中间结果不溢出。模数允许为合数。Pisano 周期接口按步枚举，仅适合小模数。
namespace cp {
template <class T> constexpr std::pair<T, T> fibonacci_pair(std::uint64_t n) {
    T a = 0, b = 1;
    for (int i = int(std::bit_width(n)) - 1; i >= 0; --i) {
        // 由 F(k),F(k+1) 同时计算 F(2k),F(2k+1)。
        T c = a * (b + (b - a)), d = a * a + b * b;
        if (n >> i & 1) {
            a = d;
            b = c + d;
        } else {
            a = c;
            b = d;
        }
    }
    return {a, b};
}
// L(0)=2，L(1)=1。与 Fibonacci 数列共用一次快速倍增。
template <class T> constexpr T lucas_number(std::uint64_t n) {
    auto [a, b] = fibonacci_pair<T>(n);
    return b + (b - a);
}
// 在前 limit 步中寻找模 m 的最小正周期，超出上限返回 0。时间 O(limit)。
inline long long pisano_period(int m, long long limit) {
    assert(m >= 1 && limit >= 0);
    long long a = 0, b = 1 % m;
    for (long long i = 0; i < limit; ++i) {
        long long c = (a + b) % m;
        a = b;
        b = c;
        if (a == 0 && b == 1 % m)
            return i + 1;
    }
    return 0;
}
} // namespace cp
