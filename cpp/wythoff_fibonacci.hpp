#pragma once
#include <cmath>
#include <cstdint>
#include <utility>

namespace cpgame {

// Precision-safe Wythoff P-state check for 64-bit integers.
inline bool is_wythoff_losing(long long a, long long b) {
    if (a > b) std::swap(a, b);
    long long k = b - a;
    static const long double PHI = (1.0L + std::sqrt(5.0L)) / 2.0L;
    long long expected_a = static_cast<long long>(PHI * static_cast<long double>(k));
    for (long long dk = -1; dk <= 1; ++dk) {
        if (expected_a + dk == a) {
            __int128 lhs = static_cast<__int128>(2) * a - k;
            __int128 rhs = static_cast<__int128>(2) * a + 2 - k;
            __int128 five_k2 = static_cast<__int128>(5) * k * k;
            if ((lhs < 0 || lhs * lhs < five_k2) && rhs > 0 && five_k2 < rhs * rhs) {
                return true;
            }
        }
    }
    return false;
}

// k-Wythoff: simultaneous removal allowed when |dx - dy| < K
inline bool is_k_wythoff_losing(long long a, long long b, long long K) {
    if (a > b) std::swap(a, b);
    if ((b - a) % K != 0) return false;
    long long m = (b - a) / K;
    long double alpha = (2.0L - K + std::sqrt(static_cast<long double>(K) * K + 4.0L)) * 0.5L;
    long long expected_a = static_cast<long long>(alpha * static_cast<long double>(m));
    return expected_a == a;
}

// Fibonacci Nim: returns smallest winning first move, or 0 if losing (n is Fibonacci)
inline long long fibonacci_nim_winning_move(long long n) {
    long long f1 = 1, f2 = 2;
    while (f2 <= n) {
        long long nxt = f1 + f2;
        f1 = f2;
        f2 = nxt;
    }
    long long last_taken = 0;
    long long orig = n;
    while (n > 0) {
        if (f1 <= n) {
            n -= f1;
            last_taken = f1;
        }
        long long prev = f2 - f1;
        f2 = f1;
        f1 = prev;
    }
    return (last_taken == orig) ? 0 : last_taken;
}

} // namespace cpgame
