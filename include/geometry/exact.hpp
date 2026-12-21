#pragma once
// 整数输入的精确几何和浮点误差估计。精确运算使用带溢出检查的 128 位整数。
// auto p = geo::exact_intersection(l1,l2);  // l1、l2 为 Line<long long>
// 若 p 有值，p->x.num 和 p->x.den 分别是横坐标约分后的分子与正分母。
#include "line.hpp"
#include <stdexcept>
#include <limits>
namespace geo {

// 中间结果超出有符号 128 位范围时抛出 std::overflow_error，包括约分前的乘积。
struct CheckedInt {
    using I = __int128_t;
    I v;
    CheckedInt(I x = 0) : v(x) {}
    static CheckedInt check(bool overflow, const I &x) {
        if (overflow)
            throw std::overflow_error("geometry determinant");
        return x;
    }
    CheckedInt operator+(CheckedInt b) const {
        I x;
        bool bad = __builtin_add_overflow(v, b.v, &x);
        return check(bad, x);
    }
    CheckedInt operator-(CheckedInt b) const {
        I x;
        bool bad = __builtin_sub_overflow(v, b.v, &x);
        return check(bad, x);
    }
    CheckedInt operator*(CheckedInt b) const {
        I x;
        bool bad = __builtin_mul_overflow(v, b.v, &x);
        return check(bad, x);
    }
};
// 分母统一为正，零分母抛出 std::domain_error。
struct Rational {
    using I = __int128_t;
    I num, den;
    Rational(I n = 0, I d = 1) {
        if (!d)
            throw std::domain_error("zero denominator");
        if (d < 0) {
            d = (CheckedInt(0) - d).v;
            n = (CheckedInt(0) - n).v;
        }
        I a = d, b = n % d;
        if (b < 0)
            b = -b;
        while (b) {
            I r = a % b;
            a = b;
            b = r;
        }
        num = n / a;
        den = d / a;
    }
    explicit operator Real() const { return Real(num) / den; }
    Rational operator+(Rational b) const {
        return {(CheckedInt(num) * b.den + CheckedInt(den) * b.num).v, (CheckedInt(den) * b.den).v};
    }
    Rational operator-(Rational b) const {
        return {(CheckedInt(num) * b.den - CheckedInt(den) * b.num).v, (CheckedInt(den) * b.den).v};
    }
    Rational operator*(Rational b) const {
        return {(CheckedInt(num) * b.num).v, (CheckedInt(den) * b.den).v};
    }
    Rational operator/(Rational b) const { return *this * Rational(b.den, b.num); }
    bool operator==(Rational b) const { return num == b.num && den == b.den; }
    bool operator!=(Rational b) const { return !(*this == b); }
    bool operator<(Rational b) const {
        return (CheckedInt(num) * b.den).v < (CheckedInt(b.num) * den).v;
    }
};
inline int sign(Rational x) { return sign(x.num); }
using RationalPoint = Point2d<Rational>;
namespace detail {
struct ExactVector {
    CheckedInt x, y;
    ExactVector(IPoint a, IPoint b) : x(CheckedInt(a.x) - b.x), y(CheckedInt(a.y) - b.y) {}
    CheckedInt det(ExactVector b) const { return x * b.y - y * b.x; }
    CheckedInt norm2() const { return x * x + y * y; }
};
}
// 先扩宽坐标再相减，返回值约定与 orient 相同。
inline int exact_orient(IPoint a, IPoint b, IPoint c) {
    return sign(detail::ExactVector(b, a).det({c, a}).v);
}
// 要求 a,b,c 不共线。p 在外接圆内部、圆上、外部分别返回 1、0、-1，不受顶点方向影响。
inline int incircle_sign(IPoint a, IPoint b, IPoint c, IPoint p) {
    detail::ExactVector u(a, p), v(b, p), w(c, p);
    return exact_orient(a, b, c) *
           sign((u.norm2() * v.det(w) + v.norm2() * w.det(u) + w.norm2() * u.det(v)).v);
}
// 两直线交点保留为有理数。平行或重合时返回空。
inline std::optional<RationalPoint> exact_intersection(Line<long long> a, Line<long long> b) {
    detail::ExactVector u(a.b, a.a), v(b.b, b.a), w(b.a, a.a);
    auto d = u.det(v), t = w.det(v);
    if (!d.v)
        return {};
    return RationalPoint{{(d * a.a.x + t * u.x).v, d.v}, {(d * a.a.y + t * u.y).v, d.v}};
}
// 记录浮点估计值及绝对误差，支持四则运算。假设无上溢和下溢，误差估计仅供判断精度。
struct Measured {
    Real value, error;
    Measured(Real x, Real e = 0) : value(x), error(e) {}
    static Measured result(Real x, Real e) {
        return {x, e + (std::abs(x) + e) * 8 * std::numeric_limits<Real>::epsilon()};
    }
    Measured operator+(Measured b) const { return result(value + b.value, error + b.error); }
    Measured operator-(Measured b) const { return result(value - b.value, error + b.error); }
    Measured operator*(Measured b) const {
        return result(value * b.value,
                      std::abs(value) * b.error + std::abs(b.value) * error + error * b.error);
    }
    Measured operator/(Measured b) const {
        if (std::abs(b.value) <= b.error)
            throw std::domain_error("uncertain denominator");
        Real q = value / b.value;
        return result(q, (error + std::abs(q) * b.error) / (std::abs(b.value) - b.error));
    }
    // 误差范围包含零时符号不确定，返回空，调用方可改用精确计算。
    std::optional<int> certain_sign() const {
        if (std::abs(value) <= error)
            return {};
        return (value > 0) - (value < 0);
    }
};


// 二维点附带绝对误差。叉积符号不确定时，请用原始整数坐标重新判定。
struct MeasuredPoint {
    Measured x, y;
    MeasuredPoint operator+(MeasuredPoint p) const { return {x+p.x, y+p.y}; }
    MeasuredPoint operator-(MeasuredPoint p) const { return {x-p.x, y-p.y}; }
    MeasuredPoint operator*(MeasuredPoint p) const { return {x*p.x-y*p.y, x*p.y+y*p.x}; }
    MeasuredPoint conj() const { return {x, Measured(0)-y}; }
    Measured dot(MeasuredPoint p) const { return x*p.x+y*p.y; }
    Measured cross(MeasuredPoint p) const { return x*p.y-y*p.x; }
    MeasuredPoint operator/(MeasuredPoint p) const {
        auto z = *this * p.conj();
        auto d = p.dot(p);
        return {z.x/d, z.y/d};
    }
};
}
