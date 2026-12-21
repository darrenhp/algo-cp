#pragma once
#include <algorithm>
#include <cassert>
#include <cmath>
#include <limits>
#include <numeric>
#include <utility>
#include <vector>

// 有理数、高斯整数与路径半环 · 高斯整数辗转相除，平方和枚举 O(√n)
// 高斯整数将复数商取最近格点，使余数范数下降。有理数运算后约分。最短路使用最小加半环，瓶颈路使用最小最大半环。
// 所有中间乘积均须可表示。square_sums 只返回非负且第一项不大于第二项的解。
namespace cp {
// 有理数始终约分并保持分母为正。选择足够宽的整数类型，所有中间乘积也须能表示。
template <class T = long long> struct Fraction {
    T num, den;
    Fraction(T a = 0, T b = 1) : num(a), den(b) {
        assert(b != 0);
        T g = std::gcd(a, b);
        if (b < 0)
            g = -g;
        num /= g;
        den /= g;
    }
    friend Fraction operator+(Fraction x, Fraction y) {
        T g = std::gcd(x.den, y.den);
        return {x.num * (y.den / g) + y.num * (x.den / g), x.den / g * y.den};
    }
    friend Fraction operator-(Fraction x, Fraction y) { return x + Fraction(-y.num, y.den); }
    friend Fraction operator*(Fraction x, Fraction y) {
        T g = std::gcd(x.num, y.den), h = std::gcd(y.num, x.den);
        return {x.num / g * (y.num / h), x.den / h * (y.den / g)};
    }
    friend Fraction operator/(Fraction x, Fraction y) { return x * Fraction(y.den, y.num); }
    bool operator==(const Fraction &) const = default;
    auto operator<=>(Fraction y) const { return num * y.den <=> den * y.num; }
};
// 高斯整数。取最接近的格点为商，余数的范数严格下降。
template <class T = long long> struct Gaussian {
    T x = 0, y = 0;
    T norm() const { return x * x + y * y; }
    Gaussian conj() const { return {x, -y}; }
    Gaussian operator+(Gaussian b) const { return {x + b.x, y + b.y}; }
    Gaussian operator-(Gaussian b) const { return {x - b.x, y - b.y}; }
    Gaussian operator*(Gaussian b) const { return {x * b.x - y * b.y, x * b.y + y * b.x}; }
    Gaussian operator/(Gaussian b) const {
        T n = b.norm();
        assert(n > 0);
        auto z = *this * b.conj();
        auto round = [&](T x) { return x / n + (x % n * 2 >= n) - (x % n * 2 <= -n); };
        return {round(z.x), round(z.y)};
    }
    Gaussian operator%(Gaussian b) const { return *this - (*this / b) * b; }
    static Gaussian gcd(Gaussian a, Gaussian b) {
        while (b.x || b.y) {
            auto r = a % b;
            a = b;
            b = r;
        }
        while (a.x < 0 || a.y < 0 || (!a.x && a.y))
            a = {-a.y, a.x};
        return a;
    }
    bool operator==(const Gaussian &) const = default;
};
// 返回所有 0≤a≤b 且 a²+b²=n 的整数对。
inline auto square_sums(long long n) {
    std::vector<std::pair<long long, long long>> out;
    if (n < 0)
        return out;
    long long b = std::sqrt((long double)n);
    while (__int128(b + 1) * (b + 1) <= n)
        ++b;
    for (long long a = 0; a <= b; ++a) {
        while (a <= b && __int128(a) * a + __int128(b) * b > n)
            --b;
        if (a <= b && a * a + b * b == n)
            out.emplace_back(a, b);
    }
    return out;
}
// 加法取最小值。乘法分别取路径和或最大边权。T 为有符号数，有限路径和必须在值域内。
template <class T, bool Bottleneck = false> struct PathCost {
    static constexpr T inf = std::numeric_limits<T>::max();
    T value = inf;
    static PathCost zero() { return {}; }
    static PathCost one() { return {Bottleneck ? std::numeric_limits<T>::lowest() : T{}}; }
    PathCost operator+(PathCost b) const { return {std::min(value, b.value)}; }
    PathCost operator*(PathCost b) const {
        if (value == inf || b.value == inf)
            return {};
        if constexpr (Bottleneck)
            return {std::max(value, b.value)};
        else
            return {value + b.value};
    }
};
template <class T> using MinPlusCost = PathCost<T>;
template <class T> using MinMaxCost = PathCost<T, true>;
} // namespace cp
