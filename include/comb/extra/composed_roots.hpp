#pragma once
#include "../fps.hpp"
#include <stdexcept>

// 多项式根的复合和与复合积 · D 为次数之积，O(D log D) 加输入读取
// 系数从低次到高次，常数多项式的根集为空。使用支持所需变换长度的质数模，D 小于模数。输出长度 D+1。
namespace cp {
namespace detail {
template <bool Sum, class M> FPS<M> composed_roots(const FPS<M> &a, const FPS<M> &b) {
    int n = a.deg(), m = b.deg();
    if (n < 0 || m < 0 || 1LL * n * m >= M::mod())
        throw std::invalid_argument("composed_roots");
    int d = n * m;
    if (!d)
        return {1};
    auto powers = [&](const FPS<M> &f, int degree) {
        auto p = (f.pre(degree + 1).rev() / f[degree]).log(d + 1);
        p[0] = degree;
        for (int i = 1; i <= d; ++i)
            p[i] *= -i;
        return p;
    };
    auto x = powers(a, n), y = powers(b, m);
    if constexpr (Sum) {
        M::reserve(d);
        for (int i = 0; i <= d; ++i) {
            x[i] *= M::ifac(i);
            y[i] *= M::ifac(i);
        }
        x = (x * y).pre(d + 1);
        for (int i = 1; i <= d; ++i)
            x[i] *= M::fac(i);
    } else
        for (int i = 1; i <= d; ++i)
            x[i] *= y[i];
    x[0] = 0;
    for (int i = 1; i <= d; ++i)
        x[i] /= M(-i);
    return x.exp(d + 1).rev();
}
} // namespace detail
template <class M> FPS<M> composed_sum(const FPS<M> &a, const FPS<M> &b) {
    return detail::composed_roots<true>(a, b);
}
template <class M> FPS<M> composed_product(const FPS<M> &a, const FPS<M> &b) {
    return detail::composed_roots<false>(a, b);
}
} // namespace cp
