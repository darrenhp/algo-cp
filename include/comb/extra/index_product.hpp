#pragma once
#include <algorithm>
#include <bit>
#include <vector>
#include <cassert>
#include <numeric>
#include <utility>
#include "../ntt.hpp"

// 质数与 2 的幂下标乘法卷积 · 输入长 n，O(n log n)，额外空间 O(n)
// 下标从 0 开始，两个输入等长且非空。长度必须为质数或 2 的幂，质数场景须传该质数的原根。长度为 2 的幂（含 1）时省略原根。系数类型须适配 NTT。
namespace cp {
template <class M>
std::vector<M> index_product(const std::vector<M> &a, const std::vector<M> &b, int generator = 0) {
    using V = std::vector<M>;
    int n = a.size();
    assert(n > 0 && b.size() == a.size());
    V c(n);
    auto cyclic = [](V x, V y) {
        int d = x.size();
        auto z = NTT<M>::multiply(std::move(x), std::move(y));
        for (int i = d; i < int(z.size()); ++i)
            z[i - d] += z[i];
        z.resize(d);
        return z;
    };
    if (!std::has_single_bit(unsigned(n))) {
        assert(0 < generator && generator < n);
        V x(n - 1), y(n - 1);
        int j = 1;
        for (int i = 0; i < n - 1; ++i) {
            x[i] = a[j];
            y[i] = b[j];
            j = 1LL * j * generator % n;
        }
        auto z = cyclic(std::move(x), std::move(y));
        j = 1;
        for (auto v : z) {
            c[j] = v;
            j = 1LL * j * generator % n;
        }
    } else {
        // 第 t 层对应恰含 t 个 2 因子的非零下标。
        for (int t = 0; t < std::countr_zero(unsigned(n)); ++t) {
            int mod = n >> t, d = std::max(1, mod / 4), signs = mod == 2 ? 1 : 2;
            std::vector<int> order(d, 1);
            for (int i = 1; i < d; ++i)
                order[i] = 5LL * order[i - 1] % mod;
            auto pack = [&](const V &v, int k, int sign) {
                V z(d);
                for (int i = 0; i < d; ++i) {
                    int r = sign ? mod - order[i] : order[i];
                    for (int j = r; j < (n >> k); j += mod)
                        z[i] += v[j << k];
                }
                return z;
            };
            for (int u = 0; u <= t; ++u)
                for (int i = 0; i < signs; ++i)
                    for (int j = 0; j < signs; ++j) {
                        auto z = cyclic(pack(a, u, i), pack(b, t - u, j));
                        for (int k = 0; k < d; ++k)
                            c[(i == j ? order[k] : mod - order[k]) << t] += z[k];
                    }
        }
    }
    c[0] = std::accumulate(a.begin(), a.end(), M{}) * std::accumulate(b.begin(), b.end(), M{}) -
           std::accumulate(c.begin() + 1, c.end(), M{});
    return c;
}
} // namespace cp
