#pragma once
#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <limits>

// 三平方、四平方与三角数分解 · 最坏 O(n)，额外空间 O(1)
// 适合中小 n，三角数要求 8n+3 在 long long 内。返回非负根或三角数下标，三平方无解返回三个 −1。允许 0。
namespace cp {
inline std::array<long long, 3> three_squares(long long n) {
    assert(n >= 0);
    if (!n)
        return {};
    long long scale = 1;
    while (n % 4 == 0) {
        n /= 4;
        scale *= 2;
    }
    if (n % 8 == 7)
        return {-1, -1, -1};
    for (long long a = 0; a * a <= n / 3; ++a) {
        auto r = n - a * a;
        long long b = a, c = std::sqrt((long double)r);
        while ((__int128)(c + 1) * (c + 1) <= r)
            ++c;
        while (b <= c) {
            auto sum = __int128(b) * b + __int128(c) * c;
            if (sum == r)
                return {a * scale, b * scale, c * scale};
            if (sum < r)
                ++b;
            else
                --c;
        }
    }
    return {-1, -1, -1};
}
inline std::array<long long, 4> four_squares(long long n) {
    assert(n >= 0);
    long long t = n, d = 1;
    while (t && t % 4 == 0) {
        t /= 4;
        d *= 2;
    }
    if (t % 8 != 7)
        d = 0;
    auto [a, b, c] = three_squares(n - d * d);
    return {a, b, c, d};
}
inline std::array<long long, 3> three_triangular(long long n) {
    assert(n >= 0 && n <= (std::numeric_limits<long long>::max() - 3) / 8);
    auto a = three_squares(8 * n + 3);
    for (auto &x : a)
        x /= 2;
    return a;
}
} // namespace cp
