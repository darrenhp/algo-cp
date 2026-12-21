#pragma once
#include <cassert>
#include <cmath>
#include <cstdint>
#include "../ds/string_hash_monoid.hpp"

// 梅森素数模整数 · 乘法 O(1)，逆元 O(log mod)
// 将宽乘积在第 61 位拆分，借助 2^61 与 1 同余进行约减。
// 非零元素才有逆元。与双向哈希模板复用相同模数。
namespace cp {
// 模 2^61−1 的有限域运算。与字符串哈希共用宽乘法。
struct Mod61 {
    using U = std::uint64_t;
    static constexpr U mod() { return StringHashMonoid::mod; }
    U v;
    constexpr Mod61(__int128 x = 0) : v((x % mod() + mod()) % mod()) {}
    U val() const { return v; }
    Mod61 &operator+=(Mod61 b) {
        v += b.v;
        if (v >= mod())
            v -= mod();
        return *this;
    }
    Mod61 &operator-=(Mod61 b) {
        if (v < b.v)
            v += mod();
        v -= b.v;
        return *this;
    }
    Mod61 &operator*=(Mod61 b) {
        v = StringHashMonoid::mul(v, b.v);
        return *this;
    }
    Mod61 &operator/=(Mod61 b) { return *this *= b.inv(); }
    friend Mod61 operator+(Mod61 a, Mod61 b) { return a += b; }
    friend Mod61 operator-(Mod61 a, Mod61 b) { return a -= b; }
    friend Mod61 operator*(Mod61 a, Mod61 b) { return a *= b; }
    friend Mod61 operator/(Mod61 a, Mod61 b) { return a /= b; }
    Mod61 operator-() const { return Mod61(0) - *this; }
    bool operator==(const Mod61 &) const = default;
    Mod61 pow(U k) const {
        Mod61 a = *this, r = 1;
        for (; k; k >>= 1, a *= a)
            if (k & 1)
                r *= a;
        return r;
    }
    Mod61 inv() const {
        assert(v);
        return pow(mod() - 2);
    }
};
} // namespace cp
