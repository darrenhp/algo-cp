#ifndef CP_DP_LINEAR2_HPP
#define CP_DP_LINEAR2_HPP
#include <utility>
namespace cp {
// Column vectors. f*g applies g first. Use a modular type for large powers.
template <class T> struct Linear2 {
    T a{1}, b{}, c{}, d{1};
    using Point = std::pair<T, T>;
    Point operator()(Point p) const { return {a * p.first + b * p.second, c * p.first + d * p.second}; }
    Linear2 operator*(Linear2 g) const {
        return {a * g.a + b * g.c, a * g.b + b * g.d, c * g.a + d * g.c, c * g.b + d * g.d};
    }
    Linear2 pow(unsigned long long k) const {
        Linear2 f = *this, r;
        while (k) {
            if (k & 1) r = r * f;
            k >>= 1;
            if (k) f = f * f;
        }
        return r;
    }
};

// cp_ds LazySegTree action: range transform, sum of column vectors.
template <class T> struct LinearSum2 {
    using F = Linear2<T>;
    using S = typename F::Point;
    static S e() { return {}; }
    static S op(S l, S r) { return {l.first + r.first, l.second + r.second}; }
    static F id() { return {}; }
    static F composition(F f, F g) { return f * g; }
    static S mapping(F f, S x) { return f(x); }
};

// Sequence product left to right. Toggle swaps both input and output axes.
template <class T> struct FlipProduct2 {
    using S = Linear2<T>;
    using F = bool;
    static S e() { return {}; }
    static S op(S l, S r) { return r * l; }
    static F id() { return false; }
    static F composition(F f, F g) { return f != g; }
    static S mapping(F f, S x) { return f ? S{x.d, x.c, x.b, x.a} : x; }
};
} // namespace cp
#endif
