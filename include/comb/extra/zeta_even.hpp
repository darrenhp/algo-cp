#pragma once
#include <cassert>
#include "../series.hpp"

// 偶数点 ζ 函数的有理系数 · O(n log n)
// 下标从 0 到 n，仅正偶数位置存放系数，其他位置填 0。要求 n+1 小于质数模数。
namespace cp {
template <class M = mint> FPS<M> zeta_even(int n) {
    assert(n >= 0);
    auto b = Series<M>::bernoulli(n);
    M c = 2;
    b[0] = 0;
    for (int i = 1; i <= n; ++i)
        if (i % 2)
            b[i] = 0;
        else {
            b[i] *= c * M::ifac(i);
            c *= -4;
        }
    return b;
}
} // namespace cp
