#pragma once
#include <utility>
#include <cassert>

// Hurwitz 四元数与带余除法 · 单次带余除法 O(1)，辗转相除 O(log 范数)
// 四参数构造传入实际分量的两倍，必须同奇偶。单参数构造为普通整数。divide(x,y,right) 返回 {q,r}，默认 x=q·y+r，false 表示 x=y·q+r。中间运算须在 T 内。
namespace cp {
template <class T = long long> struct Hurwitz {
    T a, b, c, d;
    Hurwitz(T x = 0) : a(2 * x), b(0), c(0), d(0) {}
    Hurwitz(T a, T b, T c, T d) : a(a), b(b), c(c), d(d) {
        assert(!(((a ^ b) | (a ^ c) | (a ^ d)) & 1));
    }
    bool operator==(const Hurwitz &) const = default;
    T norm() const { return (a * a + b * b + c * c + d * d) / 4; }
    Hurwitz conj() const { return {a, -b, -c, -d}; }
    Hurwitz operator+(Hurwitz y) const { return {a + y.a, b + y.b, c + y.c, d + y.d}; }
    Hurwitz operator-(Hurwitz y) const { return {a - y.a, b - y.b, c - y.c, d - y.d}; }
    Hurwitz operator*(Hurwitz y) const {
        return {(a * y.a - b * y.b - c * y.c - d * y.d) / 2, (a * y.b + b * y.a + c * y.d - d * y.c) / 2,
                (a * y.c - b * y.d + c * y.a + d * y.b) / 2,
                (a * y.d + b * y.c - c * y.b + d * y.a) / 2};
    }
    static std::pair<Hurwitz, Hurwitz> divide(Hurwitz x, Hurwitz y, bool right = true) {
        T den = y.norm();
        assert(den > 0);
        auto p = right ? x * y.conj() : y.conj() * x;
        auto candidate = [&](T parity) {
            auto round = [&](T v) {
                T w = v + (1 - parity) * den;
                T k = w / (2 * den) - (w % (2 * den) < 0);
                return 2 * k + parity;
            };
            Hurwitz q(round(p.a), round(p.b), round(p.c), round(p.d));
            return std::pair{q, x - (right ? q * y : y * q)};
        };
        auto u = candidate(0), v = candidate(1);
        return u.second.norm() <= v.second.norm() ? u : v;
    }
    // 默认返回公共右因子，false 返回公共左因子，结果允许相差单位因子。
    static Hurwitz gcd(Hurwitz x, Hurwitz y, bool right = true) {
        while (y.norm()) {
            auto r = divide(x, y, right).second;
            x = y;
            y = r;
        }
        return x;
    }
};
} // namespace cp
