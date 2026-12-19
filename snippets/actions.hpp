#pragma once
#include <cassert>

// CUT begin
namespace cp {
// composition(newer,older) 先旧后新。用足够宽的 T 避免中间值溢出。
// using A=cp::AffineSumAction<long long>;
// assert(A::mapping(A::composition(A::add(2),A::assign(4)),A::leaf(1)).sum==6);
template <class T = long long> struct AffineSumAction {
    struct S {
        T sum;
        int len;
    };
    struct F {
        T a, b;
    };
    static S leaf(T x) { return {x, 1}; }
    static S e() { return {}; }
    static S op(S l, S r) { return {l.sum + r.sum, l.len + r.len}; }
    static F id() { return {1, 0}; }
    static F add(T x) { return {1, x}; }
    static F multiply(T x) { return {x, 0}; }
    static F assign(T x) { return {0, x}; }
    static S mapping(F f, S s) { return {f.a * s.sum + f.b * s.len, s.len}; }
    static F composition(F f, F g) { return {f.a * g.a, f.a * g.b + f.b}; }
};
struct FlipInversions {
    struct S {
        long long zeros, ones, inv;
    };
    using F = bool;
    static S leaf(bool x) { return {!x, x, 0}; }
    static S e() { return {}; }
    static S op(S a, S b) {
        return {a.zeros + b.zeros, a.ones + b.ones, a.inv + b.inv + a.ones * b.zeros};
    }
    static F id() { return false; }
    static S mapping(F flip, S s) {
        return flip ? S{s.ones, s.zeros, s.zeros * s.ones - s.inv} : s;
    }
    static F composition(F f, F g) { return f != g; }
};
} // namespace cp
