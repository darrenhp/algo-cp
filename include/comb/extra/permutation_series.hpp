#pragma once
#include <cassert>
#include <utility>
#include "../composition.hpp"

// 不可分解排列与简单排列计数 · 一次级数求逆与一次复合逆
// 返回两列下标 0 到 n 的计数。第一列不计空排列，第二列仅计长度至少 4 的简单排列。要求 n+1 小于质数模数。
namespace cp {
template <class M = mint> std::pair<FPS<M>, FPS<M>> permutation_series(int n) {
    assert(n >= 0);
    using F = FPS<M>;
    F f(n + 1), s(n + 1);
    if (!n)
        return {f, s};
    for (int i = 1; i <= n; ++i)
        f[i] = M::fac(i);
    if (n >= 4) {
        auto q = Composition<M>::revert(f, n + 1);
        for (int i = 4; i <= n; ++i)
            s[i] = M(i % 2 ? 2 : -2) - q[i];
    }
    f[0] = 1;
    auto a = f.inv(n + 1);
    a[0] = 0;
    for (auto &x : a)
        x = -x;
    return {a, s};
}
} // namespace cp
