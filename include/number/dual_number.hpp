#pragma once
#include <cassert>

// 对偶数与自动求导 · 每次运算 O(1)
// 以 ε²=0 截断乘积，常数项保存值，一次项保存导数。
// 除法要求分母常数项可逆。root 求一次式的根。
namespace cp {
// a+bε，ε²=0。代入 {x,1} 时第二项为导数，除法要求分母常数项可逆。
template <class T> struct DualNumber {
    T a, b;
    DualNumber(T a = T{}, T b = T{}) : a(a), b(b) {}
    T eval(T x) const { return a + b * x; }
    T root() const {
        assert(b != T{});
        return -a / b;
    }
    friend DualNumber operator+(DualNumber x, DualNumber y) { return {x.a + y.a, x.b + y.b}; }
    friend DualNumber operator-(DualNumber x, DualNumber y) { return {x.a - y.a, x.b - y.b}; }
    friend DualNumber operator*(DualNumber x, DualNumber y) {
        return {x.a * y.a, x.a * y.b + x.b * y.a};
    }
    friend DualNumber operator/(DualNumber x, DualNumber y) {
        T q = x.a / y.a;
        return {q, (x.b - y.b * q) / y.a};
    }
    DualNumber &operator-=(DualNumber y) { return *this = *this - y; }
    DualNumber &operator+=(DualNumber y) { return *this = *this + y; }
    DualNumber &operator*=(DualNumber y) { return *this = *this * y; }
};
} // namespace cp
