#pragma once
#include "../comb/modint.hpp"
#include <cstdint>
#include <bit>
#include <concepts>
#include <string>
// 全宽 64 位模整数与动态模数 · 加减乘 O(1)，幂与逆元 O(log m + log k)
// ModInt64<P> 使用固定模数，RuntimeMod64<Id> 每个编号独立设置模数，要求 m≥2。切换模数使旧值失效。pow 接收无符号指数，inv 要求可逆。
namespace cp {
// 单个无符号 64 位整数的确定性素性判断。独立于所有动态模数实例。
// 固定底数参考并致谢 https://cp-algorithms.com/algebra/primality_tests.html
inline constexpr bool is_prime64(std::uint64_t n) {
    using U = std::uint64_t;
    if (n < 2 || !(n & 1)) return n == 2;
    const int s = std::countr_zero(n - 1);
    const U odd = (n - 1) >> s;
    auto mul = [n](U x, U y) -> U { return __uint128_t(x) * y % n; };
    for (U a : {2, 325, 9375, 28178, 450775, 9780504, 1795265022}) {
        a %= n;
        if (!a) continue;
        U x = 1;
        for (U e = odd; e; e >>= 1, a = mul(a, a))
            if (e & 1) x = mul(x, a);
        if (x == 1) continue;
        for (int i = 1; i < s && x != n - 1; ++i) x = mul(x, x);
        if (x != n - 1) return false;
    }
    return true;
}

// 有符号输入先排除负数，避免转换成大正数。
template <std::signed_integral I> requires (sizeof(I) <= 8)
constexpr bool is_prime64(I n) {
    return n > 1 && is_prime64(static_cast<std::uint64_t>(n));
}

template <std::uint64_t P, int Id = 0> class ModInt64 {
    using U = std::uint64_t;
    using M = ModInt64;
    static_assert(P != 1);
    static inline thread_local U p = 998244353;
    U v = 0;

  public:
    static constexpr U mod() {
        if constexpr (P)
            return P;
        else
            return p;
    }
    static void set_mod(U m)
        requires(P == 0)
    {
        if (m < 2)
            throw std::invalid_argument("invalid modulus");
        p = m;
    }
    ModInt64() = default;
    template <std::integral I>
        requires(sizeof(I) <= 8)
    ModInt64(I x) {
        if constexpr (std::signed_integral<I>)
            if (x < 0) {
                U a = (U(0) - U(x)) % mod();
                v = a ? mod() - a : 0;
                return;
            }
        v = U(x) % mod();
    }
    U val() const { return v; }
    explicit operator bool() const { return v != 0; }
    M operator-() const { return v ? M(mod() - v) : M(); }
    M &operator+=(M b) {
        v = v >= mod() - b.v ? v - (mod() - b.v) : v + b.v;
        return *this;
    }
    M &operator-=(M b) {
        v = v < b.v ? v + (mod() - b.v) : v - b.v;
        return *this;
    }
    M &operator*=(M b) {
        v = (__uint128_t)v * b.v % mod();
        return *this;
    }
    M &operator/=(M b) { return *this *= b.inv(); }
    friend M operator+(M a, M b) { return a += b; }
    friend M operator-(M a, M b) { return a -= b; }
    friend M operator*(M a, M b) { return a *= b; }
    friend M operator/(M a, M b) { return a /= b; }
    bool operator==(const M &) const = default;
    M pow(U k) const {
        M a = *this, r = 1;
        for (; k; k >>= 1, a *= a)
            if (k & 1)
                r *= a;
        return r;
    }
    std::optional<M> try_inv() const {
        U a = mod(), b = v;
        M x = 0, y = 1;
        while (b) {
            U q = a / b;
            std::swap(a, b);
            b %= a;
            x -= y * M(q);
            std::swap(x, y);
        }
        if (a != 1)
            return std::nullopt;
        return x;
    }
    // 仅质数模。返回较小非负平方根，无解返回空。先验证模数，避免在合数模上循环。
    std::optional<M> sqrt() const {
        if (!is_prime64(mod())) throw std::invalid_argument("sqrt: prime modulus required");
        return detail::prime_sqrt(*this);
    }
    M inv() const { return try_inv().value(); }
    static M decimal(std::string_view s) { return detail::parse_decimal<M>(s); }
    std::string to_string() const { return std::to_string(v); }
    friend std::ostream &operator<<(std::ostream &os, M x) { return os << x.v; }
    friend std::istream &operator>>(std::istream &is, M &x) {
        std::string s;
        if (is >> s)
            x = decimal(s);
        return is;
    }
};
template <int Id = 0> using RuntimeMod64 = ModInt64<0, Id>;
} // namespace cp
