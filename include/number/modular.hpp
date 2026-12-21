#pragma once
#include <cassert>
#include <numeric>

namespace cp {
// 正模数，非负指数，使用宽乘法。
inline long long power_mod(long long a, long long n, long long m) {
    assert(n >= 0 && m > 0);
    a %= m;
    if (a < 0) a += m;
    long long ans = 1%m;
    for (; n; n >>= 1) {
        if (n & 1) ans = (__int128)ans*a%m;
        a = (__int128)a*a%m;
    }
    return ans;
}

// Legendre 公式。p 必须为素数。
inline long long factorial_order(long long n, long long p) {
    assert(n >= 0 && p > 1);
    long long order = 0;
    while (n) order += (n /= p);
    return order;
}

// 奇素数 p 整除 a-b，且不整除 a。求 v_p(a^n-b^n)。
inline int lift_exponent(long long a, long long b, long long n, long long p) {
    __int128 d = (__int128)a-b;
    assert(p > 2 && p%2 && d && d%p == 0 && a%p && n > 0);
    int ans = 0;
    while (d%p == 0) { ++ans; d /= p; }
    while (n%p == 0) { ++ans; n /= p; }
    return ans;
}

// 去掉 n! 中全部因子 p 后模 p。p 必须为素数。
inline long long unit_factorial(long long n, int p) {
    assert(n >= 0 && p >= 2);
    long long ans = 1;
    for (; n; n /= p) {
        if ((n/p)%2) ans = p-ans;
        for (int i = 2; i <= n%p; ++i) ans = ans*i%p;
    }
    return ans;
}
}
