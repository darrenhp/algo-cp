#pragma once
#include "point2d.hpp"

// 浮点与模数并行的几何标量 · 每次算术运算同步更新两个分量
// 整数构造，除数的模分量必须可逆。比较使用浮点值，模数相等不代表实数相等。适用于四则运算、点积和叉积，不支持开方。
namespace geo {
template <class M> struct ModReal {
    M mod;
    Real real;
    ModReal(long long x = 0) : mod(x), real(x) {}
    ModReal(M x, Real y) : mod(x), real(y) {}
    ModReal &operator+=(ModReal x) {
        mod += x.mod;
        real += x.real;
        return *this;
    }
    ModReal &operator-=(ModReal x) {
        mod -= x.mod;
        real -= x.real;
        return *this;
    }
    ModReal &operator*=(ModReal x) {
        mod *= x.mod;
        real *= x.real;
        return *this;
    }
    ModReal &operator/=(ModReal x) {
        mod /= x.mod;
        real /= x.real;
        return *this;
    }
    ModReal operator-() const { return {-mod, -real}; }
    friend ModReal operator+(ModReal x, ModReal y) { return x += y; }
    friend ModReal operator-(ModReal x, ModReal y) { return x -= y; }
    friend ModReal operator*(ModReal x, ModReal y) { return x *= y; }
    friend ModReal operator/(ModReal x, ModReal y) { return x /= y; }
    friend auto operator<=>(ModReal x, ModReal y) { return x.real <=> y.real; }
    friend bool operator==(ModReal x, ModReal y) { return x.real == y.real; }
    bool same_residue(ModReal x) const { return mod == x.mod; }
    explicit operator Real() const { return real; }
};
} // namespace geo
