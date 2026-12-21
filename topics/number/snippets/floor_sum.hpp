#pragma once
#include <cassert>
#include <utility>

// CUT begin
namespace cp {
// Sum floor((a*i+b)/m) for 0 <= i < n. All partial sums must fit signed 128 bits.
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
} // namespace cp
