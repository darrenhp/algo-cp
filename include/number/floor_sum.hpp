#pragma once
#include <cassert>
#include <utility>

// 求 i 从 0 到 n−1 的 floor((a*i+b)/m) 之和。允许负系数，要求 m 为正。
namespace cp {
inline __int128 floor_sum(long long n, long long m, long long a, long long b) {
    assert(n >= 0 && m > 0);
    using I = __int128;
    I sum = 0;
    while (n) {
        auto extract = [m](long long &x) {
            long long r = x % m;
            if (r < 0) r += m;
            I q = (I(x) - r) / m;
            x = r;
            return q;
        };
        sum += extract(a) * (I(n) * (n - 1) / 2) + extract(b) * n;
        I height = I(a) * n + b;
        if (height < m) break;
        n = height / m;
        b = height % m;
        std::swap(a, m);
    }
    return sum;
}
}
