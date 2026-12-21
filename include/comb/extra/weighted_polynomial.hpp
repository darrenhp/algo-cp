#pragma once
#include <cassert>
#include <cmath>
#include <vector>
#include "../interpolation.hpp"

// 指数乘多项式的有限和与形式极限 · O(d+log n)
// 把多项式采样值乘等比权重后求前缀，减去形式极限并消去指数因子，得到可插值的多项式。
// 输入 f(0) 到 f(d)，有限和覆盖 [0,n)。形式极限要求公比不为 1，阶乘需要可逆。
// 参考并致谢 hitonanode/cplib-cpp/formal_power_series/sum_of_exponential_times_polynomial.hpp
// 参考并致谢 hitonanode/cplib-cpp/formal_power_series/sum_of_exponential_times_polynomial_limit.hpp
namespace cp {
template <typename MODINT> MODINT exponential_sum_limit(MODINT r, std::vector<MODINT> init) {
    assert(r != 1);
    if (init.empty())
        return 0;
    if (init.size() == 1)
        return init[0] / (1 - r);
    auto &bs = init;
    const int d = int(bs.size()) - 1;
    MODINT rp = 1;
    for (int i = 1; i <= d; i++)
        rp *= r, bs[i] = bs[i] * rp + bs[i - 1];
    MODINT ret = 0;
    rp = 1;
    for (int i = 0; i <= d; i++) {
        ret += bs[d - i] * MODINT::C(d + 1, i) * rp;
        rp *= -r;
    }
    return ret / MODINT(1 - r).pow(d + 1);
};

template <typename MODINT>
MODINT exponential_sum(MODINT r, const std::vector<MODINT> &init, long long N) {
    if (N <= 0 || init.empty())
        return 0;
    if (r == 0)
        return init[0];
    if (init.size() == 1)
        return init[0] * (r == 1 ? MODINT(N) : (1 - r.pow(N)) / (1 - r));

    std::vector<MODINT> S(init.size() + 1);
    MODINT rp = 1;
    for (int i = 0; i < int(init.size()); i++) {
        S[i + 1] = S[i] + init[i] * rp;
        rp *= r;
    }
    if (N < (long long)S.size())
        return S[N];

    if (r == 1)
        return Interpolation<MODINT>::eval(S, N);

    const MODINT Sinf = exponential_sum_limit<MODINT>(r, init);
    MODINT rinv = r.inv(), rinvp = 1;
    for (int i = 0; i < int(S.size()); i++) {
        S[i] = (S[i] - Sinf) * rinvp;
        rinvp *= rinv;
    }
    return Interpolation<MODINT>::eval(S, N) * r.pow(N) + Sinf;
};
} // namespace cp
