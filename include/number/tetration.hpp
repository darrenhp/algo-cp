#pragma once
#include <algorithm>
#include <cassert>
#include "modular.hpp"

// 非互质模数下的幂塔 · 按欧拉函数链递归，试除预处理总计 O(√m)
// a、h 非负，模数 m 为正 int。高度 0 的值为 1，约定 0 的 0 次方为 1。高度 1 返回 a mod m。
namespace cp {
inline int tetration(long long a, long long h, int m) {
    assert(a >= 0 && h >= 0 && m >= 1);
    if (m == 1)
        return 0;
    if (!h || a == 1)
        return 1;
    if (!a)
        return int(h % 2 == 0);
    if (h == 1)
        return a % m;
    int phi = m, x = m;
    for (int p = 2; p <= x / p; ++p)
        if (x % p == 0) {
            phi -= phi / p;
            do {
                x /= p;
            } while (x % p == 0);
        }
    if (x > 1)
        phi -= phi / x;
    long long e = tetration(a, h - 1, phi);
    long long v = 1, base = std::min<long long>(a, phi);
    for (long long i = 0; i < h - 1 && v < phi; ++i) {
        long long w = 1;
        for (long long j = 0; j < v && w < phi; ++j)
            w *= base;
        v = w;
    }
    return power_mod(a, e + (v >= phi ? phi : 0), m);
}
} // namespace cp
