#pragma once
#include "../ntt.hpp"
#include <cstdint>
// 任意正 64 位模数卷积 · O(n log n)，常数较大
// 模数非零。非空输入时输出长度不超过 2²⁴，系数按无符号数解释。普通小模数优先用 NTT。
namespace cp {
inline std::vector<std::uint64_t> convolution_mod64(const std::vector<std::uint64_t> &a,
                                                    const std::vector<std::uint64_t> &b,
                                                    std::uint64_t mod) {
    using U = std::uint64_t;
    using W = __uint128_t;
    if (!mod)
        throw std::invalid_argument("模数必须为正");
    if (a.empty() || b.empty())
        return {};
    if (a.size() + b.size() - 1 > (1 << 24))
        throw std::length_error("卷积过长");
    std::vector<U> c(a.size() + b.size() - 1);
    if (mod == 1)
        return c;
    constexpr int P = 167772161, Q = 469762049;
    using M = ModInt<Q>;
    const M inv = M(P).inv();
    auto part = [](const auto &v, int k) {
        std::vector<int> d;
        d.reserve(v.size());
        for (U x : v)
            d.push_back((x >> (16 * k)) & 65535);
        return d;
    };
    for (int i = 0; i < 4; i++) {
        auto u = part(a, i);
        for (int j = 0; j < 4; j++) {
            auto v = part(b, j);
            auto x = detail::residue<P>(u, v), y = detail::residue<Q>(u, v);
            U scale = (W(1) << (16 * (i + j))) % mod;
            for (int k = 0; k < int(c.size()); k++) {
                U t = x[k] + U(P) * ((M(y[k]) - x[k]) * inv).val();
                c[k] = (W(t) * scale + c[k]) % mod;
            }
        }
    }
    return c;
}
} // namespace cp
