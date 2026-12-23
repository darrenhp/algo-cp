#pragma once
#include <cstdint>
#include <cassert>

// 二元扩域元素的四则运算 · 次数 k 的乘法 O(k)，求逆 O(k²)
// 1≤k≤64。模板参数 low 是首一不可约多项式去掉 xᵏ 后的低位，由调用者提供。构造参数是系数位掩码，不能把普通整数乘法当成域乘法。零不可求逆。
namespace cp {
template <int K, std::uint64_t Low> class BinaryField {
    using U = std::uint64_t;
    static_assert(K >= 1 && K <= 64);
    static constexpr U mask = ~U(0) >> (64 - K);
    static_assert((Low & mask) == Low && (Low & 1));
    U x;

  public:
    constexpr BinaryField(U v = 0) : x(v & mask) {}
    constexpr U val() const { return x; }
    constexpr explicit operator bool() const { return x != 0; }
    constexpr bool operator==(const BinaryField &) const = default;
    constexpr BinaryField operator-() const { return *this; }
    constexpr BinaryField &operator+=(BinaryField y) {
        x ^= y.x;
        return *this;
    }
    constexpr BinaryField &operator-=(BinaryField y) { return *this += y; }
    constexpr BinaryField &operator*=(BinaryField y) {
        U a = x;
        x = 0;
        while (y.x) {
            if (y.x & 1)
                x ^= a;
            y.x >>= 1;
            a = ((a << 1) & mask) ^ ((a >> (K - 1)) ? Low : 0);
        }
        return *this;
    }
    constexpr BinaryField pow(U e) const {
        BinaryField r = 1, b = *this;
        while (e) {
            if (e & 1)
                r *= b;
            b *= b;
            e >>= 1;
        }
        return r;
    }
    constexpr BinaryField inv() const {
        assert(x);
        return pow(mask - 1);
    }
    constexpr BinaryField &operator/=(BinaryField y) { return *this *= y.inv(); }
    friend constexpr BinaryField operator+(BinaryField a, BinaryField b) { return a += b; }
    friend constexpr BinaryField operator-(BinaryField a, BinaryField b) { return a -= b; }
    friend constexpr BinaryField operator*(BinaryField a, BinaryField b) { return a *= b; }
    friend constexpr BinaryField operator/(BinaryField a, BinaryField b) { return a /= b; }
};
} // namespace cp
