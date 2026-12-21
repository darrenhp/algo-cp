#pragma once
#include <algorithm>
#include <cmath>
#include <vector>
#include "../ntt.hpp"

// 下降阶乘幂基与采样点平移 · O(n log n)
// 同除阶乘后，下降阶乘幂基在整数点的求值转化为与逆阶乘的卷积。
// 系数按次数升序，采样下标从 0 开始，阶乘必须可逆。
// 参考并致谢 hitonanode/cplib-cpp/formal_power_series/factorial_power.hpp
namespace cp {
template <class T> std::vector<T> factorial_to_ys(const std::vector<T> &as) {
    const int N = as.size();
    std::vector<T> exp(N, 1);
    for (int i = 1; i < N; i++)
        exp[i] = T::ifac(i);
    auto ys = NTT<T>::multiply(as, exp);
    ys.resize(N);
    for (int i = 0; i < N; i++)
        ys[i] *= T::fac(i);
    return ys;
}

template <class T> std::vector<T> ys_to_factorial(std::vector<T> ys) {
    const int N = ys.size();
    for (int i = 1; i < N; i++)
        ys[i] *= T::ifac(i);
    std::vector<T> expinv(N, 1);
    for (int i = 1; i < N; i++)
        expinv[i] = T::ifac(i) * (i % 2 ? -1 : 1);
    auto as = NTT<T>::multiply(ys, expinv);
    as.resize(N);
    return as;
}

template <class T> std::vector<T> shift_of_factorial(const std::vector<T> &as, T shift) {
    const int N = as.size();
    std::vector<T> b(N, 1), c(N, 1);
    for (int i = 1; i < N; i++)
        b[i] = b[i - 1] * (shift - i + 1) * T(i).inv();
    for (int i = 0; i < N; i++)
        c[i] = as[i] * T::fac(i);
    std::reverse(c.begin(), c.end());
    auto ret = NTT<T>::multiply(b, c);
    ret.resize(N);
    std::reverse(ret.begin(), ret.end());
    for (int i = 0; i < N; i++)
        ret[i] *= T::ifac(i);
    return ret;
}

template <class T> std::vector<T> shift_of_sampling_points(const std::vector<T> ys, T c, int width) {
    auto as = ys_to_factorial(ys);
    as = shift_of_factorial(as, c);
    as.resize(width);
    auto ret = factorial_to_ys(as);
    return ret;
}
} // namespace cp
